#include <stdio.h>
#include <stdlib.h>

struct SinhVien {
    char hoTen[50];
    char maSV[20];
    float diem1;
    float diem2;
    float diem3;
};

void nhapDanhSach(struct SinhVien *ds, int n) {
    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap thong tin sinh vien thu %d ---\n", i + 1);
        printf("Ho ten: ");
        scanf(" %[^\n]", (ds + i)->hoTen);
        printf("Ma sinh vien: ");
        scanf(" %[^\n]", (ds + i)->maSV);
        printf("Diem 1: ");
        scanf("%f", &(ds + i)->diem1);
        printf("Diem 2: ");
        scanf("%f", &(ds + i)->diem2);
        printf("Diem 3: ");
        scanf("%f", &(ds + i)->diem3);
    }
}

void inDanhSach(struct SinhVien *ds, int n) {
    printf("\n==================== DANH SACH SINH VIEN ====================\n");
    printf("%-15s %-25s %-10s %-10s %-10s\n", "Ma SV", "Ho Ten", "Diem 1", "Diem 2", "Diem 3");

    for (int i = 0; i < n; i++) {
        printf("%-15s %-25s %-10.2f %-10.2f %-10.2f\n",
               (ds + i)->maSV,
               (ds + i)->hoTen,
               (ds + i)->diem1,
               (ds + i)->diem2,
               (ds + i)->diem3);
    }
}

int main() {
    int n;
    do {
        printf("Nhap so luong sinh vien (> 0): ");
        scanf("%d", &n);
    } while (n <= 0);

    
    struct SinhVien *ds = (struct SinhVien *)malloc(n * sizeof(struct SinhVien));
    if (ds == NULL) {
        printf("Khong du bo nho!\n");
        return 1;
    }

    nhapDanhSach(ds, n);
    inDanhSach(ds, n);

  
    free(ds);
    return 0;
}
