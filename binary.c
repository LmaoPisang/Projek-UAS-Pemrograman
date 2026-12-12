#include <stdio.h>
#include <string.h>
#include "binary.h"

int simpanBinary(
    const char *namaFile,
    KelompokAbjad kelompok[ABJAD],
    int totalKataUnik
)
{
    FILE *file;
    int i, j;
    int jumlahTotal = 0;

    if (namaFile == NULL || kelompok == NULL || totalKataUnik < 0)
    {
        return 0;
    }

    file = fopen(namaFile, "wb");

    if (file == NULL)
    {
        printf("Gagal membuka file binary!\n");
        return 0;
    }

    if (fwrite(&totalKataUnik, sizeof(int), 1, file) != 1)
    {
        fclose(file);
        return 0;
    }

    for (i = 0; i < ABJAD; i++)
    {
        if (kelompok[i].abjad != 'a' + i ||
            kelompok[i].jumlahKata < 0 ||
            kelompok[i].jumlahKata > MAX_KATA_PER_ABJAD)
        {
            fclose(file);
            return 0;
        }

        jumlahTotal += kelompok[i].jumlahKata;

        if (fwrite(&kelompok[i].abjad, sizeof(char), 1, file) != 1 ||
            fwrite(&kelompok[i].jumlahKata, sizeof(int), 1, file) != 1)
        {
            fclose(file);
            return 0;
        }

        for (j = 0; j < kelompok[i].jumlahKata; j++)
        {
            Kata *data = &kelompok[i].daftarKata[j];

            if (data->panjangKata < MIN_PANJANG_KATA ||
                data->panjangKata >= MAX_PANJANG_KATA ||
                data->frekuensi <= 0 ||
                data->kata[0] != kelompok[i].abjad)
            {
                fclose(file);
                return 0;
            }

            if (fwrite(&data->panjangKata, sizeof(int), 1, file) != 1 ||
                fwrite(data->kata, sizeof(char), data->panjangKata, file)
                    != (size_t)data->panjangKata ||
                fwrite(&data->frekuensi, sizeof(int), 1, file) != 1)
            {
                fclose(file);
                return 0;
            }
        }
    }

    if (jumlahTotal != totalKataUnik)
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
    {
        return 0;
    }

    printf("Data berhasil disimpan ke file binary.\n");

    return 1;
}

int bacaBinary(
    const char *namaFile,
    KelompokAbjad kelompok[ABJAD],
    int *totalKataUnik
)
{
    FILE *file;
    KelompokAbjad bufferKelompok[ABJAD];
    int totalSementara = 0;
    int i, j;
    int panjang;
    int jumlahTotal = 0;

    if (namaFile == NULL || kelompok == NULL || totalKataUnik == NULL)
    {
        return 0;
    }

    file = fopen(namaFile, "rb");

    if (file == NULL)
    {
        printf("Gagal membuka file binary!\n");
        return 0;
    }

    if (fread(&totalSementara, sizeof(int), 1, file) != 1)
    {
        fclose(file);
        return 0;
    }

    if (totalSementara < 0 ||
        totalSementara > ABJAD * MAX_KATA_PER_ABJAD)
    {
        fclose(file);
        return 0;
    }

    for (i = 0; i < ABJAD; i++)
    {
        bufferKelompok[i].abjad = (char)('a' + i);
        bufferKelompok[i].jumlahKata = 0;

        if (fread(&bufferKelompok[i].abjad, sizeof(char), 1, file) != 1 ||
            fread(&bufferKelompok[i].jumlahKata, sizeof(int), 1, file) != 1)
        {
            fclose(file);
            return 0;
        }

        if (bufferKelompok[i].abjad != 'a' + i)
        {
            fclose(file);
            return 0;
        }

        if (bufferKelompok[i].jumlahKata < 0 ||
            bufferKelompok[i].jumlahKata > MAX_KATA_PER_ABJAD)
        {
            fclose(file);
            return 0;
        }

        jumlahTotal += bufferKelompok[i].jumlahKata;

        for (j = 0; j < bufferKelompok[i].jumlahKata; j++)
        {
            Kata *data = &bufferKelompok[i].daftarKata[j];

            if (fread(&panjang, sizeof(int), 1, file) != 1)
            {
                fclose(file);
                return 0;
            }

            if (panjang < MIN_PANJANG_KATA ||
                panjang >= MAX_PANJANG_KATA)
            {
                fclose(file);
                return 0;
            }

            data->panjangKata = panjang;

            if (fread(data->kata, sizeof(char), panjang, file)
                != (size_t)panjang)
            {
                fclose(file);
                return 0;
            }

            data->kata[panjang] = '\0';

            if (data->kata[0] != bufferKelompok[i].abjad)
            {
                fclose(file);
                return 0;
            }

            if (fread(&data->frekuensi, sizeof(int), 1, file) != 1)
            {
                fclose(file);
                return 0;
            }

            if (data->frekuensi <= 0)
            {
                fclose(file);
                return 0;
            }
        }
    }

    if (jumlahTotal != totalSementara)
    {
        fclose(file);
        return 0;
    }

    if (fgetc(file) != EOF)
    {
        fclose(file);
        return 0;
    }

    if (ferror(file))
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0)
    {
        return 0;
    }

    memcpy(kelompok, bufferKelompok, sizeof(bufferKelompok));
    *totalKataUnik = totalSementara;

    printf("Data berhasil dibaca dari file binary.\n");

    return 1;
}
