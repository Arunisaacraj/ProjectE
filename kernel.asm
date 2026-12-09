; Arun Isaac Raj - kernel.asm - Project E timer process support

        .global _putInMemory
        .global _interrupt
        .global _makeInterrupt21
        .global _makeTimerInterrupt
        .global _returnFromTimer
        .global _initializeProgram
        .global _setKernelDataSegment
        .global _restoreDataSegment
        .extern _handleInterrupt21
        .extern _handleTimerInterrupt

;void putInMemory(int segment, int address, char character)
_putInMemory:
        push bp
        mov bp,sp
        push ds
        mov ax,[bp+4]
        mov si,[bp+6]
        mov cl,[bp+8]
        mov ds,ax
        mov [si],cl
        pop ds
        pop bp
        ret

;int interrupt(int number, int AX, int BX, int CX, int DX)
_interrupt:
        push bp
        mov bp,sp
        mov ax,[bp+4]
        push ds
        mov bx,cs
        mov ds,bx
        mov si,#intr
        mov [si+1],al
        pop ds
        mov ax,[bp+6]
        mov bx,[bp+8]
        mov cx,[bp+10]
        mov dx,[bp+12]
intr:   int #0x00
        mov ah,#0
        pop bp
        ret

;void makeInterrupt21()
_makeInterrupt21:
        mov dx,#_interrupt21ServiceRoutine
        push ds
        mov ax,#0
        mov ds,ax
        mov si,#0x84
        mov ax,cs
        mov [si+2],ax
        mov [si],dx
        pop ds
        ret

_interrupt21ServiceRoutine:
        push dx
        push cx
        push bx
        push ax
        sti
        call _handleInterrupt21
        add sp,#2
        pop bx
        pop cx
        pop dx
        iret

;void makeTimerInterrupt()
_makeTimerInterrupt:
        cli
        mov dx,#timer_ISR
        push ds
        mov ax,#0
        mov ds,ax
        mov si,#0x20
        mov ax,cs
        mov [si+2],ax
        mov [si],dx
        pop ds

        mov al,#0x36
        out #0x43,al
        mov ax,#0x00FF
        out #0x40,al
        mov ax,#0x00FF
        out #0x40,al
        sti
        ret

timer_ISR:
        cli
        push bx
        push cx
        push dx
        push si
        push di
        push bp
        push ax
        push ds
        push es

        mov al,#0x20
        out #0x20,al

        mov bx,ss
        mov cx,sp

        mov ax,#0x1000
        mov ds,ax
        mov es,ax
        mov ss,ax
        mov ax,#0xdff0
        mov sp,ax
        mov bp,ax

        push cx
        push bx
        call _handleTimerInterrupt

;void returnFromTimer(int segment, int sp)
_returnFromTimer:
        pop ax
        pop bx
        pop cx

        pop ax
        pop ax
        pop ax
        pop ax
        pop ax
        pop ax
        pop ax

        mov sp,cx
        mov ss,bx

        pop es
        pop ds
        pop ax
        pop bp
        pop di
        pop si
        pop dx
        pop cx
        pop bx
        sti
        iret

;void initializeProgram(int segment)
_initializeProgram:
        push bp
        mov bp,sp
        mov bx,[bp+4]

        mov cx,sp
        mov dx,ss
        mov ax,#0xff18
        mov sp,ax
        mov ss,bx

        mov ax,#0
        push ax
        mov ax,bx
        push ax
        mov ax,#0
        push ax
        push ax
        push ax
        push ax
        push ax
        push ax
        push ax
        mov ax,bx
        push ax
        push ax

        mov sp,cx
        mov ss,dx
        pop bp
        ret

;int setKernelDataSegment()
_setKernelDataSegment:
        push ds
        mov ax,#0x1000
        mov ds,ax
        mov es,ax
        pop ax
        ret

;void restoreDataSegment(int segment)
_restoreDataSegment:
        push bp
        mov bp,sp
        mov ax,[bp+4]
        mov ds,ax
        mov es,ax
        pop bp
        ret
