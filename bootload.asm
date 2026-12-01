;bootload.asm
;Loads the kernel from the second sector and starts execution.
.global _main
_main:
        mov ax,#0x1000
        mov es,ax
        mov bx,#0
        mov ah,#2
        mov al,#20
        mov ch,#0
        mov cl,#2
        mov dh,#0
        mov dl,#0
        int 0x13
        jc boot_error
        jmp #0x1000:#0

boot_error:
        mov ah,#0x0e
        mov al,#0x45
        mov bh,#0
        mov bl,#7
        int 0x10
hang:
        jmp hang

.org 510
.byte 0x55
.byte 0xaa
