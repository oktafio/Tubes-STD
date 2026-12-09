#include "bst.h"

int main() {
    ListPengguna LP;
    ListBuku LB;
    adrNode root;

    createListPengguna(LP);
    createListBuku(LB);
    createBST(root);

    int pilihan;
    int idUser, idBuku, halaman, rating;
    string username, nama, tanggal, email;
    string judul, penulis, isbn, genre, penerbit;
    string ulasan, tglMulai, tglSelesai;
    adrPengguna p;
    adrBuku b;
    adrRelasi r;

    do {
        cout << "\n==================================================" << endl;
        cout << "            SISTEM GOODREADS DAN BUKU" << endl;
        cout << "==================================================" << endl;
        cout << " [ TAMBAH DATA ]" << endl;
        cout << "  1. tambah pengguna" << endl;
        cout << "  2. tambah buku" << endl;
        cout << "  3. tambah bacaan pengguna" << endl;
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
            cout << "(gunakan _ sebagai pengganti spasi)" << endl;
            cout << "id pengguna: ";
            cin >> idUser;
            if (findPengguna(LP, idUser) != nullptr) {
                cout << "id pengguna sudah dipakai" << endl;
            } else {
                cout << "username: ";
                cin >> username;
                cout << "nama: ";
                cin >> nama;
                cout << "tanggal bergabung (yyyy-mm-dd): ";
                cin >> tanggal;
                cout << "email: ";
                cin >> email;
                p = allocatePengguna(idUser, username, nama, tanggal, email);
                insertLastPengguna(LP, p);
                insertBST(root, p);
                cout << "pengguna berhasil ditambahkan" << endl;
            }
        } else if (pilihan == 2) {
            cout << "(gunakan _ sebagai pengganti spasi)" << endl;
            cout << "id buku: ";
            cin >> idBuku;
            if (findBuku(LB, idBuku) != nullptr) {
                cout << "id buku sudah dipakai" << endl;
            } else {
                cout << "judul: ";
                cin >> judul;
                cout << "penulis: ";
                cin >> penulis;
                cout << "isbn: ";
                cin >> isbn;
                cout << "genre: ";
                cin >> genre;
                cout << "penerbit: ";
                cin >> penerbit;
                cout << "jumlah halaman: ";
                cin >> halaman;
                b = allocateBuku(idBuku, judul, penulis, isbn, genre, penerbit, halaman);
                insertFirstBuku(LB, b);
                cout << "buku berhasil ditambahkan" << endl;
            }
        } else if (pilihan == 3) {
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
            } else if (findRelasi(p, idBuku) != nullptr) {
                cout << "pengguna sudah pernah membaca buku ini" << endl;
            } else {
                cout << "(gunakan _ sebagai pengganti spasi)" << endl;
                cout << "rating (1-5): ";
                cin >> rating;
                cout << "ulasan: ";
                cin >> ulasan;
                cout << "tanggal mulai baca (yyyy-mm-dd): ";
                cin >> tglMulai;
                cout << "tanggal selesai baca (yyyy-mm-dd): ";
                cin >> tglSelesai;
                r = allocateRelasi(idUser, idBuku, rating, ulasan, tglMulai, tglSelesai, b);
                insertSortedRelasi(p, r);
                cout << "bacaan berhasil ditambahkan" << endl;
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
