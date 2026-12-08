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

// a. PENAMBAHAN BUKU

void tambahBuku(Buku*& L2, const string& id, const string& judul, int copy) {
    if (cariBuku(L2, id) != NULL) {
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

// d. HAPUS BUKU TERTENTU

void hapusBuku(Buku*& L2, const string& id) {
    Buku* b = cariBuku(L2, id);
    if (b == NULL) {
        cout << "Buku tidak ditemukan!\n";
        return;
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

void hapusPeminjam(Peminjam*& L1, const string& id) {
    Peminjam* p = cariPeminjam(L1, id);
    if (p == NULL) {
        cout << "Peminjam tidak ditemukan!\n";
        return;
    }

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
