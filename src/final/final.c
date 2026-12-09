#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include "struct.h"

//Konfigurasi
#define MAX_USER 20
#define MAX_TUGAS 20
#define MIN_NO_IDENTITAS 4
#define MAX_NO_IDENTITAS 10

#define BELUM_DIKUMPULKAN 0
#define SUDAH_DIKUMPULKAN 1

#define ROLE_ADMIN  "admin"
#define ROLE_MEMBER "member"

#define KODE_BATAL "0"

static const char *const DAFTAR_FORMAT[] = {
    "PDF", "DOC/DOCX", "LINK/URL", "ZIP", "MP4", "MP3", "C", "FIG", "RAR"
};

#define JUMLAH_FORMAT ((int)(sizeof(DAFTAR_FORMAT) / sizeof(DAFTAR_FORMAT[0])))

// Global Variabel
// Array penyimpanan data
struct User users[MAX_USER];
struct Tugas tugas[MAX_TUGAS];
struct Pengumpulan pengumpulan[MAX_TUGAS];

// Variabel jumlah data
int jumlahUser = 0;
int jumlahTugas = 0;
int jumlahPengumpulan = 0;

// Fungsi Prototipe

/* utils */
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

/* user */
    void inisialisasiAdmin(void);
    int cariUser(char noIdentitas[]);
    bool cekIdentitas(char noIdentitas[]);
    bool isMember(int indexUser);
    void tampilkanMember(void);
    void tambahMember(void);
    int pilihMember(void);

/* tugas */
    bool pilihFormatTugas(char formatOut[], int ukuran);
    void tambahTugas(void);
    void tampilkanDetailTugas(int index);
    void tampilkanSemuaTugas(void);
    void cariTugasAdmin(void);
    void urutkanTugas(bool ascending);
    void menuUrutkanTugas(void);

/* statistik */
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

/* member */
    void lihatTugasMember(int indexUser);
    void cariTugasMember(int indexUser);
    int hitungPoin(time_t waktuMulai, time_t waktuPengumpulan, time_t deadline);
    void kumpulkanTugas(int indexUser);
    void lihatPenilaianMember(int indexUser);
    void menuMember(int indexUser);

/* auth */
void login(void);

/* admin */
void menuAdmin(void);

/* data_dummy */
void isiDataDummy(void);

//UTILS
void bersihkanBuffer() {
    int c;

    while (
        (c = getchar()) != '\n' &&
        c != EOF
    ) {}
}

int inputAngka() {
    int angka;
    int hasil;

    while (true) {
        hasil = scanf("%d", &angka);

        if (hasil == EOF) {
            return -1;
        }

        if (hasil == 1) {
            bersihkanBuffer();
            return angka;
        }

        bersihkanBuffer();

        printf("Input harus berupa angka: ");
    }
}

void inputString(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        teks[0] = '\0';
        return;
    }

    int panjang = strlen(teks);

    if (panjang > 0 && teks[panjang - 1] == '\n') {
        teks[panjang - 1] = '\0';
    } else {
        bersihkanBuffer();
    }
}

