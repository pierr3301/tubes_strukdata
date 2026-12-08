#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Child: sub-list pinjaman milik peminjam (belum dipakai di versi ini)
struct Pinjam {
    string idBuku;
    Pinjam* next;
};

// Parent L1: daftar peminjam
struct Peminjam {
    string idPeminjam;
    string nama;
    Pinjam* child;
    Peminjam* next;
};

// L2: daftar koleksi buku
struct Buku {
    string idBuku;
    string judul;
    int copy;
    Buku* next;
};

Buku* cariBuku(Buku* L2, const string& id);
Peminjam* cariPeminjam(Peminjam* L1, const string& id);

// a. Penambahan buku ke L2
void tambahBuku(Buku*& L2, const string& id, const string& judul, int copy);

// b. Penambahan peminjam ke L1
void tambahPeminjam(Peminjam*& L1, const string& id, const string& nama);

// d. Hapus buku tertentu dari L2
void hapusBuku(Buku*& L2, const string& id);

// e. Hapus peminjam tertentu dari L1
void hapusPeminjam(Peminjam*& L1, const string& id);

#endif
