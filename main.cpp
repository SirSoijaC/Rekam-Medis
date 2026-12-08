#include <iostream>
#include "pasien.h"
#include "tindakan.h"
#include "bst_pasien.h"
#include "rekam_tindakan.h"
using namespace std;

/* --- Helper Input Sederhana (Berparameter + I.S./F.S.) --- */

/* I.S. : prompt terdefinisi.
   F.S. : Membaca satu baris teks non-kosong ke hasil; eof = true jika input habis. */
static void bacaTeks(string prompt, string &hasil, bool &eof) {
    bool selesai = false;
    hasil = "";
    while (!selesai && !eof) {
        cout << prompt;
        if (!getline(cin >> ws, hasil)) {
            eof = true;
        } else if (hasil == "") {
            cout << "  [!] Input tidak boleh kosong." << endl;
        } else {
            selesai = true;
        }
    }
}

/* I.S. : prompt, minVal, maxVal terdefinisi.
   F.S. : Membaca bilangan bulat dalam rentang [minVal, maxVal] ke hasil. */
static void bacaInt(string prompt, int minVal, int maxVal, int &hasil, bool &eof) {
    bool selesai = false;
    hasil = minVal;
    while (!selesai && !eof) {
        cout << prompt;
        int nilai = 0;
        if (!(cin >> nilai)) {
            if (cin.eof()) {
                eof = true;
            } else {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "  [!] Input harus berupa angka bulat." << endl;
            }
        } else if (nilai < minVal || nilai > maxVal) {
            cout << "  [!] Nilai harus antara " << minVal << " sampai " << maxVal << "." << endl;
        } else {
            hasil = nilai;
            selesai = true;
        }
    }
}

/* I.S. : prompt terdefinisi.
   F.S. : Membaca bilangan desimal >= 0 ke hasil. */
static void bacaBiaya(string prompt, double &hasil, bool &eof) {
    bool selesai = false;
    hasil = 0;
    while (!selesai && !eof) {
        cout << prompt;
        double nilai = 0;
        if (!(cin >> nilai)) {
            if (cin.eof()) {
                eof = true;
            } else {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "  [!] Input harus berupa angka." << endl;
            }
        } else if (nilai < 0) {
            cout << "  [!] Biaya/tarif tidak boleh negatif." << endl;
        } else {
            hasil = nilai;
            selesai = true;
        }
    }
}

/* I.S. : prompt terdefinisi.
   F.S. : Membaca tanggal valid berformat YYYY-MM-DD ke tanggal. */
static void bacaTanggal(string prompt, string &tanggal, bool &eof) {
    bool selesai = false;
    tanggal = "";
    while (!selesai && !eof) {
        bacaTeks(prompt, tanggal, eof);
        if (!eof) {
            if (isTanggalValid(tanggal)) {
                selesai = true;
            } else {
                cout << "  [!] Format tanggal salah. Gunakan YYYY-MM-DD (contoh: 2026-11-15)." << endl;
            }
        }
    }
}

/* --- Data Contoh Terhubung --- */

/* I.S. : LP, LT, LR, T terdefinisi.
   F.S. : Memuat 6 pasien, 6 tindakan medis, dan 14 rekam tindakan contoh yang valid. */