bool inputStringWajib(char pesan[], char teks[], int ukuran) {
    while (true) {
        printf("%s", pesan);

        inputString(teks, ukuran);

        if (feof(stdin) || ferror(stdin)) {
            return false;
        }

        if (strcmp(teks, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return false;
        }

        if (strlen(teks) > 0) {
            return true;
        }

        printf("Input tidak boleh kosong. Coba lagi.\n");
    }
}

void tampilkanInfoBatal() {
    printf("(Ketik %s pada isian mana pun untuk membatalkan)\n", KODE_BATAL);
}

const char *teksStatus(int status) {
    if (status == SUDAH_DIKUMPULKAN) {
        return "Sudah Dikumpulkan";
    }

    return "Belum Dikumpulkan";
}

void keHurufKecil(char sumber[], char hasil[], int ukuran) {
    int i;

    for (i = 0; i < ukuran - 1 && sumber[i] != '\0'; i++) {
        hasil[i] = tolower((unsigned char)sumber[i]);
    }

    hasil[i] = '\0';
}

bool mengandung(char teks[], char kataKunci[]) {
    char teksKecil[255];
    char kunciKecil[255];

    keHurufKecil(teks, teksKecil, sizeof(teksKecil));
    keHurufKecil(kataKunci, kunciKecil, sizeof(kunciKecil));

    if (strstr(teksKecil, kunciKecil) != NULL) {
        return true;
    }

    return false;
}

bool validasiNoIdentitas(char noIdentitas[]) {
    int panjang = strlen(noIdentitas);

    if (panjang < MIN_NO_IDENTITAS || panjang > MAX_NO_IDENTITAS) {
        return false;
    }

    for (int i = 0; i < panjang; i++) {
        if (noIdentitas[i] < '0' || noIdentitas[i] > '9') {
            return false;
        }
    }

    return true;
}

bool inputNoIdentitas(char pesan[], char teks[], int ukuran) {
    while (true) {
        if (!inputStringWajib(pesan, teks, ukuran)) {
            return false;
        }

        if (validasiNoIdentitas(teks)) {
            return true;
        }

        printf("No Identitas harus berupa angka (%d-%d digit). Coba lagi.\n",
            MIN_NO_IDENTITAS, MAX_NO_IDENTITAS);
    }
}

time_t buatDeadline(int hari, int bulan, int tahun, int jam, int menit) {
    struct tm t = {
        .tm_mday = hari, .tm_mon = bulan - 1, .tm_year = tahun - 1900,
        .tm_hour = jam, .tm_min = menit, .tm_isdst = -1
    };
    time_t waktu = mktime(&t);

    if (waktu == (time_t)-1 || waktu <= time(NULL) ||
        t.tm_mday != hari || t.tm_mon != bulan - 1 || t.tm_year != tahun - 1900 ||
        t.tm_hour != jam || t.tm_min != menit) {
        return 0;
    }

    return waktu;
}

bool inputDeadline(time_t *hasil) {
    char baris[50];
    int hari, bulan, tahun, jam, menit;
    time_t deadline;

    while (true) {
        printf("Masukkan deadline (DD MM YYYY HH MM): ");
        inputString(baris, sizeof(baris));

        if (feof(stdin) || ferror(stdin)) {
            return false;
        }

        if (strcmp(baris, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return false;
        }

        if (sscanf(baris, "%d %d %d %d %d",
            &hari, &bulan, &tahun, &jam, &menit) == 5) {
            deadline = buatDeadline(hari, bulan, tahun, jam, menit);

            if (deadline != 0) {
                *hasil = deadline;
                return true;
            }
        }

        printf("Deadline tidak valid (format DD MM YYYY HH MM, harus di masa depan).\n");
    }
}

void tampilkanDurasi(double durasi) {
    long totalDetik = (long) durasi;

    long hari = totalDetik / 86400;
    long jam = (totalDetik % 86400) / 3600;
    long menit = (totalDetik % 3600) / 60;
    long detik = totalDetik % 60;

    printf("%ld hari %ld jam %ld menit %ld detik\n",
        hari, jam, menit, detik);
}

bool ambilEkstensi(const char namaFile[], char ekstensiOut[], int ukuranOut) {
    if (namaFile == NULL || ekstensiOut == NULL || ukuranOut <= 1) {
        return false;
    }

    if (strstr(namaFile, "://") != NULL) {
        return false;
    }

    const char *titik = strrchr(namaFile, '.');
    if (titik == NULL || titik == namaFile || *(titik + 1) == '\0') {
        return false;
    }

    char temp[64];
    strncpy(temp, titik + 1, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0';

    int len = (int)strlen(temp);
    while (len > 0 && isspace((unsigned char)temp[len - 1])) {
        temp[--len] = '\0';
    }

    if (len == 0) {
        return false;
    }

    keHurufKecil(temp, ekstensiOut, ukuranOut);
    return true;
}

bool cekFormatSesuai(const char input[], const char formatTugas[]) {
    if (input == NULL || input[0] == '\0') {
        return false;
    }

    // Jika formatTugas kosong, izinkan semua input
    if (formatTugas == NULL || formatTugas[0] == '\0') {
        return true;
    }

    bool inputLink = (strncmp(input, "http://", 7) == 0 ||
                    strncmp(input, "https://", 8) == 0);

    char ekstensiInput[50];
    bool punyaEkstensi = ambilEkstensi(input, ekstensiInput, sizeof(ekstensiInput));

    char target[50];
    keHurufKecil((char *)formatTugas, target, sizeof(target));

    // formatTugas dapat berisi beberapa pilihan dipisah '/', mis. "doc/docx"
    for (char *pilihan = strtok(target, "/"); pilihan != NULL; pilihan = strtok(NULL, "/")) {
        if (strcmp(pilihan, "link") == 0 || strcmp(pilihan, "url") == 0) {
            if (inputLink) {
                return true;
            }
        } else if (punyaEkstensi && strcmp(ekstensiInput, pilihan) == 0) {
            return true;
        }
    }

    return false;
}

//function user
void inisialisasiAdmin() {

    strcpy(users[0].noIdentitas, "1001");
    strcpy(users[0].namaLengkap, "Administrator");
    strcpy(users[0].password, "admin123");
    strcpy(users[0].role, ROLE_ADMIN);

    jumlahUser++;

}

int cariUser(char noIdentitas[]) {

    for (int i = 0; i < jumlahUser; i++) {
        if (strcmp(users[i].noIdentitas, noIdentitas) == 0) {
            return i;
        }
    }

    return -1;
}

bool cekIdentitas(char noIdentitas[]) {
    if (cariUser(noIdentitas) != -1) {
        return true;
    }

    return false;
}

bool isMember(int indexUser) {
    return strcmp(users[indexUser].role, ROLE_MEMBER) == 0;
}

void tampilkanMember() {

    printf("\n====================================\n");
    printf("          DAFTAR PENGGUNA\n");
    printf("====================================\n");

    bool ditemukan = false;

    for (int i = 0; i < jumlahUser; i++) {
        if (!isMember(i)) {
            continue;
        }

        ditemukan = true;

        printf("\nNomor Identitas : %s", users[i].noIdentitas);
        printf("\nNama Lengkap    : %s", users[i].namaLengkap);
        printf("\nRole            : %s\n", users[i].role);
    }

    if (!ditemukan) {
        printf("\nBelum ada data member yang terdaftar.\n");
    }

}

void tambahMember() {

    if (jumlahUser >= MAX_USER) {
        printf("\nKapasitas pengguna sudah penuh!\n");
        return;
    }

    char noIdentitas[20];

    printf("\n===== REGISTRASI MEMBER =====\n");
    tampilkanInfoBatal();

    if (!inputNoIdentitas(
        "No Identitas : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    if (cekIdentitas(noIdentitas)) {
        printf("\nIdentitas sudah terdaftar!\n");
        return;
    }

    strcpy(users[jumlahUser].noIdentitas, noIdentitas);

    if (!inputStringWajib(
        "Nama Lengkap : ",
        users[jumlahUser].namaLengkap,
        sizeof(users[jumlahUser].namaLengkap)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Password     : ",
        users[jumlahUser].password,
        sizeof(users[jumlahUser].password)
    )) {
        return;
    }

    strcpy(users[jumlahUser].role, ROLE_MEMBER);

    jumlahUser++;

    printf("\nMember berhasil didaftarkan!\n");

}

int pilihMember() {
    int daftarIndexMember[MAX_USER];
    int jumlahPilihan = 0;

    printf("\nDaftar Member:\n");

    for (int i = 0; i < jumlahUser; i++) {
        if (isMember(i)) {
            daftarIndexMember[jumlahPilihan] = i;
            jumlahPilihan++;

            printf("%d. [%s] %s\n",
                jumlahPilihan,
                users[i].noIdentitas,
                users[i].namaLengkap
            );
        }
    }

    if (jumlahPilihan == 0) {
        printf("Belum ada data member yang terdaftar.\n");
        return -1;
    }

    printf("0. Batal\n");
    printf("Pilih nomor member: ");
    int pilihan = inputAngka();

    if (pilihan == 0) {
        printf("Pemilihan dibatalkan.\n");
        return -1;
    }

    if (pilihan < 1 || pilihan > jumlahPilihan) {
        printf("Pilihan member tidak valid!\n");
        return -1;
    }

    return daftarIndexMember[pilihan - 1];
}

//Function yang kaitannya dengan tugas
bool pilihFormatTugas(char formatOut[], int ukuran) {
    printf("\nFormat pengumpulan:\n");

    for (int i = 0; i < JUMLAH_FORMAT; i++) {
        printf("%d. %s\n", i + 1, DAFTAR_FORMAT[i]);
    }

    printf("0. Batal\n");

    while (true) {
        printf("Pilih nomor format: ");
        int pilihan = inputAngka();

        if (feof(stdin) || ferror(stdin) || pilihan == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return false;
        }

        if (pilihan >= 1 && pilihan <= JUMLAH_FORMAT) {
            strncpy(formatOut, DAFTAR_FORMAT[pilihan - 1], ukuran - 1);
            formatOut[ukuran - 1] = '\0';
            return true;
        }

        printf("Pilihan format tidak valid. Coba lagi.\n");
    }
}

void tambahTugas() {

    if (jumlahTugas >= MAX_TUGAS) {
        printf("\nKapasitas tugas penuh!\n");
        return;
    }

    printf("\n===== TAMBAH TUGAS =====\n");

    int indexMember = pilihMember();
    if (indexMember == -1) {
        return;
    }

    printf("\nMember terpilih: [%s] %s\n", 
        users[indexMember].noIdentitas, 
        users[indexMember].namaLengkap
    );
    tampilkanInfoBatal();

    sprintf(
        tugas[jumlahTugas].kodeTugas,
        "TGS%03d",
        jumlahTugas + 1
    );

    strcpy(
        tugas[jumlahTugas].noIdentitasMember,
        users[indexMember].noIdentitas
    );

    if (!inputStringWajib(
        "Masukkan nama tugas: ",
        tugas[jumlahTugas].namaTugas,
        sizeof(tugas[jumlahTugas].namaTugas)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Deskripsi  : ",
        tugas[jumlahTugas].deskripsi,
        sizeof(tugas[jumlahTugas].deskripsi)
    )) {
        return;
    }

    if (!pilihFormatTugas(
        tugas[jumlahTugas].formatTugas,
        sizeof(tugas[jumlahTugas].formatTugas)
    )) {
        return;
    }

    time(&tugas[jumlahTugas].tanggalDibuat);

    time_t deadline;
    if (!inputDeadline(&deadline)) {
        return;
    }

    tugas[jumlahTugas].tenggatTugas = deadline;

    strcpy(
        pengumpulan[jumlahPengumpulan].kodeTugas,
        tugas[jumlahTugas].kodeTugas
    );

    strcpy(
        pengumpulan[jumlahPengumpulan].noIdentitasMember,
        users[indexMember].noIdentitas
    );

    strcpy(pengumpulan[jumlahPengumpulan].hasilPengumpulan, "");

    pengumpulan[jumlahPengumpulan].status = BELUM_DIKUMPULKAN;
    pengumpulan[jumlahPengumpulan].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    printf("\nTugas berhasil dibuat!\n");
    printf("Kode Tugas : %s\n", tugas[jumlahTugas - 1].kodeTugas);
    printf("Member     : [%s] %s\n", 
        users[indexMember].noIdentitas, 
        users[indexMember].namaLengkap
    );
}

void tampilkanDetailTugas(int index) {
    printf("\n------------------------------\n");

    printf("Kode Tugas : %s\n", tugas[index].kodeTugas);
    printf("Nama Tugas : %s\n", tugas[index].namaTugas);
    printf("Deskripsi  : %s\n", tugas[index].deskripsi);
    printf("Member     : %s\n", tugas[index].noIdentitasMember);

    printf("Dibuat     : %s",
        ctime(&tugas[index].tanggalDibuat));

    printf("Deadline   : %s",
        ctime(&tugas[index].tenggatTugas));

    printf("Format     : %s\n", tugas[index].formatTugas);

    printf("Status     : %s\n", teksStatus(pengumpulan[index].status));

    if (pengumpulan[index].status == SUDAH_DIKUMPULKAN) {
        printf("Hasil      : %s\n",
            pengumpulan[index].hasilPengumpulan);

        printf("Waktu      : %s",
            ctime(&pengumpulan[index].waktuPengumpulan));
    }

    printf("Poin       : %d\n", pengumpulan[index].poin);
}

void tampilkanSemuaTugas() {
    printf("\n===== DAFTAR SELURUH TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada tugas.\n");
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {
        tampilkanDetailTugas(i);
    }
}

void cariTugasAdmin() {
    bool ditemukan = false;

    char kataKunci[100];

    printf("\n===== PENCARIAN TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    printf("Cari berdasarkan kode tugas, identitas member, atau nama tugas.\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kata kunci: ",
        kataKunci,
        sizeof(kataKunci)
    )) {
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        if (
            mengandung(tugas[i].kodeTugas, kataKunci) ||
            mengandung(tugas[i].noIdentitasMember, kataKunci) ||
            mengandung(tugas[i].namaTugas, kataKunci)
        ) {

            if (!ditemukan) {
                printf("\n===== TUGAS DITEMUKAN =====");
            }

            ditemukan = true;
            tampilkanDetailTugas(i);
        }
    }

    if (!ditemukan) {
        printf("\nTugas tidak ditemukan.\n");
    }
}

void urutkanTugas(bool ascending) {

    struct Tugas tempTugas;
    struct Pengumpulan tempPengumpulan;

    for (int i = 0; i < jumlahTugas - 1; i++) {

        for (int j = 0; j < jumlahTugas - i - 1; j++) {

            bool perluTukar = false;

            if (ascending) {

                // Tugas terlama ke terbaru
                if (tugas[j].tanggalDibuat >
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = true;
                }

            } else {

                // Tugas terbaru ke terlama
                if (tugas[j].tanggalDibuat <
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = true;
                }
            }

            if (perluTukar) {

                // Tukar data tugas
                tempTugas = tugas[j];
                tugas[j] = tugas[j + 1];
                tugas[j + 1] = tempTugas;

                // Tukar data pengumpulan
                tempPengumpulan = pengumpulan[j];
                pengumpulan[j] = pengumpulan[j + 1];
                pengumpulan[j + 1] = tempPengumpulan;
            }
        }
    }

    printf("\nTugas berhasil diurutkan!\n");

    tampilkanSemuaTugas();
}

void menuUrutkanTugas() {
    int pilihan;

    printf("\n===== URUTKAN TUGAS =====\n");

    if (jumlahTugas == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    printf("1. Tugas terlama ke terbaru\n");
    printf("2. Tugas terbaru ke terlama\n");

    printf("Pilih pengurutan: ");
    pilihan = inputAngka();

    if (pilihan == 1) {
        urutkanTugas(true);
    } else if (pilihan == 2) {
        urutkanTugas(false);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}

//Function statistik
int hitungJumlahMember() {
    int total = 0;

    for (int i = 0; i < jumlahUser; i++) {
        if (isMember(i)) {
            total++;
        }
    }

    return total;
}

int hitungTugasMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahTugas; i++) {

        if (strcmp(
            tugas[i].noIdentitasMember,
            noIdentitas
        ) == 0) {
            total++;
        }
    }

    return total;
}

int hitungPengumpulanMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {

        if (
            strcmp(
                pengumpulan[i].noIdentitasMember,
                noIdentitas
            ) == 0 &&
            pengumpulan[i].status == SUDAH_DIKUMPULKAN
        ) {
            total++;
        }
    }

    return total;
}

int hitungPoinMember(char noIdentitas[]) {
    int total = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {

        if (
            strcmp(
                pengumpulan[i].noIdentitasMember,
                noIdentitas
            ) == 0 &&
            pengumpulan[i].status == SUDAH_DIKUMPULKAN
        ) {
            total += pengumpulan[i].poin;
        }
    }

    return total;
}

int cariMemberTugasTerbanyak() {
    int indexTerbanyak = -1;
    int maxTugas = 0;

    for (int i = 0; i < jumlahUser; i++) {
        if (isMember(i)) {
            int total = hitungTugasMember(
                users[i].noIdentitas
            );

            if (total > maxTugas) {
                maxTugas = total;
                indexTerbanyak = i;
            }
        }
    }

    return indexTerbanyak;
}

int cariMemberPengumpulanTerbanyak() {
    int indexTerbanyak = -1;
    int maxPengumpulan = 0;

    for (int i = 0; i < jumlahUser; i++) {

        if (isMember(i)) {

            int total = hitungPengumpulanMember(
                users[i].noIdentitas
            );

            if (total > maxPengumpulan) {
                maxPengumpulan = total;
                indexTerbanyak = i;
            }
        }
    }

    return indexTerbanyak;
}

int cariMemberPoinTertinggi() {
    int indexTertinggi = -1;
    int maxPoin = 0;

    for (int i = 0; i < jumlahUser; i++) {

        if (isMember(i)) {

            int total = hitungPoinMember(
                users[i].noIdentitas
            );

            if (indexTertinggi == -1 || total > maxPoin) {
                maxPoin = total;
                indexTertinggi = i;
            }
        }
    }

    return indexTertinggi;
}

double hitungDurasiTugas(int indexTugas) {

    return difftime(
        pengumpulan[indexTugas].waktuPengumpulan,
        tugas[indexTugas].tanggalDibuat
    );
}

int cariTugasTercepat() {
    int indexTercepat = -1;
    double minDurasi = 0;

    for (int i = 0; i < jumlahTugas; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            double durasi = hitungDurasiTugas(i);
            if (indexTercepat == -1 || durasi < minDurasi) {
                minDurasi = durasi;
                indexTercepat = i;
            }
        }
    }

    return indexTercepat;
}

int cariTugasTerlama() {
    int indexTerlama = -1;
    double maxDurasi = 0;

    for (int i = 0; i < jumlahTugas; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            double durasi = hitungDurasiTugas(i);
            if (indexTerlama == -1 || durasi > maxDurasi) {
                maxDurasi = durasi;
                indexTerlama = i;
            }
        }
    }

    return indexTerlama;
}

