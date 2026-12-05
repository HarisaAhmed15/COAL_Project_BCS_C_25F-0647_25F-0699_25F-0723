; =============================================================================
; FILE: irq.inc
;
; KEYBOARD, TIMER AND SOUND. Notices which keys are held, keeps the game
; running at a steady 30 frames per second, and makes the beeps.
; =============================================================================

; -----------------------------------------------------------------------------
; InstallInterrupts
;   What it does: Plugs in our own keyboard and timer handlers.
;   Needs:  None
;   Result: irq_installed = 1
; -----------------------------------------------------------------------------
InstallInterrupts:
    push ax
    push bx
    push dx
    push es

    ; Save original Keyboard vector (INT 09h)
    mov  ax, 3509h
    int  21h
    mov  [old_int09_off], bx
    mov  [old_int09_seg], es

    ; Save original Timer vector (INT 08h)
    mov  ax, 3508h
    int  21h
    mov  [old_int08_off], bx
    mov  [old_int08_seg], es

    cli

    ; Install custom Keyboard ISR (INT 09h)
    mov  dx, KeyboardISR
    mov  ax, 2509h
    int  21h

    ; Install custom Timer ISR (INT 08h)
    mov  dx, TimerISR
    mov  ax, 2508h
    int  21h

    ; Program PIT 8253 Channel 0 (Mode 3, lobyte/hibyte) for ~30 Hz
    mov  al, 36h
    out  43h, al
    mov  ax, PIT_DIVISOR_30HZ
    out  40h, al                    ; Low byte of divisor
    mov  al, ah
    out  40h, al                    ; High byte of divisor

    mov  word [timer_ticks], 0
    mov  word [last_tick], 0
    mov  word [pit_accum], 0
    mov  byte [irq_installed], 1

    sti

    pop  es
    pop  dx
    pop  bx
    pop  ax
    ret

; -----------------------------------------------------------------------------
; UninstallInterrupts
;   What it does: Puts the original keyboard and timer handlers back.
;   Needs:  None
;   Result: irq_installed = 0
; -----------------------------------------------------------------------------
UninstallInterrupts:
    push ax
    push dx

    cmp  byte [irq_installed], 0
    je   .done

    call StopSound

    cli

    ; Restore PIT Channel 0 default divisor (0000h = 65536 -> 18.2065 Hz)
    mov  al, 36h
    out  43h, al
    xor  al, al
    out  40h, al
    out  40h, al

    ; Restore original Timer vector (INT 08h)
    push ds
    mov  dx, [old_int08_off]
    mov  ds, [old_int08_seg]
    mov  ax, 2508h
    int  21h
    pop  ds

    ; Restore original Keyboard vector (INT 09h)
    push ds
    mov  dx, [old_int09_off]
    mov  ds, [old_int09_seg]
    mov  ax, 2509h
    int  21h
    pop  ds

    mov  byte [irq_installed], 0

    sti

.done:
    pop  dx
    pop  ax
    ret

; -----------------------------------------------------------------------------
; KeyboardISR
;   What it does: Runs automatically whenever a key is pressed or released.
;   Needs:  Hardware IRQ1 (port 60h)
;   Result: Updates key_state[code] and key_pressed[code]
; -----------------------------------------------------------------------------
KeyboardISR:
    push ax
    push bx
    push ds

    ; Ensure DS points to our .COM code/data segment
    push cs
    pop  ds

    in   al, 60h                    ; Read keyboard scan code

    ; Ignore extended arrow prefix bytes (E0h / E1h)
    cmp  al, 0E0h
    je   .send_eoi
    cmp  al, 0E1h
    je   .send_eoi

    ; Bit 7 set means key release (break code)
    test al, 80h
    jnz  .key_release

    ; Key press (make code): record held state and edge-triggered press
    xor  bh, bh
    mov  bl, al
    cmp  byte [key_state + bx], 0
    jne  .already_held
    mov  byte [key_pressed + bx], 1
.already_held:
    mov  byte [key_state + bx], 1
    jmp  short .send_eoi

.key_release:
    and  al, 7Fh                    ; Clear release bit 7
    xor  bh, bh
    mov  bl, al
    mov  byte [key_state + bx], 0

