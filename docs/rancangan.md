## Rancangan Program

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
 