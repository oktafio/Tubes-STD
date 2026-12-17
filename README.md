# Sistem GoodReads dan Buku (MLL-01 + BST)

Proyek mata kuliah Struktur Data untuk **Topik 20 — GoodReads dan Buku (MLL-01)** yang menggabungkan struktur data **Multi Linked-List (model MLL-01)** dan **Binary Search Tree (BST)**.

## Struktur File
- `mll.h` & `mll.cpp`: Struktur data dan operasi untuk parent (`Pengguna`), child (`Buku`), serta list relasi bacaan di dalam parent.
- `bst.h` & `bst.cpp`: Struktur data dan operasi BST dengan key `idUser` untuk pencarian profil, daftar bacaan, traversal (`inOrder`, `preOrder`, `postOrder`), dan statistik tree.
- `dummy.h` & `dummy.cpp`: Data dummy pengguna, buku, dan relasi bacaan.
- `main.cpp`: Antarmuka menu interaktif berbasis konsol.

## Fitur Utama
- **MLL**: Tambah data pengguna, buku, dan relasi bacaan; hapus relasi, buku, atau pengguna; cari data dan cek relasi; tampilkan data dan hitung jumlah elemen.
- **BST**: Insert, search, delete (daun, satu anak, dua anak), traversal, serta info nilai minimum, maksimum, tinggi, dan jumlah node.
- **Fungsionalitas Khusus Topik 20**:
  1. Pola irisan bacaan antar pengguna (pengguna yang membaca Buku X juga membaca Buku Y).
  2. Genre paling populer pada bulan tertentu.
  3. Rata-rata rating sebuah buku dari pengguna yang mengulasnya.
  4. Rata-rata waktu penyelesaian baca oleh pengguna untuk buku tertentu.
