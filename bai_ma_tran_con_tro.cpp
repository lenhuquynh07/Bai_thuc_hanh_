#include <stdio.h>
#include <stdlib.h>

void nhapMaTran(int **a, int dong, int cot) {
    for (int i = 0; i < dong; i++) {
        for (int j = 0; j < cot; j++) {
            printf("Nhap a[%d][%d]: ", i, j);
            scanf("%d", (*(a + i) + j));
        }
    }
}

void xuatMaTran(int **a, int dong, int cot) {
    printf("\nMa tran vua nhap:\n");
    for (int i = 0; i < dong; i++) {
        for (int j = 0; j < cot; j++) {
            printf("%d\t", *(*(a + i) + j));
        }
        printf("\n");
    }
}

void giaiPhongMaTran(int **a, int dong) {
    for (int i = 0; i < dong; i++) {
        free(a[i]);
    }
    free(a);
}

int main() {
    int dong, cot;

    do {
        printf("Nhap so dong (> 0): ");
        scanf("%d", &dong);
        printf("Nhap so cot (> 0): ");
        scanf("%d", &cot);
    } while (dong <= 0 || cot <= 0);

   
    int **a = (int **)malloc(dong * sizeof(int *));
    if (a == NULL) {
        printf("Khong du bo nho!\n");
        return 1;
    }

    
    for (int i = 0; i < dong; i++) {
        a[i] = (int *)malloc(cot * sizeof(int));
        if (a[i] == NULL) {
            printf("Khong du bo nho!\n");
            for (int k = 0; k < i; k++) free(a[k]);
            free(a);
            return 1;
        }
    }

    nhapMaTran(a, dong, cot);
    xuatMaTran(a, dong, cot);

   
    giaiPhongMaTran(a, dong);

    return 0;
}
