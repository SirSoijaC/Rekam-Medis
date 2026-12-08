#include "rekam_tindakan.h"

/*
 * Node linked-list sementara (manual pointer tanpa STL container)
 * untuk kebutuhan pengurutan, pencatatan unik, frekuensi, dan kombinasi.
 */
struct NodeTeks {
    string kunci;
    int jumlah;
    NodeTeks *next;
};

struct NodeRiwayat {
    RekamTindakan rekam;
    string namaTindakan;
    NodeRiwayat *next;
};

struct NodeGrup {
    string idPasien;
    string tanggal;
    NodeTeks *daftarKode;
    NodeGrup *next;
};

struct NodeKombinasi {
    string kodeA;
    string kodeB;
    int frekuensi;
    NodeKombinasi *next;
};

/* --- Helper Internal (Semua Berparameter + I.S./F.S.) --- */

/* I.S. : s, awal, panjang terdefinisi.
   F.S. : Mengembalikan true jika seluruh karakter pada rentang adalah digit '0'..'9'. */
static bool cekDigit(string s, int awal, int panjang) {
    bool ok = true;
    int i = 0;
    while (i < panjang && ok) {
        char c = s[awal + i];
        if (c < '0' || c > '9') {
            ok = false;
        }
        i = i + 1;
    }
    return ok;
}

/* I.S. : s berisi karakter angka valid mulai indeks awal sepanjang panjang.
   F.S. : Mengembalikan hasil konversi integer. */
static int keAngka(string s, int awal, int panjang) {
    int hasil = 0;
    int i = 0;
    while (i < panjang) {
        hasil = hasil * 10 + (s[awal + i] - '0');
        i = i + 1;
    }
    return hasil;
}

/* I.S. : head menunjuk list NodeTeks.
   F.S. : Seluruh node NodeTeks dibebaskan dan head == nullptr. */
static void clearNodeTeks(NodeTeks *&head) {
    while (head != nullptr) {
        NodeTeks *hapus = head;
        head = head->next;
        delete hapus;
    }
}

/* I.S. : head menunjuk list NodeTeks, kunci terdefinisi.
   F.S. : Jika kunci sudah ada, jumlah ditambah 1; jika belum, node baru ditambahkan. */
static void tambahNodeTeks(NodeTeks *&head, string kunci) {
    NodeTeks *curr = head;
    NodeTeks *last = nullptr;
    bool ketemu = false;
    while (curr != nullptr && !ketemu) {
        if (curr->kunci == kunci) {
            ketemu = true;
        } else {
            last = curr;
            curr = curr->next;
        }
    }
    if (ketemu) {
        curr->jumlah = curr->jumlah + 1;
    } else {
        NodeTeks *baru = new NodeTeks;
        baru->kunci = kunci;
        baru->jumlah = 1;
        baru->next = nullptr;
        if (head == nullptr) {
            head = baru;
        } else {
            last->next = baru;
        }
    }
}

/* I.S. : head menunjuk list NodeTeks, kode terdefinisi.
   F.S. : Menambahkan kode jika belum ada secara terurut naik. */
static void tambahKodeUnikTerurut(NodeTeks *&head, string kode) {
    NodeTeks *curr = head;
    bool ada = false;
    while (curr != nullptr && !ada) {
        if (curr->kunci == kode) {
            ada = true;
        } else {
            curr = curr->next;
        }
    }
    if (!ada) {
        NodeTeks *baru = new NodeTeks;
        baru->kunci = kode;
        baru->jumlah = 1;
        baru->next = nullptr;
        if (head == nullptr || kode < head->kunci) {
            baru->next = head;
            head = baru;
        } else {
            NodeTeks *p = head;
            bool posisi = false;
            while (p->next != nullptr && !posisi) {
                if (kode < p->next->kunci) {
                    posisi = true;
                } else {
                    p = p->next;
                }
            }
            baru->next = p->next;
            p->next = baru;
        }
    }
}

/* I.S. : head menunjuk list NodeRiwayat, baru sudah dialokasikan.
   F.S. : baru disisipkan terurut naik berdasarkan tanggalTindakan (tie-break idRekam). */
static void insertTerurutRiwayat(NodeRiwayat *&head, NodeRiwayat *baru) {
    bool awal = (head == nullptr) ||
                (baru->rekam.tanggalTindakan < head->rekam.tanggalTindakan) ||
                (baru->rekam.tanggalTindakan == head->rekam.tanggalTindakan &&
                 baru->rekam.idRekam < head->rekam.idRekam);
    if (awal) {
        baru->next = head;
        head = baru;
    } else {
        NodeRiwayat *p = head;
        bool ketemu = false;
        while (p->next != nullptr && !ketemu) {
            if (baru->rekam.tanggalTindakan < p->next->rekam.tanggalTindakan ||
                (baru->rekam.tanggalTindakan == p->next->rekam.tanggalTindakan &&
                 baru->rekam.idRekam < p->next->rekam.idRekam)) {
                ketemu = true;
            } else {
                p = p->next;
            }
        }
        baru->next = p->next;
        p->next = baru;
    }
}

