#include "BST.h"

void createTree(adrBST &root) {
// I.S.: root belum terdefinisi.
// F.S.: root terdefinisi sebagai tree BST kosong (root == nullptr).
    root = nullptr;
}

adrBST createNodeBST(adrParent ptrParent) {
// I.S.: Terdefinisi ptrParent.
// F.S.: Jika ptrParent == nullptr, mengembalikan nullptr. Jika tidak, mengalokasikan dan mengembalikan
//       node BST baru dengan idKaryawan dan ptrParent sesuai, serta left dan right bernilai nullptr.
    if (ptrParent == nullptr) {
        return nullptr;
    }
    adrBST nodeBaru = new elemenBST;
    nodeBaru->idKaryawan = ptrParent->info.idKaryawan;
    nodeBaru->ptrParent = ptrParent;
    nodeBaru->left = nullptr;
    nodeBaru->right = nullptr;
    return nodeBaru;
}

void insertBST(adrBST &root, adrBST nodeBaru) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong) dan nodeBaru (mungkin nullptr).
// F.S.: Jika nodeBaru == nullptr, tree tidak berubah. Jika nodeBaru.idKaryawan belum ada
//       di dalam BST, nodeBaru disisipkan sesuai aturan BST. Jika idKaryawan sudah ada, tree tidak berubah.
    if (nodeBaru == nullptr) {
        return;
    }
    if (root == nullptr) {
        root = nodeBaru;
    } else if (nodeBaru->idKaryawan < root->idKaryawan) {
        insertBST(root->left, nodeBaru);
    } else if (nodeBaru->idKaryawan > root->idKaryawan) {
        insertBST(root->right, nodeBaru);
    }
}

adrBST searchBST(adrBST root, string idKaryawan) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong) dan string idKaryawan yang dicari.
// F.S.: Mengembalikan alamat node dengan idKaryawan yang cocok, atau nullptr jika
//       tree kosong atau idKaryawan tidak ditemukan.
    if (root == nullptr || root->idKaryawan == idKaryawan) {
        return root;
    }
    if (idKaryawan < root->idKaryawan) {
        return searchBST(root->left, idKaryawan);
    }
    return searchBST(root->right, idKaryawan);
}

void deleteNodeBST(adrBST &root, string idKaryawan) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong) dan string idKaryawan yang akan dihapus.
// F.S.: Jika idKaryawan ditemukan, node dihapus dan didealokasi dari BST dengan tetap menjaga
//       sifat BST. Jika tidak ditemukan atau tree kosong, tree tidak berubah.
    if (root == nullptr) {
        return;
    }
    if (idKaryawan < root->idKaryawan) {
        deleteNodeBST(root->left, idKaryawan);
    } else if (idKaryawan > root->idKaryawan) {
        deleteNodeBST(root->right, idKaryawan);
    } else {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            root = nullptr;
        } else if (root->left == nullptr) {
            adrBST temp = root;
            root = root->right;
            delete temp;
        } else if (root->right == nullptr) {
            adrBST temp = root;
            root = root->left;
            delete temp;
        } else {
            adrBST successor = root->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }
            root->idKaryawan = successor->idKaryawan;
            root->ptrParent = successor->ptrParent;
            deleteNodeBST(root->right, successor->idKaryawan);
        }
    }
}

void deleteAllBST(adrBST &root) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong).
// F.S.: Seluruh node BST didealokasi secara post-order dan root bernilai nullptr.
    if (root == nullptr) {
        return;
    }
    deleteAllBST(root->left);
    deleteAllBST(root->right);
    delete root;
    root = nullptr;
}

void showInOrderBST(adrBST root) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong).
// F.S.: Menampilkan idKaryawan, nama, dan seluruh keahlian setiap karyawan terurut menaik.
    if (root == nullptr) {
        return;
    }
    showInOrderBST(root->left);
    if (root->ptrParent != nullptr) {
        cout << root->ptrParent->info.idKaryawan
             << " - " << root->ptrParent->info.nama << " (";
        for (int i = 0; i < root->ptrParent->info.jumlahKeahlian; i++) {
            cout << root->ptrParent->info.keahlian[i];
            if (i < root->ptrParent->info.jumlahKeahlian - 1) {
                cout << ", ";
            }
        }
        cout << ")" << endl;
    }
    showInOrderBST(root->right);
}

