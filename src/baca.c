#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Fungsi mengambil angka float terakhir/utama dari string kotor (misal "64,3 kg" -> 64.3)
double ekstrakAngka(const char *str) {
    char bersih[64];
    int j = 0;
    int sudahAdaAngka = 0;
    
    for (int i = 0; str[i] != '\0' && j < 63; i++) {
        if (isdigit((unsigned char)str[i])) {
            bersih[j++] = str[i];
            sudahAdaAngka = 1;
        } else if ((str[i] == '.' || str[i] == ',') && sudahAdaAngka) {
            bersih[j++] = '.'; // Ubah koma desimal jadi titik
        } else if (sudahAdaAngka && str[i] == ' ') {
            // Hentikan jika ada spasi setelah angka (misal "65.6 kg")
            break;
        }
    }
    bersih[j] = '\0';
    return atof(bersih);
}

int main() {
    FILE *fptr = fopen("../data/data.txt", "r");
    if (fptr == NULL) {
        printf("File tidak ditemukan.\n");
        return 1;
    }

    char baris[512];
    int noBaris = 0;

    while (fgets(baris, sizeof(baris), fptr) != NULL) {
        noBaris++;
        // Lewati 6 baris pertama (header multi-baris)
        if (noBaris <= 6) continue;

        char *kolom[7];
        int idx = 0;
        char *ptr = baris;

        // Pecah berdasarkan tanda kutip ganda (")
        while (*ptr && idx < 7) {
            if (*ptr == '"') {
                ptr++; // Lewati kutip pembuka
                kolom[idx++] = ptr;
                while (*ptr && *ptr != '"') ptr++; // Cari kutip penutup
                if (*ptr == '"') {
                    *ptr = '\0'; // Akhiri string kolom
                    ptr++;
                }
            } else {
                ptr++;
            }
        }

        if (idx == 7) {
            double berat = ekstrakAngka(kolom[2]);
            double tinggi = ekstrakAngka(kolom[3]);
            int usia = (int)ekstrakAngka(kolom[4]);
            int aktivitas = atoi(kolom[6]);

            printf("Nama: %-30s | BB: %5.1f | TB: %5.1f | Usia: %2d | JK: %-9s | Akt: %d\n",
                kolom[1], berat, tinggi, usia, kolom[5], aktivitas);
        }
    }

    fclose(fptr);
    return 0;
}
