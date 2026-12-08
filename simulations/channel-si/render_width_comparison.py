"""Render the paired engineering comparison; no production edits."""
from pathlib import Path
import argparse, html, json
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

def main(root):
    report=json.loads((root/'results.json').read_text())
    curves=np.load(root/'paired-curves.npz');f=curves['frequencyHz']/1e9;band=(f>=1)&(f<=12)
    fig,axes=plt.subplots(3,2,figsize=(11,9),layout='constrained')
    table=[]
    for row,ch in enumerate(report['channels']):
        for coupling,style in [('isolated','-'),('closest_spacing','--')]:
            for version,color in [('current','#3a617e'),('widened','#bb542b')]:
                s=curves[ch['channel']+'__'+coupling+'__'+version]
                label=version+' / '+coupling.replace('_',' ')
                axes[row,0].plot(f[band],-20*np.log10(np.maximum(abs(s[band,1,0]),1e-15)),style,color=color,label=label)
                axes[row,1].plot(f[band],100*abs(s[band,0,0])**2,style,color=color,label=label)
        for ax in axes[row]:
            ax.axvline(ch['nyquistGHz'],color='#777777',ls=':',lw=1)
            ax.axvspan(6,12,color='#aaaaaa',alpha=.09)
            ax.set(xlim=(1,12),xlabel='Frequency (GHz)');ax.grid(alpha=.2)
        axes[row,0].set(title=ch['channel']+' — insertion loss',ylabel='Loss (dB; lower is better)')
        axes[row,1].set(title=ch['channel']+' — input reflection',ylabel='Reflected power (%)')
        for c in ch['nominalComponentScenarios']:
            b,a=c['current'],c['widened']
            table.append(f"<tr><td>{ch['channel']}</td><td>{c['coupling'].replace('_',' ')}</td><td>{ch['nyquistGHz']} GHz</td><td>{b['insertionLossDB']:.3f} → {a['insertionLossDB']:.3f}</td><td>{100*b['reflectedPowerFraction']:.3f} → {100*a['reflectedPowerFraction']:.3f}</td><td>{b['phaseDelaySkewAtNyquistPS']:.4f} → {a['phaseDelaySkewAtNyquistPS']:.4f}</td></tr>")
    axes[0,0].legend(fontsize=7)
    fig.suptitle('Current 0.0762 mm vs widened 0.095 mm BGA necks\nNominal component-network proxies; shaded band extrapolates capacitor data beyond 6 GHz',fontsize=11)
    fig.savefig(root/'comparison.png',dpi=170);plt.close(fig)
    controls=report['numericalChecks']
    limits=''.join('<li>'+html.escape(s)+'</li>'for s in report['limitations'])
    page='''<!doctype html><meta charset="utf-8"><title>Flamingo trace-width comparison</title>
<style>body{font:16px/1.5 system-ui,sans-serif;max-width:1120px;margin:36px auto;padding:0 20px;color:#17222c}h1{font-size:28px}h2{font-size:21px;margin-top:30px}table{border-collapse:collapse;width:100%;font-size:14px}th,td{padding:9px 11px;border-bottom:1px solid #dce1e5;text-align:left}th{background:#f0f3f6}img{max-width:100%;height:auto}.note{padding:15px;background:#fff2dc;border-left:4px solid #bf792a}code{overflow-wrap:anywhere}li{margin:7px 0}</style>
<h1>Current and widened BGA trace comparison</h1>
<p class="note">Engineering sensitivity comparison. The candidate has not replaced the production design. No full 3D channel, eye/BER or compliance pass is claimed.</p>
<p>The candidate changes eight short traces from 0.0762 to 0.095 mm and ten neighboring BGA mask openings to 1:1. Copper lands, centerlines, vias, components and paste apertures are preserved. The electrical models below do not capture the changed neighboring mask openings.</p>
<h2>Matched nominal scenarios</h2><p>The same component, material and via assumptions are used for each before/after pair. Lower insertion loss and reflected power are better. Both coupling assumptions are illustrative proxies, not physical bounds.</p>
<table><tr><th>Pair</th><th>Coupling proxy</th><th>Frequency</th><th>Insertion loss dB<br>current → widened</th><th>Reflected power %<br>current → widened</th><th>Phase-delay skew ps<br>current → widened</th></tr>'''+''.join(table)+'''</table>
<img src="comparison.png" alt="Paired insertion loss and reflected power plots">
<h2>Numerical controls</h2><p>'''+str(sum(c['passed']for c in controls))+' / '+str(len(controls))+''' controls passed, including equality of the nine unaffected data pairs, reproduction of the existing component model, passivity and reciprocity. Cross-sections were checked with two meshes and an expanded domain.</p>
<h2>Limits</h2><ul>'''+limits+'''</ul>
<h2>Inputs and reproducibility</h2><p>Current board SHA-256: <code>'''+report['currentSourceSha256']+'''</code><br>Widened board SHA-256: <code>'''+report['widenedSourceSha256']+'''</code><br>Stackup: '''+report['stackupCode']+'''</p><p>Full numeric results: <a href="results.json">results.json</a>; all paired scenarios: <a href="paired-scenarios.json">paired-scenarios.json</a>; cross-section convergence: <a href="cross-sections.json">cross-sections.json</a>.</p>'''
    (root/'report.html').write_text(page)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('root',type=Path);main(p.parse_args().root.resolve())
