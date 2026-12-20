#include <iostream>
#include <string>
#include "Child.h"
#include "Parent.h"
#include "BST.h"

using namespace std;

int main() {
    // Login khusus CEO & Admin (maksimal 3 kali percobaan)
    string username, password, role = "";
    bool loginBerhasil = false;
    int percobaan = 0;

    while (percobaan < 3 && !loginBerhasil) {
        cout << "+------------------------------------------+" << endl;
        cout << "|         LOGIN SISTEM PENUGASAN           |" << endl;
        cout << "+------------------------------------------+" << endl;
        cout << "Username : ";
        cin >> username;
        cout << "Password : ";
        cin >> password;

        if (username == "ceo" && password == "ceo123") {
            role = "CEO";
            loginBerhasil = true;
        } else if (username == "admin" && password == "admin123") {
            role = "Admin";
            loginBerhasil = true;
        } else {
            percobaan++;
            cout << "Akses ditolak! Hanya CEO atau Admin yang diizinkan." << endl;
            if (percobaan < 3) {
                cout << "Sisa percobaan: " << (3 - percobaan) << "\n" << endl;
            }
        }
    }

    if (!loginBerhasil) {
        cout << "Percobaan login habis. Program ditutup." << endl;
        return 0;
    }

    listParent L;
    adrproyek firstChild;
    adrBST root;

    createListKaryawan(L);
    createListProyek(firstChild);
    createTree(root);

    // Data awal 10 karyawan
    infoParent k1;
    k1.idKaryawan = "K05";
    k1.nama = "Link";
    k1.keahlian[0] = "Backend";
    k1.keahlian[1] = "Security";
    k1.jumlahKeahlian = 2;
    k1.kapasitas = 100;
    adrParent p1 = insertKaryawan(L, k1);
    insertBST(root, createNodeBST(p1));

    infoParent k2;
    k2.idKaryawan = "K02";
    k2.nama = "Cloud_Strife";
    k2.keahlian[0] = "Backend";
    k2.keahlian[1] = "Cloud";
    k2.jumlahKeahlian = 2;
    k2.kapasitas = 100;
    adrParent p2 = insertKaryawan(L, k2);
    insertBST(root, createNodeBST(p2));

    infoParent k3;
    k3.idKaryawan = "K08";
    k3.nama = "Zhongli_Liyue";
    k3.keahlian[0] = "Database";
    k3.keahlian[1] = "Backend";
    k3.jumlahKeahlian = 2;
    k3.kapasitas = 100;
    adrParent p3 = insertKaryawan(L, k3);
    insertBST(root, createNodeBST(p3));

    infoParent k4;
    k4.idKaryawan = "K01";
    k4.nama = "Zelda";
    k4.keahlian[0] = "AI_ML";
    k4.keahlian[1] = "Data_Science";
    k4.jumlahKeahlian = 2;
    k4.kapasitas = 100;
    adrParent p4 = insertKaryawan(L, k4);
    insertBST(root, createNodeBST(p4));

    infoParent k5;
    k5.idKaryawan = "K04";
    k5.nama = "Sephiroth";
    k5.keahlian[0] = "Frontend";
    k5.keahlian[1] = "UIUX";
    k5.jumlahKeahlian = 2;
    k5.kapasitas = 90;
    adrParent p5 = insertKaryawan(L, k5);
    insertBST(root, createNodeBST(p5));

    infoParent k6;
    k6.idKaryawan = "K07";
    k6.nama = "Kratos";
    k6.keahlian[0] = "Security";
    k6.keahlian[1] = "DevOps";
    k6.jumlahKeahlian = 2;
    k6.kapasitas = 100;
    adrParent p6 = insertKaryawan(L, k6);
    insertBST(root, createNodeBST(p6));

    infoParent k7;
    k7.idKaryawan = "K10";
    k7.nama = "Dante";
    k7.keahlian[0] = "Mobile";
    k7.keahlian[1] = "Backend";
    k7.jumlahKeahlian = 2;
    k7.kapasitas = 90;
    adrParent p7 = insertKaryawan(L, k7);
    insertBST(root, createNodeBST(p7));

    infoParent k8;
    k8.idKaryawan = "K03";
    k8.nama = "Arthur_Morgan";
    k8.keahlian[0] = "AI_ML";
    k8.keahlian[1] = "Database";
    k8.jumlahKeahlian = 2;
    k8.kapasitas = 100;
    adrParent p8 = insertKaryawan(L, k8);
    insertBST(root, createNodeBST(p8));

    infoParent k9;
    k9.idKaryawan = "K06";
    k9.nama = "Geralt_Rivia";
    k9.keahlian[0] = "DevOps";
    k9.keahlian[1] = "Cloud";
    k9.jumlahKeahlian = 2;
    k9.kapasitas = 100;
    adrParent p9 = insertKaryawan(L, k9);
    insertBST(root, createNodeBST(p9));

    infoParent k10;
    k10.idKaryawan = "K09";
    k10.nama = "Aerith_Gainsborough";
    k10.keahlian[0] = "UIUX";
    k10.keahlian[1] = "Frontend";
    k10.jumlahKeahlian = 2;
    k10.kapasitas = 80;
    adrParent p10 = insertKaryawan(L, k10);
    insertBST(root, createNodeBST(p10));

    // Data awal 10 master proyek
    adrproyek pr1  = createElemenProyek("P01", "API_Microservices", "Backend_Dev", "Backend", "Senin_09.00", 45, "Ongoing");
    adrproyek pr2  = createElemenProyek("P02", "Audit_Keamanan", "Security_Analyst", "Security", "Rabu_13.00", 30, "Done");
    adrproyek pr3  = createElemenProyek("P03", "Cloud_Migration", "Cloud_Engineer", "Cloud", "Selasa_10.00", 50, "Ongoing");
    adrproyek pr4  = createElemenProyek("P04", "Optimasi_Query", "DB_Admin", "Database", "Senin_09.00", 40, "Ongoing");
    adrproyek pr5  = createElemenProyek("P05", "Chatbot_AI", "ML_Engineer", "AI_ML", "Kamis_14.00", 60, "Ongoing");
    adrproyek pr6  = createElemenProyek("P06", "Redesign_Portal", "Frontend_Dev", "Frontend", "Selasa_10.00", 55, "Ongoing");
    adrproyek pr7  = createElemenProyek("P07", "Pipeline_CICD", "DevOps_Eng", "DevOps", "Jumat_09.00", 35, "Done");
    adrproyek pr8  = createElemenProyek("P08", "Firewall_Sistem", "SecOps_Eng", "Security", "Senin_09.00", 40, "Ongoing");
    adrproyek pr9  = createElemenProyek("P09", "Aplikasi_Android", "Mobile_Dev", "Mobile", "Rabu_13.00", 50, "Ongoing");
    adrproyek pr10 = createElemenProyek("P10", "Desain_Dashboard", "UIUX_Designer", "UIUX", "Kamis_14.00", 25, "Ongoing");

    insertLastProyek(firstChild, pr1);
    insertLastProyek(firstChild, pr2);
    insertLastProyek(firstChild, pr3);
    insertLastProyek(firstChild, pr4);
    insertLastProyek(firstChild, pr5);
    insertLastProyek(firstChild, pr6);
    insertLastProyek(firstChild, pr7);
    insertLastProyek(firstChild, pr8);
    insertLastProyek(firstChild, pr9);
    insertLastProyek(firstChild, pr10);

    // Relasi awal
    insertRelasi(p1, pr1);
    insertRelasi(p1, pr2);
    insertRelasi(p2, pr3);
    insertRelasi(p3, pr4);
    insertRelasi(p4, pr5);
    insertRelasi(p5, pr6);
    insertRelasi(p6, pr7);
    insertRelasi(p6, pr8);
    insertRelasi(p7, pr9);
    insertRelasi(p9, pr3);

    int pil = -1;
    while (pil != 0) {
        cout << "\n+-----------------------------------------------------------------------------+" << endl;
        cout << "|                      SISTEM PENUGASAN PROYEK KARYAWAN                       |" << endl;
        if (role == "CEO") {
            cout << "| Login sebagai: CEO                                                          |" << endl;
        } else {
            cout << "| Login sebagai: Admin                                                        |" << endl;
        }
        cout << "+--------------------------------------+--------------------------------------+" << endl;
        cout << "| [ KARYAWAN ]                         | [ PROYEK ]                           |" << endl;
        cout << "|  1. Tambah Karyawan                  | 10. Tambah Proyek                    |" << endl;
        cout << "|  2. Tampilkan Karyawan               | 11. Tampilkan Semua Proyek           |" << endl;
        cout << "|  3. Cari & Cek Beban Karyawan        | 12. Cari Proyek (ID)                 |" << endl;
        cout << "|  4. Update Karyawan                  | 13. Update Proyek / Status           |" << endl;
        cout << "|  5. Hapus Karyawan                   | 14. Urutkan Proyek (Beban Max)       |" << endl;
        cout << "|  6. Filter Karyawan                  | 15. Filter & Cek Jadwal Proyek       |" << endl;
        cout << "+--------------------------------------+ 16. Statistik Proyek                 |" << endl;
        cout << "| [ PENUGASAN & REKOMENDASI ]          | 17. Hapus Proyek                     |" << endl;
        cout << "|  7. Tugaskan Proyek ke Karyawan      +--------------------------------------+" << endl;
        cout << "|  8. Cabut / Cek Relasi Proyek        | [ SISTEM ]                           |" << endl;
        cout << "|  9. Rekomendasi & Tugaskan Terbaik   |  0. Keluar                           |" << endl;
        cout << "+--------------------------------------+--------------------------------------+" << endl;
        cout << "Pilih menu [0-17]: ";
        cin >> pil;

        if (pil == 1) {
            infoParent x;
            cout << "ID Karyawan : ";
            cin >> x.idKaryawan;
            if (findKaryawan(L, x.idKaryawan) != nullptr) {
                cout << "ID Karyawan sudah terdaftar." << endl;
            } else {
                cout << "Nama (tanpa spasi, pakai _) : ";
                cin >> x.nama;
                cout << "Kapasitas (0-100)           : ";
                cin >> x.kapasitas;
                cout << "Jumlah Keahlian (1-10)      : ";
                cin >> x.jumlahKeahlian;

                if (x.kapasitas < 0 || x.kapasitas > 100 || x.jumlahKeahlian < 1 || x.jumlahKeahlian > 10) {
                    cout << "Data kapasitas atau jumlah keahlian tidak valid." << endl;
                } else {
                    for (int i = 0; i < x.jumlahKeahlian; i++) {
                        cout << "  Keahlian ke-" << i + 1 << " : ";
                        cin >> x.keahlian[i];
                    }
                    adrParent baru = insertKaryawan(L, x);
                    if (baru != nullptr) {
                        insertBST(root, createNodeBST(baru));
                        cout << "Karyawan berhasil ditambahkan." << endl;
                    } else {
                        cout << "Gagal menambahkan karyawan." << endl;
                    }
                }
            }
        } else if (pil == 2) {
            int sub;
            cout << "Tampilkan (1 = Semua, 2 = Urut ID, 3 = Nganggur): ";
            cin >> sub;
            cout << endl;
            if (sub == 1) {
                showKaryawan(L);
            } else if (sub == 2) {
                if (root == nullptr) {
                    cout << "Data karyawan masih kosong." << endl;
                } else {
                    cout << "Daftar Karyawan (Urut ID):" << endl;
                    showInOrderBST(root);
                }
            } else if (sub == 3) {
                showKaryawanNganggur(L);
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 3) {
            string id;
            cout << "ID Karyawan: ";
            cin >> id;
            adrBST hasil = searchBST(root, id);
            if (hasil != nullptr && hasil->ptrParent != nullptr) {
                adrParent P = hasil->ptrParent;
                cout << endl;
                printKaryawan(P);
                if (isKaryawanNganggur(P)) {
                    cout << "Status         : Nganggur / Idle" << endl;
                } else {
                    cout << "Status         : Aktif" << endl;
                }
                cout << "Beban Kerja    : " << hitungBebanKerja(P) << "/" << P->info.kapasitas << "%" << endl;
                cout << "Sisa Kapasitas : " << sisaKapasitas(P) << "%" << endl;
            } else {
                cout << "Karyawan tidak ditemukan." << endl;
            }
        } else if (pil == 4) {
            string id;
            cout << "ID Karyawan yang diupdate: ";
            cin >> id;
            if (findKaryawan(L, id) == nullptr) {
                cout << "Karyawan tidak ditemukan." << endl;
            } else {
                infoParent x;
                x.idKaryawan = id;
                cout << "Nama Baru (tanpa spasi) : ";
                cin >> x.nama;
                cout << "Kapasitas Baru (0-100)  : ";
                cin >> x.kapasitas;
                cout << "Jumlah Keahlian (1-10)  : ";
                cin >> x.jumlahKeahlian;

                if (x.kapasitas < 0 || x.kapasitas > 100 || x.jumlahKeahlian < 1 || x.jumlahKeahlian > 10) {
                    cout << "Data kapasitas atau jumlah keahlian tidak valid." << endl;
                } else {
                    for (int i = 0; i < x.jumlahKeahlian; i++) {
                        cout << "  Keahlian ke-" << i + 1 << " : ";
                        cin >> x.keahlian[i];
                    }
                    if (updateKaryawan(L, id, x)) {
                        cout << "Data karyawan berhasil diupdate." << endl;
                    } else {
                        cout << "Update gagal." << endl;
                    }
                }
            }
        } else if (pil == 5) {
            string id;
            cout << "ID Karyawan yang dihapus: ";
            cin >> id;
            if (findKaryawan(L, id) == nullptr) {
                cout << "Karyawan tidak ditemukan." << endl;
            } else {
                deleteNodeBST(root, id);
                deleteKaryawan(L, id);
                cout << "Karyawan berhasil dihapus." << endl;
            }
        } else if (pil == 6) {
            int sub;
            cout << "Filter berdasarkan (1 = Keahlian, 2 = Minimal Sisa Kapasitas): ";
            cin >> sub;
            if (sub == 1) {
                string skill;
                cout << "Masukkan keahlian: ";
                cin >> skill;
                cout << endl;
                showKaryawanCocok(L, skill);
            } else if (sub == 2) {
                if (root == nullptr) {
                    cout << "Data karyawan masih kosong." << endl;
                } else {
                    int minSisa;
                    cout << "Minimal sisa kapasitas (%): ";
                    cin >> minSisa;
                    if (minSisa < 0 || minSisa > 100) {
                        cout << "Masukkan angka 0 sampai 100." << endl;
                    } else {
                        cout << endl;
                        showBySisaKapasitasBST(root, minSisa);
                    }
                }
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 7) {
            string idK, idP;
            cout << "ID Karyawan : ";
            cin >> idK;
            cout << "ID Proyek   : ";
            cin >> idP;

            adrBST nodeK = searchBST(root, idK);
            adrproyek C = searchProyek(firstChild, idP);
            if (nodeK == nullptr || nodeK->ptrParent == nullptr) {
                cout << "Karyawan tidak ditemukan." << endl;
            } else if (C == nullptr) {
                cout << "Proyek tidak ditemukan." << endl;
            } else {
                tugaskanProyek(nodeK->ptrParent, C);
            }
        } else if (pil == 8) {
            int sub;
            cout << "Pilih aksi (1 = Cabut Penugasan, 2 = Cek Relasi): ";
            cin >> sub;
            if (sub == 1 || sub == 2) {
                string idK, idP;
                cout << "ID Karyawan : ";
                cin >> idK;
                cout << "ID Proyek   : ";
                cin >> idP;

                adrBST nodeK = searchBST(root, idK);
                if (nodeK == nullptr || nodeK->ptrParent == nullptr) {
                    cout << "Karyawan tidak ditemukan." << endl;
                } else if (sub == 1) {
                    if (deleteRelasi(nodeK->ptrParent, idP)) {
                        cout << "Penugasan proyek berhasil dicabut." << endl;
                    } else {
                        cout << "Karyawan tidak memegang proyek tersebut." << endl;
                    }
                } else {
                    if (findRelasi(nodeK->ptrParent, idP) != nullptr) {
                        cout << "Ya, " << nodeK->ptrParent->info.nama << " memegang proyek " << idP << "." << endl;
                    } else {
                        cout << "Tidak, " << nodeK->ptrParent->info.nama << " tidak memegang proyek " << idP << "." << endl;
                    }
                }
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 9) {
            if (root == nullptr) {
                cout << "Data karyawan masih kosong." << endl;
            } else {
                string idP;
                cout << "ID Proyek: ";
                cin >> idP;
                adrproyek C = searchProyek(firstChild, idP);
                if (C == nullptr) {
                    cout << "Proyek tidak ditemukan." << endl;
                } else {
                    int beban = 0;
                    if (C->info.status == "Ongoing") {
                        beban = C->info.porsiKerja;
                    }
                    adrParent terbaik = cariKandidatTerbaik(root, C->info.syaratKeahlian, beban, C->info.idProyek);
                    if (terbaik == nullptr) {
                        cout << "Tidak ada kandidat yang memenuhi syarat." << endl;
                    } else {
                        cout << "\nSemua Kandidat yang Cocok:" << endl;
                        showRekomendasiKandidat(root, C->info.syaratKeahlian, beban, C->info.idProyek);
                        cout << "\n=== KANDIDAT TERBAIK ===" << endl;
                        printKaryawan(terbaik);
                        int ya;
                        cout << "\nTugaskan proyek ke " << terbaik->info.nama << "? (1 = Ya, 0 = Tidak): ";
                        cin >> ya;
                        if (ya == 1) {
                            tugaskanProyek(terbaik, C);
                        }
                    }
                }
            }
        } else if (pil == 10) {
            string id, nama, peran, keahlian, jadwal, status;
            int porsi, pilihStat;

            cout << "ID Proyek : ";
            cin >> id;
            if (searchProyek(firstChild, id) != nullptr) {
                cout << "ID Proyek sudah terdaftar." << endl;
            } else {
                cout << "Nama Proyek (tanpa spasi) : ";
                cin >> nama;
                cout << "Peran (tanpa spasi)       : ";
                cin >> peran;
                cout << "Syarat Keahlian           : ";
                cin >> keahlian;
                cout << "Jadwal (misal Senin_09.00): ";
                cin >> jadwal;
                cout << "Porsi Kerja (0-100)       : ";
                cin >> porsi;

                if (porsi < 0 || porsi > 100) {
                    cout << "Porsi kerja harus 0 sampai 100." << endl;
                } else {
                    cout << "Status (1 = Ongoing, 2 = Done): ";
                    cin >> pilihStat;
                    if (pilihStat == 2) {
                        status = "Done";
                    } else {
                        status = "Ongoing";
                    }
                    adrproyek PBaru = createElemenProyek(id, nama, peran, keahlian, jadwal, porsi, status);
                    insertLastProyek(firstChild, PBaru);
                    cout << "Proyek berhasil ditambahkan." << endl;
                }
            }
        } else if (pil == 11) {
            cout << "\nDaftar Master Proyek:" << endl;
            showProyek(firstChild);
        } else if (pil == 12) {
            string id;
            cout << "ID Proyek: ";
            cin >> id;
            adrproyek P = searchProyek(firstChild, id);
            if (P != nullptr) {
                cout << "\nID     : " << P->info.idProyek << endl;
                cout << "Nama   : " << P->info.namaProyek << endl;
                cout << "Peran  : " << P->info.peran << endl;
                cout << "Skill  : " << P->info.syaratKeahlian << endl;
                cout << "Jadwal : " << P->info.jadwal << endl;
                cout << "Beban  : " << P->info.porsiKerja << "%" << endl;
                cout << "Status : " << P->info.status << endl;
            } else {
                cout << "Proyek tidak ditemukan." << endl;
            }
        } else if (pil == 13) {
            int sub;
            cout << "Update (1 = Detail Proyek, 2 = Status Ongoing/Done): ";
            cin >> sub;
            if (sub == 1) {
                string id, nama, peran, keahlian, jadwal;
                int porsi;
                cout << "ID Proyek yang diupdate: ";
                cin >> id;
                if (searchProyek(firstChild, id) == nullptr) {
                    cout << "Proyek tidak ditemukan." << endl;
                } else {
                    cout << "Nama Baru (tanpa spasi)  : ";
                    cin >> nama;
                    cout << "Peran Baru (tanpa spasi) : ";
                    cin >> peran;
                    cout << "Syarat Keahlian Baru     : ";
                    cin >> keahlian;
                    cout << "Jadwal Baru              : ";
                    cin >> jadwal;
                    cout << "Porsi Kerja Baru (0-100) : ";
                    cin >> porsi;

                    if (updateProyek(firstChild, id, nama, peran, keahlian, jadwal, porsi)) {
                        cout << "Detail proyek berhasil diupdate." << endl;
                    } else {
                        cout << "Update gagal." << endl;
                    }
                }
            } else if (sub == 2) {
                string id, statusBaru;
                int pilihStat;
                cout << "ID Proyek: ";
                cin >> id;
                if (searchProyek(firstChild, id) == nullptr) {
                    cout << "Proyek tidak ditemukan." << endl;
                } else {
                    cout << "Status Baru (1 = Ongoing, 2 = Done): ";
                    cin >> pilihStat;
                    if (pilihStat == 2) {
                        statusBaru = "Done";
                    } else {
                        statusBaru = "Ongoing";
                    }
                    updateStatusProyek(firstChild, id, statusBaru);
                    cout << "Status proyek diubah menjadi " << statusBaru << "." << endl;
                }
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 14) {
            sortProyekByBeban(firstChild);
            cout << "\nProyek berhasil diurutkan:" << endl;
            showProyek(firstChild);
        } else if (pil == 15) {
            int sub;
            cout << "Filter berdasarkan (1 = Status, 2 = Keahlian, 3 = Cek Kepadatan Jadwal): ";
            cin >> sub;
            if (sub == 1) {
                int pilihStat;
                string statusDicari;
                cout << "Pilih Status (1 = Ongoing, 2 = Done): ";
                cin >> pilihStat;
                if (pilihStat == 2) {
                    statusDicari = "Done";
                } else {
                    statusDicari = "Ongoing";
                }
                cout << "\nProyek berstatus " << statusDicari << ":" << endl;
                showProyekByStatus(firstChild, statusDicari);
            } else if (sub == 2) {
                string skill;
                cout << "Masukkan keahlian: ";
                cin >> skill;
                cout << endl;
                showProyekByKeahlian(firstChild, skill);
            } else if (sub == 3) {
                string jadwal;
                cout << "Masukkan jadwal (misal Senin_09.00): ";
                cin >> jadwal;
                cout << endl;
                showProyekByJadwal(firstChild, jadwal);
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 16) {
            cout << endl;
            showStatistikProyek(firstChild);
        } else if (pil == 17) {
            int sub;
            cout << "Hapus (1 = Satu Proyek, 2 = Semua Done, 3 = Semua Proyek [CEO]): ";
            cin >> sub;
            if (sub == 1) {
                string id;
                cout << "ID Proyek yang dihapus: ";
                cin >> id;
                if (searchProyek(firstChild, id) == nullptr) {
                    cout << "Proyek tidak ditemukan." << endl;
                } else {
                    hapusRelasiProyek(L, id);
                    deleteProyek(firstChild, id);
                    cout << "Proyek dan relasinya berhasil dihapus." << endl;
                }
            } else if (sub == 2) {
                int jml = hitungProyekSelesai(firstChild);
                if (jml == 0) {
                    cout << "Tidak ada proyek berstatus Done." << endl;
                } else {
                    adrproyek P = firstChild;
                    while (P != nullptr) {
                        if (P->info.status == "Done") {
                            hapusRelasiProyek(L, P->info.idProyek);
                        }
                        P = P->next;
                    }
                    deleteCompletedProyek(firstChild);
                    cout << jml << " proyek Done berhasil dibersihkan." << endl;
                }
            } else if (sub == 3) {
                if (role != "CEO") {
                    cout << "Akses ditolak! Hanya CEO yang dapat menghapus semua proyek." << endl;
                } else {
                    int yakin;
                    cout << "Hapus semua proyek? (1 = Ya, 0 = Batal): ";
                    cin >> yakin;
                    if (yakin == 1) {
                        adrproyek P = firstChild;
                        while (P != nullptr) {
                            hapusRelasiProyek(L, P->info.idProyek);
                            P = P->next;
                        }
                        deleteAllProyek(firstChild);
                        cout << "Semua proyek dan relasinya telah dihapus." << endl;
                    }
                }
            } else {
                cout << "Pilihan tidak tersedia." << endl;
            }
        } else if (pil == 0) {
            deleteAllBST(root);
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak tersedia." << endl;
        }
    }

    return 0;
}
