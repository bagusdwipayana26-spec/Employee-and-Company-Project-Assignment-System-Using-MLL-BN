#include <iostream>
#include "Child.h"

using namespace std;

void createListProyek(adrproyek &firstChild) {
    // I.S.: firstChild sembarang (belum terdefinisi).
    // F.S.: Terbentuk list proyek kosong dengan firstChild == nullptr.
    firstChild = nullptr;
}

adrproyek createElemenProyek(string id, string nama, string peran, string keahlian, string jadwal, int porsi, string status) {
    // I.S.: Terdefinisi data proyek berupa id, nama, peran, keahlian,
    //       jadwal, porsi, dan status.
    // F.S.: Mengembalikan pointer P menunjuk elemen proyek baru dengan
    //       seluruh atribut info terisi dan P->next == nullptr.
    adrproyek P = new elemenproyek;
    P->info.idProyek = id;
    P->info.namaProyek = nama;
    P->info.peran = peran;
    P->info.syaratKeahlian = keahlian;
    P->info.jadwal = jadwal;
    P->info.porsiKerja = porsi;
    P->info.status = status;
    P->next = nullptr;
    return P;
}

void insertLastProyek(adrproyek &firstChild, adrproyek P) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan elemen P.
    // F.S.: Jika P != nullptr dan idProyek belum ada pada list, elemen P
    //       ditambahkan di akhir list dengan P->next == nullptr. Jika P == nullptr
    //       atau ID sudah terdaftar, list tidak berubah.
    if (P == nullptr) {
        return;
    }
    if (searchProyek(firstChild, P->info.idProyek) != nullptr) {
        cout << "[Gagal] Proyek dengan ID " << P->info.idProyek << " sudah terdaftar." << endl;
        return;
    }
    P->next = nullptr;
    if (firstChild == nullptr) {
        firstChild = P;
    } else {
        adrproyek Q = firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrproyek searchProyek(adrproyek firstChild, string idProyek) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan idProyek.
    // F.S.: Mengembalikan alamat elemen proyek dengan idProyek yang sesuai,
    //       atau nullptr jika list kosong atau proyek tidak ditemukan.
    adrproyek P = firstChild;
    while (P != nullptr && P->info.idProyek != idProyek) {
        P = P->next;
    }
    return P;
}

bool updateProyek(adrproyek firstChild, string idProyek, string namaBaru, string peranBaru, string keahlianBaru, string jadwalBaru, int porsiBaru) {
    // I.S.: Terdefinisi list proyek firstChild, idProyek target, serta data
    //       pembaruan (nama, peran, keahlian, jadwal, dan porsi kerja).
    // F.S.: Jika proyek ditemukan dan porsiBaru valid (0..100), atribut proyek
    //       diperbarui langsung pada node yang sama (idProyek & status tetap)
    //       dan mengembalikan true. Jika gagal, data tidak berubah dan
    //       mengembalikan false.
    adrproyek P = searchProyek(firstChild, idProyek);
    if (P == nullptr || porsiBaru < 0 || porsiBaru > 100) {
        return false;
    }
    P->info.namaProyek = namaBaru;
    P->info.peran = peranBaru;
    P->info.syaratKeahlian = keahlianBaru;
    P->info.jadwal = jadwalBaru;
    P->info.porsiKerja = porsiBaru;
    return true;
}

bool updateStatusProyek(adrproyek firstChild, string idProyek, string statusBaru) {
    // I.S.: Terdefinisi list proyek firstChild, idProyek, dan statusBaru.
    // F.S.: Jika proyek ditemukan, status diubah menjadi statusBaru dan
    //       mengembalikan true. Jika tidak ditemukan, mengembalikan false.
    adrproyek P = searchProyek(firstChild, idProyek);
    if (P != nullptr) {
        P->info.status = statusBaru;
        return true;
    }
    return false;
}

bool deleteProyek(adrproyek &firstChild, string idProyek) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan idProyek.
    // F.S.: Jika proyek ditemukan, elemen dilepas dari list dengan next == nullptr
    //       dan mengembalikan true. Jika tidak ditemukan, list tetap dan
    //       mengembalikan false.
    adrproyek P = firstChild;
    adrproyek prec = nullptr;

    while (P != nullptr && P->info.idProyek != idProyek) {
        prec = P;
        P = P->next;
    }

    if (P == nullptr) {
        return false;
    }

    if (prec == nullptr) {
        firstChild = P->next;
    } else {
        prec->next = P->next;
    }

    P->next = nullptr;
    return true;
}

