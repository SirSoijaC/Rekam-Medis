#ifndef REKAM_TINDAKAN_H
#define REKAM_TINDAKAN_H

#include <iostream>
#include "pasien.h"
#include "tindakan.h"
#include "bst_pasien.h"
using namespace std;

/*
 * ADT List Rekam Tindakan (Relation - MLL-02, Insert Last)
 * Berdiri terpisah dari ListPasien dan ListTindakan; penghubung via idPasien & kodeTindakan.
 */

struct RekamTindakan {
    string idRekam;
    string idPasien;
    string kodeTindakan;
    string tanggalTindakan;
    string idDokter;
    string catatanHasil;
    double biayaAktual;
};

typedef struct ElmRekam *adrRekam;

struct ElmRekam {
    RekamTindakan info;
    adrRekam next;
};

struct ListRekam {
    adrRekam first;
};

/* --- Operasi Dasar ADT List Rekam Tindakan --- */

/* I.S. : ListRekam L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListRekam(ListRekam &L);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyRekam(ListRekam L);

/* I.S. : Data rekam x terdefinisi.
   F.S. : Mengembalikan alamat node baru ElmRekam berisi info x dan next == nullptr. */
adrRekam alokasiRekam(RekamTindakan x);

/* I.S. : p menunjuk node ElmRekam atau nullptr.
   F.S. : Memori node p dibebaskan dan p menjadi nullptr. */
