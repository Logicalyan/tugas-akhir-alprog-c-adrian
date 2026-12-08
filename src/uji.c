#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include "structs/pengguna.h"
#include "structs/tugas.h"

#define FILEDB       "../data/pengguna.txt"
#define FILEDB_TUGAS "../data/tugas.txt"
#define FILEDB_PENUGASAN "../data/penugasan.txt"
#define FILEDB_PENGUMPULAN     "../data/pengumpulan.txt"
#define FILEDB_PENGUMPULAN_TMP "../data/pengumpulan.tmp"
#define FOLDER_UPLOAD          "../data/upload/"       // Pelajar menaruh file di sini
#define FOLDER_PENGUMPULAN     "../data/pengumpulan/"  // Salinan file yang sudah dikumpulkan
#define FORMAT_BACA  "%d|%d|%49[^|]|%49[^|]|%19[^\n]"
#define FORMAT_TULIS "%d|%d|%s|%s|%s\n"

// Aturan validasi
#define DIGIT_NOID    7      // Panjang No Identitas (maks 9 agar muat di int)
#define MIN_NAMA      3
#define MAX_NAMA      30
#define MIN_PASSWORD  8
#define MAX_PASSWORD  49
#define ADMIN_NOID    1000001  // No Identitas akun admin bawaan (seeder)

#define BUF_INPUT     128
#define BUF_BARIS     256

// Aturan validasi tugas
#define MIN_NAMA_TUGAS  3
#define MAX_NAMA_TUGAS  50
#define MIN_DESKRIPSI   5
#define MAX_DESKRIPSI   100
#define FORMAT_BACA_TUGAS "%9[^|]|%50[^|]|%100[^|]|%10[^|]|%7[^\n]"
#define FORMAT_BACA_PENGUMPULAN "%9[^|]|%d|%100[^|]|%16[^|]|%11[^\n]"
#define MAX_NAMA_FILE   100

// Variabel sesi pengguna yang sedang login
Pengguna userLogin;
bool isLoggedIn = false;

/* ========================================================================
 * HELPER INPUT & VALIDASI
 * ======================================================================== */

// Membersihkan sisa karakter di buffer input
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Membaca satu baris dari stdin (tanpa '\n'). Program berhenti rapi jika input habis (EOF).
void bacaBaris(char *buf, size_t ukuran) {
    if (fgets(buf, ukuran, stdin) == NULL) {
        printf("\nInput berakhir. Program ditutup.\n");
        exit(0);
    }

    size_t panjang = strcspn(buf, "\n");
    if (buf[panjang] == '\n') {
        buf[panjang] = '\0';
    } else {
        bersihkanBuffer(); // Input melebihi buffer -> buang sisanya
    }
}

// Cek string tidak kosong dan seluruhnya berisi digit 0-9
bool hanyaDigit(const char *str) {
    if (str[0] == '\0') return false;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return false;
    }
    return true;
}

// 1. Validasi angka dengan jumlah digit tetap (untuk No Identitas).
//    Dibaca sebagai teks dulu, sehingga input negatif, desimal, atau terlalu besar
//    ditolak dengan aman dan tidak terjadi overflow pada int.
void inputAngkaValid(const char *pesan, int *hasil, int wajibDigit) {
    char buf[BUF_INPUT];
    bool valid = false;

    while (!valid) {
        printf("%s", pesan);
        bacaBaris(buf, sizeof(buf));
        int panjang = (int)strlen(buf);

        if (!hanyaDigit(buf)) {
            printf("Salah! Input harus berupa angka.\n\n");
        } else if (buf[0] == '0') {
            printf("Salah! Tidak boleh diawali angka 0.\n\n");
        } else if (panjang != wajibDigit) {
            printf("Salah! Panjang harus %d digit (terhitung %d digit).\n\n", wajibDigit, panjang);
        } else {
            *hasil = atoi(buf);
            valid = true;
        }
    }
}

// Validasi angka dalam rentang [minNilai, maxNilai] (untuk pilihan menu)
void inputPilihanValid(const char *pesan, int *hasil, int minNilai, int maxNilai) {
    char buf[BUF_INPUT];
    bool valid = false;

    while (!valid) {
        printf("%s", pesan);
        bacaBaris(buf, sizeof(buf));

        if (!hanyaDigit(buf) || strlen(buf) > 9) {
            printf("Salah! Input harus berupa angka.\n\n");
        } else {
            *hasil = atoi(buf);
            if (*hasil < minNilai || *hasil > maxNilai) {
                printf("Salah! Pilihan harus antara %d - %d.\n\n", minNilai, maxNilai);
            } else {
                valid = true;
            }
        }
    }
}

