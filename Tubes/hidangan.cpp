#include "hidangan.h"
#include <iostream>

using namespace std;

// ==========================================
// INISIALISASI & UTILITAS
// ==========================================

void createList(ListMLL &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyParent(ListMLL L) {
    return L.first == nullptr;
}

bool isEmptyChild(ElmParent* P) {
    return (P == nullptr || P->firstChild == nullptr);
}

int countChild(ElmParent* P) {
    if (P == nullptr) return 0;
    int jumlah = 0;
    ElmChild* curr = P->firstChild;
    while (curr != nullptr) {
        jumlah++;
        curr = curr->next;
    }
    return jumlah;
}

void clearChildrenOfParent(ElmParent* P) {
    if (P == nullptr) return;
    ElmChild* curr = P->firstChild;
    while (curr != nullptr) {
        ElmChild* temp = curr;
        curr = curr->next;
        delete temp;
    }
    P->firstChild = nullptr;
    P->lastChild = nullptr;
}

// ==========================================
// PENGELOLAAN PARENT LIST
// ==========================================

ElmParent* createParent(string kode, string nama, string ket) {
    ElmParent* P = new ElmParent;
    P->info.kodeJenis = kode;
    P->info.namaJenis = nama;
    P->info.keterangan = ket;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstChild = nullptr;
    P->lastChild = nullptr;
    return P;
}

void insertParent(ListMLL &L, ElmParent* P) {
    if (P == nullptr) return;

    if (isEmptyParent(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

ElmParent* findParent(ListMLL L, string kunci) {
    ElmParent* curr = L.first;
    while (curr != nullptr) {
        if (curr->info.kodeJenis == kunci || curr->info.namaJenis == kunci) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteParent(ListMLL &L, string kunci) {
    if (isEmptyParent(L)) {
        cout << "[Info] List jenis hidangan kosong.\n";
        return false;
    }

    ElmParent* target = findParent(L, kunci);
    if (target == nullptr) {
        cout << "[Info] Jenis hidangan '" << kunci << "' tidak ditemukan.\n";
        return false;
    }

    clearChildrenOfParent(target);

    if (L.first == target && L.last == target) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (target == L.first) {
        L.first = target->next;
        L.first->prev = nullptr;
    } else if (target == L.last) {
        L.last = target->prev;
        L.last->next = nullptr;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    return true;
}

void printParent(ListMLL L) {
    if (isEmptyParent(L)) {
        cout << "[Info] Belum ada data jenis hidangan (Parent kosong).\n";
        return;
    }

    cout << "\n=== DAFTAR JENIS HIDANGAN (PARENT LIST) ===\n";
    ElmParent* curr = L.first;
    int no = 1;
    while (curr != nullptr) {
        cout << no++ << ". [" << curr->info.kodeJenis << "] " << curr->info.namaJenis
             << " - " << curr->info.keterangan << "\n";
        curr = curr->next;
    }
}

// Mengurutkan jenis hidangan (Parent) A-Z berdasarkan namaJenis
void sortParentByNama(ListMLL &L) {
    if (isEmptyParent(L) || L.first->next == nullptr) {
        return;
    }

    bool tukar;
    do {
        tukar = false;
        ElmParent* curr = L.first;
        while (curr->next != nullptr) {
            if (curr->info.namaJenis > curr->next->info.namaJenis) {
                KategoriMenu tempInfo = curr->info;
                curr->info = curr->next->info;
                curr->next->info = tempInfo;

                ElmChild* tempFirst = curr->firstChild;
                ElmChild* tempLast = curr->lastChild;
                curr->firstChild = curr->next->firstChild;
                curr->lastChild = curr->next->lastChild;
                curr->next->firstChild = tempFirst;
                curr->next->lastChild = tempLast;

                tukar = true;
            }
            curr = curr->next;
        }
    } while (tukar);
}

// ==========================================
// PENGELOLAAN CHILD LIST
// ==========================================

ElmChild* createChild(string kode, string nama, int harga, bool tersedia) {
    ElmChild* C = new ElmChild;
    C->info.kodeMenu = kode;
    C->info.namaMenu = nama;
    C->info.harga = harga;
    C->info.tersedia = tersedia;
    C->next = nullptr;
    C->prev = nullptr;
    return C;
}

bool insertChild(ElmParent* P, ElmChild* C) {
    if (P == nullptr || C == nullptr) {
        return false;
    }

    C->next = nullptr;
    C->prev = nullptr;

    if (P->firstChild == nullptr) {
        P->firstChild = C;
        P->lastChild = C;
    } else {
        C->prev = P->lastChild;
        P->lastChild->next = C;
        P->lastChild = C;
    }
    return true;
}

ElmChild* findChild(ElmParent* P, string kunci) {
    if (P == nullptr || P->firstChild == nullptr) {
        return nullptr;
    }

    ElmChild* curr = P->firstChild;
    while (curr != nullptr) {
        if (curr->info.kodeMenu == kunci || curr->info.namaMenu == kunci) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteChild(ElmParent* P, string kunci) {
    if (P == nullptr) {
        cout << "[Info] Parent tidak valid.\n";
        return false;
    }
    if (isEmptyChild(P)) {
        cout << "[Info] Jenis hidangan '" << P->info.namaJenis << "' belum memiliki menu child.\n";
        return false;
    }

    ElmChild* target = findChild(P, kunci);
    if (target == nullptr) {
        cout << "[Info] Menu '" << kunci << "' tidak ditemukan pada '" << P->info.namaJenis << "'.\n";
        return false;
    }

    if (P->firstChild == target && P->lastChild == target) {
        P->firstChild = nullptr;
        P->lastChild = nullptr;
    } else if (target == P->firstChild) {
        P->firstChild = target->next;
        P->firstChild->prev = nullptr;
    } else if (target == P->lastChild) {
        P->lastChild = target->prev;
        P->lastChild->next = nullptr;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    return true;
}

void printChild(ElmParent* P) {
    if (P == nullptr) {
        cout << "[Info] Jenis hidangan tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Menu pada Jenis: " << P->info.namaJenis << " (" << P->info.kodeJenis << ") ---\n";
    if (isEmptyChild(P)) {
        cout << "  (Belum ada item makanan pada jenis hidangan ini)\n";
        return;
    }

    ElmChild* curr = P->firstChild;
    int idx = 1;
    while (curr != nullptr) {
        string status;
        if (curr->info.tersedia) {
            status = "Tersedia";
        } else {
            status = "Habis";
        }

        cout << "  " << idx++ << ". [" << curr->info.kodeMenu << "] " << curr->info.namaMenu
             << " | Rp" << curr->info.harga
             << " | Status: " << status << "\n";
        curr = curr->next;
    }
}

// Mengurutkan daftar menu (Child) pada parent tertentu A-Z berdasarkan namaMenu
void sortChildByNama(ElmParent* P) {
    if (isEmptyChild(P) || P->firstChild->next == nullptr) {
        return;
    }

    bool tukar;
    do {
        tukar = false;
        ElmChild* curr = P->firstChild;
        while (curr->next != nullptr) {
            if (curr->info.namaMenu > curr->next->info.namaMenu) {
                MenuItem tempInfo = curr->info;
                curr->info = curr->next->info;
                curr->next->info = tempInfo;
                tukar = true;
            }
            curr = curr->next;
        }
    } while (tukar);
}

// ==========================================
// TRAVERSAL & FUNGSI TAMBAHAN
// ==========================================

void printAll(ListMLL L) {
    cout << "\n======================================================\n";
    cout << "           REKAPITULASI SELURUH MENU (MLL)            \n";
    cout << "======================================================\n";

    if (isEmptyParent(L)) {
        cout << "Data Multi Linked List kosong.\n";
        return;
    }

    ElmParent* pCurr = L.first;
    int pNo = 1;
    while (pCurr != nullptr) {
        int jmlChild = countChild(pCurr);
        cout << "\n[PARENT #" << pNo++ << "] " << pCurr->info.namaJenis
             << " (Kode: " << pCurr->info.kodeJenis << ") - Total Menu: " << jmlChild << "\n";
        cout << "Keterangan : " << pCurr->info.keterangan << "\n";

        if (isEmptyChild(pCurr)) {
            cout << "  -> Child: [Belum memiliki menu makanan]\n";
        } else {
            ElmChild* cCurr = pCurr->firstChild;
            int cNo = 1;
            while (cCurr != nullptr) {
                string status;
                if (cCurr->info.tersedia) {
                    status = "Tersedia";
                } else {
                    status = "Habis";
                }

                cout << "  -> Child " << cNo++ << ": [" << cCurr->info.kodeMenu << "] "
                     << cCurr->info.namaMenu << " - Rp" << cCurr->info.harga
                     << " (" << status << ")\n";
                cCurr = cCurr->next;
            }
        }
        pCurr = pCurr->next;
    }
    cout << "\n======================================================\n";
}

bool updateHargaChild(ElmParent* P, string kunci, int hargaBaru) {
    ElmChild* target = findChild(P, kunci);
    if (target == nullptr) {
        return false;
    }
    target->info.harga = hargaBaru;
    return true;
}

int totalNilaiMenu(ListMLL L) {
    int total = 0;
    ElmParent* pCurr = L.first;
    while (pCurr != nullptr) {
        ElmChild* cCurr = pCurr->firstChild;
        while (cCurr != nullptr) {
            total += cCurr->info.harga;
            cCurr = cCurr->next;
        }
        pCurr = pCurr->next;
    }
    return total;
}
