#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "structs/pengguna.h"

#define FILEDB "../data/pengguna.txt"

// Variabel sesi pengguna yang sedang login
Pengguna userLogin;
bool isLoggedIn = false;

// Helper: Mengambil ID terakhir dari file agar Auto-Increment rapi
int getLastId() {
    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) return 0;

    Pengguna temp;
    char baris[256], roleStr[20];
    int lastId = 0;

    while (fgets(baris, sizeof(baris), file)) {
        if (sscanf(baris, "%d|%49[^|]|%49[^|]|%19[^\n]", 
                &temp.id, temp.nama, temp.password, roleStr) == 4) {
            if (temp.id > lastId) {
                lastId = temp.id;
            }
        }
    }
    fclose(file);
    return lastId;
}

// 1. Seeder Admin (Langsung menggunakan array dan tulis ke file sebagai string)
void seedAdmin() {
    FILE *file = fopen(FILEDB, "w");
    if (file == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return;
    }

    Pengguna daftarSeed[] = {
        {1, "admin", "admin123", ADMIN}
    };

    int jumlahSeed = sizeof(daftarSeed) / sizeof(daftarSeed[0]);

    for (int i = 0; i < jumlahSeed; i++) {
        fprintf(file, "%d|%s|%s|%s\n", 
                daftarSeed[i].id, 
                daftarSeed[i].nama, 
                daftarSeed[i].password, 
                daftarSeed[i].role == ADMIN ? "ADMIN" : "MEMBER");
    }

    fclose(file);
}

// 2. Fungsi Register (Append ke file dengan format string untuk role)
void registerPengguna() {
    Pengguna baru, cek;
    char baris[256], roleStr[20];

    printf("\n=== REGISTRASI PENGGUNA ===\n");
    printf("Masukkan Nama/Username : ");
    scanf(" %49[^\n]", baru.nama);

    // Validasi: Cek apakah nama sudah terdaftar di file
    FILE *fileBaca = fopen(FILEDB, "r");
    if (fileBaca != NULL) {
        while (fgets(baris, sizeof(baris), fileBaca)) {
            if (sscanf(baris, "%d|%49[^|]|%49[^|]|%19[^\n]", 
                    &cek.id, cek.nama, cek.password, roleStr) == 4) {
                if (strcmp(cek.nama, baru.nama) == 0) {
                    printf("[!] Nama '%s' sudah terdaftar. Gunakan nama lain.\n", baru.nama);
                    fclose(fileBaca);
                    return;
                }
            }
        }
        fclose(fileBaca);
    }

    printf("Masukkan Password      : ");
    scanf(" %49[^\n]", baru.password);

    baru.id = getLastId() + 1;
    baru.role = MEMBER;

    FILE *fileTulis = fopen(FILEDB, "a");
    if (fileTulis == NULL) {
        printf("[!] Gagal membuka file! Pastikan folder ../data/ sudah ada.\n");
        return;
    }

    fprintf(fileTulis, "%d|%s|%s|%s\n", 
            baru.id, 
            baru.nama, 
            baru.password, 
            baru.role == ADMIN ? "ADMIN" : "MEMBER");
    fclose(fileTulis);

    printf("[+] Registrasi berhasil! ID Anda: %d\n", baru.id);
}

// 3. Fungsi Login (Membaca string role dan mengonversinya kembali ke enum)
bool loginPengguna() {
    char inputNama[50], inputPassword[50];
    char baris[256], roleStr[20];
    Pengguna temp;

    printf("\n=== LOGIN ===\n");
    printf("Nama     : ");
    scanf(" %49[^\n]", inputNama);
    printf("Password : ");
    scanf(" %49[^\n]", inputPassword);

    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) {
        printf("[!] Database pengguna tidak ditemukan.\n");
        return false;
    }

    while (fgets(baris, sizeof(baris), file)) {
        if (sscanf(baris, "%d|%49[^|]|%49[^|]|%19[^\n]", 
                &temp.id, temp.nama, temp.password, roleStr) == 4) {
            if (strcmp(temp.nama, inputNama) == 0 && strcmp(temp.password, inputPassword) == 0) {
                temp.role = (strcmp(roleStr, "ADMIN") == 0) ? ADMIN : MEMBER;
                userLogin = temp;
                isLoggedIn = true;
                fclose(file);
                printf("\n[+] Login berhasil! Selamat datang, %s.\n", userLogin.nama);
                return true;
            }
        }
    }

    fclose(file);
    printf("\n[!] Nama atau password salah.\n");
    return false;
}

// 4. Fungsi Tampilkan Data Pengguna
void tampilkanDataPengguna() {
    Pengguna p;
    char baris[256], roleStr[20];

    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) {
        printf("Database kosong.\n");
        return;
    }

    printf("\n+------+----------------------+----------+\n");
    printf("| %-4s | %-20s | %-8s |\n", "ID", "Nama Pengguna", "Role");
    printf("+------+----------------------+----------+\n");

    while (fgets(baris, sizeof(baris), file)) {
        if (sscanf(baris, "%d|%49[^|]|%49[^|]|%19[^\n]", 
                &p.id, p.nama, p.password, roleStr) == 4) {
            p.role = (strcmp(roleStr, "ADMIN") == 0) ? ADMIN : MEMBER;
            printf("| %-4d | %-20s | %-8s |\n", 
                p.id, p.nama, p.role == ADMIN ? "ADMIN" : "MEMBER");
        }
    }

    printf("+------+----------------------+----------+\n");
    fclose(file);
}

// 5. Menu Dashboard setelah Login
void menuDashboard() {
    int pilihan;

    while (isLoggedIn) {
        printf("\n=== DASHBOARD (%s) ===\n", userLogin.role == ADMIN ? "ADMIN" : "MEMBER");
        printf("ID: %d | Nama: %s\n", userLogin.id, userLogin.nama);
        printf("----------------------------------------\n");

        if (userLogin.role == ADMIN) {
            printf("1. Tampilkan Semua Pengguna\n");
            printf("2. Logout\n");
        } else {
            printf("1. Cek Profil Saya\n");
            printf("2. Logout\n");
        }

        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        if (userLogin.role == ADMIN && pilihan == 1) {
            tampilkanDataPengguna();
        } else if (userLogin.role == MEMBER && pilihan == 1) {
            printf("\n[Profil] ID: %d | Username: %s | Role: MEMBER\n",
                userLogin.id, userLogin.nama);
        } else if (pilihan == 2) {
            printf("\n[+] Anda telah logout.\n");
            isLoggedIn = false;
        } else {
            printf("[!] Pilihan tidak valid.\n");
        }
    }
}

int main() {
    // Jalankan seeder admin dari array
    seedAdmin();

    int pilihan;
    while (1) {
        printf("\n=== SISTEM AUTENTIKASI ===\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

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
            default:
                printf("[!] Pilihan tidak valid.\n");
        }
    }

    return 0;
}