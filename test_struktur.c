#include <stdio.h>
#include <string.h>
#include "struktur.h"

/* Deklarasi global agar aman dari stack overflow (~5,6 MB) */
KelompokAbjad kelompok[ABJAD];

int main(void) {
    int i;

    printf("=== PENGUJIAN HEADER struktur.h ===\n");
    printf("Konstanta terbaca:\n");
    printf("- ABJAD              : %d\n", ABJAD);
    printf("- MAX_PANJANG_KATA   : %d\n", MAX_PANJANG_KATA);
    printf("- MIN_PANJANG_KATA   : %d\n", MIN_PANJANG_KATA);
    printf("- BUFFER             : %d\n", BUFFER);
    printf("- MAX_KATA_PER_ABJAD : %d\n", MAX_KATA_PER_ABJAD);
    printf("- BATAS_N_OPSI_2     : %d\n", BATAS_N_OPSI_2);

    /* Uji inisialisasi array KelompokAbjad */
    for (i = 0; i < ABJAD; i++) {
        kelompok[i].abjad = (char)('a' + i);
        kelompok[i].jumlahKata = 0;
    }

    /* Uji pengisian satu data contoh ke dalam struct Kata */
    strcpy(kelompok[0].daftarKata[0].kata, "alamak");
    kelompok[0].daftarKata[0].panjangKata = (int)strlen("alamak");
    kelompok[0].daftarKata[0].frekuensi = 10;
    kelompok[0].jumlahKata = 1;

    printf("\nUji akses struct berhasil:\n");
    printf("- Abjad indeks 0     : %c\n", kelompok[0].abjad);
    printf("- Jumlah kata unik   : %d\n", kelompok[0].jumlahKata);
    printf("- Contoh kata        : %s (panjang: %d, frekuensi: %d)\n",
           kelompok[0].daftarKata[0].kata,
           kelompok[0].daftarKata[0].panjangKata,
           kelompok[0].daftarKata[0].frekuensi);
    printf("- Ukuran total array : %.2f MB\n",
           (double)sizeof(kelompok) / (1024.0 * 1024.0));

    return 0;
}
