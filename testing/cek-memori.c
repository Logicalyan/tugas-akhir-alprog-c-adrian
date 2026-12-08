#include <stdio.h>
#include <stdlib.h>

size_t memori_terpakai = 0; // Penghitung manual dalam byte

void* my_malloc(size_t ukuran) {
    void* ptr = malloc(ukuran);
    if (ptr != NULL) {
        memori_terpakai += ukuran;
    }
    return ptr;
}

void my_free(void* ptr, size_t ukuran) {
    if (ptr != NULL) {
        free(ptr);
        memori_terpakai -= ukuran;
    }
}

int main() {
    printf("Memori awal: %zu byte\n", memori_terpakai);

    // Pesan 100 integer (~400 byte)
    int *angka = (int*)my_malloc(100 * sizeof(int));
    printf("Setelah malloc: %zu byte\n", memori_terpakai);

    // Bebaskan kembali
    my_free(angka, 100 * sizeof(int));
    printf("Setelah free: %zu byte\n", memori_terpakai);

    return 0;
}