#include "dummy.h"

void inputDummyPengguna(ListPengguna &LP, adrNode &root, int idUser) {
    // I.S. : LP dan root terdefinisi (boleh kosong), idUser terdefinisi
    // F.S. : pengguna dengan id idUser dari data dummy ditambahkan ke LP dan BST
    int idUserArr[JML_DUMMY_PENGGUNA] = {1, 2, 3, 4};
    string usernameArr[JML_DUMMY_PENGGUNA] = {"oktafiana", "fiana_f", "fifi_f", "ana_a"};
    string namaArr[JML_DUMMY_PENGGUNA] = {"Oktafiana", "Fiana", "Fifi", "Ana"};
    string tglArr[JML_DUMMY_PENGGUNA] = {"2026-01-01", "2026-01-02", "2026-01-03", "2026-01-04"};
    string emailArr[JML_DUMMY_PENGGUNA] = {"oktafiana@gmail.com", "fiana@gmail.com", "fifi@gmail.com", "ana@gmail.com"};

    int idx = 0;
    while (idx < JML_DUMMY_PENGGUNA && idUserArr[idx] != idUser) {
        idx++;
    }

    if (idx == JML_DUMMY_PENGGUNA) {
        cout << "id pengguna " << idUser << " tidak ada di data" << endl;
    } else if (findPengguna(LP, idUser) != nullptr) {
        cout << "pengguna dengan id " << idUser << " sudah diinput" << endl;
    } else {
        cout << "\ndata pengguna" << endl;
        cout << "id: " << idUserArr[idx] << endl;
        cout << "username: " << usernameArr[idx] << endl;
        cout << "nama: " << namaArr[idx] << endl;
        cout << "tanggal bergabung: " << tglArr[idx] << endl;
        cout << "email: " << emailArr[idx] << endl;

        adrPengguna p = allocatePengguna(idUserArr[idx], usernameArr[idx], namaArr[idx], tglArr[idx], emailArr[idx]);
        insertLastPengguna(LP, p);
        insertBST(root, p);
        cout << "pengguna berhasil ditambahkan" << endl;
    }
}

void inputDummyBuku(ListBuku &LB, int idBuku) {
    // I.S. : LB terdefinisi (boleh kosong), idBuku terdefinisi
    // F.S. : buku dengan id idBuku dari data dummy ditambahkan ke LB
    int idBukuArr[JML_DUMMY_BUKU] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    string judulArr[JML_DUMMY_BUKU] = {
        "Jaringan Komputer", "Sistem Operasi", "Kecerdasan Artifisial",
        "Keamanan Siber", "Laskar Pelangi", "Bumi",
        "Atomic Habits", "Filosofi Teras", "Negeri 5 Menara", "Clean Code"
    };
    string penulisArr[JML_DUMMY_BUKU] = {
        "Dr. Budi Santoso", "Dr. Rina Wulandari", "Prof. Ahmad Fauzi",
        "Dr. Siti Rahmawati", "Andrea Hirata", "Tere Liye",
        "James Clear", "Henry Manampiring", "Ahmad Fuadi", "Robert C. Martin"
    };
    string isbnArr[JML_DUMMY_BUKU] = {
        "978-001", "978-002", "978-003", "978-004", "978-005",
        "978-006", "978-007", "978-008", "978-009", "978-010"
    };
    string genreArr[JML_DUMMY_BUKU] = {
        "teknologi", "teknologi", "teknologi", "teknologi",
        "novel", "novel", "self-improvement", "self-improvement",
        "novel", "teknologi"
    };
    string penerbitArr[JML_DUMMY_BUKU] = {
        "Informatika", "Andi", "Informatika", "Andi", "Bentang",
        "Gramedia", "Gramedia", "Kompas", "Gramedia", "Prentice Hall"
    };
    int halamanArr[JML_DUMMY_BUKU] = {320, 450, 380, 300, 529, 440, 320, 346, 423, 464};

    int idx = 0;
    while (idx < JML_DUMMY_BUKU && idBukuArr[idx] != idBuku) {
        idx++;
    }

    if (idx == JML_DUMMY_BUKU) {
        cout << "id buku " << idBuku << " tidak ada di data" << endl;
    } else if (findBuku(LB, idBuku) != nullptr) {
        cout << "buku dengan id " << idBuku << " sudah diinput" << endl;
    } else {
        cout << "\ndata buku" << endl;
        cout << "id: " << idBukuArr[idx] << endl;
        cout << "judul: " << judulArr[idx] << endl;
        cout << "penulis: " << penulisArr[idx] << endl;
        cout << "isbn: " << isbnArr[idx] << endl;
        cout << "genre: " << genreArr[idx] << endl;
        cout << "penerbit: " << penerbitArr[idx] << endl;
        cout << "jumlah halaman: " << halamanArr[idx] << endl;

        adrBuku b = allocateBuku(idBukuArr[idx], judulArr[idx], penulisArr[idx], isbnArr[idx], genreArr[idx], penerbitArr[idx], halamanArr[idx]);
        insertFirstBuku(LB, b);
        cout << "buku berhasil ditambahkan" << endl;
    }
}

