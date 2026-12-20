# Employee and Company Project Assignment System (MLL + BST)

Aplikasi konsol berbasis C++ untuk mengelola data karyawan, master proyek perusahaan, serta penugasan proyek secara terstruktur menggunakan kombinasi **Multi-Linked List (Many-to-Many)** dan **Binary Search Tree (BST)**. Proyek ini dikembangkan sebagai Tugas Besar mata kuliah **Struktur Data** — S1 Informatika, Telkom University (Kelas IF-49-05).

## Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| Made Ayesa Bagus Dwipayana | 103012500314 |
| Andryo Xaverius Dotulong | 103012500236 |
| Fabian Albira Vino Angada | 103012530027 |

---

## Arsitektur Struktur Data

Sistem dirancang secara modular tanpa ketergantungan *library* eksternal (murni menggunakan `<iostream>` dan `<string>`):

1. **Parent — Doubly Linked List (`Parent.h`, `Parent.cpp`)**
   * Menyimpan master data karyawan (`idKaryawan`, `nama`, array hingga 10 `keahlian`, dan `kapasitas` kerja 0–100%).
   * Setiap node karyawan memiliki pointer `firstRelasi` menuju linked list relasi (`elmRelasi`) untuk membentuk relasi **Many-to-Many** ke node proyek.
2. **Child — Singly Linked List (`Child.h`, `Child.cpp`)**
   * Menyimpan master data proyek perusahaan (`idProyek`, `namaProyek`, `peran`, `syaratKeahlian`, `jadwal`, `porsiKerja`, dan `status`: `Ongoing` / `Done`).
   * Mendukung pengurutan *pointer-safe* berdasarkan beban kerja tertinggi tanpa menukar isi node, sehingga pointer relasi dari `Parent` tetap valid.
3. **Indeks Pencarian — Binary Search Tree (`BST.h`, `BST.cpp`)**
   * Mengindeks `idKaryawan` secara terurut dengan pointer langsung (`ptrParent`) menuju node karyawan di DLL.
   * Mempercepat pencarian karyawan berdasarkan ID, penampilan data terurut (*In-Order Traversal*), filter sisa kapasitas, serta rekomendasi kandidat terbaik.

---

## Daftar Fitur (17 Menu Terpadu)

### Autentikasi & Hak Akses
* **Login CEO & Admin** di awal program dengan batas maksimal **3 kali percobaan**.
* Pembatasan hak akses: aksi destruktif **Hapus Semua Proyek** pada Menu 17 hanya dapat dieksekusi oleh akun **CEO**.

### Manajemen Karyawan (Menu 1–6)
1. **Tambah Karyawan** — validasi duplikasi ID, kapasitas (0–100%), dan otomatis tersinkronisasi ke DLL serta BST.
2. **Tampilkan Karyawan** — pilih tampilan: *Semua*, *Urut ID (In-Order BST)*, atau *Karyawan Nganggur (Idle)*.
3. **Cari & Cek Beban Karyawan** — pencarian cepat melalui BST sekaligus menampilkan profil lengkap, status aktif/idle, beban kerja, dan sisa kapasitas.
4. **Update Karyawan** — perbarui nama, kapasitas, dan daftar keahlian tanpa memutus relasi.
5. **Hapus Karyawan** — menghapus node karyawan dari BST, DLL, beserta seluruh relasinya.
6. **Filter Karyawan** — saring berdasarkan *Keahlian* atau *Minimal Sisa Kapasitas (BST)*.

### Penugasan & Rekomendasi (Menu 7–9)
7. **Tugaskan Proyek ke Karyawan** — dilengkapi **validasi 4 lapis** otomatis:
   * Mencegah duplikasi proyek pada karyawan yang sama.
   * Memastikan keahlian karyawan cocok dengan `syaratKeahlian` proyek.
   * Mencegah bentrok jadwal untuk proyek berstatus `Ongoing`.
   * Memastikan porsi kerja proyek tidak melebihi sisa kapasitas karyawan.
