#include "dummy.h"

int main() {
    ListPengguna LP;
    ListBuku LB;
    adrNode root;

    createListPengguna(LP);
    createListBuku(LB);
    createBST(root);

    int pilihan, metode, idUser, idBuku, idBukuY, halaman, rating;
    string username, nama, tglGabung, email;
    string judul, penulis, isbn, genre, penerbit;
    string ulasan, tglMulai, tglSelesai, bulan;
    adrPengguna p;
    adrBuku b;

    do {
        cout << "\n==================================================" << endl;
        cout << "            APLIKASI GOODREADS & BUKU" << endl;
        cout << "==================================================" << endl;
        cout << " [ TAMBAH DATA ]" << endl;
        cout << "  1. Tambah pengguna " << endl;
        cout << "  2. Tambah buku " << endl;
        cout << "  3. Tambah bacaan pengguna " << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ LIHAT DATA ]" << endl;
        cout << "  4. Lihat semua pengguna" << endl;
        cout << "  5. Lihat semua buku" << endl;
        cout << "  6. Lihat buku yang dibaca tiap pengguna" << endl;
        cout << "  7. Lihat siapa saja yang membaca tiap buku" << endl;
        cout << "  8. Lihat urutan pengguna (dari ID kecil, depan, belakang)" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ CARI & CEK DATA ]" << endl;
        cout << "  9. Cari profil pengguna pakai ID" << endl;
        cout << "  10. Cari daftar bacaan pengguna pakai ID" << endl;
        cout << "  11. Cek apakah pengguna sudah baca buku tertentu" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ HAPUS DATA ]" << endl;
        cout << "  12. Hapus buku dari daftar bacaan pengguna" << endl;
        cout << "  13. Hapus buku" << endl;
        cout << "  14. Hapus pengguna" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << " [ INFO & STATISTIK ]" << endl;
        cout << "  15. Ringkasan data pengguna (ID terkecil, terbesar, dll)" << endl;
        cout << "  16. Cari pengguna yang baca 2 buku sekaligus" << endl;
        cout << "  17. Genre paling ramai di bulan tertentu" << endl;
        cout << "  18. Rata-rata rating sebuah buku" << endl;
        cout << "  19. Rata-rata lama waktu baca sebuah buku" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "  0. Keluar" << endl;
        cout << "==================================================" << endl;
        cout << "Pilih menu (0-19): ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "1. Pakai data contoh  |  2. Ketik sendiri" << endl;
            cout << "Pilih cara input: ";
            cin >> metode;
            if (metode == 1) {
                cout << "ID pengguna yang tersedia: 1 sampai " << JML_DUMMY_PENGGUNA << endl;
                cout << "Masukkan ID pengguna: ";
                cin >> idUser;
                inputDummyPengguna(LP, root, idUser);
            } else if (metode == 2) {
                cout << "Masukkan ID pengguna (angka): ";
                cin >> idUser;
                if (findPengguna(LP, idUser) != nullptr) {
                    cout << "ID pengguna " << idUser << " sudah dipakai" << endl;
                } else {
                    cout << "Username: ";
                    cin >> username;
                    cin.ignore();
                    cout << "Nama lengkap: ";
                    getline(cin, nama);
                    cout << "Tanggal gabung (contoh 2026-01-01): ";
                    cin >> tglGabung;
                    cout << "Email: ";
                    cin >> email;

                    p = allocatePengguna(idUser, username, nama, tglGabung, email);
                    insertLastPengguna(LP, p);
                    insertBST(root, p);
                    cout << "Pengguna berhasil ditambahkan!" << endl;
                }
            } else {
                cout << "Pilihan tidak ada" << endl;
            }
        } else if (pilihan == 2) {
            cout << "1. Pakai data contoh  |  2. Ketik sendiri" << endl;
            cout << "Pilih cara input: ";
            cin >> metode;
            if (metode == 1) {
                cout << "ID buku yang tersedia: 1 sampai " << JML_DUMMY_BUKU << endl;
                cout << "Masukkan ID buku: ";
                cin >> idBuku;
                inputDummyBuku(LB, idBuku);
            } else if (metode == 2) {
                cout << "Masukkan ID buku (angka): ";
                cin >> idBuku;
                if (findBuku(LB, idBuku) != nullptr) {
                    cout << "ID buku " << idBuku << " sudah dipakai" << endl;
                } else {
                    cin.ignore();
                    cout << "Judul buku: ";
                    getline(cin, judul);
                    cout << "Penulis: ";
                    getline(cin, penulis);
                    cout << "ISBN: ";
                    getline(cin, isbn);
                    cout << "Genre: ";
                    getline(cin, genre);
                    cout << "Penerbit: ";
                    getline(cin, penerbit);
                    cout << "Jumlah halaman: ";
                    cin >> halaman;

                    b = allocateBuku(idBuku, judul, penulis, isbn, genre, penerbit, halaman);
                    insertFirstBuku(LB, b);
                    cout << "Buku berhasil ditambahkan!" << endl;
                }
            } else {
                cout << "Pilihan tidak ada" << endl;
            }
        } else if (pilihan == 3) {
            cout << "1. Pakai data contoh  |  2. Ketik sendiri" << endl;
            cout << "Pilih cara input: ";
            cin >> metode;
            if (metode == 1) {
                cout << "ID pengguna yang tersedia: 1 sampai " << JML_DUMMY_PENGGUNA << endl;
                cout << "Masukkan ID pengguna: ";
                cin >> idUser;
                inputDummyRelasi(LP, LB, idUser);
            } else if (metode == 2) {
                cout << "Masukkan ID pengguna: ";
                cin >> idUser;
                cout << "Masukkan ID buku: ";
                cin >> idBuku;
                p = findPengguna(LP, idUser);
                b = findBuku(LB, idBuku);
                if (p == nullptr) {
                    cout << "Pengguna dengan ID " << idUser << " belum ada" << endl;
                } else if (b == nullptr) {
                    cout << "Buku dengan ID " << idBuku << " belum ada" << endl;
                } else if (findRelasi(p, idBuku) != nullptr) {
                    cout << "Pengguna ini sudah pernah mencatat buku tersebut" << endl;
                } else {
                    cout << "Rating (1 sampai 5): ";
                    cin >> rating;
                    cin.ignore();
                    cout << "Ulasan singkat: ";
                    getline(cin, ulasan);
                    cout << "Tanggal mulai baca (contoh 2026-01-01): ";
                    cin >> tglMulai;
                    cout << "Tanggal selesai baca (contoh 2026-01-10): ";
                    cin >> tglSelesai;

                    adrRelasi r = allocateRelasi(idUser, idBuku, rating, ulasan, tglMulai, tglSelesai, b);
                    insertSortedRelasi(p, r);
                    cout << "Data bacaan berhasil ditambahkan!" << endl;
                }
            } else {
                cout << "Pilihan tidak ada" << endl;
            }
        } else if (pilihan == 4) {
            if (LP.first == nullptr) {
                cout << "Belum ada pengguna yang masuk" << endl;
            } else {
                tampilSemuaPengguna(LP);
            }
        } else if (pilihan == 5) {
            if (LB.first == nullptr) {
                cout << "Belum ada buku yang masuk" << endl;
            } else {
                tampilSemuaBuku(LB);
            }
        } else if (pilihan == 6) {
            if (LP.first == nullptr) {
                cout << "Belum ada pengguna yang masuk" << endl;
            } else {
                tampilPenggunaBesertaBuku(LP);
            }
        } else if (pilihan == 7) {
            if (LB.first == nullptr) {
                cout << "Belum ada buku yang masuk" << endl;
            } else {
                tampilBukuBesertaPengguna(LB, LP);
            }
        } else if (pilihan == 8) {
            if (root == nullptr) {
                cout << "Belum ada pengguna yang masuk" << endl;
            } else {
                cout << "\n===== URUTAN PENGGUNA =====" << endl;
                cout << "Dari ID terkecil ke terbesar : ";
                inOrder(root);
                cout << endl;
                cout << "Dari data paling awal (atas) : ";
                preOrder(root);
                cout << endl;
                cout << "Dari data paling akhir (bawah): ";
                postOrder(root);
                cout << endl;
            }
        } else if (pilihan == 9) {
            cout << "Masukkan ID pengguna: ";
            cin >> idUser;
            tampilProfilBST(root, idUser);
        } else if (pilihan == 10) {
            cout << "Masukkan ID pengguna: ";
            cin >> idUser;
            tampilBacaanBST(root, idUser);
        } else if (pilihan == 11) {
            cout << "Masukkan ID pengguna: ";
            cin >> idUser;
            cout << "Masukkan ID buku: ";
            cin >> idBuku;
            p = findPengguna(LP, idUser);
            b = findBuku(LB, idBuku);
            if (p == nullptr) {
                cout << "Pengguna tidak ditemukan" << endl;
            } else if (b == nullptr) {
                cout << "Buku tidak ditemukan" << endl;
            } else if (isRelasi(LP, idUser, idBuku)) {
                cout << p->info.nama << " (ID " << idUser << ") SUDAH membaca " << b->info.judul << " (ID " << idBuku << ")" << endl;
            } else {
                cout << p->info.nama << " (ID " << idUser << ") BELUM membaca " << b->info.judul << " (ID " << idBuku << ")" << endl;
            }
        } else if (pilihan == 12) {
            cout << "Masukkan ID pengguna: ";
            cin >> idUser;
            cout << "Masukkan ID buku yang mau dihapus dari bacaan: ";
            cin >> idBuku;
            p = findPengguna(LP, idUser);
            if (p == nullptr) {
                cout << "Pengguna tidak ditemukan" << endl;
            } else if (findRelasi(p, idBuku) == nullptr) {
                cout << "Buku itu tidak ada di daftar bacaan pengguna" << endl;
            } else {
                deleteRelasi(p, idBuku);
                cout << "Buku berhasil dihapus dari daftar bacaan!" << endl;
            }
        } else if (pilihan == 13) {
            cout << "Masukkan ID buku yang mau dihapus: ";
            cin >> idBuku;
            if (findBuku(LB, idBuku) == nullptr) {
                cout << "Buku tidak ditemukan" << endl;
            } else {
                deleteBuku(LB, LP, idBuku);
                cout << "Buku dan catatan bacaannya berhasil dihapus!" << endl;
            }
        } else if (pilihan == 14) {
            cout << "Masukkan ID pengguna yang mau dihapus: ";
            cin >> idUser;
            if (findPengguna(LP, idUser) == nullptr) {
                cout << "Pengguna tidak ditemukan" << endl;
            } else {
                deleteBST(root, idUser);
                deletePengguna(LP, idUser);
                cout << "Pengguna dan catatan bacaannya berhasil dihapus!" << endl;
            }
        } else if (pilihan == 15) {
            cout << "\n===== RINGKASAN DATA PENGGUNA =====" << endl;
            tampilInfoBST(root);
        } else if (pilihan == 16) {
            cout << "Masukkan ID buku pertama: ";
            cin >> idBuku;
            cout << "Masukkan ID buku kedua: ";
            cin >> idBukuY;
            tampilPolaBacaanBuku(LP, LB, idBuku, idBukuY);
        } else if (pilihan == 17) {
            cout << "Masukkan bulan (contoh 2026-01): ";
            cin >> bulan;
            tampilGenrePopulerBulan(LP, bulan);
        } else if (pilihan == 18) {
            cout << "Masukkan ID buku: ";
            cin >> idBuku;
            tampilRataRatingBuku(LP, LB, idBuku);
        } else if (pilihan == 19) {
            cout << "Masukkan ID buku: ";
            cin >> idBuku;
            tampilRataWaktuBacaBuku(LP, LB, idBuku);
        } else if (pilihan == 0) {
            cout << "Terima kasih, program selesai!" << endl;
        } else {
            cout << "Menu tidak tersedia, pilih 0 sampai 19 ya." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
