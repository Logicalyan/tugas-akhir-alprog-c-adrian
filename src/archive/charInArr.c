#include <stdio.h>

void printArray(int n, int maks_n, char nilai[n][maks_n]){
    for(int i = 0; i < n; i++) {
        printf("%d: ", i);
        printf("%s ", nilai[i]);
    }
    printf("\n");
}

int main() {
    int n;
    int maks_n;
    
    printf("Masukkan panjang array: ");
    scanf("%d", &n);
    
    printf("Masukkan batas panjang char array: ");
    scanf("%d", &maks_n);

    char nama[n][maks_n];

    for(int i = 0; i < n; i++)
    {
        printf("%d: ", i);
        scanf("%s", nama[i]);
    }

    printArray(n, maks_n, nama);

    // printf("%d", jumlahkan);
    // int nilai[] = {20, 40, 50, 30};
    // int len = sizeof(nilai)/sizeof(nilai[0]);
    // printArray(nilai, len);
}