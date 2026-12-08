#ifndef STRUKTUR_H
#define STRUKTUR_H

#define ABJAD 26
#define MAX_PANJANG_KATA 100
#define MIN_PANJANG_KATA 4
#define BUFFER 16384
#define MAX_KATA_PER_ABJAD 2000
#define BATAS_N_OPSI_2 20

typedef struct {
    char kata[MAX_PANJANG_KATA];
    int panjangKata;
    int frekuensi;
} Kata;

typedef struct {
    char abjad;
    int jumlahKata;
    Kata daftarKata[MAX_KATA_PER_ABJAD];
} KelompokAbjad;


#endif // !STRUKTUR.H