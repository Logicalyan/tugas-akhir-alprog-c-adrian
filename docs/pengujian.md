# Test-Case Program SI-ADIL (`final.c`)

Hasil aktual diperoleh dengan mengompilasi dan menjalankan `final.c` menggunakan input yang tertulis pada setiap skenario.

**Catatan:**
- `struct.h` tidak ikut terunggah, sehingga dibuat versi sederhana agar program dapat dikompilasi. Logika `final.c` tidak diubah.
- `main()` selalu memanggil `isiDataDummy()`, jadi program tidak pernah benar-benar kosong. Skenario "belum ada data" memakai member baru yang belum punya tugas.
- Tanggal pada hasil pengurutan bergantung pada waktu eksekusi (9 Des 2026). Urutan kode tugas tetap sama.

## Tabel Test-Case

| No. | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | **Alur normal (admin tambah tugas).** Login `1001` / `admin123` → menu 7 → pilih member 1 → nama `Tugas Uji` → deskripsi `Deskripsi uji` → format `1` (PDF) → deadline `15 12 2027 10 00` | Tugas tersimpan dan kode tugas ditampilkan | Muncul "Tugas berhasil dibuat!", Kode Tugas `TGS015`, Member `[2024001] Budi Santoso` | Berhasil | Kode tugas dibuat otomatis (`TGS` + nomor urut) |
| 2 | **Alur normal (member mengumpulkan tugas).** Login `2024001` / `budi123` → menu 3 → pilih tugas 1 (Quiz Bab 3, format DOC/DOCX) → isi `quiz.docx` | Pengumpulan diterima, status berubah, poin dihitung | "Pengumpulan berhasil!", Poin: `100` (sisa waktu 83% dari total durasi, kategori ≥75%) | Berhasil | Poin 100 karena pengumpulan jauh sebelum deadline |
| 3 | **Belum ada data.** Admin registrasi member baru `2025001` / `Putri Lestari` / `putri123` → logout → login sebagai Putri → menu 1, 3, dan 4 | Muncul pesan bahwa belum ada tugas, tanpa error | Menu 1: "Belum ada tugas yang diberikan kepada Anda." Menu 3: pesan yang sama. Menu 4: "Anda belum memiliki tugas." | Berhasil | Kondisi "kosong" dicapai lewat member baru karena data dummy selalu terisi |
| 4 | **Pencarian ditemukan.** Login admin → menu 3 → kata kunci `laporan` (huruf kecil) | Menampilkan semua tugas yang namanya mengandung "laporan", tanpa membedakan huruf besar/kecil | "TUGAS DITEMUKAN": `TGS001 Laporan Praktikum` (2024001) dan `TGS012 Laporan Akhir` (2024005) | Berhasil | *Case-insensitive*; juga mencocokkan kode dan identitas member |
| 5 | **Pencarian tidak ditemukan.** Login admin → menu 3 → kata kunci `zzzxyz` | Muncul pesan tidak ditemukan | "Tugas tidak ditemukan." | Berhasil | |
| 6 | **Pengurutan terlama → terbaru.** Urutan awal tidak teratur: TGS001 (3 Des), TGS002 (5 Des), TGS003 (8 Des), TGS004 (4 Des), TGS005 (6 Des), dst. Login admin → menu 4 → pilih `1` | Data diurutkan menurut tanggal dibuat, dari terlama ke terbaru | "Tugas berhasil diurutkan!" Urutan: TGS009, TGS012 (2 Des) → TGS001, TGS008 (3 Des) → TGS004, TGS013 (4 Des) → TGS002, TGS006, TGS014 (5 Des) → TGS005 (6 Des) → TGS007, TGS010 (7 Des) → TGS003, TGS011 (8 Des) | Berhasil | Data pengumpulan ikut tertukar, sehingga status dan poin tetap menempel pada tugasnya |
| 7 | **Pengurutan terbaru → terlama.** Menu 4 → pilih `2` | Urutan dibalik | Urutan: TGS003, TGS011 (8 Des) → TGS007, TGS010 (7 Des) → TGS005 (6 Des) → TGS002, TGS006, TGS014 (5 Des) → TGS004, TGS013 (4 Des) → TGS001, TGS008 (3 Des) → TGS009, TGS012 (2 Des) | Berhasil | |
| 8 | **Validasi no identitas.** Menu 6 → input `abc`, lalu `12`, lalu `12345678901` | Semua ditolak dan program meminta input ulang | Masing-masing ditolak: "No Identitas harus berupa angka (4-10 digit). Coba lagi." | Berhasil | Syarat: hanya angka, panjang 4–10 digit |
| 9 | **Validasi identitas duplikat.** Lanjutan skenario 8, input `2024001` (sudah terdaftar) | Registrasi ditolak | "Identitas sudah terdaftar!" lalu kembali ke menu admin | Berhasil | |
| 10 | **Validasi input kosong dan pembatalan.** Menu 3 → tekan Enter tanpa isi → ketik `0` | Enter kosong ditolak. `0` membatalkan proses | "Input tidak boleh kosong. Coba lagi." lalu "Dibatalkan. Kembali ke menu." | Berhasil | `0` berlaku sebagai kode batal di semua isian teks |
| 11 | **Validasi deadline.** Menu 7 → isi data tugas → deadline `01 01 2020 10 00`, lalu `31 02 2027 10 00`, lalu `15 12 2027 10 00` | Tanggal lampau dan tanggal yang tidak ada di kalender ditolak. Tanggal valid diterima | Dua input pertama ditolak: "Deadline tidak valid (format DD MM YYYY HH MM, harus di masa depan)." Input ketiga diterima | Berhasil | |
| 12 | **Validasi format file.** Login `2024001` → menu 3 → pilih Quiz Bab 3 (DOC/DOCX) → isi `quiz.pdf`, lalu `quiz.docx` | `quiz.pdf` ditolak, `quiz.docx` diterima | `quiz.pdf`: "[DITOLAK] Format tidak sesuai! Tugas ini mensyaratkan format 'DOC/DOCX'." `quiz.docx`: berhasil | Berhasil | Pengguna dapat mengulang input tanpa keluar dari menu |
| 13 | **Validasi login.** (a) `1001` / `salah`. (b) `9999` / `x` | Login ditolak untuk password salah dan ID tidak terdaftar | (a) "Password salah!" (b) "Identitas tidak ditemukan!" | Berhasil | |
| 14 | **Validasi menu.** (a) Menu utama: ketik `abc`. (b) Menu urutkan: ketik `9`. (c) Pilih nomor tugas `7` (hanya ada 1 pilihan) | Input tidak valid ditolak tanpa program berhenti | (a) "Input harus berupa angka:" (b) "Pilihan tidak valid." (c) "Pilihan tugas tidak valid." | Berhasil | |
| 15 | **Lihat penilaian.** Login `2024001` → menu 4 | Menampilkan status dan poin setiap tugas beserta ringkasan | TGS001 95 poin, TGS002 85 poin, TGS003 belum dikumpulkan (0). Ringkasan: 2 sudah, 1 belum, total poin `180` | Berhasil | Total poin = 95 + 85 |
