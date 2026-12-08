#include <stdio.h>
#include "structs/struct.h"

#define FILEDB "../data/tambah.txt"

void tambahData() {
    Mahasiswa mhs;

    FILE *file = fopen(FILEDB, "a");
    if (file == NULL) {
        printf("Gagal membuka file! Pastikan folder tujuan sudah ada.\n");
        return;
    }

    printf("Masukkan NIM: ");
    scanf("%d", &mhs.nim);

    printf("Masukkan Nama: ");
    scanf(" %49[^\n]", mhs.nama);

    printf("Masukkan IPK: ");
    scanf("%f", &mhs.ipk);

    fprintf(file, "%d|%s|%.2f\n", mhs.nim, mhs.nama, mhs.ipk);
    fclose(file);
}

void tampilkanData() {
    Mahasiswa mhs;

    FILE *file = fopen(FILEDB, "r");
    if (file == NULL) {
        printf("Database kosong.\n");
        return;
    }

    char baris[256];

    printf("\n+------------+----------------------------------+-------+\n");
    printf("| %-10s | %-32s | %-5s |\n", "NIM", "Nama Mahasiswa", "IPK");
    printf("+------------+----------------------------------+-------+\n");

    while (fgets(baris, sizeof(baris), file)) {
        if (sscanf(baris, "%d|%49[^|]|%f", &mhs.nim, mhs.nama, &mhs.ipk) == 3) {
            printf("| %-10d | %-32s | %5.2f |\n", mhs.nim, mhs.nama, mhs.ipk);
        }
    }

    printf("+------------+----------------------------------+-------+\n");
    fclose(file);
}

int main() {

    // tambahData();
    tampilkanData();

    return 0;
}