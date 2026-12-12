#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "struktur.h"
#include "olahTeks.h"
#include "olahKata.h"
#include "sorting.h"
#include "binary.h"

static void bersihkanBufferInput(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

static int bacaBarisAman(char *buffer, size_t ukuran)
{
    if (buffer == NULL || ukuran == 0)
    {
        return 0;
    }

    if (fgets(buffer, (int)ukuran, stdin) != NULL)
    {
        if (strchr(buffer, '\n') == NULL)
        {
            if (feof(stdin))
            {
                buffer[strcspn(buffer, "\r\n")] = '\0';
                return 1;
            }

            bersihkanBufferInput();
            buffer[0] = '\0';
            return 0;
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';
        return 1;
    }

    buffer[0] = '\0';
    return 0;
}

static int namaFileSama(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
    {
        return 0;
    }
    return strcmp(a, b) == 0;
}

static void aturNamaFileTeks(
    char tujuan[256],
    size_t ukuranTujuan,
    const char *namaBaru,
    const char *defaultNama
)
{
    const char *dipakai = (namaBaru != NULL && namaBaru[0] != '\0') ? namaBaru : defaultNama;
    strncpy(tujuan, dipakai, ukuranTujuan - 1);
    tujuan[ukuranTujuan - 1] = '\0';
}

static int aturNamaFileBinary(
    char tujuan[256],
    size_t ukuranTujuan,
    const char *namaBaru,
    const char *defaultNama,
    const char *namaFileTeks,
    int *binaryTersimpan
)
{
    const char *dipakai = (namaBaru != NULL && namaBaru[0] != '\0') ? namaBaru : defaultNama;

    if (namaFileSama(dipakai, namaFileTeks))
    {
        printf("Nama file binary tidak boleh sama dengan nama file teks ('%s').\n", namaFileTeks);
        return 0;
    }

    if (strcmp(tujuan, dipakai) != 0)
    {
        strncpy(tujuan, dipakai, ukuranTujuan - 1);
        tujuan[ukuranTujuan - 1] = '\0';
        if (binaryTersimpan != NULL)
        {
            *binaryTersimpan = 0;
        }
    }

    return 1;
}

static int pastikanBinaryTersimpan(
    const char *namaFile,
    KelompokAbjad kelompok[ABJAD],
    int totalKataUnik,
    int *binaryTersimpan
)
{
    if (*binaryTersimpan)
    {
        return 1;
    }

    urutkanKataBinary(kelompok);

    if (!simpanBinary(namaFile, kelompok, totalKataUnik))
    {
        printf("Gagal menyimpan data ke file binary secara otomatis.\n");
        return 0;
    }

    *binaryTersimpan = 1;
    return 1;
}

int main(void)
{
    KelompokAbjad kelompok[ABJAD];
    int totalKataUnik = 0;
    int pilihan = 0;
    int binaryTersimpan = 0;
    char namaFile[256] = "data_kata.bin";
    char namaFileTeks[256] = "input.txt";
    char inputSementara[256];

    inisialisasiKelompok(kelompok);

    printf("Masukkan nama file teks (enter untuk '%s'): ", namaFileTeks);
    if (!bacaBarisAman(inputSementara, sizeof(inputSementara)))
    {
        printf("Nama file teks terlalu panjang (maksimal %zu karakter). Memakai '%s'.\n",
               sizeof(inputSementara) - 1,
               namaFileTeks);
    }
    else
    {
        aturNamaFileTeks(namaFileTeks, sizeof(namaFileTeks), inputSementara, "input.txt");
    }

    if (namaFileSama(namaFile, namaFileTeks))
    {
        strcpy(namaFile, "data_kata.bin");
    }

    if (!prosesFileTeks(namaFileTeks, kelompok, &totalKataUnik))
    {
        printf("Gagal memproses file teks.\n");
        return 1;
    }

    do
    {
        printf("\n=== MENU UTAMA ===\n");
        printf("1. Simpan data ke binary\n");
        printf("2. Tampilkan kata\n");
        printf("3. Cari kata\n");
        printf("4. Atur nama file\n");
        printf("5. Keluar\n");
        printf("Pilihan: ");

        if (scanf("%d", &pilihan) != 1)
        {
            printf("Input pilihan tidak valid.\n");
            bersihkanBufferInput();
            continue;
        }
        bersihkanBufferInput();

        switch (pilihan)
        {
            case 1:
            {
                printf("Masukkan nama file binary (enter untuk '%s'): ", namaFile);
                if (!bacaBarisAman(inputSementara, sizeof(inputSementara)))
                {
                    printf("Nama file binary terlalu panjang (maksimal %zu karakter). Penyimpanan dibatalkan.\n",
                           sizeof(inputSementara) - 1);
                    break;
                }

                if (!aturNamaFileBinary(namaFile,
                                        sizeof(namaFile),
                                        inputSementara,
                                        "data_kata.bin",
                                        namaFileTeks,
                                        &binaryTersimpan))
                {
                    printf("Penyimpanan dibatalkan.\n");
                    break;
                }

                urutkanKataBinary(kelompok);

                if (!simpanBinary(namaFile, kelompok, totalKataUnik))
                {
                    printf("Gagal menyimpan data ke file binary.\n");
                }
                else
                {
                    binaryTersimpan = 1;
                }
                break;
            }

            case 2:
            {
                int n = 0;
                int i, j;

                printf("Masukkan jumlah kata yang ditampilkan per kelompok (1-%d): ", BATAS_N_OPSI_2);
                if (scanf("%d", &n) != 1 || n < 1 || n > BATAS_N_OPSI_2)
                {
                    printf("Nilai N harus berada di antara 1 sampai %d.\n", BATAS_N_OPSI_2);
                    bersihkanBufferInput();
                    break;
                }
                bersihkanBufferInput();

                if (!pastikanBinaryTersimpan(namaFile, kelompok, totalKataUnik, &binaryTersimpan))
                {
                    break;
                }

                if (!bacaBinary(namaFile, kelompok, &totalKataUnik))
                {
                    printf("Gagal membaca data dari file binary.\n");
                    break;
                }

                urutkanKataTampilan(kelompok);

                for (i = 0; i < ABJAD; i++)
                {
                    int batas = kelompok[i].jumlahKata < n ? kelompok[i].jumlahKata : n;
                    if (batas > 0)
                    {
                        printf("\nKelompok '%c':\n", kelompok[i].abjad);
                        for (j = 0; j < batas; j++)
                        {
                            printf("  %d. %s (frekuensi: %d)\n",
                                   j + 1,
                                   kelompok[i].daftarKata[j].kata,
                                   kelompok[i].daftarKata[j].frekuensi);
                        }
                    }
                }
                break;
            }

            case 3:
            {
                char target[MAX_PANJANG_KATA];
                int idxKelompok;
                int ditemukan = 0;
                int j;

                if (!pastikanBinaryTersimpan(namaFile, kelompok, totalKataUnik, &binaryTersimpan))
                {
                    break;
                }

                if (!bacaBinary(namaFile, kelompok, &totalKataUnik))
                {
                    printf("Gagal membaca data dari file binary.\n");
                    break;
                }

                urutkanKataTampilan(kelompok);

                printf("Masukkan kata yang dicari: ");
                if (!bacaBarisAman(target, sizeof(target)))
                {
                    printf("Kata pencarian terlalu panjang (maksimal %zu karakter).\n",
                           sizeof(target) - 1);
                    break;
                }

                if (target[0] == '\0')
                {
                    printf("Kata pencarian tidak boleh kosong.\n");
                    break;
                }

                for (j = 0; target[j] != '\0'; j++)
                {
                    target[j] = (char)tolower((unsigned char)target[j]);
                }

                idxKelompok = target[0] - 'a';
                if (idxKelompok < 0 || idxKelompok >= ABJAD)
                {
                    printf("Kata tidak masuk dalam kelompok abjad a-z.\n");
                    break;
                }

                for (j = 0; j < kelompok[idxKelompok].jumlahKata; j++)
                {
                    if (strcmp(kelompok[idxKelompok].daftarKata[j].kata, target) == 0)
                    {
                        printf("Kata '%s' ditemukan pada kelompok '%c'.\n",
                               target,
                               kelompok[idxKelompok].abjad);
                        printf("Frekuensi: %d | Peringkat dalam kelompok: %d\n",
                               kelompok[idxKelompok].daftarKata[j].frekuensi,
                               j + 1);
                        ditemukan = 1;
                        break;
                    }
                }

                if (!ditemukan)
                {
                    printf("Kata '%s' tidak ditemukan pada kelompok '%c'.\n",
                           target,
                           kelompok[idxKelompok].abjad);
                }
                break;
            }

            case 4:
            {
                char namaFileTeksLama[256];
                strcpy(namaFileTeksLama, namaFileTeks);

                printf("Masukkan nama file teks baru (enter untuk '%s'): ", namaFileTeks);
                if (!bacaBarisAman(inputSementara, sizeof(inputSementara)))
                {
                    printf("Nama file teks terlalu panjang (maksimal %zu karakter). Nama file teks tidak diubah.\n",
                           sizeof(inputSementara) - 1);
                }
                else
                {
                    aturNamaFileTeks(namaFileTeks, sizeof(namaFileTeks), inputSementara, namaFileTeksLama);
                }

                if (namaFileSama(namaFile, namaFileTeks))
                {
                    printf("Peringatan: nama file binary ('%s') sama dengan nama file teks. Ganti nama file binary agar tidak tertimpa.\n",
                           namaFile);
                }

                if (strcmp(namaFileTeksLama, namaFileTeks) != 0)
                {
                    KelompokAbjad cadanganKelompok[ABJAD];
                    int cadanganTotal = totalKataUnik;
                    memcpy(cadanganKelompok, kelompok, sizeof(cadanganKelompok));

                    inisialisasiKelompok(kelompok);
                    totalKataUnik = 0;

                    if (!prosesFileTeks(namaFileTeks, kelompok, &totalKataUnik))
                    {
                        printf("Gagal memproses file teks baru. Mengembalikan nama file teks ke '%s'.\n",
                               namaFileTeksLama);
                        strcpy(namaFileTeks, namaFileTeksLama);
                        memcpy(kelompok, cadanganKelompok, sizeof(cadanganKelompok));
                        totalKataUnik = cadanganTotal;
                    }
                    else
                    {
                        binaryTersimpan = 0;
                    }
                }

                printf("Masukkan nama file binary baru (enter untuk '%s'): ", namaFile);
                if (!bacaBarisAman(inputSementara, sizeof(inputSementara)))
                {
                    printf("Nama file binary terlalu panjang (maksimal %zu karakter). Nama file binary tidak diubah.\n",
                           sizeof(inputSementara) - 1);
                }
                else
                {
                    aturNamaFileBinary(namaFile,
                                       sizeof(namaFile),
                                       inputSementara,
                                       namaFile,
                                       namaFileTeks,
                                       &binaryTersimpan);
                }

                printf("Nama file diperbarui -> Teks: '%s', Binary: '%s' (status binary: %s).\n",
                       namaFileTeks,
                       namaFile,
                       binaryTersimpan ? "tersimpan" : "belum tersimpan");
                break;
            }

            case 5:
                printf("Keluar dari program.\n");
                break;

            default:
                printf("Pilihan menu harus antara 1 sampai 5.\n");
                break;
        }
    } while (pilihan != 5);

    return 0;
}