static void muatDataContoh(ListPasien &LP, ListTindakan &LT, ListRekam &LR, BSTPasien &T) {
    bool ok = false;
    string pesan = "";

    Pasien dataPasien[6] = {
        {"P004", "Dewi Lestari", 34, "Jl. Dago No. 12"},
        {"P002", "Siti Aminah", 42, "Jl. Asia Afrika No. 88"},
        {"P006", "Rina Kartika", 29, "Jl. Buah Batu No. 45"},
        {"P001", "Andi Pratama", 25, "Jl. Soekarno Hatta No. 101"},
        {"P003", "Budi Santoso", 51, "Jl. Riau No. 19"},
        {"P007", "Eko Wijaya", 38, "Jl. Pasteur No. 7"}
    };
    int i = 0;
    while (i < 6) {
        tambahPasienTerintegrasi(LP, T, dataPasien[i], ok, pesan);
        i = i + 1;
    }

    TindakanMedis dataTindakan[6] = {
        {"TM001", "Konsultasi Dokter Umum", 150000, "Konsultasi"},
        {"TM002", "Pemeriksaan Darah Lengkap", 250000, "Laboratorium"},
        {"TM003", "Foto Rontgen Toraks", 350000, "Radiologi"},
        {"TM004", "Elektrokardiogram (EKG)", 300000, "Diagnostik"},
        {"TM005", "Terapi Nebulizer", 200000, "Terapi"},
        {"TM006", "Vaksinasi Influenza", 220000, "Preventif"}
    };
    i = 0;
    while (i < 6) {
        tambahTindakanTervalidasi(LT, dataTindakan[i], ok, pesan);
        i = i + 1;
    }

    RekamTindakan dataRekam[14] = {
        {"R001", "P001", "TM001", "2026-10-05", "D001", "Demam dan batuk", 150000},
        {"R002", "P001", "TM002", "2026-11-12", "D002", "Leukosit meningkat", 275000},
        {"R003", "P001", "TM001", "2026-11-12", "D001", "Evaluasi hasil lab", 150000},
        {"R004", "P001", "TM003", "2026-11-15", "D003", "Paru bersih", 350000},
        {"R005", "P001", "TM001", "2026-12-01", "D001", "Kontrol selesai", 160000},
        {"R006", "P002", "TM001", "2026-11-10", "D001", "Nyeri dada ringan", 150000},
        {"R007", "P002", "TM002", "2026-11-10", "D002", "Kolesterol normal", 250000},
        {"R008", "P002", "TM004", "2026-11-10", "D004", "Irama sinus normal", 320000},
        {"R009", "P003", "TM002", "2026-11-14", "D002", "Hb normal", 250000},
        {"R010", "P003", "TM003", "2026-11-14", "D003", "Tidak ada infiltrat", 360000},
        {"R011", "P004", "TM001", "2026-11-18", "D001", "Kontrol hipertensi", 150000},
        {"R012", "P001", "TM005", "2026-11-08", "D001", "Inhalasi pelega", 190000},
        {"R013", "P004", "TM002", "2026-11-18", "D002", "Gula darah normal", 260000},
        {"R014", "P006", "TM005", "2026-11-19", "D001", "Sesak mereda", 210000}
    };
    i = 0;
    while (i < 14) {
        tambahRekamTervalidasi(LP, LT, LR, dataRekam[i], ok, pesan);
        i = i + 1;
    }
}

/* --- Submenu Aplikasi --- */

/* I.S. : LP, LR, T, dan eof terdefinisi.
   F.S. : Menjalankan operasi Manajemen Pasien hingga pengguna memilih 0. */
static void menuPasien(ListPasien &LP, ListRekam &LR, BSTPasien &T, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 1. MANAJEMEN PASIEN ---" << endl;
        cout << "1. Tambah pasien\n2. Tampilkan seluruh pasien\n3. Cari pasien\n4. Hapus pasien\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-4): ", 0, 4, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                Pasien x;
                bacaTeks("ID Pasien (mis. P008): ", x.idPasien, eof);
                if (!eof) {
                    if (findPasien(LP, x.idPasien) != nullptr || searchBST(T, x.idPasien) != nullptr) {
                        cout << "  [!] ID Pasien sudah terdaftar." << endl;
                    } else {
                        bacaTeks("Nama Pasien: ", x.nama, eof);
                        if (!eof) bacaInt("Usia (0-150): ", 0, 150, x.usia, eof);
                        if (!eof) bacaTeks("Alamat: ", x.alamat, eof);
                        if (!eof) {
                            bool ok = false;
                            string pesan = "";
                            tambahPasienTerintegrasi(LP, T, x, ok, pesan);
                            cout << "  " << pesan << endl;
                        }
                    }
                }
            } else if (p == 2) {
                printListPasien(LP);
            } else if (p == 3) {
                string id = "";
                bacaTeks("ID Pasien yang dicari: ", id, eof);
                if (!eof) {
                    adrPasien node = findPasien(LP, id);
                    if (node == nullptr) {
                        cout << "  [!] Pasien tidak ditemukan." << endl;
                    } else {
                        cout << "  [OK] " << node->info.idPasien << " - " << node->info.nama
                             << " (" << node->info.usia << " th, " << node->info.alamat << ")" << endl;
                    }
                }
            } else if (p == 4) {
                string id = "";
                bacaTeks("ID Pasien yang akan dihapus: ", id, eof);
                if (!eof) {
                    int jmlRelasi = 0, kasusBST = 0;
                    bool ok = false;
                    hapusPasienTerintegrasi(LP, LR, T, id, jmlRelasi, kasusBST, ok);
                    if (!ok) {
                        cout << "  [!] Pasien tidak ditemukan." << endl;
                    } else {
                        cout << "  [OK] Pasien '" << id << "' dihapus (" << jmlRelasi
                             << " rekam ikut terhapus, BST tersinkron)." << endl;
                    }
                }
            }
        }
    }
}

