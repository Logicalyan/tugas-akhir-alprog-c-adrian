void simpanUser() {
    FILE *file = fopen("users.txt", "w");

    if (file == NULL) {
        printf("Gagal membuka users.txt!\n");
        return;
    }

    for (int i = 0; i < jumlahUser; i++) {
        fprintf(file, "%s|%s|%s|%s\n",
            users[i].noIdentitas,
            users[i].namaLengkap,
            users[i].password,
            users[i].role
        );
    }

    fclose(file);
}

void simpanTugas() {
    FILE *file = fopen("tugas.txt", "w");

    if (file == NULL) {
        printf("Gagal membuka tugas.txt!\n");
        return;
    }

    for (int i = 0; i < jumlahTugas; i++) {
        fprintf(file, "%s|%s|%s|%s|%s|%lld|%lld\n",
            tugas[i].kodeTugas,
            tugas[i].noIdentitasMember,
            tugas[i].namaTugas,
            tugas[i].deskripsi,
            tugas[i].formatTugas,
            (long long) tugas[i].tanggalDibuat,
            (long long) tugas[i].tenggatTugas
        );
    }

    fclose(file);
}

void simpanPengumpulan() {
    FILE *file = fopen("pengumpulan.txt", "w");

    if (file == NULL) {
        printf("Gagal membuka pengumpulan.txt!\n");
        return;
    }

    for (int i = 0; i < jumlahPengumpulan; i++) {
        fprintf(file, "%s|%s|%s|%lld|%d|%d\n",
            pengumpulan[i].kodeTugas,
            pengumpulan[i].noIdentitasMember,
            strlen(pengumpulan[i].hasilPengumpulan) == 0
                ? "-"
                : pengumpulan[i].hasilPengumpulan,
            (long long) pengumpulan[i].waktuPengumpulan,
            pengumpulan[i].status,
            pengumpulan[i].poin
        );
    }

    fclose(file);
}

void simpanData() {
    simpanUser();
    simpanTugas();
    simpanPengumpulan();
}

