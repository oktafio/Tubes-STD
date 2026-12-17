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
// I.S. : L sembarang
// F.S. : list pengguna kosong (first = nullptr)
void createListPengguna(ListPengguna &L);

// I.S. : L sembarang
// F.S. : list buku kosong (first = nullptr)
void createListBuku(ListBuku &L);

// allocate
// I.S. : data pengguna terdefinisi
// F.S. : mengembalikan elemen pengguna baru dengan list relasi kosong
adrPengguna allocatePengguna(int idUser, string username, string nama, string tanggalBergabung, string email);

// I.S. : data buku terdefinisi
// F.S. : mengembalikan elemen buku baru
adrBuku allocateBuku(int idBuku, string judul, string penulis, string isbn, string genre, string penerbit, int jumlahHalaman);

// I.S. : data relasi terdefinisi, buku menunjuk ke elemen buku
// F.S. : mengembalikan elemen relasi baru yang menunjuk ke buku
adrRelasi allocateRelasi(int idUser, int idBuku, int rating, string ulasan, string tanggalMulai, string tanggalSelesai, adrBuku buku);

// insert (cara insert beda tiap list)
// I.S. : L terdefinisi (boleh kosong), p elemen pengguna baru
// F.S. : p menjadi elemen terakhir di list pengguna
void insertLastPengguna(ListPengguna &L, adrPengguna p);

// I.S. : L terdefinisi (boleh kosong), b elemen buku baru
// F.S. : b menjadi elemen pertama di list buku
void insertFirstBuku(ListBuku &L, adrBuku b);

// I.S. : p pengguna yang sudah ada, r elemen relasi baru
// F.S. : r masuk ke list relasi milik p, urut berdasarkan id buku (kecil ke besar)
void insertSortedRelasi(adrPengguna p, adrRelasi r);

// delete
// I.S. : p terdefinisi (boleh nullptr), idBuku terdefinisi
// F.S. : relasi p dengan buku idBuku terhapus jika ada, jika tidak ada list tidak berubah
void deleteRelasi(adrPengguna p, int idBuku);

// I.S. : p terdefinisi (boleh nullptr)
// F.S. : seluruh relasi milik p terhapus (list relasi kosong) jika p != nullptr
void deleteAllRelasi(adrPengguna p);

// I.S. : LP terdefinisi, idUser terdefinisi
// F.S. : pengguna idUser beserta seluruh relasinya terhapus dari LP jika ada
void deletePengguna(ListPengguna &LP, int idUser);

// I.S. : LB dan LP terdefinisi, idBuku terdefinisi
// F.S. : buku idBuku terhapus dari LB dan semua relasi ke buku tersebut terhapus dari LP
void deleteBuku(ListBuku &LB, ListPengguna &LP, int idBuku);

// search
// I.S. : LP terdefinisi, idUser terdefinisi
// F.S. : mengembalikan alamat pengguna dengan id idUser, nullptr jika tidak ada
adrPengguna findPengguna(ListPengguna LP, int idUser);

// I.S. : LB terdefinisi, idBuku terdefinisi
// F.S. : mengembalikan alamat buku dengan id idBuku, nullptr jika tidak ada
adrBuku findBuku(ListBuku LB, int idBuku);

// I.S. : p terdefinisi (boleh nullptr), idBuku terdefinisi
// F.S. : mengembalikan alamat relasi p ke buku idBuku, nullptr jika tidak ada
adrRelasi findRelasi(adrPengguna p, int idBuku);

// I.S. : LP terdefinisi, idUser dan idBuku terdefinisi
// F.S. : mengembalikan true jika pengguna idUser sudah membaca buku idBuku
bool isRelasi(ListPengguna LP, int idUser, int idBuku);

// hitung
// I.S. : LP terdefinisi
// F.S. : mengembalikan banyak pengguna di LP
int countPengguna(ListPengguna LP);

// I.S. : p terdefinisi (boleh nullptr)
// F.S. : mengembalikan banyak buku yang sudah dibaca p
int countBukuPengguna(adrPengguna p);

// I.S. : LP terdefinisi, idBuku terdefinisi
// F.S. : mengembalikan banyak pengguna yang membaca buku idBuku
int countPenggunaBuku(ListPengguna LP, int idBuku);

// tampil
// I.S. : p terdefinisi (tidak nullptr)
// F.S. : profil pengguna p tampil di layar
void tampilProfil(adrPengguna p);

// I.S. : b terdefinisi (tidak nullptr)
// F.S. : data buku b tampil di layar
void tampilBuku(adrBuku b);

// I.S. : p terdefinisi (tidak nullptr)
// F.S. : daftar bacaan p tampil beserta jumlah buku yang sudah dibaca
void tampilBacaan(adrPengguna p);

// I.S. : LP terdefinisi
// F.S. : profil semua pengguna tampil beserta jumlah pengguna
void tampilSemuaPengguna(ListPengguna LP);

// I.S. : LB terdefinisi
// F.S. : semua buku tampil di layar
void tampilSemuaBuku(ListBuku LB);

// I.S. : LP terdefinisi
// F.S. : semua pengguna tampil beserta bukunya masing-masing
void tampilPenggunaBesertaBuku(ListPengguna LP);

// I.S. : LB dan LP terdefinisi
// F.S. : semua buku tampil beserta pengguna yang membacanya
void tampilBukuBesertaPengguna(ListBuku LB, ListPengguna LP);

// fungsionalitas khusus topik 20
// I.S. : LP dan LB terdefinisi, idBukuX dan idBukuY terdefinisi
// F.S. : menampilkan daftar pengguna yang membaca buku X dan juga membaca buku Y
void tampilPolaBacaanBuku(ListPengguna LP, ListBuku LB, int idBukuX, int idBukuY);

// I.S. : LP terdefinisi, bulan berformat "YYYY-MM"
// F.S. : menampilkan genre paling populer berdasarkan tanggal selesai baca pada bulan tersebut
void tampilGenrePopulerBulan(ListPengguna LP, string bulan);

// I.S. : LP dan LB terdefinisi, idBuku terdefinisi
// F.S. : menampilkan rata-rata rating buku idBuku dari semua pengguna yang mengulasnya
void tampilRataRatingBuku(ListPengguna LP, ListBuku LB, int idBuku);

// I.S. : LP dan LB terdefinisi, idBuku terdefinisi
// F.S. : menampilkan rata-rata waktu penyelesaian baca (hari) untuk buku idBuku
void tampilRataWaktuBacaBuku(ListPengguna LP, ListBuku LB, int idBuku);

#endif // MLL_H_INCLUDED
