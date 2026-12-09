#include "mll.h"

void createListPengguna(ListPengguna &L) {
    // I.S. : L sembarang
    // F.S. : list pengguna kosong (first = nullptr)
    L.first = nullptr;
}

void createListBuku(ListBuku &L) {
    // I.S. : L sembarang
    // F.S. : list buku kosong (first = nullptr)
    L.first = nullptr;
}

adrPengguna allocatePengguna(int idUser, string username, string nama, string tanggalBergabung, string email) {
    // I.S. : data pengguna terdefinisi
    // F.S. : mengembalikan elemen pengguna baru dengan list relasi kosong
    adrPengguna p = new elmPengguna;
    p->info.idUser = idUser;
    p->info.username = username;
    p->info.nama = nama;
    p->info.tanggalBergabung = tanggalBergabung;
    p->info.email = email;
    p->firstRelasi = nullptr;
    p->next = nullptr;
    return p;
}

adrBuku allocateBuku(int idBuku, string judul, string penulis, string isbn, string genre, string penerbit, int jumlahHalaman) {
    // I.S. : data buku terdefinisi
    // F.S. : mengembalikan elemen buku baru
    adrBuku b = new elmBuku;
    b->info.idBuku = idBuku;
    b->info.judul = judul;
    b->info.penulis = penulis;
    b->info.isbn = isbn;
    b->info.genre = genre;
    b->info.penerbit = penerbit;
    b->info.jumlahHalaman = jumlahHalaman;
    b->next = nullptr;
    return b;
}

adrRelasi allocateRelasi(int idUser, int idBuku, int rating, string ulasan, string tanggalMulai, string tanggalSelesai, adrBuku buku) {
    // I.S. : data relasi terdefinisi, buku menunjuk ke elemen buku
    // F.S. : mengembalikan elemen relasi baru yang menunjuk ke buku
    adrRelasi r = new elmRelasi;
    r->info.idUser = idUser;
    r->info.idBuku = idBuku;
    r->info.rating = rating;
    r->info.ulasan = ulasan;
    r->info.tanggalMulai = tanggalMulai;
    r->info.tanggalSelesai = tanggalSelesai;
    r->buku = buku;
    r->next = nullptr;
    return r;
}

void insertLastPengguna(ListPengguna &L, adrPengguna p) {
    // I.S. : L terdefinisi (boleh kosong), p elemen pengguna baru
    // F.S. : p menjadi elemen terakhir di list pengguna
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrPengguna q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void insertFirstBuku(ListBuku &L, adrBuku b) {
    // I.S. : L terdefinisi (boleh kosong), b elemen buku baru
    // F.S. : b menjadi elemen pertama di list buku
    b->next = L.first;
    L.first = b;
}

void insertSortedRelasi(adrPengguna p, adrRelasi r) {
    // I.S. : p pengguna yang sudah ada, r elemen relasi baru
    // F.S. : r masuk ke list relasi milik p, urut berdasarkan id buku (kecil ke besar)
    if (p->firstRelasi == nullptr || r->info.idBuku < p->firstRelasi->info.idBuku) {
        r->next = p->firstRelasi;
        p->firstRelasi = r;
    } else {
        adrRelasi q = p->firstRelasi;
        while (q->next != nullptr && q->next->info.idBuku < r->info.idBuku) {
            q = q->next;
        }
        r->next = q->next;
        q->next = r;
    }
}

void deleteRelasi(adrPengguna p, int idBuku) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : relasi p dengan buku idBuku terhapus (buku yang sudah dibaca dihapus dari pengguna),
    //        jika tidak ada maka list tidak berubah
    if (p != nullptr) {
        adrRelasi prev = nullptr;
        adrRelasi q = p->firstRelasi;
        while (q != nullptr && q->info.idBuku != idBuku) {
            prev = q;
            q = q->next;
        }
        if (q != nullptr) {
            if (prev == nullptr) {
                p->firstRelasi = q->next;
            } else {
                prev->next = q->next;
            }
            delete q;
        }
    }
}

