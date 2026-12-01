#include<stdio.h>
#include<stdint.h>
static const uint8_t sbox[256] = {
    /* Cot: 0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F */
    /* 0 */ 0x63, 0x7C, 0x77, 0x7B, 0xF2, 0x6B, 0x6F, 0xC5, 0x30, 0x01, 0x67, 0x2B, 0xFE, 0xD7, 0xAB, 0x76,
    /* 1 */ 0xCA, 0x82, 0xC9, 0x7D, 0xFA, 0x59, 0x47, 0xF0, 0xAD, 0xD4, 0xA2, 0xAF, 0x9C, 0xA4, 0x72, 0xC0,
    /* 2 */ 0xB7, 0xFD, 0x93, 0x26, 0x36, 0x3F, 0xF7, 0xCC, 0x34, 0xA5, 0xE5, 0xF1, 0x71, 0xD8, 0x31, 0x15,
    /* 3 */ 0x04, 0xC7, 0x23, 0xC3, 0x18, 0x96, 0x05, 0x9A, 0x07, 0x12, 0x80, 0xE2, 0xEB, 0x27, 0xB2, 0x75,
    /* 4 */ 0x09, 0x83, 0x2C, 0x1A, 0x1B, 0x6E, 0x5A, 0xA0, 0x52, 0x3B, 0xD6, 0xB3, 0x29, 0xE3, 0x2F, 0x84,
    /* 5 */ 0x53, 0xD1, 0x00, 0xED, 0x20, 0xFC, 0xB1, 0x5B, 0x6A, 0xCB, 0xBE, 0x39, 0x4A, 0x4C, 0x58, 0xCF,
    /* 6 */ 0xD0, 0xEF, 0xAA, 0xFB, 0x43, 0x4D, 0x33, 0x85, 0x45, 0xF9, 0x02, 0x7F, 0x50, 0x3C, 0x9F, 0xA8,
    /* 7 */ 0x51, 0xA3, 0x40, 0x8F, 0x92, 0x9D, 0x38, 0xF5, 0xBC, 0xB6, 0xDA, 0x21, 0x10, 0xFF, 0xF3, 0xD2,
    /* 8 */ 0xCD, 0x0C, 0x13, 0xEC, 0x5F, 0x97, 0x44, 0x17, 0xC4, 0xA7, 0x7E, 0x3D, 0x64, 0x5D, 0x19, 0x73,
    /* 9 */ 0x60, 0x81, 0x4F, 0xDC, 0x22, 0x2A, 0x90, 0x88, 0x46, 0xEE, 0xB8, 0x14, 0xDE, 0x5E, 0x0B, 0xDB,
    /* A */ 0xE0, 0x32, 0x3A, 0x0A, 0x49, 0x06, 0x24, 0x5C, 0xC2, 0xD3, 0xAC, 0x62, 0x91, 0x95, 0xE4, 0x79,
    /* B */ 0xE7, 0xC8, 0x37, 0x6D, 0x8D, 0xD5, 0x4E, 0xA9, 0x6C, 0x56, 0xF4, 0xEA, 0x65, 0x7A, 0xAE, 0x08,
    /* C */ 0xBA, 0x78, 0x25, 0x2E, 0x1C, 0xA6, 0xB4, 0xC6, 0xE8, 0xDD, 0x74, 0x1F, 0x4B, 0xBD, 0x8B, 0x8A,
    /* D */ 0x70, 0x3E, 0xB5, 0x66, 0x48, 0x03, 0xF6, 0x0E, 0x61, 0x35, 0x57, 0xB9, 0x86, 0xC1, 0x1D, 0x9E,
    /* E */ 0xE1, 0xF8, 0x98, 0x11, 0x69, 0xD9, 0x8E, 0x94, 0x9B, 0x1E, 0x87, 0xE9, 0xCE, 0x55, 0x28, 0xDF,
    /* F */ 0x8C, 0xA1, 0x89, 0x0D, 0xBF, 0xE6, 0x42, 0x68, 0x41, 0x99, 0x2D, 0x0F, 0xB0, 0x54, 0xBB, 0x16
}; // bảng hằng số của AES, các giá trị được quy định sẵn, không phụ thuộc P hay K
uint8_t nhan_gf2_8(int a, int b)
{
    int ket_qua = 0;

    for (int i = 0; i < 8; i++) {
        if (b & 1) {
            ket_qua ^= a;
        }

        b >>= 1;
        a <<= 1;

        if (a >= 256) {
            a ^= 0x11B;
        }
    }

    return (uint8_t)ket_qua;
}
void sinh_khoa(const uint8_t k[16], uint8_t keys[11][16])
{
    uint8_t rcon = 0x01;

    for (int i = 0; i < 16; i++) {
        keys[0][i] = k[i];
    }

    for (int round = 1; round <= 10; round++) {
        uint8_t word[4];

        word[0] = keys[round - 1][13];
        word[1] = keys[round - 1][14];
        word[2] = keys[round - 1][15];
        word[3] = keys[round - 1][12];

        for (int i = 0; i < 4; i++) {
            word[i] = sbox[word[i]];
        }

        word[0] = word[0] ^ rcon;

        for (int i = 0; i < 4; i++) {
            keys[round][i] =
                keys[round - 1][i] ^ word[i];
        }

        for (int i = 4; i < 16; i++) {
            keys[round][i] =
                keys[round - 1][i] ^ keys[round][i - 4];
        }

        rcon = nhan_gf2_8(rcon, 0x02);
    }
}
void mix_columns(uint8_t state[16])
{
    for (int c = 0; c < 4; c++) {
        uint8_t a0 = state[4 * c];
        uint8_t a1 = state[4 * c + 1];
        uint8_t a2 = state[4 * c + 2];
        uint8_t a3 = state[4 * c + 3];

        state[4 * c] =
            nhan_gf2_8(a0, 0x02) ^
            nhan_gf2_8(a1, 0x03) ^ a2 ^ a3;

        state[4 * c + 1] =
            a0 ^ nhan_gf2_8(a1, 0x02) ^
            nhan_gf2_8(a2, 0x03) ^ a3;

        state[4 * c + 2] =
            a0 ^ a1 ^ nhan_gf2_8(a2, 0x02) ^
            nhan_gf2_8(a3, 0x03);

        state[4 * c + 3] =
            nhan_gf2_8(a0, 0x03) ^ a1 ^ a2 ^
            nhan_gf2_8(a3, 0x02);
    }
}
void sub_bytes(uint8_t state[16])
{
    for (int i = 0; i < 16; i++) {
        state[i] = sbox[state[i]];
    }
}
void shift_rows(uint8_t state[16])
{
    uint8_t temp[16];

    for (int i = 0; i < 16; i++) {
        temp[i] = state[i];
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            state[4 * c + r] =
                temp[4 * ((c + r) % 4) + r];
        }
    }
}
void add_round_key(uint8_t state[16], const uint8_t key[16])
{
    for (int i = 0; i < 16; i++) {
        state[i] = state[i] ^ key[i];
    }
}
void in_state(const uint8_t state[16])
{
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            printf("%02X ", state[4 * c + r]);
        }
        printf("\n");
    }
}
void aes_ma_hoa_khoi(
    const uint8_t p[16],
    const uint8_t k[16],
    uint8_t ket_qua[16])
{
    uint8_t keys[11][16];

    sinh_khoa(k, keys);

    for (int i = 0; i < 16; i++) {
        ket_qua[i] = p[i];
    }

    add_round_key(ket_qua, keys[0]);

printf("Sau AddRoundKey ban dau:\n");
in_state(ket_qua);

for (int vong = 1; vong <= 10; vong++) {
    printf("Vong %d:\n", vong);

    sub_bytes(ket_qua);
    printf("Sau SubBytes:\n");
    in_state(ket_qua);

    shift_rows(ket_qua);
    printf("Sau ShiftRows:\n");
    in_state(ket_qua);

    if (vong < 10) {
        mix_columns(ket_qua);
        printf("Sau MixColumns:\n");
        in_state(ket_qua);
    }

    add_round_key(ket_qua, keys[vong]);
    printf("Sau AddRoundKey:\n");
    in_state(ket_qua);
}
}
void inv_sub_bytes(uint8_t state[16])
{
    uint8_t bang_nguoc[256];

    for (int i = 0; i < 256; i++) {
        bang_nguoc[sbox[i]] = (uint8_t)i;
    }

    for (int i = 0; i < 16; i++) {
        state[i] = bang_nguoc[state[i]];
    }
}
void inv_shift_rows(uint8_t state[16])
{
    uint8_t temp[16];

    for (int i = 0; i < 16; i++) {
        temp[i] = state[i];
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            state[4 * c + r] =
                temp[4 * ((c - r + 4) % 4) + r];
        }
    }
}
void inv_mix_columns(uint8_t state[16])
{
    for (int c = 0; c < 4; c++) {
        uint8_t a0 = state[4 * c];
        uint8_t a1 = state[4 * c + 1];
        uint8_t a2 = state[4 * c + 2];
        uint8_t a3 = state[4 * c + 3];

        state[4 * c] =
            nhan_gf2_8(a0, 14) ^ nhan_gf2_8(a1, 11) ^
            nhan_gf2_8(a2, 13) ^ nhan_gf2_8(a3, 9);

        state[4 * c + 1] =
            nhan_gf2_8(a0, 9) ^ nhan_gf2_8(a1, 14) ^
            nhan_gf2_8(a2, 11) ^ nhan_gf2_8(a3, 13);

        state[4 * c + 2] =
            nhan_gf2_8(a0, 13) ^ nhan_gf2_8(a1, 9) ^
            nhan_gf2_8(a2, 14) ^ nhan_gf2_8(a3, 11);

        state[4 * c + 3] =
            nhan_gf2_8(a0, 11) ^ nhan_gf2_8(a1, 13) ^
            nhan_gf2_8(a2, 9) ^ nhan_gf2_8(a3, 14);
    }
}
void aes_giai_ma_khoi(
    const uint8_t ban_ma[16],
    const uint8_t k[16],
    uint8_t ket_qua[16])
{
    uint8_t keys[11][16];

    sinh_khoa(k, keys);

    for (int i = 0; i < 16; i++) {
        ket_qua[i] = ban_ma[i];
    }

    add_round_key(ket_qua, keys[10]);

printf("Sau AddRoundKey khoa 10:\n");
in_state(ket_qua);

for (int vong = 9; vong >= 0; vong--) {
    printf("Giai ma, dung khoa vong %d:\n", vong);

    inv_shift_rows(ket_qua);
    printf("Sau InvShiftRows:\n");
    in_state(ket_qua);

    inv_sub_bytes(ket_qua);
    printf("Sau InvSubBytes:\n");
    in_state(ket_qua);

    add_round_key(ket_qua, keys[vong]);
    printf("Sau AddRoundKey:\n");
    in_state(ket_qua);

    if (vong > 0) {
        inv_mix_columns(ket_qua);
        printf("Sau InvMixColumns:\n");
        in_state(ket_qua);
    }
}
}
#ifndef AES_THU_VIEN
int main(void){
    uint8_t p[16] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x11};
    uint8_t k[16] = {0};
    uint8_t state[16];
    uint8_t keys[11][16];

    printf("Ban ro p: ");
    for (int i = 0; i < 16; i++) {
        printf("%02X", p[i]);
    }

    printf("\nKhoa k: ");
    for (int i = 0; i < 16; i++) {
        printf("%02X", k[i]);
    }
    printf("\n");

    sinh_khoa(k, keys);

    for (int round = 0; round <= 10; round++) {
        printf("Khoa vong %d: ", round);

        for (int i = 0; i < 16; i++) {
            printf("%02X", keys[round][i]);
        }

        printf("\n");
    }

    for (int i = 0; i < 16; i++) {
        state[i] = p[i];
    }

    printf("\nState ban dau:\n");
    in_state(state);

    add_round_key(state, keys[0]);

    printf("State sau AddRoundKey ban dau:\n");
    in_state(state);

    for (int round = 1; round <= 10; round++) {
        printf("\n===== VONG %d =====\n", round);

        sub_bytes(state);
        printf("State sau SubBytes:\n");
        in_state(state);

        shift_rows(state);
        printf("State sau ShiftRows:\n");
        in_state(state);

        if (round < 10) {
            mix_columns(state);
            printf("State sau MixColumns:\n");
            in_state(state);
        }

        add_round_key(state, keys[round]);
        printf("State sau AddRoundKey:\n");
        in_state(state);
    }

    printf("\nBan ma C: ");
    for (int i = 0; i < 16; i++) {
        printf("%02X", state[i]);
    }
    printf("\n");
