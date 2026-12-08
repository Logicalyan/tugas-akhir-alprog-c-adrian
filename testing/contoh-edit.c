#include <stdio.h>
#include <string.h>

struct Siswa {
    char nama[50];
    int umur;
    float nilai;
};

// Fungsi khusus untuk mengedit SATU siswa lewat pointer dan scanf
void editSiswa(struct Siswa *target) {
    printf("\n--- Mengedit Data: %s ---\n", target->nama);

    // 1. Bersihkan sisa tombol Enter (\n) dari scanf pilihan sebelumnya
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    // 2. Baca satu baris penuh termasuk spasi
    printf("Masukkan nama baru  : ");
    fgets(target->nama, sizeof(target->nama), stdin);
    target->nama[strcspn(target->nama, "\n")] = '\0';

    printf("Masukkan umur baru  : ");
    scanf("%d", &target->umur);

    printf("Masukkan nilai baru : ");
    scanf("%f", &target->nilai);

    printf("Data berhasil diperbarui!\n");
}

void tampilkanSemua(const struct Siswa daftar[], int n) {
    printf("\n=== Daftar Siswa ===\n");
    for (int i = 0; i < n; i++) {
        printf("%d. %s | Umur: %d | Nilai: %.1f\n", 
            i + 1, daftar[i].nama, daftar[i].umur, daftar[i].nilai);
    }
}

int main() {
    struct Siswa kelas[3] = {
        {"Budi", 16, 75.0},
        {"Siti", 17, 88.0},
        {"Andi", 16, 82.5}
    };
    int n = 3;
    int pilihan;

    tampilkanSemua(kelas, n);

    printf("\nPilih nomor siswa yang ingin diedit (1-%d): ", n);
    scanf("%d", &pilihan);

    if (pilihan >= 1 && pilihan <= n) {
        // Ambil ALAMAT (&) elemen yang dipilih lalu kirim ke fungsi editSiswa
        editSiswa(&kelas[pilihan - 1]);
    } else {
        printf("Nomor tidak valid.\n");
    }

    // Cek hasil setelah diedit
    tampilkanSemua(kelas, n);

    return 0;
}