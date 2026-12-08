#include <iostream>
#include <cassert>

#include "../pasien.h"
#include "../tindakan.h"
#include "../bst_pasien.h"
#include "../rekam_tindakan.h"

using namespace std;

static void jalankanUjiListPasien(int &lulus) {
    cout << "[TEST A] List Pasien (Insert First, Search, Delete First/Mid/Last)..." << endl;
    ListPasien LP;
    createListPasien(LP);
    assert(isEmptyPasien(LP));
    assert(countPasien(LP) == 0);

    insertFirstPasien(LP, alokasiPasien({"P001", "Andi", 25, "Bandung"}));
    insertFirstPasien(LP, alokasiPasien({"P002", "Siti", 30, "Jakarta"}));
    insertFirstPasien(LP, alokasiPasien({"P003", "Budi", 40, "Surabaya"}));
    /* Urutan sekarang: P003 -> P002 -> P001 */
    assert(countPasien(LP) == 3);
    assert(LP.first->info.idPasien == "P003");
    assert(LP.first->next->info.idPasien == "P002");
    assert(LP.first->next->next->info.idPasien == "P001");

    assert(findPasien(LP, "P002") != nullptr);
    assert(findPasien(LP, "P002")->info.nama == "Siti");
    assert(findPasien(LP, "P999") == nullptr);

    bool ok = false;
    /* Delete tengah (P002) */
    deletePasienById(LP, "P002", ok);
    assert(ok && countPasien(LP) == 2);
    assert(findPasien(LP, "P002") == nullptr);
    assert(LP.first->info.idPasien == "P003");
    assert(LP.first->next->info.idPasien == "P001");

    /* Delete terakhir (P001) */
    deletePasienById(LP, "P001", ok);
    assert(ok && countPasien(LP) == 1);
    assert(LP.first->info.idPasien == "P003");

    /* Delete pertama (P003) */
    deletePasienById(LP, "P003", ok);
    assert(ok && isEmptyPasien(LP));

    /* Delete pada list kosong */
    deletePasienById(LP, "P003", ok);
    assert(!ok);

    clearListPasien(LP);
    lulus = lulus + 1;
    cout << "  -> LULUS" << endl;
}

static void jalankanUjiListTindakan(int &lulus) {
    cout << "[TEST B] List Tindakan Medis (Insert Last, Search, Delete + Cascading)..." << endl;
    ListTindakan LT;
    ListRekam LR;
    createListTindakan(LT);
    createListRekam(LR);

    insertLastTindakan(LT, alokasiTindakan({"TM001", "Konsultasi", 150000, "Konsultasi"}));
    insertLastTindakan(LT, alokasiTindakan({"TM002", "Cek Darah", 250000, "Lab"}));
    insertLastTindakan(LT, alokasiTindakan({"TM003", "Rontgen", 350000, "Radiologi"}));
    /* Urutan Insert Last: TM001 -> TM002 -> TM003 */
    assert(countTindakan(LT) == 3);
    assert(LT.first->info.kodeTindakan == "TM001");
    assert(LT.first->next->info.kodeTindakan == "TM002");
    assert(LT.first->next->next->info.kodeTindakan == "TM003");

    assert(findTindakan(LT, "TM002") != nullptr);
    assert(findTindakan(LT, "TM999") == nullptr);

    /* Tambahkan beberapa relasi memakai TM002 dan TM001 */
    insertLastRekam(LR, alokasiRekam({"R001", "P001", "TM002", "2026-11-10", "D001", "Normal", 250000}));
    insertLastRekam(LR, alokasiRekam({"R002", "P002", "TM002", "2026-11-11", "D001", "Tinggi", 260000}));
    insertLastRekam(LR, alokasiRekam({"R003", "P001", "TM001", "2026-11-12", "D002", "Baik", 150000}));
    assert(countRekam(LR) == 3);

    int hapusRelasi = 0;
    bool ok = false;
    hapusTindakanTerintegrasi(LT, LR, "TM002", hapusRelasi, ok);
    assert(ok && hapusRelasi == 2);
    assert(countTindakan(LT) == 2);
    assert(findTindakan(LT, "TM002") == nullptr);
    assert(countRekam(LR) == 1);
    assert(findRekamById(LR, "R003") != nullptr);

    clearListRekam(LR);
    clearListTindakan(LT);
    lulus = lulus + 1;
    cout << "  -> LULUS" << endl;
}

