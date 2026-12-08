CC=bcc
AS=as86
LD=ld86
QEMU=qemu-system-i386

.PHONY: all clean run

all: floppya.img

bootload.bin: bootload.asm
	$(AS) -o bootload.o bootload.asm
	$(LD) -d -o bootload.bin bootload.o

kernel.bin: kernel.c kernel.asm
	$(CC) -ansi -c -o kernel_c.o kernel.c
	$(AS) -o kernel_asm.o kernel.asm
	$(LD) -d -o kernel.bin kernel_c.o kernel_asm.o

userlib.o: userlib.asm
	$(AS) -o userlib.o userlib.asm

shell.bin: shell.c userlib.o
	$(CC) -ansi -c -o shell_c.o shell.c
	$(LD) -d -o shell.bin shell_c.o userlib.o

number.bin: number.c userlib.o
	$(CC) -ansi -c -o number_c.o number.c
	$(LD) -d -o number.bin number_c.o userlib.o

letter.bin: letter.c userlib.o
	$(CC) -ansi -c -o letter_c.o letter.c
	$(LD) -d -o letter.bin letter_c.o userlib.o

tstpr2.bin: tstpr2.c userlib.o
	$(CC) -ansi -c -o tstpr2_c.o tstpr2.c
	$(LD) -d -o tstpr2.bin tstpr2_c.o userlib.o

floppya.img: bootload.bin kernel.bin shell.bin number.bin letter.bin tstpr2.bin build_image.sh
	sh build_image.sh

run: floppya.img
	$(QEMU) -fda floppya.img -boot a -display curses

clean:
	rm -f *.o *.bin floppya.img
