# Laporan Penggunaan AI

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah masukan rancangan untuk perhitungan poin pengumpulan tugas (penilaian berbasis rasio sisa waktu dan pilihan model penalti keterlambatan), contoh kode untuk validasi format pengumpulan tugas (`ambilEkstensi()` dan `cekFormatSesuai()`), serta saran refactor dan perbaikan teknis terhadap kode saya sendiri; bagian yang terpengaruh adalah fungsi `hitungPoin`, fungsi `ambilEkstensi`, fungsi `cekFormatSesuai`, alur input pada `kumpulkanTugas()`, serta penggunaan konstanta, `const` pada parameter string, `snprintf`, dan fungsi bantu `isMember()` pada kode final; kontribusi saya adalah menemukan masalah pada rancangan awal, memilih dan menolak opsi yang ditawarkan AI, menulis dan menyesuaikan kode `hitungPoin`, mempelajari fungsi-fungsi pustaka string yang dipakai pada kode validasi, memasangkan validasi ke dalam `kumpulkanTugas()` dengan perulangan input, serta memilih saran refactor yang saya terima dan menerapkannya sendiri pada kode final; dan cara saya memeriksa hasilnya adalah menjalankan program dan mengujinya sampai berjalan sesuai yang diharapkan **[ISI: sebutkan kasus ujinya, lihat tiap interaksi di bawah]**.
 
umber kode/pustaka lain: pustaka standar C, yaitu `<time.h>` (`time_t`, `difftime`), `<math.h>` (`ceil`), `<string.h>` (`strstr`, `strrchr`, `strncpy`, `strncmp`, `strcmp`, `strtok`, `strlen`), `<ctype.h>` (`isspace`), `<stdio.h>`, dan `<stdbool.h>`.
 
Sumber belajar lain yang saya gunakan:
 
- Petani Kode, Struct di C: https://www.petanikode.com/c-struct/
- Petani Kode, File di C: https://www.petanikode.com/c-file/
- Petani Kode, Fungsi di C: https://www.petanikode.com/c-fungsi/
- Petani Kode, Input dan Output di C: https://www.petanikode.com/c-input-output/
- Petani Kode, Header di C: https://www.petanikode.com/c-header/
- W3Schools, Date and Time di C: https://www.w3schools.com/c/c_date_time.php
- W3Schools, referensi `<time.h>`: https://www.w3schools.com/c/c_ref_time.php
- W3Schools, referensi pustaka standar C: https://www.w3schools.com/c/c_ref_reference.php
- W3Schools, referensi `<stdio.h>`: https://www.w3schools.com/c/c_ref_stdio.php
- W3Schools, referensi `<stdbool.h>`: https://www.w3schools.com/c/c_ref_stdbool.php
- W3Schools, referensi `<ctype.h>`: https://www.w3schools.com/c/c_ref_ctype.php
- W3Schools, referensi `<string.h>`: https://www.w3schools.com/c/c_ref_string.php
- W3Schools, referensi `<math.h>`: https://www.w3schools.com/c/c_ref_math.php
 
Bagian yang memakai sumber tersebut: referensi `<string.h>` dan `<ctype.h>` untuk memahami fungsi pada `ambilEkstensi()` dan `cekFormatSesuai()`; referensi `<time.h>` dan materi Date and Time untuk `time_t` dan `difftime` pada `hitungPoin`; referensi `<math.h>` untuk fungsi `ceil` pada pembulatan jam keterlambatan di `hitungPoin`;
 
---

## Interaksi 1: Perancangan perhitungan poin berdasarkan rasio waktu

**Konteks / masalah dari saya:**
Kode awal menentukan poin dari selisih waktu absolut (detik) antara pengumpulan dan deadline, dengan ambang tetap:

```c
int hitungPoin(time_t waktuPengumpulan, time_t deadline) {

    double selisih = difftime(deadline, waktuPengumpulan);
    if (selisih < 0) {
        double detikTerlambat = -selisih;
        int jamTerlambat = (int)(detikTerlambat / 3600);
        if (detikTerlambat > jamTerlambat * 3600.0) {
            jamTerlambat++;
        }
        return -10 * jamTerlambat;
    }
    if (selisih > 86400) {
        return 100;
    } else if (selisih >= 43200) {
        return 95;
    } else if (selisih >= 21600) {
        return 90;
    } else if (selisih > 1800) {
        return 85;
    } else {
        return 80;
    }
}
```

Saya menyadari rancangan ini tidak adil untuk tugas yang dibuat kurang dari 24 jam sebelum deadline: pengumpul secepat apa pun tidak mungkin mencapai selisih lebih dari 86400 detik, sehingga tidak bisa mendapat poin penuh.