void dealokasiRekam(adrRekam &p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListRekam L (Insert First). */
void insertFirstRekam(ListRekam &L, adrRekam p);

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListRekam L (Insert Last). */
void insertLastRekam(ListRekam &L, adrRekam p);

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterRekam(ListRekam &L, adrRekam prec, adrRekam p);

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstRekam(ListRekam &L, adrRekam &p);

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastRekam(ListRekam &L, adrRekam &p);

/* I.S. : L terdefinisi, prec memiliki elemen sesudahnya.
   F.S. : Elemen setelah prec dilepas dari L ke p (nullptr jika tidak ada). */
void deleteAfterRekam(ListRekam &L, adrRekam prec, adrRekam &p);

/* I.S. : L dan idRekam terdefinisi.
   F.S. : Node dengan idRekam dihapus tanpa menghapus pasien atau tindakan (berhasil = true jika ada). */
void deleteRekamById(ListRekam &L, string idRekam, bool &berhasil);

/* I.S. : L dan idPasien terdefinisi.
   F.S. : Seluruh rekam milik idPasien dihapus; mengembalikan jumlah node yang terhapus. */
int deleteRekamByPasien(ListRekam &L, string idPasien);

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Seluruh rekam berkode kodeTindakan dihapus; mengembalikan jumlah node yang terhapus. */
int deleteRekamByTindakan(ListRekam &L, string kodeTindakan);

/* I.S. : L dan idRekam terdefinisi.
   F.S. : Mengembalikan alamat node rekam jika ditemukan, atau nullptr jika tidak ada. */
adrRekam findRekamById(ListRekam L, string idRekam);

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node rekam dalam L. */
int countRekam(ListRekam L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh data rekam tindakan pada L ditampilkan ke layar. */
void printListRekam(ListRekam L);

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListRekam(ListRekam &L);

/* --- Validasi & Operasi Integrasi MLL-02 + BST --- */

/* I.S. : tanggal terdefinisi.
   F.S. : Mengembalikan true jika tanggal valid berformat YYYY-MM-DD, false jika tidak. */
bool isTanggalValid(string tanggal);

/* I.S. : LP, T, dan data pasien terdefinisi.
   F.S. : Jika valid & ID unik, pasien ditambahkan ke LP (Insert First) dan BST T (berhasil = true). */
void tambahPasienTerintegrasi(ListPasien &LP, BSTPasien &T, Pasien data, bool &berhasil, string &pesan);

/* I.S. : LP, LR, T, dan idPasien terdefinisi.
   F.S. : Jika pasien ada, seluruh relasi di LR dihapus, node BST dihapus sebelum dealokasi node pasien, lalu hapus dari LP. */
void hapusPasienTerintegrasi(ListPasien &LP, ListRekam &LR, BSTPasien &T, string idPasien, int &jumlahRekamTerhapus, int &kasusBST, bool &berhasil);

/* I.S. : LT dan data tindakan terdefinisi.
   F.S. : Jika valid & kode unik, tindakan ditambahkan ke LT (Insert Last) (berhasil = true). */
void tambahTindakanTervalidasi(ListTindakan &LT, TindakanMedis data, bool &berhasil, string &pesan);

/* I.S. : LT, LR, dan kodeTindakan terdefinisi.
   F.S. : Jika tindakan ada, seluruh relasi di LR dihapus terlebih dahulu lalu tindakan dihapus dari LT. */
void hapusTindakanTerintegrasi(ListTindakan &LT, ListRekam &LR, string kodeTindakan, int &jumlahRekamTerhapus, bool &berhasil);

/* I.S. : LP, LT, LR, dan data rekam terdefinisi.
   F.S. : Jika idRekam unik, pasien & tindakan ditemukan, tanggal valid, dan biaya >= 0, rekam ditambah ke LR (Insert Last). */
void tambahRekamTervalidasi(ListPasien LP, ListTindakan LT, ListRekam &LR, RekamTindakan data, bool &berhasil, string &pesan);

/* I.S. : LR, idPasien, dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan true jika pasien pernah tercatat menerima tindakan tersebut. */
bool isPasienMemilikiTindakan(ListRekam LR, string idPasien, string kodeTindakan);

/* I.S. : LR dan idPasien terdefinisi.
   F.S. : Mengembalikan jumlah rekam tindakan yang diterima pasien idPasien. */
int countTindakanByPasien(ListRekam LR, string idPasien);

/* I.S. : LR dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan jumlah pasien unik yang pernah menjalani tindakan kodeTindakan. */
int countPasienUnikByTindakan(ListRekam LR, string kodeTindakan);

/* I.S. : LR dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan jumlah total pelaksanaan tindakan kodeTindakan pada LR. */
int countPelaksanaanByTindakan(ListRekam LR, string kodeTindakan);

/* I.S. : LP, LT, dan LR terdefinisi.
   F.S. : Menampilkan seluruh pasien beserta daftar tindakan medis yang pernah diterimanya. */
void tampilkanSemuaPasienBesertaTindakan(ListPasien LP, ListTindakan LT, ListRekam LR);

/* I.S. : LT, LP, dan LR terdefinisi.
   F.S. : Menampilkan seluruh tindakan medis beserta daftar pasien yang pernah menjalaninya. */
void tampilkanSemuaTindakanBesertaPasien(ListTindakan LT, ListPasien LP, ListRekam LR);

/* I.S. : LT, LP, LR, dan kodeTindakan terdefinisi.
   F.S. : Menampilkan daftar pasien yang menjalani tindakan kodeTindakan. */
void tampilkanDaftarPasienBerdasarkanTindakan(ListTindakan LT, ListPasien LP, ListRekam LR, string kodeTindakan);

/* --- Empat Fitur Khusus Topik 22 --- */

/* I.S. : LP, LT, LR, dan idPasien terdefinisi.
   F.S. : Menampilkan riwayat tindakan pasien terurut dari tanggal terlama ke terbaru. */
void tampilkanRiwayatTindakanPasien(ListPasien LP, ListTindakan LT, ListRekam LR, string idPasien);

/* I.S. : LT dan LR terdefinisi.
   F.S. : Menghitung frekuensi pelaksanaan tiap tindakan pada LR dan menampilkan yang paling sering (termasuk jika seri). */
void tampilkanTindakanTerpopuler(ListTindakan LT, ListRekam LR);

/* I.S. : LP, LT, LR, idPasien, tglAwal, tglAkhir terdefinisi.
   F.S. : Memvalidasi pasien & periode, menjumlahkan biayaAktual dalam rentang tanggal, lalu mengisi totalBiaya, jumlahItem, dan valid. */
void hitungDanTampilkanBiayaPeriode(ListPasien LP, ListTindakan LT, ListRekam LR, string idPasien, string tglAwal, string tglAkhir, double &totalBiaya, int &jumlahItem, bool &valid);

/* I.S. : LP, LT, LR, semuaPasien, dan idPasienTarget terdefinisi.
   F.S. : Mengelompokkan tindakan per (idPasien, tanggalTindakan) dan menampilkan pasangan tindakan paling sering muncul bersamaan. */
void analisisKombinasiTindakan(ListPasien LP, ListTindakan LT, ListRekam LR, bool semuaPasien, string idPasienTarget);

#endif
