#include "bst_pasien.h"

/* I.S. : BSTPasien T sembarang.
   F.S. : T terinisialisasi sebagai BST kosong (T.root == nullptr). */
void createBST(BSTPasien &T) {
    T.root = nullptr;
}

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan true jika T kosong, false jika tidak. */
bool isEmptyBST(BSTPasien T) {
    return (T.root == nullptr);
}

/* I.S. : idPasien dan refPasien terdefinisi.
   F.S. : Mengembalikan alamat NodeBST baru dengan left == nullptr dan right == nullptr. */
adrBST alokasiBST(string idPasien, adrPasien refPasien) {
    adrBST p = new NodeBST;
    p->idPasien = idPasien;
    p->refPasien = refPasien;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

/* I.S. : p menunjuk NodeBST yang valid atau nullptr.
   F.S. : Memori node BST dibebaskan dan p menjadi nullptr. */
void dealokasiBST(adrBST &p) {
    if (p != nullptr) {
        p->refPasien = nullptr;
        p->left = nullptr;
        p->right = nullptr;
        delete p;
        p = nullptr;
    }
}

/* I.S. : node menunjuk subtree BST, idPasien dan refPasien terdefinisi.
   F.S. : Node disisipkan secara rekursif jika belum ada (berhasil = true). */
static void insertBSTRec(adrBST &node, string idPasien, adrPasien refPasien, bool &berhasil) {
    if (node == nullptr) {
        node = alokasiBST(idPasien, refPasien);
        berhasil = true;
    } else if (idPasien < node->idPasien) {
        insertBSTRec(node->left, idPasien, refPasien, berhasil);
    } else if (idPasien > node->idPasien) {
        insertBSTRec(node->right, idPasien, refPasien, berhasil);
    } else {
        berhasil = false;
    }
}

/* I.S. : T, idPasien, dan refPasien terdefinisi.
   F.S. : Jika idPasien belum ada di T, node disisipkan (berhasil = true); jika duplikat, berhasil = false. */
void insertBST(BSTPasien &T, string idPasien, adrPasien refPasien, bool &berhasil) {
    berhasil = false;
    insertBSTRec(T.root, idPasien, refPasien, berhasil);
}

/* I.S. : node adalah akar subtree BST, idPasien terdefinisi.
   F.S. : Mengembalikan alamat node jika ditemukan di subtree, atau nullptr jika tidak. */
static adrBST searchBSTRec(adrBST node, string idPasien) {
    adrBST hasil = nullptr;
    if (node != nullptr) {
        if (idPasien == node->idPasien) {
            hasil = node;
        } else if (idPasien < node->idPasien) {
            hasil = searchBSTRec(node->left, idPasien);
        } else {
            hasil = searchBSTRec(node->right, idPasien);
        }
    }
    return hasil;
}

/* I.S. : T dan idPasien terdefinisi.
   F.S. : Mengembalikan alamat NodeBST jika ditemukan, atau nullptr jika tidak ada. */
adrBST searchBST(BSTPasien T, string idPasien) {
    return searchBSTRec(T.root, idPasien);
}

/* I.S. : node adalah akar subtree BST.
   F.S. : Mengembalikan alamat node dengan key terkecil pada subtree tersebut. */
static adrBST findMinNode(adrBST node) {
    adrBST hasil = nullptr;
    if (node != nullptr) {
        if (node->left == nullptr) {
            hasil = node;
        } else {
            hasil = findMinNode(node->left);
        }
    }
    return hasil;
}

/* I.S. : node adalah akar subtree BST.
   F.S. : Mengembalikan alamat node dengan key terbesar pada subtree tersebut. */
static adrBST findMaxNode(adrBST node) {
    adrBST hasil = nullptr;
    if (node != nullptr) {
        if (node->right == nullptr) {
            hasil = node;
        } else {
            hasil = findMaxNode(node->right);
        }
    }
    return hasil;
}

/* I.S. : node adalah pointer subtree BST, idPasien terdefinisi.
   F.S. : Node dengan key idPasien dihapus sesuai kasus (1=daun, 2=satu anak, 3=dua anak). */
static void deleteBSTRec(adrBST &node, string idPasien, int &kasusHapus, bool &berhasil) {
    if (node == nullptr) {
        kasusHapus = 0;
        berhasil = false;
    } else if (idPasien < node->idPasien) {
        deleteBSTRec(node->left, idPasien, kasusHapus, berhasil);
    } else if (idPasien > node->idPasien) {
        deleteBSTRec(node->right, idPasien, kasusHapus, berhasil);
    } else {
        berhasil = true;
        if (node->left == nullptr && node->right == nullptr) {
            kasusHapus = 1;
            adrBST temp = node;
            node = nullptr;
            dealokasiBST(temp);
        } else if (node->left == nullptr) {
            kasusHapus = 2;
            adrBST temp = node;
            node = node->right;
            dealokasiBST(temp);
        } else if (node->right == nullptr) {
            kasusHapus = 2;
            adrBST temp = node;
            node = node->left;
            dealokasiBST(temp);
        } else {
            kasusHapus = 3;
            adrBST successor = findMinNode(node->right);
            node->idPasien = successor->idPasien;
            node->refPasien = successor->refPasien;
            int dummyKasus = 0;
            bool dummyOk = false;
            deleteBSTRec(node->right, successor->idPasien, dummyKasus, dummyOk);
        }
    }
}

/* I.S. : T dan idPasien terdefinisi.
   F.S. : Node dengan idPasien dihapus dari BST (kasusHapus: 1=daun, 2=satu anak, 3=dua anak, 0=tidak ada). */
void deleteBST(BSTPasien &T, string idPasien, int &kasusHapus, bool &berhasil) {
    kasusHapus = 0;
    berhasil = false;
    deleteBSTRec(T.root, idPasien, kasusHapus, berhasil);
}

/* I.S. : node menunjuk node BST valid, nomor adalah penghitung baris.
   F.S. : Data node BST (dan nama pasien jika terhubung ke MLL) dicetak ke layar. */
static void cetakSatuNodeBST(adrBST node, int &nomor) {
    cout << "  " << nomor << ". " << node->idPasien;
    if (node->refPasien != nullptr) {
        cout << " - " << node->refPasien->info.nama << " (" << node->refPasien->info.usia << " th)";
    } else {
        cout << " - (Tanpa ref MLL)";
    }
    cout << endl;
    nomor = nomor + 1;
}

/* I.S. : node akar subtree, nomor terdefinisi.
   F.S. : Subtree dicetak secara In-Order. */
static void inOrderRec(adrBST node, int &nomor) {
    if (node != nullptr) {
        inOrderRec(node->left, nomor);
        cetakSatuNodeBST(node, nomor);
        inOrderRec(node->right, nomor);
    }
}

/* I.S. : node akar subtree, nomor terdefinisi.
   F.S. : Subtree dicetak secara Pre-Order. */
static void preOrderRec(adrBST node, int &nomor) {
    if (node != nullptr) {
        cetakSatuNodeBST(node, nomor);
        preOrderRec(node->left, nomor);
        preOrderRec(node->right, nomor);
    }
}

/* I.S. : node akar subtree, nomor terdefinisi.
   F.S. : Subtree dicetak secara Post-Order. */
static void postOrderRec(adrBST node, int &nomor) {
    if (node != nullptr) {
        postOrderRec(node->left, nomor);
        postOrderRec(node->right, nomor);
        cetakSatuNodeBST(node, nomor);
    }
}

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal In-Order (Left - Root - Right). */
void inOrderBST(BSTPasien T) {
    if (isEmptyBST(T)) {
        cout << "  [!] BST Pasien masih kosong." << endl;
    } else {
        cout << "  === Traversal In-Order BST ===" << endl;
        int nomor = 1;
        inOrderRec(T.root, nomor);
    }
}

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal Pre-Order (Root - Left - Right). */
void preOrderBST(BSTPasien T) {
    if (isEmptyBST(T)) {
        cout << "  [!] BST Pasien masih kosong." << endl;
    } else {
        cout << "  === Traversal Pre-Order BST ===" << endl;
        int nomor = 1;
        preOrderRec(T.root, nomor);
    }
}

/* I.S. : T terdefinisi.
   F.S. : Menampilkan traversal Post-Order (Left - Right - Root). */
void postOrderBST(BSTPasien T) {
    if (isEmptyBST(T)) {
        cout << "  [!] BST Pasien masih kosong." << endl;
    } else {
        cout << "  === Traversal Post-Order BST ===" << endl;
        int nomor = 1;
        postOrderRec(T.root, nomor);
    }
}

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan alamat node key terkecil, atau nullptr jika T kosong. */
adrBST findMinBST(BSTPasien T) {
    return findMinNode(T.root);
}

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan alamat node key terbesar, atau nullptr jika T kosong. */
adrBST findMaxBST(BSTPasien T) {
    return findMaxNode(T.root);
}

/* I.S. : node akar subtree BST.
   F.S. : Mengembalikan tinggi subtree BST. */
static int heightBSTRec(adrBST node) {
    int tinggi = 0;
    if (node != nullptr) {
        int kiri = heightBSTRec(node->left);
        int kanan = heightBSTRec(node->right);
        tinggi = 1 + (kiri > kanan ? kiri : kanan);
    }
    return tinggi;
}

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan tinggi pohon BST (0 jika kosong, 1 jika hanya root). */
int heightBST(BSTPasien T) {
    return heightBSTRec(T.root);
}

/* I.S. : node akar subtree BST.
   F.S. : Mengembalikan jumlah node dalam subtree BST. */
static int countNodesBSTRec(adrBST node) {
    int jumlah = 0;
    if (node != nullptr) {
        jumlah = 1 + countNodesBSTRec(node->left) + countNodesBSTRec(node->right);
    }
    return jumlah;
}

/* I.S. : T terdefinisi.
   F.S. : Mengembalikan jumlah total node di dalam BST T. */
int countNodesBST(BSTPasien T) {
    return countNodesBSTRec(T.root);
}

/* I.S. : node akar subtree BST, level dan labelCabang terdefinisi.
   F.S. : Mencetak visualisasi hierarki subtree secara rekursif. */
static void printStructureRec(adrBST node, int level, string labelCabang) {
    if (node != nullptr) {
        cout << "  ";
        int i = 0;
        while (i < level) {
            cout << "    ";
            i = i + 1;
        }
        cout << labelCabang << node->idPasien;
        if (node->refPasien != nullptr) {
            cout << " [" << node->refPasien->info.nama << "]";
        }
        cout << endl;
        printStructureRec(node->left, level + 1, "L|-- ");
        printStructureRec(node->right, level + 1, "R|-- ");
    }
}

/* I.S. : T terdefinisi.
   F.S. : Menampilkan struktur hierarki pohon BST ke layar. */
void printStructureBST(BSTPasien T) {
    if (isEmptyBST(T)) {
        cout << "  [!] BST Pasien masih kosong." << endl;
    } else {
        cout << "  Struktur Pohon BST (Root -> L: Left, R: Right):" << endl;
        printStructureRec(T.root, 0, "Root: ");
    }
}

/* I.S. : node akar subtree BST.
   F.S. : Seluruh node pada subtree didealokasi secara post-order. */
static void clearBSTRec(adrBST &node) {
    if (node != nullptr) {
        clearBSTRec(node->left);
        clearBSTRec(node->right);
        dealokasiBST(node);
    }
}

/* I.S. : T terdefinisi.
   F.S. : Seluruh node pada BST T didealokasi hingga T kosong. */
void clearBST(BSTPasien &T) {
    clearBSTRec(T.root);
}
