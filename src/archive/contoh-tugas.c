#include <stdio.h>
#include <time.h>

#define FILEDB_TUGAS "../data/tugas.txt" 

typedef struct Tugas {
    char kode_tugas[10];        
    char nama_tugas[15];
    char deskripsi_tugas[30];
    char tenggat_tugas[17];
    char dibuat_pada[20];
    char format_tugas[8];
} Tugas;

void buatKodeOtomatis(char *kode_hasil) {
    FILE *file = fopen(FILEDB_TUGAS, "r");
    int jumlah_baris = 0;
    char baris[512];

    if (file != NULL) {
        while (fgets(baris, sizeof(baris), file)) {
            if (baris[0] != '\n' && baris[0] != '\r') {
                jumlah_baris++;
            }
        }
        fclose(file);
    }

    sprintf(kode_hasil, "TGS-%03d", jumlah_baris + 1);
}

void tambahTugas() {
    Tugas tgs;
    buatKodeOtomatis(tgs.kode_tugas);

    FILE *file = fopen(FILEDB_TUGAS, "a");
    if (file == NULL) {
        printf("Gagal membuka file! Pastikan folder tujuan sudah ada.\n");
        return;
    }
    
    printf("Kode Tugas (Otomatis): %s\n", tgs.kode_tugas);

    printf("Nama Tugas: ");
    scanf(" %50[^\n]", tgs.nama_tugas);
    
    printf("Deskripsi Tugas: ");
    scanf(" %254[^\n]", tgs.deskripsi_tugas);
    
    // Menggunakan %16[^\n] agar spasi antara tanggal dan jam ikut terbaca
    printf("Tenggat (DD-MM-YYYY HH:MM): ");
    scanf(" %16[^\n]", tgs.tenggat_tugas);
    
    printf("Format Tugas: ");
    scanf("%7s", tgs.format_tugas);

    // Ambil waktu saat ini
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(tgs.dibuat_pada, sizeof(tgs.dibuat_pada), "%d-%m-%Y %H:%M:%S", t);

    // Lebar kolom tenggat diubah menjadi %-16s
    fprintf(file, "| %-8s | %-15s | %-30s | %-16s | %-19s | %-6s |\n", 
            tgs.kode_tugas,
            tgs.nama_tugas, 
            tgs.deskripsi_tugas, 
            tgs.tenggat_tugas, 
            tgs.dibuat_pada, 
            tgs.format_tugas);

    printf("Tugas %s berhasil ditambahkan pada: %s\n", tgs.kode_tugas, tgs.dibuat_pada);
    fclose(file);
}

void tampilTugas() {
    FILE *file = fopen(FILEDB_TUGAS, "r");
    if (file == NULL) {
        printf("File tidak ditemukan atau belum ada data tugas.\n");
        return;
    }

    char baris[512]; 

    printf("\n+----------+-----------------+--------------------------------+------------------+---------------------+--------+\n");
    printf("| %-8s | %-15s | %-30s | %-16s | %-19s | %-6s |\n", "Kode", "Nama", "Deskripsi", "Tenggat", "Dibuat Pada", "Format");
    printf("+----------+-----------------+--------------------------------+------------------+---------------------+--------+\n");

    while (fgets(baris, sizeof(baris), file)) {
        printf("%s", baris);
    }

    printf("+----------+-----------------+--------------------------------+------------------+---------------------+--------+\n");
    fclose(file);
}

int main() {
    tambahTugas();
    tampilTugas();
    return 0;
}