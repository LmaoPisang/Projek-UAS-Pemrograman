#include <string.h>
#include "olahKata.h"

void inisialisasiKelompok(KelompokAbjad kelompok[]) {
    for (int i = 0; i < ABJAD; i++) {
        kelompok[i].abjad = (char)('a' + i);
        kelompok[i].jumlahKata = 0;
    }
}

void tambahKata(KelompokAbjad kelompok[], int *totalKataUnik, const char *kataBaru) {
    // 1. Pengaman jika string NULL atau kosong
    if (kataBaru == NULL || kataBaru[0] == '\0') {
        return;
    }

    // 2. Hitung dan validasi indeks abjad (0 sampai 25)
    int index = kataBaru[0] - 'a';
    if (index < 0 || index >= ABJAD) {
        return;
    }

    // 3. Cek apakah kata sudah pernah tercatat di kelompok abjad tersebut
    for (int j = 0; j < kelompok[index].jumlahKata; j++) {
        if (strcmp(kelompok[index].daftarKata[j].kata, kataBaru) == 0) {
            kelompok[index].daftarKata[j].frekuensi++;
            return;
        }
    }

    // 4. Pengaman kapasitas array per abjad dan panjang maksimal kata
    int panjang = (int)strlen(kataBaru);
    if (kelompok[index].jumlahKata >= MAX_KATA_PER_ABJAD || panjang >= MAX_PANJANG_KATA) {
        return;
    }

    // 5. Simpan kata baru di posisi terakhir abjad tersebut
    int posisi = kelompok[index].jumlahKata;
    strcpy(kelompok[index].daftarKata[posisi].kata, kataBaru);
    kelompok[index].daftarKata[posisi].panjangKata = panjang;
    kelompok[index].daftarKata[posisi].frekuensi = 1;

    // 6. Perbarui penghitung jumlah kata unik
    kelompok[index].jumlahKata++;
    if (totalKataUnik != NULL) {
        (*totalKataUnik)++;
    }
}
