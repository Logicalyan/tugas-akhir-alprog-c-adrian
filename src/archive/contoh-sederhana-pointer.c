#include <stdio.h>
#include <string.h>

struct Siswa {
    char nama[50];
    int umur;
    float nilai;
};

void perbaruiData(struct Siswa *s, const char *namaBaru, float bonusNilai) {
    strcpy(s->nama, namaBaru);
    s->umur += 1;
    s->nilai += bonusNilai;
}

void tampilkanSiswa(const struct Siswa *s) {
    printf("Nama: %s | Umur: %d | Nilai: %.1f\n", s->nama, s->umur, s->nilai);
}

int main() {
    struct Siswa murid1 = {"Budi", 16, 80.0};

    printf("Sebelum diubah:\n");
    tampilkanSiswa(&murid1);

    perbaruiData(&murid1, "Budi Santoso", 10.5);

    printf("\nSetelah diubah lewat pointer:\n");
    tampilkanSiswa(&murid1);

    return 0;
}