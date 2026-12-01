/* letter.c - Project E test process */
int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();

void main() {
    int i, j, k = 1, l;
    char *msg = "Letter is A\r\n";
    enableInterrupts();
    for (i = 0; i < 26; i++) {
        syscall(0, (int)msg, 0, 0);
        for (j = 0; j < 300; j++) {
            for (l = 0; l < 10; l++) k = k * 2;
        }
        msg[10]++;
    }
    syscall(5, 0, 0, 0);
    while (1);
}
