#include <stdio.h>

void printArray(int nilai[], int n){
    for(int i = 0; i < n; i++) {
        printf("%d ", nilai[i]);
    }
    printf("\n");
}

int main() {
    int n;
    int nilai[n];

    printf("Masukkan panjang array: ");
    scanf("%d", &n);
    for(int i = 0; i < n; i++)
    {
        printf("%d: ", i);
        scanf("%d", &nilai[i]);
    }

    printArray(nilai, n);

    // printf("%d", jumlahkan);
    // int nilai[] = {20, 40, 50, 30};
    // int len = sizeof(nilai)/sizeof(nilai[0]);
    // printArray(nilai, len);
}