void deleteAllRelasi(adrPengguna p) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : seluruh relasi milik p terhapus (list relasi kosong)
    while (p->firstRelasi != nullptr) {
        adrRelasi q = p->firstRelasi;
        p->firstRelasi = q->next;
        delete q;
    }
}

void deletePengguna(ListPengguna &LP, int idUser) {
    // I.S. : LP terdefinisi
    // F.S. : pengguna idUser beserta seluruh relasinya terhapus dari LP,
    //        jika tidak ketemu maka list tidak berubah
    adrPengguna prev = nullptr;
    adrPengguna q = LP.first;
    while (q != nullptr && q->info.idUser != idUser) {
        prev = q;
        q = q->next;
    }
    if (q != nullptr) {
        deleteAllRelasi(q);
        if (prev == nullptr) {
            LP.first = q->next;
        } else {
            prev->next = q->next;
        }
        delete q;
    }
}

void deleteBuku(ListBuku &LB, ListPengguna &LP, int idBuku) {
    // I.S. : LB dan LP terdefinisi
    // F.S. : buku idBuku terhapus dari LB, dan relasi ke buku itu di semua pengguna ikut terhapus
    adrPengguna u = LP.first;
    while (u != nullptr) {
        deleteRelasi(u, idBuku);
        u = u->next;
    }

    adrBuku prev = nullptr;
    adrBuku q = LB.first;
    while (q != nullptr && q->info.idBuku != idBuku) {
        prev = q;
        q = q->next;
    }
    if (q != nullptr) {
        if (prev == nullptr) {
            LB.first = q->next;
        } else {
            prev->next = q->next;
        }
        delete q;
    }
}

adrPengguna findPengguna(ListPengguna LP, int idUser) {
    // I.S. : LP terdefinisi
    // F.S. : mengembalikan alamat pengguna dengan id idUser, nullptr jika tidak ada
    adrPengguna q = LP.first;
    while (q != nullptr && q->info.idUser != idUser) {
        q = q->next;
    }
    return q;
}

adrBuku findBuku(ListBuku LB, int idBuku) {
    // I.S. : LB terdefinisi
    // F.S. : mengembalikan alamat buku dengan id idBuku, nullptr jika tidak ada
    adrBuku q = LB.first;
    while (q != nullptr && q->info.idBuku != idBuku) {
        q = q->next;
    }
    return q;
}

adrRelasi findRelasi(adrPengguna p, int idBuku) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : mengembalikan alamat relasi p ke buku idBuku, nullptr jika tidak ada
    adrRelasi q = p->firstRelasi;
    while (q != nullptr && q->info.idBuku != idBuku) {
        q = q->next;
    }
    return q;
}

bool isRelasi(ListPengguna LP, int idUser, int idBuku) {
    // I.S. : LP terdefinisi
    // F.S. : true jika pengguna idUser berelasi (sudah membaca) buku idBuku
    bool hasil = false;
    adrPengguna p = findPengguna(LP, idUser);
    if (p != nullptr) {
        hasil = (findRelasi(p, idBuku) != nullptr);
    }
    return hasil;
}

int countPengguna(ListPengguna LP) {
    // I.S. : LP terdefinisi
    // F.S. : mengembalikan banyak pengguna di LP
    int jumlah = 0;
    adrPengguna q = LP.first;
    while (q != nullptr) {
        jumlah++;
        q = q->next;
    }
    return jumlah;
}

int countBukuPengguna(adrPengguna p) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : mengembalikan banyak buku yang sudah dibaca p
    int jumlah = 0;
    adrRelasi r = p->firstRelasi;
    while (r != nullptr) {
        jumlah++;
        r = r->next;
    }
    return jumlah;
}

int countPenggunaBuku(ListPengguna LP, int idBuku) {
    // I.S. : LP terdefinisi
    // F.S. : mengembalikan banyak pengguna yang membaca buku idBuku
    int jumlah = 0;
    adrPengguna u = LP.first;
    while (u != nullptr) {
        if (findRelasi(u, idBuku) != nullptr) {
            jumlah++;
        }
        u = u->next;
    }
    return jumlah;
}

