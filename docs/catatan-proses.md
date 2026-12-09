## Catatan Proses Pengembangan (`Process Log`)

Dokumentasi ini merangkum seluruh perjalanan pengerjaan proyek **Teamwork Project (`teamwork.c`)** dari tanggal **28 November 2026** hingga **9 Desember 2026**, yang dibagi ke dalam **3 tahap pengembangan utama** sesuai panduan pengerjaan proyek.

---

### Tahap 1 — Usulan Masalah (28 November - 3 desember 2026)
Pada tahap awal ini dilakukan eksplorasi permasalahan nyata di lingkungan pelajar (siswa dan mahasiswa) ketika mengerjakan proyek atau tugas kelompok, yang dirangkum ke dalam dokumen usulan masalah maksimal 1 halaman:

1. **Identifikasi Masalah, Pengguna & Bukti Konteks:**
   * Mengamati dan berdiskusi dengan beberapa mahasiswa yang mengalami ketimpangan kontribusi (*free-riding*) dan tenggelamnya pembagian tugas di grup percakapan (*chat*).
   * Menetapkan dua peran pengguna utama: **Admin** (ketua/koordinator proyek) dan **Member** (anggota kelompok).
2. **Perumusan Solusi & Batasan Sistem:**
   * Merancang solusi aplikasi konsol berbahasa C untuk pencatatan delegasi tugas secara tertulis, pengaturan tenggat waktu (*deadline*), validasi format pengumpulan, serta pemberian skor otomatis berbasis kedisiplinan waktu.
   * Menetapkan batasan proyek agar realistis: cakupan internal kelompok belajar (maksimal 20 pengguna dan 20 tugas), penyimpanan data sementara berbasis memori (*in-memory array* C), serta validasi berbasis ekstensi file/URL.
3. **Perencanaan Data, *Sorting*, dan *Searching*:**
   * **Rencana Data:** Menetapkan tiga entitas utama, yaitu Data Pengguna (`User`), Data Tugas (`Tugas`), dan Data Pengumpulan (`Pengumpulan`).
   * **Rencana *Searching*:** Fitur pencarian tugas untuk Admin (berdasarkan kode tugas, nama tugas, atau nomor identitas Member secara *case-insensitive*) dan untuk Member (khusus mencari tugas miliknya sendiri).
   * **Rencana *Sorting*:** Fitur pengurutan daftar tugas pada menu Admin berdasarkan urutan waktu pembuatan (terlama ke terbaru secara *ascending*, dan terbaru ke terlama secara *descending*).

---

### Tahap 2 — Rancangan dan Progres (29 November – 7 Desember 2026)
Tahap ini berfokus pada perancangan arsitektur program dan pembangunan kode secara bertahap hingga menghasilkan versi non-final yang dapat dikompilasi dan dijalankan:

1. **Perancangan Flowchart, `Struct`, dan Daftar Fungsi (29–30 November 2026):**
   * Membuat **16 diagram flowchart** modular menggunakan draw.io (alur utama & login, navigasi menu Admin & Member, seluruh sub-proses fitur, serta algoritma `hitungPoin` dan `cekFormatSesuai`).
   * Menyusun definisi `struct User`, `struct Tugas`, dan `struct Pengumpulan`, serta memecah program ke dalam **47 prototipe fungsi** across 8 modul (`utils`, `user`, `tugas`, `statistik`, `member`, `auth`, `admin`, dan `data_dummy`).
2. **Pembangunan Kode Non-Final Bertahap (1–7 Desember 2026):**
   * **Versi Non-Final 1 (1–2 Desember):** Kerangka menu utama, inisialisasi Admin default, sistem autentikasi `login()`, dan navigasi menu Admin & Member yang sudah dapat dijalankan.
   * **Versi Non-Final 2 (3–4 Desember):** Implementasi fitur Admin meliputi `tambahMember()`, `tampilkanMember()`, dan `tambahTugas()` lengkap dengan validasi format kalender *deadline*.
   * **Versi Non-Final 3 (5–7 Desember):** Implementasi fitur Member (`lihatTugasMember`, `cariTugasMember`, `kumpulkanTugas`, `lihatPenilaianMember`), logika penilaian otomatis (`hitungPoin`), validasi ekstensi/link (`cekFormatSesuai`), pengurutan tugas (`urutkanTugas`), statistik `miniDashboard`, serta data sampel awal (`isiDataDummy`).
3. **Kendala Teknis dan Upaya Perbaikannya:**
   * **Kendala:** Pada pengembangan kode non-final, pembacaan input kombinasi antara angka (menggunakan `scanf`) dan teks string sering menyebabkan karakter baris baru (`\n`) tertinggal di *input buffer* (`stdin`). Akibatnya, isian teks berikutnya terlewati otomatis (*skip*) atau program mengalami perulangan tak berujung ketika pengguna memasukkan huruf pada pilihan menu angka.
   * **Upaya Perbaikan:** Membuat fungsi utilitas khusus `bersihkanBuffer()` dan pembungkus input `inputAngka()` serta `inputString()` berbasis `fgets` yang membersihkan sisa karakter di *buffer* setiap kali pembacaan selesai, sekaligus menambahkan validasi ulang apabila input bukan angka atau kosong.

---

### Tahap 3 — Hasil Akhir (8 – 9 Desember 2026)
Tahap penyelesaian proyek mencakup finalisasi kode program, pengujian menyeluruh, serta penyusunan seluruh kelengkapan dokumentasi:

1. **Kode Final (`teamwork.c`):**
   * Menyempurnakan seluruh alur kode sehingga bebas dari peringatan kompilasi, menyeragamkan opsi pembatalan (`0`) di setiap isian, dan memastikan seluruh fitur Admin maupun Member berjalan stabil.
2. **Pengujian (`testcase_teamwork.xlsx` — 8–9 Desember 2026):**
   * Menyusun dan menjalankan **143 skenario pengujian** yang terdiri dari **97 *test case* antarmuka menu**, **44 *test case* unit fungsi** (`hitungPoin` dan `cekFormatSesuai`), serta **2 *test case* manual** keterlambatan waktu nyata (`KM-15` dan `KM-16`).
   * Sebanyak **141 *test case* otomatis dinyatakan Lolos**, sementara 1 kasus ekstrem input `EOF` (`KT-01`) dicatat sebagai temuan evaluasi.
3. **Dokumentasi Laporan, README, Catatan Proses & Pernyataan Bantuan (9 Desember 2026):**
   * Menyusun berkas `README.md` (panduan kompilasi, cara menjalankan program, akun default, dan struktur proyek), laporan lengkap beserta 16 gambar diagram flowchart (`docs/img/`), catatan proses pengembangan, serta pernyataan bantuan.
4. **Tautan Video Demonstrasi (9 Desember 2026):**
   * Merekam dan mengunggah video demonstrasi yang memperlihatkan eksekusi program secara langsung mulai dari proses login, registrasi member, pembuatan dan pengurutan tugas, pemantauan *Mini Dashboard*, hingga pengumpulan tugas dan perhitungan poin Member.
   * **Tautan Video:** `[Masukkan tautan YouTube / Google Drive video demonstrasi Anda di sini]`