/* I.S. : LT, LR, dan eof terdefinisi.
   F.S. : Menjalankan operasi Manajemen Tindakan Medis hingga pengguna memilih 0. */
static void menuTindakan(ListTindakan &LT, ListRekam &LR, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 2. MANAJEMEN TINDAKAN MEDIS ---" << endl;
        cout << "1. Tambah tindakan medis\n2. Tampilkan seluruh tindakan\n3. Cari tindakan\n4. Hapus tindakan\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-4): ", 0, 4, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                TindakanMedis x;
                bacaTeks("Kode Tindakan (mis. TM007): ", x.kodeTindakan, eof);
                if (!eof) {
                    if (findTindakan(LT, x.kodeTindakan) != nullptr) {
                        cout << "  [!] Kode Tindakan sudah terdaftar." << endl;
                    } else {
                        bacaTeks("Nama Tindakan: ", x.namaTindakan, eof);
                        if (!eof) bacaBiaya("Tarif Dasar: ", x.tarifDasar, eof);
                        if (!eof) bacaTeks("Kategori: ", x.kategori, eof);
                        if (!eof) {
                            bool ok = false;
                            string pesan = "";
                            tambahTindakanTervalidasi(LT, x, ok, pesan);
                            cout << "  " << pesan << endl;
                        }
                    }
                }
            } else if (p == 2) {
                printListTindakan(LT);
            } else if (p == 3) {
                string kode = "";
                bacaTeks("Kode Tindakan yang dicari: ", kode, eof);
                if (!eof) {
                    adrTindakan t = findTindakan(LT, kode);
                    if (t == nullptr) {
                        cout << "  [!] Tindakan tidak ditemukan." << endl;
                    } else {
                        cout << fixed;
                        cout.precision(0);
                        cout << "  [OK] " << t->info.kodeTindakan << " - " << t->info.namaTindakan
                             << " (" << t->info.kategori << ", Rp " << t->info.tarifDasar << ")" << endl;
                    }
                }
            } else if (p == 4) {
                string kode = "";
                bacaTeks("Kode Tindakan yang akan dihapus: ", kode, eof);
                if (!eof) {
                    int jmlRelasi = 0;
                    bool ok = false;
                    hapusTindakanTerintegrasi(LT, LR, kode, jmlRelasi, ok);
                    if (!ok) {
                        cout << "  [!] Tindakan tidak ditemukan." << endl;
                    } else {
                        cout << "  [OK] Tindakan '" << kode << "' dihapus (" << jmlRelasi
                             << " rekam terkait ikut terhapus)." << endl;
                    }
                }
            }
        }
    }
}

/* I.S. : LP, LT, LR, dan eof terdefinisi.
   F.S. : Menjalankan operasi Manajemen Rekam Tindakan hingga pengguna memilih 0. */
