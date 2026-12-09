#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_USER 100
#define MAX_TUGAS 200
#define MIN_NO_IDENTITAS 4
#define MAX_NO_IDENTITAS 10

#define BELUM_DIKUMPULKAN 0
#define SUDAH_DIKUMPULKAN 1

#define ROLE_ADMIN  "admin"
#define ROLE_MEMBER "member"

#define KODE_BATAL "0"

struct User {
    char noIdentitas[20];
    char namaLengkap[100];
    char password[50];
    char role[20];
};

struct Tugas {
    char kodeTugas[20];
    char namaTugas[100];
    char deskripsi[255];

    char noIdentitasMember[20];

    time_t tanggalDibuat;
    time_t tenggatTugas;

    char formatTugas[50];
};

struct Pengumpulan {
    char kodeTugas[20];
    char noIdentitasMember[20];
    char hasilPengumpulan[255];

    time_t waktuPengumpulan;

    int status;
    int poin;
};

struct User users[MAX_USER];
struct Tugas tugas[MAX_TUGAS];
struct Pengumpulan pengumpulan[MAX_TUGAS];

int jumlahUser = 0;
int jumlahTugas = 0;
int jumlahPengumpulan = 0;

void inisialisasiAdmin(void);
int cariUser(char noIdentitas[]);
void bersihkanBuffer(void);
int inputAngka(void);
void inputString(char teks[], int ukuran);
int inputStringWajib(char pesan[], char teks[], int ukuran);
void tampilkanInfoBatal(void);
const char *teksStatus(int status);
void keHurufKecil(char sumber[], char hasil[], int ukuran);
int mengandung(char teks[], char kataKunci[]);
int cekIdentitas(char noIdentitas[]);
int validasiNoIdentitas(char noIdentitas[]);
int inputNoIdentitas(char pesan[], char teks[], int ukuran);
void tampilkanUser(void);
void tambahMember(void);
int cariMember(char noIdentitas[]);
int validasiDeadline(struct tm deadline);
void tambahTugas(void);
void tampilkanDetailTugas(int index);
void tampilkanSemuaTugas(void);
int cariTugas(char kodeTugas[]);
int cariIndexTugasMember(char kodeTugas[], int indexUser);
void cariTugasAdmin(void);
void urutkanTugas(int ascending);
void menuUrutkanTugas(void);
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
void tampilkanDurasi(double durasi);
void miniDashboard(void);
void menuAdmin(void);
void lihatTugasMember(int indexUser);
void cariTugasMember(int indexUser);
int hitungPoin(time_t waktuPengumpulan, time_t deadline);
void kumpulkanTugas(int indexUser);
void lihatPenilaianMember(int indexUser);
void menuMember(int indexUser);
void login(void);

