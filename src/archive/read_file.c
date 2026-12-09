void bacaUser() {
    FILE *file = fopen("users.txt", "r");
    char baris[1024];

    if (file == NULL) {
        return;
    }

    jumlahUser = 0;

    while (jumlahUser < MAX_USER &&
        fgets(baris, sizeof(baris), file) != NULL) {

        int hasil = sscanf(baris, "%[^|]|%[^|]|%[^|]|%[^\r\n]",
            users[jumlahUser].noIdentitas,
            users[jumlahUser].namaLengkap,
            users[jumlahUser].password,
            users[jumlahUser].role
        );

        if (hasil == 4) {
            jumlahUser++;
        }
    }

    fclose(file);
}

void bacaTugas() {
    FILE *file = fopen("tugas.txt", "r");
    char baris[2048];
    long long tanggalDibuat, tenggatTugas;

    if (file == NULL) {
        return;
    }

    jumlahTugas = 0;

    while (jumlahTugas < MAX_TUGAS && fgets(baris, sizeof(baris), file) != NULL) {

        int i = jumlahTugas;

        int hasil = sscanf(baris,
            "%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%lld|%lld",
            tugas[i].kodeTugas,
            tugas[i].noIdentitasMember,
            tugas[i].namaTugas,
            tugas[i].deskripsi,
            tugas[i].formatTugas,
            &tanggalDibuat,
            &tenggatTugas
        );

        if (hasil == 7) {
            tugas[i].tanggalDibuat = (time_t) tanggalDibuat;
            tugas[i].tenggatTugas = (time_t) tenggatTugas;

            jumlahTugas++;
        }
    }

    fclose(file);
}

void bacaPengumpulan() {
    FILE *file = fopen("pengumpulan.txt", "r");
    char baris[2048];
    long long waktuPengumpulan;
    int status;

    if (file == NULL) {
        return;
    }

    jumlahPengumpulan = 0;

    while (jumlahPengumpulan < MAX_TUGAS &&
           fgets(baris, sizeof(baris), file) != NULL) {

        int i = jumlahPengumpulan;

        int hasil = sscanf(baris,
            "%[^|]|%[^|]|%[^|]|%lld|%d|%d",
            pengumpulan[i].kodeTugas,
            pengumpulan[i].noIdentitasMember,
            pengumpulan[i].hasilPengumpulan,
            &waktuPengumpulan,
            &status,
            &pengumpulan[i].poin
        );

        if (hasil == 6) {
            pengumpulan[i].waktuPengumpulan =
                (time_t) waktuPengumpulan;

            pengumpulan[i].status = status;

            if (strcmp(pengumpulan[i].hasilPengumpulan, "-") == 0) {
                strcpy(pengumpulan[i].hasilPengumpulan, "");
            }

            jumlahPengumpulan++;
        }
    }

    fclose(file);
}

void bacaData() {
    bacaUser();
    bacaTugas();
    bacaPengumpulan();
}

int main() {
    bacaData();

    menuUtama();

    simpanData();

    return 0;
}