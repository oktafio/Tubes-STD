#ifndef DUMMY_H_INCLUDED
#define DUMMY_H_INCLUDED

#include "bst.h"

const int JML_DUMMY_PENGGUNA = 4;
const int JML_DUMMY_BUKU = 10;
const int JML_DUMMY_RELASI = 36;

// I.S. : LP dan root terdefinisi (boleh kosong), idUser terdefinisi
// F.S. : pengguna dengan id idUser dari data dummy ditambahkan ke LP dan BST
void inputDummyPengguna(ListPengguna &LP, adrNode &root, int idUser);

// I.S. : LB terdefinisi (boleh kosong), idBuku terdefinisi
// F.S. : buku dengan id idBuku dari data dummy ditambahkan ke LB
void inputDummyBuku(ListBuku &LB, int idBuku);

// I.S. : LP dan LB terdefinisi, idUser terdefinisi
// F.S. : seluruh data bacaan (relasi) milik pengguna idUser dari data dummy ditambahkan ke LP
void inputDummyRelasi(ListPengguna &LP, ListBuku LB, int idUser);

#endif // DUMMY_H_INCLUDED
