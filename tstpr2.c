/* Arun Isaac Raj - tstpr2.c - Project E termination test */

int syscall(int ax, int bx, int cx, int dx);
void enableInterrupts();

void main() {
    enableInterrupts();
    syscall(0, (int)"Tstpr2 executed\r\n", 0, 0);
    syscall(5, 0, 0, 0);
    while (1);
}
