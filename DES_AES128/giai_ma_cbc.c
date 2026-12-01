#include <stdio.h>
#include <stdint.h>

void aes_giai_ma_khoi(
    const uint8_t ban_ma[16],
    const uint8_t k[16],
    uint8_t ket_qua[16]);

int main(void)
{
    FILE *f = fopen("banma_cbc.bin", "rb");

    if (f == NULL) {
        printf("Khong mo duoc file ban ma\n");
        return 1;
    }

    uint8_t key[16] = {0};

    uint8_t truoc[16] = {
        0, 1, 2, 3, 4, 5, 6, 7,
        8, 9, 10, 11, 12, 13, 14, 15
    };

    uint8_t ban_ma[16];
    uint8_t ban_ro[16];

    int n = 0;
    int ch;

    while (n < 16) {
        ch = fgetc(f);

        if (ch == EOF) {
            break;
        }

        ban_ma[n] = (uint8_t)ch;
        n++;
    }

    if (n != 16) {
        printf("Chua doc du mot khoi ban ma\n");
        fclose(f);
        return 1;
    }

    aes_giai_ma_khoi(ban_ma, key, ban_ro);

    for (int i = 0; i < 16; i++) {
        ban_ro[i] = ban_ro[i] ^ truoc[i];
    }

    printf("Khoi ban ro dau tien: ");

    for (int i = 0; i < 16; i++) {
        putchar(ban_ro[i]);
    }

    printf("\n");

    fclose(f);
    return 0;
}