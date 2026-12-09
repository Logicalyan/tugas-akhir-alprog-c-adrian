## Usulan Masalah

### Konteks dan Pengguna
* **Lokasi / Lingkungan:** Lingkungan pendidikan formal, khususnya sekolah menengah dan perguruan tinggi.
* **Pengguna Sasaran:** Pelajar (siswa dan mahasiswa) yang mengerjakan proyek atau tugas kelompok, dengan peran **Admin** (ketua kelompok/koordinator tugas) dan **Member** (anggota kelompok).

---

### Masalah dan Cara Penanganan Saat Ini
* **Permasalahan Utama:** Sering terjadi ketimpangan kontribusi (*free-riding*) dan kurangnya transparansi pembagian kerja dalam pengerjaan tugas atau proyek kelompok. Anggota yang aktif sering kali menanggung beban lebih berat karena tidak adanya catatan objektif mengenai siapa mengerjakan apa dan kapan tugas diselesaikan.
* **Penanganan Saat Ini:** Masalah ini umumnya ditangani secara manual dan subjektif melalui teguran lisan antaranggota atau pelaporan langsung kepada guru maupun dosen pengampu. Cara tersebut sering memicu konflik personal dan sulit dibuktikan karena tidak didukung riwayat pengerjaan yang terdokumentasi dengan rapi.

---

### Bukti Tahap *Empathize*
Berdasarkan hasil pengamatan dan diskusi singkat dengan beberapa mahasiswa yang sedang menjalani tugas proyek berkelompok, ditemukan keluhan umum bahwa pembagian tugas melalui grup percakapan (*chat*) sering tenggelam dan sulit dipantau progresnya.

Beberapa responden menyatakan bahwa tanpa tenggat waktu (*deadline*) per sub-tugas dan catatan penyelesaian yang terlihat jelas, delegasi pekerjaan menjadi tidak merata dan anggota cenderung menunda tugas hingga mendekati batas akhir pengumpulan. Pada beberapa kelompok, ketua yang cenderung lepas tangan baru memberi arahan saat mendekati *deadline*, sehingga kelompok kehilangan waktu untuk memperbaiki hasil. Karena itu, kelompok membutuhkan sistem pemantauan yang lebih praktis agar kontribusi tetap transparan.

---

### Solusi dan Manfaat
* **Bagian Masalah yang Dibantu:** Program **SI-ADIL** mengatasi ketimpangan kontribusi dengan menghadirkan sistem pencatatan delegasi tugas yang tertulis, terstruktur, dan terukur. Melalui pelacakan tenggat waktu serta sistem poin berbasis kecepatan pengumpulan, sistem ini mendorong akuntabilitas individu sekaligus menciptakan dorongan kompetitif yang sehat antaranggota kelompok.
* **Informasi yang Dihasilkan:**
  * **Pencatatan Tugas & Delegasi:** Daftar tugas lengkap beserta deskripsi, format file/tautan yang disyaratkan, tenggat waktu (*deadline*), dan penanggung jawabnya.
  * **Penilaian Otomatis:** Skor/poin otomatis berdasarkan ketepatan waktu pengumpulan (termasuk perhitungan toleransi dan penalti keterlambatan).
  * **Analisis Performa (`Mini Dashboard`):** Peringkat performa anggota (tugas terbanyak, pengumpulan terbanyak, poin tertinggi, hingga durasi penyelesaian tercepat dan terlama).

---

### Batasan Sistem
Agar pengembangan proyek tetap realistis dan sesuai dengan lingkup mata kuliah Algoritma dan Pemrograman, diterapkan beberapa batasan berikut:
1. **Lingkup Pengguna:** Sistem dirancang khusus untuk skala internal kelompok belajar/proyek pelajar (maksimal 20 akun pengguna, termasuk admin, dan 20 tugas) tanpa integrasi ke sistem akademik kampus/sekolah.
2. **Penyimpanan Data:** Data disimpan secara sementara di memori utama (*in-memory array* menggunakan bahasa pemrograman C) selama program berjalan, belum menggunakan basis data (*database*) eksternal maupun penyimpanan file permanen.
3. **Validasi Pengumpulan:** Pemeriksaan pengumpulan berfokus pada kesesuaian format nama file/tautan URL dan ketepatan waktu pengumpulan, belum mencakup pengunggahan fisik berkas ke server (*cloud storage*) maupun pemeriksaan isi konten file secara otomatis.

---

## Rencana Pembuatan Fitur

### Rencana Data
1. **Pembuatan Data Induk Pengguna (`struct User`):** Mengelola data akun Admin (koordinator proyek) dan registrasi data pelajar/Member (nomor identitas 4–10 digit, nama lengkap, kata sandi, dan peran).
2. **Pembuatan Data Induk Tugas (`struct Tugas`):** Mengelola pembuatan tugas oleh Admin, penetapan target Member, penentuan format jawaban (9 jenis format file/URL), serta pengaturan tenggat waktu (*deadline*).

### Rencana Autentikasi
1. **Autentikasi Pengguna (`Login`):** Verifikasi nomor identitas (*case-sensitive*) dan kata sandi untuk memisahkan hak akses menu antara **Admin** (kelola anggota, buat/urutkan tugas, lihat *mini dashboard*) dan **Member** (lihat/cari tugas pribadi, kumpulkan tugas, lihat riwayat penilaian).

### Rencana Relasi dan Transaksi
1. **Pemrosesan Transaksi Pengumpulan & Penilaian (`struct Pengumpulan`):** Menghubungkan entitas `User` dan `Tugas` saat Member mengumpulkan hasil pekerjaan, memvalidasi kesesuaian format jawaban (`cekFormatSesuai`), menghitung perolehan poin berdasarkan waktu pengumpulan (`hitungPoin`), serta merekapitulasi seluruh statistik performa kelompok pada fitur `Mini Dashboard`.