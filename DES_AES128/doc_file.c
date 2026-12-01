#include <stdio.h>

int main(void)
{
    FILE *f = fopen("input.txt", "rb");

    if (f == NULL) {
        printf("Khong mo duoc input.txt\n");
        return 1;
    }

    int ch;

    while ((ch = fgetc(f)) != EOF) {
        putchar(ch);
    }

    fclose(f);
    return 0;
}