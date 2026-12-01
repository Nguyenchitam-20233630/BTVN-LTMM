#include <stdio.h>

int main(void)
{
    FILE *f = fopen("input.txt", "rb");

    if (f == NULL) {
        printf("Khong mo duoc input.txt\n");
        return 1;
    }

    unsigned char khoi[16];
int ch;
int n;
int so_khoi = 1;

while (1) {
    n = 0;

    while (n < 16) {
        ch = fgetc(f);

        if (ch == EOF) {
            break;
        }

        khoi[n] = (unsigned char)ch;
        n++;
    }

    if (n == 0) {
        break;
    }

    printf("Khoi %d co %d byte: ", so_khoi, n);

    for (int i = 0; i < n; i++) {
        printf("%02X ", (unsigned int)khoi[i]);
    }

    printf("\n");
    so_khoi++;
}

    fclose(f);
    return 0;
}