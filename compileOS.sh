#!/bin/sh
set -eu

for tool in bcc as86 ld86 nasm gcc; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Required tool not found: $tool" >&2
        exit 1
    fi
done

cp diskc.base.img diskc.img

nasm -f bin -o bootload.bin bootload.asm
bcc -ansi -c -o kernel_c.o kernel.c
as86 -o kernel_asm.o kernel.asm
ld86 -d -o kernel.bin kernel_c.o kernel_asm.o

if [ "$(wc -c < kernel.bin)" -gt 5120 ]; then
    echo "Kernel exceeds 10-sector boot load area" >&2
    exit 1
fi

as86 -o userlib.o userlib.asm

bcc -ansi -c -o shell_c.o shell.c
ld86 -d -o shell.bin shell_c.o userlib.o

bcc -ansi -c -o number_c.o number.c
ld86 -d -o number.bin number_c.o userlib.o

bcc -ansi -c -o letter_c.o letter.c
ld86 -d -o letter.bin letter_c.o userlib.o

bcc -ansi -c -o tstpr2_c.o tstpr2.c
ld86 -d -o tstpr2.bin tstpr2_c.o userlib.o

dd if=bootload.bin of=diskc.img bs=512 count=1 conv=notrunc status=none

gcc -Wall -Wextra -o loadFile loadFile.c
./loadFile kernel.bin
./loadFile shell.bin
./loadFile number.bin
./loadFile letter.bin
./loadFile tstpr2.bin

cp diskc.img floppya.img

echo "Built floppya.img. Run: java -jar simulator.jar"
