; Experimental post-response PD trace for the exact ADT PDX image.
; No persistent RAM reservation. Only UART C001 is written by this code.
; IE/PSW/registers/page93 are restored; bank selector96 is never changed.
; UART output extends the PD interrupt handler. Timing is not calibrated.
;
; I record payload: TX length, raw TX status, RX prefix6, TX prefix22.
; E record payload: RX prefix6, TX length, TX header2, TX status, parserAD6.
; Framing: CR LF @PD28{I|E}: HEX * CRC8 CR LF.
; CRC8 polynomial07/init0 covers the kind ASCII byte and payload bytes.

        .module pd_trace
        .area TRACE (ABS,CODE)

; E172 replaces MOV R7,#1 / RET with LJMP here.
        .org 0xe900
trace_identity:
        push 0xa8
        clr 0xaf
        push 0xd0
        push 0xe0
        mov a,0x81
        clr c
        subb a,#0xd0
        jc identity_stack_ok
        ljmp identity_short_exit
identity_stack_ok:
        push 0xf0
        push 0x82
        push 0x83
        push 0x93
        mov 0xd0,#0
        push 0x00
        push 0x01
        push 0x02
        push 0x03
        push 0x04
        push 0x05
        push 0x06
        push 0x07
        mov a,0x93
        jnz identity_skip
        mov dptr,#0xe420
        movx a,@dptr
        anl a,#0x1f
        cjne a,#0x0f,identity_skip
        inc dptr
        movx a,@dptr
        jb 0xe7,identity_skip
        anl a,#0x70
        jz identity_skip
        inc dptr
        movx a,@dptr
        anl a,#0x1f
        cjne a,#1,identity_skip
        inc dptr
        inc dptr
        movx a,@dptr
        jnz identity_skip
        inc dptr
        movx a,@dptr
        cjne a,#0xff,identity_skip
        sjmp identity_record
identity_skip:
        ljmp identity_restore
identity_record:
        mov a,#0x49
        lcall frame_begin
        jc identity_restore
        mov r0,#0x03
        mov r1,#0xe4
        mov r2,#1
        lcall send_segment
        jc identity_restore
        mov r0,#0x1c
        mov r1,#0xe4
        mov r2,#1
        lcall send_segment
        jc identity_restore
        lcall rx_pointer
        jc identity_restore
        mov r2,#6
        lcall send_segment
        jc identity_restore
        mov r0,#0x20
        mov r1,#0xe4
        mov r2,#22
        lcall send_segment
        jc identity_restore
        lcall frame_end
identity_restore:
        pop 0x07
        pop 0x06
        pop 0x05
        pop 0x04
        pop 0x03
        pop 0x02
        pop 0x01
        pop 0x00
        pop 0x93
        pop 0x83
        pop 0x82
        pop 0xf0
identity_short_exit:
        pop 0xe0
        pop 0xd0
        pop 0xa8
        mov r7,#1
        ret

; 84F2 replaces LJMP8703 with LJMP here, after9D67 returns.
        .org 0xea00
trace_enter_usb:
        push 0xa8
        clr 0xaf
        push 0xd0
        push 0xe0
        mov a,0x81
        clr c
        subb a,#0xd0
        jc enter_stack_ok
        ljmp enter_short_exit
enter_stack_ok:
        push 0xf0
        push 0x82
        push 0x83
        push 0x93
        mov 0xd0,#0
        push 0x00
        push 0x01
        push 0x02
        push 0x03
        push 0x04
        push 0x05
        push 0x06
        push 0x07
        mov a,0x93
        jnz enter_restore
        mov a,#0x45
        lcall frame_begin
        jc enter_restore
        lcall rx_pointer
        jc enter_restore
        mov r2,#6
        lcall send_segment
        jc enter_restore
        mov r0,#0x03
        mov r1,#0xe4
        mov r2,#1
        lcall send_segment
        jc enter_restore
        mov r0,#0x20
        mov r1,#0xe4
        mov r2,#2
        lcall send_segment
        jc enter_restore
        mov r0,#0x1c
        mov r1,#0xe4
        mov r2,#1
        lcall send_segment
        jc enter_restore
        mov r0,#0xd6
        mov r1,#0x0a
        mov r2,#1
        lcall send_segment
        jc enter_restore
        lcall frame_end
