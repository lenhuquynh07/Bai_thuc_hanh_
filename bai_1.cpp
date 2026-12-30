#include <iostream>
using namespace std;

void nhapMang(float* a, int n) {
    for (int i = 0; i < n; i++) {
        cout << "Nhap phan tu a[" << i << "]: ";
        cin >> *(a + i);
    }
}

void xuatMang(float* a, int n) {
    cout << "Mang vua nhap: ";
    for (int i = 0; i < n; i++) {
        cout << *(a + i) << " ";
    }
    cout << endl;
}

int main() {
    int n;
    do {
        cout << "Nhap so luong phan tu n (> 0): ";
        cin >> n;
    } while (n <= 0);

    
    float* a = new float[n];

    nhapMang(a, n);
    xuatMang(a, n);

  
    delete[] a;
    return 0;
}
