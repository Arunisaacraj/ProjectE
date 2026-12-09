; Arun Isaac Raj - userlib.asm - Project E user system calls

        .global _syscall
        .global _enableInterrupts

;void syscall(int AX, int BX, int CX, int DX)
_syscall:
        push bp
        mov bp,sp
        mov ax,[bp+4]
        mov bx,[bp+6]
        mov cx,[bp+8]
        mov dx,[bp+10]
        int #0x21
        pop bp
        ret

_enableInterrupts:
        sti
        ret
