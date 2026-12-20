#include "Parent.h"
#include <iostream>
#include <string>
using namespace std;

void createListKaryawan(listParent &L) {
    // I.S.: List karyawan L sembarang (belum terdefinisi).
    // F.S.: Terbentuk list karyawan kosong dengan L.first == nullptr
    //       dan L.last == nullptr.
    L.first = nullptr;
    L.last = nullptr;
}

void showKaryawan(listParent L) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong).
    // F.S.: Jika L kosong, menampilkan pesan "Daftar karyawan kosong.".
    //       Jika tidak kosong, menampilkan seluruh data karyawan beserta
    //       daftar proyek relasinya.
    if (L.first == nullptr) {
        cout << "Daftar karyawan kosong." << endl;
        return;
    }
    adrParent P = L.first;
    while (P != nullptr) {
        printKaryawan(P);
        cout << "--------------------------------" << endl;
        P = P->next;
    }
}

void printKaryawan(adrParent P) {
    // I.S.: Terdefinisi pointer karyawan P (mungkin nullptr).
    // F.S.: Jika P == nullptr, tidak ada keluaran. Jika valid, menampilkan
    //       profil karyawan, daftar keahlian, beban kerja, serta daftar
    //       proyek yang berelasi dengan P.
    if (P == nullptr) {
        return;
    }
    cout << "Nama: " << P->info.nama << endl;
    cout << "ID Karyawan: " << P->info.idKaryawan << endl;
    cout << "Jumlah Keahlian: " << P->info.jumlahKeahlian << endl;
    cout << "Kapasitas: " << P->info.kapasitas << "% (terpakai: " << hitungBebanKerja(P) << "%)" << endl;
    for (int i = 0; i < P->info.jumlahKeahlian; i++) {
        cout << P->info.keahlian[i];
        if (i < P->info.jumlahKeahlian - 1) {
            cout << ", ";
        }
    }
    cout << endl << "Proyek: " << endl;
    if (P->firstRelasi == nullptr) {
        cout << "Tidak ada proyek yang ditugaskan." << endl;
        return;
    }
    adrRelasi R = P->firstRelasi;
    int no = 1;
    while (R != nullptr) {
        cout << no++ << ". [" << R->child->info.idProyek << "] " << R->child->info.namaProyek
             << " | Peran: " << R->child->info.peran
             << " | Jadwal: " << R->child->info.jadwal
             << " | Beban: " << R->child->info.porsiKerja << "%"
             << " | Status: " << R->child->info.status << endl;
        R = R->next;
    }
}

adrParent insertKaryawan(listParent &L, infoParent x) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong) dan data karyawan x.
    // F.S.: Jika jumlahKeahlian (0..10) dan kapasitas (0..100) valid serta
    //       idKaryawan belum ada di L, elemen baru ditambahkan di akhir L
    //       dengan firstRelasi == nullptr dan mengembalikan alamatnya.
    //       Jika gagal, L tidak berubah dan mengembalikan nullptr.
    if (x.jumlahKeahlian < 0 || x.jumlahKeahlian > 10) {
        return nullptr;
    }
    if (x.kapasitas < 0 || x.kapasitas > 100) {
        return nullptr;
    }
    if (findKaryawan(L, x.idKaryawan) != nullptr) {
        return nullptr;
    }
    adrParent P = new elmParent;
    P->info = x;
    P->next = nullptr;
    P->prev = L.last;
    P->firstRelasi = nullptr;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        L.last->next = P;
    }
    L.last = P;
    return P;
}

adrParent findKaryawan(listParent L, string idKaryawan) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong) dan idKaryawan.
    // F.S.: Mengembalikan alamat elemen karyawan dengan idKaryawan sesuai,
    //       atau nullptr jika tidak ditemukan.
    adrParent P = L.first;
    while (P != nullptr && P->info.idKaryawan != idKaryawan) {
        P = P->next;
    }
    return P;
}

bool updateKaryawan(listParent L, string idKaryawan, infoParent x) {
    // I.S.: Terdefinisi list karyawan L, idKaryawan target, dan data baru x.
    // F.S.: Jika karyawan ditemukan serta jumlahKeahlian (0..10) dan kapasitas
    //       (0..100) valid, info karyawan diperbarui (idKaryawan tetap) dan
    //       mengembalikan true. Jika tidak, data tetap dan mengembalikan false.
    adrParent P = findKaryawan(L, idKaryawan);
    if (P == nullptr) {
        return false;
    }
    if (x.jumlahKeahlian < 0 || x.jumlahKeahlian > 10) {
        return false;
    }
    if (x.kapasitas < 0 || x.kapasitas > 100) {
        return false;
    }
    x.idKaryawan = idKaryawan;
    P->info = x;
    return true;
}