enter_restore:
        pop 0x07
        pop 0x06
        pop 0x05
        pop 0x04
        pop 0x03
        pop 0x02
        pop 0x01
        pop 0x00
        pop 0x93
        pop 0x83
        pop 0x82
        pop 0xf0
enter_short_exit:
        pop 0xe0
        pop 0xd0
        pop 0xa8
        ljmp 0x8703

        .org 0xeb00
; R1:R0 = E440 + 32*AED. Reject an index outside the16-slot maximum.
rx_pointer:
        mov dptr,#0x0aed
        movx a,@dptr
        clr c
        subb a,#16
        jnc rx_bad
        movx a,@dptr
        mov 0xf0,#32
        mul ab
        add a,#0x40
        mov r0,a
        mov a,0xf0
        addc a,#0xe4
        mov r1,a
        clr c
        ret
rx_bad:
        setb c
        ret

; Each byte is loaded from its original address; no receive-buffer advance.
send_segment:
        mov 0x82,r0
        mov 0x83,r1
        movx a,@dptr
        inc dptr
        mov r0,0x82
        mov r1,0x83
        lcall emit_byte
        jc segment_done
        djnz r2,send_segment
segment_done:
        ret

emit_byte:
        mov r7,a
        lcall crc_update
        mov a,r7
        ljmp hex_raw

; CRC8 over kind+payload; UART and hex printing do not update it.
crc_update:
        xrl a,r3
        mov r3,a
        mov r5,#8
crc_bit:
        mov a,r3
        add a,0xe0
        mov r3,a
        jnc crc_next
        xrl a,#7
        mov r3,a
crc_next:
        djnz r5,crc_bit
        ret

hex_raw:
        mov r7,a
        swap a
        anl a,#15
        lcall nibble
        jc hex_done
        mov a,r7
        anl a,#15
        ljmp nibble
hex_done:
        ret
nibble:
        cjne a,#10,nibble_compare
nibble_compare:
        jc decimal_digit
        add a,#7
decimal_digit:
        add a,#0x30
        ljmp putc

frame_begin:
        mov r7,a
        mov r3,#0
        lcall crc_update
        mov a,#13
        lcall putc
        jc begin_done
        mov a,#10
        lcall putc
        jc begin_done
        mov a,#0x40
        lcall putc
        jc begin_done
        mov a,#0x50
        lcall putc
        jc begin_done
        mov a,#0x44
        lcall putc
        jc begin_done
        mov a,#0x32
        lcall putc
        jc begin_done
        mov a,#0x38
        lcall putc
        jc begin_done
        mov a,r7
        lcall putc
        jc begin_done
        mov a,#0x3a
        lcall putc
begin_done:
        ret

frame_end:
        mov a,#0x2a
        lcall putc
        jc end_done
        mov a,r3
        lcall hex_raw
        jc end_done
        mov a,#13
        lcall putc
        jc end_done
        mov a,#10
        ljmp putc
end_done:
        ret

; Match the stock E6C9 sampled idle predicates before each UART byte.
; Abort the record after at most8192 polling passes; no timer is changed.
; The timeout is an instruction bound, not a measured wall-clock limit.
putc:
        mov r4,a
        mov r5,#0
        mov r6,#32
uart_wait:
        mov dptr,#0xc006
        movx a,@dptr
        anl a,#0x1f
        cjne a,#0x10,uart_busy
        mov dptr,#0xc00e
        movx a,@dptr
        anl a,#7
        jnz uart_busy
        mov dptr,#0xc001
        mov a,r4
        movx @dptr,a
        clr c
        ret
uart_busy:
        djnz r5,uart_wait
        djnz r6,uart_wait
        setb c
        ret
