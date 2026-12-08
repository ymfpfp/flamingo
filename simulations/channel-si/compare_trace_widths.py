"""Paired finite-neck and component-network sensitivity for a width-only trial.

Uses the existing cross-section solver and passive component model. No routing,
production-rule changes, native 3D extraction, eye/BER, or compliance sign-off.
"""
from pathlib import Path
from dataclasses import replace
import argparse, ast, copy, datetime, hashlib, itertools, json, math, sys
import numpy as np
from shapely.geometry import LineString, Polygon
from shapely.ops import unary_union

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'simulations/pcie-tx'))
from cross_section import Section, analyze
from focused_loss_loading import conductor, evaluate
from focused_neck_risk import finite

MODEL = ROOT/'dist/si-channel-review/fast-screening/component_tline.py'
TARGETS = ['USB4_TX2', 'USB4_RX1', 'PCIE_RX3']

def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()

def load(path):
    return json.loads(Path(path).read_text())

def save(path, value):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    Path(path).write_text(json.dumps(value, indent=2, allow_nan=False)+'\n')

def segments(leg):
    return [s for stage in leg['stages'] for s in stage['segments']]

def update_geometry(original, before, after, after_file):
    """Keep the checked extraction orientation and bind widths to emitted routes."""
    g = copy.deepcopy(original)
    bt = {e['pcb_trace_id']:e for e in before if e['type']=='pcb_trace'}
    at = {e['pcb_trace_id']:e for e in after if e['type']=='pcb_trace'}
    pads = {e['pcb_smtpad_id']:e for e in after if e['type']=='pcb_smtpad'}
    def refresh(value):
        if isinstance(value, list):
            return [refresh(v) for v in value]
        if not isinstance(value, dict):
            return value
        if value.get('type')=='pcb_smtpad':
            return copy.deepcopy(pads[value['pcb_smtpad_id']])
        if 'traceId' in value and 'route' in value:
            tid = value['traceId']
            reversed_route = value['route'] == list(reversed(bt[tid]['route']))
            assert value['route']==bt[tid]['route'] or reversed_route
            route = copy.deepcopy(at[tid]['route'])
            if reversed_route:
                # Width belongs to the segment starting at a wire point.
                prior = copy.deepcopy(route)
                route.reverse()
                for i, p in enumerate(route[:-1]):
                    k = len(prior)-1-i
                    if p['route_type']==route[i+1]['route_type']=='wire' and p['layer']==route[i+1]['layer']:
                        assert 'end_width' not in prior[k-1], 'Taper reversal requires separate handling'
                        p['width'] = prior[k-1]['width']
            ss=[]
            for a,b in zip(route,route[1:]):
                if a['route_type']==b['route_type']=='wire' and a['layer']==b['layer']:
                    length=math.hypot(a['x']-b['x'],a['y']-b['y'])
                    if length>1e-9:
                        assert 'end_width' not in a, 'Taper requires a distributed model'
                        ss.append(dict(from_={k:a[k] for k in ['x','y']},to={k:b[k]for k in ['x','y']},layer=a['layer'],widthMm=a['width'],lengthMm=length))
                        ss[-1]['from']=ss[-1].pop('from_')
            return {**value,'route':route,'segments':ss,'lengthMm':sum(s['lengthMm']for s in ss),'neckLengthMm':sum(s['lengthMm']for s in ss if s['widthMm']<.1)}
        return {k:refresh(v)for k,v in value.items()}
    g=refresh(g)
    for c in g['channels']:
        for leg in c['conductors']:
            leg['lengthMm']=sum(s['lengthMm']for s in leg['stages'])
            leg['neckLengthMm']=sum(s['neckLengthMm']for s in leg['stages'])
    g.update(sourceFile=str(after_file),sourceSha256=digest(after_file),sameElementsAsPriorReview=False)
    g.pop('audits',None)
    g['candidateCheckScope']='Derived from checked baseline with unchanged centers and endpoints. Exact-width routing guards were not bypassed or represented as passing; separate native candidate geometry checks are recorded in the parent review.'
    return g

