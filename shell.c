/* Arun Isaac Raj - shell.c - Project E interactive process shell */

int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();

int stringEqual(char *a, char *b) {
    int i;
    i = 0;
    while (a[i] != 0 && b[i] != 0) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

void print(char *text) {
    syscall(0, (int)text, 0, 0);
}

void parseCommand(char *line, char *command, char *argument) {
    int i;
    int j;

    i = 0;
    j = 0;
    while (line[i] == ' ' || line[i] == '\t') i++;
    while (line[i] != 0 && line[i] != ' ' && line[i] != '\t') {
        command[j++] = line[i++];
    }
    command[j] = 0;
    while (line[i] == ' ' || line[i] == '\t') i++;
    j = 0;
    while (line[i] != 0) argument[j++] = line[i++];
    argument[j] = 0;
}

void listDirectory() {
    char directory[512];
    char name[7];
    int i;
    int j;
    int off;

    syscall(2, (int)directory, 2, 0);
    for (i = 0; i < 512; i += 32) {
        if (directory[i] == 0) continue;
        for (j = 0; j < 6; j++) {
            if (directory[i + j] == 0) break;
            name[j] = directory[i + j];
        }
        name[j] = 0;
        print(name);
        print("\r\n");
    }
}

int parsePid(char *text) {
    if (text[0] >= '1' && text[0] <= '7' && text[1] == 0)
        return text[0] - '0';
    return -1;
}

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
            print("\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n");
        } else if (stringEqual(command, "dir")) {
            listDirectory();
        } else if (stringEqual(command, "exec")) {
            if (argument[0] == 0) {
                print("Usage: exec filename\r\n");
            } else {
                pid = syscall(4, (int)argument, 0, 0);
                if (pid < 0) print("File not found\r\n");
                else if (pid < 8) syscall(10, pid, 0, 0);
            }
        } else if (stringEqual(command, "kill")) {
            pid = parsePid(argument);
            if (pid >= 0) syscall(9, pid, 0, 0);
            else print("Usage: kill 1 through 7\r\n");
        } else if (stringEqual(command, "number")) {
            syscall(4, (int)"number", 0, 0);
        } else if (stringEqual(command, "letter")) {
            syscall(4, (int)"letter", 0, 0);
        } else if (stringEqual(command, "tstpr2")) {
            syscall(4, (int)"tstpr2", 0, 0);
        } else if (command[0] != 0) {
            print("Unknown command: ");
            print(command);
            print("\r\n");
        }
    }
}