**Prompt saya:** 
```bash 
bagaimana menentukan hitungPoin agar lebih masuk akal dan konkret, dikarenakan bisa saja, dibutuhkannya memang hanya dalam jangka beberapa jam, tapi poin justru berubah drastis, seharusnya sudah tepat sasaran, namun justru malah gagal, validasi apa yang seharusnya tepat sasaran?
```

**Ringkasan keluaran AI:**
AI menyarankan mengganti ambang waktu absolut dengan rasio sisa waktu terhadap total durasi tugas (`rasioSisa = sisaWaktu / totalDurasi`, bernilai 0.0 sampai 1.0). Poin ditentukan dari rasio: >= 0.75 mendapat 100, >= 0.50 mendapat 95, >= 0.25 mendapat 90, >= 0.05 mendapat 85, dan di bawah itu mendapat 80. Dengan cara ini penilaian adil untuk tugas berdurasi pendek maupun panjang.

**Bagian yang diterima / diubah / ditolak:**
- Diterima: ide memakai rasio sisa waktu terhadap total durasi beserta tingkatan persentasenya.
- Diubah (oleh saya): menambah parameter `waktuMulai` untuk menghitung `totalDurasi`; menambah validasi input (waktu <= 0 atau `totalDurasi <= 0` mengembalikan `-1`, sekaligus mencegah pembagian dengan nol); jika `waktuPengumpulan < waktuMulai` nilainya disamakan dengan `waktuMulai`; menambah toleransi keterlambatan 5 menit (terlambat <= 300 detik tetap mendapat 80); menyederhanakan pembulatan jam keterlambatan dengan `ceil`; serta menggabungkan semuanya dengan penalti keterlambatan dalam satu fungsi.
- Ditolak: **tidak Ada**

**Kode akhir:**

```c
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
```

**Kontribusi saya:**
Saya yang menemukan masalah ketidakadilan pada rancangan awal dan merumuskan pertanyaannya. Saya juga yang mengintegrasikan ide rasio ke dalam fungsi, menambah validasi input, penanganan `waktuPengumpulan < waktuMulai`, dan toleransi 5 menit.

**Cara saya memeriksa hasilnya:**
**menjalankan fungsi dengan berbagai kasus uji di `main()`, termasuk batas rasio 75%/50%/25%/5%, terlambat tepat 5 menit, terlambat 1 jam lebih 1 detik, dan input tidak valid

---

## Interaksi 2: Validasi format pengumpulan tugas (`ambilEkstensi()` dan `cekFormatSesuai()`)
 
**Konteks / masalah dari saya:**
Pada `kumpulkanTugas()`, input pengumpulan hanya dibaca dengan `inputStringWajib()` tanpa memeriksa apakah isinya sesuai `formatTugas` yang disyaratkan:
 
```c
if (!inputStringWajib(
        "Masukkan nama file atau link: ",
        hasil,
        sizeof(hasil)
    )) {
        return;
    }
```
 
**Prompt saya:** "Saat ini saya belum memiliki validasi dalam pengumpulan formatTugas, bagaimana cara pembuatan validasinya agar sesuai dan dapat diterapkan di kode." Saya juga menyertakan kode `kumpulkanTugas()` sebelum diubah.
 
**Ringkasan keluaran AI:**
AI memberikan dua fungsi:
- `ambilEkstensi()`: mengambil ekstensi dari nama file. Fungsi ini menolak input yang berisi `://` (link), mencari titik terakhir dengan `strrchr`, menolak jika tidak ada titik atau tidak ada karakter setelah titik, menyalin ekstensi ke buffer sementara, membuang spasi di akhir, lalu mengubahnya ke huruf kecil dengan `keHurufKecil()`.
- `cekFormatSesuai()`: membandingkan input dengan `formatTugas`. Jika `formatTugas` kosong, semua input diizinkan. Input dikenali sebagai link jika diawali `http://` atau `https://`. `formatTugas` boleh berisi beberapa pilihan dipisah `/` (misalnya `doc/docx`) yang dipecah dengan `strtok`; pilihan `link` atau `url` cocok dengan input berupa link, sedangkan pilihan lain dicocokkan dengan ekstensi file.
 
Kode akhir dari AI:
 
```c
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
```
 
**Bagian yang diterima / diubah / ditolak:**
- Diterima: **Keseluruhan kode dari AI saya terima karena saya sudah pertimbangkan dan cari tahu bagaimana kegunanaannya**
- Diubah (oleh saya): cara pemakaian pada `kumpulkanTugas()`. Input kini dibungkus perulangan `while (true)` yang memanggil `cekFormatSesuai()`. Jika format tidak sesuai, program menampilkan pesan penolakan beserta format yang disyaratkan, lalu meminta input ulang; jika sesuai, perulangan berhenti:
 
