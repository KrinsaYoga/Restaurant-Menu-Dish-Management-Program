#include "hidangan.h"
#include <iostream>
#include <string>

using namespace std;

void isiDataDummy(ListMLL &L) {
    insertParent(L, createParent("J01", "Appetizer", "Hidangan pembuka sebelum menu utama"));
    insertParent(L, createParent("J02", "Hidangan Utama", "Menu utama mengenyangkan"));
    insertParent(L, createParent("J03", "Dessert", "Hidangan penutup bercita rasa manis"));
    insertParent(L, createParent("J04", "Minuman", "Aneka minuman dingin dan hangat"));
    insertParent(L, createParent("J05", "Snack", "Camilan ringan pendamping waktu santai"));

    ElmParent* pApp = findParent(L, "J01");
    ElmParent* pMain = findParent(L, "J02");
    ElmParent* pDes = findParent(L, "J03");
    ElmParent* pDrink = findParent(L, "J04");
    ElmParent* pSnack = findParent(L, "J05");

    insertChild(pApp, createChild("M01", "Zuppa Soup", 28000, true));
    insertChild(pApp, createChild("M02", "Bruschetta", 24000, true));
    insertChild(pMain, createChild("M03", "Nasi Goreng Iga Sapi", 48000, true));
    insertChild(pMain, createChild("M04", "Grilled Chicken Steak", 55000, false));
    insertChild(pDes, createChild("M05", "Tiramisu Classic", 32000, true));
    insertChild(pDrink, createChild("M06", "Es Kopi Susu Gula Aren", 22000, true));
    insertChild(pSnack, createChild("M07", "Kentang Goreng Keju", 18000, true));
}