// 2. Validasi string (nama maupun password campuran).
//    Buffer `hasil` minimal berukuran maxPanjang + 1.
//    '|' selalu ditolak karena dipakai sebagai pemisah kolom di file database.
//    bolehSpasi: true untuk nama lengkap (spasi di tengah boleh), false untuk password.
void inputStringValid(const char *pesan, char hasil[], int minPanjang, int maxPanjang,
                    bool wajibCampuran, bool bolehSpasi) {
    char buf[BUF_INPUT];
    bool valid = false;

    while (!valid) {
        printf("%s", pesan);
        bacaBaris(buf, sizeof(buf));
        int panjang = (int)strlen(buf);

        // Cek batas panjang karakter
        if (panjang < minPanjang || panjang > maxPanjang) {
            printf("Salah! Panjang harus antara %d - %d karakter.\n\n", minPanjang, maxPanjang);
            continue;
        }

        // Cek karakter terlarang & campuran huruf-angka
        bool adaHuruf = false, adaAngka = false, adaTerlarang = false;
        for (int i = 0; buf[i] != '\0'; i++) {
            unsigned char ch = (unsigned char)buf[i];
            if (isalpha(ch)) adaHuruf = true;
            if (isdigit(ch)) adaAngka = true;
            if (ch == '|') adaTerlarang = true;
            if (isspace(ch) && !(bolehSpasi && ch == ' ')) adaTerlarang = true;
        }

        if (adaTerlarang) {
            printf(bolehSpasi
                   ? "Salah! Tidak boleh mengandung karakter '|' atau tab.\n\n"
                   : "Salah! Tidak boleh mengandung spasi atau karakter '|'.\n\n");
            continue;
        }

        if (bolehSpasi && (buf[0] == ' ' || buf[panjang - 1] == ' ')) {
            printf("Salah! Tidak boleh diawali atau diakhiri spasi.\n\n");
            continue;
        }

        if (wajibCampuran && (!adaHuruf || !adaAngka)) {
            printf("Salah! Harus mengandung campuran huruf dan angka.\n\n");
            continue;
        }

        strcpy(hasil, buf);
        valid = true;
    }
}

/* ========================================================================
 * HELPER FILE DATABASE
 * ======================================================================== */

const char *roleKeString(Role role) {
    return role == ADMIN ? "ADMIN" : "MEMBER";
}

Role stringKeRole(const char *str) {
    return strcmp(str, "ADMIN") == 0 ? ADMIN : MEMBER;
}

// Parse satu baris file menjadi Pengguna. Return true jika format valid.
bool parseBaris(const char *baris, Pengguna *p) {
    char roleStr[20];

    if (sscanf(baris, FORMAT_BACA, &p->id, &p->noIdentitas, p->nama, p->password, roleStr) != 5) {
        return false;
    }
    p->role = stringKeRole(roleStr);
    return true;
}

void tulisPengguna(FILE *file, const Pengguna *p) {
    fprintf(file, FORMAT_TULIS, p->id, p->noIdentitas, p->nama, p->password, roleKeString(p->role));
}

// Mengambil ID terakhir dari file agar auto-increment rapi
int getLastId() {
    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) return 0;

    Pengguna temp;
    char baris[BUF_BARIS];
    int lastId = 0;

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBaris(baris, &temp) && temp.id > lastId) {
            lastId = temp.id;
        }
    }
    fclose(file);
    return lastId;
}