void tampilProfil(adrPengguna p) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : profil p tampil di layar
    cout << "--------------------------------" << endl;
    cout << p->info.nama << "(ID " << p->info.idUser << ")" << endl;
    cout << "username: " << p->info.username << endl;
    cout << "tanggal bergabung: " << p->info.tanggalBergabung << endl;
    cout << "email: " << p->info.email << endl;
}

void tampilBuku(adrBuku b) {
    // I.S. : b buku yang sudah ada
    // F.S. : data buku b tampil di layar
    cout << "--------------------------------" << endl;
    cout << b->info.judul << "(ID " << b->info.idBuku << ")" << endl;
    cout << "penulis: " << b->info.penulis << endl;
    cout << "isbn: " << b->info.isbn << endl;
    cout << "genre: " << b->info.genre << endl;
    cout << "penerbit: " << b->info.penerbit << endl;
    cout << "jumlah halaman: " << b->info.jumlahHalaman << endl;
}

void tampilBacaan(adrPengguna p) {
    // I.S. : p pengguna yang sudah ada
    // F.S. : daftar bacaan p tampil beserta jumlah buku yang sudah dibaca
    cout << "--------------------------------" << endl;
    cout << "daftar bacaan " << p->info.nama << "(ID " << p->info.idUser << ")" << endl;
    if (p->firstRelasi == nullptr) {
        cout << "belum ada buku yang dibaca" << endl;
    } else {
        adrRelasi r = p->firstRelasi;
        while (r != nullptr) {
            cout << "- " << r->buku->info.judul << "(ID " << r->info.idBuku << ")"
                 << " | rating: " << r->info.rating
                 << " | ulasan: " << r->info.ulasan
                 << " | baca: " << r->info.tanggalMulai << " s/d " << r->info.tanggalSelesai << endl;
            r = r->next;
        }
    }
    cout << "jumlah buku yang sudah dibaca: " << countBukuPengguna(p) << endl;
}

void tampilSemuaPengguna(ListPengguna LP) {
    // I.S. : LP terdefinisi
    // F.S. : profil semua pengguna tampil beserta jumlah pengguna
    adrPengguna p = LP.first;
    while (p != nullptr) {
        tampilProfil(p);
        p = p->next;
    }
    cout << "--------------------------------" << endl;
    cout << "jumlah profil pengguna: " << countPengguna(LP) << endl;
}

void tampilSemuaBuku(ListBuku LB) {
    // I.S. : LB terdefinisi
    // F.S. : semua buku tampil di layar
    adrBuku b = LB.first;
    while (b != nullptr) {
        tampilBuku(b);
        b = b->next;
    }
}

void tampilPenggunaBesertaBuku(ListPengguna LP) {
    // I.S. : LP terdefinisi
    // F.S. : semua pengguna tampil beserta bukunya masing-masing
    adrPengguna p = LP.first;
    while (p != nullptr) {
        tampilBacaan(p);
        p = p->next;
    }
}

void tampilBukuBesertaPengguna(ListBuku LB, ListPengguna LP) {
    // I.S. : LB dan LP terdefinisi
    // F.S. : semua buku tampil beserta pengguna yang membacanya
    adrBuku b = LB.first;
    while (b != nullptr) {
        cout << "--------------------------------" << endl;
        cout << b->info.judul << "(ID " << b->info.idBuku << ")" << endl;
        adrPengguna u = LP.first;
        while (u != nullptr) {
            adrRelasi r = findRelasi(u, b->info.idBuku);
            if (r != nullptr) {
                cout << "- " << u->info.nama << "(ID " << u->info.idUser << ")"
                     << " | rating: " << r->info.rating
                     << " | ulasan: " << r->info.ulasan << endl;
            }
            u = u->next;
        }
        cout << "jumlah pembaca: " << countPenggunaBuku(LP, b->info.idBuku) << endl;
        b = b->next;
    }
}
