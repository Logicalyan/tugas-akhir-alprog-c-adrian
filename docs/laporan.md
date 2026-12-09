# Laporan Akhir — Teamwork Project

**SI-ADIL: Sistem Informasi Analisis Dan Interaksi Lintas-Anggota (Penilaian Proyek Kerja Tim) (Bahasa C)**
Mata kuliah: Algoritma dan Pemrograman

---

## 1. Analisis Masalah

**Konteks.** Tugas dan proyek kelompok di sekolah menengah dan perguruan tinggi umumnya dikoordinasi oleh seorang ketua (**Admin**) dan dikerjakan oleh anggota (**Member**).

**Masalah utama.** Terjadi ketimpangan kontribusi (*free-riding*) dan pembagian kerja yang tidak transparan. Tidak ada catatan objektif tentang siapa mengerjakan apa dan kapan selesai, sehingga anggota yang aktif menanggung beban lebih berat.

**Penanganan saat ini.** Masalah ditangani lewat teguran lisan antaranggota atau laporan kepada guru/dosen. Cara ini subjektif, memicu konflik personal, dan sulit dibuktikan karena tidak ada riwayat pengerjaan yang terdokumentasi.

**Kebutuhan yang dirumuskan.** Diperlukan alat yang (1) mencatat pembagian tugas secara tertulis, (2) menetapkan tenggat per tugas, (3) menilai ketepatan waktu secara objektif, dan (4) merangkum kontribusi setiap anggota.

## 2. Bukti Tahap *Empathize*

Pengamatan dan diskusi singkat dengan beberapa mahasiswa yang sedang mengerjakan proyek akhir berkelompok menghasilkan dua temuan: pembagian tugas lewat grup *chat* mudah tenggelam dan sulit dipantau, dan tanpa tenggat per sub-tugas serta catatan penyelesaian yang jelas, anggota cenderung menunda hingga mendekati batas akhir sehingga ketua sulit menilai kontribusi secara adil.

| Temuan | Kebutuhan | Fitur yang menjawab |
|---|---|---|
| Tugas di *chat* tenggelam, sulit dipantau | Catatan tugas terpusat dan terstruktur | Tambah Tugas (penerima, deskripsi, format), Lihat dan Cari Tugas |
| Tanpa tenggat per tugas, anggota menunda | Tenggat dan insentif mengumpulkan lebih awal | Deadline per tugas, poin berbasis sisa waktu |
| Ketua sulit menilai secara adil | Penilaian objektif dan perbandingan antaranggota | Poin otomatis, Mini Dashboard |

## 3. Solusi dan Manfaat

**SI-ADIL** adalah program konsol berbahasa C dengan dua peran:

- **Admin:** mendaftarkan member, membuat tugas (menentukan member penerima, format jawaban dari 9 pilihan, dan deadline), melihat, mencari, dan mengurutkan tugas, serta membuka *Mini Dashboard*.
- **Member:** melihat dan mencari tugas miliknya, mengumpulkan tugas (nama file atau tautan), dan melihat penilaian.

**Informasi yang dihasilkan:**

1. **Pencatatan tugas dan delegasi:** deskripsi, format jawaban, deadline, dan penanggung jawab.
2. **Penilaian otomatis:** poin dari ketepatan waktu, termasuk toleransi dan penalti keterlambatan.
3. **Analisis performa:** tugas terbanyak, pengumpulan terbanyak, poin tertinggi, serta durasi penyelesaian tercepat dan terlama.

Manfaatnya adalah akuntabilitas individu dan dorongan kompetitif yang sehat antaranggota.

## 4. Rancangan Data

Program memakai tiga `struct` yang disimpan dalam array global.

