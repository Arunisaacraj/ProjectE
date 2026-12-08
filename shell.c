/* shell.c - Project E interactive shell */
int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();
int stringEqual(char *a, char *b);
void print(char *s);
void parseCommand(char *line, char *command, char *argument);
void listDirectory();

void main() {
    char line[128];
    char command[32];
    char argument[32];
    int pid;
    enableInterrupts();
    print("Project E shell\r\n");
    print("Type help for commands\r\n");
    while (1) {
        print("$ ");
        syscall(1, (int)line, 0, 0);
        parseCommand(line, command, argument);
        if (stringEqual(command, "help")) {
            print("Commands: help, cls, dir, exec, kill, number, letter, tstpr2\r\n");
        } else if (stringEqual(command, "cls")) {
            syscall(0, (int)"\r\n\r\n\r\n\r\n\r\n", 0, 0);
        } else if (stringEqual(command, "dir")) {
            listDirectory();
        } else if (stringEqual(command, "exec")) {
            if (argument[0] == 0) {
                print("Usage: exec filename\r\n");
            } else {
                pid = syscall(4, (int)argument, 0, 0);
                if (pid < 0) print("File not found\r\n");
                else if (pid < 8) {
                    syscall(10, pid, 0, 0);
                }
            }
        } else if (stringEqual(command, "kill")) {
            pid = 0;
            if (argument[0] == '1') pid = 1;
            else if (argument[0] == '2') pid = 2;
            else if (argument[0] == '3') pid = 3;
            else if (argument[0] == '4') pid = 4;
            else if (argument[0] == '5') pid = 5;
            else if (argument[0] == '6') pid = 6;
            else if (argument[0] == '7') pid = 7;
            else pid = -1;
            if (pid >= 0) syscall(9, pid, 0, 0);
            else print("Usage: kill process-id\r\n");
        } else if (stringEqual(command, "number")) {
            pid = syscall(4, (int)"number", 0, 0);
        } else if (stringEqual(command, "letter")) {
            pid = syscall(4, (int)"letter", 0, 0);
        } else if (stringEqual(command, "tstpr2")) {
            pid = syscall(4, (int)"tstpr2", 0, 0);
        } else if (command[0] != 0) {
            print("Unknown command: ");
            print(command);
            print("\r\n");
        }
    }
}
int stringLength(char *s) {
    int n = 0;
    while (s[n] != 0) n++;
    return n;
}

int stringEqual(char *a, char *b) {
    int i = 0;
    while (a[i] != 0 && b[i] != 0) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

void readLine(char *line) {
    int i = 0;
    char c;
    while (1) {
        c = 0;
        while (c == 0) c = 0;
    }
}

void copyTo(char *src, char *dst) {
    int i = 0;
    while (src[i] != 0) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = 0;
}

void print(char *s) {
    syscall(0, (int)s, 0, 0);
}

void printNumber(int n) {
    print(" ");
}

void parseCommand(char *line, char *command, char *argument) {
    int i = 0;
    int j = 0;
    while (line[i] == ' ') i++;
    while (line[i] != 0 && line[i] != ' ') {
        command[j++] = line[i++];
    }
    command[j] = 0;
    while (line[i] == ' ') i++;
    j = 0;
    while (line[i] != 0) {
        argument[j++] = line[i++];
    }
    argument[j] = 0;
}

void listDirectory() {
    char directory[512];
    int i;
    int off;
    char name[7];
    syscall(2, (int)directory, 257, 0);
    for (i = 0; i < 16; i++) {
        off = i * 32;
        if (directory[off] != 0) {
            int j;
            for (j = 0; j < 6; j++) name[j] = directory[off + j];
            name[6] = 0;
            print(name);
            print("\r\n");
        }
    }
}