.send_eoi:
    mov  al, 20h                    ; Non-specific End-Of-Interrupt to PIC1
    out  20h, al

    pop  ds
    pop  bx
    pop  ax
    iret

; -----------------------------------------------------------------------------
; TimerISR
;   What it does: Runs automatically 30 times a second and counts the ticks.
;   Needs:  Hardware IRQ0
;   Result: Increments timer_ticks
; -----------------------------------------------------------------------------
TimerISR:
    push ax
    inc  word [cs:timer_ticks]
    add  word [cs:pit_accum], PIT_DIVISOR_30HZ
    jc   .chain_bios

    mov  al, 20h                    ; Send EOI when not chaining to BIOS
    out  20h, al
    pop  ax
    iret

.chain_bios:
    pop  ax
    jmp  far [cs:old_int08_off]     ; BIOS INT 08h updates clock, sends EOI, IRETs

; -----------------------------------------------------------------------------
; WaitNextTick
;   What it does: Waits for the next tick so the game never runs too fast.
;   Needs:  None
;   Result: Updates last_tick to match timer_ticks
; -----------------------------------------------------------------------------
WaitNextTick:
    push ax
    sti                             ; Ensure timer IRQ0 can fire
    mov  ax, [last_tick]
.wait_loop:
    cmp  ax, [timer_ticks]
    je   .wait_loop
    mov  ax, [timer_ticks]
    mov  [last_tick], ax
    pop  ax
    ret

; -----------------------------------------------------------------------------
; ClearKeyPressed
;   What it does: Forgets the 'just pressed' keys before the next frame.
;   Needs:  None
;   Result: key_pressed[0..127] = 0
; -----------------------------------------------------------------------------
ClearKeyPressed:
    push ax
    push cx
    push di
    push es

    push ds
    pop  es
    mov  di, key_pressed
    xor  ax, ax
    mov  cx, 64                     ; 64 words = 128 bytes
    cld
    rep  stosw

    pop  es
    pop  di
    pop  cx
    pop  ax
    ret

; -----------------------------------------------------------------------------
; PlaySound
;   What it does: Starts a beep on the PC speaker.
;   Needs:  [bp+8] = initial PIT divisor (word)
;            [bp+6] = per-frame divisor delta (signed word)
;            [bp+4] = duration in frames (word, low byte used)
;   Result: Updates sfx_* state and enables PC speaker
; -----------------------------------------------------------------------------
PlaySound:
    push bp
    mov  bp, sp
    push ax

    mov  ax, [bp+8]
    mov  [sfx_cur_div], ax
    mov  ax, [bp+6]
    mov  [sfx_freq_step], ax
    mov  al, [bp+4]
    mov  [sfx_timer], al

    ; Program PIT Channel 2 square wave
    mov  al, 0B6h
    out  43h, al
    mov  ax, [sfx_cur_div]
    out  42h, al
    mov  al, ah
    out  42h, al

    ; Enable speaker gate (bits 0 and 1 of port 61h)
    in   al, 61h
    or   al, 03h
    out  61h, al

    pop  ax
    pop  bp
    ret  6

; -----------------------------------------------------------------------------
; UpdateSound
;   What it does: Slides the beep's pitch and stops it when its time is up.
;   Needs:  None
;   Result: Updates sfx_timer and speaker pitch
; -----------------------------------------------------------------------------
UpdateSound:
    push ax

    cmp  byte [sfx_timer], 0
    je   .done

    dec  byte [sfx_timer]
    jz   .turn_off

    mov  ax, [sfx_cur_div]
    add  ax, [sfx_freq_step]
    cmp  ax, 120                    ; Clamp minimum divisor (avoid inaudible high pitch)
    jb   .done
    cmp  ax, 20000                  ; Clamp maximum divisor
    ja   .done
    mov  [sfx_cur_div], ax
    out  42h, al
    mov  al, ah
    out  42h, al
    jmp  short .done

.turn_off:
    call StopSound

.done:
    pop  ax
    ret

; -----------------------------------------------------------------------------
; StopSound
;   What it does: Turns the speaker off.
;   Needs:  None
;   Result: sfx_timer = 0
; -----------------------------------------------------------------------------
StopSound:
    push ax
    in   al, 61h
    and  al, 0FCh
    out  61h, al
    mov  byte [sfx_timer], 0
    pop  ax
    ret
