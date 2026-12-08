#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// maksimal buku yang boleh dipinjam satu peminjam
const int MAKS_PINJAM = 5;

// Child: sub-list pinjaman milik peminjam (relasi Peminjam -> Buku)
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

// c. Peminjaman buku (relasi, stok copy berkurang)
void pinjamBuku(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku);

// d. Hapus buku tertentu dari L2 (relasi di L1 ikut dibersihkan)
void hapusBuku(Peminjam* L1, Buku*& L2, const string& id);

// e. Hapus peminjam tertentu dari L1 (copy buku dikembalikan ke L2)
void hapusPeminjam(Peminjam*& L1, Buku* L2, const string& id);

// f. Tampilkan seluruh peminjam beserta buku yang dipinjamnya
void tampilSemuaPeminjam(Peminjam* L1, Buku* L2);

// g. Tampilkan buku yang dipinjam oleh peminjam tertentu
void tampilBukuPeminjam(Peminjam* L1, Buku* L2, const string& idPeminjam);

// h. Tampilkan peminjam yang meminjam buku tertentu
void tampilPeminjamBuku(Peminjam* L1, Buku* L2, const string& idBuku);

// i. Tampilkan buku paling favorit dan paling tidak favorit
void tampilBukuFavorit(Peminjam* L1, Buku* L2);

// bantuan: tampilkan seluruh koleksi buku
void tampilSemuaBuku(Buku* L2);

#endif // MULTILIST_H_INCLUDED