static void jalankanUjiListRekamDanValidasi(int &lulus) {
    cout << "[TEST C] List Rekam Tindakan (Validasi Referensi, Duplikasi, Hapus Tunggal)..." << endl;
    ListPasien LP;
    ListTindakan LT;
    ListRekam LR;
    BSTPasien T;
    createListPasien(LP);
    createListTindakan(LT);
    createListRekam(LR);
    createBST(T);

    bool ok = false;
    string pesan = "";
    tambahPasienTerintegrasi(LP, T, {"P001", "Andi", 25, "Bandung"}, ok, pesan);
    assert(ok);
    tambahTindakanTervalidasi(LT, {"TM001", "Konsultasi", 150000, "Konsultasi"}, ok, pesan);
    assert(ok);

    /* Tolak pasien tidak ditemukan */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P999", "TM001", "2026-11-10", "D001", "Catatan", 150000}, ok, pesan);
    assert(!ok);

    /* Tolak tindakan tidak ditemukan */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P001", "TM999", "2026-11-10", "D001", "Catatan", 150000}, ok, pesan);
    assert(!ok);

    /* Tolak tanggal tidak valid (2026 bukan tahun kabisat -> Feb 29 tidak valid) */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P001", "TM001", "2026-02-29", "D001", "Catatan", 150000}, ok, pesan);
    assert(!ok);

    /* Terima tahun kabisat valid 2024-02-29 */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P001", "TM001", "2024-02-29", "D001", "Catatan", 150000}, ok, pesan);
    assert(ok);

    /* Tolak duplikasi ID rekam dan biaya negatif */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P001", "TM001", "2026-11-10", "D001", "Catatan", 150000}, ok, pesan);
    assert(!ok);
    tambahRekamTervalidasi(LP, LT, LR, {"R002", "P001", "TM001", "2026-11-10", "D001", "Catatan", -100}, ok, pesan);
    assert(!ok);

    assert(isPasienMemilikiTindakan(LR, "P001", "TM001"));
    assert(!isPasienMemilikiTindakan(LR, "P001", "TM002"));

    /* Hapus satu rekam tidak menghapus pasien atau tindakan */
    deleteRekamById(LR, "R001", ok);
    assert(ok);
    assert(isEmptyRekam(LR));
    assert(findPasien(LP, "P001") != nullptr);
    assert(findTindakan(LT, "TM001") != nullptr);

    clearListRekam(LR);
    clearBST(T);
    clearListPasien(LP);
    clearListTindakan(LT);
    lulus = lulus + 1;
    cout << "  -> LULUS" << endl;
}