static void menuRekam(ListPasien LP, ListTindakan LT, ListRekam &LR, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 3. MANAJEMEN REKAM TINDAKAN ---" << endl;
        cout << "1. Tambah rekam tindakan\n2. Tampilkan seluruh rekam\n3. Cari rekam\n4. Hapus rekam\n5. Cek hubungan pasien & tindakan\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-5): ", 0, 5, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                RekamTindakan x;
                bacaTeks("ID Rekam (mis. R015): ", x.idRekam, eof);
                if (!eof && findRekamById(LR, x.idRekam) != nullptr) {
                    cout << "  [!] ID Rekam sudah terdaftar." << endl;
                } else if (!eof) {
                    bacaTeks("ID Pasien: ", x.idPasien, eof);
                    if (!eof && findPasien(LP, x.idPasien) == nullptr) {
                        cout << "  [!] Pasien tidak ditemukan." << endl;
                    } else if (!eof) {
                        bacaTeks("Kode Tindakan: ", x.kodeTindakan, eof);
                        if (!eof && findTindakan(LT, x.kodeTindakan) == nullptr) {
                            cout << "  [!] Tindakan tidak ditemukan." << endl;
                        } else if (!eof) {
                            bacaTanggal("Tanggal (YYYY-MM-DD): ", x.tanggalTindakan, eof);
                            if (!eof) bacaTeks("ID Dokter: ", x.idDokter, eof);
                            if (!eof) bacaTeks("Catatan Hasil: ", x.catatanHasil, eof);
                            if (!eof) bacaBiaya("Biaya Aktual: ", x.biayaAktual, eof);
                            if (!eof) {
                                bool ok = false;
                                string pesan = "";
                                tambahRekamTervalidasi(LP, LT, LR, x, ok, pesan);
                                cout << "  " << pesan << endl;
                            }
                        }
                    }
                }
            } else if (p == 2) {
                printListRekam(LR);
            } else if (p == 3) {
                string id = "";
                bacaTeks("ID Rekam yang dicari: ", id, eof);
                if (!eof) {
                    adrRekam r = findRekamById(LR, id);
                    if (r == nullptr) {
                        cout << "  [!] Rekam tidak ditemukan." << endl;
                    } else {
                        cout << fixed;
                        cout.precision(0);
                        cout << "  [OK] " << r->info.idRekam << " | " << r->info.tanggalTindakan
                             << " | Pasien: " << r->info.idPasien << " | Tindakan: " << r->info.kodeTindakan
                             << " | Dokter: " << r->info.idDokter << " | Rp " << r->info.biayaAktual
                             << " | " << r->info.catatanHasil << endl;
                    }
                }
            } else if (p == 4) {
                string id = "";
                bacaTeks("ID Rekam yang akan dihapus: ", id, eof);
                if (!eof) {
                    bool ok = false;
                    deleteRekamById(LR, id, ok);
                    cout << (ok ? "  [OK] Rekam dihapus (pasien & tindakan tetap ada)." : "  [!] Rekam tidak ditemukan.") << endl;
                }
            } else if (p == 5) {
                string idPas = "", kode = "";
                bacaTeks("ID Pasien: ", idPas, eof);
                if (!eof) bacaTeks("Kode Tindakan: ", kode, eof);
                if (!eof) {
                    if (findPasien(LP, idPas) == nullptr || findTindakan(LT, kode) == nullptr) {
                        cout << "  [!] Pasien atau tindakan tidak ditemukan." << endl;
                    } else {
                        bool ada = isPasienMemilikiTindakan(LR, idPas, kode);
                        cout << (ada ? "  [YA] Pasien memiliki hubungan dengan tindakan tersebut."
                                     : "  [TIDAK] Pasien belum pernah menerima tindakan tersebut.") << endl;
                    }
                }
            }
        }
    }
}

/* I.S. : LP, LT, LR, dan eof terdefinisi.
   F.S. : Menjalankan menu Riwayat dan Relasi (Fitur 1 serta display & counting MLL) hingga 0. */
