#include <stdio.h>
#include <stdint.h>

void aes_ma_hoa_khoi(
    const uint8_t p[16],
    const uint8_t k[16],
    uint8_t ket_qua[16]);

int ma_hoa_ctr(void)
{
    FILE *f = fopen("input.txt", "rb");

    if (f == NULL) {
        printf("Khong mo duoc input.txt\n");
        return 1;
    }

    FILE *g = fopen("banma_ctr.bin", "wb");

    if (g == NULL) {
        printf("Khong tao duoc file ban ma\n");
        fclose(f);
        return 1;
    }

    uint8_t key[16] = {0};

    uint8_t counter[16] = {
        0, 1, 2, 3, 4, 5, 6, 7,
        8, 9, 10, 11, 12, 13, 14, 15
    };

    uint8_t khoi[16];
    uint8_t dong_khoa[16];

    int loi = 0;
    int het_counter = 0;
    int so_khoi = 1;

    while (1) {
        int n = 0;
        int ch;

        while (n < 16) {
            ch = fgetc(f);

            if (ch == EOF) {
                break;
            }

            khoi[n] = (uint8_t)ch;
            n++;
        }

        if (ferror(f)) {
            loi = 1;
            break;
        }

        if (n == 0) {
            break;
        }

        if (het_counter == 1) {
            loi = 1;
            break;
        }

        aes_ma_hoa_khoi(counter, key, dong_khoa);

        printf("Khoi %d, %d byte: ", so_khoi, n);

        for (int i = 0; i < n; i++) {
            uint8_t ban_ro = khoi[i] ^ dong_khoa[i];

                printf("%02X ", (unsigned int)ban_ro);

                    if (fputc(ban_ro, g) == EOF) {
                        loi = 1;
                        break;
                     }
        }

        printf("\n");

        if (loi == 1) {
            break;
        }

        het_counter = 1;

        for (int i = 15; i >= 0; i--) {
            counter[i] = (uint8_t)(counter[i] + 1);

            if (counter[i] != 0) {
                het_counter = 0;
                break;
            }
        }

        so_khoi++;
    }

    fclose(f);

    if (fclose(g) == EOF) {
        loi = 1;
    }

    if (loi == 1) {
        remove("banma_ctr.bin");
        printf("Loi doc, ghi hoac het counter\n");
        return 1;
    }

    printf("Da luu banma_ctr.bin\n");
    return 0;
}

int main(void)
{
    return ma_hoa_ctr();
}