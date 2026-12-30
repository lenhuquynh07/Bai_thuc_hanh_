#include <iostream>
using namespace std;

void nhapMaTran(float** a, int dong, int cot) {
    for (int i = 0; i < dong; i++) {
        for (int j = 0; j < cot; j++) {
            cout << "Nhap a[" << i << "][" << j << "]: ";
            cin >> *(*(a + i) + j);
        }
    }
}

void xuatMaTran(float** a, int dong, int cot) {
    cout << "\nMa tran vua nhap:\n";
    for (int i = 0; i < dong; i++) {
        for (int j = 0; j < cot; j++) {
            cout << *(*(a + i) + j) << "\t";
        }
        cout << endl;
    }
}

int main() {
    int dong, cot;
    do {
        cout << "Nhap so dong va so cot (> 0): ";
        cin >> dong >> cot;
    } while (dong <= 0 || cot <= 0);

   
    float** a = new float*[dong];
    for (int i = 0; i < dong; i++) {
        a[i] = new float[cot];
    }

    nhapMaTran(a, dong, cot);
    xuatMaTran(a, dong, cot);

  
    for (int i = 0; i < dong; i++) {
        delete[] a[i];
    }
    delete[] a;

    return 0;
}
