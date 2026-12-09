# Rancangan Program

## Rancangan Flowchart
### Flowchart Utama & Login
![Flowchart Utama & Login](img/Proyek-akhir-alpro-Flowchart-awalProgram.drawio.png)

### Flowchart Menu Admin
![Flowchart Menu Admin](img/Proyek-akhir-alpro-Flowchart-loginAdmin.drawio.png)

### Flowchart Sub-proses Registrasi Member
![Flowchart Sub-proses Registrasi Member](img/Sub-proses-RegistrasiMember.drawio.png)

### Flowchart Sub-proses Tambah Tugas
![Flowchart Sub-proses Tambah Tugas](img/Sub-proses-TambahTugas.drawio.png)

### Flowchart Sub-proses Daftar Member
![Flowchart Sub-proses Daftar Member](img/Sub-proses-DaftarMember.drawio.png)

### Flowchart Sub-proses Lihat Semua Tugas
![Flowchart Sub-proses Lihat Semua Tugas](img/Sub-proses-lihat-Tugas.drawio.png)

### Flowchart Sub-proses Cari Tugas Admin
![Flowchart Sub-proses Cari Tugas Admin](img/Sub-proses-CariTugasAdmin.drawio.png)

### Flowchart Sub-proses Urutkan Tugas
![Flowchart Sub-proses Urutkan Tugas](img/Sub-proses-UrutkanTugas.drawio.png)

### Flowchart Sub-proses Mini Dashboard
![Flowchart Sub-proses Mini Dashboard](img/Sub-proses-MiniDashboard.drawio.png)

### Flowchart Menu Member
![Flowchart Menu Member](img/Flowchart-LoginMember.drawio.png)

### Flowchart Sub-proses Member: Lihat Tugas
![Flowchart Sub-proses Member: Lihat Tugas](img/Member-LihatTugas.drawio.png)

### Flowchart Sub-proses Member: Cari Tugas
![Flowchart Sub-proses Member: Cari Tugas](img/Member-CariTugas.drawio.png)

### Flowchart Sub-proses Member: Kumpulkan Tugas
![Flowchart Sub-proses Member: Kumpulkan Tugas](img/Member-KumpulkanTugas.drawio.png)

### Flowchart Sub-proses Member: Lihat Penilaian
![Flowchart Sub-proses Member: Lihat Penilaian](img/Member-Lihat%20Penilaian.drawio.png)

### Flowchart Fungsi hitungPoin
![Flowchart Fungsi hitungPoin](img/Algoritma-hitungPoinMember.drawio.png)

### Flowchart Fungsi cekFormatSesuai
![Flowchart Fungsi cekFormatSesuai](img/Algoritma-Fungsi-cekFormatSesuai.drawio.png)

## Struktur Data (`Structs`)

Program **Teamwork Project (`teamwork.c`)** menggunakan tiga struktur data (`struct`) utama yang saling berelasi untuk mengelola akun pengguna, daftar tugas, hingga riwayat pengumpulan dan penilaian.

---

### 1. Entitas Pengguna (`struct User`)
Menyimpan data akun serta hak akses (*role*) untuk membedakan antara **Admin** dan **Member** saat proses login maupun akses fitur.

```c
struct User {
    char noIdentitas[20];
    char namaLengkap[100];
    char password[50];
    char role[20];
};
```

| Field | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `noIdentitas` | `char[20]` | Nomor identitas unik pengguna (4–10 digit untuk Member, atau kode Admin). |
| `namaLengkap` | `char[100]` | Nama lengkap pengguna yang ditampilkan pada sistem. |
| `password` | `char[50]` | Kata sandi untuk proses autentikasi login. |
| `role` | `char[20]` | Peran pengguna dalam sistem (`Admin` atau `Member`). |

---

### 2. Entitas Master Tugas (`struct Tugas`)
Menyimpan detail informasi tugas yang dibuat oleh Admin serta target member yang ditugaskan.

```c
struct Tugas {
    char kodeTugas[20];
    char namaTugas[100];
    char deskripsi[255];

    char noIdentitasMember[20];

    time_t tanggalDibuat;
    time_t tenggatTugas;

    char formatTugas[50];
};
```

