#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ===================== STRUKTUR DATA =====================

// Child: relasi peminjaman (sub-list milik peminjam)
struct Pinjam {
    string idBuku;
    Pinjam* next;
};

// Parent L1: daftar peminjam
struct Peminjam {
    string idPeminjam;
    string nama;
    Pinjam* child;      // sub-list buku yang dipinjam
    Peminjam* next;
};

// L2: daftar koleksi buku
struct Buku {
    string idBuku;
    string judul;
    int copy;           // jumlah salinan tersedia
    Buku* next;
};

// ===================== PENCARIAN =====================
Buku* cariBuku_108092500048(Buku* L2, const string& id);
Peminjam* cariPeminjam_108092500048(Peminjam* L1, const string& id);
Pinjam* cariPinjam_108092500048(Peminjam* p, const string& idBuku);

// ===================== OPERASI =====================
// a. Penambahan buku ke L2
void tambahBuku_108092500048(Buku*& L2, const string& id, const string& judul, int copy);

// b. Penambahan peminjam ke L1
void tambahPeminjam_108092500048(Peminjam*& L1, const string& id, const string& nama);

// c. Peminjaman buku (relasi L1 -> L2, stok copy berkurang)
void pinjamBuku_108092500048(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku);

// d. Hapus buku tertentu dari L2 + putus semua relasi peminjaman
void hapusBuku_108092500048(Peminjam* L1, Buku*& L2, const string& id);

// e. Hapus peminjam tertentu dari L1 + sub-list, stok copy dikembalikan
void hapusPeminjam_108092500048(Peminjam*& L1, Buku* L2, const string& id);

// ===================== TAMPILAN =====================
void tampilBuku_108092500048(Buku* L2);
void tampilPeminjam_108092500048(Peminjam* L1, Buku* L2);

#endif // MULTILIST_H_INCLUDED