void inputDummyRelasi(ListPengguna &LP, ListBuku LB, int idUser) {
    // I.S. : LP dan LB terdefinisi, idUser terdefinisi
    // F.S. : seluruh data bacaan (relasi) milik pengguna idUser dari data dummy ditambahkan ke LP
    int idBukuArr[JML_DUMMY_BUKU] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    string judulArr[JML_DUMMY_BUKU] = {
        "Jaringan Komputer", "Sistem Operasi", "Kecerdasan Artifisial",
        "Keamanan Siber", "Laskar Pelangi", "Bumi",
        "Atomic Habits", "Filosofi Teras", "Negeri 5 Menara", "Clean Code"
    };

    // Tiap pengguna membaca 4 buku (total 16 relasi)
    int relUserArr[JML_DUMMY_RELASI] = {
        1, 1, 1, 1,
        2, 2, 2, 2,
        3, 3, 3, 3,
        4, 4, 4, 4
    };
    int relBukuArr[JML_DUMMY_RELASI] = {
        1, 3, 5, 7,
        1, 2, 6, 8,
        3, 4, 7, 9,
        2, 5, 8, 10
    };
    int relRatingArr[JML_DUMMY_RELASI] = {
        5, 4, 5, 4,
        4, 5, 4, 5,
        5, 4, 5, 4,
        4, 5, 4, 5
    };
    string relUlasanArr[JML_DUMMY_RELASI] = {
        "materinya jelas", "menarik dan menantang", "sangat inspiratif", "praktis untuk kebiasaan",
        "mudah dipahami", "konsep dasar lengkap", "seru dan imajinatif", "menenangkan pikiran",
        "banyak contoh kasus", "langsung bisa dipraktikkan", "mudah diikuti", "bagus untuk motivasi",
        "materi cukup lengkap", "ceritanya menyentuh", "perspektif baru", "kode jadi lebih rapi"
    };
    string relMulaiArr[JML_DUMMY_RELASI] = {
        "2026-01-02", "2026-02-05", "2026-03-01", "2026-04-03",
        "2026-01-05", "2026-02-10", "2026-03-06", "2026-04-08",
        "2026-01-10", "2026-02-12", "2026-03-10", "2026-04-12",
        "2026-01-14", "2026-02-16", "2026-03-15", "2026-04-15"
    };
    string relSelesaiArr[JML_DUMMY_RELASI] = {
        "2026-01-12", "2026-02-15", "2026-03-11", "2026-04-13",
        "2026-01-15", "2026-02-20", "2026-03-16", "2026-04-18",
        "2026-01-20", "2026-02-22", "2026-03-20", "2026-04-22",
        "2026-01-24", "2026-02-26", "2026-03-25", "2026-04-25"
    };

    adrPengguna p = findPengguna(LP, idUser);
    if (p == nullptr) {
        cout << "pengguna dengan id " << idUser << " belum diinput (menu 1)" << endl;
    } else {
        cout << "\nbacaan " << p->info.nama << "(ID " << idUser << ")" << endl;
        int n = 0;
        int skip = 0;
        int idx = 0;
        while (idx < JML_DUMMY_RELASI) {
            if (relUserArr[idx] == idUser) {
                adrBuku b = findBuku(LB, relBukuArr[idx]);
                if (b == nullptr) {
                    int k = 0;
                    string judulTmp = "Buku";
                    while (k < JML_DUMMY_BUKU) {
                        if (idBukuArr[k] == relBukuArr[idx]) {
                            judulTmp = judulArr[k];
                        }
                        k++;
                    }
                    cout << "--------------------------------" << endl;
                    cout << judulTmp << "(ID " << relBukuArr[idx] << ") dilewati, buku belum diinput (menu 2)" << endl;
                    skip++;
                } else if (findRelasi(p, relBukuArr[idx]) == nullptr) {
                    cout << "--------------------------------" << endl;
                    cout << "buku: " << b->info.judul << "(ID " << b->info.idBuku << ")" << endl;
                    cout << "rating: " << relRatingArr[idx] << endl;
                    cout << "ulasan: " << relUlasanArr[idx] << endl;
                    cout << "tanggal mulai baca: " << relMulaiArr[idx] << endl;
                    cout << "tanggal selesai baca: " << relSelesaiArr[idx] << endl;

                    adrRelasi r = allocateRelasi(idUser, relBukuArr[idx], relRatingArr[idx], relUlasanArr[idx], relMulaiArr[idx], relSelesaiArr[idx], b);
                    insertSortedRelasi(p, r);
                    n++;
                }
            }
            idx++;
        }
        cout << "--------------------------------" << endl;
        cout << n << " bacaan berhasil ditambahkan";
        if (skip > 0) {
            cout << ", " << skip << " dilewati karena bukunya belum diinput";
        }
        cout << endl;
    }
}