```c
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
```
- Ditolak: Tidak ada.
 
**Kontribusi saya:**
Saya yang menemukan bahwa pengumpulan belum memiliki validasi format dan merumuskan kebutuhannya. Setelah menerima kode dari AI, saya mencari tahu dan mempelajari arti serta cara kerja fungsi-fungsi pustaka string yang dipakai (`strstr`, `strrchr`, `strncpy`, `strncmp`, `strcmp`, `strtok`, dan `isspace`) agar dapat memahami dan menjelaskan kodenya. Saya juga yang memasangkan `cekFormatSesuai()` ke dalam `kumpulkanTugas()`, merancang perulangan input ulang, dan menulis pesan penolakannya.
 
**Cara saya memeriksa hasilnya:**
Saya menjalankan program dan menguji pengumpulan dengan input yang sesuai dan tidak sesuai format, dan hasilnya berjalan sebagaimana mestinya (input sesuai diterima, input tidak sesuai ditolak dan diminta ulang). **[ISI: sebutkan kasus ujinya yang benar-benar Anda coba, misalnya nama file dengan ekstensi benar, ekstensi salah, huruf besar seperti `.PDF`, tanpa ekstensi, link `https://...`, dan tugas dengan format `doc/docx`]**


---
 
## Interaksi 3: Saran refactor dan perbaikan teknis pada kode (`non-final-sblm.c`)
 
**Konteks / masalah dari saya:**
Saya meminta AI memeriksa kode `non-final-sblm.c` buatan saya sendiri untuk melihat bagian yang kiranya duplikat dan dapat dirapikan.
 
**Prompt saya:** "apakah memiliki saran untuk refactor atau hal yang berkaitan dengan teknis pada kode tersebut?"
 
**Ringkasan keluaran AI:**
AI memberikan 10 saran, diurutkan dari dampak terbesar:
1. Menggabungkan struct `Pengumpulan` ke dalam `Tugas`, karena keduanya terhubung hanya lewat indeks array yang harus sejajar dan ada field yang duplikat.
2. Mengganti angka dan string "ajaib" (misalnya `status == 1`, `"admin"`, `"member"`) dengan konstanta.
3. Mengompilasi dengan flag `-Wall -Wextra` untuk menangkap kesalahan lebih awal.
4. Membuat fungsi bantu untuk menghilangkan duplikasi blok "Pengumpul Tercepat" dan "Durasi Terlama" di `miniDashboard`.
5. Menambahkan prototype fungsi di bagian atas file.
6. Memakai `snprintf` menggantikan `sprintf` dan menambahkan `const` pada parameter string yang tidak diubah.
7. Membuat fungsi bantu `isMember(int indexUser)` untuk pengecekan role `"member"` yang berulang.
8. Menyimpan data ke file (`fwrite`/`fread`).
9. Catatan keamanan penyimpanan password.
10. Penanganan EOF pada menu.
 
**Bagian yang diterima / diubah / ditolak:**
- Diterima dan diterapkan: saran 2 (konstanta), saran 6 (`snprintf` dan `const`), dan saran 7 (fungsi bantu `isMember`).
- Direncanakan, belum diterapkan: saran 5 (prototype fungsi) dan saran 8 (penyimpanan ke file), jika waktu memungkinkan.
- Ditolak: saran lainnya (1, 3, 4, 9, dan 10). Saran-saran ini tidak saya terapkan demi efisiensi eksperimen, karena saya memprioritaskan hal yang lebih penting dan mendesak terlebih dahulu, yaitu fungsi inti seperti perhitungan poin dan validasi format pengumpulan. Saran tersebut bersifat penyempurnaan, sehingga tidak menghambat program berjalan dengan benar.
 
**Kontribusi saya:**
Saya yang memilih saran mana yang sesuai kebutuhan, lalu menerapkannya sendiri langsung pada kode final. Penerapan tersebut tidak mengubah perilaku program: program tetap berjalan dengan aman setelah perubahan. **[ISI: contoh bagian kode yang Anda ubah, misalnya konstanta apa yang dibuat dan di mana `isMember()` dipakai]**
 
**Cara saya memeriksa hasilnya:**
Saya menjalankan program setelah perubahan dan memastikan fungsinya tetap berjalan seperti sebelumnya. **[ISI: sebutkan yang benar-benar Anda uji, misalnya login admin dan member, pembuatan kode tugas dengan `snprintf`, menu dashboard, dan apakah ada peringatan saat kompilasi]**