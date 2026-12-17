#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "mll.h"

// BST dengan key = id pengguna, tiap node menunjuk ke pengguna di MLL
typedef struct nodeBST *adrNode;

struct nodeBST {
    int key;
    adrPengguna data;
    adrNode left;
    adrNode right;
};

// I.S. : root sembarang
// F.S. : tree kosong (root = nullptr)
void createBST(adrNode &root);

// I.S. : p pengguna yang sudah ada di MLL
// F.S. : mengembalikan node baru dengan key = id pengguna p
adrNode allocateNode(adrPengguna p);

// 1. insert
// I.S. : root terdefinisi (boleh kosong), p pengguna yang sudah ada di MLL
// F.S. : node dengan key id pengguna p masuk ke tree sesuai aturan BST
void insertBST(adrNode &root, adrPengguna p);

// 2. search
// I.S. : root terdefinisi, key terdefinisi
// F.S. : mengembalikan node dengan key yang dicari, nullptr jika tidak ada
adrNode searchBST(adrNode root, int key);

// 3. delete (daun, satu anak, dua anak)
// I.S. : root terdefinisi, key terdefinisi
// F.S. : node dengan key terhapus dari tree, data pengguna di MLL tidak ikut terhapus
void deleteBST(adrNode &root, int key);

// 4. traversal
// I.S. : root terdefinisi
// F.S. : node tampil urut kiri - akar - kanan
void inOrder(adrNode root);

// I.S. : root terdefinisi
// F.S. : node tampil urut akar - kiri - kanan
void preOrder(adrNode root);

// I.S. : root terdefinisi
// F.S. : node tampil urut kiri - kanan - akar
void postOrder(adrNode root);

// 5. min, max, tinggi, jumlah node
// I.S. : root terdefinisi
// F.S. : mengembalikan node dengan key terkecil, nullptr jika tree kosong
adrNode minBST(adrNode root);

// I.S. : root terdefinisi
// F.S. : mengembalikan node dengan key terbesar, nullptr jika tree kosong
adrNode maxBST(adrNode root);

// I.S. : root terdefinisi
// F.S. : mengembalikan tinggi tree (tree kosong = 0, satu node = 1)
int tinggiBST(adrNode root);

// I.S. : root terdefinisi
// F.S. : mengembalikan banyak node di tree
int jumlahNodeBST(adrNode root);

// I.S. : root terdefinisi
// F.S. : nilai minimum, maksimum, tinggi, dan jumlah node tampil di layar
void tampilInfoBST(adrNode root);

// cari profil dan daftar bacaan (dipisah) berdasarkan id pengguna
// I.S. : root terdefinisi, idUser terdefinisi
// F.S. : profil pengguna dengan id idUser tampil beserta jumlah profil pengguna
void tampilProfilBST(adrNode root, int idUser);

// I.S. : root terdefinisi, idUser terdefinisi
// F.S. : daftar bacaan pengguna dengan id idUser tampil beserta jumlah buku yang sudah dibaca
void tampilBacaanBST(adrNode root, int idUser);

#endif // BST_H_INCLUDED
