#include <stdio.h>
#include <stdbool.h>
#include <string.h>

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int inputWajibAngka(const char *pesan) {
    int angka;
    char sisa;
    while (true) {
        printf("%s", pesan);
        if (scanf("%d%c", &angka, &sisa) == 2 && sisa == '\n') {
            return angka;
        }
        printf("[!] Salah: Masukkan angka saja, jangan huruf/simbol.\n");
        bersihkanBuffer();
    }
}

int inputAngkaRentang(const char *pesan, int min, int max) {
    while (true) {
        int angka = inputWajibAngka(pesan);
        if (angka >= min && angka <= max) {
            return angka;
        }
        printf("[!] Salah: Angka harus antara %d hingga %d.\n", min, max);
    }
}

bool validasiCocok(const char *str1, const char *str2) {
    return strcmp(str1, str2) == 0;
}

int main() {
    // Uji Validasi 1: Wajib angka
    int id = inputWajibAngka("Masukkan ID Siswa (angka saja): ");

    // Uji Validasi 2: Angka tertentu (0 - 100)
    int nilai = inputAngkaRentang("Masukkan Nilai Ujian (0-100): ", 0, 100);

    // Uji Validasi 3: Kesesuaian dua data
    char pass1[50], pass2[50];
    printf("Buat Password      : ");
    scanf(" %49[^\n]", pass1);
    printf("Konfirmasi Password: ");
    scanf(" %49[^\n]", pass2);

    bool hasilCek = validasiCocok(pass1, pass2);

    printf("\n=== HASIL VALIDASI ===\n");
    printf("ID    : %d\n", id);
    printf("Nilai : %d\n", nilai);
    printf("Status kecocokan password: %s\n", hasilCek ? "TRUE (Cocok)" : "FALSE (Tidak Sesuai)");

    return 0;
}