#include "multilist.h"

int main() {
    Peminjam* L1 = NULL;
    Buku* L2 = NULL;

    int pilih;
    string id, nama, judul, idBuku;
    int copy;

    do {
        cout << "\n===== PERPUSTAKAAN (MULTI LINKED LIST MODEL 1) =====\n";
        cout << "1. Penambahan Buku\n";
        cout << "2. Penambahan Peminjam\n";
        cout << "3. Peminjaman Buku\n";
        cout << "4. Hapus Data Buku Tertentu\n";
        cout << "5. Hapus Data Peminjam Tertentu\n";
        cout << "6. Tampilkan Data Buku (L2)\n";
        cout << "7. Tampilkan Data Peminjam (L1)\n";
        cout << "0. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
        case 1:
            cout << "ID Buku    : "; cin >> id;
            cout << "Judul Buku : "; getline(cin >> ws, judul);
            cout << "Jumlah Copy: "; cin >> copy;
            tambahBuku_108092500048(L2, id, judul, copy);
            break;
        case 2:
            cout << "ID Peminjam  : "; cin >> id;
            cout << "Nama Peminjam: "; getline(cin >> ws, nama);
            tambahPeminjam_108092500048(L1, id, nama);
            break;
        case 3:
            cout << "ID Peminjam: "; cin >> id;
            cout << "ID Buku    : "; cin >> idBuku;
            pinjamBuku_108092500048(L1, L2, id, idBuku);
            break;
        case 4:
            cout << "ID Buku yang dihapus: "; cin >> id;
            hapusBuku_108092500048(L1, L2, id);
            break;
        case 5:
            cout << "ID Peminjam yang dihapus: "; cin >> id;
            hapusPeminjam_108092500048(L1, L2, id);
            break;
        case 6:
            tampilBuku_108092500048(L2);
            break;
        case 7:
            tampilPeminjam_108092500048(L1, L2);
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