int main() {
    ListMLL menuList;
    createList(menuList);
    isiDataDummy(menuList);

    int pilihan;
    do {
        cout << "\n=== SISTEM MANAJEMEN MENU MAKANAN (MULTI LINKED LIST) ===\n";
        cout << "1. Tambah Jenis Hidangan (Parent)\n";
        cout << "2. Tampilkan Jenis Hidangan (Parent)\n";
        cout << "3. Cari Jenis Hidangan (Parent)\n";
        cout << "4. Hapus Jenis Hidangan (Parent)\n";
        cout << "5. Tambah Item Makanan (Child)\n";
        cout << "6. Tampilkan Menu per Jenis Hidangan (Child)\n";
        cout << "7. Cari Item Makanan (Child)\n";
        cout << "8. Hapus Item Makanan (Child)\n";
        cout << "9. Tampilkan Seluruh Data MLL (printAll)\n";
        cout << "10. Ubah Harga Item Makanan\n";
        cout << "11. Lihat Total Nilai Seluruh Menu\n";
        cout << "12. Urutkan Jenis Hidangan (Parent) A-Z\n";
        cout << "13. Urutkan Menu Makanan (Child) A-Z per Jenis\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string kode, nama, ket;
            cout << "Kode Jenis: "; getline(cin, kode);
            cout << "Nama Jenis: "; getline(cin, nama);
            cout << "Keterangan: "; getline(cin, ket);
            insertParent(menuList, createParent(kode, nama, ket));
            cout << "[Sukses] Jenis hidangan ditambahkan.\n";
        } else if (pilihan == 2) {
            printParent(menuList);
        } else if (pilihan == 3) {
            string kunci;
            cout << "Masukkan Kode/Nama Jenis Hidangan: "; getline(cin, kunci);
            ElmParent* p = findParent(menuList, kunci);
            if (p) {
                cout << "Ditemukan: [" << p->info.kodeJenis << "] " << p->info.namaJenis
                     << " - " << p->info.keterangan << " (Jumlah Child: " << countChild(p) << ")\n";
            } else {
                cout << "[Info] Tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            string kunci;
            cout << "Masukkan Kode/Nama Jenis Hidangan yang dihapus: "; getline(cin, kunci);
            if (deleteParent(menuList, kunci)) {
                cout << "[Sukses] Jenis hidangan berhasil dihapus.\n";
            }
        } else if (pilihan == 5) {
            string kunciParent, kode, nama;
            int harga, statusInt;
            cout << "Masukkan Kode/Nama Jenis Hidangan tujuan: "; getline(cin, kunciParent);
            ElmParent* p = findParent(menuList, kunciParent);
            if (!p) {
                cout << "[Info] Jenis hidangan tidak ditemukan.\n";
            } else {
                cout << "Kode Menu: "; getline(cin, kode);
                cout << "Nama Makanan: "; getline(cin, nama);
                cout << "Harga (Rp): "; cin >> harga;
                cout << "Status (1 = Tersedia, 0 = Habis): "; cin >> statusInt;
                cin.ignore();
                insertChild(p, createChild(kode, nama, harga, statusInt == 1));
                cout << "[Sukses] Menu ditambahkan ke '" << p->info.namaJenis << "'.\n";
            }
        } else if (pilihan == 6) {
            string kunciParent;
            cout << "Masukkan Kode/Nama Jenis Hidangan: "; getline(cin, kunciParent);
            printChild(findParent(menuList, kunciParent));
        } else if (pilihan == 7) {
            string kunciParent, kunciChild;
            cout << "Masukkan Kode/Nama Jenis Hidangan: "; getline(cin, kunciParent);
            ElmParent* p = findParent(menuList, kunciParent);
            if (!p) {
                cout << "[Info] Jenis hidangan tidak ditemukan.\n";
            } else {
                cout << "Masukkan Kode/Nama Makanan: "; getline(cin, kunciChild);
                ElmChild* c = findChild(p, kunciChild);
                if (c) {
                    cout << "Ditemukan: [" << c->info.kodeMenu << "] " << c->info.namaMenu
                         << " | Rp" << c->info.harga
                         << " | " << (c->info.tersedia ? "Tersedia" : "Habis") << "\n";
                } else {
                    cout << "[Info] Makanan tidak ditemukan pada jenis tersebut.\n";
                }
            }
        } else if (pilihan == 8) {
            string kunciParent, kunciChild;
            cout << "Masukkan Kode/Nama Jenis Hidangan: "; getline(cin, kunciParent);
            ElmParent* p = findParent(menuList, kunciParent);
            if (!p) {
                cout << "[Info] Jenis hidangan tidak ditemukan.\n";
            } else {
                cout << "Masukkan Kode/Nama Makanan yang dihapus: "; getline(cin, kunciChild);
                if (deleteChild(p, kunciChild)) {
                    cout << "[Sukses] Makanan dihapus.\n";
                }
            }
        } else if (pilihan == 9) {
            printAll(menuList);
        } else if (pilihan == 10) {
            string kunciParent, kunciChild;
            int hargaBaru;
            cout << "Masukkan Kode/Nama Jenis Hidangan: "; getline(cin, kunciParent);
            ElmParent* p = findParent(menuList, kunciParent);
            if (!p) {
                cout << "[Info] Jenis hidangan tidak ditemukan.\n";
            } else {
                cout << "Masukkan Kode/Nama Makanan: "; getline(cin, kunciChild);
                cout << "Harga baru (Rp): "; cin >> hargaBaru;
                cin.ignore();
                if (updateHargaChild(p, kunciChild, hargaBaru)) {
                    cout << "[Sukses] Harga menu diperbarui.\n";
                } else {
                    cout << "[Info] Makanan tidak ditemukan.\n";
                }
            }
        } else if (pilihan == 11) {
            cout << "Total nilai seluruh menu di MLL: Rp" << totalNilaiMenu(menuList) << "\n";
        } else if (pilihan == 12) {
            sortParentByNama(menuList);
            cout << "[Sukses] Jenis hidangan berhasil diurutkan A-Z.\n";
            printParent(menuList);
        } else if (pilihan == 13) {
            string kunciParent;
            cout << "Masukkan Kode/Nama Jenis Hidangan yang menunya ingin diurutkan: ";
            getline(cin, kunciParent);
            ElmParent* p = findParent(menuList, kunciParent);
            if (!p) {
                cout << "[Info] Jenis hidangan tidak ditemukan.\n";
            } else {
                sortChildByNama(p);
                cout << "[Sukses] Menu pada '" << p->info.namaJenis << "' berhasil diurutkan A-Z.\n";
                printChild(p);
            }
        }
    } while (pilihan != 0);

    while (!isEmptyParent(menuList)) {
        deleteParent(menuList, menuList.first->info.kodeJenis);
    }

    return 0;
}
