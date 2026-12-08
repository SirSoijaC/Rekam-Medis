#include "pasien.h"

/* I.S. : ListPasien L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListPasien(ListPasien &L) {
    L.first = nullptr;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyPasien(ListPasien L) {
    return (L.first == nullptr);
}

/* I.S. : Data pasien x terdefinisi.
   F.S. : Mengembalikan alamat elemen baru berisi info x dan next == nullptr. */
adrPasien alokasiPasien(Pasien x) {
    adrPasien p = new ElmPasien;
    p->info = x;
    p->next = nullptr;
    return p;
}

/* I.S. : p menunjuk ke node ElmPasien yang valid atau nullptr.
   F.S. : Memori node yang ditunjuk p dibebaskan dan p menjadi nullptr. */
void dealokasiPasien(adrPasien &p) {
    if (p != nullptr) {
        delete p;
        p = nullptr;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListPasien L (Insert First). */
void insertFirstPasien(ListPasien &L, adrPasien p) {
    if (p != nullptr) {
        p->next = L.first;
        L.first = p;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListPasien L (Insert Last). */
void insertLastPasien(ListPasien &L, adrPasien p) {
    if (p != nullptr) {
        p->next = nullptr;
        if (isEmptyPasien(L)) {
            L.first = p;
        } else {
            adrPasien q = L.first;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = p;
        }
    }
}

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterPasien(ListPasien &L, adrPasien prec, adrPasien p) {
    if (L.first != nullptr && prec != nullptr && p != nullptr) {
        p->next = prec->next;
        prec->next = p;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstPasien(ListPasien &L, adrPasien &p) {
    p = nullptr;
    if (!isEmptyPasien(L)) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastPasien(ListPasien &L, adrPasien &p) {
    p = nullptr;
    if (!isEmptyPasien(L)) {
        if (L.first->next == nullptr) {
            p = L.first;
            L.first = nullptr;
        } else {
            adrPasien q = L.first;
            while (q->next->next != nullptr) {
                q = q->next;
            }
            p = q->next;
            q->next = nullptr;
        }
    }
}

/* I.S. : L terdefinisi, prec memiliki elemen sesudahnya.
   F.S. : Elemen setelah prec dilepas dari L ke p (nullptr jika tidak ada). */
void deleteAfterPasien(ListPasien &L, adrPasien prec, adrPasien &p) {
    p = nullptr;
    if (!isEmptyPasien(L) && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L terdefinisi, idPasien terdefinisi.
   F.S. : Node dengan idPasien dihapus dan didealokasi (berhasil = true jika ada). */
void deletePasienById(ListPasien &L, string idPasien, bool &berhasil) {
    berhasil = false;
    if (!isEmptyPasien(L)) {
        adrPasien pHapus = nullptr;
        if (L.first->info.idPasien == idPasien) {
            deleteFirstPasien(L, pHapus);
            dealokasiPasien(pHapus);
            berhasil = true;
        } else {
            adrPasien prec = L.first;
            bool ketemu = false;
            while (prec->next != nullptr && !ketemu) {
                if (prec->next->info.idPasien == idPasien) {
                    ketemu = true;
                } else {
                    prec = prec->next;
                }
            }
            if (ketemu) {
                deleteAfterPasien(L, prec, pHapus);
                dealokasiPasien(pHapus);
                berhasil = true;
            }
        }
    }
}

/* I.S. : L dan idPasien terdefinisi.
   F.S. : Mengembalikan alamat node pasien jika ditemukan, atau nullptr jika tidak ada. */
adrPasien findPasien(ListPasien L, string idPasien) {
    adrPasien p = L.first;
    bool ketemu = false;
    while (p != nullptr && !ketemu) {
        if (p->info.idPasien == idPasien) {
            ketemu = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node pasien pada L. */
int countPasien(ListPasien L) {
    int total = 0;
    adrPasien p = L.first;
    while (p != nullptr) {
        total = total + 1;
        p = p->next;
    }
    return total;
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh data pasien pada L ditampilkan ke layar. */
void printListPasien(ListPasien L) {
    if (isEmptyPasien(L)) {
        cout << "  [!] Data pasien masih kosong." << endl;
    } else {
        cout << "  === DAFTAR PASIEN ===" << endl;
        adrPasien p = L.first;
        int no = 1;
        while (p != nullptr) {
            cout << "  " << no << ". [" << p->info.idPasien << "] " << p->info.nama
                 << " | Usia: " << p->info.usia << " th"
                 << " | Alamat: " << p->info.alamat << endl;
            p = p->next;
            no = no + 1;
        }
        cout << "  Total pasien: " << (no - 1) << endl;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListPasien(ListPasien &L) {
    adrPasien p = nullptr;
    while (!isEmptyPasien(L)) {
        deleteFirstPasien(L, p);
        dealokasiPasien(p);
    }
}
