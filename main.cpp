#include "bst.h"

int main() {
    ListPengguna LP;
    ListBuku LB;
    adrNode root;

    createListPengguna(LP);
    createListBuku(LB);
    createBST(root);

    // ===== data dummy pengguna =====
    int idUserArr[7] = {1, 2, 3, 4, 5, 6, 7};
    string usernameArr[7] = {"okta_o", "bela_b", "citra_c", "doni_d", "eka_e", "faisal_f", "gina_g"};
    string namaArr[7] = {"Okta", "Bela", "Citra", "Doni", "Eka", "Faisal", "Gina"};
    string tglArr[7] = {"2020-11-30", "2021-07-21", "2022-09-14", "2022-03-10", "2021-02-18", "2023-01-05", "2023-06-25"};
    string emailArr[7] = {"okta@mail.com", "bela@mail.com", "citra@mail.com", "doni@mail.com", "eka@mail.com", "faisal@mail.com", "gina@mail.com"};

    // ===== data dummy buku =====
    int idBukuArr[6] = {1, 2, 3, 4, 5, 6};
    string judulArr[6] = {"Jaringan Komputer", "Sistem Operasi", "Kecerdasan Artifisial", "Keamanan Siber", "Laskar Pelangi", "Bumi"};
    string penulisArr[6] = {"Dr. Budi Santoso", "Dr. Rina Wulandari", "Prof. Ahmad Fauzi", "Dr. Siti Rahmawati", "Andrea Hirata", "Tere Liye"};
    string isbnArr[6] = {"978-001", "978-002", "978-003", "978-004", "978-005", "978-006"};
    string genreArr[6] = {"teknologi", "teknologi", "teknologi", "teknologi", "novel", "novel"};
    string penerbitArr[6] = {"Informatika", "Andi", "Informatika", "Andi", "Bentang", "Gramedia"};
    int halamanArr[6] = {320, 450, 380, 300, 529, 440};

    // ===== data dummy bacaan (relasi pengguna - buku) =====
    int relUserArr[12] = {1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7};
    int relBukuArr[12] = {1, 3, 4, 1, 5, 3, 4, 2, 6, 1, 3, 4};
    int relRatingArr[12] = {5, 4, 5, 4, 3, 5, 4, 4, 5, 3, 4, 5};
    string relUlasanArr[12] = {
        "materinya jelas", "menarik dan menantang", "sangat membantu", "mudah dipahami", "inspiratif", "banyak contoh",
        "praktis", "lengkap", "ceritanya menarik", "lumayan", "bermanfaat", "bagus"
    };
    string relMulaiArr[12] = {
        "2024-01-01", "2024-01-15", "2024-02-01", "2024-01-05", "2024-03-01", "2024-01-20",
        "2024-02-10", "2024-02-15", "2024-03-05", "2024-01-25", "2024-02-20", "2024-03-10"
    };
    string relSelesaiArr[12] = {
        "2024-01-10", "2024-01-25", "2024-02-12", "2024-01-18", "2024-03-12", "2024-01-30",
        "2024-02-22", "2024-02-28", "2024-03-20", "2024-02-05", "2024-03-01", "2024-03-18"
    };

    int pilihan, idx, n, skip;
    int idUser, idBuku;
    adrPengguna p;
    adrBuku b;
    adrRelasi r;

    do {
        cout << "\n==================================================" << endl;
        cout << "            SISTEM GOODREADS DAN BUKU" << endl;
        cout << "==================================================" << endl;
        cout << " [ TAMBAH DATA ]" << endl;
        cout << "  1. input data pengguna" << endl;
        cout << "  2. input data buku" << endl;
        cout << "  3. input data bacaan pengguna" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ TAMPIL DATA ]" << endl;
        cout << "  4. tampil semua pengguna" << endl;
        cout << "  5. tampil semua buku" << endl;
        cout << "  6. tampil pengguna beserta bukunya" << endl;
        cout << "  7. tampil buku beserta penggunanya" << endl;
        cout << "  14. tampil pengguna terurut" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ CARI DATA ]" << endl;
        cout << "  8. cari profil pengguna (berdasarkan id)" << endl;
        cout << "  9. cari daftar bacaan pengguna (berdasarkan id)" << endl;
        cout << "  10. cek pengguna sudah membaca buku" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ HAPUS DATA ]" << endl;
        cout << "  11. hapus buku dari daftar bacaan pengguna" << endl;
        cout << "  12. hapus buku" << endl;
        cout << "  13. hapus pengguna" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ STATISTIK ]" << endl;
        cout << "  15. statistik pengguna" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "  0. keluar" << endl;
        cout << "==================================================" << endl;
        cout << "pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "id pengguna yang tersedia: 1 sampai 7" << endl;
            cout << "masukkan id pengguna: ";
            cin >> idUser;

            idx = 0;
            while (idx < 7 && idUserArr[idx] != idUser) {
                idx++;
            }

            if (idx == 7) {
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

                p = allocatePengguna(idUserArr[idx], usernameArr[idx], namaArr[idx], tglArr[idx], emailArr[idx]);
                insertLastPengguna(LP, p);
                insertBST(root, p);
                cout << "pengguna berhasil ditambahkan" << endl;
            }
        } else if (pilihan == 2) {
            cout << "id buku yang tersedia: 1 sampai 6" << endl;
            cout << "masukkan id buku: ";
            cin >> idBuku;

            idx = 0;
            while (idx < 6 && idBukuArr[idx] != idBuku) {
                idx++;
            }

            if (idx == 6) {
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

                b = allocateBuku(idBukuArr[idx], judulArr[idx], penulisArr[idx], isbnArr[idx], genreArr[idx], penerbitArr[idx], halamanArr[idx]);
                insertFirstBuku(LB, b);
                cout << "buku berhasil ditambahkan" << endl;
            }
        } else if (pilihan == 3) {
            cout << "id pengguna yang tersedia: 1 sampai 7" << endl;
            cout << "masukkan id pengguna: ";
            cin >> idUser;

            p = findPengguna(LP, idUser);
            if (p == nullptr) {
                cout << "pengguna dengan id " << idUser << " belum diinput (menu 1)" << endl;
            } else {
                cout << "\nbacaan " << p->info.nama << "(ID " << idUser << ")" << endl;
                n = 0;
                skip = 0;
                for (idx = 0; idx < 12; idx++) {
                    if (relUserArr[idx] == idUser) {
                        b = findBuku(LB, relBukuArr[idx]);
                        if (b == nullptr) {
                            cout << "--------------------------------" << endl;
                            cout << judulArr[relBukuArr[idx] - 1] << "(ID " << relBukuArr[idx] << ") dilewati, buku belum diinput (menu 2)" << endl;
                            skip++;
                        } else if (findRelasi(p, relBukuArr[idx]) == nullptr) {
                            cout << "--------------------------------" << endl;
                            cout << "buku: " << b->info.judul << "(ID " << b->info.idBuku << ")" << endl;
                            cout << "rating: " << relRatingArr[idx] << endl;
                            cout << "ulasan: " << relUlasanArr[idx] << endl;
                            cout << "tanggal mulai baca: " << relMulaiArr[idx] << endl;
                            cout << "tanggal selesai baca: " << relSelesaiArr[idx] << endl;

                            r = allocateRelasi(idUser, relBukuArr[idx], relRatingArr[idx], relUlasanArr[idx], relMulaiArr[idx], relSelesaiArr[idx], b);
                            insertSortedRelasi(p, r);
                            n++;
                        }
                    }
                }
                cout << "--------------------------------" << endl;
                cout << n << " bacaan berhasil ditambahkan";
                if (skip > 0) {
                    cout << ", " << skip << " dilewati karena bukunya belum diinput";
                }
                cout << endl;
            }
        } else if (pilihan == 4) {
            if (LP.first == nullptr) {
                cout << "belum ada pengguna" << endl;
            } else {
                tampilSemuaPengguna(LP);
            }
        } else if (pilihan == 5) {
            if (LB.first == nullptr) {
                cout << "belum ada buku" << endl;
            } else {
                tampilSemuaBuku(LB);
            }
        } else if (pilihan == 6) {
            if (LP.first == nullptr) {
                cout << "belum ada pengguna" << endl;
            } else {
                tampilPenggunaBesertaBuku(LP);
            }
        } else if (pilihan == 7) {
            if (LB.first == nullptr) {
                cout << "belum ada buku" << endl;
            } else {
                tampilBukuBesertaPengguna(LB, LP);
            }
        } else if (pilihan == 8) {
            cout << "masukkan id pengguna: ";
            cin >> idUser;
            tampilProfilBST(root, idUser);
        } else if (pilihan == 9) {
            cout << "masukkan id pengguna: ";
            cin >> idUser;
            tampilBacaanBST(root, idUser);
        } else if (pilihan == 10) {
            cout << "id pengguna: ";
            cin >> idUser;
            cout << "id buku: ";
            cin >> idBuku;
            p = findPengguna(LP, idUser);
            b = findBuku(LB, idBuku);
            if (p == nullptr) {
                cout << "pengguna tidak ditemukan" << endl;
            } else if (b == nullptr) {
                cout << "buku tidak ditemukan" << endl;
            } else if (isRelasi(LP, idUser, idBuku)) {
                cout << p->info.nama << "(ID " << idUser << ") sudah membaca " << b->info.judul << "(ID " << idBuku << ")" << endl;
            } else {
                cout << p->info.nama << "(ID " << idUser << ") belum membaca " << b->info.judul << "(ID " << idBuku << ")" << endl;
            }
        } else if (pilihan == 11) {
            cout << "id pengguna: ";
            cin >> idUser;
            cout << "id buku yang dihapus dari daftar bacaan: ";
            cin >> idBuku;
            p = findPengguna(LP, idUser);
            if (p == nullptr) {
                cout << "pengguna tidak ditemukan" << endl;
            } else if (findRelasi(p, idBuku) == nullptr) {
                cout << "buku tidak ada di daftar bacaan pengguna" << endl;
            } else {
                deleteRelasi(p, idBuku);
                cout << "buku berhasil dihapus dari daftar bacaan" << endl;
            }
        } else if (pilihan == 12) {
            cout << "id buku yang dihapus: ";
            cin >> idBuku;
            if (findBuku(LB, idBuku) == nullptr) {
                cout << "buku tidak ditemukan" << endl;
            } else {
                deleteBuku(LB, LP, idBuku);
                cout << "buku beserta relasinya berhasil dihapus" << endl;
            }
        } else if (pilihan == 13) {
            cout << "id pengguna yang dihapus: ";
            cin >> idUser;
            if (findPengguna(LP, idUser) == nullptr) {
                cout << "pengguna tidak ditemukan" << endl;
            } else {
                deleteBST(root, idUser);
                deletePengguna(LP, idUser);
                cout << "pengguna beserta relasinya berhasil dihapus" << endl;
            }
        } else if (pilihan == 14) {
            if (root == nullptr) {
                cout << "tree kosong" << endl;
            } else {
                cout << "\n===== PENGGUNA TERURUT =====" << endl;
                cout << "urut id kecil ke besar (in-order)  : ";
                inOrder(root);
                cout << endl;
                cout << "urut dari akar pohon (pre-order)   : ";
                preOrder(root);
                cout << endl;
                cout << "urut akar di akhir (post-order)    : ";
                postOrder(root);
                cout << endl;
            }
        } else if (pilihan == 15) {
            cout << "\n===== STATISTIK PENGGUNA =====" << endl;
            tampilInfoBST(root);
        } else if (pilihan == 0) {
            cout << "program selesai" << endl;
        } else {
            cout << "menu tidak tersedia" << endl;
        }
    } while (pilihan != 0);

    return 0;
}