void miniDashboard() {

    int totalMember = hitungJumlahMember();
    int totalDikumpulkan = 0;

    for (int i = 0; i < jumlahPengumpulan; i++) {
        if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
            totalDikumpulkan++;
        }
    }

    int indexTugasTerbanyak = cariMemberTugasTerbanyak();
    int indexPengumpulanTerbanyak = cariMemberPengumpulanTerbanyak();
    int indexPoinTertinggi = cariMemberPoinTertinggi();

    int indexTercepat = cariTugasTercepat();
    int indexTerlama = cariTugasTerlama();

    printf("\n========================================\n");
    printf("          MINI DASHBOARD ADMIN          \n");
    printf("========================================\n");

    printf("Total member           : %d\n", totalMember);
    printf("Total tugas            : %d\n", jumlahTugas);
    printf("Sudah dikumpulkan      : %d\n", totalDikumpulkan);
    printf("Belum dikumpulkan      : %d\n",
        jumlahTugas - totalDikumpulkan);

    printf("\n===== MEMBER DENGAN TUGAS TERBANYAK =====\n");

    if (indexTugasTerbanyak != -1) {

        printf("Nama   : %s\n",
            users[indexTugasTerbanyak].namaLengkap);

        printf("Jumlah : %d tugas\n",
            hitungTugasMember(
                users[indexTugasTerbanyak].noIdentitas
            ));

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== PENGUMPULAN TERBANYAK =====\n");

    if (indexPengumpulanTerbanyak != -1) {

        printf("Nama   : %s\n",
            users[indexPengumpulanTerbanyak].namaLengkap);

        printf("Jumlah : %d tugas\n",
            hitungPengumpulanMember(
                users[indexPengumpulanTerbanyak].noIdentitas
            ));

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== MEMBER DENGAN POIN TERTINGGI =====\n");

    if (indexPoinTertinggi != -1) {
        printf("Nama : %s\n",
            users[indexPoinTertinggi].namaLengkap);

        printf("Poin : %d\n",
            hitungPoinMember(
                users[indexPoinTertinggi].noIdentitas
            ));
    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== PENGUMPUL TERCEPAT =====\n");

    if (indexTercepat != -1) {
        int indexMember = cariUser(
            tugas[indexTercepat].noIdentitasMember
        );

        if (indexMember != -1) {
            printf("Nama   : %s\n",
                users[indexMember].namaLengkap);
        }

        printf("Tugas  : %s\n",
            tugas[indexTercepat].namaTugas);

        printf("Durasi : ");
        tampilkanDurasi(
            hitungDurasiTugas(indexTercepat)
        );

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n===== DURASI PENYELESAIAN TERLAMA =====\n");

    if (indexTerlama != -1) {

        int indexMember = cariUser(
            tugas[indexTerlama].noIdentitasMember
        );

        if (indexMember != -1) {
            printf("Nama   : %s\n",
                users[indexMember].namaLengkap);
        }

        printf("Tugas  : %s\n",
            tugas[indexTerlama].namaTugas);

        printf("Durasi : ");
        tampilkanDurasi(
            hitungDurasiTugas(indexTerlama)
        );

    } else {
        printf("Belum ada data.\n");
    }

    printf("\n========================================\n");
}

// function yang aksinya dapat dilakukan oleh member
void lihatTugasMember(int indexUser) {
    bool ditemukan = false;

    printf("\n===== DAFTAR TUGAS SAYA =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            tampilkanDetailTugas(i);
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
    }
}

void cariTugasMember(int indexUser) {
    bool ditemukan = false;
    char kataKunci[100];

    printf("\n===== PENCARIAN TUGAS =====\n");

    if (hitungTugasMember(users[indexUser].noIdentitas) == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    printf("Cari berdasarkan kode tugas atau nama tugas.\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kata kunci: ",
        kataKunci,
        sizeof(kataKunci)
    )) {
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        // Hanya tugas milik member yang sedang login
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) != 0) {
            continue;
        }

        if (
            mengandung(tugas[i].kodeTugas, kataKunci) ||
            mengandung(tugas[i].namaTugas, kataKunci)
        ) {

            if (!ditemukan) {
                printf("\n===== TUGAS DITEMUKAN =====");
            }

            ditemukan = true;
            tampilkanDetailTugas(i);
        }
    }

    if (!ditemukan) {
        printf("\nTugas tidak ditemukan.\n");
    }
}

int hitungPoin(time_t waktuMulai, time_t waktuPengumpulan, time_t deadline) {

    if (waktuMulai <= 0 || waktuPengumpulan <= 0 || deadline <= 0) {
        return -1;
    }
    
    double totalDurasi = difftime(deadline, waktuMulai);
    if (totalDurasi <= 0) {
        return -1; 
    }

    if (waktuPengumpulan < waktuMulai) {
        waktuPengumpulan = waktuMulai;
    }

    double sisaWaktu = difftime(deadline, waktuPengumpulan);

    if (sisaWaktu < 0) {
        double detikTerlambat = -sisaWaktu;
        
        if (detikTerlambat <= 300) {
            return 80;
        }

        int jamTerlambat = (int)ceil(detikTerlambat / 3600.0);
        int penalti = -10 * jamTerlambat;
        return penalti; 
    }

    double rasioSisa = sisaWaktu / totalDurasi;

    if (rasioSisa >= 0.75) {
        return 100;
    } else if (rasioSisa >= 0.50) {
        return 95;
    } else if (rasioSisa >= 0.25) {
        return 90;
    } else if (rasioSisa >= 0.05) {
        return 85;
    } else {
        return 80;
    }
}

void kumpulkanTugas(int indexUser) {
    int daftarIndex[MAX_TUGAS];
    int jumlahPilihan = 0;
    int totalTugasMember = 0;
    char hasil[255];

    printf("\n===== KUMPULKAN TUGAS =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            totalTugasMember++;

            if (pengumpulan[i].status != SUDAH_DIKUMPULKAN) {
                daftarIndex[jumlahPilihan] = i;
                jumlahPilihan++;

                printf("%d. [%s] %s | Format: %s\n",
                    jumlahPilihan,
                    tugas[i].kodeTugas,
                    tugas[i].namaTugas,
                    tugas[i].formatTugas
                );
            }
        }
    }

    if (totalTugasMember == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    if (jumlahPilihan == 0) {
        printf("Semua tugas Anda sudah dikumpulkan.\n");
        return;
    }

    printf("0. Batal\n");
    printf("Pilih nomor tugas: ");
    int pilihan = inputAngka();

    if (pilihan == 0) {
        printf("Pengumpulan dibatalkan.\n");
        return;
    }

    if (pilihan < 1 || pilihan > jumlahPilihan) {
        printf("Pilihan tugas tidak valid.\n");
        return;
    }

    int index = daftarIndex[pilihan - 1];

    time_t sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    double selisihDetik = difftime(tugas[index].tenggatTugas, sekarang);

    printf("\nNama tugas : %s\n", tugas[index].namaTugas);
    printf("Format     : %s\n", tugas[index].formatTugas);
    printf("Deadline   : %s", ctime(&tugas[index].tenggatTugas));

    if (selisihDetik >= 0) {
        printf("Sisa waktu : ");
        tampilkanDurasi(selisihDetik);
    } else {
        printf("Status     : Lewat deadline\n");
        printf("Keterlambatan: ");
        tampilkanDurasi(-selisihDetik);
    }

    while (true) {
        if (!inputStringWajib(
            "Masukkan nama file atau link: ",
            hasil,
            sizeof(hasil)
        )) {
            return;
        }

        if (!cekFormatSesuai(hasil, tugas[index].formatTugas)) {
            printf("\n[DITOLAK] Format tidak sesuai! Tugas ini mensyaratkan format '%s'.\n",
                tugas[index].formatTugas);
            printf("Silakan periksa kembali nama file/link Anda atau batalkan.\n\n");
            continue;
        }

        break;
    }

    sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    strcpy(pengumpulan[index].hasilPengumpulan, hasil);
    pengumpulan[index].waktuPengumpulan = sekarang;

    pengumpulan[index].poin = hitungPoin(
        tugas[index].tanggalDibuat,
        sekarang,
        tugas[index].tenggatTugas
    );

    pengumpulan[index].status = SUDAH_DIKUMPULKAN;
    printf("\nPengumpulan berhasil!\n");
    printf("Poin: %d\n", pengumpulan[index].poin);
}

void lihatPenilaianMember(int indexUser) {
    int totalTugas = hitungTugasMember(users[indexUser].noIdentitas);

    printf("\n===== PENILAIAN SAYA =====\n");

    if (totalTugas == 0) {
        printf("Anda belum memiliki tugas.\n");
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {

        // Periksa apakah tugas milik member yang sedang login
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {

            printf("\nKode Tugas : %s\n", tugas[i].kodeTugas);
            printf("Nama Tugas : %s\n", tugas[i].namaTugas);

            printf("Status     : %s\n", teksStatus(pengumpulan[i].status));

            if (pengumpulan[i].status == SUDAH_DIKUMPULKAN) {
                printf("Waktu      : %s",
                    ctime(&pengumpulan[i].waktuPengumpulan));
            }

            printf("Poin       : %d\n", pengumpulan[i].poin);
        }
    }

    int jumlahSudahDikumpulkan = hitungPengumpulanMember(
        users[indexUser].noIdentitas
    );

    printf("\n===== RINGKASAN PENILAIAN =====\n");

    printf("Tugas sudah dikumpulkan : %d\n",
        jumlahSudahDikumpulkan);

    printf("Tugas belum dikumpulkan : %d\n",
        totalTugas - jumlahSudahDikumpulkan);

    printf("Total poin              : %d\n",
        hitungPoinMember(users[indexUser].noIdentitas));
}

void menuMember(int indexUser) {
    int pilihan;

    do {
        printf("\n===== MENU MEMBER =====\n");
        printf("1. Lihat Tugas\n");
        printf("2. Cari Tugas\n");
        printf("3. Kumpulkan Tugas\n");
        printf("4. Lihat Penilaian\n");
        printf("5. Logout\n");
        printf("Pilih menu: ");
        pilihan = inputAngka();

        switch (pilihan)
        {
        case  1:
            lihatTugasMember(indexUser);
            break;
        case  2:
            cariTugasMember(indexUser);
            break;
        case  3:
            kumpulkanTugas(indexUser);
            break;
        case 4:
            lihatPenilaianMember(indexUser);
            break;
        case 5:
            printf("Berhasil logout.\n");
            break;
        default:
            printf("Pilihan tidak valid!\n");
            break;
        }
    } while (pilihan != 5);
}

//data_dummy
#define JAM  3600L
#define HARI 86400L

static void tambahUserDummy(const char *noIdentitas, const char *nama, const char *password) {
    if (jumlahUser >= MAX_USER) {
        return;
    }

    strcpy(users[jumlahUser].noIdentitas, noIdentitas);
    strcpy(users[jumlahUser].namaLengkap, nama);
    strcpy(users[jumlahUser].password, password);
    strcpy(users[jumlahUser].role, ROLE_MEMBER);

    jumlahUser++;
}

static int tambahTugasDummy(const char *noMember, const char *nama, const char *deskripsi, const char *format, long dibuatYangLalu, long deadlineDariSekarang) {
    time_t sekarang = time(NULL);
    int i = jumlahTugas;

    if (jumlahTugas >= MAX_TUGAS) {
        return -1;
    }

    sprintf(tugas[i].kodeTugas, "TGS%03d", i + 1);
    strcpy(tugas[i].noIdentitasMember, noMember);
    strcpy(tugas[i].namaTugas, nama);
    strcpy(tugas[i].deskripsi, deskripsi);
    strcpy(tugas[i].formatTugas, format);
    tugas[i].tanggalDibuat = sekarang - dibuatYangLalu;
    tugas[i].tenggatTugas = sekarang + deadlineDariSekarang;

    // Record pengumpulan (selalu sejajar dengan indeks tugas)
    strcpy(pengumpulan[i].kodeTugas, tugas[i].kodeTugas);
    strcpy(pengumpulan[i].noIdentitasMember, noMember);
    strcpy(pengumpulan[i].hasilPengumpulan, "");
    pengumpulan[i].status = BELUM_DIKUMPULKAN;
    pengumpulan[i].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    return i;
}

static void kumpulkanDummy(int indexTugas, const char *hasil, long sebelumDeadline) {
    if (indexTugas < 0) {
        return;
    }

    time_t waktu = tugas[indexTugas].tenggatTugas - sebelumDeadline;

    strcpy(pengumpulan[indexTugas].hasilPengumpulan, hasil);
    pengumpulan[indexTugas].waktuPengumpulan = waktu;
    pengumpulan[indexTugas].poin = hitungPoin(tugas[indexTugas].tanggalDibuat, waktu, tugas[indexTugas].tenggatTugas);
    pengumpulan[indexTugas].status = SUDAH_DIKUMPULKAN;
}

void isiDataDummy() {

    // ---------- Member (password = nama depan + "123", mis. "budi123") ----------

    tambahUserDummy("2024001", "Budi Santoso", "budi123");

    tambahUserDummy("2024002", "Siti Aminah", "siti123");

    tambahUserDummy("2024003", "Andi Pratama", "andi123");

    tambahUserDummy("2024004", "Putri Lestari", "putri123");

    tambahUserDummy("2024005", "Rizky Ramadhan", "rizky123");

    int t;

    // ---------- Tugas Budi (3 tugas, 2 terkumpul) ----------

    t = tambahTugasDummy("2024001", "Laporan Praktikum",

        "Laporan hasil praktikum modul 1", "PDF",

        6 * HARI, -3 * HARI);

    kumpulkanDummy(t, "laporan_budi.pdf", 2 * HARI);                    // 95 poin


    t = tambahTugasDummy("2024001", "Slide Presentasi",

        "Slide presentasi kelompok", "PDF",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "slide_budi.pdf", 8 * JAM);                       // 85 poin

    tambahTugasDummy("2024001", "Quiz Bab 3",

        "Jawaban quiz bab 3", "DOC/DOCX",

        1 * HARI, 5 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Siti (2 tugas, 1 terkumpul) ----------

    t = tambahTugasDummy("2024002", "Makalah Basis Data",

        "Makalah normalisasi database", "DOC/DOCX",

        5 * HARI, -2 * HARI);

    kumpulkanDummy(t, "makalah.docx", -90 * 60L);  // telat -> -20 poin

    tambahTugasDummy("2024002", "Desain UI",

        "Mockup aplikasi mobile", "FIG",

        3 * HARI, 3 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Andi (2 tugas, 1 terkumpul) ----------

    t = tambahTugasDummy("2024003", "Video Demo",

        "Video demo aplikasi 3 menit", "MP4",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "demo_andi.mp4", 20 * 60L);                       // 80 poin

    tambahTugasDummy("2024003", "Program Kalkulator",

        "Program kalkulator dalam C", "C",

        2 * HARI, 1 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Putri (4 tugas, 2 terkumpul) ----------

    t = tambahTugasDummy("2024004", "Rekaman Podcast",

        "Rekaman podcast pembahasan proyek", "MP3",

        6 * HARI, -2 * HARI);

    kumpulkanDummy(t, "podcast_Putri.mp3", 30 * JAM);                    // 90 poin


    t = tambahTugasDummy("2024004", "Source Code Proyek",

        "Arsip source code lengkap", "ZIP",

        7 * HARI, -3 * HARI);

    kumpulkanDummy(t, "proyek_putri.zip", 12 * JAM);                     // 85 poin

    tambahTugasDummy("2024004", "Desain Logo",

        "Logo aplikasi dalam file Figma", "FIG",

        2 * HARI, 4 * HARI);                                            // belum dikumpulkan

    tambahTugasDummy("2024004", "Naskah Pidato",

        "Naskah pidato presentasi akhir", "DOC/DOCX",

        1 * HARI, 6 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Rizky (3 tugas, semuanya terkumpul) ----------

    t = tambahTugasDummy("2024005", "Laporan Akhir",

        "Laporan akhir proyek kelompok", "PDF",

        7 * HARI, -3 * HARI);

    kumpulkanDummy(t, "laporan_rizky.pdf", -45 * 60L);                  // telat 45 menit -> -10 poin

    t = tambahTugasDummy("2024005", "Repositori Proyek",

        "Tautan repositori GitHub proyek", "LINK/URL",

        5 * HARI, -1 * HARI);

    kumpulkanDummy(t, "https://github.com/rizky/proyek", 60 * JAM);     // 95 poin

    t = tambahTugasDummy("2024005", "Rekaman Penjelasan",

        "Rekaman penjelasan fitur aplikasi", "MP3",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "penjelasan_rizky.mp3", 10 * JAM);                // 85 poin
}

//function autentikasi
void login() {
    char noIdentitas[20];
    char password[50];

    int indexUser;

    printf("\n===== LOGIN =====\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "No Identitas : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    if (!inputStringWajib(
        "Password     : ",
        password,
        sizeof(password)
    )) {
        return;
    }

    indexUser = cariUser(noIdentitas);

    if (indexUser == -1) {
        printf("\nIdentitas tidak ditemukan!\n");
    } else if (strcmp(users[indexUser].password, password) != 0) {
        printf("\nPassword salah!\n");
    } else if (strcmp(users[indexUser].role, ROLE_ADMIN) == 0) {
        printf("\nSelamat datang, Admin!\n");
        menuAdmin();

    } else if (isMember(indexUser)) {
        printf("\nSelamat datang, %s!\n", users[indexUser].namaLengkap);
        menuMember(indexUser);
    } else {
        printf("\nRole tidak dikenali!\n");
    }
}

//function untuk menu Admin
void menuAdmin() {
    int pilihan;

    do {
        printf("\n===== MENU ADMIN =====\n");
        printf("1. Lihat Semua Pengguna\n");
        printf("2. Lihat Semua Tugas\n");
        printf("3. Cari Tugas\n");
        printf("4. Urutkan Tugas\n");
        printf("5. Mini Dashboard\n");
        printf("6. Registrasi Member\n");
        printf("7. Tambah Tugas\n");
        printf("8. Logout\n");

        printf("Pilih menu: ");
        pilihan = inputAngka();

        switch (pilihan) {
            case 1:
                tampilkanMember();
                break;
                
                case 2:
                tampilkanSemuaTugas();
                break;
                
                case 3:
                cariTugasAdmin();
                break;
                
                case 4:
                menuUrutkanTugas();
                break;
                
                case 5:
                miniDashboard();
                break;
                
                case 6:
                tambahMember();
                break;
                
                case 7:
                tambahTugas();
                break;

            case 8:
                printf("Berhasil logout.\n");
                break;

            default:
                printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 8);
}

//Function main
int main() {

    inisialisasiAdmin();
    isiDataDummy();

    int pilihan;

    do {

        printf("\n================================\n");
        printf("SI-ADIL\n");
        printf("================================\n");

        printf("1. Login\n");
        printf("2. Keluar\n");

        printf("Pilih menu: ");
        pilihan = inputAngka();

        if (pilihan == 1) {

            login();

        } else if (pilihan == 2) {

            printf("\nTerima kasih!\n");

        } else {

            printf("\nPilihan tidak tersedia!\n");

        }

    } while (pilihan != 2);

    return 0;
}