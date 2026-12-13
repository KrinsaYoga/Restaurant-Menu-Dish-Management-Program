#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED
#include <string>


using namespace std;

struct MenuItem {
    string kodeMenu;
    string namaMenu;
    int harga;
    bool tersedia;
};

struct ElmChild {
    MenuItem info;
    ElmChild* next;
    ElmChild* prev;
};

struct KategoriMenu {
    string kodeJenis;
    string namaJenis;
    string keterangan;
};

struct ElmParent {
    KategoriMenu info;
    ElmParent* next;
    ElmParent* prev;
    ElmChild* firstChild;
    ElmChild* lastChild;
};

struct ListMLL {
    ElmParent* first;
    ElmParent* last;
};

// ==========================================
// INISIALISASI & UTILITAS
// ==========================================

void createList(ListMLL &L);
bool isEmptyParent(ListMLL L);
bool isEmptyChild(ElmParent* P);
int countChild(ElmParent* P);
void clearChildrenOfParent(ElmParent* P);

// ==========================================
// PENGELOLAAN PARENT LIST
// ==========================================

ElmParent* createParent(string kode, string nama, string ket);
void insertParent(ListMLL &L, ElmParent* P);
ElmParent* findParent(ListMLL L, string kunci);
bool deleteParent(ListMLL &L, string kunci);
void printParent(ListMLL L);
void sortParentByNama(ListMLL &L);

// ==========================================
// PENGELOLAAN CHILD LIST
// ==========================================

ElmChild* createChild(string kode, string nama, int harga, bool tersedia);
bool insertChild(ElmParent* P, ElmChild* C);
ElmChild* findChild(ElmParent* P, string kunci);
bool deleteChild(ElmParent* P, string kunci);
void printChild(ElmParent* P);
void sortChildByNama(ElmParent* P);

// ==========================================
// TRAVERSAL & FUNGSI TAMBAHAN
// ==========================================

void printAll(ListMLL L);
bool updateHargaChild(ElmParent* P, string kunci, int hargaBaru);
int totalNilaiMenu(ListMLL L);

#endif // MENU_H_INCLUDED