// Cari pengguna berdasarkan No Identitas. `hasil` boleh NULL jika hanya ingin cek keberadaan.
bool cariPenggunaByNoId(int noIdentitas, Pengguna *hasil) {
    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) return false;

    Pengguna temp;
    char baris[BUF_BARIS];

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBaris(baris, &temp) && temp.noIdentitas == noIdentitas) {
            if (hasil != NULL) *hasil = temp;
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

// Cek apakah No Identitas sudah terdaftar di file
bool noIdentitasSudahTerdaftar(int noIdentitas) {
    return cariPenggunaByNoId(noIdentitas, NULL);
}

/* ========================================================================
 * FITUR UTAMA
 * ======================================================================== */

// 1. Seeder admin: hanya dibuat jika database belum ada (data register tidak ikut terhapus)
void seedAdmin() {
    FILE *cek = fopen(FILEDB, "r");
    if (cek != NULL) {
        fclose(cek);
        return;
    }

    FILE *file = fopen(FILEDB, "w");
    if (file == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return;
    }

    Pengguna daftarSeed[] = {
        {2, ADMIN_NOID, "Administrator", "admin123", ADMIN}
    };
    int jumlahSeed = sizeof(daftarSeed) / sizeof(daftarSeed[0]);

    for (int i = 0; i < jumlahSeed; i++) {
        tulisPengguna(file, &daftarSeed[i]);
    }
    fclose(file);
}

// Helper bersama: input No Identitas (unik), nama, password, lalu simpan ke file.
// Return ID pengguna baru, atau 0 jika gagal menyimpan.
int simpanPenggunaBaru(Role role) {
    Pengguna baru;

    // Ulangi sampai No Identitas valid DAN belum terdaftar
    while (true) {
        inputAngkaValid("Masukkan No Identitas (7 digit)        : ", &baru.noIdentitas, DIGIT_NOID);
        if (!noIdentitasSudahTerdaftar(baru.noIdentitas)) break;
        printf("Salah! No Identitas %d sudah terdaftar.\n\n", baru.noIdentitas);
    }

    inputStringValid("Masukkan Nama (3-30 karakter)         : ", baru.nama, MIN_NAMA, MAX_NAMA, false, true);
    inputStringValid("Masukkan Password (min 8, huruf+angka): ", baru.password, MIN_PASSWORD, MAX_PASSWORD, true, false);

    baru.id = getLastId() + 1;
    baru.role = role;

    FILE *file = fopen(FILEDB, "a");
    if (file == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return 0;
    }
    tulisPengguna(file, &baru);
    fclose(file);

    return baru.id;
}

// 2. Register (publik, selalu role MEMBER)
void registerPengguna() {
    printf("\n=== REGISTRASI PENGGUNA ===\n");

    int id = simpanPenggunaBaru(MEMBER);
    if (id > 0) {
        printf("[+] Registrasi berhasil! ID Anda: %d\n", id);
    }
}

// 2b. Tambah data pengguna oleh admin (role bisa dipilih)
void tambahDataPengguna() {
    int pilihanRole;

    printf("\n=== TAMBAH DATA PENGGUNA ===\n");
    printf("Role pengguna baru:\n");
    printf("1. ADMIN\n");
    printf("2. MEMBER\n");
    inputPilihanValid("Pilih role: ", &pilihanRole, 1, 2);

    Role role = (pilihanRole == 1) ? ADMIN : MEMBER;
    int id = simpanPenggunaBaru(role);
    if (id > 0) {
        printf("[+] Pengguna berhasil ditambahkan! ID: %d | Role: %s\n", id, roleKeString(role));
    }
}

// 3. Login menggunakan No Identitas + password
bool loginPengguna() {
    int inputNoId;
    char inputPassword[MAX_PASSWORD + 1];
    char baris[BUF_BARIS];
    Pengguna temp;

    printf("\n=== LOGIN ===\n");
    inputAngkaValid("No Identitas : ", &inputNoId, DIGIT_NOID);
    inputStringValid("Password     : ", inputPassword, 1, MAX_PASSWORD, false, false);

    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) {
        printf("[!] Database pengguna tidak ditemukan.\n");
        return false;
    }

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBaris(baris, &temp) &&
            temp.noIdentitas == inputNoId &&
            strcmp(temp.password, inputPassword) == 0) {
            userLogin = temp;
            isLoggedIn = true;
            fclose(file);
            printf("\n[+] Login berhasil! Selamat datang, %s.\n", userLogin.nama);
            return true;
        }
    }

    fclose(file);
    printf("\n[!] No Identitas atau password salah.\n");
    return false;
}

// 4. Tampilkan data pengguna
void tampilkanDataPengguna() {
    Pengguna p;
    char baris[BUF_BARIS];

    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) {
        printf("Database kosong.\n");
        return;
    }

    printf("\n+------+--------------+--------------------------------+----------+\n");
    printf("| %-4s | %-12s | %-30s | %-8s |\n", "ID", "No Identitas", "Nama", "Role");
    printf("+------+--------------+--------------------------------+----------+\n");

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBaris(baris, &p)) {
            printf("| %-4d | %-12d | %-30s | %-8s |\n",
                p.id, p.noIdentitas, p.nama, roleKeString(p.role));
        }
    }

    printf("+------+--------------+--------------------------------+----------+\n");
    fclose(file);
}

/* ========================================================================
 * FITUR TUGAS (khusus admin)
 * ======================================================================== */

// Daftar format pengumpulan yang bisa dipilih admin (tambah di sini jika perlu)
static const char *FORMAT_TUGAS[] = {"pdf", "docx", "pptx", "xlsx", "zip", "txt"};
#define JUMLAH_FORMAT ((int)(sizeof(FORMAT_TUGAS) / sizeof(FORMAT_TUGAS[0])))

// Pengaman: fitur tugas hanya boleh dipakai admin yang sedang login
bool wajibAdmin() {
    if (!isLoggedIn || userLogin.role != ADMIN) {
        printf("[!] Akses ditolak. Fitur ini hanya untuk admin.\n");
        return false;
    }
    return true;
}

// --- Validasi khusus tugas ---

bool tahunKabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || tahun % 400 == 0;
}

bool tanggalValid(int hari, int bulan, int tahun) {
    static const int hariPerBulan[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan < 1 || bulan > 12 || hari < 1) return false;

    int maks = hariPerBulan[bulan - 1];
    if (bulan == 2 && tahunKabisat(tahun)) maks = 29;
    return hari <= maks;
}

