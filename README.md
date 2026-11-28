# Project Big Challenge - SINF-1001 Pemrograman ANSI/C

Semester Ganjil 2026/2027 | Kelompok 2 orang | **Deadline: 13 Desember 2026, 23.59 WIB** (via e-learning)

> **Penting:** Soal melarang penggunaan Gen-AI untuk menulis kode. README ini hanya berisi rencana kerja dan pembagian tugas. Semua kode ditulis sendiri oleh anggota kelompok.

---

## 1. Tentang Program

Program C yang membaca file teks (contoh: `Data-25K.txt`), lalu:

1. Mengabaikan isi tag `<url>...</url>` dan `<title>...</title>`.
2. Mengambil kata hanya dari dalam `<body>...</body>`.
3. Membersihkan kata: buang tanda baca, buang angka, ubah ke huruf kecil.
4. Membuang kata yang panjangnya kurang dari 4 huruf.
5. Menghitung frekuensi tiap kata, dikelompokkan per huruf awal (a sampai z).
6. Mengurutkan kata tiap huruf dari frekuensi terbesar ke terkecil.
7. Menyimpan hasilnya ke **file binari**, lalu menyediakan menu untuk menampilkan dan mencari kata.

### Menu program

| Pilihan | Fungsi |
|---|---|
| 1 | Simpan hasil ke file binari |
| 2 | Tampilkan maksimum n kata (1 sampai 20) per huruf, dibaca dari file binari |
| 3 | Cari kata: tampilkan huruf, frekuensi, dan peringkat di antara kata dengan huruf awal sama |
| 4 | Selesai |

Aturan khusus: kalau user memilih 2 atau 3 sebelum memilih 1, program harus menyimpan ke file binari dulu, baru membacanya.

### Susunan file binari

Urutan data yang ditulis (tanda kurung hanya penjelasan, tidak ikut disimpan):

```
total_kata_unik                      (ditulis 1 kali di awal)

untuk setiap huruf a sampai z:
    huruf
    jumlah_kata_untuk_huruf_ini
    untuk setiap kata:
        panjang_kata
        kata
        frekuensi
```

---

## 2. Pertanyaan untuk Dosen (tanyakan sebelum menulis bagian pengurutan)

Soal punya dua aturan yang berbeda untuk kata yang frekuensinya sama:

- **Halaman 2:** urutkan alfabet (contoh: `aceh` sebelum `alamat`).
- **Halaman 3:** kata yang lebih panjang tampil dulu, kalau panjang sama baru alfabet.

- [ ] Tanyakan ke dosen atau asisten, aturan mana yang dipakai.
- Jawaban: _(isi setelah bertanya)_

---

## 3. Pembagian Tugas

| | Orang A: Pengolah Teks | Orang B: File Binari dan Menu |
|---|---|---|
| Nama | _(isi nama)_ | _(isi nama)_ |
| File | `olah.c` | `biner.c`, `main.c` |

### Bersama (hari pertama)

- [ ] Baca soal sampai sama-sama paham.
- [ ] Buat `kata.h` berisi `struct` untuk satu kata (tulisan, panjang, frekuensi) dan struktur 26 kelompok huruf.
- [ ] Tulis daftar fungsi: nama, apa yang masuk, apa yang keluar.
- [ ] Buat file teks kecil untuk uji coba (5 sampai 10 baris, lengkap dengan tag `<url>`, `<title>`, `<body>`).

### Tugas Orang A: `olah.c`

- [ ] Minta nama file input dari user, buka file, baca baris per baris.
- [ ] Lewati isi `<url>` dan `<title>`, proses hanya isi `<body>`.
- [ ] Bersihkan baris: tanda baca dan angka jadi spasi, huruf jadi kecil.
- [ ] Pecah baris menjadi kata dengan `strtok`.
- [ ] Buang kata yang kurang dari 4 huruf.
- [ ] Masukkan kata ke kelompok hurufnya. Kalau sudah ada, tambah frekuensi. Kalau belum, tambahkan dengan frekuensi 1.
- [ ] Urutkan tiap kelompok huruf (bubble sort, selection sort, atau insertion sort).

