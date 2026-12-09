CC=bcc
AS=as86
LD=ld86
NASM=nasm

.PHONY: all clean run

all: floppya.img

bootload.bin: bootload.asm
	$(NASM) -f bin -o bootload.bin bootload.asm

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

floppya.img: bootload.bin kernel.bin shell.bin number.bin letter.bin tstpr2.bin diskc.base.img loadFile.c
	cp diskc.base.img diskc.img
	dd if=bootload.bin of=diskc.img bs=512 count=1 conv=notrunc status=none
	gcc -Wall -Wextra -o loadFile loadFile.c
	./loadFile kernel.bin
	./loadFile shell.bin
	./loadFile number.bin
	./loadFile letter.bin
	./loadFile tstpr2.bin
	cp diskc.img floppya.img

run: floppya.img
	java -jar simulator.jar

clean:
	rm -f *.o *.bin loadFile diskc.img floppya.img
