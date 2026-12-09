#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Helper: Menghitung jumlah digit pada bilangan bulat
int hitungDigit(int angka) {
    int jumlah = 0;
    if (angka == 0) {
        return 1;
    }

    while (angka != 0) {
        angka /= 10;
        jumlah++;
    }
    return jumlah;
}

// Helper: Membersihkan sisa karakter di buffer input (mencegah infinite loop saat salah ketik)
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 1. Fungsi Generic Validasi Angka (Seragam menggunakan parameter pointer hasil)
void inputAngkaValid(const char *pesan, int *hasil, int wajibDigit) {
    bool valid = false;

    while (!valid) {
        printf("%s", pesan);

        if (scanf("%d", hasil) != 1) {
            printf("Salah! Input harus berupa angka.\n\n");
            bersihkanBuffer();
        } else if (hitungDigit(*hasil) != wajibDigit) {
            printf("Salah! Panjang harus %d digit (terhitung %d digit).\n\n", wajibDigit, hitungDigit(*hasil));
            bersihkanBuffer();
        } else {
            bersihkanBuffer();
            valid = true; // Menghentikan loop secara alami
        }
    }
}

// 2. Fungsi Generic Validasi String (Bisa untuk teks biasa maupun password campuran)
void inputStringValid(const char *pesan, char hasil[], int minPanjang, int maxPanjang, bool wajibCampuran) {
    bool valid = false;

    while (!valid) {
        printf("%s", pesan);
        scanf("%99s", hasil);
        bersihkanBuffer();

        int panjang = strlen(hasil);

        // Cek batas panjang karakter
        if (panjang < minPanjang || panjang > maxPanjang) {
            printf("Salah! Panjang harus antara %d - %d karakter.\n\n", minPanjang, maxPanjang);
            continue;
        }

        // Cek campuran huruf & angka jika wajibCampuran bernilai true
        if (wajibCampuran) {
            bool ada_huruf = false;
            bool ada_angka = false;

            for (int i = 0; hasil[i] != '\0'; i++) {
                if (isalpha((unsigned char)hasil[i])) ada_huruf = true;
                if (isdigit((unsigned char)hasil[i])) ada_angka = true;
            }

            if (!ada_huruf || !ada_angka) {
                printf("Salah! Harus mengandung campuran huruf dan angka.\n\n");
                continue;
            }
        }

        valid = true; // Semua syarat terpenuhi
    }
}

// Fungsi utama untuk menambah data
void tambahData() {
    int nim;
    char nama[100];
    char password[100];

    printf("=== FORM TAMBAH DATA ===\n");
    inputAngkaValid("Masukkan NIM (7 digit)         : ", &nim, 7);
    inputStringValid("Masukkan Nama (3-30 huruf)     : ", nama, 3, 30, false);
    inputStringValid("Masukkan Password (min 8 char) : ", password, 8, 50, true);

    printf("\n=== DATA BERHASIL DISIMPAN ===\n");
    printf("NIM      : %d\n", nim);
    printf("Nama     : %s\n", nama);
    printf("Password : %s\n", password);
}

int main() {
    tambahData();
    printf("\nProgram selesai.\n");
    return 0;
}
