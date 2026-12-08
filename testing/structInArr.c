#include <stdio.h>

struct Siswa {
    char nama[50];
    int umur;
    float nilai;
};

void printArray(const struct Siswa daftar[], int n) {
    printf("\n=== Daftar Siswa ===\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s | Umur: %d | Nilai: %.1f\n", 
            i + 1, 
            daftar[i].nama, 
            daftar[i].umur, 
            daftar[i].nilai);
    }
}

int main() {
    int n;
    printf("Masukkan jumlah siswa: ");
    scanf("%d", &n);

    struct Siswa kelas[n];

    for (int i = 0; i < n; i++) {
        printf("\nSiswa ke-%d\n", i + 1);
        printf("Nama  : ");
        scanf("%s", kelas[i].nama);
        printf("Umur  : ");
        scanf("%d", &kelas[i].umur);
        printf("Nilai : ");
        scanf("%f", &kelas[i].nilai);
    }

    printArray(kelas, n);

    return 0;
}