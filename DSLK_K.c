
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
    char hoten[30];
    int masv;
    float d1, d2, d3;
} Data;

typedef struct tagNode {
    Data infor;
    struct tagNode *next, *prev;
} Node;

typedef struct {
    Node *pHead;
    Node *pTail;
    int spt;
} LList;

/////////////////////////////////////

void initList(LList *L) {
    L->pHead = NULL;
    L->pTail = NULL;
    L->spt = 0;
}

int emptyList(LList L) {
    return (L.spt == 0);
}

int fullList(LList L) {
    return (L.spt == 50);
}

/////////////////////////////////////
// Them vao dau

void insert_Head(LList *L, Data x) {
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));

    if(pp == NULL) return;

    pp->infor = x;
    pp->prev = NULL;
    pp->next = L->pHead;

    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        L->pHead->prev = pp;
        L->pHead = pp;
    }

    L->spt++;
}

/////////////////////////////////////
// Them vao cuoi

void insert_Tail(LList *L, Data x) {
    Node *pp;
    pp = (Node*)malloc(sizeof(Node));

    if(pp == NULL) return;

    pp->infor = x;
    pp->next = NULL;
    pp->prev = L->pTail;

    if(emptyList(*L)) {
        L->pHead = pp;
        L->pTail = pp;
    }
    else {
        L->pTail->next = pp;
        L->pTail = pp;
    }

    L->spt++;
}

/////////////////////////////////////
// Them sau mot nut q

void insert_After(LList *L, Node *q, Data x) {
    Node *pp;

    if(q == NULL) return;

    if(q == L->pTail) {
        insert_Tail(L, x);
        return;
    }

    pp = (Node*)malloc(sizeof(Node));

    if(pp == NULL) return;

    pp->infor = x;
    pp->next = q->next;
    pp->prev = q;

    q->next->prev = pp;
    q->next = pp;

    L->spt++;
}

/////////////////////////////////////
// Chen tang theo ma sinh vien

void chen_tang(LList *L, Data x) {
    Node *pp = L->pHead;
    Node *q = NULL;

    while(pp != NULL && pp->infor.masv < x.masv) {
        q = pp;
        pp = pp->next;
    }

    if(q == NULL) {
        insert_Head(L, x);
    }
    else {
        insert_After(L, q, x);
    }
}

/////////////////////////////////////
// Xoa nut dau

void del_Head(LList *L) {
    Node *pp;

    if(emptyList(*L)) return;

    pp = L->pHead;
    L->pHead = pp->next;

    if(L->pHead != NULL)
        L->pHead->prev = NULL;
    else
        L->pTail = NULL;

    free(pp);
    L->spt--;
}

/////////////////////////////////////
// Xoa nut cuoi

void del_Tail(LList *L) {
    Node *pp;

    if(emptyList(*L)) return;

    pp = L->pTail;
    L->pTail = pp->prev;

    if(L->pTail != NULL)
        L->pTail->next = NULL;
    else
        L->pHead = NULL;

    free(pp);
    L->spt--;
}

/////////////////////////////////////
// Xoa nut sau q

void del_After(LList *L, Node *q) {
    Node *pp;

    if(q == NULL || q->next == NULL) return;

    pp = q->next;

    q->next = pp->next;

    if(pp->next != NULL)
        pp->next->prev = q;
    else
        L->pTail = q;

    free(pp);
    L->spt--;
}

/////////////////////////////////////
// Xoa theo ma sinh vien

int del_Masv(LList *L, int masv) {
    Node *pp = L->pHead;
    Node *q = NULL;

    while(pp != NULL && pp->infor.masv != masv) {
        q = pp;
        pp = pp->next;
    }

    if(pp == NULL)
        return 0;

    if(pp == L->pHead)
        del_Head(L);
    else if(pp == L->pTail)
        del_Tail(L);
    else
        del_After(L, q);

    return 1;
}

/////////////////////////////////////
// Tach danh sach theo diem trung binh

void tach(LList L, LList *L1, LList *L2) {
    initList(L1);
    initList(L2);

    Node *pp = L.pHead;

    while(pp != NULL) {
        float dtb = (pp->infor.d1 +
                     pp->infor.d2 +
                     pp->infor.d3) / 3;

        if(dtb > 5)
            insert_Tail(L1, pp->infor);
        else
            insert_Tail(L2, pp->infor);

        pp = pp->next;
    }
}

/////////////////////////////////////
// Ghep hai danh sach