| Field | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `kodeTugas` | `char[20]` | Kode unik tugas yang dihasilkan otomatis secara berurutan (contoh: `TGS001`). |
| `namaTugas` | `char[100]` | Judul atau nama tugas. |
| `deskripsi` | `char[255]` | Penjelasan detail mengenai instruksi pengerjaan tugas. |
| `noIdentitasMember` | `char[20]` | *Foreign key* yang merujuk pada `noIdentitas` milik Member penerima tugas. |
| `tanggalDibuat` | `time_t` | *Timestamp* waktu saat tugas dibuat oleh Admin. |
| `tenggatTugas` | `time_t` | *Timestamp* batas akhir (*deadline*) pengumpulan tugas. |
| `formatTugas` | `char[50]` | Ketentuan format jawaban yang diizinkan (misalnya `PDF`, `DOC/DOCX`, `LINK/URL`, dll.). |

---

### 3. Entitas Transaksi Pengumpulan & Penilaian (`struct Pengumpulan`)
Menyimpan riwayat pengumpulan tugas oleh Member beserta status penyelesaian dan perolehan poinnya.

```c
struct Pengumpulan {
    char kodeTugas[20];
    char noIdentitasMember[20];
    char hasilPengumpulan[255];

    time_t waktuPengumpulan;

    int status;
    int poin;
};
```

| Field | Tipe Data | Keterangan |
| :--- | :--- | :--- |
| `kodeTugas` | `char[20]` | *Foreign key* yang merujuk pada `kodeTugas` yang dikumpulkan. |
| `noIdentitasMember` | `char[20]` | *Foreign key* yang merujuk pada `noIdentitas` milik Member yang mengumpulkan. |
| `hasilPengumpulan` | `char[255]` | Nama file atau tautan URL hasil pengerjaan tugas. |
| `waktuPengumpulan` | `time_t` | *Timestamp* waktu saat Member mengumpulkan tugas. |
| `status` | `int` | Penanda status pengumpulan (`0` = Belum Dikumpulkan, `1` = Sudah Dikumpulkan). |
| `poin` | `int` | Nilai/skor yang dihitung otomatis berdasarkan ketepatan waktu atau keterlambatan pengumpulan. |

---

### Relasi Antar Struktur Data
* **`User` $\rightarrow$ `Tugas` (One-to-Many):** Dihubungkan melalui `noIdentitas` $\leftrightarrow$ `noIdentitasMember`. Satu Member dapat diberikan banyak tugas oleh Admin.
* **`Tugas` $\rightarrow$ `Pengumpulan` (One-to-One):** Dihubungkan melalui `kodeTugas` dan `noIdentitasMember`. Setiap tugas memiliki satu catatan status pengumpulan dan perolehan poin.

## Prototipe Fungsi (`Function Prototypes`)

Program **Teamwork Project (`teamwork.c`)** terdiri dari **47 prototipe fungsi** yang diorganisasikan ke dalam 8 modul fungsional untuk memisahkan tanggung jawab validasi input, manajemen akun, pengelolaan tugas, statistik, hingga antarmuka pengguna.

---

### 1. Modul Utilitas & Validasi (`utils`)
Menangani pembacaan input aman, pembersihan *buffer*, manipulasi string, konversi tanggal/waktu, serta validasi format pengumpulan.

```c
void bersihkanBuffer(void);
int inputAngka(void);
void inputString(char teks[], int ukuran);
bool inputStringWajib(char pesan[], char teks[], int ukuran);
void tampilkanInfoBatal(void);
const char *teksStatus(int status);
void keHurufKecil(char sumber[], char hasil[], int ukuran);
bool mengandung(char teks[], char kataKunci[]);
bool validasiNoIdentitas(char noIdentitas[]);
bool inputNoIdentitas(char pesan[], char teks[], int ukuran);
time_t buatDeadline(int hari, int bulan, int tahun, int jam, int menit);
bool inputDeadline(time_t *hasil);
void tampilkanDurasi(double durasi);
bool ambilEkstensi(const char namaFile[], char ekstensiOut[], int ukuranOut);
bool cekFormatSesuai(const char input[], const char formatTugas[]);
```

