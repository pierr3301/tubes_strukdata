#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// maks peminjaman buku
const int MAX_PINJAM = 5;

// relasi: peminjam dengan buku
struct Pinjam{
    string idBuku;
    Pinjam* next;
};

//-------L1 Parent (Peminjam)-------
struct Peminjam {
    string idPeminjam;
    string nama;
    Pinjam* child;
    Peminjam* next;
};

//-------L2 Child (Buku)-------
struct Buku{
    string idBuku;
    string judul;
    int copy;
    Buku* next;
};

// Penjimana buku (Parent -> Child, stok berkurang)
void pinjamBuku(Peminjam* L1, Buku* L2, const string& idPeminjam, const string& idBuku);

// Sebaliknya, yang memijam suatu buku
void tampilPeminjamDariBuku(Peminjam* L1, Buku* L2, const string& idBuku);

#endif // MULTILIST_H_INCLUDED
