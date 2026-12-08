#!/bin/sh

set -eu

image=floppya.img.tmp
trap 'rm -f floppya.img.tmp' EXIT HUP INT TERM

for file in bootload.bin kernel.bin shell.bin number.bin letter.bin tstpr2.bin; do
    if [ ! -f "$file" ]; then
        echo "build_image.sh: missing $file" >&2
        exit 1
    fi
done

boot_size=$(wc -c < bootload.bin)
if [ "$boot_size" -ne 512 ]; then
    echo "build_image.sh: bootload.bin must be exactly 512 bytes" >&2
    exit 1
fi

kernel_size=$(wc -c < kernel.bin)
if [ "$kernel_size" -gt 10240 ]; then
    echo "build_image.sh: kernel.bin exceeds the bootloader's 20-sector load area" >&2
    exit 1
fi

dd if=/dev/zero of="$image" bs=512 count=2880
dd if=bootload.bin of="$image" bs=512 conv=notrunc
dd if=kernel.bin of="$image" bs=512 seek=1 conv=notrunc

write_byte() {
    octal=$(printf '%03o' "$1")
    printf '%b' "\\$octal" |
        dd of="$image" bs=1 seek="$2" count=1 conv=notrunc 2>/dev/null
}

# Filesystem sectors 0-19 are reserved for the kernel.
sector=0
while [ "$sector" -lt 20 ]; do
    write_byte 1 "$((257 * 512 + sector))"
    sector=$((sector + 1))
done

next_sector=20
entry=0

install() {
    name=$1
    file=$2
    size=$(wc -c < "$file")
    sector_count=$(((size + 511) / 512))

    if [ "${#name}" -gt 6 ] || [ "$sector_count" -lt 1 ] || [ "$sector_count" -gt 255 ]; then
        echo "build_image.sh: $file cannot be represented in the directory" >&2
        return 1
    fi
    if [ "$((next_sector + sector_count))" -gt 256 ]; then
        echo "build_image.sh: files exceed the available data sectors" >&2
        return 1
    fi

    dd if="$file" of="$image" bs=512 seek="$((next_sector + 1))" conv=notrunc
    sector=$next_sector
    while [ "$sector" -lt "$((next_sector + sector_count))" ]; do
        write_byte 1 "$((257 * 512 + sector))"
        sector=$((sector + 1))
    done

    offset=$((258 * 512 + entry * 32))
    printf '%s' "$name" |
        dd of="$image" bs=1 seek="$offset" conv=notrunc 2>/dev/null
    write_byte "$((next_sector & 255))" "$((offset + 6))"
    write_byte "$((next_sector >> 8))" "$((offset + 7))"
    write_byte "$sector_count" "$((offset + 8))"

    next_sector=$((next_sector + sector_count))
    entry=$((entry + 1))
}

install shell shell.bin
install number number.bin
install letter letter.bin
install tstpr2 tstpr2.bin

mv "$image" floppya.img