| Struct | Field utama | Peran |
|---|---|---|
| `User` | `noIdentitas`, `namaLengkap`, `password`, `role` | Akun dan hak akses (admin atau member) |
| `Tugas` | `kodeTugas`, `namaTugas`, `deskripsi`, `noIdentitasMember`, `tanggalDibuat`, `tenggatTugas`, `formatTugas` | Data induk tugas dan penerimanya |
| `Pengumpulan` | `kodeTugas`, `noIdentitasMember`, `hasilPengumpulan`, `waktuPengumpulan`, `status`, `poin` | Transaksi pengumpulan dan penilaian |

```c
struct User        users[MAX_USER];         // MAX_USER  = 20
struct Tugas       tugas[MAX_TUGAS];        // MAX_TUGAS = 20
struct Pengumpulan pengumpulan[MAX_TUGAS];
int jumlahUser, jumlahTugas, jumlahPengumpulan;   // banyak data yang terisi
```

**Relasi:** `User` 1 ── * `Tugas` 1 ── 1 `Pengumpulan`. Satu member dapat menerima banyak tugas (dihubungkan `noIdentitas` dan `noIdentitasMember`), dan tiap tugas memiliki tepat satu catatan pengumpulan (dihubungkan `kodeTugas`).

**Penerapan relasi.** Secara logis relasi memakai `kodeTugas`, tetapi secara fisik `pengumpulan[i]` selalu berpasangan dengan `tugas[i]` pada indeks yang sama. Karena itu setiap operasi yang menukar posisi tugas, seperti pengurutan, harus menukar kedua array sekaligus. Kode tugas dibuat otomatis berurutan (`TGS001`, `TGS002`, ...), dan `status` bernilai `0` (belum dikumpulkan) atau `1` (sudah dikumpulkan).

## 5. Algoritma

### 5.1 Alur utama

1. `main` menyiapkan akun admin dan data dummy, lalu menampilkan menu **Login / Keluar** dalam satu perulangan.
2. `login` mencari pengguna lewat `cariUser`, mencocokkan password, lalu memeriksa role.
3. Admin masuk ke `menuAdmin`, member masuk ke `menuMember`, dan keduanya berulang sampai logout.

Pada setiap isian teks, mengetik `0` membatalkan proses dan kembali ke menu.

### 5.2 Pengumpulan tugas dan perhitungan poin

`kumpulkanTugas` menampilkan tugas milik member yang belum dikumpulkan, meminta nama file atau tautan, memvalidasinya dengan `cekFormatSesuai` (ditolak dan diulang jika tidak sesuai), mencatat waktu sekarang, memanggil `hitungPoin`, lalu menyimpan hasil dan status.

```
total ← deadline − waktuTugasDibuat
jika dikumpulkan SETELAH deadline:
    terlambat ≤ 300 detik   → poin 80            (toleransi 5 menit)
    terlambat > 300 detik   → poin −10 × ⌈terlambat ÷ 3600⌉
selain itu:
    rasio ← (deadline − waktuKumpul) ÷ total
    rasio ≥ 0,75 → 100 | ≥ 0,50 → 95 | ≥ 0,25 → 90 | ≥ 0,05 → 85 | selain itu → 80
```

Semakin awal tugas dikumpulkan, semakin besar sisa waktunya dan semakin tinggi poinnya.

### 5.3 Validasi format (`cekFormatSesuai`)

```
format tugas berupa label, mis. "DOC/DOCX" atau "LINK/URL"
pecah label pada tanda "/" menjadi daftar pilihan
untuk tiap pilihan:
    jika pilihan adalah link atau url → terima bila input diawali http:// atau https://
    selain itu → terima bila ekstensi terakhir nama file (huruf kecil) sama dengan pilihan
tolak bila tidak ada pilihan yang cocok
```

Format dibatasi pada 9 pilihan: PDF, DOC/DOCX, LINK/URL, ZIP, MP4, MP3, C, FIG, dan RAR.

### 5.4 Mini Dashboard