uint8_t ket_qua_thu[16];

aes_ma_hoa_khoi(p, k, ket_qua_thu);

printf("Kiem tra ham ma hoa khoi: ");

for (int i = 0; i < 16; i++) {
    printf("%02X", (unsigned int)ket_qua_thu[i]);
}
printf("\n");
uint8_t thu[16] = {0};

sub_bytes(thu);
inv_sub_bytes(thu);

printf("Thu SubBytes roi InvSubBytes: ");

for (int i = 0; i < 16; i++) {
    printf("%02X", (unsigned int)thu[i]);
}

printf("\n");
uint8_t thu_dich[16];

for (int i = 0; i < 16; i++) {
    thu_dich[i] = (uint8_t)i;
}

shift_rows(thu_dich);
inv_shift_rows(thu_dich);

printf("Thu ShiftRows roi InvShiftRows: ");

for (int i = 0; i < 16; i++) {
    printf("%02X ", (unsigned int)thu_dich[i]);
}

printf("\n");
uint8_t thu_tron[16];

for (int i = 0; i < 16; i++) {
    thu_tron[i] = (uint8_t)i;
}

mix_columns(thu_tron);
inv_mix_columns(thu_tron);

printf("Thu MixColumns roi InvMixColumns: ");

for (int i = 0; i < 16; i++) {
    printf("%02X ", (unsigned int)thu_tron[i]);
}

printf("\n");
uint8_t ban_ma_mau[16] = {
    0x44, 0x27, 0x58, 0xDF,
    0x6D, 0xDA, 0x9E, 0xDB,
    0x6B, 0xF1, 0x46, 0x8A,
    0x17, 0xB9, 0x3F, 0xE5
};

uint8_t ban_ro_thu[16];

aes_giai_ma_khoi(ban_ma_mau, k, ban_ro_thu);

printf("Ban ro sau giai ma: ");

for (int i = 0; i < 16; i++) {
    printf("%02X", (unsigned int)ban_ro_thu[i]);
}

printf("\n");
    return 0;
}
#endif