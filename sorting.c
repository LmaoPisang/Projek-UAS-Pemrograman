#include <stdio.h>
#include <string.h>
#include "sorting.h"

void urutkanKataBinary(KelompokAbjad kelompok[ABJAD])
{
    int i, j, k;
    Kata sementara;

    for (k = 0; k < ABJAD; k++)
    {
        for (i = 0; i < kelompok[k].jumlahKata - 1; i++)
        {
            for (j = 0; j < kelompok[k].jumlahKata - i - 1; j++)
            {
                if (kelompok[k].daftarKata[j].frekuensi <
                    kelompok[k].daftarKata[j + 1].frekuensi)
                {
                    sementara = kelompok[k].daftarKata[j];
                    kelompok[k].daftarKata[j] =
                        kelompok[k].daftarKata[j + 1];
                    kelompok[k].daftarKata[j + 1] = sementara;
                }
                else if (
                    kelompok[k].daftarKata[j].frekuensi ==
                    kelompok[k].daftarKata[j + 1].frekuensi &&
                    strcmp(kelompok[k].daftarKata[j].kata,
                           kelompok[k].daftarKata[j + 1].kata) > 0)
                {
                    sementara = kelompok[k].daftarKata[j];
                    kelompok[k].daftarKata[j] =
                        kelompok[k].daftarKata[j + 1];
                    kelompok[k].daftarKata[j + 1] = sementara;
                }
            }
        }
    }
}

void urutkanKataTampilan(KelompokAbjad kelompok[ABJAD])
{
    int i, j, k;
    Kata sementara;

    for (k = 0; k < ABJAD; k++)
    {
        for (i = 0; i < kelompok[k].jumlahKata - 1; i++)
        {
            for (j = 0; j < kelompok[k].jumlahKata - i - 1; j++)
            {
                int tukar = 0;

                if (kelompok[k].daftarKata[j].frekuensi <
                    kelompok[k].daftarKata[j + 1].frekuensi)
                {
                    tukar = 1;
                }
                else if (
                    kelompok[k].daftarKata[j].frekuensi ==
                    kelompok[k].daftarKata[j + 1].frekuensi &&
                    kelompok[k].daftarKata[j].panjangKata <
                    kelompok[k].daftarKata[j + 1].panjangKata)
                {
                    tukar = 1;
                }
                else if (
                    kelompok[k].daftarKata[j].frekuensi ==
                    kelompok[k].daftarKata[j + 1].frekuensi &&
                    kelompok[k].daftarKata[j].panjangKata ==
                    kelompok[k].daftarKata[j + 1].panjangKata &&
                    strcmp(kelompok[k].daftarKata[j].kata,
                           kelompok[k].daftarKata[j + 1].kata) > 0)
                {
                    tukar = 1;
                }

                if (tukar)
                {
                    sementara = kelompok[k].daftarKata[j];
                    kelompok[k].daftarKata[j] =
                        kelompok[k].daftarKata[j + 1];
                    kelompok[k].daftarKata[j + 1] = sementara;
                }
            }
        }
    }
}