Peringkat dicari dengan **pencarian nilai maksimum**: seluruh member diperiksa satu per satu, dan indeks dengan nilai terbesar disimpan (pembanding `>`, sehingga jika seri, yang lebih dahulu menang). Cara yang sama dipakai untuk tugas terbanyak, pengumpulan terbanyak, poin tertinggi, serta durasi tercepat dan terlama (durasi = `waktuPengumpulan − tanggalDibuat`).

## 6. Pembagian Fungsi

Program terdiri dari **49 fungsi** dalam 8 modul. Setiap fungsi memegang satu tanggung jawab, fungsi validasi mengembalikan `bool`, dan pembacaan input dipisahkan dari logika pengolahan.

| Modul | Jumlah | Fungsi kunci | Tanggung jawab |
|---|---|---|---|
| `utils` | 15 | `inputAngka`, `inputStringWajib`, `inputDeadline`, `mengandung`, `cekFormatSesuai` | Input aman, validasi, waktu, format file |
| `user` | 7 | `cariUser`, `tambahMember`, `pilihMember`, `isMember` | Akun dan member |
| `tugas` | 7 | `tambahTugas`, `pilihFormatTugas`, `cariTugasAdmin`, `urutkanTugas` | Pengelolaan tugas oleh admin |
| `statistik` | 11 | `hitungPoinMember`, `cariMemberPoinTertinggi`, `cariTugasTercepat`, `miniDashboard` | Agregat dan peringkat |
| `member` | 6 | `kumpulkanTugas`, `hitungPoin`, `lihatPenilaianMember`, `menuMember` | Fitur dan penilaian member |
| `auth` | 1 | `login` | Verifikasi dan pengarahan sesuai role |
| `admin` | 1 | `menuAdmin` | Navigasi admin |
| `data_dummy` | 1 | `isiDataDummy` | Data awal sampel (5 member, 14 tugas) |

## 7. Pemilihan Algoritma Sorting dan Searching

### 7.1 Sorting: *Bubble Sort*

`urutkanTugas(ascending)` mengurutkan tugas berdasarkan `tanggalDibuat`, dari terlama ke terbaru atau sebaliknya.

```
untuk i dari 0 sampai n−2:
    untuk j dari 0 sampai n−i−2:
        jika tugas[j] dan tugas[j+1] urutannya terbalik (menurut arah):
            tukar tugas[j] dengan tugas[j+1]
            tukar pengumpulan[j] dengan pengumpulan[j+1]
```

| Alasan | Penjelasan |
|---|---|
| Data kecil | Dengan n ≤ 20, jumlah perbandingan paling banyak n(n−1)/2 = 190, sehingga waktunya tidak terasa. Algoritma O(n log n) tidak memberi manfaat nyata. |
| Sederhana | Mudah dibuktikan benar, mudah digambarkan dengan *flowchart*, dan sesuai lingkup mata kuliah. |
| Stabil | Penukaran hanya terjadi jika urutan benar-benar terbalik, sehingga tugas bertanggal sama mempertahankan urutan semula. |
| *In-place* | Tidak memerlukan array tambahan. |
| Menjaga pasangan data | Penukaran pada dua array sekaligus menjaga status dan poin tetap menempel pada tugasnya. `qsort` bawaan C memerlukan perubahan struktur data untuk menjamin hal ini. |

**Kelemahan:** implementasi ini tanpa penanda "tidak ada pertukaran", sehingga selalu O(n²) perbandingan. Jika data membesar hingga ribuan, perlu diganti dengan *merge sort* atau `qsort`.

### 7.2 Searching: *Linear Search* dengan pencocokan sebagian

`cariTugasAdmin` memeriksa setiap tugas dan menampilkan yang kode, nomor identitas member, atau namanya **mengandung** kata kunci. Pencocokan dilakukan fungsi `mengandung` (`keHurufKecil` lalu `strstr`), sehingga tidak membedakan huruf besar dan kecil, dan kata kunci `lap` menemukan "Laporan Praktikum". `cariUser` memakai *linear search* dengan `strcmp` untuk mencari akun dan mengembalikan indeks atau `-1`.

