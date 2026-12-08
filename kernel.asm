;kernel.asm
; Margaret Black-style assembly support plus Project E timer routines.

.global _putInMemory
.global _interrupt
.global _makeInterrupt21
.global _launchProgram
.global _makeTimerInterrupt
.global _returnFromTimer
.global _initializeProgram
.global _setKernelDataSegment
.global _restoreDataSegment
.global _disableInterrupts
.global _enableKernelInterrupts
.extern _handleInterrupt21
.extern _handleTimerInterrupt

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

_interrupt:
        push bp
        mov bp,sp
        mov ax,[bp+4]
        push ds
        mov bx,cs
        mov ds,bx
        mov es,bx
        mov si,#intr
        mov [si+1],al
        pop ds
        mov ax,[bp+6]
        mov bx,[bp+8]
        mov cx,[bp+10]
        mov dx,[bp+12]
intr:
        int #0x00
        mov ah,#0
        pop bp
        ret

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

_launchProgram:
        mov bp,sp
        mov bx,[bp+2]
        mov ax,cs
        mov ds,ax
        mov si,#jump
        mov [si+3],bx
        mov ds,bx
        mov ss,bx
        mov es,bx
        mov sp,#0xfff0
        mov bp,#0xfff0
jump:
        jmp #0x0000:0x0000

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
        mov ax,#0xff
        out #0x40,al
        mov ax,#0xff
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
        mov ax,#0
        push cx
        push bx
        call _handleTimerInterrupt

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

_setKernelDataSegment:
        push ds
        mov ax,#0x1000
        mov ds,ax
        pop ax
        ret

_restoreDataSegment:
        push bp
        mov bp,sp
        mov ax,[bp+4]
        mov ds,ax
        pop bp
        ret

_disableInterrupts:
        cli
        ret

_enableKernelInterrupts:
        sti
        ret