| Nama Fungsi | Return | Keterangan |
| :--- | :--- | :--- |
| `bersihkanBuffer` | `void` | Membersihkan sisa karakter pada *input stream* (`stdin`). |
| `inputAngka` | `int` | Membaca input numerik dan menolak karakter non-angka. |
| `inputString` | `void` | Membaca input teks dengan batas ukuran *buffer* yang aman. |
| `inputStringWajib` | `bool` | Memastikan input teks tidak kosong dan mendeteksi perintah batal (`0`). |
| `tampilkanInfoBatal` | `void` | Menampilkan pesan pembatalan proses kepada pengguna. |
| `teksStatus` | `const char*` | Mengonversi kode status integer (`0`/`1`) menjadi label teks. |
| `keHurufKecil` | `void` | Mengubah string ke huruf kecil (*lowercase*) untuk pencarian *case-insensitive*. |
| `mengandung` | `bool` | Mengecek apakah suatu string mengandung kata kunci tertentu. |
| `validasiNoIdentitas` | `bool` | Memvalidasi format nomor identitas (angka sepanjang 4–10 digit). |
| `inputNoIdentitas` | `bool` | Menangani alur input nomor identitas beserta validasi dan opsi batal. |
| `buatDeadline` | `time_t` | Mengonversi komponen tanggal dan jam menjadi nilai *timestamp* (`time_t`). |
| `inputDeadline` | `bool` | Memvalidasi input tenggat waktu agar sesuai kalender dan bukan masa lalu. |
| `tampilkanDurasi` | `void` | Menampilkan selisih waktu/keterlambatan dalam format yang mudah dibaca. |
| `ambilEkstensi` | `bool` | Mengekstrak ekstensi terakhir dari nama file yang diinputkan. |
| `cekFormatSesuai` | `bool` | Memverifikasi kesesuaian ekstensi file atau awalan URL dengan syarat tugas. |

---

### 2. Modul Manajemen Pengguna (`user`)
Mengelola inisialisasi akun Admin, pencarian akun, pengecekan duplikasi identitas, serta pendaftaran dan pemilihan Member.

```c
void inisialisasiAdmin(void);
int cariUser(char noIdentitas[]);
bool cekIdentitas(char noIdentitas[]);
bool isMember(int indexUser);
void tampilkanMember(void);
void tambahMember(void);
int pilihMember(void);
```

| Nama Fungsi | Return | Keterangan |
| :--- | :--- | :--- |
| `inisialisasiAdmin` | `void` | Membuat akun default Administrator saat program pertama kali dijalankan. |
| `cariUser` | `int` | Mencari indeks pengguna di dalam array berdasarkan `noIdentitas`. |
| `cekIdentitas` | `bool` | Mengecek apakah nomor identitas sudah terdaftar sebelumnya. |
| `isMember` | `bool` | Memeriksa apakah pengguna pada indeks tertentu memiliki peran `Member`. |
| `tampilkanMember` | `void` | Menampilkan daftar seluruh pengguna dengan peran `Member`. |
| `tambahMember` | `void` | Menangani alur registrasi akun Member baru oleh Admin. |
| `pilihMember` | `int` | Menampilkan daftar Member dan mengembalikan indeks Member yang dipilih Admin. |

---

### 3. Modul Manajemen Tugas (`tugas`)
Menangani pembuatan tugas baru, pemilihan format file, penampilan detail tugas, pencarian, hingga pengurutan daftar tugas oleh Admin.

```c
bool pilihFormatTugas(char formatOut[], int ukuran);
void tambahTugas(void);
void tampilkanDetailTugas(int index);
void tampilkanSemuaTugas(void);
void cariTugasAdmin(void);
void urutkanTugas(bool ascending);
void menuUrutkanTugas(void);
```

| Nama Fungsi | Return | Keterangan |
| :--- | :--- | :--- |
| `pilihFormatTugas` | `bool` | Menampilkan opsi 9 format tugas (`PDF`, `DOC/DOCX`, `LINK/URL`, dll.) dan menyimpan pilihan. |
| `tambahTugas` | `void` | Menangani alur pembuatan tugas baru dan penetapannya ke Member tertentu. |
| `tampilkanDetailTugas` | `void` | Menampilkan informasi lengkap satu tugas beserta status dan hasil pengumpulannya. |
| `tampilkanSemuaTugas` | `void` | Menampilkan seluruh tugas yang tersimpan di dalam sistem. |
| `cariTugasAdmin` | `void` | Mencari tugas berdasarkan kode tugas, nama tugas, atau nomor identitas Member. |
| `urutkanTugas` | `void` | Mengurutkan array tugas dan pengumpulan secara *ascending* atau *descending*. |
| `menuUrutkanTugas` | `void` | Menampilkan sub-menu pilihan kriteria pengurutan tugas kepada Admin. |

