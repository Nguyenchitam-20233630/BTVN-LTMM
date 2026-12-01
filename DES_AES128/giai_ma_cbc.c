#include <stdio.h>
#include <stdint.h>

void aes_giai_ma_khoi(
    const uint8_t ban_ma[16],
    const uint8_t k[16],
    uint8_t ket_qua[16]);

	int giai_ma_cbc(void)
{
    FILE *f = fopen("banma_cbc.bin", "rb");

    if (f == NULL) {
        printf("Khong mo duoc ban ma\n");
        return 1;
    }

    FILE *g = fopen("giaima_cbc.txt", "wb");

    if (g == NULL) {
        printf("Khong tao duoc file giai ma\n");
        fclose(f);
        return 1;
    }

    uint8_t key[16] = {0};

    uint8_t truoc[16] = {
        0, 1, 2, 3, 4, 5, 6, 7,
        8, 9, 10, 11, 12, 13, 14, 15
    };

    uint8_t ban_ma[16];
    uint8_t ban_ro[16];

    int loi = 0;
    int so_khoi = 1;
    int ch = fgetc(f);

    if (ch == EOF) {
        loi = 1;
    }

    while (ch != EOF && loi == 0) {
        int n = 0;

        while (n < 16 && ch != EOF) {
            ban_ma[n] = (uint8_t)ch;
            n++;
            ch = fgetc(f);
        }

        if (n != 16 || ferror(f)) {
            loi = 1;
            break;
        }

        aes_giai_ma_khoi(ban_ma, key, ban_ro);

        for (int i = 0; i < 16; i++) {
            ban_ro[i] = ban_ro[i] ^ truoc[i];
        }

        int so_byte = 16;

        if (ch == EOF) {
            int padding = ban_ro[15];

            if (padding < 1 || padding > 16) {
                loi = 1;
                break;
            }

            for (int i = 16 - padding; i < 16; i++) {
                if (ban_ro[i] != padding) {
                    loi = 1;
                }
            }

            if (loi == 1) {
                break;
            }

            so_byte = 16 - padding;
        }

        printf("Khoi %d: ghi %d byte\n", so_khoi, so_byte);

        for (int i = 0; i < so_byte; i++) {
            if (fputc(ban_ro[i], g) == EOF) {
                loi = 1;
                break;
            }
        }

        for (int i = 0; i < 16; i++) {
            truoc[i] = ban_ma[i];
        }

        so_khoi++;
    }

    if (ferror(f)) {
        loi = 1;
    }

    fclose(f);

    if (fclose(g) == EOF) {
        loi = 1;
    }

    if (loi == 1) {
        remove("giaima_cbc.txt");
        printf("Loi doc, ghi hoac padding khong hop le\n");
        return 1;
    }

    printf("Da luu giaima_cbc.txt\n");
    return 0;
}

int main(void)
{
    return giai_ma_cbc();
}