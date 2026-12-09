/* Arun Isaac Raj - number.c - Project E number test process */

int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();

void main() {
    int i;
    int j;
    int k;
    int l;
    char *msg = "Number is 0\r\n";

    enableInterrupts();
    k = 1;
    for (i = 0; i < 100; i++) {
        syscall(0, (int)msg, 0, 0);
        msg[10]++;
        if (msg[10] == ':') msg[10] = '0';
        for (j = 0; j < 3000; j++) {
            for (l = 0; l < 10; l++) k = k * 2;
        }
    }
    syscall(5, 0, 0, 0);
    while (1);
}
