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

void createBST(adrNode &root);
adrNode allocateNode(adrPengguna p);

// 1. insert
void insertBST(adrNode &root, adrPengguna p);

// 2. search
adrNode searchBST(adrNode root, int key);

// 3. delete (daun, satu anak, dua anak)
void deleteBST(adrNode &root, int key);

// 4. traversal
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);

// 5. min, max, tinggi, jumlah node
adrNode minBST(adrNode root);
adrNode maxBST(adrNode root);
int tinggiBST(adrNode root);
int jumlahNodeBST(adrNode root);
void tampilInfoBST(adrNode root);

// cari profil dan daftar bacaan (dipisah) berdasarkan id pengguna
void tampilProfilBST(adrNode root, int idUser);
void tampilBacaanBST(adrNode root, int idUser);

#endif // BST_H_INCLUDED
