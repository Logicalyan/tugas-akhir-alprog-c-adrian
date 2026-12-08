#include <stdio.h>
#include <stdlib.h>

int main() {
    char input1[] = "2500";
    char input2[] = "25abc";
    char input3[] = "halo";
    char *sisa;

    // 1. Input murni angka: "2500"
    long angka1 = strtol(input1, &sisa, 10);
    printf("%lld \n", angka1);
    // angka1 = 2500 | sisa menunjuk ke '\0' (akhir string -> VALID)
    
    // 2. Input campuran: "25abc"
    long angka2 = strtol(input2, &sisa, 10);
    printf("%lld \n", angka2);
    // angka2 = 25   | sisa menunjuk ke 'a' (bukan '\0' -> TIDAK VALID)
    
    // 3. Input huruf saja: "halo"
    long angka3 = strtol(input3, &sisa, 10);
    printf("%lld", angka3);
    // angka3 = 0    | sisa menunjuk ke 'h' (sama dengan awal input3 -> TIDAK VALID)

    return 0;
}