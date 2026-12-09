void tampilkanDurasi(double durasi) {
    long totalDetik = (long) durasi;

    long hari = totalDetik / 86400;
    long jam = (totalDetik % 86400) / 3600;
    long menit = (totalDetik % 3600) / 60;
    long detik = totalDetik % 60;

    printf("%ld hari %ld jam %ld menit %ld detik\n",
        hari, jam, menit, detik);
}

void keHurufKecil(char sumber[], char hasil[], int ukuran) {
    int i;

    for (i = 0; i < ukuran - 1 && sumber[i] != '\0'; i++) {
        hasil[i] = tolower((unsigned char)sumber[i]);
    }

    hasil[i] = '\0';
}

bool ambilEkstensi(const char namaFile[], char ekstensiOut[], int ukuranOut) {
    if (namaFile == NULL || ekstensiOut == NULL || ukuranOut <= 1) {
        return false;
    }

    if (strstr(namaFile, "://") != NULL) {
        return false;
    }

    const char *titik = strrchr(namaFile, '.');
    if (titik == NULL || titik == namaFile || *(titik + 1) == '\0') {
        return false;
    }

    char temp[64];
    strncpy(temp, titik + 1, sizeof(temp) - 1);
    temp[sizeof(temp) - 1] = '\0';

    int len = (int)strlen(temp);
    while (len > 0 && isspace((unsigned char)temp[len - 1])) {
        temp[--len] = '\0';
    }

    if (len == 0) {
        return false;
    }

    keHurufKecil(temp, ekstensiOut, ukuranOut);
    return true;
}

bool cekFormatSesuai(const char input[], const char formatTugas[]) {
    if (input == NULL || input[0] == '\0') {
        return false;
    }

    // Jika formatTugas kosong, izinkan semua input
    if (formatTugas == NULL || formatTugas[0] == '\0') {
        return true;
    }

    bool inputLink = (strncmp(input, "http://", 7) == 0 ||
                    strncmp(input, "https://", 8) == 0);

    char ekstensiInput[50];
    bool punyaEkstensi = ambilEkstensi(input, ekstensiInput, sizeof(ekstensiInput));

    char target[50];
    keHurufKecil((char *)formatTugas, target, sizeof(target));

    // formatTugas dapat berisi beberapa pilihan dipisah '/', mis. "doc/docx"
    for (char *pilihan = strtok(target, "/"); pilihan != NULL; pilihan = strtok(NULL, "/")) {
        if (strcmp(pilihan, "link") == 0 || strcmp(pilihan, "url") == 0) {
            if (inputLink) {
                return true;
            }
        } else if (punyaEkstensi && strcmp(ekstensiInput, pilihan) == 0) {
            return true;
        }
    }

    return false;
}

int hitungPoin(time_t waktuMulai, time_t waktuPengumpulan, time_t deadline) {

    if (waktuMulai <= 0 || waktuPengumpulan <= 0 || deadline <= 0) {
        return -1;
    }
    
    double totalDurasi = difftime(deadline, waktuMulai);
    if (totalDurasi <= 0) {
        return -1; 
    }

    if (waktuPengumpulan < waktuMulai) {
        waktuPengumpulan = waktuMulai;
    }

    double sisaWaktu = difftime(deadline, waktuPengumpulan);

    if (sisaWaktu < 0) {
        double detikTerlambat = -sisaWaktu;
        
        if (detikTerlambat <= 300) {
            return 80;
        }

        int jamTerlambat = (int)ceil(detikTerlambat / 3600.0);
        int penalti = -10 * jamTerlambat;
        return penalti; 
    }

    double rasioSisa = sisaWaktu / totalDurasi;

    if (rasioSisa >= 0.75) {
        return 100;
    } else if (rasioSisa >= 0.50) {
        return 95;
    } else if (rasioSisa >= 0.25) {
        return 90;
    } else if (rasioSisa >= 0.05) {
        return 85;
    } else {
        return 80;
    }
}

void kumpulkanTugas(int indexUser) {
    int daftarIndex[MAX_TUGAS];
    int jumlahPilihan = 0;
    int totalTugasMember = 0;
    char hasil[255];

    printf("\n===== KUMPULKAN TUGAS =====\n");

    for (int i = 0; i < jumlahTugas; i++) {
        if (strcmp(
            tugas[i].noIdentitasMember,
            users[indexUser].noIdentitas
        ) == 0) {
            totalTugasMember++;

            if (pengumpulan[i].status != SUDAH_DIKUMPULKAN) {
                daftarIndex[jumlahPilihan] = i;
                jumlahPilihan++;

                printf("%d. [%s] %s | Format: %s\n",
                    jumlahPilihan,
                    tugas[i].kodeTugas,
                    tugas[i].namaTugas,
                    tugas[i].formatTugas
                );
            }
        }
    }

    if (totalTugasMember == 0) {
        printf("Belum ada tugas yang diberikan kepada Anda.\n");
        return;
    }

    if (jumlahPilihan == 0) {
        printf("Semua tugas Anda sudah dikumpulkan.\n");
        return;
    }

    printf("0. Batal\n");
    printf("Pilih nomor tugas: ");
    int pilihan = inputAngka();

    if (pilihan == 0) {
        printf("Pengumpulan dibatalkan.\n");
        return;
    }

    if (pilihan < 1 || pilihan > jumlahPilihan) {
        printf("Pilihan tugas tidak valid.\n");
        return;
    }

    int index = daftarIndex[pilihan - 1];

    time_t sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    double selisihDetik = difftime(tugas[index].tenggatTugas, sekarang);

    printf("\nNama tugas : %s\n", tugas[index].namaTugas);
    printf("Format     : %s\n", tugas[index].formatTugas);
    printf("Deadline   : %s", ctime(&tugas[index].tenggatTugas));

    if (selisihDetik >= 0) {
        printf("Sisa waktu : ");
        tampilkanDurasi(selisihDetik);
    } else {
        printf("Status     : Lewat deadline\n");
        printf("Keterlambatan: ");
        tampilkanDurasi(-selisihDetik);
    }

    while (true) {
        if (!inputStringWajib(
            "Masukkan nama file atau link: ",
            hasil,
            sizeof(hasil)
        )) {
            return;
        }

        if (!cekFormatSesuai(hasil, tugas[index].formatTugas)) {
            printf("\n[DITOLAK] Format tidak sesuai! Tugas ini mensyaratkan format '%s'.\n",
                tugas[index].formatTugas);
            printf("Silakan periksa kembali nama file/link Anda atau batalkan.\n\n");
            continue;
        }

        break;
    }

    sekarang = time(NULL);
    if (sekarang == (time_t)-1) {
        printf("Gagal mendapatkan waktu sistem.\n");
        return;
    }

    strcpy(pengumpulan[index].hasilPengumpulan, hasil);
    pengumpulan[index].waktuPengumpulan = sekarang;

    pengumpulan[index].poin = hitungPoin(
        tugas[index].tanggalDibuat,
        sekarang,
        tugas[index].tenggatTugas
    );

    pengumpulan[index].status = SUDAH_DIKUMPULKAN;
    printf("\nPengumpulan berhasil!\n");
    printf("Poin: %d\n", pengumpulan[index].poin);
}