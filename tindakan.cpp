#include "tindakan.h"

/* I.S. : ListTindakan L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListTindakan(ListTindakan &L) {
    L.first = nullptr;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyTindakan(ListTindakan L) {
    return (L.first == nullptr);
}

/* I.S. : Data tindakan medis x terdefinisi.
   F.S. : Mengembalikan alamat elemen baru berisi info x dan next == nullptr. */
adrTindakan alokasiTindakan(TindakanMedis x) {
    adrTindakan p = new ElmTindakan;
    p->info = x;
    p->next = nullptr;
    return p;
}

/* I.S. : p menunjuk ke node ElmTindakan yang valid atau nullptr.
   F.S. : Memori node yang ditunjuk p dibebaskan dan p menjadi nullptr. */
void dealokasiTindakan(adrTindakan &p) {
    if (p != nullptr) {
        delete p;
        p = nullptr;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListTindakan L (Insert First). */
void insertFirstTindakan(ListTindakan &L, adrTindakan p) {
    if (p != nullptr) {
        p->next = L.first;
        L.first = p;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListTindakan L (Insert Last). */
void insertLastTindakan(ListTindakan &L, adrTindakan p) {
    if (p != nullptr) {
        p->next = nullptr;
        if (isEmptyTindakan(L)) {
            L.first = p;
        } else {
            adrTindakan q = L.first;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = p;
        }
    }
}

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterTindakan(ListTindakan &L, adrTindakan prec, adrTindakan p) {
    if (L.first != nullptr && prec != nullptr && p != nullptr) {
        p->next = prec->next;
        prec->next = p;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstTindakan(ListTindakan &L, adrTindakan &p) {
    p = nullptr;
    if (!isEmptyTindakan(L)) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastTindakan(ListTindakan &L, adrTindakan &p) {
    p = nullptr;
    if (!isEmptyTindakan(L)) {
        if (L.first->next == nullptr) {
            p = L.first;
            L.first = nullptr;
        } else {
            adrTindakan q = L.first;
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
void deleteAfterTindakan(ListTindakan &L, adrTindakan prec, adrTindakan &p) {
    p = nullptr;
    if (!isEmptyTindakan(L) && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Node dengan kodeTindakan dihapus dan didealokasi (berhasil = true jika ada). */
void deleteTindakanByKode(ListTindakan &L, string kodeTindakan, bool &berhasil) {
    berhasil = false;
    if (!isEmptyTindakan(L)) {
        adrTindakan pHapus = nullptr;
        if (L.first->info.kodeTindakan == kodeTindakan) {
            deleteFirstTindakan(L, pHapus);
            dealokasiTindakan(pHapus);
            berhasil = true;
        } else {
            adrTindakan prec = L.first;
            bool ketemu = false;
            while (prec->next != nullptr && !ketemu) {
                if (prec->next->info.kodeTindakan == kodeTindakan) {
                    ketemu = true;
                } else {
                    prec = prec->next;
                }
            }
            if (ketemu) {
                deleteAfterTindakan(L, prec, pHapus);
                dealokasiTindakan(pHapus);
                berhasil = true;
            }
        }
    }
}

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan alamat node tindakan jika ditemukan, atau nullptr jika tidak ada. */
adrTindakan findTindakan(ListTindakan L, string kodeTindakan) {
    adrTindakan p = L.first;
    bool ketemu = false;
    while (p != nullptr && !ketemu) {
        if (p->info.kodeTindakan == kodeTindakan) {
            ketemu = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node tindakan pada L. */
int countTindakan(ListTindakan L) {
    int total = 0;
    adrTindakan p = L.first;
    while (p != nullptr) {
        total = total + 1;
        p = p->next;
    }
    return total;
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh data tindakan medis pada L ditampilkan ke layar. */
void printListTindakan(ListTindakan L) {
    if (isEmptyTindakan(L)) {
        cout << "  [!] Katalog tindakan medis masih kosong." << endl;
    } else {
        cout << "  === DAFTAR TINDAKAN MEDIS ===" << endl;
        cout << fixed;
        cout.precision(0);
        adrTindakan p = L.first;
        int no = 1;
        while (p != nullptr) {
            cout << "  " << no << ". [" << p->info.kodeTindakan << "] " << p->info.namaTindakan
                 << " | Kategori: " << p->info.kategori
                 << " | Tarif Dasar: Rp " << p->info.tarifDasar << endl;
            p = p->next;
            no = no + 1;
        }
        cout << "  Total tindakan: " << (no - 1) << endl;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListTindakan(ListTindakan &L) {
    adrTindakan p = nullptr;
    while (!isEmptyTindakan(L)) {
        deleteFirstTindakan(L, p);
        dealokasiTindakan(p);
    }
}
