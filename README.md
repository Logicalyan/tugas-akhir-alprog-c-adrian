# SI-ADIL: Sistem Informasi Analisis dan Interaksi Lintas-Anggota

**Penilaian Proyek Kerja Tim (Bahasa C)**

| | |
|---|---|
| **Nama** | Adrian Fatih Nur Muhammad |
| **NIM** | 2604755 |
| **Kelas** | MKB1A |
| **Mata kuliah** | Algoritma dan Pemrograman |

---

## 1. Ringkasan Proyek

### Masalah
Dalam tugas atau proyek kelompok sering terjadi ketimpangan kontribusi (*free-riding*) dan pembagian kerja yang tidak transparan. Tidak ada catatan objektif tentang siapa mengerjakan apa dan kapan selesai, sehingga anggota yang aktif menanggung beban lebih berat. Penanganan yang ada saat ini (teguran lisan atau lapor ke guru/dosen) bersifat subjektif, memicu konflik, dan sulit dibuktikan.

### Calon Pengguna
Pelajar (siswa sekolah menengah dan mahasiswa) yang mengerjakan proyek kelompok, dengan dua peran:
- **Admin:** ketua kelompok atau koordinator tugas.
- **Member:** anggota kelompok.

### Solusi
SI-ADIL adalah program konsol berbahasa C yang:
1. mencatat pembagian tugas secara tertulis (penerima, deskripsi, format jawaban, deadline),
2. menilai ketepatan waktu pengumpulan secara otomatis dalam bentuk poin,
3. merangkum kontribusi setiap anggota lewat *Mini Dashboard*.

### Batasan
1. Skala kelompok belajar: maksimal 20 akun pengguna (termasuk admin) dan 20 tugas, tanpa integrasi ke sistem akademik.
2. Data hanya disimpan di memori (*in-memory array*) selama program berjalan, tanpa basis data atau file permanen.
3. Validasi pengumpulan hanya memeriksa format nama file/URL dan ketepatan waktu. Berkas tidak diunggah dan isinya tidak diperiksa.

---

## 2. Daftar Fitur

**Admin**
- Login dengan nomor identitas dan password.
- Mendaftarkan member (nomor identitas 4–10 digit).
- Menambah tugas: memilih member penerima, format jawaban (9 pilihan: PDF, DOC/DOCX, LINK/URL, ZIP, MP4, MP3, C, FIG, RAR), dan deadline.
- Melihat, mencari, dan mengurutkan tugas (berdasarkan tanggal dibuat, naik atau turun).
- Membuka *Mini Dashboard*: tugas terbanyak, pengumpulan terbanyak, poin tertinggi, serta durasi penyelesaian tercepat dan terlama.

**Member**
- Melihat dan mencari tugas miliknya.
- Mengumpulkan tugas (nama file atau tautan) dengan validasi format.
- Melihat penilaian dan poin.

**Umum**
- Mengetik `0` pada isian teks membatalkan proses dan kembali ke menu.
- Data dummy (5 member, 14 tugas) diisi otomatis setiap program dijalankan.

**Aturan poin** (fungsi `hitungPoin`)

| Kondisi | Poin |
|---|---|
| Sisa waktu ≥ 75% dari total | 100 |
| Sisa waktu ≥ 50% | 95 |
| Sisa waktu ≥ 25% | 90 |
| Sisa waktu ≥ 5% | 85 |
| Sisa waktu < 5% | 80 |
| Terlambat ≤ 5 menit (toleransi) | 80 |
| Terlambat > 5 menit | −10 × ⌈keterlambatan dalam jam⌉ |

---

## 3. Pemetaan Konsep

Program terdiri dari **49 fungsi** dalam 8 modul. Kode sumber berada di `src/final/final.c`.

### Fungsi

| Modul | Jumlah | Fungsi kunci |
|---|---|---|
| `utils` | 15 | `inputAngka`, `inputStringWajib`, `inputDeadline`, `mengandung`, `cekFormatSesuai` |
| `user` | 7 | `cariUser`, `tambahMember`, `pilihMember`, `isMember` |
| `tugas` | 7 | `tambahTugas`, `pilihFormatTugas`, `cariTugasAdmin`, `urutkanTugas` |
| `statistik` | 11 | `hitungPoinMember`, `cariMemberPoinTertinggi`, `cariTugasTercepat`, `miniDashboard` |
| `member` | 6 | `kumpulkanTugas`, `hitungPoin`, `lihatPenilaianMember`, `menuMember` |
| `auth` | 1 | `login` |
| `admin` | 1 | `menuAdmin` |
| `data_dummy` | 1 | `isiDataDummy` |

### Array of Struct

```c
struct User        users[MAX_USER];         // MAX_USER  = 20
struct Tugas       tugas[MAX_TUGAS];        // MAX_TUGAS = 20
struct Pengumpulan pengumpulan[MAX_TUGAS];
int jumlahUser, jumlahTugas, jumlahPengumpulan;
```

| Struct | Field utama | Lokasi |
|---|---|---|
| `User` | `noIdentitas`, `namaLengkap`, `password`, `role` | `src/final/final.c` (array `users`) |
| `Tugas` | `kodeTugas`, `namaTugas`, `deskripsi`, `noIdentitasMember`, `tanggalDibuat`, `tenggatTugas`, `formatTugas` | `src/final/final.c` (array `tugas`) |
| `Pengumpulan` | `kodeTugas`, `noIdentitasMember`, `hasilPengumpulan`, `waktuPengumpulan`, `status`, `poin` | `src/final/final.c` (array `pengumpulan`) |

Relasi: `pengumpulan[i]` selalu berpasangan dengan `tugas[i]` pada indeks yang sama.