/* I.S. : head menunjuk list NodeRiwayat.
   F.S. : Seluruh node NodeRiwayat dibebaskan dan head == nullptr. */
static void clearNodeRiwayat(NodeRiwayat *&head) {
    while (head != nullptr) {
        NodeRiwayat *hapus = head;
        head = head->next;
        delete hapus;
    }
}

/* I.S. : head menunjuk list NodeGrup, idPasien, tanggal, dan kode terdefinisi.
   F.S. : kode ditambahkan ke grup (idPasien, tanggal) yang bersesuaian. */
static void masukkanKeGrup(NodeGrup *&head, string idPasien, string tanggal, string kode) {
    NodeGrup *curr = head;
    NodeGrup *last = nullptr;
    bool ketemu = false;
    while (curr != nullptr && !ketemu) {
        if (curr->idPasien == idPasien && curr->tanggal == tanggal) {
            ketemu = true;
        } else {
            last = curr;
            curr = curr->next;
        }
    }
    if (ketemu) {
        tambahKodeUnikTerurut(curr->daftarKode, kode);
    } else {
        NodeGrup *baru = new NodeGrup;
        baru->idPasien = idPasien;
        baru->tanggal = tanggal;
        baru->daftarKode = nullptr;
        baru->next = nullptr;
        tambahKodeUnikTerurut(baru->daftarKode, kode);
        if (head == nullptr) {
            head = baru;
        } else {
            last->next = baru;
        }
    }
}

/* I.S. : head menunjuk list NodeGrup.
   F.S. : Seluruh grup beserta daftarKode di dalamnya dibebaskan. */
static void clearNodeGrup(NodeGrup *&head) {
    while (head != nullptr) {
        NodeGrup *hapus = head;
        head = head->next;
        clearNodeTeks(hapus->daftarKode);
        delete hapus;
    }
}

/* I.S. : head menunjuk list NodeKombinasi, kodeA dan kodeB terdefinisi.
   F.S. : Pasangan kanonik (A < B) ditambah frekuensinya atau dibuat baru. */
static void tambahKombinasi(NodeKombinasi *&head, string kodeA, string kodeB) {
    string a = (kodeA < kodeB) ? kodeA : kodeB;
    string b = (kodeA < kodeB) ? kodeB : kodeA;

    NodeKombinasi *curr = head;
    NodeKombinasi *last = nullptr;
    bool ketemu = false;
    while (curr != nullptr && !ketemu) {
        if (curr->kodeA == a && curr->kodeB == b) {
            ketemu = true;
        } else {
            last = curr;
            curr = curr->next;
        }
    }
    if (ketemu) {
        curr->frekuensi = curr->frekuensi + 1;
    } else {
        NodeKombinasi *baru = new NodeKombinasi;
        baru->kodeA = a;
        baru->kodeB = b;
        baru->frekuensi = 1;
        baru->next = nullptr;
        if (head == nullptr) {
            head = baru;
        } else {
            last->next = baru;
        }
    }
}

/* I.S. : head menunjuk list NodeKombinasi.
   F.S. : Seluruh node NodeKombinasi dibebaskan dan head == nullptr. */
static void clearNodeKombinasi(NodeKombinasi *&head) {
    while (head != nullptr) {
        NodeKombinasi *hapus = head;
        head = head->next;
        delete hapus;
    }
}

/* --- Implementasi Operasi Dasar ADT List Rekam Tindakan --- */

/* I.S. : ListRekam L sembarang.
   F.S. : L terinisialisasi sebagai list kosong (L.first == nullptr). */
