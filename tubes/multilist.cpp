#include "multilist.h"

// ===================== PENCARIAN =====================

Buku* cariBuku_108092500048(Buku* L2, const string& id) {
    Buku* b = L2;
    while (b != NULL && b->idBuku != id) b = b->next;
    return b;
}

Peminjam* cariPeminjam_108092500048(Peminjam* L1, const string& id) {
    Peminjam* p = L1;
    while (p != NULL && p->idPeminjam != id) p = p->next;
    return p;
}

Pinjam* cariPinjam_108092500048(Peminjam* p, const string& idBuku) {
    Pinjam* c = p->child;
    while (c != NULL && c->idBuku != idBuku) c = c->next;
    return c;
}

// ===================== a. PENAMBAHAN BUKU =====================

void tambahBuku_108092500048(Buku*& L2, const string& id, const string& judul, int copy) {
    if (cariBuku_108092500048(L2, id) != NULL) {
        cout << "ID buku sudah ada di L2!\n";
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

// ===================== b. PENAMBAHAN PEMINJAM =====================

void tambahPeminjam_108092500048(Peminjam*& L1, const string& id, const string& nama) {
    if (cariPeminjam_108092500048(L1, id) != NULL) {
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

// ===================== c. PEMINJAMAN BUKU =====================

void pinjamBuku_108092500048(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku) {
    Peminjam* p = cariPeminjam_108092500048(L1, idPeminjam);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }
    Buku* b = cariBuku_108092500048(L2, idBuku);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }
    if (b->copy <= 0) {
        cout << "Stok copy buku habis!\n";
        return;
    }
    if (cariPinjam_108092500048(p, idBuku) != NULL) {
        cout << "Peminjam ini sudah meminjam buku tersebut!\n";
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

// ===================== d. HAPUS BUKU TERTENTU =====================

void hapusBuku_108092500048(Peminjam* L1, Buku*& L2, const string& id) {
    Buku* b = cariBuku_108092500048(L2, id);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
    }

    // 1. putus relasi di semua peminjam
    int putus = 0;
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        Pinjam* prev = NULL;
        Pinjam* c = p->child;
        while (c != NULL) {
            if (c->idBuku == id) {
                Pinjam* del = c;
                if (prev == NULL) p->child = c->next;
                else prev->next = c->next;
                c = c->next;
                delete del;
                putus++;
            } else {
                prev = c;
                c = c->next;
            }
        }
    }

    // 2. hapus node buku dari L2
    if (L2 == b) {
        L2 = b->next;
    } else {
        Buku* q = L2;
        while (q->next != b) q = q->next;
        q->next = b->next;
    }
    delete b;

    cout << "Buku dihapus. Relasi peminjaman yang diputus: " << putus << "\n";
}

// ===================== e. HAPUS PEMINJAM TERTENTU =====================

void hapusPeminjam_108092500048(Peminjam*& L1, Buku* L2, const string& id) {
    Peminjam* p = cariPeminjam_108092500048(L1, id);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }

    // 1. hapus sub-list sambil mengembalikan stok
    Pinjam* c = p->child;
    while (c != NULL) {
        Buku* b = cariBuku_108092500048(L2, c->idBuku);
        if (b != NULL) b->copy++;
        Pinjam* del = c;
        c = c->next;
        delete del;
    }
    p->child = NULL;

    // 2. hapus node peminjam dari L1
    if (L1 == p) {
        L1 = p->next;
    } else {
        Peminjam* q = L1;
        while (q->next != p) q = q->next;
        q->next = p->next;
    }
    delete p;

    cout << "Peminjam dan seluruh sub-list pinjamannya dihapus, stok dikembalikan.\n";
}

// ===================== TAMPILAN =====================

void tampilBuku_108092500048(Buku* L2) {
    cout << "\n=== DAFTAR BUKU (L2) ===\n";
    if (L2 == NULL) {
        cout << "(kosong)\n";
        return;
    }
    for (Buku* b = L2; b != NULL; b = b->next) {
        cout << "[" << b->idBuku << "] " << b->judul
             << " | copy tersedia: " << b->copy << "\n";
    }
}

void tampilPeminjam_108092500048(Peminjam* L1, Buku* L2) {
    cout << "\n=== DAFTAR PEMINJAM (L1) ===\n";
    if (L1 == NULL) {
        cout << "(kosong)\n";
        return;
    }
    for (Peminjam* p = L1; p != NULL; p = p->next) {
        cout << "[" << p->idPeminjam << "] " << p->nama << "\n";
        if (p->child == NULL) {
            cout << "    (tidak meminjam buku)\n";
        }
        for (Pinjam* c = p->child; c != NULL; c = c->next) {
            Buku* b = cariBuku_108092500048(L2, c->idBuku);
            cout << "    -> " << c->idBuku;
            if (b != NULL) cout << " (" << b->judul << ")";
            cout << "\n";
        }
    }
}
