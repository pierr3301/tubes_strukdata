#include "multilist.h"

Buku* cariBuku(Buku* L2, const string& id) {
    Buku* b = L2;
    while (b != NULL && b->idBuku != id) b = b->next;
    return b;
}

Peminjam* cariPeminjam(Peminjam* L1, const string& id) {
    Peminjam* p = L1;
    while (p != NULL && p->idPeminjam != id) p = p->next;
    return p;
}

// hitung berapa peminjam yang sedang meminjam buku dengan id tertentu
static int hitungPeminjamBuku(Peminjam* L1, const string& idBuku) {
    int jumlah = 0;
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        for (Pinjam* c = p->child; c != NULL; c = c->next) {
            if (c->idBuku == idBuku) {
                jumlah++;
                break;
            }
        }
    }
    return jumlah;
}

// a. PENAMBAHAN BUKU
void tambahBuku(Buku*& L2, const string& id, const string& judul, int copy) {
    if (cariBuku(L2, id) != NULL) {
        cout << "ID buku sudah ada di L2!\n";
        return;
    }
    if (copy < 0) {
        cout << "Jumlah copy tidak boleh negatif!\n";
        return;
    }
    Buku* baru = new Buku;
    baru->idBuku = id;
    baru->judul = judul;
    baru->copy = copy;
    baru->next = NULL;

    if (L2 == NULL) {
        L2 = baru;
    } else {
        Buku* last = L2;
        while (last->next != NULL) last = last->next;
        last->next = baru;
    }
    cout << "Buku berhasil ditambahkan.\n";
}

// b. PENAMBAHAN PEMINJAM
void tambahPeminjam(Peminjam*& L1, const string& id, const string& nama) {
    if (cariPeminjam(L1, id) != NULL) {
        cout << "ID peminjam sudah ada di L1!\n";
        return;
    }
    Peminjam* baru = new Peminjam;
    baru->idPeminjam = id;
    baru->nama = nama;
    baru->child = NULL;
    baru->next = NULL;

    if (L1 == NULL) {
        L1 = baru;
    } else {
        Peminjam* last = L1;
        while (last->next != NULL) last = last->next;
        last->next = baru;
    }
    cout << "Peminjam berhasil ditambahkan.\n";
}

// c. PEMINJAMAN BUKU (RELASI)
void pinjamBuku(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku) {
    Peminjam* p = cariPeminjam(L1, idPeminjam);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }
    Buku* b = cariBuku(L2, idBuku);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    // syarat: maksimal 5 buku & judul tidak boleh sama
    int jumlah = 0;
    for (Pinjam* c = p->child; c != NULL; c = c->next) {
        jumlah++;
        Buku* pinjaman = cariBuku(L2, c->idBuku);
        if (pinjaman != NULL && pinjaman->judul == b->judul) {
            cout << "Gagal: " << p->nama << " sudah meminjam buku berjudul \""
                 << b->judul << "\"!\n";
            return;
        }
    }
    if (jumlah >= MAKS_PINJAM) {
        cout << "Gagal: " << p->nama << " sudah meminjam " << MAKS_PINJAM
             << " buku (maksimal)!\n";
        return;
    }
    // syarat: masih ada copy yang tersedia
    if (b->copy <= 0) {
        cout << "Stok copy buku habis!\n";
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
    cout << "Peminjaman berhasil. Sisa copy: " << b->copy << "\n";
}

// d. HAPUS BUKU TERTENTU
void hapusBuku(Peminjam* L1, Buku*& L2, const string& id) {
    Buku* b = cariBuku(L2, id);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }

    // bersihkan relasi: hapus node Pinjam yang menunjuk buku ini
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        Pinjam* prev = NULL;
        Pinjam* c = p->child;
        while (c != NULL) {
            if (c->idBuku == id) {
                Pinjam* hapus = c;
                if (prev == NULL) p->child = c->next;
                else prev->next = c->next;
                c = c->next;
                delete hapus;
            } else {
                prev = c;
                c = c->next;
            }
        }
    }

    if (L2 == b) {
        L2 = b->next;
    } else {
        Buku* q = L2;
        while (q->next != b) q = q->next;
        q->next = b->next;
    }
    delete b;
    cout << "Buku berhasil dihapus.\n";
}

// e. HAPUS PEMINJAM TERTENTU
void hapusPeminjam(Peminjam*& L1, Buku* L2, const string& id) {
    Peminjam* p = cariPeminjam(L1, id);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }

    // kembalikan copy buku & hapus seluruh child
    Pinjam* c = p->child;
    while (c != NULL) {
        Pinjam* hapus = c;
        Buku* b = cariBuku(L2, c->idBuku);
        if (b != NULL) b->copy++;
        c = c->next;
        delete hapus;
    }
    p->child = NULL;

    if (L1 == p) {
        L1 = p->next;
    } else {
        Peminjam* q = L1;
        while (q->next != p) q = q->next;
        q->next = p->next;
    }
    delete p;
    cout << "Peminjam berhasil dihapus.\n";
}