### Sorting

| Algoritma | Fungsi | Modul | Keterangan |
|---|---|---|---|
| *Bubble Sort* | `urutkanTugas(ascending)` | `tugas` | Mengurutkan tugas berdasarkan `tanggalDibuat`. Penukaran dilakukan pada array `tugas` dan `pengumpulan` sekaligus agar pasangan data tetap sesuai. |

### Searching

| Algoritma | Fungsi | Modul | Keterangan |
|---|---|---|---|
| *Linear Search* (pencocokan sebagian) | `cariTugasAdmin` | `tugas` | Mencari berdasarkan kode, nomor identitas member, atau nama tugas. |
| *Linear Search* (pencocokan sebagian) | `mengandung` | `utils` | Pembanding tanpa membedakan huruf besar/kecil (`keHurufKecil` + `strstr`). |
| *Linear Search* | `cariUser` | `user` | Mencari akun dengan `strcmp`, mengembalikan indeks atau `-1`. |
| Pencarian nilai maksimum | `cariMemberPoinTertinggi`, `cariTugasTercepat`, dll. | `statistik` | Dipakai pada *Mini Dashboard*. |

---

## 4. Lingkungan, Kompilasi, dan Cara Menjalankan

**Compiler:** GCC (bahasa C)
**Lingkungan pengujian:** Windows + GCC 15.2.0 (MSYS2)

### Kompilasi
Dari folder utama proyek:

```bash
cd src
cd final
gcc final.c -o final
```

### Menjalankan

```bash
# Linux / macOS
./final

# Windows
final.exe
```

### Contoh Penggunaan

1. Jalankan program, lalu pilih menu **Login**.
2. Masuk sebagai **Admin** dengan akun bawaan: nomor identitas `1001`, password `admin123`.
3. Dari menu admin, pilih **Tambah Tugas**, pilih member penerima, isi nama dan deskripsi tugas, pilih format jawaban, lalu isi deadline.
4. Pilih **Mini Dashboard** untuk melihat peringkat anggota.
5. Logout, lalu login sebagai **Member** (mis. salah satu dari 5 member dummy). Pilih **Kumpulkan Tugas**, lalu masukkan nama file (mis. `laporan.pdf`) atau tautan (`https://...`) sesuai format tugas.
6. Pilih **Lihat Penilaian** untuk melihat poin yang diperoleh.

---

## 5. Dokumen dan Tautan

Seluruh dokumen berada di folder [`docs/`](docs/).

| Dokumen | Berkas |
|---|---|
| Usulan masalah | [`docs/usulan-masalah.md`](docs/usulan-masalah.md) |
| Rancangan | [`docs/rancangan.md`](docs/rancangan.md) |
| Laporan akhir | [`docs/laporan.md`](docs/laporan.md) |
| Pengujian | [`docs/pengujian.md`](docs/pengujian.md) |
| Catatan proses | [`docs/catatan-proses.md`](docs/catatan-proses.md) |
| Pernyataan penggunaan AI | [`docs/penggunaan-ai.md`](docs/penggunaan-ai.md) |

**Video presentasi:** https://youtube.com/shorts/_eF_2yjTl9E?si=Uj7W36GiLLGSoC_j

---

## 6. Keterbatasan Program

- Data hilang saat program ditutup, dan data dummy diisi ulang pada setiap eksekusi.
- Password disimpan apa adanya di memori (tanpa enkripsi), dan akun admin bersifat tetap.
- Satu tugas hanya untuk satu member. Belum ada fitur ubah atau hapus member maupun tugas, dan tugas yang sudah dikumpulkan tidak dapat dikumpulkan ulang.
- Berkas tidak diunggah ke server dan isinya tidak diperiksa.
- Kapasitas terbatas pada 20 akun dan 20 tugas.
- *Bubble sort* tanpa penanda "tidak ada pertukaran" sehingga selalu O(n²). Cukup untuk n ≤ 20, tetapi perlu diganti (mis. *merge sort*) jika data membesar.

**Arah pengembangan:** penyimpanan ke file atau basis data, enkripsi password, fitur ubah dan hapus, serta penggantian algoritma pengurutan untuk data yang lebih besar.

---

## 7. Sumber Pustaka dan Kode

**Pustaka standar C** yang digunakan: `stdio.h`, `string.h`, `ctype.h`, `time.h`, `stdbool.h`, dan `math.h` (sesuaikan dengan `#include` pada `final.c`).

**Referensi**

- Petani Kode, Struct di C: https://www.petanikode.com/c-struct/
- Petani Kode, File di C: https://www.petanikode.com/c-file/
- Petani Kode, Fungsi di C: https://www.petanikode.com/c-fungsi/
- Petani Kode, Input dan Output di C: https://www.petanikode.com/c-input-output/
- Petani Kode, Header di C: https://www.petanikode.com/c-header/
- W3Schools, Date and Time di C: https://www.w3schools.com/c/c_date_time.php
- W3Schools, referensi `<time.h>`: https://www.w3schools.com/c/c_ref_time.php
- W3Schools, referensi pustaka standar C: https://www.w3schools.com/c/c_ref_reference.php
- W3Schools, referensi `<stdio.h>`: https://www.w3schools.com/c/c_ref_stdio.php
- W3Schools, referensi `<stdbool.h>`: https://www.w3schools.com/c/c_ref_stdbool.php
- W3Schools, referensi `<ctype.h>`: https://www.w3schools.com/c/c_ref_ctype.php
- W3Schools, referensi `<string.h>`: https://www.w3schools.com/c/c_ref_string.php
- W3Schools, referensi `<math.h>`: https://www.w3schools.com/c/c_ref_math.php