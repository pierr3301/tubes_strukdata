#include "multilist.h"

// c. Peminjaman Buku (Relasi)
void pinjamBuku(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku) {
    Peminjam* p = cariPeminjam(L1, idPeminjam);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan" << endl;
        return;
    }
    Buku* b = cariBuku(L2, idBuku);
    if (b == NULL) {
        cout << "Buku tidak ditemukan" << endl;
        return;
    }
    // syarat, maks 5 buku & judul ga boleh sama
    int jumlah = 0;
    for (Pinjam* c = p->child; c != NULL; c = c->next) {
        jumlah++;
        Buku* pinjaman = cariBuku(L2, c->idBuku);
        if (pinjaman != NULL && pinjaman->judul == b->judul) {
            cout << "Gagal: " << p->nama << " sudah meminjam buku berjudul \""
                 << b->judul << "\"!" << endl;
            return;
        }
    }
    if (jumlah >= MAKS_PINJAM) {
        cout << "Gagal: " << p->nama << " sudah meminjam " << MAKS_PINJAM
             << " buku (maksimal)!" << endl;
        return;
    }
    // syarat, jika masih ada copy yang tersedia
    if (b->copy <= 0) {
        cout << "Stok copy buku habis" << endl;
        return;
    }

    Pinjam* baru = new Pinjam;
    baru->idBuku = idBuku;
    baru->next = NULL;

    if (p->child == NULL) {
        p->child = baru;
    } else {
        Pinjam* last = p->child;
        while (last->next != NULL) last = last->next;
        last->next = baru;
    }
    b->copy--;
    cout << "Peminjaman berhasil. Sisa copy: " << b->copy << endl;
}

// sebaliknya, menampilkan peminjam dari suatu buku
void tampilPeminjamDariBuku(Peminjam* L1, Buku* L2, const string& idBuku) {
    Buku* b = cariBuku(L2, idBuku);
    if (b == NULL) {
        cout << "Buku tidak ditemukan" << endl;
        return;
    }
    cout << "Peminjam buku [" << b->idBuku << "] " << b->judul << ":" << endl;
    bool ada = false;
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        if (cariPinjam(p, idBuku) != NULL) {
            cout << "    - [" << p->idPeminjam << "] " << p->nama << endl;
            ada = true;
        }
    }
    if (!ada) cout << "    (belum ada yang meminjam)" << endl;
}
