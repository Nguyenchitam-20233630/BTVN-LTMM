#include <stdio.h>
#include <stdint.h>

void aes_ma_hoa_khoi(
    const uint8_t p[16],
    const uint8_t k[16],
    uint8_t ket_qua[16]);

int ma_hoa_cbc(void)
{
    FILE *f = fopen("input.txt", "rb");
    FILE *g = fopen("banma_cbc.bin", "wb");

if (g == NULL) {
    printf("Khong tao duoc file ban ma\n");
    fclose(f);
    return 1;
}

    if (f == NULL) {
        printf("Khong mo duoc input.txt\n");
        return 1;
    }

    unsigned char khoi[16];
int ch;
int n;
int so_khoi = 1;
uint8_t key[16] = {0};

uint8_t truoc[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};

uint8_t x[16];
uint8_t ban_ma[16];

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
        fclose(g);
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
    for (int i = 0; i < 16; i++) {
    x[i] = khoi[i] ^ truoc[i];
}

aes_ma_hoa_khoi(x, key, ban_ma);
for (int i = 0; i < 16; i++) {
    if (fputc(ban_ma[i], g) == EOF) {
        printf("Loi ghi ban ma\n");
        fclose(f);
        fclose(g);
        return 1;
    }
}

printf("Ban ma CBC: ");

for (int i = 0; i < 16; i++) {
    printf("%02X ", (unsigned int)ban_ma[i]);
}

printf("\n");

for (int i = 0; i < 16; i++) {
    truoc[i] = ban_ma[i];
}
    so_khoi++;

    if (padding > 0) {
        break;
    }
}

    fclose(f);
    if (fclose(g) == EOF) {
    printf("Loi dong file ban ma\n");
    return 1;
}

printf("Da luu banma_cbc.bin\n");
    return 0;
}
int main(void)
{
    return ma_hoa_cbc();
}