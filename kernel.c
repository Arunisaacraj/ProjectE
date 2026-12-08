/* kernel.c - Project E process and multitasking kernel */
int processActive[8];
int processStackPointer[8];
int processWaitingOn[8];
int currentProcess;
char buffer[13312];
char diskSector[512];

void putInMemory(int segment, int address, char character);
int interrupt(int number, int ax, int bx, int cx, int dx);
void makeInterrupt21();
void makeTimerInterrupt();
void handleTimerInterrupt(int segment, int sp);
void returnFromTimer(int segment, int sp);
void initializeProgram(int segment);
int setKernelDataSegment();
void restoreDataSegment(int segment);
void disableInterrupts();
void enableKernelInterrupts();
void clearScreen();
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
    clearScreen();
    executeProgram("shell");
    makeTimerInterrupt();
    while (1);
}

void printString(char *s) {
    while (*s != 0) {
        putInMemory(0xb800, 160 * 0, *s);
    }
}

void readSector(char *address, int sector) {
    int relative;
    int head;
    int track;
    int i;
    int dataseg;
    relative = sector + 1;
    head = 0;
    track = 0;
    while (relative > 18) {
        relative -= 18;
        head++;
        if (head == 2) {
            head = 0;
            track++;
        }
    }
    dataseg = setKernelDataSegment();
    interrupt(0x13, 0x0201, (int)diskSector, track * 256 + relative, head * 256);
    for (i = 0; i < 512; i++) address[i] = diskSector[i];
    restoreDataSegment(dataseg);
}

void readSectorAt(char *address, int sector) {
    readSector(address, sector);
}

void writeSector(char *address, int sector) {
    int relative;
    int head;
    int track;
    relative = sector + 1;
    head = 0;
    track = 0;
    while (relative > 18) {
        relative -= 18;
        head++;
        if (head == 2) {
            head = 0;
            track++;
        }
    }
    interrupt(0x13, 0x0301, (int)address, track * 256 + relative, head * 256);
}

void clearScreen() {
    int i;
    for (i = 0; i < 4000; i++) {
        putInMemory(0xb800, i, (i & 1) == 0 ? ' ' : 7);
    }
}

void printChar(char c) {
    static int column = 0;
    int offset;
    int dataseg;
    dataseg = setKernelDataSegment();
    if (c == '\r') {
        column = 0;
        restoreDataSegment(dataseg);
        return;
    }
    if (c == '\n') {
        column = ((column / 80) + 1) * 80;
        if (column >= 2000) column = 0;
        restoreDataSegment(dataseg);
        return;
    }
    if (c == 8) {
        if (column > 0) column--;
        offset = column * 2;
        putInMemory(0xb800, offset, ' ');
        putInMemory(0xb800, offset + 1, 7);
        restoreDataSegment(dataseg);
        return;
    }
    offset = column * 2;
    putInMemory(0xb800, offset, c);
    putInMemory(0xb800, offset + 1, 7);
    column++;
    if (column >= 2000) column = 0;
    restoreDataSegment(dataseg);
}

void printKernelString(char *s) {
    while (*s != 0) {
        printChar(*s);
        s++;
    }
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

void readString(char *address) {
    int i;
    int key;
    i = 0;
    while (1) {
        key = interrupt(0x16, 0, 0, 0, 0) & 0xff;
        if (key == 13) {
            address[i] = 0;
            printChar('\r');
            printChar('\n');
            return;
        }
        if (key == 8) {
            if (i > 0) {
                i--;
                printChar(8);
            }
        } else if (key >= 32 && key < 127 && i < 127) {
            address[i++] = (char)key;
            printChar((char)key);
        }
    }
}

int readFile(char *filename, char *target) {
    int i;
    int j;
    int off;
    int start;
    int count;
    int dataseg;
    char fname[6];
    for (i = 0; i < 6; i++) fname[i] = filename[i];
    dataseg = setKernelDataSegment();
    readSector(diskSector, 257);
    for (i = 0; i < 16; i++) {
        off = i * 32;
        if (diskSector[off] == 0) continue;
        if (filenameEqual(diskSector + off, fname)) {
            start = diskSector[off + 6] + diskSector[off + 7] * 256;
            count = (unsigned char)diskSector[off + 8];
            for (j = 0; j < count; j++) {
                readSector(diskSector, start + j);
                for (off = 0; off < 512; off++) {
                    target[j * 512 + off] = diskSector[off];
                }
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

    found = readFile(filename, buffer);
    if (found < 0) return -1;

    disableInterrupts();
    dataseg = setKernelDataSegment();
    entry = -1;
    for (i = 0; i < 8; i++) {
        if (processActive[i] == 0) {
            entry = i;
            break;
        }
    }
    if (entry >= 0) {
        segment = (entry + 2) * 0x1000;
        for (i = 0; i < found * 512 && i < 13312; i++) {
            putInMemory(segment, i, buffer[i]);
        }
        initializeProgram(segment);
        processActive[entry] = 1;
        processWaitingOn[entry] = -1;
        processStackPointer[entry] = 0xff00;
    }
    restoreDataSegment(dataseg);
    enableKernelInterrupts();
    return entry;
}

void terminateProcess() {
    int dataseg;
    int i;
    disableInterrupts();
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
    enableKernelInterrupts();
    while (1);
}

void killProcess(int id) {
    int dataseg;
    int i;
    if (id < 0 || id >= 8) return;
    disableInterrupts();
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
    enableKernelInterrupts();
}

void waitProcess(int id) {
    int dataseg;
    if (id < 0 || id >= 8) return;
    disableInterrupts();
    dataseg = setKernelDataSegment();
    if (currentProcess >= 0 && processActive[id] != 0) {
        processActive[currentProcess] = 2;
        processWaitingOn[currentProcess] = id;
    }
    restoreDataSegment(dataseg);
    enableKernelInterrupts();
}

int handleInterrupt21(int ax, int bx, int cx, int dx) {
    char *address;
    int dataseg;
    int i;
    if (ax == 0) {
        printKernelString((char *)bx);
    } else if (ax == 1) {
        readString((char *)bx);
    } else if (ax == 2) {
        dataseg = setKernelDataSegment();
        readSector(diskSector, cx);
        for (i = 0; i < 512; i++) putInMemory(dataseg, bx + i, diskSector[i]);
        restoreDataSegment(dataseg);
    } else if (ax == 3) {
        return readFile((char *)bx, buffer);
    } else if (ax == 4) {
        return executeProgram((char *)bx);
    } else if (ax == 5) {
        terminateProcess();
    } else if (ax == 6) {
        writeSector((char *)bx, cx);
    } else if (ax == 7) {
        /* File deletion is optional in this baseline implementation. */
    } else if (ax == 8) {
        /* Directory write support is provided by build_image.py. */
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