def context(input_root, nominal_file, neck_file, out):
    """Execute the unmodified historical model definitions with fresh bound inputs."""
    previous=load(ROOT/'dist/si-channel-review/fast-screening/component-tline-results.json')
    assert digest(MODEL)==previous['inputSha256'][str(MODEL.relative_to(ROOT))]
    body=[]
    for statement in ast.parse(MODEL.read_text()).body:
        if isinstance(statement,ast.Assign) and any(isinstance(t,ast.Name) and t.id=='cases'for t in statement.targets):
            break
        if isinstance(statement,ast.Import) and any(n.name.startswith('matplotlib')for n in statement.names):
            continue
        if isinstance(statement,ast.Expr) and isinstance(statement.value,ast.Call) and isinstance(statement.value.func,ast.Attribute) and isinstance(statement.value.func.value,ast.Name) and statement.value.func.value.id=='matplotlib':
            continue
        body.append(statement)
    namespace={'__name__':'paired_channel_definitions','__file__':str(MODEL)}
    old_argv=sys.argv
    sys.argv=[str(MODEL),'--input-root',str(input_root),'--output-root',str(out),'--nominal-section-file',str(nominal_file),'--neck-section-file',str(neck_file)]
    try:
        exec(compile(ast.Module(body=body,type_ignores=[]),str(MODEL),'exec'),namespace)
    finally:
        sys.argv=old_argv
    return namespace