void deleteCompletedProyek(adrproyek &firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: Seluruh elemen proyek berstatus "Done" dilepas dari list;
    //       elemen dengan status lain tetap berada di dalam list.
    adrproyek P = firstChild;
    adrproyek prec = nullptr;

    while (P != nullptr) {
        if (P->info.status == "Done") {
            adrproyek temp = P;
            if (prec == nullptr) {
                firstChild = P->next;
                P = firstChild;
            } else {
                prec->next = P->next;
                P = prec->next;
            }
            temp->next = nullptr;
        } else {
            prec = P;
            P = P->next;
        }
    }
}

void deleteAllProyek(adrproyek &firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: List proyek menjadi kosong dengan firstChild == nullptr.
    firstChild = nullptr;
}

int hitungProyekSelesai(adrproyek firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: Mengembalikan jumlah proyek berstatus "Done" pada list.
    int jumlah = 0;
    adrproyek P = firstChild;
    while (P != nullptr) {
        if (P->info.status == "Done") {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

void sortProyekByBeban(adrproyek &firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: Elemen pada list firstChild terurut menurun (descending) berdasarkan
    //       porsiKerja dengan cara memindah pointer next tanpa menukar isi info,
    //       sehingga alamat node dan relasi pada Parent tetap valid.
    if (firstChild == nullptr || firstChild->next == nullptr) {
        return;
    }

    adrproyek sorted = nullptr;
    adrproyek curr = firstChild;

    while (curr != nullptr) {
        adrproyek nextNode = curr->next;

        if (sorted == nullptr || curr->info.porsiKerja > sorted->info.porsiKerja) {
            curr->next = sorted;
            sorted = curr;
        } else {
            adrproyek temp = sorted;
            while (temp->next != nullptr && temp->next->info.porsiKerja >= curr->info.porsiKerja) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }

        curr = nextNode;
    }

    firstChild = sorted;
}

void showProyek(adrproyek firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: Jika list kosong, menampilkan keterangan daftar proyek kosong.
    //       Jika tidak kosong, menampilkan seluruh data proyek secara berurutan.
    if (firstChild == nullptr) {
        cout << "   -> Daftar proyek perusahaan masih kosong." << endl;
        return;
    }

    adrproyek P = firstChild;
    int no = 1;
    while (P != nullptr) {
        cout << "   " << no++ << ". [" << P->info.idProyek << "] " << P->info.namaProyek
             << " | Peran: " << P->info.peran
             << " | Skill: " << P->info.syaratKeahlian
             << " | Jadwal: " << P->info.jadwal
             << " | Beban: " << P->info.porsiKerja << "%"
             << " | Status: " << P->info.status << endl;
        P = P->next;
    }
}

void showProyekByStatus(adrproyek firstChild, string statusDicari) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan statusDicari.
    // F.S.: Menampilkan seluruh proyek dengan status == statusDicari,
    //       atau menampilkan pesan tidak ditemukan jika tidak ada yang cocok.
    adrproyek P = firstChild;
    int no = 1;
    bool ada = false;

    while (P != nullptr) {
        if (P->info.status == statusDicari) {
            cout << "   " << no++ << ". [" << P->info.idProyek << "] " << P->info.namaProyek
                 << " | Peran: " << P->info.peran
                 << " | Skill: " << P->info.syaratKeahlian
                 << " | Jadwal: " << P->info.jadwal
                 << " | Beban: " << P->info.porsiKerja << "%" << endl;
            ada = true;
        }
        P = P->next;
    }

    if (!ada) {
        cout << "   -> Tidak ada proyek dengan status '" << statusDicari << "'." << endl;
    }
}

void showProyekByKeahlian(adrproyek firstChild, string keahlian) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan string keahlian.
    // F.S.: Menampilkan seluruh proyek dengan syaratKeahlian == keahlian beserta
    //       jumlah proyek aktif dan total kebutuhan beban kerja untuk skill tersebut.
    adrproyek P = firstChild;
    int no = 0;
    int jumlahOngoing = 0;
    int totalBebanOngoing = 0;

    cout << "Daftar Proyek dengan Syarat Keahlian '" << keahlian << "':" << endl;
    while (P != nullptr) {
        if (P->info.syaratKeahlian == keahlian) {
            no++;
            cout << "   " << no << ". [" << P->info.idProyek << "] " << P->info.namaProyek
                 << " | Peran: " << P->info.peran
                 << " | Jadwal: " << P->info.jadwal
                 << " | Beban: " << P->info.porsiKerja << "%"
                 << " | Status: " << P->info.status << endl;
            if (P->info.status == "Ongoing") {
                jumlahOngoing++;
                totalBebanOngoing += P->info.porsiKerja;
            }
        }
        P = P->next;
    }

    if (no == 0) {
        cout << "   -> Tidak ada proyek yang membutuhkan keahlian '" << keahlian << "'." << endl;
    } else {
        cout << "   Ringkasan: " << no << " proyek (" << jumlahOngoing
             << " Ongoing, total kebutuhan beban aktif: " << totalBebanOngoing << "%)." << endl;
    }
}

void showProyekByJadwal(adrproyek firstChild, string jadwal) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong) dan string jadwal.
    // F.S.: Menampilkan seluruh proyek berstatus "Ongoing" pada jadwal tersebut
    //       beserta estimasi minimal karyawan yang dibutuhkan agar tidak bentrok.
    adrproyek P = firstChild;
    int jumlah = 0;

    cout << "Proyek Aktif (Ongoing) pada Jadwal '" << jadwal << "':" << endl;
    while (P != nullptr) {
        if (P->info.status == "Ongoing" && P->info.jadwal == jadwal) {
            jumlah++;
            cout << "   " << jumlah << ". [" << P->info.idProyek << "] " << P->info.namaProyek
                 << " | Skill: " << P->info.syaratKeahlian
                 << " | Beban: " << P->info.porsiKerja << "%" << endl;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "   -> Tidak ada proyek aktif pada jadwal tersebut." << endl;
    } else {
        cout << "   Info: Terdapat " << jumlah << " proyek bersamaan -> minimal butuh "
             << jumlah << " karyawan berbeda." << endl;
    }
}