static void menuRiwayatRelasi(ListPasien LP, ListTindakan LT, ListRekam LR, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 4. RIWAYAT DAN RELASI ---" << endl;
        cout << "1. Riwayat tindakan medis pasien\n2. Daftar pasien berdasarkan tindakan\n3. Jumlah tindakan per pasien\n4. Jumlah pasien per tindakan\n5. Tampilkan semua pasien beserta tindakannya\n6. Tampilkan semua tindakan beserta pasiennya\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-6): ", 0, 6, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                string id = "";
                bacaTeks("ID Pasien: ", id, eof);
                if (!eof) tampilkanRiwayatTindakanPasien(LP, LT, LR, id);
            } else if (p == 2) {
                string kode = "";
                bacaTeks("Kode Tindakan: ", kode, eof);
                if (!eof) tampilkanDaftarPasienBerdasarkanTindakan(LT, LP, LR, kode);
            } else if (p == 3) {
                string id = "";
                bacaTeks("ID Pasien: ", id, eof);
                if (!eof) {
                    if (findPasien(LP, id) == nullptr) {
                        cout << "  [!] Pasien tidak ditemukan." << endl;
                    } else {
                        cout << "  Jumlah tindakan pasien " << id << ": " << countTindakanByPasien(LR, id) << endl;
                    }
                }
            } else if (p == 4) {
                string kode = "";
                bacaTeks("Kode Tindakan: ", kode, eof);
                if (!eof) {
                    if (findTindakan(LT, kode) == nullptr) {
                        cout << "  [!] Tindakan tidak ditemukan." << endl;
                    } else {
                        cout << "  Jumlah pasien unik: " << countPasienUnikByTindakan(LR, kode)
                             << " (total pelaksanaan: " << countPelaksanaanByTindakan(LR, kode) << "x)" << endl;
                    }
                }
            } else if (p == 5) {
                tampilkanSemuaPasienBesertaTindakan(LP, LT, LR);
            } else if (p == 6) {
                tampilkanSemuaTindakanBesertaPasien(LT, LP, LR);
            }
        }
    }
}

/* I.S. : LP, LT, LR, dan eof terdefinisi.
   F.S. : Menjalankan Fitur Khusus 2, 3, dan 4 pada menu Analisis Tindakan Medis hingga 0. */
static void menuAnalisis(ListPasien LP, ListTindakan LT, ListRekam LR, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 5. ANALISIS TINDAKAN MEDIS ---" << endl;
        cout << "1. Tindakan medis paling sering dilakukan\n2. Total biaya pasien berdasarkan periode\n3. Analisis kombinasi tindakan medis\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-3): ", 0, 3, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                tampilkanTindakanTerpopuler(LT, LR);
            } else if (p == 2) {
                string id = "", tAwal = "", tAkhir = "";
                bacaTeks("ID Pasien: ", id, eof);
                if (!eof) bacaTanggal("Tanggal Awal (YYYY-MM-DD): ", tAwal, eof);
                if (!eof) bacaTanggal("Tanggal Akhir (YYYY-MM-DD): ", tAkhir, eof);
                if (!eof) {
                    double total = 0;
                    int jml = 0;
                    bool valid = false;
                    hitungDanTampilkanBiayaPeriode(LP, LT, LR, id, tAwal, tAkhir, total, jml, valid);
                }
            } else if (p == 3) {
                int mode = 1;
                bacaInt("Cakupan (1=Seluruh Pasien, 2=Pasien Tertentu): ", 1, 2, mode, eof);
                if (!eof) {
                    if (mode == 1) {
                        analisisKombinasiTindakan(LP, LT, LR, true, "");
                    } else {
                        string id = "";
                        bacaTeks("ID Pasien: ", id, eof);
                        if (!eof) analisisKombinasiTindakan(LP, LT, LR, false, id);
                    }
                }
            }
        }
    }
}

/* I.S. : LP, T, dan eof terdefinisi.
   F.S. : Menjalankan seluruh operasi wajib BST Pasien hingga 0. */