### Tugas Orang B: `biner.c` dan `main.c`

- [ ] Fungsi **simpan** ke file binari sesuai susunan di atas.
- [ ] Fungsi **baca** file binari dengan urutan yang persis sama.
- [ ] Menu 1 sampai 4 dengan perulangan sampai user memilih Selesai.
- [ ] Pilihan 2: minta n (1 sampai 20), tampilkan n kata teratas tiap huruf, lalu total kata unik dari header.
- [ ] Pilihan 3: cari kata, tampilkan frekuensi dan peringkatnya. Kalau tidak ada, tampilkan pesan.
- [ ] Atur kasus pilihan 2 atau 3 sebelum pilihan 1.

> Keduanya wajib bisa menjelaskan **seluruh** program di video, jadi saling jelaskan bagian masing-masing.

---

## 4. Cara Kerja Berdua

- Tulis satu fungsi kecil, tes dengan `printf`, baru lanjut ke fungsi berikutnya.
- Tes dulu dengan file kecil. Pakai `Data-25K.txt` setelah program berjalan.
- Simpan kode di repo GitHub ini. Biasakan `git pull` sebelum mulai dan `git push` setelah selesai.
- Satu orang satu file supaya tidak bentrok.
- Beri komentar di kode agar mudah dijelaskan saat presentasi.
- Kalau memakai kode dari internet atau referensi lain, catat sumbernya (wajib) dan pastikan paham tiap barisnya.
- Diskusi dengan teman sekelas boleh, tetapi tidak boleh memberikan atau menyalin hasil kerja.

---

## 5. Jadwal

| Tanggal | Kegiatan | Selesai |
|---|---|---|
| 28-30 Nov | Pahami soal, sepakati struct dan fungsi, tanya dosen soal urutan | [ ] |
| 1-6 Des | Masing-masing mengerjakan bagiannya dengan file kecil | [ ] |
| 7-9 Des | Gabungkan kode, perbaiki error, uji dengan `Data-25K.txt` | [ ] |
| 10 Des | Uji kasus aneh (lihat daftar di bawah) | [ ] |
| 11 Des | Tulis laporan | [ ] |
| 12 Des | Rekam video masing-masing (maks. 10 menit), unggah ke YouTube | [ ] |
| 13 Des | Cadangan waktu, cek ulang, kumpulkan sebelum malam | [ ] |

---

## 6. Daftar Pengujian

- [ ] Hasil hitungan tangan pada file kecil sama dengan hasil program.
- [ ] Isi `<url>` dan `<title>` tidak ikut terhitung.
- [ ] Kata kurang dari 4 huruf tidak terhitung.
- [ ] Huruf tanpa kata tampil sebagai `{}`.
- [ ] Total kata unik di layar sama dengan header file binari.
- [ ] Pilihan 2 dan 3 sebelum pilihan 1 tetap berjalan.
- [ ] n di luar 1 sampai 20 ditolak.
- [ ] Kata yang dicari tidak ada: muncul pesan yang sesuai.
- [ ] File input tidak ditemukan atau kosong: program tidak crash.
- [ ] Alur lengkap: input file, pilih 1, pilih 2 (n=3), pilih 3, pilih 4.

---

## 7. Cara Kompilasi dan Menjalankan

```
gcc main.c olah.c biner.c -o bigchallenge
./bigchallenge
```

---

## 8. Pengumpulan

- [ ] **Laporan PDF**: Times New Roman 12, spasi tunggal, A4. Isi: Cover, Permasalahan, Hasil (sertakan tautan YouTube), Referensi, Lampiran (jika ada).
- [ ] **Semua kode** dikompres dalam format zip.
- [ ] Nama file mengikuti contoh `Andi_2608107010101.zip`.
- [ ] Kumpulkan via e-learning sebelum **13 Desember 2026, 23.59 WIB**.

---

## Struktur Folder

```
.
├── README.md
├── kata.h      (kesepakatan bersama)
├── olah.c      (Orang A)
├── biner.c     (Orang B)
├── main.c      (Orang B)
└── contoh.txt  (file uji kecil)
```
