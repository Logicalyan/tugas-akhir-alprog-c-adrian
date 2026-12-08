#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

// 1. Cetakan data akun pengguna
struct Akun {
    int idUser;
    char username[50];
    char password[50];
};

// Fungsi validasi input teks (menolak kosong atau spasi saja)
void inputWajibTeks(const char *pesan, char *hasil, int ukuranMaks) {
    while (true) {
        printf("%s", pesan);
        if (fgets(hasil, ukuranMaks, stdin) == NULL) continue;

        hasil[strcspn(hasil, "\n")] = '\0'; // Hapus Enter

        // Cek apakah kosong atau hanya berisi spasi
        bool hanyaSpasi = true;
        for (int i = 0; hasil[i] != '\0'; i++) {
            if (!isspace((unsigned char)hasil[i])) {
                hanyaSpasi = false;
                break;
            }
        }

        if (hasil[0] == '\0' || hanyaSpasi) {
            printf("[!] Error: Input tidak boleh kosong!\n");
        } else {
            return; // Valid!
        }
    }
}

// Fungsi validasi input angka bulat (menolak kosong & huruf)
int inputWajibAngka(const char *pesan) {
    char buffer[100];
    while (true) {
        printf("%s", pesan);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) continue;

        buffer[strcspn(buffer, "\n")] = '\0';

        if (buffer[0] == '\0') {
            printf("[!] Error: ID tidak boleh kosong!\n");
            continue;
        }

        char *sisa;
        long angka = strtol(buffer, &sisa, 10);

        if (sisa == buffer || *sisa != '\0') {
            printf("[!] Error: ID wajib berupa angka murni!\n");
            continue;
        }

        return (int)angka;
    }
}

// Fungsi validasi kesesuaian dua data (mengembalikan true/false)
// Menggunakan pointer 'const struct Akun *' agar hemat memori
bool validasiLogin(const struct Akun *dataTersimpan, int inputId, const char *inputPass) {
    bool idCocok = (dataTersimpan->idUser == inputId);
    bool passCocok = (strcmp(dataTersimpan->password, inputPass) == 0);

    // Wajib KEDUANYA benar (true && true = true)
    return idCocok && passCocok;
}

int main() {
    // Database dummy berisi 2 akun terdaftar
    struct Akun daftarAkun[2] = {
        {1001, "Budi Santoso", "rahasia123"},
        {1002, "Siti Aminah", "siti2026"}
    };
    int jumlahAkun = 2;

    int maksPercobaan = 3;
    int percobaan = 0;
    struct Akun *akunAktif = NULL; // Pointer untuk menyimpan akun yang berhasil login

    printf("=== SISTEM LOGIN PORTAL SISWA ===\n");

    while (percobaan < maksPercobaan) {
        printf("\nPercobaan ke-%d dari %d\n", percobaan + 1, maksPercobaan);

        // Ambil input dengan validasi ketat
        int inputId = inputWajibAngka("Masukkan ID User : ");
        char inputPass[50];
        inputWajibTeks("Masukkan Password: ", inputPass, sizeof(inputPass));

        // Cek kecocokan ke seluruh daftar akun
        for (int i = 0; i < jumlahAkun; i++) {
            if (validasiLogin(&daftarAkun[i], inputId, inputPass)) {
                akunAktif = &daftarAkun[i]; // Simpan alamat akun yang cocok
                break;
            }
        }

        // Cek hasil login
        if (akunAktif != NULL) {
            printf("\n[SUKSES] Login berhasil! Selamat datang, %s.\n", akunAktif->username);
            break; // Keluar dari loop login
        } else {
            percobaan++;
            int sisa = maksPercobaan - percobaan;
            if (sisa > 0) {
                printf("[GAGAL] ID atau Password salah! Sisa percobaan: %d\n", sisa);
            }
        }
    }

    // Jika sampai 3 kali pointer masih NULL, berarti terkunci
    if (akunAktif == NULL) {
        printf("\n[TERKUNCI] Anda gagal login 3 kali. Silakan hubungi admin.\n");
    }

    return 0;
}