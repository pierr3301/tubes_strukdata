#include "multilist.h"

int main() {
    Peminjam* L1 = NULL;
    Buku* L2 = NULL;

    int pilih;
    string id, nama, judul;
    int copy;

    do {
        cout << "\n===== PERPUSTAKAAN (MULTI LINKED LIST MODEL 1) =====\n";
        cout << "1. Penambahan Buku\n";
        cout << "2. Penambahan Peminjam\n";
        cout << "3. Hapus Data Buku Tertentu\n";
        cout << "4. Hapus Data Peminjam Tertentu\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
        case 1:
            cout << "ID Buku    : "; cin >> id;
            cout << "Judul Buku : "; getline(cin >> ws, judul);
            cout << "Jumlah Copy: "; cin >> copy;
            tambahBuku(L2, id, judul, copy);
            break;
        case 2:
            cout << "ID Peminjam  : "; cin >> id;
            cout << "Nama Peminjam: "; getline(cin >> ws, nama);
            tambahPeminjam(L1, id, nama);
            break;
        case 3:
            cout << "ID Buku yang dihapus: "; cin >> id;
            hapusBuku(L2, id);
            break;
        case 4:
            cout << "ID Peminjam yang dihapus: "; cin >> id;
            hapusPeminjam(L1, id);
            break;
        case 0:
            cout << "Program selesai.\n";
            break;
        default:
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 0);

    return 0;
}
