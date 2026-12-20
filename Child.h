#ifndef CHILD_H_INCLUDED
#define CHILD_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct elemenproyek *adrproyek;

struct proyek {
    string idProyek;
    string namaProyek;
    string peran;
    string syaratKeahlian;
    string jadwal;
    int porsiKerja;
    string status;
};

struct elemenproyek {
    proyek info;
    adrproyek next;
};

void createListProyek(adrproyek &firstChild); // membuat list proyek kosong
adrproyek createElemenProyek(string id, string nama, string peran, string keahlian, string jadwal, int porsi, string status); // membuat elemen proyek baru
void insertLastProyek(adrproyek &firstChild, adrproyek P); // insert last proyek dengan cek duplikasi ID
adrproyek searchProyek(adrproyek firstChild, string idProyek); // mencari proyek berdasarkan ID
bool updateProyek(adrproyek firstChild, string idProyek, string namaBaru, string peranBaru, string keahlianBaru, string jadwalBaru, int porsiBaru); // mengubah detail proyek tanpa memutus relasi
bool updateStatusProyek(adrproyek firstChild, string idProyek, string statusBaru); // mengubah status proyek (Ongoing / Done)
bool deleteProyek(adrproyek &firstChild, string idProyek); // menghapus satu proyek berdasarkan ID
void deleteCompletedProyek(adrproyek &firstChild); // menghapus semua proyek berstatus Done
void deleteAllProyek(adrproyek &firstChild); // mengosongkan seluruh daftar proyek
int hitungProyekSelesai(adrproyek firstChild); // menghitung jumlah proyek berstatus Done
void sortProyekByBeban(adrproyek &firstChild); // mengurutkan proyek dari beban tertinggi ke terendah (pointer-safe)
void showProyek(adrproyek firstChild); // menampilkan semua daftar proyek
void showProyekByStatus(adrproyek firstChild, string statusDicari); // menampilkan proyek berdasarkan status
void showProyekByKeahlian(adrproyek firstChild, string keahlian); // menampilkan proyek dan total beban berdasarkan keahlian
void showProyekByJadwal(adrproyek firstChild, string jadwal); // mendeteksi kepadatan proyek Ongoing pada jadwal tertentu
void showStatistikProyek(adrproyek firstChild); // menampilkan statistik dan proyek terberat/teringan

#endif // CHILD_H_INCLUDED
