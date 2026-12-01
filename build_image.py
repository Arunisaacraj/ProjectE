import os

SECTOR_SIZE = 512
TOTAL_SECTOR = 2880
image = bytearray(TOTAL_SECTOR * SECTOR_SIZE)

def put_sector(sector, data):
    offset = sector * SECTOR_SIZE
    image[offset:offset + len(data)] = data

boot = open("bootload.bin", "rb").read()
boot = boot[:510].ljust(510, b"\0") + b"\x55\xaa"
put_sector(0, boot)

kernel = open("kernel.bin", "rb").read()
for i in range((len(kernel) + SECTOR_SIZE - 1) // SECTOR_SIZE):
    put_sector(1 + i, kernel[i * SECTOR_SIZE:(i + 1) * SECTOR_SIZE])

# FAT-like simple map and directory.
map_sector = bytearray(SECTOR_SIZE)
directory = bytearray(SECTOR_SIZE)

# Reserve sectors used by the bootloader and kernel.
kernel_sectors = (len(kernel) + SECTOR_SIZE - 1) // SECTOR_SIZE
for sector in range(0, 1 + kernel_sectors):
    map_sector[sector] = 1

next_sector = 21
entry_size = 32
entry = 0

def install(name, path):
    global next_sector, entry
    data = open(path, "rb").read()
    sector_count = (len(data) + SECTOR_SIZE - 1) // SECTOR_SIZE
    for i in range(sector_count):
        sector = next_sector
        put_sector(sector, data[i * SECTOR_SIZE:(i + 1) * SECTOR_SIZE])
        map_sector[sector] = 1
        next_sector += 1

    start = next_sector - sector_count
    off = entry * entry_size
    directory[off:off + 6] = name.encode("ascii").ljust(6, b"\0")[:6]
    directory[off + 6] = start & 0xff
    directory[off + 7] = (start >> 8) & 0xff
    directory[off + 8] = sector_count
    entry += 1

install("shell", "shell.bin")
install("number", "number.bin")
install("letter", "letter.bin")
install("tstpr2", "tstpr2.bin")

put_sector(256, map_sector)
put_sector(257, directory)

with open("floppya.img", "wb") as output:
    output.write(image)
