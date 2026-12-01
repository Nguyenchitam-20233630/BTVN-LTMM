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

    if (ferror(f)) {
        printf("Loi doc file\n");
        fclose(f);
        return 1;
    }

    int padding = 0;

    if (n < 16) {
        padding = 16 - n;

        for (int i = n; i < 16; i++) {
            khoi[i] = (unsigned char)padding;
        }
    }

    printf("Khoi %d, padding %d byte: ", so_khoi, padding);

    for (int i = 0; i < 16; i++) {
        printf("%02X ", (unsigned int)khoi[i]);
    }

    printf("\n");
    so_khoi++;

    if (padding > 0) {
        break;
    }
}

    fclose(f);
    return 0;
}