void ghep(LList L1, LList L2, LList *L) {
    initList(L);

    Node *p1 = L1.pHead;
    Node *p2 = L2.pHead;

    while(p1 != NULL && p2 != NULL) {
        insert_Tail(L, p1->infor);
        insert_Tail(L, p2->infor);

        p1 = p1->next;
        p2 = p2->next;
    }

    while(p1 != NULL) {
        insert_Tail(L, p1->infor);
        p1 = p1->next;
    }

    while(p2 != NULL) {
        insert_Tail(L, p2->infor);
        p2 = p2->next;
    }
}

/////////////////////////////////////
// Nhap thong tin sinh vien

void nhap(Data *x) {
    printf("Nhap ma sv: ");
    scanf("%d", &x->masv);

    if(x->masv > 0) {
        printf("Nhap ten sv: ");
        getchar();

        fgets(x->hoten, sizeof(x->hoten), stdin);

        x->hoten[strcspn(x->hoten, "\n")] = '\0';

        printf("Nhap diem mon 1: ");
        scanf("%f", &x->d1);

        printf("Nhap diem mon 2: ");
        scanf("%f", &x->d2);

        printf("Nhap diem mon 3: ");
        scanf("%f", &x->d3);
    }
}

/////////////////////////////////////
// In thong tin sinh vien

void in(Data x) {
    printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",
           x.hoten, x.masv, x.d1, x.d2, x.d3);
}

/////////////////////////////////////
// Duyet danh sach xuoi

void processListNext(LList L) {
    Node *pp = L.pHead;

    while(pp != NULL) {
        in(pp->infor);
        pp = pp->next;
    }
}

/////////////////////////////////////
// Duyet danh sach nguoc

void processListPrev(LList L) {
    Node *pp = L.pTail;

    while(pp != NULL) {
        in(pp->infor);
        pp = pp->prev;
    }
}

/////////////////////////////////////

int main() {
    LList L, L1, L2;
    int kt = 0;
    Data x;

    initList(&L);
    initList(&L1);
    initList(&L2);

    do {
        printf("\nCHUONG TRINH QUAN LY SINH VIEN");
        printf("\n1: Them nut vao dau danh sach");
        printf("\n2: Them nut vao cuoi danh sach");
        printf("\n3: Chen tang theo ma sinh vien");
        printf("\n4: Xoa nut dau");
        printf("\n5: Xoa nut cuoi");
        printf("\n6: Xoa nut theo ma sinh vien");
        printf("\n7: Tach danh sach theo diem trung binh > 5");
        printf("\n8: Gop hai danh sach");
        printf("\n9: Duyet danh sach nguoc");
        printf("\n10: Duyet danh sach xuoi");
        printf("\n0: Thoat");

        printf("\nMoi ban chon: ");

        int chon;
        scanf("%d", &chon);

        switch(chon) {

            case 1:
                nhap(&x);
                if(x.masv > 0)
                    insert_Head(&L, x);
                break;

            case 2:
                nhap(&x);
                if(x.masv > 0)
                    insert_Tail(&L, x);
                break;

            case 3:
                nhap(&x);
                if(x.masv > 0)
                    chen_tang(&L, x);
                break;

            case 4:
                if(L.spt > 0) {
                    del_Head(&L);
                    printf("Da xoa nut dau tien\n");
                }
                break;

            case 5:
                if(L.spt > 0) {
                    del_Tail(&L);
                    printf("Da xoa nut cuoi\n");
                }
                break;

            case 6:
                if(L.spt > 0) {
                    int temp;

                    printf("Nhap ma sinh vien muon xoa: ");
                    scanf("%d", &temp);

                    if(del_Masv(&L, temp))
                        printf("Da xoa nut theo ma sinh vien\n");
                    else
                        printf("Khong tim thay sinh vien\n");
                }
                break;

            case 7:
                tach(L, &L1, &L2);

                printf("\nDanh sach sinh vien co DTB > 5:\n");
                processListNext(L1);

                printf("\nDanh sach sinh vien co DTB <= 5:\n");
                processListNext(L2);
                break;

            case 8:
                ghep(L1, L2, &L);

                printf("Ghep danh sach thanh cong!\n");
                processListNext(L);
                break;

            case 9:
                printf("\nDanh sach duyet nguoc:\n");
                processListPrev(L);
                break;

            case 10:
                printf("\nDanh sach duyet xuoi:\n");
                processListNext(L);
                break;

            case 0:
                printf("Bye bye\n");
                kt = 1;
                break;

            default:
                printf("Lua chon khong hop le!\n");
        }

    } while(kt == 0);

    return 0;
}