// f. TAMPIL SEMUA PEMINJAM BESERTA BUKU YANG DIPINJAMNYA
void tampilSemuaPeminjam(Peminjam* L1, Buku* L2) {
    if (L1 == NULL) {
        cout << "Data peminjam kosong.\n";
        return;
    }
    cout << "\n--- DATA PEMINJAM DAN BUKU YANG DIPINJAM ---\n";
    int no = 1;
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        cout << no++ << ". [" << p->idPeminjam << "] " << p->nama << "\n";
        if (p->child == NULL) {
            cout << "      (belum meminjam buku)\n";
            continue;
        }
        int k = 1;
        for (Pinjam* c = p->child; c != NULL; c = c->next) {
            Buku* b = cariBuku(L2, c->idBuku);
            cout << "      " << k++ << ") [" << c->idBuku << "] "
                 << (b != NULL ? b->judul : string("(data buku tidak ditemukan)")) << "\n";
        }
    }
}

// g. TAMPIL BUKU YANG DIPINJAM PEMINJAM TERTENTU
void tampilBukuPeminjam(Peminjam* L1, Buku* L2, const string& idPeminjam) {
    Peminjam* p = cariPeminjam(L1, idPeminjam);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }
    cout << "\n--- BUKU YANG DIPINJAM OLEH " << p->nama
         << " [" << p->idPeminjam << "] ---\n";
    if (p->child == NULL) {
        cout << "(belum meminjam buku)\n";
        return;
    }
    int k = 1;
    for (Pinjam* c = p->child; c != NULL; c = c->next) {
        Buku* b = cariBuku(L2, c->idBuku);
        cout << k++ << ". [" << c->idBuku << "] "
             << (b != NULL ? b->judul : string("(data buku tidak ditemukan)")) << "\n";
    }
}

// h. TAMPIL PEMINJAM YANG MEMINJAM BUKU TERTENTU
void tampilPeminjamBuku(Peminjam* L1, Buku* L2, const string& idBuku) {
    Buku* b = cariBuku(L2, idBuku);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    cout << "\n--- PEMINJAM BUKU [" << b->idBuku << "] " << b->judul << " ---\n";
    int k = 0;
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        for (Pinjam* c = p->child; c != NULL; c = c->next) {
            if (c->idBuku == idBuku) {
                cout << ++k << ". [" << p->idPeminjam << "] " << p->nama << "\n";
                break;
            }
        }
    }
    if (k == 0) cout << "(belum ada yang meminjam buku ini)\n";
}

// i. TAMPIL BUKU PALING FAVORIT DAN PALING TIDAK FAVORIT
// favorit = jumlah peminjam terbanyak, tidak favorit = jumlah peminjam tersedikit
void tampilBukuFavorit(Peminjam* L1, Buku* L2) {
    if (L2 == NULL) {
        cout << "Data buku kosong.\n";
        return;
    }

    int maxJ = -1, minJ = -1;
    for (Buku* b = L2; b != NULL; b = b->next) {
        int j = hitungPeminjamBuku(L1, b->idBuku);
        if (maxJ == -1 || j > maxJ) maxJ = j;
        if (minJ == -1 || j < minJ) minJ = j;
    }

    cout << "\n--- BUKU PALING FAVORIT (dipinjam " << maxJ << " peminjam) ---\n";
    for (Buku* b = L2; b != NULL; b = b->next) {
        if (hitungPeminjamBuku(L1, b->idBuku) == maxJ)
            cout << "- [" << b->idBuku << "] " << b->judul << "\n";
    }

    cout << "\n--- BUKU PALING TIDAK FAVORIT (dipinjam " << minJ << " peminjam) ---\n";
    for (Buku* b = L2; b != NULL; b = b->next) {
        if (hitungPeminjamBuku(L1, b->idBuku) == minJ)
            cout << "- [" << b->idBuku << "] " << b->judul << "\n";
    }

    if (maxJ == minJ)
        cout << "\n(Semua buku memiliki jumlah peminjam yang sama.)\n";
}

//  TAMPIL SEMUA BUKU
void tampilSemuaBuku(Buku* L2) {
    if (L2 == NULL) {
        cout << "Data buku kosong.\n";
        return;
    }
    cout << "\n--- DATA BUKU ---\n";
    int no = 1;
    for (Buku* b = L2; b != NULL; b = b->next) {
        cout << no++ << ". [" << b->idBuku << "] " << b->judul
             << " (sisa copy: " << b->copy << ")\n";
    }
}