static void jalankanUjiBSTPasien(int &lulus) {
    cout << "[TEST D] BST Pasien (Insert, Search, Delete Leaf/1-Child/2-Child, Min/Max/Height/Count)..." << endl;
    ListPasien LP;
    BSTPasien T;
    createListPasien(LP);
    createBST(T);

    assert(isEmptyBST(T));
    assert(heightBST(T) == 0);
    assert(countNodesBST(T) == 0);
    assert(findMinBST(T) == nullptr);
    assert(findMaxBST(T) == nullptr);

    bool ok = false;
    string pesan = "";
    string ids[7] = {"P004", "P002", "P006", "P001", "P003", "P007", "P005"};
    /* Masukkan 6 node dulu agar P006 punya 1 anak (P007) */
    int i = 0;
    while (i < 6) {
        tambahPasienTerintegrasi(LP, T, {ids[i], "Pasien_" + ids[i], 20 + i, "Alamat"}, ok, pesan);
        assert(ok);
        i = i + 1;
    }

    assert(countNodesBST(T) == 6);
    assert(heightBST(T) == 3);
    assert(findMinBST(T)->idPasien == "P001");
    assert(findMaxBST(T)->idPasien == "P007");
    assert(searchBST(T, "P003")->refPasien->info.nama == "Pasien_P003");
    assert(searchBST(T, "P999") == nullptr);

    inOrderBST(T);
    preOrderBST(T);
    postOrderBST(T);

    int kasus = 0;
    /* Kasus 1: Delete leaf (P001) */
    deleteBST(T, "P001", kasus, ok);
    assert(ok && kasus == 1);
    assert(countNodesBST(T) == 5);
    assert(findMinBST(T)->idPasien == "P002");

    /* Kasus 2: Delete 1 anak (P006 hanya punya kanan P007) */
    deleteBST(T, "P006", kasus, ok);
    assert(ok && kasus == 2);
    assert(countNodesBST(T) == 4);
    assert(searchBST(T, "P007") != nullptr);
    assert(T.root->right->idPasien == "P007");

    /* Tambahkan P005 & P008 agar P007 atau root P004 punya 2 anak, uji Kasus 3 */
    tambahPasienTerintegrasi(LP, T, {"P005", "Pasien_P005", 33, "Alamat"}, ok, pesan);
    assert(ok);
    /* Sekarang root P004 punya kiri P002 (anak kanan P003) dan kanan P007 (anak kiri P005) */
    deleteBST(T, "P004", kasus, ok);
    assert(ok && kasus == 3);
    /* Successor P004 adalah P005, pastikan refPasien ikut berpindah ke Pasien_P005! */
    assert(T.root->idPasien == "P005");
    assert(T.root->refPasien != nullptr);
    assert(T.root->refPasien->info.nama == "Pasien_P005");
    assert(searchBST(T, "P004") == nullptr);
    assert(countNodesBST(T) == 4);

    clearBST(T);
    clearListPasien(LP);
    lulus = lulus + 1;
    cout << "  -> LULUS" << endl;
}

