#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "olahTeks.h"
#include "olahKata.h"

int prosesFileTeks(const char *namaFile, KelompokAbjad kelompok[], int *totalKataUnik) {
    FILE *fp = fopen(namaFile, "r");
    if (fp == NULL) {
        return 0; // Mengembalikan 0 jika file tidak ditemukan atau gagal dibuka
    }

    char baris[BUFFER];
    int dalamBody = 0; // Penanda apakah pembacaan sedang berada di dalam tag <body>

    while (fgets(baris, BUFFER, fp) != NULL) {
        char *awal = baris;

        // 1. Abaikan <url> dan <title>, cari tag pembuka <body>
        if (!dalamBody) {
            char *tagBuka = strstr(baris, "<body>");
            if (tagBuka == NULL) {
                continue; // Lewati baris jika tidak ada tag <body>
            }
            awal = tagBuka + 6; // Geser pointer melewati teks "<body>" (6 karakter)
            dalamBody = 1;
        }

        // 2. Cari tag penutup </body> dan potong string tepat di posisi tersebut
        char *tagTutup = strstr(awal, "</body>");
        if (tagTutup != NULL) {
            *tagTutup = '\0';
            dalamBody = 0;
        }

        // 3. Ubah huruf menjadi lowercase, ganti angka & tanda baca dengan spasi
        for (int i = 0; awal[i] != '\0'; i++) {
            unsigned char ch = (unsigned char)awal[i];
            if (isalpha(ch)) {
                awal[i] = (char)tolower(ch);
            } else {
                awal[i] = ' ';
            }
        }

        // 4. Tokenisasi kata dengan strtok() dan saring panjang minimal 4 huruf
        char *token = strtok(awal, " \t\n\r");
        while (token != NULL) {
            if ((int)strlen(token) >= MIN_PANJANG_KATA) {
                tambahKata(kelompok, totalKataUnik, token);
            }
            token = strtok(NULL, " \t\n\r");
        }
    }

    fclose(fp);
    return 1; // Mengembalikan 1 jika seluruh file berhasil diproses
}