// Tanggal hari ini sebagai angka YYYYMMDD (mudah dibandingkan)
int hariIniAngka() {
    time_t sekarang = time(NULL);
    struct tm *waktu = localtime(&sekarang);
    return (waktu->tm_year + 1900) * 10000 + (waktu->tm_mon + 1) * 100 + waktu->tm_mday;
}

// Ubah "DD-MM-YYYY" menjadi angka YYYYMMDD
int tanggalKeAngka(const char *ddmmyyyy) {
    return atoi(ddmmyyyy + 6) * 10000 + atoi(ddmmyyyy + 3) * 100 + atoi(ddmmyyyy);
}

// Validasi tanggal format DD-MM-YYYY: tanggal harus nyata (cek kabisat) dan tidak boleh sebelum hari ini.
// Buffer `hasil` minimal 11 byte.
void inputTanggalValid(const char *pesan, char hasil[]) {
    char buf[BUF_INPUT];
    bool valid = false;

    int hariIni = hariIniAngka();

    while (!valid) {
        printf("%s", pesan);
        bacaBaris(buf, sizeof(buf));

        bool formatOk = (strlen(buf) == 10 && buf[2] == '-' && buf[5] == '-');
        for (int i = 0; formatOk && i < 10; i++) {
            if (i != 2 && i != 5 && !isdigit((unsigned char)buf[i])) formatOk = false;
        }

        if (!formatOk) {
            printf("Salah! Format harus DD-MM-YYYY (contoh: 31-12-2026).\n\n");
            continue;
        }

        int hari = atoi(buf), bulan = atoi(buf + 3), tahun = atoi(buf + 6);

        if (!tanggalValid(hari, bulan, tahun)) {
            printf("Salah! Tanggal %s tidak ada di kalender.\n\n", buf);
        } else if (tahun * 10000 + bulan * 100 + hari < hariIni) {
            printf("Salah! Tenggat tidak boleh sebelum hari ini.\n\n");
        } else {
            strcpy(hasil, buf);
            valid = true;
        }
    }
}

// Pilih format pengumpulan dari daftar FORMAT_TUGAS. Buffer `hasil` minimal 8 byte.
void inputFormatValid(const char *pesan, char hasil[]) {
    int pilihan;

    printf("Format pengumpulan:\n");
    for (int i = 0; i < JUMLAH_FORMAT; i++) {
        printf("%d. %s\n", i + 1, FORMAT_TUGAS[i]);
    }
    inputPilihanValid(pesan, &pilihan, 1, JUMLAH_FORMAT);
    strcpy(hasil, FORMAT_TUGAS[pilihan - 1]);
}

// --- Helper file tugas ---

bool parseBarisTugas(const char *baris, Tugas *t) {
    return sscanf(baris, FORMAT_BACA_TUGAS,
                t->kode_tugas, t->nama_tugas, t->deskripsi_tugas,
                t->tenggat_tugas, t->format_tugas) == 5;
}

bool simpanTugas(const Tugas *t) {
    FILE *file = fopen(FILEDB_TUGAS, "a");
    if (file == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return false;
    }
    fprintf(file, "%s|%s|%s|%s|%s\n",
            t->kode_tugas, t->nama_tugas, t->deskripsi_tugas, t->tenggat_tugas, t->format_tugas);
    fclose(file);
    return true;
}