void showStatistikProyek(adrproyek firstChild) {
    // I.S.: Terdefinisi list proyek firstChild (mungkin kosong).
    // F.S.: Jika kosong, menampilkan pesan daftar kosong. Jika tidak kosong,
    //       menampilkan total proyek, jumlah Ongoing dan Done, rasio penyelesaian,
    //       total beban kerja aktif, serta proyek dengan beban terberat dan teringan.
    if (firstChild == nullptr) {
        cout << "Daftar proyek masih kosong." << endl;
        return;
    }

    int total = 0;
    int jumlahOngoing = 0;
    int jumlahDone = 0;
    int totalBebanAktif = 0;
    adrproyek terberat = firstChild;
    adrproyek teringan = firstChild;

    adrproyek P = firstChild;
    while (P != nullptr) {
        total++;
        if (P->info.status == "Ongoing") {
            jumlahOngoing++;
            totalBebanAktif += P->info.porsiKerja;
        } else if (P->info.status == "Done") {
            jumlahDone++;
        }

        if (P->info.porsiKerja > terberat->info.porsiKerja) {
            terberat = P;
        }
        if (P->info.porsiKerja < teringan->info.porsiKerja) {
            teringan = P;
        }
        P = P->next;
    }

    int persenSelesai = (jumlahDone * 100) / total;

    cout << "=== STATISTIK MASTER PROYEK PERUSAHAAN ===" << endl;
    cout << " Total Proyek        : " << total << " proyek" << endl;
    cout << " Proyek Ongoing      : " << jumlahOngoing << " proyek" << endl;
    cout << " Proyek Done         : " << jumlahDone << " proyek (" << persenSelesai << "% selesai)" << endl;
    cout << " Total Beban Aktif   : " << totalBebanAktif << "%" << endl;
    cout << " Proyek Terberat     : [" << terberat->info.idProyek << "] " << terberat->info.namaProyek
         << " (" << terberat->info.porsiKerja << "%)" << endl;
    cout << " Proyek Teringan     : [" << teringan->info.idProyek << "] " << teringan->info.namaProyek
         << " (" << teringan->info.porsiKerja << "%)" << endl;
}
