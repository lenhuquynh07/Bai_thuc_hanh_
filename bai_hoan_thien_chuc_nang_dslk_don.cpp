#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *link;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;


void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(LList L) {
    return (L.spt == 0);
}

Node* getNode(Data x) {
    Node *pp = (Node*) malloc(sizeof(Node));
    if (pp != NULL) {
        pp->infor = x;
        pp->link = NULL;
    }
    return pp;
}


// 1. Them vao dau danh sach
void insert_Head(LList *L, Data x) {
    Node *pp = getNode(x);
    if (pp == NULL) return;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        pp->link = L->pHead;
        L->pHead = pp;
    }
    L->spt++;
}

// 2. Them vao cuoi danh sach
void insert_Tail(LList *L, Data x) {
    Node *pp = getNode(x);
    if (pp == NULL) return;

    if (emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    } else {
        L->pTail->link = pp;
        L->pTail = pp;
    }
    L->spt++;
}

// Tim node theo ma sinh vien
Node* searchNode(LList L, int ma) {
    Node *pp = L.pHead;
    while (pp != NULL) {
        if (pp->infor.masv == ma)
            return pp;
        pp = pp->link;
    }
    return NULL;
}

// 3. Them nut moi vao sau nut q
void insert_After(LList *L, Node *q, Data x) {
    if (q == NULL) return;
    Node *pp = getNode(x);
    if (pp == NULL) return;

    pp->link = q->link;
    q->link = pp;
    if (q == L->pTail) {
        L->pTail = pp;
    }
    L->spt++;
}
// 4. Xoa nut dau danh sach
int delete_Head(LList *L) {
    if (emptyList(*L)) return 0;

    Node *pp = L->pHead;
    L->pHead = L->pHead->link;
    if (L->pHead == NULL) {
        L->pTail = NULL;
    }
    free(pp);
    L->spt--;
    return 1;
}

// 5. Xoa nut cuoi danh sach
int delete_Tail(LList *L) {
    if (emptyList(*L)) return 0;

    if (L->pHead == L->pTail) {
        free(L->pHead);
        initList(L);
        return 1;
    }

    Node *pp = L->pHead;
    while (pp->link != L->pTail) {
        pp = pp->link;
    }
    free(L->pTail);
    L->pTail = pp;
    L->pTail->link = NULL;
    L->spt--;
    return 1;
}

// 6. Xoa sinh vien theo ma so
int delete_ByMaSV(LList *L, int ma) {
    if (emptyList(*L)) return 0;

    if (L->pHead->infor.masv == ma) {
        return delete_Head(L);
    }

    Node *prev = L->pHead;
    Node *curr = L->pHead->link;
    while (curr != NULL && curr->infor.masv != ma) {
        prev = curr;
        curr = curr->link;
    }

    if (curr == NULL) return 0;

    prev->link = curr->link;
    if (curr == L->pTail) {
        L->pTail = prev;
    }
    free(curr);
    L->spt--;
    return 1;
}


// 7. Sap xep theo diem trung binh tang dan
float tinhDTB(Data x) {
    return (x.d1 + x.d2 + x.d3) / 3.0f;
}

void sortList_ByDTB(LList *L) {
    if (L->spt < 2) return;

    for (Node *i = L->pHead; i != NULL; i = i->link) {
        for (Node *j = i->link; j != NULL; j = j->link) {
            if (tinhDTB(i->infor) > tinhDTB(j->infor)) {
                Data temp = i->infor;
                i->infor = j->infor;
                j->infor = temp;
            }
        }
    }
}


void nhap(Data *x) {
    printf("Nhap ma sv (nhap <= 0 de huy): ");
    scanf("%d", &(x->masv));
    if (x->masv > 0) {
        printf("Nhap ho ten: ");
        scanf(" %[^\n]", x->hoten);
        printf("Nhap diem mon 1: ");
        scanf("%f", &(x->d1));
        printf("Nhap diem mon 2: ");
        scanf("%f", &(x->d2));
        printf("Nhap diem mon 3: ");
        scanf("%f", &(x->d3));
    }
}

