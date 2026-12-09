/* Arun Isaac Raj - loadFile.c - host utility for loading files into diskc.img */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_SIZE 512
#define MAX_SECTORS_PER_FILE 26
#define MAX_SECTOR_NUMBER 256
#define MAP_OFFSET SECTOR_SIZE
#define DIRECTORY_OFFSET (2 * SECTOR_SIZE)

static int readSector(FILE* disk, unsigned char* buffer, int sector)
{
        if (fseek(disk, (long)sector * SECTOR_SIZE, SEEK_SET) != 0)
                return 0;
        return fread(buffer, 1, SECTOR_SIZE, disk) == SECTOR_SIZE;
}

static int writeSector(FILE* disk, const unsigned char* buffer, int sector)
{
        if (fseek(disk, (long)sector * SECTOR_SIZE, SEEK_SET) != 0)
                return 0;
        return fwrite(buffer, 1, SECTOR_SIZE, disk) == SECTOR_SIZE;
}

int main(int argc, char** argv)
{
        FILE* source;
        FILE* disk;
        unsigned char map[SECTOR_SIZE];
        unsigned char directory[SECTOR_SIZE];
        unsigned char contents[MAX_SECTORS_PER_FILE * SECTOR_SIZE];
        unsigned char sectors[MAX_SECTORS_PER_FILE];
        unsigned char name[6];
        const char* filename;
        long length;
        size_t bytesRead;
        int entry;
        int freeEntry;
        int i;
        int j;
        int sectorCount;
        int found;
        int sector;

        if (argc != 2) {
                fprintf(stderr, "Usage: %s filename\n", argv[0]);
                return 1;
        }

        source = fopen(argv[1], "rb");
        if (source == NULL) {
                perror(argv[1]);
                return 1;
        }
        if (fseek(source, 0, SEEK_END) != 0 ||
            (length = ftell(source)) < 0 ||
            length > MAX_SECTORS_PER_FILE * SECTOR_SIZE ||
            fseek(source, 0, SEEK_SET) != 0) {
                fprintf(stderr, "File must be no larger than %d bytes\n",
                        MAX_SECTORS_PER_FILE * SECTOR_SIZE);
                fclose(source);
                return 1;
        }
        bytesRead = fread(contents, 1, (size_t)length, source);
        if (bytesRead != (size_t)length || ferror(source)) {
                fprintf(stderr, "Could not read input file\n");
                fclose(source);
                return 1;
        }
        fclose(source);

        sectorCount = length == 0 ? 1 :
                (int)((length + SECTOR_SIZE - 1) / SECTOR_SIZE);
        memset(contents + length, 0,
               (size_t)(sectorCount * SECTOR_SIZE - length));

        filename = strrchr(argv[1], '/');
        if (filename == NULL)
                filename = argv[1];
        else
                filename++;
        memset(name, 0, sizeof(name));
        for (i = 0; i < 6 && filename[i] != '\0'; i++) {
                if (filename[i] == '.')
                        break;
                name[i] = (unsigned char)filename[i];
        }

        disk = fopen("diskc.img", "r+b");
        if (disk == NULL) {
                perror("diskc.img");
                return 1;
        }
        if (fseek(disk, 0, SEEK_END) != 0 ||
            ftell(disk) < MAX_SECTOR_NUMBER * SECTOR_SIZE ||
            !readSector(disk, map, 1) ||
            !readSector(disk, directory, 2)) {
                fprintf(stderr, "Invalid or incomplete diskc.img\n");
                fclose(disk);
                return 1;
        }

        freeEntry = -1;
        entry = -1;
        for (i = 0; i < SECTOR_SIZE; i += 32) {
                if (directory[i] == 0 && freeEntry < 0)
                        freeEntry = i;
                if (directory[i] != 0 &&
                    memcmp(directory + i, name, 6) == 0) {
                        entry = i;
                        break;
                }
        }
        if (entry < 0)
                entry = freeEntry;
        if (entry < 0) {
                fprintf(stderr, "Not enough room in directory\n");
                fclose(disk);
                return 1;
        }

        if (directory[entry] != 0) {
                for (i = 0; i < MAX_SECTORS_PER_FILE; i++) {
                        sector = directory[entry + 6 + i];
                        if (sector == 0)
                                break;
                        map[sector] = 0;
                }
        }
        map[0] = 0xff;
        map[1] = 0xff;
        map[2] = 0xff;

        for (i = 0; i < sectorCount; i++) {
                found = 0;
                for (j = 3; j < MAX_SECTOR_NUMBER; j++) {
                        if (map[j] == 0) {
                                sector = j;
                                map[j] = 0xff;
                                found = 1;
                                break;
                        }
                }
                if (!found) {
                        fprintf(stderr, "Not enough free disk sectors\n");
                        fclose(disk);
                        return 1;
                }
                sectors[i] = (unsigned char)sector;
        }
        for (i = 0; i < sectorCount; i++) {
                directory[entry + 6 + i] = sectors[i];
                if (!writeSector(disk, contents + i * SECTOR_SIZE,
                                 sectors[i])) {
                        fprintf(stderr, "Could not write file data\n");
                        fclose(disk);
                        return 1;
                }
        }
        for (; i < MAX_SECTORS_PER_FILE; i++)
                directory[entry + 6 + i] = 0;
        memcpy(directory + entry, name, 6);

        if (!writeSector(disk, map, 1) ||
            !writeSector(disk, directory, 2) || fflush(disk) != 0) {
                fprintf(stderr, "Could not update disk map and directory\n");
                fclose(disk);
                return 1;
        }

        fclose(disk);
        printf("Loaded %s (%d sector%s)\n", argv[1], sectorCount,
               sectorCount == 1 ? "" : "s");
        return 0;
}
