#include <iostream>
#include <string>
using namespace std;


struct SinhVien {
    string hoTen;
    string maSV;
    float diem1;
    float diem2;
    float diem3;
};


struct Node {
    SinhVien data;
    Node* next;
};


struct LinkedList {
    Node* head;
    Node* tail;
};


void initList(LinkedList& list) {
    list.head = nullptr;
    list.tail = nullptr;
}


Node* createNode(SinhVien sv) {
    Node* p = new Node;
    p->data = sv;
    p->next = nullptr;
    return p;
}

int main() {
    LinkedList dsSinhVien;
    initList(dsSinhVien);

    cout << "Da khai bao va khoi tao thanh cong danh sach lien ket don Sinh Vien.\n";
    return 0;
}