void inisialisasiAdmin() {

    strcpy(users[0].noIdentitas, "ADMIN001");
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

    while (1) {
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

int inputStringWajib(char pesan[], char teks[], int ukuran) {
    while (1) {
        printf("%s", pesan);

        inputString(teks, ukuran);

        if (feof(stdin) || ferror(stdin)) {
            return 0;
        }

        if (strcmp(teks, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return 0;
        }

        if (strlen(teks) > 0) {
            return 1;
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

// Menyalin teks ke array lain dalam huruf kecil (teks asli tidak berubah)
void keHurufKecil(char sumber[], char hasil[], int ukuran) {
    int i;

    for (i = 0; i < ukuran - 1 && sumber[i] != '\0'; i++) {
        hasil[i] = tolower((unsigned char)sumber[i]);
    }

    hasil[i] = '\0';
}

// Mengembalikan 1 jika teks mengandung kata kunci (tanpa membedakan huruf besar/kecil)
int mengandung(char teks[], char kataKunci[]) {
    char teksKecil[255];
    char kunciKecil[255];

    keHurufKecil(teks, teksKecil, sizeof(teksKecil));
    keHurufKecil(kataKunci, kunciKecil, sizeof(kunciKecil));

    if (strstr(teksKecil, kunciKecil) != NULL) {
        return 1;
    }

    return 0;
}

int cekIdentitas(char noIdentitas[]) {
    if (cariUser(noIdentitas) != -1) {
        return 1;
    }

    return 0;
}

// Nomor identitas valid: hanya angka, 4 sampai 10 digit
int validasiNoIdentitas(char noIdentitas[]) {
    int panjang = strlen(noIdentitas);

    if (panjang < MIN_NO_IDENTITAS || panjang > MAX_NO_IDENTITAS) {
        return 0;
    }

    for (int i = 0; i < panjang; i++) {
        if (noIdentitas[i] < '0' || noIdentitas[i] > '9') {
            return 0;
        }
    }

    return 1;
}

int inputNoIdentitas(char pesan[], char teks[], int ukuran) {
    while (1) {
        if (!inputStringWajib(pesan, teks, ukuran)) {
            return 0;
        }

        if (validasiNoIdentitas(teks) == 1) {
            return 1;
        }

        printf("No Identitas harus berupa angka (%d-%d digit). Coba lagi.\n",
            MIN_NO_IDENTITAS, MAX_NO_IDENTITAS);
    }
}

void tampilkanUser() {

    printf("\n====================================\n");
    printf("          DAFTAR PENGGUNA\n");
    printf("====================================\n");

    for (int i = 0; i < jumlahUser; i++) {
        printf("\nNomor Identitas : %s", users[i].noIdentitas);
        printf("\nNama Lengkap    : %s", users[i].namaLengkap);
        printf("\nRole            : %s\n", users[i].role);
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

    if (cekIdentitas(noIdentitas) == 1) {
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

int cariMember(char noIdentitas[]) {
    int index = cariUser(noIdentitas);

    if (index == -1) {
        return -1;
    }

    if (strcmp(users[index].role, ROLE_MEMBER) != 0) {
        return -1;
    }

    return index;
}

int validasiDeadline(struct tm deadline) {

    int hari = deadline.tm_mday;
    int bulan = deadline.tm_mon;
    int tahun = deadline.tm_year;
    int jam = deadline.tm_hour;
    int menit = deadline.tm_min;

    time_t hasil = mktime(&deadline);

    if (hasil == (time_t)-1) {
        return 0;
    }

    // Periksa apakah tanggal berubah setelah normalisasi
    if (
        deadline.tm_mday != hari ||
        deadline.tm_mon != bulan ||
        deadline.tm_year != tahun ||
        deadline.tm_hour != jam ||
        deadline.tm_min != menit
    ) {
        return 0;
    }

    // Deadline harus berada di masa depan
    if (difftime(hasil, time(NULL)) <= 0) {
        return 0;
    }

    return 1;
}

void tambahTugas() {

    if (jumlahTugas >= MAX_TUGAS) {
        printf("\nKapasitas tugas penuh!\n");
        return;
    }

    char noIdentitas[20];

    int indexMember;

    printf("\n===== TAMBAH TUGAS =====\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "No Identitas Member : ",
        noIdentitas,
        sizeof(noIdentitas)
    )) {
        return;
    }

    indexMember = cariMember(noIdentitas);

    if (indexMember == -1) {
        printf("\nMember tidak ditemukan!\n");
        return;
    }

    sprintf(
        tugas[jumlahTugas].kodeTugas,
        "TGS%03d",
        jumlahTugas + 1
    );

    strcpy(
        tugas[jumlahTugas].noIdentitasMember,
        noIdentitas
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

    if (!inputStringWajib(
        "Format     : ",
        tugas[jumlahTugas].formatTugas,
        sizeof(tugas[jumlahTugas].formatTugas)
    )) {
        return;
    }

    // Mengambil waktu pembuatan otomatis
    time(&tugas[jumlahTugas].tanggalDibuat);

    // Input deadline
    struct tm deadline;
    int hari, bulan, tahun, jam, menit;
    char barisDeadline[50];

    while (1) {
        printf("Masukkan deadline (DD MM YYYY HH MM): ");
        inputString(barisDeadline, sizeof(barisDeadline));

        if (feof(stdin) || ferror(stdin)) {
            return;
        }

        if (strcmp(barisDeadline, KODE_BATAL) == 0) {
            printf("Dibatalkan. Kembali ke menu.\n");
            return;
        }

        if (sscanf(barisDeadline, "%d %d %d %d %d",
            &hari, &bulan, &tahun, &jam, &menit) != 5) {

            printf("Format deadline salah. Coba lagi.\n");
            continue;
        }

        memset(&deadline, 0, sizeof(deadline));

        deadline.tm_mday = hari;
        deadline.tm_mon = bulan - 1;
        deadline.tm_year = tahun - 1900;
        deadline.tm_hour = jam;
        deadline.tm_min = menit;
        deadline.tm_isdst = -1;

        if (validasiDeadline(deadline) == 0) {
            printf("Deadline tidak valid atau sudah berlalu.\n");
            printf("Silakan masukkan kembali deadline.\n");
            continue;
        }

        break;
    }

    tugas[jumlahTugas].tenggatTugas = mktime(&deadline);

    // Membuat record pengumpulan
    strcpy(
        pengumpulan[jumlahPengumpulan].kodeTugas,
        tugas[jumlahTugas].kodeTugas
    );

    strcpy(
        pengumpulan[jumlahPengumpulan].noIdentitasMember,
        noIdentitas
    );

    strcpy(pengumpulan[jumlahPengumpulan].hasilPengumpulan, "");

    pengumpulan[jumlahPengumpulan].status = BELUM_DIKUMPULKAN;
    pengumpulan[jumlahPengumpulan].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    printf("\nTugas berhasil dibuat!\n");

    printf("Kode Tugas : %s\n",
        tugas[jumlahTugas - 1].kodeTugas
    );

    printf("Member     : %s\n", noIdentitas);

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

int cariTugas(char kodeTugas[]) {
    for (int i = 0; i < jumlahTugas; i++) {

        if (strcmp(tugas[i].kodeTugas, kodeTugas) == 0) {
            return i;
        }
    }

    return -1;
}

int cariIndexTugasMember(char kodeTugas[], int indexUser) {
    int index = cariTugas(kodeTugas);

    if (index == -1) {
        return -1;
    }

    if (strcmp(
        tugas[index].noIdentitasMember,
        users[indexUser].noIdentitas
    ) != 0) {
        return -1;
    }

    return index;
}

void cariTugasAdmin() {
    int ditemukan = 0;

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
            mengandung(tugas[i].kodeTugas, kataKunci) == 1 ||
            mengandung(tugas[i].noIdentitasMember, kataKunci) == 1 ||
            mengandung(tugas[i].namaTugas, kataKunci) == 1
        ) {

            if (ditemukan == 0) {
                printf("\n===== TUGAS DITEMUKAN =====");
            }

            ditemukan = 1;
            tampilkanDetailTugas(i);
        }
    }

    if (ditemukan == 0) {
        printf("\nTugas tidak ditemukan.\n");
    }
}

void urutkanTugas(int ascending) {

    struct Tugas tempTugas;
    struct Pengumpulan tempPengumpulan;

    for (int i = 0; i < jumlahTugas - 1; i++) {

        for (int j = 0; j < jumlahTugas - i - 1; j++) {

            int perluTukar = 0;

            if (ascending == 1) {

                // Tugas terlama ke terbaru
                if (tugas[j].tanggalDibuat >
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = 1;
                }

            } else {

                // Tugas terbaru ke terlama
                if (tugas[j].tanggalDibuat <
                    tugas[j + 1].tanggalDibuat) {

                    perluTukar = 1;
                }
            }

            if (perluTukar == 1) {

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
        urutkanTugas(1);
    } else if (pilihan == 2) {
        urutkanTugas(0);
    } else {
        printf("Pilihan tidak valid.\n");
    }
}

int hitungJumlahMember() {
    int total = 0;

    for (int i = 0; i < jumlahUser; i++) {
        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {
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
        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {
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

        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {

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

        if (strcmp(users[i].role, ROLE_MEMBER) == 0) {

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

void tampilkanDurasi(double durasi) {
    long totalDetik = (long) durasi;

    long hari = totalDetik / 86400;
    long jam = (totalDetik % 86400) / 3600;
    long menit = (totalDetik % 3600) / 60;
    long detik = totalDetik % 60;

    printf("%ld hari %ld jam %ld menit %ld detik\n",
        hari, jam, menit, detik);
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

void menuAdmin() {
    int pilihan;

    do {
        printf("\n===== MENU ADMIN =====\n");
        printf("1. Registrasi Member\n");
        printf("2. Tambah Tugas\n");
        printf("3. Mini Dashboard\n");
        printf("4. Lihat Semua Pengguna\n");
        printf("5. Lihat Semua Tugas\n");
        printf("6. Cari Tugas\n");
        printf("7. Urutkan Tugas\n");
        printf("8. Logout\n");

        printf("Pilih menu: ");
        pilihan = inputAngka();

        switch (pilihan) {
            case 1:
                tambahMember();
                break;

            case 2:
                tambahTugas();
                break;

            case 3:
                miniDashboard();
                break;

            case 4:
                tampilkanUser();
                break;

            case 5:
                tampilkanSemuaTugas();
                break;

            case 6:
                cariTugasAdmin();
                break;

            case 7:
                menuUrutkanTugas();
                break;

            case 8:
                printf("Berhasil logout.\n");
                break;

            default:
                printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 8);
}

void lihatTugasMember(int indexUser) {
    int ditemukan = 0;

    printf("\n===== DAFTAR TUGAS SAYA =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            tampilkanDetailTugas(i);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
    }
}

void cariTugasMember(int indexUser) {
    char kodeCari[20];

    if (hitungTugasMember(users[indexUser].noIdentitas) == 0) {
        printf("\nBelum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kode tugas: ",
        kodeCari,
        sizeof(kodeCari)
    )) {
        return;
    }

    int index = cariIndexTugasMember(kodeCari, indexUser);

    if (index == -1) {
        printf("Tugas tidak ditemukan.\n");
        return;
    }

    tampilkanDetailTugas(index);
}

int hitungPoin(time_t waktuPengumpulan, time_t deadline) {

    double selisih = difftime(deadline, waktuPengumpulan);
    if (selisih < 0) {
        double detikTerlambat = -selisih;
        int jamTerlambat = (int)(detikTerlambat / 3600);
        if (detikTerlambat > jamTerlambat * 3600.0) {
            jamTerlambat++;
        }
        return -10 * jamTerlambat;
    }
    if (selisih > 86400) {
        return 100;
    } else if (selisih >= 43200) {
        return 95;
    } else if (selisih >= 21600) {
        return 90;
    } else if (selisih > 1800) {
        return 85;
    } else {
        return 80;
    }
}

void kumpulkanTugas(int indexUser) {
    char kodeCari[20];
    char hasil[255];

    printf("\n===== KUMPULKAN TUGAS =====\n");
    tampilkanInfoBatal();

    if (!inputStringWajib(
        "Masukkan kode tugas: ",
        kodeCari,
        sizeof(kodeCari)
    )) {
        return;
    }

    int index = cariIndexTugasMember(kodeCari, indexUser);

    if (index == -1) {
        printf("Tugas tidak ditemukan.\n");
        return;
    }

    if (pengumpulan[index].status == SUDAH_DIKUMPULKAN) {
        printf("Tugas sudah pernah dikumpulkan.\n");
        return;
    }

    printf("Nama tugas: %s\n", tugas[index].namaTugas);

    if (!inputStringWajib(
        "Masukkan nama file atau link: ",
        hasil,
        sizeof(hasil)
    )) {
        return;
    }

    time_t sekarang = time(NULL);

    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    strcpy(pengumpulan[index].hasilPengumpulan, hasil);
    pengumpulan[index].waktuPengumpulan = sekarang;

    pengumpulan[index].poin = hitungPoin(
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

// dibuatYangLalu       : berapa detik yang lalu tugas dibuat
// deadlineDariSekarang : detik dari sekarang (negatif = deadline sudah lewat)
// Mengembalikan index tugas yang baru dibuat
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

// sebelumDeadline : berapa detik sebelum deadline dikumpulkan
//                   (positif = tepat waktu, negatif = terlambat)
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

    // ---------- Member (password semuanya "123") ----------
    tambahUserDummy("2024001", "Budi Santoso", "budi123");
    tambahUserDummy("2024002", "Santi Aminah", "santi123");
    tambahUserDummy("2024003", "Andi Pratama", "andi123");

    int t;

    // ---------- Tugas Budi ----------
    t = tambahTugasDummy("2024001", "Laporan Praktikum",
        "Laporan hasil praktikum modul 1", "PDF",
        6 * HARI, -3 * HARI);
    kumpulkanDummy(t, "laporan_budi.pdf", 2 * HARI);                    // 100 poin

    t = tambahTugasDummy("2024001", "Slide Presentasi",
        "Slide presentasi kelompok", "PDF",
        4 * HARI, -1 * HARI);
    kumpulkanDummy(t, "slide_budi.pdf", 8 * JAM);                      // 90 poin

    tambahTugasDummy("2024001", "Quiz Bab 3",
        "Jawaban quiz bab 3", "DOC/DOCX",
        1 * HARI, 5 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Siti ----------
    t = tambahTugasDummy("2024002", "Makalah Basis Data",
        "Makalah normalisasi database", "DOC/DOCX",
        5 * HARI, -2 * HARI);
    kumpulkanDummy(t, "https://drive.example.com/makalah", -90 * 60L);  // telat -> -20 poin

    tambahTugasDummy("2024002", "Desain UI",
        "Mockup aplikasi mobile", "FIG",
        3 * HARI, 3 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Andi ----------
    t = tambahTugasDummy("2024003", "Video Demo",
        "Video demo aplikasi 3 menit", "MP4",
        4 * HARI, -1 * HARI);
    kumpulkanDummy(t, "demo_andi.mp4", 20 * 60L);                       // 80 poin

    tambahTugasDummy("2024003", "Program Kalkulator",
        "Program kalkulator dalam C", "C",
        2 * HARI, 1 * HARI);                                            // belum dikumpulkan
}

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

    } else if (strcmp(users[indexUser].role, ROLE_MEMBER) == 0) {
        printf("\nSelamat datang, %s!\n", users[indexUser].namaLengkap);
        menuMember(indexUser);
    } else {
        printf("\nRole tidak dikenali!\n");
    }
}

int main() {

    inisialisasiAdmin();

    int pilihan;

    do {

        printf("\n================================\n");
        printf(" TEAMWORK PROJECT ASSESSMENT\n");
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