def main(args):
    out=args.output_root.resolve();out.mkdir(parents=True,exist_ok=True)
    before_file=args.before.resolve();after_file=args.after.resolve()
    before=load(before_file);after=load(after_file)
    base=load(out/'current/geometry.json')
    assert base['sourceSha256']==digest(before_file)
    assert len(before)==len(after)
    changed=[]
    for old,new in zip(before,after):
        if old==new:continue
        trial=copy.deepcopy(old)
        if old['type']=='pcb_trace':
            for p,q in zip(trial['route'],new['route']):
                for key in ['width','end_width']:
                    if p.get(key)!=q.get(key):
                        assert p[key]==.0762 and q[key]==.095
                        p[key]=q[key]
            changed.append(old['pcb_trace_id'])
        else:
            assert old['type']=='pcb_smtpad' and old['soldermask_margin']==.01 and new['soldermask_margin']==0
            trial['soldermask_margin']=0
        assert trial==new,'The paired candidate has unrelated modifications'
    g_after=update_geometry(base,before,after,after_file)
    stack=base['stackup'];assert stack==load(ROOT/'manufacturing/stackup/selected.json')
    geometries={'current':base,'widened':g_after}
    for name,g in geometries.items():
        d=out/name;d.mkdir(exist_ok=True)
        save(d/'geometry.json',g);save(d/'selected.json',stack)
        save(d/'field-solver-handoff.json',{**g,'boardContext':before if name=='current' else after})

    profile=stack['impedanceProfiles'][0];metal=profile['calculatorGuideTraceModel'];mask=stack['solderMaskModel']
    spec=Section(width=profile['calculatedTraceWidthMm'],gap=profile['calculatedPairGapMm'],height=stack['dielectrics'][0]['thicknessMm'],er=stack['dielectrics'][0]['designDk'],copper=metal['outerCopperThicknessMm'],top_width_reduction=metal['topWidthReductionFromBaseMm'],mask_er=mask['designDk'],mask_base=mask['aboveSubstrateMm'],mask_top=mask['aboveTraceMm'])
    cache={}
    def section(width,pitch=None):
        key=f'{width:g}-'+('isolated'if pitch is None else f'pitch-{pitch:.9f}')
        if key not in cache:
            s=replace(spec,width=width,gap=spec.gap if pitch is None else pitch-width,single=pitch is None,exterior=4.8 if pitch is None else 1.2)
            meshes=[analyze(replace(s,step=step))for step in [.001,.0005]]
            expanded=analyze(replace(s,step=.001,exterior=s.exterior*2))
            factor=2 if s.single else 1
            mesh_change=abs(meshes[-1]['impedance_ohm']-meshes[-2]['impedance_ohm'])*factor
            domain_change=abs(expanded['impedance_ohm']-meshes[0]['impedance_ohm'])*factor
            assert mesh_change<.3 and domain_change<.2,(key,mesh_change,domain_change)
            assert max(x['relative_residual']for x in meshes+[expanded])<1e-8
            cache[key]={'meshes':meshes,'expandedDomain':expanded,'meshChangeDifferentialOhms':mesh_change,'domainChangeDifferentialOhms':domain_change,'differentialEquivalentOhms':meshes[-1]['impedance_ohm']*factor,'scope':'Uniform cross-section proxy; finite BGA pads and changed neighboring mask openings excluded.'}
            save(out/'cross-sections.json',cache)
            print('section',key,round(cache[key]['differentialEquivalentOhms'],4),'ohm',flush=True)
        r=copy.deepcopy(cache[key]['meshes'][-1]);r['impedance_ohm']=cache[key]['differentialEquivalentOhms']
        return r
    normal=section(spec.width,spec.width+spec.gap)
    nominal_file=out/'nominal-sections.json'
    save(nominal_file,{'stackupSha256':digest(out/'current/selected.json'),'surfacePair':cache[f'{spec.width:g}-pitch-{spec.width+spec.gap:.9f}']['meshes']})
    contexts={}
    for name,width in [('current',.0762),('widened',.095)]:
        iso=section(width)
        coupled=section(width,spec.width+spec.gap)
        cases=[]
        for label,r in [('isolated_3mil_line',iso),('uniform_3mil_same_edge_gap_proxy',coupled)]:
            cases.append({**r,'name':label,'pair_comparison_ohm':r['impedance_ohm']})
        d=out/name;nf=d/'neck-sections.json'
        save(nf,{'sourceSha256':geometries[name]['sourceSha256'],'handoffSha256':digest(d/'field-solver-handoff.json'),'stackupSha256':digest(d/'selected.json'),'solverSha256':digest(ROOT/'simulations/pcie-tx/cross_section.py'),'cases':cases,'legacyAliasNote':'Internal historic 3mil keys select the explicitly recorded width for this version; the widened values are freshly solved at 0.095 mm.'})
        contexts[name]=context(d,nominal_file,nf,d/'model-definitions')

    checks=[];rows=[];curves={};all_scenarios=[]
    max_passivity=0.;max_reciprocity=0.
    for ch in base['channels']:
        if ch['name'] in TARGETS:continue
        values=[]
        for name,m in contexts.items():
            cc=next(c for c in geometries[name]['channels']if c['name']==ch['name']);geo=next(x for x in m['geometry']if x['name']==ch['name'])
            values.append(evaluate(m,cc,geo)[1])
        error=float(np.max(abs(values[0]-values[1])));assert error<1e-14
        checks.append({'name':ch['name']+' unchanged-channel equality','maximumComplexDifference':error,'passed':True})

    parameters=[]
    for df,roughness,via_scale in itertools.product([.012,.02,.03],[1.,1.5,2.],[.8,1.,1.2]):
        parameters.append({'df':df,'roughness':roughness,'viaScale':via_scale})
    parameters.append({})
    for field,values in {'viaCpPF':[.02,.20],'padScale':[.5,2.],'esdCpPF':[.10,.30],'capLScale':[.5,1.5]}.items():
        parameters.extend({field:v}for v in values)
    for channel_name in TARGETS:
        ch=next(c for c in base['channels']if c['name']==channel_name)
        necks=[[s for s in segments(leg)if s['widthMm']<.1]for leg in ch['conductors']]
        pitch=min(LineString([s['from'].values(),s['to'].values()]).distance(LineString([q['from'].values(),q['to'].values()]))for s in necks[0]for q in segments(ch['conductors'][1])if s['layer']==q['layer'])
        finite_rows=[];scenario_rows=[]
        for coupling,p in [('isolated',None),('closest_spacing',pitch)]:
            selected={name:section(width,p)for name,width in [('current',.0762),('widened',.095)]}
            lengths=[sum(s['lengthMm']for s in n)for n in necks]
            finite_pair={name:finite(ch,lengths,sec,normal,normal)for name,sec in selected.items()}
            finite_rows.append({'coupling':coupling,'centerPitchMm':p,**finite_pair})
            for name,m in contexts.items():
                sec=selected[name];m['neck_cases']['isolated_3mil_line']=(sec['impedance_ohm'],sec['effective_er'])
            for index,param in enumerate(parameters):
                pair={};networks={}
                for name,m in contexts.items():
                    cc=next(c for c in geometries[name]['channels']if c['name']==channel_name);geo=next(x for x in m['geometry']if x['name']==channel_name)
                    value,network=evaluate(m,cc,geo,**param);pair[name]=value;networks[name]=network
                    for leg in cc['conductors']:
                        leg_s,_,_=conductor(m,cc,leg,geo,**param)
                        max_passivity=max(max_passivity,float(np.max(np.linalg.svd(leg_s,compute_uv=False))))
                        max_reciprocity=max(max_reciprocity,float(np.max(abs(leg_s[:,0,1]-leg_s[:,1,0]))))
                    if not param:
                        old=sum(m['conductor'](cc,leg,geo,.02,1.5,'isolated_3mil_line',1.,1.,.08)[0]for leg in cc['conductors'])/2
                        err=float(np.max(abs(old-network)));assert err<1e-12
                        checks.append({'name':channel_name+' '+name+' '+coupling+' historic model reproduction','maximumComplexError':err,'passed':True})
                m=contexts['current'];f=m['F'];band=(f>=1e9)&(f<=12e9)
                il0=-m['db'](networks['current'][:,1,0]);il1=-m['db'](networks['widened'][:,1,0])
                reflected0=abs(networks['current'][:,0,0])**2;reflected1=abs(networks['widened'][:,0,0])**2
                row={'channel':channel_name,'coupling':coupling,'parameters':param,**pair,'insertionLossChangeAtNyquistDB':pair['widened']['insertionLossDB']-pair['current']['insertionLossDB'],'returnLossChangeAtNyquistDB':pair['widened']['returnLossDB']-pair['current']['returnLossDB'],'reflectionPowerChangeAtNyquistPercentagePoints':100*(pair['widened']['reflectedPowerFraction']-pair['current']['reflectedPowerFraction']),'maximumInsertionLossIncrease1To12GHzDB':float(np.max((il1-il0)[band])),'maximumReflectedPowerIncrease1To12GHzPercentagePoints':float(100*np.max((reflected1-reflected0)[band]))}
                scenario_rows.append(row);all_scenarios.append(row)
                if not param:
                    key=channel_name+'__'+coupling
                    curves[key+'__current']=networks['current'];curves[key+'__widened']=networks['widened']
                    for name,m in contexts.items():
                        cc=next(c for c in geometries[name]['channels']if c['name']==channel_name);geo=next(x for x in m['geometry']if x['name']==channel_name)
                        ts=[conductor(m,cc,leg,geo)[0][:,1,0]for leg in cc['conductors']]
                        skew=np.unwrap(np.angle(ts[0]/ts[1]))/(2*np.pi*f)*1e12
                        pair[name]['phaseDelaySkewAtNyquistPS']=float(np.interp(ch['nyquistGHz']*1e9,f,abs(skew)))
                        pair[name]['maximumPhaseDelaySkew1To12GHzPS']=float(np.max(abs(skew[band])))
            print('paired',channel_name,coupling,len(parameters),'scenarios',flush=True)
        rows.append({'channel':channel_name,'nyquistGHz':ch['nyquistGHz'],'neckLengthsMm':[sum(s['lengthMm']for s in n)for n in necks],'minimumMateCenterPitchMm':pitch,'finiteNeckOnly':finite_rows,'nominalComponentScenarios':[r for r in scenario_rows if not r['parameters']],
                     'pairedSensitivity':{'caseCount':len(scenario_rows),'insertionLossChangeAtNyquistDB':[min(r['insertionLossChangeAtNyquistDB']for r in scenario_rows),max(r['insertionLossChangeAtNyquistDB']for r in scenario_rows)],'returnLossChangeAtNyquistDB':[min(r['returnLossChangeAtNyquistDB']for r in scenario_rows),max(r['returnLossChangeAtNyquistDB']for r in scenario_rows)],'maximumInsertionLossIncrease1To12GHzDB':max(r['maximumInsertionLossIncrease1To12GHzDB']for r in scenario_rows),'maximumReflectedPowerIncrease1To12GHzPercentagePoints':max(r['maximumReflectedPowerIncrease1To12GHzPercentagePoints']for r in scenario_rows)}})

    clock=[]
    for name,m in contexts.items():
        rc=copy.deepcopy(geometries[name]['referenceClock']);cc={'name':'REFCLK','bus':'referenceClock','direction':'RX','nyquistGHz':.1,'conductors':rc['conductors']}
        for leg in cc['conductors']:leg['components']=[]
        legs=cc['conductors'];pv,nv=[[v for stage in leg['stages']for v in stage['vias']]for leg in legs]
        geo={'viaProxies':[{'twoWireHomogeneousProxyZdiffOhm':float(120/np.sqrt(4.5)*np.arccosh(math.hypot(a['x']-b['x'],a['y']-b['y'])/((a['hole_diameter']+b['hole_diameter'])/2+.04)))}for a,b in zip(pv,nv)]}
        sec=section(.0762 if name=='current'else .095);m['neck_cases']['isolated_3mil_line']=(sec['impedance_ohm'],sec['effective_er'])
        ts=[conductor(m,cc,leg,geo)[0]for leg in legs];network=sum(ts)/2;f=m['F'];band=(f>=1e8)&(f<=3e9)
        skew=np.unwrap(np.angle(ts[0][:,1,0]/ts[1][:,1,0]))/(2*np.pi*f)*1e12
        clock.append({'version':name,'maximumPhaseDelaySkew0p1To3GHzPS':float(np.max(abs(skew[band]))),'atGHz':{str(hz):{'insertionLossDB':float(np.interp(hz*1e9,f,-m['db'](network[:,1,0]))),'returnLossDB':float(np.interp(hz*1e9,f,-m['db'](network[:,0,0]))),'phaseDelaySkewPS':float(np.interp(hz*1e9,f,abs(skew)))}for hz in [.1,1.,3.]},'scope':'Independent-leg matched-port PCB proxy only. Driver/load, resistor mounting, mixed-mode coupling and clock jitter not established.'})

    st={e['source_trace_id']:e for e in before if e['type']=='source_trace'}
    xo=next(e for e in before if e['type']=='pcb_trace'and st.get(e.get('source_trace_id'),{}).get('name')=='CLOCK_XO_BRIDGE')
    xo_length=sum(math.hypot(a['x']-b['x'],a['y']-b['y'])for a,b in zip(xo['route'],xo['route'][1:])if a.get('width')==.0762 and a['route_type']==b['route_type']=='wire'and a['layer']==b['layer'])
    cp=[]
    for width in [.0762,.095]:
        r=section(width);cp.append(r['capacitance_F_per_m']*xo_length*.001*1e12)
    checks.extend([{'name':'All paired leg networks passive','maximumSingularValue':max_passivity,'passed':max_passivity<=1.00001},{'name':'All paired leg networks reciprocal','maximumComplexDifference':max_reciprocity,'passed':max_reciprocity<1e-8}])
    assert all(c['passed']for c in checks)
    result={'createdUTC':datetime.datetime.now(datetime.timezone.utc).isoformat(),'currentSourceSha256':digest(before_file),'widenedSourceSha256':digest(after_file),'stackupCode':stack['code'],'stackupSha256':digest(out/'current/selected.json'),'scope':'Paired finite-neck lossless and component-aware passive network sensitivity on the actual frozen current routes. Same materials, components, route centers and vias in each pair. Fresh width-dependent cross-sections at the current selected stackup.','full3DExtraction':False,'eyeOrBERComputed':False,'complianceVerified':False,'productionFilesChanged':False,'changedTraceIds':changed,'channels':rows,'referenceClock':clock,'crystalXO':{'changedLengthMm':xo_length,'isolatedUniformTraceCapacitancePF':cp,'addedCapacitancePF':cp[1]-cp[0],'scope':'Isolated quasi-static line estimate excludes BGA-neighbor fields and mask-opening changes. No crystal motional/load model or startup/frequency prediction.'},'numericalChecks':checks,'limitations':['The closest-spacing and isolated cases are sensitivity scenarios, not rigorous EM bounds. Actual necks bend/diverge and run beside BGA lands.','Changed neighboring BGA mask openings and their local fields are not modeled by the uniform sections or lumped pad loading.','Independent odd-mode legs do not establish actual crosstalk or differential-to-common conversion.','Package/die and connector internals are absent. RX coupling capacitor uses a same-package TX model proxy; vendor capacitor models are extrapolated above 6 GHz.','Material loss, roughness, via impedance/loading, pad capacitance and ESD parasitics retain assumed sensitivities. No numerical scenario range is a statistical confidence interval.','Numerical controls validate the software and chosen model family; they do not establish fabrication yield or a working USB4/PCIe link.'],'inputSha256':{str(p.relative_to(ROOT)):digest(p)for p in [Path(__file__),MODEL,ROOT/'simulations/channel-si/focused_loss_loading.py',ROOT/'simulations/channel-si/focused_neck_risk.py',ROOT/'simulations/pcie-tx/cross_section.py',before_file,after_file]}}
    save(out/'results.json',result);save(out/'paired-scenarios.json',all_scenarios)
    np.savez_compressed(out/'paired-curves.npz',frequencyHz=contexts['current']['F'],**curves)
    print(json.dumps({'channels':[{k:r[k]for k in ['channel','pairedSensitivity']}for r in rows],'referenceClock':clock,'crystalXO':result['crystalXO']},indent=2),flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--before',type=Path,required=True);p.add_argument('--after',type=Path,required=True);p.add_argument('--output-root',type=Path,required=True)
    main(p.parse_args())