8. **Cabut / Cek Relasi Proyek** — mencabut penugasan proyek tertentu dari karyawan atau memeriksa keterkaitan karyawan dengan suatu proyek.
9. **Rekomendasi & Tugaskan Terbaik** — menampilkan seluruh kandidat yang memenuhi syarat proyek, menyorot **Kandidat Terbaik** berdasarkan prioritas (**karyawan nganggur → sisa kapasitas terbesar → beban kerja terkecil**), lalu menawarkan penugasan langsung.

### Manajemen Proyek (Menu 10–17)
10. **Tambah Proyek** — validasi duplikasi ID dan batas porsi kerja (0–100%).
11. **Tampilkan Semua Proyek** — menampilkan seluruh master proyek perusahaan.
12. **Cari Proyek (ID)** — menampilkan detail lengkap satu proyek berdasarkan ID.
13. **Update Proyek / Status** — perbarui detail atribut proyek atau ubah status antara `Ongoing` dan `Done`.
14. **Urutkan Proyek (Beban Max)** — mengurutkan proyek dari porsi kerja tertinggi ke terendah secara *pointer-safe*.
15. **Filter & Cek Jadwal Proyek** — filter berdasarkan *Status*, *Keahlian* (beserta ringkasan beban aktif), atau *Cek Kepadatan Jadwal* untuk menghitung jumlah proyek bersamaan dan estimasi minimal karyawan dibutuhkan.
16. **Statistik Proyek** — menampilkan total proyek, rasio penyelesaian (`Done`), total beban kerja aktif, serta proyek terberat dan teringan.
17. **Hapus Proyek** — pilih penghapusan: *Satu Proyek*, *Semua Proyek Done*, atau *Semua Proyek (Khusus CEO)*, seluruhnya otomatis memutus relasi pada daftar karyawan.

---

## Akun Login Default

| Role | Username | Password | Hak Akses |
| :--- | :--- | :--- | :--- |
| **CEO** | `ceo` | `ceo123` | Akses penuh (termasuk hapus semua proyek) |
| **Admin** | `admin` | `admin123` | Akses operasional harian (tanpa hapus semua proyek) |

---

## Struktur Direktori

```text
Tubes Std Final/
├── BST.h
├── BST.cpp
├── Child.h
├── Child.cpp
├── Parent.h
├── Parent.cpp
├── main.cpp
├── Tubes Std Final.cbp
├── .gitignore
└── README.md
```

---

## Cara Menjalankan

### 1. Melalui Terminal / CMD (g++)
Pastikan *compiler* MinGW / `g++` sudah terpasang, lalu jalankan perintah berikut di dalam folder proyek:

```bash
g++ Child.cpp Parent.cpp BST.cpp main.cpp -o app.exe
./app.exe
```

*(Di Windows CMD, jalankan program dengan mengetik `app.exe`.)*

### 2. Melalui Code::Blocks
1. Buka file `Tubes Std Final.cbp` di Code::Blocks.
2. Pastikan seluruh file sumber (`Child.cpp`, `Parent.cpp`, `BST.cpp`, `main.cpp`) sudah terdaftar dalam proyek.
3. Tekan **F9** (*Build and Run*).

---

## Catatan Penggunaan & Data Awal

* **Format Input Teks:** Program menggunakan `cin >>` standar. Untuk input lebih dari satu kata (seperti nama karyawan, nama proyek, atau jadwal), gunakan garis bawah (`_`) sebagai pengganti spasi, misalnya `Cloud_Strife` atau `Senin_09.00`.
* **Data Dummy Bawaan:** Sistem otomatis memuat **10 data karyawan** (dengan ID acak `K01`–`K10` untuk mendemonstrasikan pengurutan BST, termasuk karyawan berstatus nganggur) serta **10 data proyek** bertema Informatika lengkap dengan relasi awal (mencakup skenario *Many-to-Many*, proyek `Done`, dan jadwal padat pada `Senin_09.00`).