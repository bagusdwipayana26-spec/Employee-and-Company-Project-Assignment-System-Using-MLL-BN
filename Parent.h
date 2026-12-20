#ifndef PARENT_H_INCLUDED
#define PARENT_H_INCLUDED

#include <iostream>
#include <string>
#include "Child.h"

using namespace std;

struct infoParent {
    string nama;
    string idKaryawan;
    string keahlian[10];
    int jumlahKeahlian;
    int kapasitas;
};

typedef struct elmParent *adrParent;
typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrproyek child;
    adrRelasi next;
};

struct elmParent {
    infoParent info;
    adrParent next;
    adrParent prev;
    adrRelasi firstRelasi;
};

struct listParent {
    adrParent first;
    adrParent last;
};

void createListKaryawan(listParent &L); // membuat list karyawan kosong
void showKaryawan(listParent L); // menampilkan semua data karyawan
void printKaryawan(adrParent P); // menampilkan data karyawan tertentu
adrParent insertKaryawan(listParent &L, infoParent x); // insert last karyawan
adrParent findKaryawan(listParent L, string idKaryawan); // mencari karyawan berdasarkan ID
bool updateKaryawan(listParent L, string idKaryawan, infoParent x); // update data karyawan
bool deleteKaryawan(listParent &L, string idKaryawan); // menghapus karyawan beserta relasinya
adrRelasi insertRelasi(adrParent P, adrproyek C); // insert last relasi proyek
adrRelasi findRelasi(adrParent P, string idProyek); // mencari relasi proyek pada karyawan
bool deleteRelasi(adrParent P, string idProyek); // menghapus relasi proyek tertentu
bool tugaskanProyek(adrParent P, adrproyek C); // menugaskan proyek ke karyawan
void hapusRelasiProyek(listParent &L, string idProyek); // menghapus relasi proyek dari semua karyawan
int hitungBebanKerja(adrParent P); // menghitung beban kerja karyawan
int sisaKapasitas(adrParent P); // menghitung sisa kapasitas beban karyawan
bool isKaryawanNganggur(adrParent P); // mengecek apakah karyawan nganggur
bool KeahlianCocok(adrParent P, string keahlian); // mengecek apakah karyawan memiliki keahlian yang sesuai
void showKaryawanNganggur(listParent L); // menampilkan karyawan yang nganggur
void showKaryawanCocok(listParent L, string keahlian); // menampilkan semua karyawan yang memiliki keahlian tertentu

#endif // PARENT_H_INCLUDED