| Alasan | Penjelasan |
|---|---|
| Data tidak terurut menurut kunci | Data hanya bisa terurut menurut tanggal dibuat, sedangkan *binary search* mensyaratkan urutan pada kunci yang dicari. |
| Pencarian sebagian pada banyak field | *Binary search* hanya cocok untuk pencocokan persis pada satu kunci. |
| Hasil bisa lebih dari satu | Penelusuran seluruh data otomatis menemukan semua tugas yang cocok. |
| Biaya kecil | O(n); untuk n ≤ 20 paling banyak 60 pemeriksaan (3 field × 20 tugas) per pencarian. |

## 8. Batasan Sistem

1. **Lingkup pengguna:** untuk skala kelompok belajar (maksimal 20 akun pengguna, termasuk admin, dan 20 tugas), tanpa integrasi ke sistem akademik sekolah atau kampus.
2. **Penyimpanan data:** data hanya berada di memori (*in-memory array*) selama program berjalan, tidak ada basis data maupun file permanen. Saat program ditutup data hilang, dan data dummy diisi ulang pada setiap eksekusi.
3. **Validasi pengumpulan:** hanya memeriksa kesesuaian format nama file atau URL dan ketepatan waktu. Berkas tidak diunggah ke server dan isinya tidak diperiksa.
4. **Keamanan:** password disimpan apa adanya di memori (tanpa enkripsi), dan akun admin bersifat tetap.
5. **Fitur data:** satu tugas ditujukan untuk satu member. Belum ada fitur ubah atau hapus member maupun tugas, dan tugas yang sudah dikumpulkan tidak dapat dikumpulkan ulang.

**Arah pengembangan:** menyimpan data ke file atau basis data, mengenkripsi password, menambah fitur ubah dan hapus, serta mengganti algoritma pengurutan jika data jauh lebih besar.

---

# Lampiran

**Lampiran A — Rancangan program.** 16 *flowchart* (alur utama, menu admin dan member, tiap sub-proses, `hitungPoin`, `cekFormatSesuai`), struktur `struct` lengkap, dan prototipe 49 fungsi beserta keterangannya: berkas `rancangan.md`.

**Lampiran B — Hasil pengujian.** 15 skenario uji (alur normal, pencarian, pengurutan, dan validasi input): berkas `pengujian.md`.

**Lampiran C — Contoh perhitungan poin pada data dummy.**

| Member | Tugas | Total waktu | Sisa atau telat | Rasio atau penalti | Poin |
|---|---|---|---|---|---|
| Budi | Laporan Praktikum | 3 hari | sisa 2 hari | 2÷3 = 66,7% | 95 |
| Budi | Slide Presentasi | 72 jam | sisa 8 jam | 8÷72 = 11,1% | 85 |
| Siti | Makalah Basis Data | 3 hari | telat 90 menit | −10 × ⌈1,5⌉ | −20 |
| Andi | Video Demo | 3 hari | sisa 20 menit | 0,46% (<5%) | 80 |
| Putri | Rekaman Podcast | 96 jam | sisa 30 jam | 30÷96 = 31,3% | 90 |
| Putri | Source Code Proyek | 96 jam | sisa 12 jam | 12÷96 = 12,5% | 85 |
| Rizky | Laporan Akhir | 4 hari | telat 45 menit | −10 × ⌈0,75⌉ | −10 |
| Rizky | Repositori Proyek | 96 jam | sisa 60 jam | 60÷96 = 62,5% | 95 |
| Rizky | Rekaman Penjelasan | 72 jam | sisa 10 jam | 10÷72 = 13,9% | 85 |

Total poin: Budi 180, Putri 175, Rizky 170, Andi 80, Siti −20.

*Catatan:* data dummy berisi 14 tugas. Tabel di atas memuat 9 tugas yang sudah dikumpulkan, sedangkan 5 tugas lainnya belum dikumpulkan sehingga belum memiliki poin.