void in(Data x) {
    printf("Ma: %-6d | Ten: %-22s | D1: %5.2f | D2: %5.2f | D3: %5.2f | DTB: %5.2f\n",
           x.masv, x.hoten, x.d1, x.d2, x.d3, tinhDTB(x));
}

void processList(LList L) {
    if (emptyList(L)) {
        printf("Danh sach dang rong!\n");
        return;
    }
    Node *pp = L.pHead;
    while (pp != NULL) {
        in(pp->infor);
        pp = pp->link;
    }
}

void freeList(LList *L) {
    while (!emptyList(*L)) {
        delete_Head(L);
    }
}

/////////////////////////////////////
int main() {
    LList L;
    int kt = 0;
    Data x;
    initList(&L);

    do {
        printf("\n===== QUAN LY SINH VIEN (DSLK DON) =====\n");
        printf("1: Them sinh vien vao dau danh sach\n");
        printf("2: Them sinh vien vao cuoi danh sach\n");
        printf("3: Them sinh vien vao sau mot ma SV\n");
        printf("4: Xoa sinh vien o dau danh sach\n");
        printf("5: Xoa sinh vien o cuoi danh sach\n");
        printf("6: Xoa sinh vien theo ma SV\n");
        printf("7: Tim sinh vien theo ma SV\n");
        printf("8: Sap xep danh sach theo DTB tang dan\n");
        printf("9: Duyet va in danh sach\n");
        printf("0: Thoat\n");
        printf("Moi ban chon: ");

        int chon;
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("\n--- Them vao dau ---\n");
                nhap(&x);
                if (x.masv > 0) insert_Head(&L, x);
                break;

            case 2:
                printf("\n--- Them vao cuoi ---\n");
                nhap(&x);
                if (x.masv > 0) insert_Tail(&L, x);
                break;

            case 3: {
                int maTim;
                printf("Nhap ma SV cua nut dung truoc: ");
                scanf("%d", &maTim);
                Node *q = searchNode(L, maTim);
                if (q == NULL) {
                    printf("Khong tim thay sinh vien co ma %d!\n", maTim);
                } else {
                    printf("Nhap thong tin SV moi can chen:\n");
                    nhap(&x);
                    if (x.masv > 0) insert_After(&L, q, x);
                }
                break;
            }

            case 4:
                if (delete_Head(&L)) printf("Da xoa sinh vien dau danh sach.\n");
                else printf("Danh sach rong, khong the xoa!\n");
                break;

            case 5:
                if (delete_Tail(&L)) printf("Da xoa sinh vien cuoi danh sach.\n");
                else printf("Danh sach rong, khong the xoa!\n");
                break;

            case 6: {
                int maXoa;
                printf("Nhap ma SV can xoa: ");
                scanf("%d", &maXoa);
                if (delete_ByMaSV(&L, maXoa)) printf("Da xoa sinh vien co ma %d.\n", maXoa);
                else printf("Khong tim thay sinh vien co ma %d!\n", maXoa);
                break;
            }

            case 7: {
                int maTim;
                printf("Nhap ma SV can tim: ");
                scanf("%d", &maTim);
                Node *kq = searchNode(L, maTim);
                if (kq != NULL) {
                    printf("Tim thay sinh vien:\n");
                    in(kq->infor);
                } else {
                    printf("Khong tim thay sinh vien co ma %d!\n", maTim);
                }
                break;
            }

            case 8:
                sortList_ByDTB(&L);
                printf("Da sap xep danh sach theo DTB tang dan!\n");
                processList(L);
                break;

            case 9:
                printf("\n--- Danh sach sinh vien (Tong: %d) ---\n", L.spt);
                processList(L);
                break;

            case 0:
                freeList(&L);
                printf("Da giai phong bo nho. Bye bye!\n");
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (kt == 0);

    return 0;
}
