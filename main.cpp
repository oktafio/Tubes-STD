#include "dummy.h"

int main() {
    ListPengguna LP;
    ListBuku LB;
    adrNode root;

    createListPengguna(LP);
    createListBuku(LB);
    createBST(root);

    int pilihan, idUser, idBuku, idBukuY;
    string bulan;
    adrPengguna p;
    adrBuku b;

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
        cout << " [ STATISTIK & ANALISIS ]" << endl;
        cout << "  15. statistik pengguna (BST)" << endl;
        cout << "  16. pola bacaan (baca buku X juga baca buku Y)" << endl;
        cout << "  17. genre paling populer pada bulan tertentu" << endl;
        cout << "  18. rata-rata rating sebuah buku" << endl;
        cout << "  19. rata-rata waktu penyelesaian baca buku" << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "  0. keluar" << endl;
        cout << "==================================================" << endl;
        cout << "pilih menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            cout << "id pengguna yang tersedia: 1 sampai " << JML_DUMMY_PENGGUNA << endl;
            cout << "masukkan id pengguna: ";
            cin >> idUser;
            inputDummyPengguna(LP, root, idUser);
        } else if (pilihan == 2) {
            cout << "id buku yang tersedia: 1 sampai " << JML_DUMMY_BUKU << endl;
            cout << "masukkan id buku: ";
            cin >> idBuku;
            inputDummyBuku(LB, idBuku);
        } else if (pilihan == 3) {
            cout << "id pengguna yang tersedia: 1 sampai " << JML_DUMMY_PENGGUNA << endl;
            cout << "masukkan id pengguna: ";
            cin >> idUser;
            inputDummyRelasi(LP, LB, idUser);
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
        } else if (pilihan == 16) {
            cout << "masukkan id buku X: ";
            cin >> idBuku;
            cout << "masukkan id buku Y: ";
            cin >> idBukuY;
            tampilPolaBacaanBuku(LP, LB, idBuku, idBukuY);
        } else if (pilihan == 17) {
            cout << "masukkan bulan (format YYYY-MM, contoh 2026-01): ";
            cin >> bulan;
            tampilGenrePopulerBulan(LP, bulan);
        } else if (pilihan == 18) {
            cout << "masukkan id buku: ";
            cin >> idBuku;
            tampilRataRatingBuku(LP, LB, idBuku);
        } else if (pilihan == 19) {
            cout << "masukkan id buku: ";
            cin >> idBuku;
            tampilRataWaktuBacaBuku(LP, LB, idBuku);
        } else if (pilihan == 0) {
            cout << "program selesai" << endl;
        } else {
            cout << "menu tidak tersedia" << endl;
        }
    } while (pilihan != 0);

    return 0;
}