bool deleteKaryawan(listParent &L, string idKaryawan) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong) dan idKaryawan.
    // F.S.: Jika karyawan ditemukan, seluruh elemen relasi pada firstRelasi
    //       dan elemen karyawan P dihapus serta didealokasi, dan mengembalikan
    //       true. Jika tidak ditemukan, L tetap dan mengembalikan false.
    adrParent P = findKaryawan(L, idKaryawan);
    if (P == nullptr) {
        return false;
    }

    while (P->firstRelasi != nullptr) {
        adrRelasi R = P->firstRelasi;
        P->firstRelasi = R->next;
        delete R;
    }
    if (P->prev == nullptr) {
        L.first = P->next;
    } else {
        P->prev->next = P->next;
    }
    if (P->next == nullptr) {
        L.last = P->prev;
    } else {
        P->next->prev = P->prev;
    }
    delete P;
    return true;
}

adrRelasi insertRelasi(adrParent P, adrproyek C) {
    // I.S.: Terdefinisi pointer karyawan P dan pointer proyek C.
    // F.S.: Jika P != nullptr dan C != nullptr, elemen relasi baru menunjuk C
    //       ditambahkan di akhir P->firstRelasi dan mengembalikan alamatnya.
    //       Jika salah satu nullptr, relasi tidak berubah dan mengembalikan nullptr.
    if (P == nullptr || C == nullptr) {
        return nullptr;
    }
    adrRelasi R = new elmRelasi;
    R->child = C;
    R->next = nullptr;
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        adrRelasi lastR = P->firstRelasi;
        while (lastR->next != nullptr) {
            lastR = lastR->next;
        }
        lastR->next = R;
    }
    return R;
}

adrRelasi findRelasi(adrParent P, string idProyek) {
    // I.S.: Terdefinisi pointer karyawan P dan idProyek yang dicari.
    // F.S.: Mengembalikan alamat elemen relasi pada P->firstRelasi yang
    //       menunjuk proyek ber-ID idProyek, atau nullptr jika tidak ditemukan.
    if (P == nullptr) {
        return nullptr;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr && R->child->info.idProyek != idProyek) {
        R = R->next;
    }
    return R;
}

bool deleteRelasi(adrParent P, string idProyek) {
    // I.S.: Terdefinisi pointer karyawan P dan idProyek.
    // F.S.: Jika P != nullptr dan relasi proyek ditemukan, elemen relasi
    //       dihapus serta didealokasi dari P->firstRelasi dan mengembalikan true.
    //       Jika tidak ditemukan, list relasi tetap dan mengembalikan false.
    if (P == nullptr) {
        return false;
    }
    adrRelasi R = P->firstRelasi;
    adrRelasi prevR = nullptr;
    while (R != nullptr && R->child->info.idProyek != idProyek) {
        prevR = R;
        R = R->next;
    }
    if (R == nullptr) {
        return false;
    }
    if (prevR == nullptr) {
        P->firstRelasi = R->next;
    } else {
        prevR->next = R->next;
    }
    delete R;
    return true;
}

bool tugaskanProyek(adrParent P, adrproyek C) {
    // I.S.: Terdefinisi pointer karyawan P dan pointer proyek C.
    // F.S.: Jika P dan C valid, proyek belum ditugaskan ke P, keahlian cocok,
    //       jadwal aktif tidak bentrok, dan sisa kapasitas mencukupi, relasi
    //       baru ditambahkan ke P->firstRelasi, menampilkan pesan sukses, dan
    //       mengembalikan true. Jika gagal, menampilkan pesan gagal, relasi
    //       tidak berubah, dan mengembalikan false.
    if (P == nullptr || C == nullptr) {
        return false;
    }
    if (findRelasi(P, C->info.idProyek) != nullptr) {
        cout << "Proyek sudah ditugaskan ke karyawan ini." << endl;
        return false;
    }
    if (!KeahlianCocok(P, C->info.syaratKeahlian)) {
        cout << "Karyawan tidak memiliki keahlian yang sesuai untuk proyek ini." << endl;
        return false;
    }
    int tambah = 0;
    if (C->info.status == "Ongoing") {
        tambah = C->info.porsiKerja;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->child->info.status == "Ongoing" && R->child->info.jadwal == C->info.jadwal) {
                cout << "Karyawan sudah memiliki proyek lain pada jadwal yang sama." << endl;
                return false;
            }
            R = R->next;
        }
    }
    if (tambah > sisaKapasitas(P)) {
        cout << "Kapasitas karyawan tidak mencukupi untuk proyek ini." << endl;
        return false;
    }
    insertRelasi(P, C);
    cout << "Proyek berhasil ditugaskan ke karyawan." << endl;
    return true;
}

