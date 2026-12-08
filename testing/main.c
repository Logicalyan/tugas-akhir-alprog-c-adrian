#include <stdio.h>

struct Siswa {
    char nama[50];
    int umur;
    float nilai;
};

int main() {
    struct Siswa kelas[100];
    int jumlah = 0;          
    int menu;

    do {
        printf("\n=== MENU DATA SISWA (%d/100) ===\n", jumlah);
        printf("1. Tambah Data Siswa\n");
        printf("2. Lihat Semua Data\n");
        printf("3. Edit Data Siswa\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &menu);

        switch (menu) {
            case 1:
                if (jumlah < 100) {
                    printf("\nNama  : ");
                    scanf(" %49[^\n]", kelas[jumlah].nama);
                    printf("Umur  : ");
                    scanf("%d", &kelas[jumlah].umur);
                    printf("Nilai : ");
                    scanf("%f", &kelas[jumlah].nilai);
                    
                    jumlah++;
                    printf("Data berhasil ditambahkan!\n");
                } else {
                    printf("Kapasitas penuh!\n");
                }
                break;

            case 2:
                printf("\n--- Daftar Siswa ---\n");
                if (jumlah == 0) printf("Belum ada data.\n");
                for (int i = 0; i < jumlah; i++) {
                    printf("%d. %s | Umur: %d | Nilai: %.1f\n",
                        i + 1, kelas[i].nama, kelas[i].umur, kelas[i].nilai);
                }
                break;

            case 3: {
                int idx;
                printf("Masukkan nomor siswa yang ingin diedit (1-%d): ", jumlah);
                scanf("%d", &idx);
                if (idx >= 1 && idx <= jumlah) {
                    struct Siswa *target = &kelas[idx - 1];
                    printf("Nama baru  : ");
                    scanf(" %49[^\n]", target->nama);
                    printf("Umur baru  : ");
                    scanf("%d", &target->umur);
                    printf("Nilai baru : ");
                    scanf("%f", &target->nilai);
                    printf("Data diperbarui!\n");
                } else {
                    printf("Nomor tidak valid!\n");
                }
                break;
            }

            case 0:
                printf("Program selesai.\n");
                break;

            default:
                printf("Pilihan tidak tersedia.\n");
        }
    } while (menu != 0);  

    return 0;
}