static void menuBST(ListPasien &LP, BSTPasien &T, bool &eof) {
    bool kembali = false;
    while (!kembali && !eof) {
        cout << "\n--- 6. BINARY SEARCH TREE PASIEN ---" << endl;
        cout << "1. Insert BST\n2. Search BST\n3. Delete BST\n4. In-order traversal\n5. Pre-order traversal\n"
             << "6. Post-order traversal\n7. Nilai minimum\n8. Nilai maksimum\n9. Tinggi pohon\n10. Jumlah node\n0. Kembali\n";
        int p = 0;
        bacaInt("Pilih (0-10): ", 0, 10, p, eof);
        if (!eof) {
            if (p == 0) {
                kembali = true;
            } else if (p == 1) {
                string id = "";
                bacaTeks("ID Pasien (Key BST): ", id, eof);
                if (!eof) {
                    adrPasien ref = findPasien(LP, id);
                    bool ok = false;
                    insertBST(T, id, ref, ok);
                    cout << (ok ? "  [OK] Node disisipkan ke BST." : "  [!] Key sudah ada di BST.") << endl;
                }
            } else if (p == 2) {
                string id = "";
                bacaTeks("ID Pasien yang dicari: ", id, eof);
                if (!eof) {
                    adrBST node = searchBST(T, id);
                    if (node == nullptr) {
                        cout << "  [!] Tidak ditemukan di BST." << endl;
                    } else {
                        cout << "  [OK] Ditemukan: " << node->idPasien;
                        if (node->refPasien != nullptr) cout << " (" << node->refPasien->info.nama << ")";
                        cout << endl;
                    }
                }
            } else if (p == 3) {
                string id = "";
                bacaTeks("ID Pasien yang dihapus dari BST: ", id, eof);
                if (!eof) {
                    int kasus = 0;
                    bool ok = false;
                    deleteBST(T, id, kasus, ok);
                    if (!ok) {
                        cout << "  [!] Key tidak ditemukan di BST." << endl;
                    } else {
                        cout << "  [OK] Node dihapus (Kasus ";
                        if (kasus == 1) cout << "Daun";
                        else if (kasus == 2) cout << "Satu Anak";
                        else cout << "Dua Anak";
                        cout << ")." << endl;
                    }
                }
            } else if (p == 4) {
                inOrderBST(T);
            } else if (p == 5) {
                preOrderBST(T);
            } else if (p == 6) {
                postOrderBST(T);
            } else if (p == 7) {
                adrBST m = findMinBST(T);
                cout << (m != nullptr ? "  [OK] Minimum: " + m->idPasien : "  [!] BST kosong.") << endl;
            } else if (p == 8) {
                adrBST m = findMaxBST(T);
                cout << (m != nullptr ? "  [OK] Maksimum: " + m->idPasien : "  [!] BST kosong.") << endl;
            } else if (p == 9) {
                cout << "  [OK] Tinggi pohon BST: " << heightBST(T) << endl;
                printStructureBST(T);
            } else if (p == 10) {
                cout << "  [OK] Jumlah node BST: " << countNodesBST(T) << endl;
            }
        }
    }
}

int main() {
    ListPasien LP;
    ListTindakan LT;
    ListRekam LR;
    BSTPasien T;

    createListPasien(LP);
    createListTindakan(LT);
    createListRekam(LR);
    createBST(T);
    muatDataContoh(LP, LT, LR, T);

    cout << "======================================================" << endl;
    cout << " SISTEM PENGELOLAAN PASIEN & TINDAKAN MEDIS (TOPIK 22)" << endl;
    cout << " Data contoh dimuat: " << countPasien(LP) << " Pasien, "
         << countTindakan(LT) << " Tindakan, " << countRekam(LR) << " Rekam." << endl;
    cout << "======================================================" << endl;

    bool berjalan = true;
    bool eof = false;
    while (berjalan && !eof) {
        cout << "\n=== MENU UTAMA ===" << endl;
        cout << "1. Manajemen Pasien\n2. Manajemen Tindakan Medis\n3. Manajemen Rekam Tindakan\n"
             << "4. Riwayat dan Relasi\n5. Analisis Tindakan Medis\n6. Binary Search Tree Pasien\n0. Keluar\n";
        int menu = 0;
        bacaInt("Pilih menu (0-6): ", 0, 6, menu, eof);
        if (!eof) {
            if (menu == 0) berjalan = false;
            else if (menu == 1) menuPasien(LP, LR, T, eof);
            else if (menu == 2) menuTindakan(LT, LR, eof);
            else if (menu == 3) menuRekam(LP, LT, LR, eof);
            else if (menu == 4) menuRiwayatRelasi(LP, LT, LR, eof);
            else if (menu == 5) menuAnalisis(LP, LT, LR, eof);
            else if (menu == 6) menuBST(LP, T, eof);
        }
    }

    clearListRekam(LR);
    clearBST(T);
    clearListPasien(LP);
    clearListTindakan(LT);
    cout << "Program selesai. Memori dibersihkan." << endl;
    return 0;
}