void hapusRelasiProyek(listParent &L, string idProyek) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong) dan idProyek.
    // F.S.: Seluruh relasi yang menunjuk proyek ber-ID idProyek pada setiap
    //       karyawan di dalam L telah dihapus.
    adrParent P = L.first;
    while (P != nullptr) {
        deleteRelasi(P, idProyek);
        P = P->next;
    }
}

int hitungBebanKerja(adrParent P) {
    // I.S.: Terdefinisi pointer karyawan P (mungkin nullptr).
    // F.S.: Mengembalikan total porsiKerja seluruh proyek berstatus "Ongoing"
    //       pada P->firstRelasi (0 jika P == nullptr atau tidak ada proyek aktif).
    int total = 0;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->child->info.status == "Ongoing") {
                total += R->child->info.porsiKerja;
            }
            R = R->next;
        }
    }
    return total;
}

int sisaKapasitas(adrParent P) {
    // I.S.: Terdefinisi pointer karyawan P (mungkin nullptr).
    // F.S.: Mengembalikan selisih P->info.kapasitas dengan hitungBebanKerja(P),
    //       atau 0 jika P == nullptr atau hasilnya kurang dari 0.
    if (P == nullptr) {
        return 0;
    }
    int sisa = P->info.kapasitas - hitungBebanKerja(P);
    if (sisa < 0) {
        return 0;
    }
    return sisa;
}

bool isKaryawanNganggur(adrParent P) {
    // I.S.: Terdefinisi pointer karyawan P (mungkin nullptr).
    // F.S.: Mengembalikan true jika P != nullptr dan P->firstRelasi == nullptr,
    //       atau false jika sebaliknya.
    return P != nullptr && P->firstRelasi == nullptr;
}

bool KeahlianCocok(adrParent P, string keahlian) {
    // I.S.: Terdefinisi pointer karyawan P (mungkin nullptr) dan string keahlian.
    // F.S.: Mengembalikan true jika P != nullptr dan keahlian ditemukan di
    //       dalam array P->info.keahlian, atau false jika tidak cocok.
    if (P == nullptr) {
        return false;
    }
    for (int i = 0; i < P->info.jumlahKeahlian; i++) {
        if (P->info.keahlian[i] == keahlian) {
            return true;
        }
    }
    return false;
}

void showKaryawanNganggur(listParent L) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong).
    // F.S.: Menampilkan seluruh karyawan yang tidak memiliki relasi proyek,
    //       atau menampilkan pesan "Tidak ada karyawan yang nganggur." jika
    //       tidak ada.
    bool found = false;
    adrParent P = L.first;
    while (P != nullptr) {
        if (isKaryawanNganggur(P)) {
            printKaryawan(P);
            cout << "--------------------------------" << endl;
            found = true;
        }
        P = P->next;
    }
    if (!found) {
        cout << "Tidak ada karyawan yang nganggur." << endl;
    }
}

void showKaryawanCocok(listParent L, string keahlian) {
    // I.S.: Terdefinisi list karyawan L (mungkin kosong) dan string keahlian.
    // F.S.: Menampilkan seluruh karyawan yang memiliki keahlian sesuai parameter,
    //       atau menampilkan pesan tidak ditemukan jika tidak ada yang cocok.
    bool found = false;
    adrParent P = L.first;
    while (P != nullptr) {
        if (KeahlianCocok(P, keahlian)) {
            printKaryawan(P);
            cout << "--------------------------------" << endl;
            found = true;
        }
        P = P->next;
    }
    if (!found) {
        cout << "Tidak ada karyawan yang memiliki keahlian " << keahlian << "." << endl;
    }
}