static void jalankanUjiFiturKhususDanIntegrasi(int &lulus) {
    cout << "[TEST E & F] Empat Fitur Khusus, Fitur Opsional, dan Integrasi MLL + BST..." << endl;
    ListPasien LP;
    ListTindakan LT;
    ListRekam LR;
    BSTPasien T;
    createListPasien(LP);
    createListTindakan(LT);
    createListRekam(LR);
    createBST(T);

    bool ok = false;
    string pesan = "";

    tambahPasienTerintegrasi(LP, T, {"P004", "Dewi Lestari", 34, "Dago"}, ok, pesan);
    tambahPasienTerintegrasi(LP, T, {"P002", "Siti Aminah", 42, "Asia Afrika"}, ok, pesan);
    tambahPasienTerintegrasi(LP, T, {"P001", "Andi Pratama", 25, "Soekarno Hatta"}, ok, pesan);

    tambahTindakanTervalidasi(LT, {"TM001", "Konsultasi Umum", 150000, "Konsultasi"}, ok, pesan);
    tambahTindakanTervalidasi(LT, {"TM002", "Cek Darah Lengkap", 250000, "Lab"}, ok, pesan);
    tambahTindakanTervalidasi(LT, {"TM003", "Rontgen Toraks", 350000, "Radiologi"}, ok, pesan);

    /* Rekam sengaja tidak urut tanggal untuk P001 */
    tambahRekamTervalidasi(LP, LT, LR, {"R001", "P001", "TM001", "2026-10-05", "D001", "Demam", 150000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R002", "P001", "TM002", "2026-11-15", "D002", "Darah", 275000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R003", "P001", "TM001", "2026-11-15", "D001", "Kontrol", 150000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R004", "P001", "TM003", "2026-11-08", "D003", "Paru", 360000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R005", "P001", "TM001", "2026-12-01", "D001", "Selesai", 160000}, ok, pesan);

    /* Tambahan untuk P002 dan P004 (kombinasi TM001 + TM002 dan frekuensi seri) */
    tambahRekamTervalidasi(LP, LT, LR, {"R006", "P002", "TM002", "2026-11-10", "D002", "Normal", 250000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R007", "P002", "TM001", "2026-11-10", "D001", "Baik", 150000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R008", "P004", "TM002", "2026-11-18", "D002", "Stabil", 250000}, ok, pesan);
    tambahRekamTervalidasi(LP, LT, LR, {"R009", "P004", "TM002", "2026-11-20", "D002", "Ulang", 250000}, ok, pesan);

    /* Fitur 1: Riwayat P001 */
    tampilkanRiwayatTindakanPasien(LP, LT, LR, "P001");

    /* Fitur 2: TM001=4, TM002=4 (seri!) */
    assert(countPelaksanaanByTindakan(LR, "TM001") == 4);
    assert(countPelaksanaanByTindakan(LR, "TM002") == 4);
    assert(countPasienUnikByTindakan(LR, "TM002") == 3);
    tampilkanTindakanTerpopuler(LT, LR);

    /* Fitur 3: Total biaya P001 periode 2026-11-01 s/d 2026-11-20 -> R004(360k) + R002(275k) + R003(150k) = 785000 */
    double total = 0.0;
    int jml = 0;
    bool valid = false;
    hitungDanTampilkanBiayaPeriode(LP, LT, LR, "P001", "2026-11-01", "2026-11-20", total, jml, valid);
    assert(valid && jml == 3 && total == 785000.0);

    /* Tolak periode terbalik */
    hitungDanTampilkanBiayaPeriode(LP, LT, LR, "P001", "2026-11-25", "2026-11-10", total, jml, valid);
    assert(!valid);

    /* Fitur 4: Kombinasi tindakan (TM001+TM002 muncul 2 kali: P001 tgl 15 dan P002 tgl 10) */
    analisisKombinasiTindakan(LP, LT, LR, true, "");
    analisisKombinasiTindakan(LP, LT, LR, false, "P002");

    /* Integrasi hapus pasien yang punya banyak relasi: P001 punya 5 rekam */
    int rekamTerhapus = 0;
    int kasusBST = 0;
    hapusPasienTerintegrasi(LP, LR, T, "P001", rekamTerhapus, kasusBST, ok);
    assert(ok);
    assert(rekamTerhapus == 5);
    assert(findPasien(LP, "P001") == nullptr);
    assert(searchBST(T, "P001") == nullptr);
    assert(countPasien(LP) == 2);
    assert(countNodesBST(T) == 2);
    assert(countRekam(LR) == 4);

    /* Pastikan list & BST sisa masih valid */
    assert(searchBST(T, "P002")->refPasien == findPasien(LP, "P002"));
    assert(searchBST(T, "P004")->refPasien == findPasien(LP, "P004"));

    clearListRekam(LR);
    clearBST(T);
    clearListPasien(LP);
    clearListTindakan(LT);
    lulus = lulus + 1;
    cout << "  -> LULUS" << endl;
}

int main() {
    cout << "=== PENGUJIAN OTOMATIS SISTEM PENGELOLAAN PASIEN & TINDAKAN MEDIS ===" << endl;
    int jumlahLulus = 0;

    jalankanUjiListPasien(jumlahLulus);
    jalankanUjiListTindakan(jumlahLulus);
    jalankanUjiListRekamDanValidasi(jumlahLulus);
    jalankanUjiBSTPasien(jumlahLulus);
    jalankanUjiFiturKhususDanIntegrasi(jumlahLulus);

    cout << endl << "SEMUA SUITE PENGUJIAN SELESAI: " << jumlahLulus << "/5 LULUS." << endl;
    return 0;
}