void createListRekam(ListRekam &L) {
    L.first = nullptr;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan true jika L kosong, false jika tidak. */
bool isEmptyRekam(ListRekam L) {
    return (L.first == nullptr);
}

/* I.S. : Data rekam x terdefinisi.
   F.S. : Mengembalikan alamat node baru ElmRekam berisi info x dan next == nullptr. */
adrRekam alokasiRekam(RekamTindakan x) {
    adrRekam p = new ElmRekam;
    p->info = x;
    p->next = nullptr;
    return p;
}

/* I.S. : p menunjuk node ElmRekam atau nullptr.
   F.S. : Memori node p dibebaskan dan p menjadi nullptr. */
void dealokasiRekam(adrRekam &p) {
    if (p != nullptr) {
        delete p;
        p = nullptr;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen pertama pada ListRekam L (Insert First). */
void insertFirstRekam(ListRekam &L, adrRekam p) {
    if (p != nullptr) {
        p->next = L.first;
        L.first = p;
    }
}

/* I.S. : L terdefinisi, p menunjuk elemen baru.
   F.S. : p menjadi elemen terakhir pada ListRekam L (Insert Last). */
void insertLastRekam(ListRekam &L, adrRekam p) {
    if (p != nullptr) {
        p->next = nullptr;
        if (isEmptyRekam(L)) {
            L.first = p;
        } else {
            adrRekam q = L.first;
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = p;
        }
    }
}

/* I.S. : L terdefinisi, prec tidak nullptr, p elemen baru.
   F.S. : p disisipkan tepat setelah prec. */
void insertAfterRekam(ListRekam &L, adrRekam prec, adrRekam p) {
    if (L.first != nullptr && prec != nullptr && p != nullptr) {
        p->next = prec->next;
        prec->next = p;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen pertama dilepas dari L ke p (nullptr jika L kosong). */
void deleteFirstRekam(ListRekam &L, adrRekam &p) {
    p = nullptr;
    if (!isEmptyRekam(L)) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Elemen terakhir dilepas dari L ke p (nullptr jika L kosong). */
void deleteLastRekam(ListRekam &L, adrRekam &p) {
    p = nullptr;
    if (!isEmptyRekam(L)) {
        if (L.first->next == nullptr) {
            p = L.first;
            L.first = nullptr;
        } else {
            adrRekam q = L.first;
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
void deleteAfterRekam(ListRekam &L, adrRekam prec, adrRekam &p) {
    p = nullptr;
    if (!isEmptyRekam(L) && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

/* I.S. : L dan idRekam terdefinisi.
   F.S. : Node dengan idRekam dihapus tanpa menghapus pasien atau tindakan (berhasil = true jika ada). */
void deleteRekamById(ListRekam &L, string idRekam, bool &berhasil) {
    berhasil = false;
    if (!isEmptyRekam(L)) {
        adrRekam pHapus = nullptr;
        if (L.first->info.idRekam == idRekam) {
            deleteFirstRekam(L, pHapus);
            dealokasiRekam(pHapus);
            berhasil = true;
        } else {
            adrRekam prec = L.first;
            bool ketemu = false;
            while (prec->next != nullptr && !ketemu) {
                if (prec->next->info.idRekam == idRekam) {
                    ketemu = true;
                } else {
                    prec = prec->next;
                }
            }
            if (ketemu) {
                deleteAfterRekam(L, prec, pHapus);
                dealokasiRekam(pHapus);
                berhasil = true;
            }
        }
    }
}

/* I.S. : L dan idPasien terdefinisi.
   F.S. : Seluruh rekam milik idPasien dihapus; mengembalikan jumlah node yang terhapus. */
int deleteRekamByPasien(ListRekam &L, string idPasien) {
    int jumlah = 0;
    adrRekam curr = L.first;
    adrRekam prev = nullptr;
    while (curr != nullptr) {
        if (curr->info.idPasien == idPasien) {
            adrRekam target = curr;
            if (prev == nullptr) {
                L.first = curr->next;
                curr = L.first;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            target->next = nullptr;
            dealokasiRekam(target);
            jumlah = jumlah + 1;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    return jumlah;
}

/* I.S. : L dan kodeTindakan terdefinisi.
   F.S. : Seluruh rekam berkode kodeTindakan dihapus; mengembalikan jumlah node yang terhapus. */
int deleteRekamByTindakan(ListRekam &L, string kodeTindakan) {
    int jumlah = 0;
    adrRekam curr = L.first;
    adrRekam prev = nullptr;
    while (curr != nullptr) {
        if (curr->info.kodeTindakan == kodeTindakan) {
            adrRekam target = curr;
            if (prev == nullptr) {
                L.first = curr->next;
                curr = L.first;
            } else {
                prev->next = curr->next;
                curr = prev->next;
            }
            target->next = nullptr;
            dealokasiRekam(target);
            jumlah = jumlah + 1;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
    return jumlah;
}

/* I.S. : L dan idRekam terdefinisi.
   F.S. : Mengembalikan alamat node rekam jika ditemukan, atau nullptr jika tidak ada. */
adrRekam findRekamById(ListRekam L, string idRekam) {
    adrRekam p = L.first;
    bool ketemu = false;
    while (p != nullptr && !ketemu) {
        if (p->info.idRekam == idRekam) {
            ketemu = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

/* I.S. : L terdefinisi.
   F.S. : Mengembalikan jumlah node rekam dalam L. */
int countRekam(ListRekam L) {
    int total = 0;
    adrRekam p = L.first;
    while (p != nullptr) {
        total = total + 1;
        p = p->next;
    }
    return total;
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh data rekam tindakan pada L ditampilkan ke layar. */
void printListRekam(ListRekam L) {
    if (isEmptyRekam(L)) {
        cout << "  [!] Data rekam tindakan masih kosong." << endl;
    } else {
        cout << "  === DAFTAR REKAM TINDAKAN ===" << endl;
        cout << fixed;
        cout.precision(0);
        adrRekam p = L.first;
        int no = 1;
        while (p != nullptr) {
            cout << "  " << no << ". [" << p->info.idRekam << "] "
                 << p->info.tanggalTindakan
                 << " | Pasien: " << p->info.idPasien
                 << " | Tindakan: " << p->info.kodeTindakan
                 << " | Dokter: " << p->info.idDokter
                 << " | Biaya: Rp " << p->info.biayaAktual
                 << " | Catatan: " << p->info.catatanHasil << endl;
            p = p->next;
            no = no + 1;
        }
        cout << "  Total rekam: " << (no - 1) << endl;
    }
}

/* I.S. : L terdefinisi.
   F.S. : Seluruh node dalam L didealokasi hingga L kosong. */
void clearListRekam(ListRekam &L) {
    adrRekam p = nullptr;
    while (!isEmptyRekam(L)) {
        deleteFirstRekam(L, p);
        dealokasiRekam(p);
    }
}

/* --- Validasi & Operasi Integrasi MLL-02 + BST --- */

/* I.S. : tanggal terdefinisi.
   F.S. : Mengembalikan true jika tanggal valid berformat YYYY-MM-DD, false jika tidak. */
bool isTanggalValid(string tanggal) {
    bool valid = false;
    if (tanggal.length() == 10 && tanggal[4] == '-' && tanggal[7] == '-') {
        if (cekDigit(tanggal, 0, 4) && cekDigit(tanggal, 5, 2) && cekDigit(tanggal, 8, 2)) {
            int thn = keAngka(tanggal, 0, 4);
            int bln = keAngka(tanggal, 5, 2);
            int hri = keAngka(tanggal, 8, 2);
            if (thn >= 1900 && thn <= 2100 && bln >= 1 && bln <= 12) {
                int maksHari = 31;
                if (bln == 4 || bln == 6 || bln == 9 || bln == 11) {
                    maksHari = 30;
                } else if (bln == 2) {
                    bool kabisat = (thn % 4 == 0 && thn % 100 != 0) || (thn % 400 == 0);
                    maksHari = kabisat ? 29 : 28;
                }
                if (hri >= 1 && hri <= maksHari) {
                    valid = true;
                }
            }
        }
    }
    return valid;
}

/* I.S. : LP, T, dan data pasien terdefinisi.
   F.S. : Jika valid & ID unik, pasien ditambahkan ke LP (Insert First) dan BST T (berhasil = true). */
void tambahPasienTerintegrasi(ListPasien &LP, BSTPasien &T, Pasien data, bool &berhasil, string &pesan) {
    berhasil = false;
    if (data.idPasien == "" || data.nama == "" || data.alamat == "") {
        pesan = "ID, nama, dan alamat tidak boleh kosong.";
    } else if (data.usia < 0 || data.usia > 150) {
        pesan = "Usia harus antara 0 sampai 150 tahun.";
    } else if (findPasien(LP, data.idPasien) != nullptr || searchBST(T, data.idPasien) != nullptr) {
        pesan = "ID Pasien '" + data.idPasien + "' sudah terdaftar (duplikat ditolak).";
    } else {
        adrPasien pBaru = alokasiPasien(data);
        insertFirstPasien(LP, pBaru);
        bool okBST = false;
        insertBST(T, data.idPasien, pBaru, okBST);
        berhasil = true;
        pesan = "Pasien '" + data.idPasien + "' berhasil ditambahkan ke List Pasien (Insert First) & BST.";
    }
}

/* I.S. : LP, LR, T, dan idPasien terdefinisi.
   F.S. : Jika pasien ada, seluruh relasi di LR dihapus, node BST dihapus sebelum dealokasi node pasien, lalu hapus dari LP. */
void hapusPasienTerintegrasi(ListPasien &LP, ListRekam &LR, BSTPasien &T, string idPasien, int &jumlahRekamTerhapus, int &kasusBST, bool &berhasil) {
    jumlahRekamTerhapus = 0;
    kasusBST = 0;
    berhasil = false;
    if (findPasien(LP, idPasien) != nullptr) {
        jumlahRekamTerhapus = deleteRekamByPasien(LR, idPasien);
        bool okBST = false;
        deleteBST(T, idPasien, kasusBST, okBST);
        deletePasienById(LP, idPasien, berhasil);
    }
}

/* I.S. : LT dan data tindakan terdefinisi.
   F.S. : Jika valid & kode unik, tindakan ditambahkan ke LT (Insert Last) (berhasil = true). */
void tambahTindakanTervalidasi(ListTindakan &LT, TindakanMedis data, bool &berhasil, string &pesan) {
    berhasil = false;
    if (data.kodeTindakan == "" || data.namaTindakan == "" || data.kategori == "") {
        pesan = "Kode, nama tindakan, dan kategori tidak boleh kosong.";
    } else if (data.tarifDasar < 0) {
        pesan = "Tarif dasar tidak boleh negatif.";
    } else if (findTindakan(LT, data.kodeTindakan) != nullptr) {
        pesan = "Kode Tindakan '" + data.kodeTindakan + "' sudah terdaftar (duplikat ditolak).";
    } else {
        insertLastTindakan(LT, alokasiTindakan(data));
        berhasil = true;
        pesan = "Tindakan '" + data.kodeTindakan + "' berhasil ditambahkan ke List Tindakan (Insert Last).";
    }
}

/* I.S. : LT, LR, dan kodeTindakan terdefinisi.
   F.S. : Jika tindakan ada, seluruh relasi di LR dihapus terlebih dahulu lalu tindakan dihapus dari LT. */
void hapusTindakanTerintegrasi(ListTindakan &LT, ListRekam &LR, string kodeTindakan, int &jumlahRekamTerhapus, bool &berhasil) {
    jumlahRekamTerhapus = 0;
    berhasil = false;
    if (findTindakan(LT, kodeTindakan) != nullptr) {
        jumlahRekamTerhapus = deleteRekamByTindakan(LR, kodeTindakan);
        deleteTindakanByKode(LT, kodeTindakan, berhasil);
    }
}

/* I.S. : LP, LT, LR, dan data rekam terdefinisi.
   F.S. : Jika idRekam unik, pasien & tindakan ditemukan, tanggal valid, dan biaya >= 0, rekam ditambah ke LR (Insert Last). */
void tambahRekamTervalidasi(ListPasien LP, ListTindakan LT, ListRekam &LR, RekamTindakan data, bool &berhasil, string &pesan) {
    berhasil = false;
    if (data.idRekam == "" || data.idPasien == "" || data.kodeTindakan == "" || data.idDokter == "") {
        pesan = "ID rekam, ID pasien, kode tindakan, dan ID dokter tidak boleh kosong.";
    } else if (findRekamById(LR, data.idRekam) != nullptr) {
        pesan = "ID Rekam '" + data.idRekam + "' sudah terdaftar (duplikat ditolak).";
    } else if (findPasien(LP, data.idPasien) == nullptr) {
        pesan = "Pasien '" + data.idPasien + "' tidak ditemukan.";
    } else if (findTindakan(LT, data.kodeTindakan) == nullptr) {
        pesan = "Tindakan '" + data.kodeTindakan + "' tidak ditemukan.";
    } else if (!isTanggalValid(data.tanggalTindakan)) {
        pesan = "Tanggal tidak valid. Gunakan format YYYY-MM-DD (contoh: 2026-11-15).";
    } else if (data.biayaAktual < 0) {
        pesan = "Biaya aktual tidak boleh negatif.";
    } else {
        insertLastRekam(LR, alokasiRekam(data));
        berhasil = true;
        pesan = "Rekam tindakan '" + data.idRekam + "' berhasil ditambahkan (Insert Last).";
    }
}

/* I.S. : LR, idPasien, dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan true jika pasien pernah tercatat menerima tindakan tersebut. */
bool isPasienMemilikiTindakan(ListRekam LR, string idPasien, string kodeTindakan) {
    adrRekam p = LR.first;
    bool ketemu = false;
    while (p != nullptr && !ketemu) {
        if (p->info.idPasien == idPasien && p->info.kodeTindakan == kodeTindakan) {
            ketemu = true;
        } else {
            p = p->next;
        }
    }
    return ketemu;
}

/* I.S. : LR dan idPasien terdefinisi.
   F.S. : Mengembalikan jumlah rekam tindakan yang diterima pasien idPasien. */
int countTindakanByPasien(ListRekam LR, string idPasien) {
    int jumlah = 0;
    adrRekam p = LR.first;
    while (p != nullptr) {
        if (p->info.idPasien == idPasien) {
            jumlah = jumlah + 1;
        }
        p = p->next;
    }
    return jumlah;
}

/* I.S. : LR dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan jumlah pasien unik yang pernah menjalani tindakan kodeTindakan. */
int countPasienUnikByTindakan(ListRekam LR, string kodeTindakan) {
    NodeTeks *unik = nullptr;
    adrRekam p = LR.first;
    while (p != nullptr) {
        if (p->info.kodeTindakan == kodeTindakan) {
            tambahNodeTeks(unik, p->info.idPasien);
        }
        p = p->next;
    }
    int jumlah = 0;
    NodeTeks *u = unik;
    while (u != nullptr) {
        jumlah = jumlah + 1;
        u = u->next;
    }
    clearNodeTeks(unik);
    return jumlah;
}

/* I.S. : LR dan kodeTindakan terdefinisi.
   F.S. : Mengembalikan jumlah total pelaksanaan tindakan kodeTindakan pada LR. */
int countPelaksanaanByTindakan(ListRekam LR, string kodeTindakan) {
    int jumlah = 0;
    adrRekam p = LR.first;
    while (p != nullptr) {
        if (p->info.kodeTindakan == kodeTindakan) {
            jumlah = jumlah + 1;
        }
        p = p->next;
    }
    return jumlah;
}

/* I.S. : LP, LT, dan LR terdefinisi.
   F.S. : Menampilkan seluruh pasien beserta daftar tindakan medis yang pernah diterimanya. */
void tampilkanSemuaPasienBesertaTindakan(ListPasien LP, ListTindakan LT, ListRekam LR) {
    if (isEmptyPasien(LP)) {
        cout << "  [!] Data pasien masih kosong." << endl;
    } else {
        cout << "  === PASIEN BESERTA TINDAKAN MEDISNYA ===" << endl;
        cout << fixed;
        cout.precision(0);
        adrPasien p = LP.first;
        int no = 1;
        while (p != nullptr) {
            cout << "  " << no << ". [" << p->info.idPasien << "] " << p->info.nama << endl;
            adrRekam r = LR.first;
            int ada = 0;
            while (r != nullptr) {
                if (r->info.idPasien == p->info.idPasien) {
                    ada = ada + 1;
                    adrTindakan t = findTindakan(LT, r->info.kodeTindakan);
                    string namaT = (t != nullptr) ? t->info.namaTindakan : "(Tidak diketahui)";
                    cout << "     - " << r->info.idRekam << " | " << r->info.tanggalTindakan
                         << " | [" << r->info.kodeTindakan << "] " << namaT
                         << " | Rp " << r->info.biayaAktual << endl;
                }
                r = r->next;
            }
            if (ada == 0) {
                cout << "     - (Belum ada tindakan medis)" << endl;
            }
            p = p->next;
            no = no + 1;
        }
    }
}

/* I.S. : LT, LP, dan LR terdefinisi.
   F.S. : Menampilkan seluruh tindakan medis beserta daftar pasien yang pernah menjalaninya. */
void tampilkanSemuaTindakanBesertaPasien(ListTindakan LT, ListPasien LP, ListRekam LR) {
    if (isEmptyTindakan(LT)) {
        cout << "  [!] Katalog tindakan medis masih kosong." << endl;
    } else {
        cout << "  === TINDAKAN MEDIS BESERTA PASIENNYA ===" << endl;
        adrTindakan t = LT.first;
        int no = 1;
        while (t != nullptr) {
            cout << "  " << no << ". [" << t->info.kodeTindakan << "] " << t->info.namaTindakan << endl;
            NodeTeks *daftarPasien = nullptr;
            adrRekam r = LR.first;
            while (r != nullptr) {
                if (r->info.kodeTindakan == t->info.kodeTindakan) {
                    tambahNodeTeks(daftarPasien, r->info.idPasien);
                }
                r = r->next;
            }
            if (daftarPasien == nullptr) {
                cout << "     - (Belum ada pasien)" << endl;
            } else {
                NodeTeks *u = daftarPasien;
                while (u != nullptr) {
                    adrPasien p = findPasien(LP, u->kunci);
                    string namaP = (p != nullptr) ? p->info.nama : "(Tidak diketahui)";
                    cout << "     - [" << u->kunci << "] " << namaP << " (" << u->jumlah << "x)" << endl;
                    u = u->next;
                }
                clearNodeTeks(daftarPasien);
            }
            t = t->next;
            no = no + 1;
        }
    }
}

/* I.S. : LT, LP, LR, dan kodeTindakan terdefinisi.
   F.S. : Menampilkan daftar pasien yang menjalani tindakan kodeTindakan. */
void tampilkanDaftarPasienBerdasarkanTindakan(ListTindakan LT, ListPasien LP, ListRekam LR, string kodeTindakan) {
    adrTindakan t = findTindakan(LT, kodeTindakan);
    if (t == nullptr) {
        cout << "  [!] Tindakan '" << kodeTindakan << "' tidak ditemukan." << endl;
    } else {
        cout << "  === PASIEN UNTUK TINDAKAN [" << t->info.kodeTindakan << "] " << t->info.namaTindakan << " ===" << endl;
        NodeTeks *daftarPasien = nullptr;
        adrRekam r = LR.first;
        int totalKali = 0;
        while (r != nullptr) {
            if (r->info.kodeTindakan == kodeTindakan) {
                tambahNodeTeks(daftarPasien, r->info.idPasien);
                totalKali = totalKali + 1;
            }
            r = r->next;
        }
        if (daftarPasien == nullptr) {
            cout << "  [!] Belum ada pasien yang menjalani tindakan ini." << endl;
        } else {
            NodeTeks *u = daftarPasien;
            int no = 1;
            while (u != nullptr) {
                adrPasien p = findPasien(LP, u->kunci);
                string namaP = (p != nullptr) ? p->info.nama : "(Tidak diketahui)";
                cout << "  " << no << ". [" << u->kunci << "] " << namaP << " (" << u->jumlah << "x)" << endl;
                u = u->next;
                no = no + 1;
            }
            cout << "  Pasien unik: " << (no - 1) << " | Total pelaksanaan: " << totalKali << "x" << endl;
            clearNodeTeks(daftarPasien);
        }
    }
}

/* --- Empat Fitur Khusus Topik 22 --- */

/* I.S. : LP, LT, LR, dan idPasien terdefinisi.
   F.S. : Menampilkan riwayat tindakan pasien terurut dari tanggal terlama ke terbaru. */
void tampilkanRiwayatTindakanPasien(ListPasien LP, ListTindakan LT, ListRekam LR, string idPasien) {
    adrPasien p = findPasien(LP, idPasien);
    if (p == nullptr) {
        cout << "  [!] Pasien '" << idPasien << "' tidak ditemukan." << endl;
    } else {
        cout << "  === RIWAYAT TINDAKAN PASIEN [" << p->info.idPasien << "] " << p->info.nama << " ===" << endl;
        NodeRiwayat *head = nullptr;
        adrRekam r = LR.first;
        while (r != nullptr) {
            if (r->info.idPasien == idPasien) {
                adrTindakan t = findTindakan(LT, r->info.kodeTindakan);
                NodeRiwayat *baru = new NodeRiwayat;
                baru->rekam = r->info;
                baru->namaTindakan = (t != nullptr) ? t->info.namaTindakan : "(Tidak diketahui)";
                baru->next = nullptr;
                insertTerurutRiwayat(head, baru);
            }
            r = r->next;
        }
        if (head == nullptr) {
            cout << "  [!] Pasien ini belum memiliki riwayat tindakan medis." << endl;
        } else {
            cout << fixed;
            cout.precision(0);
            NodeRiwayat *curr = head;
            int no = 1;
            while (curr != nullptr) {
                cout << "  " << no << ". " << curr->rekam.tanggalTindakan
                     << " | " << curr->namaTindakan
                     << " | Dokter: " << curr->rekam.idDokter
                     << " | Hasil: " << curr->rekam.catatanHasil
                     << " | Biaya: Rp " << curr->rekam.biayaAktual << endl;
                curr = curr->next;
                no = no + 1;
            }
            clearNodeRiwayat(head);
        }
    }
}

/* I.S. : LT dan LR terdefinisi.
   F.S. : Menghitung frekuensi pelaksanaan tiap tindakan pada LR dan menampilkan yang paling sering (termasuk jika seri). */
void tampilkanTindakanTerpopuler(ListTindakan LT, ListRekam LR) {
    if (isEmptyRekam(LR)) {
        cout << "  [!] Belum ada rekam tindakan untuk dianalisis." << endl;
    } else {
        NodeTeks *daftarFreq = nullptr;
        adrRekam r = LR.first;
        while (r != nullptr) {
            tambahNodeTeks(daftarFreq, r->info.kodeTindakan);
            r = r->next;
        }

        int maks = 0;
        NodeTeks *curr = daftarFreq;
        cout << "  === FREKUENSI PELAKSANAAN TINDAKAN MEDIS ===" << endl;
        while (curr != nullptr) {
            adrTindakan t = findTindakan(LT, curr->kunci);
            string namaT = (t != nullptr) ? t->info.namaTindakan : "(Tidak diketahui)";
            cout << "  - [" << curr->kunci << "] " << namaT << " : " << curr->jumlah << " kali" << endl;
            if (curr->jumlah > maks) {
                maks = curr->jumlah;
            }
            curr = curr->next;
        }

        cout << "  >> Paling sering dilakukan (" << maks << " kali):" << endl;
        curr = daftarFreq;
        while (curr != nullptr) {
            if (curr->jumlah == maks) {
                adrTindakan t = findTindakan(LT, curr->kunci);
                string namaT = (t != nullptr) ? t->info.namaTindakan : "(Tidak diketahui)";
                cout << "     * [" << curr->kunci << "] " << namaT << endl;
            }
            curr = curr->next;
        }
        clearNodeTeks(daftarFreq);
    }
}

/* I.S. : LP, LT, LR, idPasien, tglAwal, tglAkhir terdefinisi.
   F.S. : Memvalidasi pasien & periode, menjumlahkan biayaAktual dalam rentang tanggal, lalu mengisi totalBiaya, jumlahItem, dan valid. */
void hitungDanTampilkanBiayaPeriode(ListPasien LP, ListTindakan LT, ListRekam LR, string idPasien, string tglAwal, string tglAkhir, double &totalBiaya, int &jumlahItem, bool &valid) {
    totalBiaya = 0;
    jumlahItem = 0;
    valid = false;

    adrPasien p = findPasien(LP, idPasien);
    if (p == nullptr) {
        cout << "  [!] Pasien '" << idPasien << "' tidak ditemukan." << endl;
    } else if (!isTanggalValid(tglAwal) || !isTanggalValid(tglAkhir)) {
        cout << "  [!] Format tanggal periode tidak valid (gunakan YYYY-MM-DD)." << endl;
    } else if (tglAwal > tglAkhir) {
        cout << "  [!] Tanggal awal tidak boleh melewati tanggal akhir." << endl;
    } else {
        valid = true;
        cout << "  === TOTAL BIAYA PERIODE [" << p->info.idPasien << "] " << p->info.nama << " ===" << endl;
        cout << "  Periode: " << tglAwal << " s/d " << tglAkhir << endl;
        cout << fixed;
        cout.precision(0);

        adrRekam r = LR.first;
        while (r != nullptr) {
            if (r->info.idPasien == idPasien &&
                r->info.tanggalTindakan >= tglAwal &&
                r->info.tanggalTindakan <= tglAkhir) {
                adrTindakan t = findTindakan(LT, r->info.kodeTindakan);
                string namaT = (t != nullptr) ? t->info.namaTindakan : "(Tidak diketahui)";
                jumlahItem = jumlahItem + 1;
                totalBiaya = totalBiaya + r->info.biayaAktual;
                cout << "  " << jumlahItem << ". " << r->info.tanggalTindakan
                     << " | [" << r->info.idRekam << "] " << namaT
                     << " | Rp " << r->info.biayaAktual << endl;
            }
            r = r->next;
        }
        cout << "  Total tindakan: " << jumlahItem << " | Total Biaya Aktual: Rp " << totalBiaya << endl;
    }
}

/* I.S. : LP, LT, LR, semuaPasien, dan idPasienTarget terdefinisi.
   F.S. : Mengelompokkan tindakan per (idPasien, tanggalTindakan) dan menampilkan pasangan tindakan paling sering muncul bersamaan. */
void analisisKombinasiTindakan(ListPasien LP, ListTindakan LT, ListRekam LR, bool semuaPasien, string idPasienTarget) {
    bool lanjut = true;
    if (!semuaPasien && findPasien(LP, idPasienTarget) == nullptr) {
        cout << "  [!] Pasien '" << idPasienTarget << "' tidak ditemukan." << endl;
        lanjut = false;
    }
    if (lanjut) {
        cout << "  === ANALISIS KOMBINASI TINDAKAN MEDIS ===" << endl;
        cout << "  (Asumsi: bersamaan = pasien sama pada tanggal sama; konfirmasi ke dosen/asisten)" << endl;

        NodeGrup *daftarGrup = nullptr;
        adrRekam r = LR.first;
        while (r != nullptr) {
            if (semuaPasien || r->info.idPasien == idPasienTarget) {
                masukkanKeGrup(daftarGrup, r->info.idPasien, r->info.tanggalTindakan, r->info.kodeTindakan);
            }
            r = r->next;
        }

        NodeKombinasi *daftarKomb = nullptr;
        NodeGrup *g = daftarGrup;
        while (g != nullptr) {
            NodeTeks *u = g->daftarKode;
            while (u != nullptr) {
                NodeTeks *v = u->next;
                while (v != nullptr) {
                    tambahKombinasi(daftarKomb, u->kunci, v->kunci);
                    v = v->next;
                }
                u = u->next;
            }
            g = g->next;
        }

        if (daftarKomb == nullptr) {
            cout << "  [!] Tidak ada kombinasi tindakan berbeda pada tanggal yang sama." << endl;
        } else {
            int maks = 0;
            NodeKombinasi *c = daftarKomb;
            while (c != nullptr) {
                adrTindakan tA = findTindakan(LT, c->kodeA);
                adrTindakan tB = findTindakan(LT, c->kodeB);
                string namaA = (tA != nullptr) ? tA->info.namaTindakan : c->kodeA;
                string namaB = (tB != nullptr) ? tB->info.namaTindakan : c->kodeB;
                cout << "  - " << c->kodeA << " (" << namaA << ") + "
                     << c->kodeB << " (" << namaB << ") : " << c->frekuensi << " kali" << endl;
                if (c->frekuensi > maks) {
                    maks = c->frekuensi;
                }
                c = c->next;
            }
            cout << "  >> Kombinasi paling sering muncul (" << maks << " kali):" << endl;
            c = daftarKomb;
            while (c != nullptr) {
                if (c->frekuensi == maks) {
                    cout << "     * " << c->kodeA << " + " << c->kodeB << endl;
                }
                c = c->next;
            }
        }
        clearNodeKombinasi(daftarKomb);
        clearNodeGrup(daftarGrup);
    }
}
