#ifndef PASIEN_H
#define PASIEN_H

#include <iostream>
using namespace std;

/*
 * ADT List Pasien (Parent - Single Linked List, Insert First)
 */

struct Pasien {
    string idPasien;
    string nama;
    int usia;
    string alamat;
};

typedef struct ElmPasien *adrPasien;

struct ElmPasien {
    Pasien info;
    adrPasien next;
};

struct ListPasien {
    adrPasien first;
};

/* I.S. : ListPasien L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListPasien(ListPasien &L);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyPasien(ListPasien L);

/* I.S. : Data pasien x terdefinisi.
   F.S. : Mengembalikan alamat elemen baru berisi info x dan next == nullptr. */
adrPasien alokasiPasien(Pasien x);

/* I.S. : p menunjuk ke node ElmPasien yang valid atau nullptr.
   F.S. : Memori node yang ditunjuk p dibebaskan dan p menjadi nullptr. */
void dealokasiPasien(adrPasien &p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListPasien L (Insert First). */
void insertFirstPasien(ListPasien &L, adrPasien p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListPasien L (Insert Last). */
void insertLastPasien(ListPasien &L, adrPasien p);

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterPasien(ListPasien &L, adrPasien prec, adrPasien p);

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstPasien(ListPasien &L, adrPasien &p);

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastPasien(ListPasien &L, adrPasien &p);

/* I.S. : L terdefinisi, prec memiliki elemen sesudahnya.
   F.S. : Elemen setelah prec dilepas dari L ke p (nullptr jika tidak ada). */
void deleteAfterPasien(ListPasien &L, adrPasien prec, adrPasien &p);

/* I.S. : L terdefinisi, idPasien terdefinisi.
   F.S. : Node dengan idPasien dihapus dan didealokasi (berhasil = true jika ada). */
void deletePasienById(ListPasien &L, string idPasien, bool &berhasil);

/* I.S. : L dan idPasien terdefinisi.
   F.S. : Mengembalikan alamat node pasien jika ditemukan, atau nullptr jika tidak ada. */
adrPasien findPasien(ListPasien L, string idPasien);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node pasien pada L. */
int countPasien(ListPasien L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh data pasien pada L ditampilkan ke layar. */
void printListPasien(ListPasien L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListPasien(ListPasien &L);

#endif