---

### 4. Modul Statistik & Mini Dashboard (`statistik`)
Menghitung metrik agregat dan mengevaluasi peringkat performa Member untuk ditampilkan pada fitur Mini Dashboard.

```c
int hitungJumlahMember(void);
int hitungTugasMember(char noIdentitas[]);
int hitungPengumpulanMember(char noIdentitas[]);
int hitungPoinMember(char noIdentitas[]);
int cariMemberTugasTerbanyak(void);
int cariMemberPengumpulanTerbanyak(void);
int cariMemberPoinTertinggi(void);
double hitungDurasiTugas(int indexTugas);
int cariTugasTercepat(void);
int cariTugasTerlama(void);
void miniDashboard(void);
```

| Nama Fungsi | Return | Keterangan |
| :--- | :--- | :--- |
| `hitungJumlahMember` | `int` | Menghitung total pengguna yang berperan sebagai `Member`. |
| `hitungTugasMember` | `int` | Menghitung jumlah tugas yang diberikan kepada Member tertentu. |
| `hitungPengumpulanMember` | `int` | Menghitung jumlah tugas yang telah dikumpulkan oleh Member tertentu. |
| `hitungPoinMember` | `int` | Menjumlahkan total poin yang diperoleh seorang Member. |
| `cariMemberTugasTerbanyak` | `int` | Mencari indeks Member dengan beban tugas terbanyak. |
| `cariMemberPengumpulanTerbanyak` | `int` | Mencari indeks Member dengan jumlah tugas terkumpul terbanyak. |
| `cariMemberPoinTertinggi` | `int` | Mencari indeks Member dengan akumulasi poin tertinggi. |
| `hitungDurasiTugas` | `double` | Menghitung selisih waktu (detik) dari tugas dibuat hingga dikumpulkan. |
| `cariTugasTercepat` | `int` | Mencari indeks tugas dengan durasi penyelesaian paling cepat. |
| `cariTugasTerlama` | `int` | Mencari indeks tugas dengan durasi penyelesaian paling lama. |
| `miniDashboard` | `void` | Menampilkan ringkasan statistik program dan peringkat peraih rekor. |

---

### 5. Modul Fitur Member (`member`)
Mengelola seluruh interaksi dan kalkulasi penilaian pada sisi pengguna **Member**.

```c
void lihatTugasMember(int indexUser);
void cariTugasMember(int indexUser);
int hitungPoin(time_t waktuMulai, time_t waktuPengumpulan, time_t deadline);
void kumpulkanTugas(int indexUser);
void lihatPenilaianMember(int indexUser);
void menuMember(int indexUser);
```

| Nama Fungsi | Return | Keterangan |
| :--- | :--- | :--- |
| `lihatTugasMember` | `void` | Menampilkan seluruh tugas yang ditugaskan khusus kepada Member yang login. |
| `cariTugasMember` | `void` | Mencari tugas milik Member yang login berdasarkan kode atau nama tugas. |
| `hitungPoin` | `int` | Menghitung skor tugas berdasarkan rasio sisa waktu atau penalti keterlambatan. |
| `kumpulkanTugas` | `void` | Menangani pemilihan tugas, validasi format jawaban, dan pencatatan waktu kumpul. |
| `lihatPenilaianMember` | `void` | Menampilkan riwayat status pengumpulan, poin per tugas, dan total poin Member. |
| `menuMember` | `void` | Menampilkan menu navigasi utama dan menangani percabangan fitur untuk Member. |

---

### 6. Modul Autentikasi (`auth`)
```c
void login(void);
```
* **`login` (`void`):** Menangani proses verifikasi nomor identitas dan kata sandi, lalu mengarahkan pengguna ke `menuAdmin()` atau `menuMember()`.

---

### 7. Modul Navigasi Admin (`admin`)
```c
void menuAdmin(void);
```
* **`menuAdmin` (`void`):** Menampilkan menu navigasi utama dan menangani percabangan seluruh fitur pengelolaan untuk Admin.

