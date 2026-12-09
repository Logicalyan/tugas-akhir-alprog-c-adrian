struct User {
    char noIdentitas[20];
    char namaLengkap[100];
    char password[50];
    char role[20];
};

struct Tugas {
    char kodeTugas[20];
    char namaTugas[100];
    char deskripsi[255];

    char noIdentitasMember[20];

    time_t tanggalDibuat;
    time_t tenggatTugas;

    char formatTugas[50];
};

struct Pengumpulan {
    char kodeTugas[20];
    char noIdentitasMember[20];
    char hasilPengumpulan[255];

    time_t waktuPengumpulan;

    int status;
    int poin;
};