/* Arun Isaac Raj - kernel.c - Project E processes and timer preemption */

int processActive[8];
int processStackPointer[8];
int processWaitingOn[8];
int currentProcess;
char buffer[13312];
char diskSector[512];
char dirSector[512];
char fnameBuf[6];

void putInMemory(int segment, int address, char character);
int interrupt(int number, int ax, int bx, int cx, int dx);
void makeInterrupt21();
void makeTimerInterrupt();
void handleTimerInterrupt(int segment, int sp);
void returnFromTimer(int segment, int sp);
void initializeProgram(int segment);
int setKernelDataSegment();
void restoreDataSegment(int segment);
int executeProgram(char *filename);

void main() {
    int i;
    int dataseg;

    makeInterrupt21();
    for (i = 0; i < 8; i++) {
        processActive[i] = 0;
        processStackPointer[i] = 0xff00;
        processWaitingOn[i] = -1;
    }
    currentProcess = -1;

    dataseg = setKernelDataSegment();
    restoreDataSegment(dataseg);

    executeProgram("shell");
    makeTimerInterrupt();
    while (1);
}

int filenameEqual(char *a, char *b) {
    int i;
    for (i = 0; i < 6; i++) {
        char ac = a[i];
        char bc = b[i];
        if (ac == 0) ac = ' ';
        if (bc == 0) bc = ' ';
        if (ac != bc) return 0;
    }
    return 1;
}

void sectorToCHS(int sector, int *cx, int *dx) {
    int remainder;
    int head;
    int track;

    track = 0;
    remainder = sector;
    while (remainder >= 36) {
        remainder -= 36;
        track++;
    }
    head = 0;
    if (remainder >= 18) {
        remainder -= 18;
        head = 1;
    }
    *cx = (track << 8) | (remainder + 1);
    *dx = (head << 8) | 0x0080;
}

void readSector(char *address, int sector) {
    int cx;
    int dx;
    int i;
    int dataseg;

    sectorToCHS(sector, &cx, &dx);
    dataseg = setKernelDataSegment();
    interrupt(0x13, 0x0201, (int)diskSector, cx, dx);
    for (i = 0; i < 512; i++) {
        putInMemory(dataseg, (int)address + i, diskSector[i]);
    }
    restoreDataSegment(dataseg);
}

void writeSector(char *address, int sector) {
    int cx;
    int dx;
    sectorToCHS(sector, &cx, &dx);
    interrupt(0x13, 0x0301, (int)address, cx, dx);
}

void printString(char *text) {
    int i;
    for (i = 0; text[i] != 0; i++) {
        interrupt(0x10, 0x0e00 | (unsigned char)text[i], 0, 0, 0);
    }
}

void readString(char *address) {
    int i;
    int key;
    char c;

    i = 0;
    while (1) {
        key = interrupt(0x16, 0, 0, 0, 0);
        c = (char)(key & 0xff);
        if (c == 13) {
            address[i] = 0;
            interrupt(0x10, 0x0e0d, 0, 0, 0);
            interrupt(0x10, 0x0e0a, 0, 0, 0);
            return;
        }
        if (c == 8) {
            if (i > 0) {
                i--;
                interrupt(0x10, 0x0e08, 0, 0, 0);
                interrupt(0x10, 0x0e20, 0, 0, 0);
                interrupt(0x10, 0x0e08, 0, 0, 0);
            }
        } else if (c >= 32 && c < 127 && i < 127) {
            address[i++] = c;
            interrupt(0x10, 0x0e00 | (unsigned char)c, 0, 0, 0);
        }
    }
}

int readFile(char *filename, char *target) {
    int i;
    int j;
    int off;
    int start;
    int count;
    int entryOff;
    int dataseg;

    for (i = 0; i < 6; i++) {
        putInMemory(0x1000, (int)fnameBuf + i, filename[i]);
    }
    dataseg = setKernelDataSegment();
    readSector(dirSector, 2);

    for (i = 0; i < 16; i++) {
        off = i * 32;
        if (dirSector[off] == 0) continue;
        if (filenameEqual(dirSector + off, fnameBuf)) {
            entryOff = off;
            count = 0;
            for (j = 0; j < 26; j++) {
                start = (unsigned char)dirSector[entryOff + 6 + j];
                if (start == 0) break;
                readSector(diskSector, start);
                for (off = 0; off < 512; off++) {
                    putInMemory(dataseg, (int)target + j * 512 + off,
                               diskSector[off]);
                }
                count++;
            }
            restoreDataSegment(dataseg);
            return count;
        }
    }
    restoreDataSegment(dataseg);
    return -1;
}