---

### 8. Modul Data Awal (`data_dummy`)
```c
void isiDataDummy(void);
```
* **`isiDataDummy` (`void`):** Mengisi data awal sampel (*dummy*) untuk Member, Tugas, dan Pengumpulan saat program dijalankan.

## Rancangan Pseudocode

### Algoritma Penambahan Data Mahasiswa/Siswa
``` bash 
BEGIN
    INPUT NoIdentitas
    WHILE panjang(NoIdentitas) != 7 DO
        OUTPUT "NIM/NISN salah! Harus 10 digit. Masukkan NIM/NISN lagi: "
        INPUT NoIdentitas
    ENDWHILE

    OUTPUT "Masukkan Nama Lengkap"
    INPUT Nama
    WHILE Nama == "" OR NULL DO
        OUTPUT "Nama wajib diisi. Masukkan Nama Lengkap: "
        INPUT Nama
    ENDWHILE
    
    INPUT Password
    WHILE Password == "" OR NULL DO
        OUTPUT "Password wajib diisi. Masukkan Password: "
        INPUT Password
    ENDWHILE

    SET Role = "Member"

    OUTPUT "Pendaftaran akun berhasil untuk ", Nama

    SIMPAN(NoIdentitas, Nama, Password, Role)
END
```

### Algoritma Penambahan Data Tugas
``` bash
BEGIN
    OUTPUT "Masukkan Nama Tugas (wajib diisi!):"
    INPUT NamaTugas
    WHILE NamaTugas == "" OR NULL DO
        OUTPUT "Nama Tugas Wajib diisi. Masukkan Nama Tugas: "
        INPUT Nama
    ENDWHILE

    OUTPUT "Masukkan Deskripsi Tugas (wajib diisi!): "
    INPUT DeskripsiTugas
    WHILE DeskripsiTugas == "" OR NULL DO
        OUTPUT "Deskripsi Tugas Wajib diisi. Masukkan Deskripsi Tugas: "
        INPUT DeskripsiTugas
    ENDWHILE

    OUTPUT "Masukkan Deadline Tugas (wajib diisi!): "
    INPUT DeadlineTugas
    WHILE DeadlineTugas == "" OR NULL OR DeadlineTugas <= NOW() DO
        IF DeadlineTugas == "" THEN
            OUTPUT "Error: waktu deadline tugas wajib diisi!"
        ELSE IF DeadlineTugas <= NOW() THEN
            OUTPUT "Error: Waktu deadline tidak boleh sebelum waktu saat ini!"
        ENDIF

        OUTPUT "Deadline Tugas Wajib diisi. Masukkan Deadline Tugas: "
        INPUT DeadlineTugas
    ENDWHILE
END
```

### Algoritma Autentikasi Login
```bash
BEGIN LOGIN
    SET statusLogin = FALSE

    WHILE statusLogin == FALSE DO
        OUTPUT "Masukkan Nomor Identitas: "
        INPUT noIdentitas

        OUTPUT "Masukkan Password"
        INPUT Password

        IF noIdentitas == "" OR Password == "" THEN
            OUTPUT "NIM/NISN dan Password wajib diisi"
        ELSE 
            SET dataPengguna = CARI_PENGGUNA(noIdentitas dan Password)

            IF dataPengguna == NULL THEN
                OUTPUT "Login gagal! Nomor Identitas atau Password salah. Silahkan coba lagi."
            ELSE
                SET statusLogin = TRUE
                SET sessionPengguna = dataPengguna
            ENDIF
        ENDIF
    ENDWHILE

    OUTPUT "Berhasil Login, Silahkan Masuk ", sesiPengguna.Nama

    IF sesiPengguna.Role == "ADMIN" THEN
        OUTPUT "Mengarahkan ke terminal admin... "
        REDIRECT to dashboard admin
        OUTPUT "Selamat datang, ", Nama
    ELSE IF sesiPengguna.Role == "MEMBER" THEN
        OUTPUT "Mengarahkan ke terminal member... "
        REDIRECT to halaman member
        OUTPUT "Selamat datang, ", Nama
    ENDIF
END
```

### Algoritma Function Cari Pengguna
 