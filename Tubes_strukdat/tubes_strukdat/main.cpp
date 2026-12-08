#include "multilist.h"

int main() {
    Peminjam* L1 = NULL;
    Buku* L2 = NULL;

    int pilih;
    string id, idBuku, nama, judul;
    int copy;

    do {
        cout << "\n===== PERPUSTAKAAN (MULTI LINKED LIST MODEL 1) =====\n";
        cout << " 1. Penambahan Buku\n";
        cout << " 2. Penambahan Peminjam\n";
        cout << " 3. Peminjaman Buku\n";
        cout << " 4. Hapus Data Buku Tertentu\n";
        cout << " 5. Hapus Data Peminjam Tertentu\n";
        cout << " 6. Tampilkan Seluruh Peminjam beserta Buku yang Dipinjam\n";
        cout << " 7. Tampilkan Buku yang Dipinjam Peminjam Tertentu\n";
        cout << " 8. Tampilkan Peminjam yang Meminjam Buku Tertentu\n";
        cout << " 9. Tampilkan Buku Paling Favorit dan Tidak Favorit\n";
        cout << "10. Tampilkan Seluruh Data Buku\n";
        cout << " 0. Keluar\n";
        cout << "Pilih: ";
        if (!(cin >> pilih)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilih = -1;
        }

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
            cout << "ID Peminjam: "; cin >> id;
            cout << "ID Buku    : "; cin >> idBuku;
            pinjamBuku(L1, L2, id, idBuku);
            break;
        case 4:
            cout << "ID Buku yang dihapus: "; cin >> id;
            hapusBuku(L1, L2, id);
            break;
        case 5:
            cout << "ID Peminjam yang dihapus: "; cin >> id;
            hapusPeminjam(L1, L2, id);
            break;
        case 6:
            tampilSemuaPeminjam(L1, L2);
            break;
        case 7:
            cout << "ID Peminjam: "; cin >> id;
            tampilBukuPeminjam(L1, L2, id);
            break;
        case 8:
            cout << "ID Buku: "; cin >> idBuku;
            tampilPeminjamBuku(L1, L2, idBuku);
            break;
        case 9:
            tampilBukuFavorit(L1, L2);
            break;
        case 10:
            tampilSemuaBuku(L2);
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