int executeProgram(char *filename) {
    int i;
    int entry;
    int segment;
    int dataseg;
    int found;

    for (i = 0; i < 6; i++) {
        putInMemory(0x1000, (int)fnameBuf + i, filename[i]);
    }

    dataseg = setKernelDataSegment();
    found = readFile(fnameBuf, buffer);
    if (found < 0) {
        restoreDataSegment(dataseg);
        return -1;
    }

    entry = -1;
    for (i = 0; i < 8; i++) {
        if (processActive[i] == 0) {
            entry = i;
            break;
        }
    }

    if (entry >= 0) {
        segment = (entry + 2) * 0x1000;
        processActive[entry] = 2;
        for (i = 0; i < found * 512 && i < 13312; i++) {
            putInMemory(segment, i, buffer[i]);
        }
        initializeProgram(segment);
        processActive[entry] = 1;
        processWaitingOn[entry] = -1;
        processStackPointer[entry] = 0xff00;
    }

    restoreDataSegment(dataseg);
    return entry;
}

void terminateProcess() {
    int i;
    int dataseg;

    dataseg = setKernelDataSegment();
    if (currentProcess >= 0) {
        processActive[currentProcess] = 0;
        processWaitingOn[currentProcess] = -1;
        for (i = 0; i < 8; i++) {
            if (processWaitingOn[i] == currentProcess) {
                processActive[i] = 1;
                processWaitingOn[i] = -1;
            }
        }
    }
    restoreDataSegment(dataseg);
    while (1);
}

void killProcess(int id) {
    int i;
    int dataseg;

    if (id <= 0 || id >= 8) return;
    dataseg = setKernelDataSegment();
    processActive[id] = 0;
    processWaitingOn[id] = -1;
    for (i = 0; i < 8; i++) {
        if (processWaitingOn[i] == id) {
            processActive[i] = 1;
            processWaitingOn[i] = -1;
        }
    }
    restoreDataSegment(dataseg);
}

void waitProcess(int id) {
    int dataseg;
    int process;

    if (id < 0 || id >= 8) return;
    dataseg = setKernelDataSegment();
    if (currentProcess >= 0 && currentProcess != id && processActive[id] != 0) {
        process = currentProcess;
        processActive[process] = 2;
        processWaitingOn[process] = id;
        while (processActive[process] == 2);
    }
    restoreDataSegment(dataseg);
}

int handleInterrupt21(int ax, int bx, int cx, int dx) {
    int dataseg;
    int i;

    if (ax == 0) {
        printString((char *)bx);
    } else if (ax == 1) {
        readString((char *)bx);
    } else if (ax == 2) {
        readSector((char *)bx, cx);
    } else if (ax == 3) {
        return readFile((char *)bx, (char *)cx);
    } else if (ax == 4) {
        return executeProgram((char *)bx);
    } else if (ax == 5) {
        terminateProcess();
    } else if (ax == 6) {
        writeSector((char *)bx, cx);
    } else if (ax == 7) {
        /* Directory deletion is handled with the D utility where available. */
    } else if (ax == 8) {
        /* Sector writing support remains available through ax 6. */
    } else if (ax == 9) {
        killProcess(bx);
    } else if (ax == 10) {
        waitProcess(bx);
    }
    return 0;
}

void handleTimerInterrupt(int segment, int sp) {
    int i;
    int dataseg;

    dataseg = setKernelDataSegment();
    if (currentProcess != -1) {
        processStackPointer[currentProcess] = sp;
    }

    for (i = 0; i < 8; i++) {
        currentProcess++;
        if (currentProcess >= 8) currentProcess = 0;
        if (processActive[currentProcess] == 1) break;
    }

    segment = (currentProcess + 2) * 0x1000;
    sp = processStackPointer[currentProcess];
    restoreDataSegment(dataseg);
    returnFromTimer(segment, sp);
}