// Cari tugas berdasarkan kode. `hasil` boleh NULL.
bool cariTugas(const char *kode, Tugas *hasil) {
    FILE *file = fopen(FILEDB_TUGAS, "r");
    if (file == NULL) return false;

    Tugas temp;
    char baris[BUF_BARIS];

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBarisTugas(baris, &temp) && strcmp(temp.kode_tugas, kode) == 0) {
            if (hasil != NULL) *hasil = temp;
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

// Membuat kode otomatis: TGS001, TGS002, ... (berdasarkan nomor terbesar di file)
void buatKodeTugas(char *kode) {
    FILE *file = fopen(FILEDB_TUGAS, "r");
    int maks = 0;

    if (file != NULL) {
        Tugas temp;
        char baris[BUF_BARIS];
        int nomor;

        while (fgets(baris, sizeof(baris), file)) {
            if (parseBarisTugas(baris, &temp) &&
                sscanf(temp.kode_tugas, "TGS%d", &nomor) == 1 && nomor > maks) {
                maks = nomor;
            }
        }
        fclose(file);
    }
    snprintf(kode, sizeof(((Tugas *)0)->kode_tugas), "TGS%03u", (unsigned)(maks + 1) % 1000000u);
}

// --- Helper file penugasan (relasi tugas <-> pelajar) ---

bool parseBarisPenugasan(const char *baris, PenugasanTugas *pt) {
    return sscanf(baris, "%9[^|]|%d", pt->kode_tugas, &pt->noIdentitas) == 2;
}

bool sudahDiassign(const char *kode, int noIdentitas) {
    FILE *file = fopen(FILEDB_PENUGASAN, "r");
    if (file == NULL) return false;

    PenugasanTugas pt;
    char baris[BUF_BARIS];

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBarisPenugasan(baris, &pt) &&
            strcmp(pt.kode_tugas, kode) == 0 && pt.noIdentitas == noIdentitas) {
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

bool simpanPenugasan(const char *kode, int noIdentitas) {
    FILE *file = fopen(FILEDB_PENUGASAN, "a");
    if (file == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return false;
    }
    fprintf(file, "%s|%d\n", kode, noIdentitas);
    fclose(file);
    return true;
}

// Cetak daftar No Identitas pelajar yang diberi tugas tertentu (satu baris)
void cetakPelajarTugas(const char *kode) {
    FILE *file = fopen(FILEDB_PENUGASAN, "r");
    int jumlah = 0;

    if (file != NULL) {
        PenugasanTugas pt;
        char baris[BUF_BARIS];

        while (fgets(baris, sizeof(baris), file)) {
            if (parseBarisPenugasan(baris, &pt) && strcmp(pt.kode_tugas, kode) == 0) {
                if (jumlah > 0) printf(", ");
                printf("%d", pt.noIdentitas);
                jumlah++;
            }
        }
        fclose(file);
    }

    if (jumlah == 0) printf("(belum ada)");
    else printf(" (%d pelajar)", jumlah);
    printf("\n");
}

// --- Fitur ---

// Assign tugas ke satu atau lebih pelajar menggunakan No Identitas
void assignTugasKePelajar(const char *kode) {
    int pilihan, noId;
    Pengguna pelajar;

    while (true) {
        printf("\nAssign tugas %s ke pelajar?\n", kode);
        printf("1. Ya, masukkan No Identitas\n");
        printf("2. Selesai\n");
        inputPilihanValid("Pilih: ", &pilihan, 1, 2);
        if (pilihan == 2) break;

        inputAngkaValid("No Identitas pelajar : ", &noId, DIGIT_NOID);

        if (!cariPenggunaByNoId(noId, &pelajar)) {
            printf("[!] No Identitas %d tidak ditemukan.\n", noId);
        } else if (pelajar.role != MEMBER) {
            printf("[!] No Identitas %d adalah akun admin. Tugas hanya untuk pelajar.\n", noId);
        } else if (sudahDiassign(kode, noId)) {
            printf("[!] Tugas %s sudah diassign ke %s (%d).\n", kode, pelajar.nama, noId);
        } else if (simpanPenugasan(kode, noId)) {
            printf("[+] Tugas %s berhasil diassign ke %s (%d).\n", kode, pelajar.nama, noId);
        }
    }
}

// Buat tugas baru, lalu langsung tawarkan assign ke pelajar
void buatTugas() {
    if (!wajibAdmin()) return;

    Tugas t;

    printf("\n=== BUAT TUGAS BARU ===\n");
    buatKodeTugas(t.kode_tugas);
    printf("Kode Tugas (otomatis)              : %s\n", t.kode_tugas);

    inputStringValid("Masukkan Nama Tugas (3-50 karakter): ", t.nama_tugas,
                    MIN_NAMA_TUGAS, MAX_NAMA_TUGAS, false, true);
    inputStringValid("Masukkan Deskripsi (5-100 karakter): ", t.deskripsi_tugas,
                    MIN_DESKRIPSI, MAX_DESKRIPSI, false, true);
    inputTanggalValid("Masukkan Tenggat (DD-MM-YYYY)      : ", t.tenggat_tugas);
    inputFormatValid("Pilih format pengumpulan           : ", t.format_tugas);

    if (!simpanTugas(&t)) return;
    printf("\n[+] Tugas %s berhasil dibuat.\n", t.kode_tugas);

    assignTugasKePelajar(t.kode_tugas);
}

// Tampilkan semua tugas beserta pelajar yang sudah diassign. Return true jika ada tugas.
bool tampilkanDaftarTugas() {
    if (!wajibAdmin()) return false;

    printf("\n=== DAFTAR TUGAS ===\n");

    FILE *file = fopen(FILEDB_TUGAS, "r");
    if (file == NULL) {
        printf("Belum ada tugas.\n");
        return false;
    }

    Tugas t;
    char baris[BUF_BARIS];
    int jumlah = 0;

    while (fgets(baris, sizeof(baris), file)) {
        if (!parseBarisTugas(baris, &t)) continue;
        jumlah++;

        printf("\n[%s] %s\n", t.kode_tugas, t.nama_tugas);
        printf("  Deskripsi : %s\n", t.deskripsi_tugas);
        printf("  Tenggat   : %s\n", t.tenggat_tugas);
        printf("  Format    : %s\n", t.format_tugas);
        printf("  Pelajar   : ");
        cetakPelajarTugas(t.kode_tugas);
    }
    fclose(file);

    if (jumlah == 0) printf("Belum ada tugas.\n");
    return jumlah > 0;
}

// Assign tugas yang sudah ada ke pelajar
void menuAssignTugas() {
    if (!wajibAdmin()) return;
    if (!tampilkanDaftarTugas()) return;

    char kode[10];
    inputStringValid("\nMasukkan kode tugas : ", kode, 1, 9, false, false);
    for (int i = 0; kode[i] != '\0'; i++) {
        kode[i] = (char)toupper((unsigned char)kode[i]);
    }

    if (!cariTugas(kode, NULL)) {
        printf("[!] Tugas dengan kode '%s' tidak ditemukan.\n", kode);
        return;
    }
    assignTugasKePelajar(kode);
}

/* ========================================================================
 * FITUR PENGUMPULAN TUGAS (sisi member)
 * ======================================================================== */

// Pengaman: fitur ini hanya untuk member yang sedang login
bool wajibMember() {
    if (!isLoggedIn || userLogin.role != MEMBER) {
        printf("[!] Akses ditolak. Fitur ini hanya untuk member.\n");
        return false;
    }
    return true;
}

// --- Helper file pengumpulan ---

bool parseBarisPengumpulan(const char *baris, Pengumpulan *pg) {
    return sscanf(baris, FORMAT_BACA_PENGUMPULAN,
                  pg->kode_tugas, &pg->noIdentitas, pg->file_asli,
                  pg->waktu_kumpul, pg->status) == 5;
}

void tulisPengumpulan(FILE *file, const Pengumpulan *pg) {
    fprintf(file, "%s|%d|%s|%s|%s\n",
            pg->kode_tugas, pg->noIdentitas, pg->file_asli, pg->waktu_kumpul, pg->status);
}

// Cari catatan pengumpulan milik satu pelajar untuk satu tugas. `hasil` boleh NULL.
bool cariPengumpulan(const char *kode, int noIdentitas, Pengumpulan *hasil) {
    FILE *file = fopen(FILEDB_PENGUMPULAN, "r");
    if (file == NULL) return false;

    Pengumpulan temp;
    char baris[BUF_BARIS];

    while (fgets(baris, sizeof(baris), file)) {
        if (parseBarisPengumpulan(baris, &temp) &&
            strcmp(temp.kode_tugas, kode) == 0 && temp.noIdentitas == noIdentitas) {
            if (hasil != NULL) *hasil = temp;
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

// Simpan catatan pengumpulan. Jika pelajar sudah pernah mengumpulkan tugas yang sama,
// catatan lamanya diganti (pengumpulan ulang).
bool simpanPengumpulan(const Pengumpulan *baru) {
    FILE *tmp = fopen(FILEDB_PENGUMPULAN_TMP, "w");
    if (tmp == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return false;
    }

    bool ditimpa = false;
    FILE *asli = fopen(FILEDB_PENGUMPULAN, "r");

    if (asli != NULL) {
        Pengumpulan pg;
        char baris[BUF_BARIS];

        while (fgets(baris, sizeof(baris), asli)) {
            if (!parseBarisPengumpulan(baris, &pg)) continue;

            if (strcmp(pg.kode_tugas, baru->kode_tugas) == 0 && pg.noIdentitas == baru->noIdentitas) {
                tulisPengumpulan(tmp, baru);
                ditimpa = true;
            } else {
                tulisPengumpulan(tmp, &pg);
            }
        }
        fclose(asli);
    }

    if (!ditimpa) tulisPengumpulan(tmp, baru);
    fclose(tmp);

    remove(FILEDB_PENGUMPULAN); // Perlu di Windows: rename gagal jika tujuan sudah ada
    if (rename(FILEDB_PENGUMPULAN_TMP, FILEDB_PENGUMPULAN) != 0) {
        printf("[!] Gagal memperbarui catatan pengumpulan.\n");
        return false;
    }
    return true;
}

// --- Validasi & penyalinan file ---

// Cek ekstensi nama file sama dengan format tugas (tanpa membedakan huruf besar/kecil)
bool ekstensiSesuai(const char *namaFile, const char *format) {
    const char *titik = strrchr(namaFile, '.');
    if (titik == NULL || titik == namaFile) return false;
    titik++;

    if (strlen(titik) != strlen(format)) return false;
    for (int i = 0; titik[i] != '\0'; i++) {
        if (tolower((unsigned char)titik[i]) != format[i]) return false;
    }
    return true;
}

// Cek isi file benar-benar sesuai jenisnya (bukan sekadar diganti ekstensinya).
// Return NULL jika valid, atau pesan kesalahan.
const char *cekIsiFile(const char *path, const char *format) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) return "File tidak ditemukan di folder upload.";

    fseek(file, 0, SEEK_END);
    long ukuran = ftell(file);
    rewind(file);

    if (ukuran <= 0) {
        fclose(file);
        return "File kosong.";
    }

    unsigned char head[512];
    size_t n = fread(head, 1, sizeof(head), file);
    fclose(file);

    if (strcmp(format, "pdf") == 0) {
        if (n < 4 || memcmp(head, "%PDF", 4) != 0) return "Isi file bukan PDF yang valid.";
    } else if (strcmp(format, "docx") == 0 || strcmp(format, "pptx") == 0 ||
               strcmp(format, "xlsx") == 0 || strcmp(format, "zip") == 0) {
        // docx/pptx/xlsx pada dasarnya adalah arsip ZIP
        if (n < 4 || (memcmp(head, "PK\x03\x04", 4) != 0 && memcmp(head, "PK\x05\x06", 4) != 0)) {
            return "Isi file bukan format yang valid (arsip ZIP/Office rusak atau salah jenis).";
        }
    } else if (strcmp(format, "txt") == 0) {
        for (size_t i = 0; i < n; i++) {
            if (head[i] == '\0') return "Isi file bukan teks biasa.";
        }
    }
    return NULL;
}

// Salin file sumber ke tujuan (menimpa jika sudah ada)
bool salinFile(const char *sumber, const char *tujuan) {
    FILE *in = fopen(sumber, "rb");
    if (in == NULL) return false;

    FILE *out = fopen(tujuan, "wb");
    if (out == NULL) {
        fclose(in);
        return false;
    }

    char buf[4096];
    size_t n;
    bool ok = true;

    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        if (fwrite(buf, 1, n, out) != n) {
            ok = false;
            break;
        }
    }
    fclose(in);
    if (fclose(out) != 0) ok = false;
    return ok;
}

// --- Fitur ---

// Tampilkan tugas yang diassign ke member yang sedang login beserta status pengumpulannya.
// Return true jika member punya minimal satu tugas.
bool tampilkanTugasSaya() {
    if (!wajibMember()) return false;

    printf("\n=== TUGAS SAYA ===\n");

    FILE *file = fopen(FILEDB_PENUGASAN, "r");
    if (file == NULL) {
        printf("Belum ada tugas untuk Anda.\n");
        return false;
    }

    PenugasanTugas pt;
    Tugas t;
    Pengumpulan pg;
    char baris[BUF_BARIS];
    int jumlah = 0;
    int hariIni = hariIniAngka();

    while (fgets(baris, sizeof(baris), file)) {
        if (!parseBarisPenugasan(baris, &pt) || pt.noIdentitas != userLogin.noIdentitas) continue;
        if (!cariTugas(pt.kode_tugas, &t)) continue;
        jumlah++;

        printf("\n[%s] %s\n", t.kode_tugas, t.nama_tugas);
        printf("  Deskripsi : %s\n", t.deskripsi_tugas);
        printf("  Tenggat   : %s\n", t.tenggat_tugas);
        printf("  Format    : %s\n", t.format_tugas);

        if (cariPengumpulan(t.kode_tugas, userLogin.noIdentitas, &pg)) {
            printf("  Status    : SUDAH DIKUMPULKAN (%s)\n", pg.status);
            printf("              %s | %s\n", pg.file_asli, pg.waktu_kumpul);
        } else if (hariIni > tanggalKeAngka(t.tenggat_tugas)) {
            printf("  Status    : BELUM DIKUMPULKAN (sudah lewat tenggat)\n");
        } else {
            printf("  Status    : BELUM DIKUMPULKAN\n");
        }
    }
    fclose(file);

    if (jumlah == 0) printf("Belum ada tugas untuk Anda.\n");
    return jumlah > 0;
}

// Kumpulkan tugas: pelajar menaruh file di FOLDER_UPLOAD, lalu mengetik nama filenya
void kumpulkanTugas() {
    if (!wajibMember()) return;
    if (!tampilkanTugasSaya()) return;

    char kode[10];
    Tugas t;

    inputStringValid("\nMasukkan kode tugas : ", kode, 1, 9, false, false);
    for (int i = 0; kode[i] != '\0'; i++) {
        kode[i] = (char)toupper((unsigned char)kode[i]);
    }

    if (!sudahDiassign(kode, userLogin.noIdentitas) || !cariTugas(kode, &t)) {
        printf("[!] Tugas '%s' tidak ada dalam daftar tugas Anda.\n", kode);
        return;
    }

    Pengumpulan lama;
    if (cariPengumpulan(kode, userLogin.noIdentitas, &lama)) {
        printf("[i] Anda sudah mengumpulkan tugas ini (%s). Mengumpulkan ulang akan menimpa file sebelumnya.\n",
               lama.file_asli);
    }

    printf("\nTaruh file (format .%s) di folder %s\n", t.format_tugas, FOLDER_UPLOAD);
    printf("lalu ketik nama filenya saja. Ketik 0 untuk batal.\n");

    char namaFile[MAX_NAMA_FILE + 1];
    char pathSumber[sizeof(FOLDER_UPLOAD) + MAX_NAMA_FILE + 1];

    // Ulangi sampai file lolos semua pengecekan, atau pelajar membatalkan
    while (true) {
        inputStringValid("Nama file : ", namaFile, 1, MAX_NAMA_FILE, false, true);

        if (strcmp(namaFile, "0") == 0) {
            printf("Pengumpulan dibatalkan.\n");
            return;
        }

        if (strpbrk(namaFile, "/\\:") != NULL) {
            printf("Salah! Cukup tulis nama file saja, tanpa lokasi folder.\n\n");
            continue;
        }

        if (!ekstensiSesuai(namaFile, t.format_tugas)) {
            printf("Salah! Tugas ini meminta file berekstensi .%s\n\n", t.format_tugas);
            continue;
        }

        snprintf(pathSumber, sizeof(pathSumber), "%s%s", FOLDER_UPLOAD, namaFile);
        const char *error = cekIsiFile(pathSumber, t.format_tugas);
        if (error != NULL) {
            printf("Salah! %s\n\n", error);
            continue;
        }
        break;
    }

    // Salin ke folder pengumpulan dengan nama baku: KODE_NOIDENTITAS.format
    char pathTujuan[sizeof(FOLDER_PENGUMPULAN) + 40];
    snprintf(pathTujuan, sizeof(pathTujuan), "%s%s_%d.%s",
             FOLDER_PENGUMPULAN, t.kode_tugas, userLogin.noIdentitas, t.format_tugas);

    if (!salinFile(pathSumber, pathTujuan)) {
        printf("[!] Gagal menyimpan file. Pastikan folder %s sudah dibuat.\n", FOLDER_PENGUMPULAN);
        return;
    }

    // Catat pengumpulan
    Pengumpulan baru;
    strcpy(baru.kode_tugas, t.kode_tugas);
    baru.noIdentitas = userLogin.noIdentitas;
    strcpy(baru.file_asli, namaFile);

    time_t sekarang = time(NULL);
    strftime(baru.waktu_kumpul, sizeof(baru.waktu_kumpul), "%d-%m-%Y %H:%M", localtime(&sekarang));
    strcpy(baru.status, hariIniAngka() > tanggalKeAngka(t.tenggat_tugas) ? "TERLAMBAT" : "TEPAT_WAKTU");

    if (simpanPengumpulan(&baru)) {
        printf("\n[+] Tugas %s berhasil dikumpulkan (%s) pada %s.\n",
               baru.kode_tugas, baru.status, baru.waktu_kumpul);
    }
}

// 5. Dashboard setelah login
void menuDashboard() {
    int pilihan;

    while (isLoggedIn) {
        bool admin = (userLogin.role == ADMIN);

        printf("\n=== DASHBOARD (%s) ===\n", roleKeString(userLogin.role));
        printf("ID: %d | No Identitas: %d | Nama: %s\n", userLogin.id, userLogin.noIdentitas, userLogin.nama);
        printf("----------------------------------------\n");

        if (admin) {
            printf("1. Tampilkan Semua Pengguna\n");
            printf("2. Tambah Data Pengguna\n");
            printf("3. Buat Tugas\n");
            printf("4. Daftar Tugas\n");
            printf("5. Assign Tugas ke Pelajar\n");
            printf("6. Logout\n");
            inputPilihanValid("Pilih menu: ", &pilihan, 1, 6);

            switch (pilihan) {
                case 1: tampilkanDataPengguna(); break;
                case 2: tambahDataPengguna();    break;
                case 3: buatTugas();             break;
                case 4: tampilkanDaftarTugas();  break;
                case 5: menuAssignTugas();       break;
                case 6:
                    printf("\n[+] Anda telah logout.\n");
                    isLoggedIn = false;
                    break;
            }
        } else {
            printf("1. Cek Profil Saya\n");
            printf("2. Tugas Saya\n");
            printf("3. Kumpulkan Tugas\n");
            printf("4. Logout\n");
            inputPilihanValid("Pilih menu: ", &pilihan, 1, 4);

            switch (pilihan) {
                case 1:
                    printf("\n[Profil] ID: %d | No Identitas: %d | Nama: %s | Role: %s\n",
                           userLogin.id, userLogin.noIdentitas, userLogin.nama,
                           roleKeString(userLogin.role));
                    break;
                case 2: tampilkanTugasSaya(); break;
                case 3: kumpulkanTugas();     break;
                case 4:
                    printf("\n[+] Anda telah logout.\n");
                    isLoggedIn = false;
                    break;
            }
        }
    }
}

int main() {
    seedAdmin();

    int pilihan;
    while (true) {
        printf("\n=== SISTEM AUTENTIKASI ===\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Keluar\n");

        inputPilihanValid("Pilih menu: ", &pilihan, 1, 3);

        switch (pilihan) {
            case 1:
                if (loginPengguna()) {
                    menuDashboard();
                }
                break;
            case 2:
                registerPengguna();
                break;
            case 3:
                printf("Program selesai.\n");
                return 0;
        }
    }
}