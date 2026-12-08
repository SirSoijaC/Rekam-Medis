#ifndef BST_PASIEN_H
#define BST_PASIEN_H

#include <iostream>
#include "pasien.h"
using namespace std;

/*
 * ADT Binary Search Tree (BST) Pasien
 * Key: idPasien, menyimpan pointer referensi ke node pasien pada ListPasien.
 */

typedef struct NodeBST *adrBST;

struct NodeBST {
    string idPasien;
    adrPasien refPasien;
    adrBST left;
    adrBST right;
};

struct BSTPasien {
    adrBST root;
};

/* I.S. : BSTPasien T sembarang.
   F.S. : T terinisialisasi sebagai BST kosong (T.root == nullptr). */
void createBST(BSTPasien &T);

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan true jika T kosong, false jika tidak. */
bool isEmptyBST(BSTPasien T);

/* I.S. : idPasien dan refPasien terdefinisi.
   F.S. : Mengembalikan alamat NodeBST baru dengan left == nullptr dan right == nullptr. */
adrBST alokasiBST(string idPasien, adrPasien refPasien);

/* I.S. : p menunjuk NodeBST yang valid atau nullptr.
   F.S. : Memori node BST dibebaskan dan p menjadi nullptr. */
void dealokasiBST(adrBST &p);

/* I.S. : T, idPasien, dan refPasien terdefinisi.
   F.S. : Jika idPasien belum ada di T, node disisipkan (berhasil = true); jika duplikat, berhasil = false. */
void insertBST(BSTPasien &T, string idPasien, adrPasien refPasien, bool &berhasil);

/* I.S. : T dan idPasien terdefinisi.
   F.S. : Mengembalikan alamat NodeBST jika ditemukan, atau nullptr jika tidak ada. */
adrBST searchBST(BSTPasien T, string idPasien);

/* I.S. : T dan idPasien terdefinisi.
   F.S. : Node dengan idPasien dihapus dari BST (kasusHapus: 1=daun, 2=satu anak, 3=dua anak, 0=tidak ada). */
void deleteBST(BSTPasien &T, string idPasien, int &kasusHapus, bool &berhasil);

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal In-Order (Left - Root - Right). */
void inOrderBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal Pre-Order (Root - Left - Right). */
void preOrderBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal Post-Order (Left - Right - Root). */
void postOrderBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan alamat node key terkecil, atau nullptr jika T kosong. */
adrBST findMinBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan alamat node key terbesar, atau nullptr jika T kosong. */
adrBST findMaxBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan tinggi pohon BST (0 jika kosong, 1 jika hanya root). */
int heightBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan jumlah total node di dalam BST T. */
int countNodesBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Menampilkan struktur hierarki pohon BST ke layar. */
void printStructureBST(BSTPasien T);

/* I.S. : T terdefinisi.
   F.S. : Seluruh node pada BST T didealokasi hingga T kosong. */
void clearBST(BSTPasien &T);

#endif
