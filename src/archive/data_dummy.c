//data_dummy
#define JAM  3600L
#define HARI 86400L

static void tambahUserDummy(const char *noIdentitas, const char *nama, const char *password) {
    if (jumlahUser >= MAX_USER) {
        return;
    }

    strcpy(users[jumlahUser].noIdentitas, noIdentitas);
    strcpy(users[jumlahUser].namaLengkap, nama);
    strcpy(users[jumlahUser].password, password);
    strcpy(users[jumlahUser].role, ROLE_MEMBER);

    jumlahUser++;
}

// dibuatYangLalu       : berapa detik yang lalu tugas dibuat
// deadlineDariSekarang : detik dari sekarang (negatif = deadline sudah lewat)
// Mengembalikan index tugas yang baru dibuat
static int tambahTugasDummy(const char *noMember, const char *nama, const char *deskripsi, const char *format, long dibuatYangLalu, long deadlineDariSekarang) {
    time_t sekarang = time(NULL);
    int i = jumlahTugas;

    if (jumlahTugas >= MAX_TUGAS) {
        return -1;
    }

    sprintf(tugas[i].kodeTugas, "TGS%03d", i + 1);
    strcpy(tugas[i].noIdentitasMember, noMember);
    strcpy(tugas[i].namaTugas, nama);
    strcpy(tugas[i].deskripsi, deskripsi);
    strcpy(tugas[i].formatTugas, format);
    tugas[i].tanggalDibuat = sekarang - dibuatYangLalu;
    tugas[i].tenggatTugas = sekarang + deadlineDariSekarang;

    // Record pengumpulan (selalu sejajar dengan indeks tugas)
    strcpy(pengumpulan[i].kodeTugas, tugas[i].kodeTugas);
    strcpy(pengumpulan[i].noIdentitasMember, noMember);
    strcpy(pengumpulan[i].hasilPengumpulan, "");
    pengumpulan[i].status = BELUM_DIKUMPULKAN;
    pengumpulan[i].poin = 0;

    jumlahTugas++;
    jumlahPengumpulan++;

    return i;
}

// sebelumDeadline : berapa detik sebelum deadline dikumpulkan
//                   (positif = tepat waktu, negatif = terlambat)
static void kumpulkanDummy(int indexTugas, const char *hasil, long sebelumDeadline) {
    if (indexTugas < 0) {
        return;
    }

    time_t waktu = tugas[indexTugas].tenggatTugas - sebelumDeadline;

    strcpy(pengumpulan[indexTugas].hasilPengumpulan, hasil);
    pengumpulan[indexTugas].waktuPengumpulan = waktu;
    pengumpulan[indexTugas].poin = hitungPoin(tugas[indexTugas].tanggalDibuat, waktu, tugas[indexTugas].tenggatTugas);
    pengumpulan[indexTugas].status = SUDAH_DIKUMPULKAN;
}

void isiDataDummy() {

    // ---------- Member (password = nama depan + "123", mis. "budi123") ----------

    tambahUserDummy("2024001", "Budi Santoso", "budi123");

    tambahUserDummy("2024002", "Siti Aminah", "siti123");

    tambahUserDummy("2024003", "Andi Pratama", "andi123");

    tambahUserDummy("2024004", "Dewi Lestari", "dewi123");

    tambahUserDummy("2024005", "Rizky Ramadhan", "rizky123");

    int t;

    // ---------- Tugas Budi (3 tugas, 2 terkumpul) ----------

    t = tambahTugasDummy("2024001", "Laporan Praktikum",

        "Laporan hasil praktikum modul 1", "PDF",

        6 * HARI, -3 * HARI);

    kumpulkanDummy(t, "laporan_budi.pdf", 2 * HARI);                    // 95 poin


    t = tambahTugasDummy("2024001", "Slide Presentasi",

        "Slide presentasi kelompok", "PDF",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "slide_budi.pdf", 8 * JAM);                       // 85 poin

    tambahTugasDummy("2024001", "Quiz Bab 3",

        "Jawaban quiz bab 3", "DOC/DOCX",

        1 * HARI, 5 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Siti (2 tugas, 1 terkumpul) ----------

    t = tambahTugasDummy("2024002", "Makalah Basis Data",

        "Makalah normalisasi database", "DOC/DOCX",

        5 * HARI, -2 * HARI);

    kumpulkanDummy(t, "https://drive.example.com/makalah", -90 * 60L);  // telat -> -20 poin

    tambahTugasDummy("2024002", "Desain UI",

        "Mockup aplikasi mobile", "FIG",

        3 * HARI, 3 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Andi (2 tugas, 1 terkumpul) ----------

    t = tambahTugasDummy("2024003", "Video Demo",

        "Video demo aplikasi 3 menit", "MP4",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "demo_andi.mp4", 20 * 60L);                       // 80 poin

    tambahTugasDummy("2024003", "Program Kalkulator",

        "Program kalkulator dalam C", "C",

        2 * HARI, 1 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Dewi (4 tugas, 2 terkumpul) ----------

    t = tambahTugasDummy("2024004", "Rekaman Podcast",

        "Rekaman podcast pembahasan proyek", "MP3",

        6 * HARI, -2 * HARI);

    kumpulkanDummy(t, "podcast_dewi.mp3", 30 * JAM);                    // 90 poin


    t = tambahTugasDummy("2024004", "Source Code Proyek",

        "Arsip source code lengkap", "ZIP",

        7 * HARI, -3 * HARI);

    kumpulkanDummy(t, "proyek_dewi.zip", 12 * JAM);                     // 85 poin

    tambahTugasDummy("2024004", "Desain Logo",

        "Logo aplikasi dalam file Figma", "FIG",

        2 * HARI, 4 * HARI);                                            // belum dikumpulkan

    tambahTugasDummy("2024004", "Naskah Pidato",

        "Naskah pidato presentasi akhir", "DOC/DOCX",

        1 * HARI, 6 * HARI);                                            // belum dikumpulkan

    // ---------- Tugas Rizky (3 tugas, semuanya terkumpul) ----------

    t = tambahTugasDummy("2024005", "Laporan Akhir",

        "Laporan akhir proyek kelompok", "PDF",

        7 * HARI, -3 * HARI);

    kumpulkanDummy(t, "laporan_rizky.pdf", -45 * 60L);                  // telat 45 menit -> -10 poin

    t = tambahTugasDummy("2024005", "Repositori Proyek",

        "Tautan repositori GitHub proyek", "LINK/URL",

        5 * HARI, -1 * HARI);

    kumpulkanDummy(t, "https://github.com/rizky/proyek", 60 * JAM);     // 95 poin

    t = tambahTugasDummy("2024005", "Rekaman Penjelasan",

        "Rekaman penjelasan fitur aplikasi", "MP3",

        4 * HARI, -1 * HARI);

    kumpulkanDummy(t, "penjelasan_rizky.mp3", 10 * JAM);                // 85 poin
}