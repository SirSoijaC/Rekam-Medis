#ifndef TINDAKAN_H
#define TINDAKAN_H

#include <iostream>
using namespace std;

/*
 * ADT List Tindakan Medis (Child - Single Linked List, Insert Last)
 */

struct TindakanMedis {
    string kodeTindakan;
    string namaTindakan;
    double tarifDasar;
    string kategori;
};

typedef struct ElmTindakan *adrTindakan;

struct ElmTindakan {
    TindakanMedis info;
    adrTindakan next;
};

struct ListTindakan {
    adrTindakan first;
};

/* I.S. : ListTindakan L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListTindakan(ListTindakan &L);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyTindakan(ListTindakan L);

/* I.S. : Data tindakan medis x terdefinisi.
   F.S. : Mengembalikan alamat elemen baru berisi info x dan next == nullptr. */
adrTindakan alokasiTindakan(TindakanMedis x);

/* I.S. : p menunjuk ke node ElmTindakan yang valid atau nullptr.
   F.S. : Memori node yang ditunjuk p dibebaskan dan p menjadi nullptr. */
void dealokasiTindakan(adrTindakan &p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListTindakan L (Insert First). */
void insertFirstTindakan(ListTindakan &L, adrTindakan p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListTindakan L (Insert Last). */
void insertLastTindakan(ListTindakan &L, adrTindakan p);

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterTindakan(ListTindakan &L, adrTindakan prec, adrTindakan p);

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstTindakan(ListTindakan &L, adrTindakan &p);

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastTindakan(ListTindakan &L, adrTindakan &p);

/* I.S. : L terdefinisi, prec memiliki elemen sesudahnya.
   F.S. : Elemen setelah prec dilepas dari L ke p (nullptr jika tidak ada). */
void deleteAfterTindakan(ListTindakan &L, adrTindakan prec, adrTindakan &p);

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Node dengan kodeTindakan dihapus dan didealokasi (berhasil = true jika ada). */
void deleteTindakanByKode(ListTindakan &L, string kodeTindakan, bool &berhasil);

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan alamat node tindakan jika ditemukan, atau nullptr jika tidak ada. */
adrTindakan findTindakan(ListTindakan L, string kodeTindakan);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node tindakan pada L. */
int countTindakan(ListTindakan L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh data tindakan medis pada L ditampilkan ke layar. */
void printListTindakan(ListTindakan L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListTindakan(ListTindakan &L);

#endif
