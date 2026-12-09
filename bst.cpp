#include "bst.h"

void createBST(adrNode &root) {
    // I.S. : root sembarang
    // F.S. : tree kosong (root = nullptr)
    root = nullptr;
}

adrNode allocateNode(adrPengguna p) {
    // I.S. : p pengguna yang sudah ada di MLL
    // F.S. : mengembalikan node baru dengan key = id pengguna p
    adrNode n = new nodeBST;
    n->key = p->info.idUser;
    n->data = p;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

void insertBST(adrNode &root, adrPengguna p) {
    // I.S. : root terdefinisi (boleh kosong), p pengguna yang sudah ada di MLL
    // F.S. : node dengan key id pengguna p masuk ke tree sesuai aturan BST,
    //        jika key sudah ada maka tree tidak berubah
    if (root == nullptr) {
        root = allocateNode(p);
    } else if (p->info.idUser < root->key) {
        insertBST(root->left, p);
    } else if (p->info.idUser > root->key) {
        insertBST(root->right, p);
    } else {
        cout << "id pengguna " << p->info.idUser << " sudah ada di tree" << endl;
    }
}

adrNode searchBST(adrNode root, int key) {
    // I.S. : root terdefinisi
    // F.S. : mengembalikan node dengan key yang dicari, nullptr jika tidak ada
    adrNode hasil = nullptr;
    if (root != nullptr) {
        if (key == root->key) {
            hasil = root;
        } else if (key < root->key) {
            hasil = searchBST(root->left, key);
        } else {
            hasil = searchBST(root->right, key);
        }
    }
    return hasil;
}

void deleteBST(adrNode &root, int key) {
    // I.S. : root terdefinisi
    // F.S. : node dengan key terhapus dari tree (kasus daun, satu anak, dua anak),
    //        jika key tidak ada maka tree tidak berubah.
    //        data pengguna di MLL tidak ikut terhapus
    if (root != nullptr) {
        if (key < root->key) {
            deleteBST(root->left, key);
        } else if (key > root->key) {
            deleteBST(root->right, key);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                // kasus daun
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                // satu anak (kanan)
                adrNode hapus = root;
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                // satu anak (kiri)
                adrNode hapus = root;
                root = root->left;
                delete hapus;
            } else {
                // dua anak: diganti dengan node terkecil di subtree kanan
                adrNode pengganti = minBST(root->right);
                root->key = pengganti->key;
                root->data = pengganti->data;
                deleteBST(root->right, pengganti->key);
            }
        }
    }
}

void inOrder(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : node tampil urut kiri - akar - kanan
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->data->info.nama << "(ID " << root->key << ") ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : node tampil urut akar - kiri - kanan
    if (root != nullptr) {
        cout << root->data->info.nama << "(ID " << root->key << ") ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : node tampil urut kiri - kanan - akar
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->data->info.nama << "(ID " << root->key << ") ";
    }
}

adrNode minBST(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : mengembalikan node dengan key terkecil, nullptr jika tree kosong
    adrNode p = root;
    if (p != nullptr) {
        while (p->left != nullptr) {
            p = p->left;
        }
    }
    return p;
}

adrNode maxBST(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : mengembalikan node dengan key terbesar, nullptr jika tree kosong
    adrNode p = root;
    if (p != nullptr) {
        while (p->right != nullptr) {
            p = p->right;
        }
    }
    return p;
}

int tinggiBST(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : mengembalikan tinggi tree (tree kosong = 0, satu node = 1)
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = tinggiBST(root->left);
        int kanan = tinggiBST(root->right);
        if (kiri > kanan) {
            tinggi = kiri + 1;
        } else {
            tinggi = kanan + 1;
        }
    }
    return tinggi;
}

int jumlahNodeBST(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : mengembalikan banyak node di tree
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return jumlah;
}

void tampilInfoBST(adrNode root) {
    // I.S. : root terdefinisi
    // F.S. : nilai minimum, maksimum, tinggi, dan jumlah node tampil di layar
    if (root == nullptr) {
        cout << "tree kosong" << endl;
    } else {
        adrNode mn = minBST(root);
        adrNode mx = maxBST(root);
        cout << "key minimum: " << mn->key << " (" << mn->data->info.nama << ")" << endl;
        cout << "key maksimum: " << mx->key << " (" << mx->data->info.nama << ")" << endl;
        cout << "tinggi pohon: " << tinggiBST(root) << endl;
        cout << "jumlah node: " << jumlahNodeBST(root) << endl;
    }
}

void tampilProfilBST(adrNode root, int idUser) {
    // I.S. : root terdefinisi
    // F.S. : profil pengguna dengan id idUser tampil beserta jumlah profil pengguna,
    //        jika tidak ketemu tampil pesan
    adrNode n = searchBST(root, idUser);
    if (n != nullptr) {
        tampilProfil(n->data);
        cout << "jumlah profil pengguna: " << jumlahNodeBST(root) << endl;
    } else {
        cout << "pengguna dengan id " << idUser << " tidak ditemukan" << endl;
    }
}

void tampilBacaanBST(adrNode root, int idUser) {
    // I.S. : root terdefinisi
    // F.S. : daftar bacaan pengguna dengan id idUser tampil beserta jumlah buku yang sudah dibaca,
    //        jika tidak ketemu tampil pesan
    adrNode n = searchBST(root, idUser);
    if (n != nullptr) {
        tampilBacaan(n->data);
    } else {
        cout << "pengguna dengan id " << idUser << " tidak ditemukan" << endl;
    }
}
