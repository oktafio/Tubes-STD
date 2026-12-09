#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elmPengguna *adrPengguna;
typedef struct elmBuku *adrBuku;
typedef struct elmRelasi *adrRelasi;

struct infoPengguna {
    int idUser;
    string username;
    string nama;
    string tanggalBergabung;
    string email;
};

struct infoBuku {
    int idBuku;
    string judul;
    string penulis;
    string isbn;
    string genre;
    string penerbit;
    int jumlahHalaman;
};

struct infoRelasi {
    int idUser;
    int idBuku;
    int rating;
    string ulasan;
    string tanggalMulai;
    string tanggalSelesai;
};

// relasi ada di dalam parent (MLL-01), menunjuk ke buku (child)
struct elmRelasi {
    infoRelasi info;
    adrBuku buku;
    adrRelasi next;
};

struct elmBuku {
    infoBuku info;
    adrBuku next;
};

struct elmPengguna {
    infoPengguna info;
    adrRelasi firstRelasi;
    adrPengguna next;
};

struct ListPengguna {
    adrPengguna first;
};

struct ListBuku {
    adrBuku first;
};

// create list
void createListPengguna(ListPengguna &L);
void createListBuku(ListBuku &L);

// allocate
adrPengguna allocatePengguna(int idUser, string username, string nama, string tanggalBergabung, string email);
adrBuku allocateBuku(int idBuku, string judul, string penulis, string isbn, string genre, string penerbit, int jumlahHalaman);
adrRelasi allocateRelasi(int idUser, int idBuku, int rating, string ulasan, string tanggalMulai, string tanggalSelesai, adrBuku buku);

// insert (cara insert beda tiap list)
void insertLastPengguna(ListPengguna &L, adrPengguna p);
void insertFirstBuku(ListBuku &L, adrBuku b);
void insertSortedRelasi(adrPengguna p, adrRelasi r);

// delete
void deleteRelasi(adrPengguna p, int idBuku);
void deleteAllRelasi(adrPengguna p);
void deletePengguna(ListPengguna &LP, int idUser);
void deleteBuku(ListBuku &LB, ListPengguna &LP, int idBuku);

// search
adrPengguna findPengguna(ListPengguna LP, int idUser);
adrBuku findBuku(ListBuku LB, int idBuku);
adrRelasi findRelasi(adrPengguna p, int idBuku);
bool isRelasi(ListPengguna LP, int idUser, int idBuku);

// hitung
int countPengguna(ListPengguna LP);
int countBukuPengguna(adrPengguna p);
int countPenggunaBuku(ListPengguna LP, int idBuku);

// tampil
void tampilProfil(adrPengguna p);
void tampilBuku(adrBuku b);
void tampilBacaan(adrPengguna p);
void tampilSemuaPengguna(ListPengguna LP);
void tampilSemuaBuku(ListBuku LB);
void tampilPenggunaBesertaBuku(ListPengguna LP);
void tampilBukuBesertaPengguna(ListBuku LB, ListPengguna LP);

#endif // MLL_H_INCLUDED
