#ifndef TUGAS_H
#define TUGAS_H

typedef struct Tugas {
    char kode_tugas[10];
    char nama_tugas[51];
    char deskripsi_tugas[101];
    char tenggat_tugas[11];
    char format_tugas[8];
} Tugas;

// Relasi tugas <-> pelajar 
typedef struct PenugasanTugas {
    char kode_tugas[10];
    int noIdentitas;
} PenugasanTugas;

// Catatan pengumpulan tugas oleh pelajar
typedef struct Pengumpulan {
    char kode_tugas[10];
    int noIdentitas;
    char file_asli[101];
    char waktu_kumpul[17];
    char status[12];
} Pengumpulan;

#endif