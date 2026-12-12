#ifndef BINARY_H
#define BINARY_H

#include "struktur.h"

int simpanBinary(
    const char *namaFile,
    KelompokAbjad kelompok[ABJAD],
    int totalKataUnik
);

int bacaBinary(
    const char *namaFile,
    KelompokAbjad kelompok[ABJAD],
    int *totalKataUnik
);

#endif
