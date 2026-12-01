/* number.c - Project E test process */
int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();

void main() {
    int i, j, k = 1, l;
    char *msg = "Number is 0\r\n";
    enableInterrupts();
    for (i = 0; i < 100; i++) {
        msg[10]++;
        if (msg[10] == 0x3a) msg[10] = '0';
        syscall(0, (int)msg, 0, 0);
        for (j = 0; j < 10000; j++) {
            for (l = 0; l < 10; l++) k = k * 2;
        }
    }
    syscall(5, 0, 0, 0);
    while (1);
}
