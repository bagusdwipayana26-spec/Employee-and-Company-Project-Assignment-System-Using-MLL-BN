#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include <string>
#include "Parent.h"

using namespace std;

typedef struct elemenBST *adrBST;

struct elemenBST {
    string idKaryawan;
    adrParent ptrParent;
    adrBST left;
    adrBST right;
};

void createTree(adrBST &root); // membuat tree BST kosong
adrBST createNodeBST(adrParent ptrParent); // membuat node BST baru
void insertBST(adrBST &root, adrBST nodeBaru); // menyisipkan node baru ke BST
adrBST searchBST(adrBST root, string idKaryawan); // mencari karyawan di BST berdasarkan ID
void deleteNodeBST(adrBST &root, string idKaryawan); // menghapus satu node karyawan dari BST
void deleteAllBST(adrBST &root); // menghapus seluruh node BST
void showInOrderBST(adrBST root); // menampilkan data karyawan terurut In-Order
void showBySisaKapasitasBST(adrBST root, int minSisa); // menampilkan karyawan berdasarkan minimal sisa kapasitas
adrParent cariKandidatTerbaik(adrBST root, string syaratKeahlian, int porsiKerja, string idProyek = ""); // mencari satu kandidat karyawan terbaik
void showRekomendasiKandidat(adrBST root, string syaratKeahlian, int porsiKerja, string idProyek = ""); // menampilkan seluruh rekomendasi kandidat yang cocok

#endif // BST_H_INCLUDED