void showBySisaKapasitasBST(adrBST root, int minSisa) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong) dan batas minimal minSisa.
// F.S.: Jika tree kosong atau minSisa < 0, tidak ada keluaran. Jika valid, menampilkan
//       seluruh karyawan (terurut Inorder) dengan ptrParent != nullptr dan sisaKapasitas >= minSisa,
//       dengan beban kerja dan sisa kapasitasnya.
    if (root == nullptr || minSisa < 0) {
        return;
    }

    showBySisaKapasitasBST(root->left, minSisa);

    adrParent p = root->ptrParent;
    if (p != nullptr && sisaKapasitas(p) >= minSisa) {
        printKaryawan(p);
        cout << " Beban Kerja    : " << hitungBebanKerja(p) << "/" << p->info.kapasitas << "%" << endl;
        cout << " Sisa Kapasitas : " << sisaKapasitas(p) << "%" << endl;
        cout << "------------------------------------------------" << endl;
    }

    showBySisaKapasitasBST(root->right, minSisa);
}

adrParent cariKandidatTerbaik(adrBST root, string syaratKeahlian, int porsiKerja, string idProyek) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong), syaratKeahlian, porsiKerja,
//       dan idProyek (boleh string kosong).
// F.S.: Mengembalikan nullptr jika tree kosong, porsiKerja < 0, atau tidak ada karyawan yang
//       memenuhi syarat (ptrParent != nullptr, KeahlianCocok, sisaKapasitas >= porsiKerja,
//       dan belum memiliki relasi idProyek bila idProyek tidak kosong). Jika ada, mengembalikan
//       adrParent kandidat terbaik berdasarkan prioritas: (1) status nganggur/idle,
//       (2) sisaKapasitas terbesar, (3) hitungBebanKerja terkecil, dan jika masih seri dipilih
//       yang lebih awal pada traversal In-Order.
    if (root == nullptr || porsiKerja < 0) {
        return nullptr;
    }

    adrParent terbaik = cariKandidatTerbaik(root->left, syaratKeahlian, porsiKerja, idProyek);
    adrParent p = root->ptrParent;
    adrParent kanan = cariKandidatTerbaik(root->right, syaratKeahlian, porsiKerja, idProyek);

    if (!(p != nullptr && KeahlianCocok(p, syaratKeahlian) &&
          sisaKapasitas(p) >= porsiKerja &&
          (idProyek.empty() || findRelasi(p, idProyek) == nullptr))) {
        p = nullptr;
    }

    adrParent calon[2] = {p, kanan};
    for (int i = 0; i < 2; i++) {
        if (calon[i] == nullptr) {
            continue;
        }
        if (terbaik == nullptr) {
            terbaik = calon[i];
        } else {
            bool cIdle = isKaryawanNganggur(calon[i]);
            bool tIdle = isKaryawanNganggur(terbaik);
            int sisaC = sisaKapasitas(calon[i]);
            int sisaT = sisaKapasitas(terbaik);
            int bebanC = hitungBebanKerja(calon[i]);
            int bebanT = hitungBebanKerja(terbaik);

            if ((cIdle && !tIdle) ||
                (cIdle == tIdle && sisaC > sisaT) ||
                (cIdle == tIdle && sisaC == sisaT && bebanC < bebanT)) {
                terbaik = calon[i];
            }
        }
    }

    return terbaik;
}

void showRekomendasiKandidat(adrBST root, string syaratKeahlian, int porsiKerja, string idProyek) {
// I.S.: Terdefinisi tree BST dengan akar root (mungkin kosong), syaratKeahlian, porsiKerja,
//       dan idProyek (boleh string kosong).
// F.S.: Jika tree kosong atau porsiKerja < 0, tidak ada keluaran. Jika valid, menampilkan
//       seluruh karyawan kandidat (terurut Inorder) yang memenuhi syarat (ptrParent != nullptr,
//       KeahlianCocok, sisaKapasitas >= porsiKerja, dan belum memiliki relasi idProyek bila
//       idProyek tidak kosong), beserta beban kerja, sisa kapasitas, dan status (Idle / Nganggur
//       atau Aktif).
    if (root == nullptr || porsiKerja < 0) {
        return;
    }

    showRekomendasiKandidat(root->left, syaratKeahlian, porsiKerja, idProyek);

    adrParent p = root->ptrParent;
    if (p != nullptr && KeahlianCocok(p, syaratKeahlian) &&
        sisaKapasitas(p) >= porsiKerja &&
        (idProyek.empty() || findRelasi(p, idProyek) == nullptr)) {
        printKaryawan(p);
        cout << " Beban Kerja    : " << hitungBebanKerja(p) << "/" << p->info.kapasitas << "%" << endl;
        cout << " Sisa Kapasitas : " << sisaKapasitas(p) << "%" << endl;
        cout << " Status         : " << (isKaryawanNganggur(p) ? "Idle / Nganggur" : "Aktif") << endl;
        cout << "------------------------------------------------" << endl;
    }

    showRekomendasiKandidat(root->right, syaratKeahlian, porsiKerja, idProyek);
}
