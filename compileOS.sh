#!/bin/sh

# Compile the Project E operating system and build floppya.img.
set -e

as86 -o bootload.o bootload.asm
ld86 -d -o bootload.bin bootload.o

bcc -ansi -c -o kernel_c.o kernel.c
as86 -o kernel_asm.o kernel.asm
ld86 -d -o kernel.bin kernel_c.o kernel_asm.o

as86 -o userlib.o userlib.asm

bcc -ansi -c -o shell_c.o shell.c
ld86 -d -o shell.bin shell_c.o userlib.o

bcc -ansi -c -o number_c.o number.c
ld86 -d -o number.bin number_c.o userlib.o

bcc -ansi -c -o letter_c.o letter.c
ld86 -d -o letter.bin letter_c.o userlib.o

bcc -ansi -c -o tstpr2_c.o tstpr2.c
ld86 -d -o tstpr2.bin tstpr2_c.o userlib.o

python3 build_image.py
