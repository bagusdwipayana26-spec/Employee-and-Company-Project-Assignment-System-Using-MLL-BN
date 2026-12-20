# Employee and Company Project Assignment System (MLL + BST)

Aplikasi konsol berbasis C++ untuk mengelola data karyawan, daftar proyek perusahaan, serta penugasan proyek secara terstruktur menggunakan kombinasi **Multi-Linked List (Many-to-Many)** dan **Binary Search Tree (BST)**. Proyek ini dikembangkan sebagai Tugas Besar mata kuliah **Struktur Data** — S1 Informatika, Telkom University (Kelas IF-49-05).

## Anggota Kelompok

| Nama | NIM |
| :--- | :--- |
| Made Ayesa Bagus Dwipayana | 103012500314 |
| Andryo Xaverius Dotulong | 103012500236 |
| Fabian Albira Vino Angada | 103012530027 |

---

## Arsitektur Struktur Data

Sistem dirancang secara modular dengan tiga struktur data utama yang saling terintegrasi tanpa ketergantungan *library* eksternal (murni menggunakan `<iostream>` dan `<string>`):

1. **Parent — Doubly Linked List (`Parent.h`, `Parent.cpp`)**
   * Menyimpan master data karyawan (`idKaryawan`, `nama`, array hingga 10 `keahlian`, dan `kapasitas` kerja 0–100%).
   * Setiap node karyawan memiliki pointer `firstRelasi` menuju linked list relasi (`elmRelasi`) untuk membentuk hubungan **Many-to-Many** ke node proyek.
2. **Child — Singly Linked List (`Child.h`, `Child.cpp`)**
   * Menyimpan master data proyek perusahaan (`idProyek`, `namaProyek`, `peran`, `syaratKeahlian`, `jadwal`, `porsiKerja`, dan `status`: `Ongoing` / `Done`).
   * Mendukung pengurutan *pointer-safe* berdasarkan beban kerja tertinggi tanpa memutus alamat relasi pada `Parent`.
3. **Indeks Pencarian — Binary Search Tree (`BST.h`, `BST.cpp`)**
   * Mengindeks `idKaryawan` secara terurut dengan pointer langsung (`ptrParent`) menuju node karyawan di DLL.
   * Mempercepat pencarian karyawan berdasarkan ID, penampilan data terurut (*In-Order Traversal*), serta perhitungan rekomendasi kandidat terbaik.

---

## Fitur Utama

### Autentikasi & Hak Akses
* **Login CEO & Admin** di awal program dengan batas maksimal **3 kali percobaan**.
* Pembatasan hak akses: fitur destruktif **Hapus Semua Proyek** hanya dapat dijalankan oleh akun **CEO**.

### Manajemen Karyawan (Menu 1–7)
* Tambah, tampilkan semua, cari berdasarkan ID, update, dan hapus karyawan (otomatis tersinkronisasi dengan BST dan relasi proyek).
* Menampilkan daftar karyawan yang sedang *idle*/nganggur.
* Filter karyawan berdasarkan keahlian tertentu.

### Penugasan & Relasi MLL (Menu 8–11)
* **Validasi penugasan otomatis** sebelum proyek diberikan ke karyawan:
  * Mencegah duplikasi proyek pada karyawan yang sama.
  * Memastikan keahlian karyawan cocok dengan `syaratKeahlian` proyek.
  * Mencegah bentrok jadwal untuk proyek berstatus `Ongoing`.
  * Memastikan total beban proyek aktif tidak melebihi batas `kapasitas` karyawan.
* Cabut penugasan proyek, cek ringkasan beban & sisa kapasitas, serta cek status relasi antara karyawan dan proyek.

### Manajemen Proyek (Menu 12–24)
* Tambah, tampilkan semua, cari berdasarkan ID, update detail proyek, dan ubah status (`Ongoing` / `Done`).
* Urutkan proyek dari beban kerja tertinggi (*descending* dengan manipulasi pointer).
* Filter proyek berdasarkan status, syarat keahlian, dan pengecekan kepadatan proyek pada jadwal tertentu.
* Statistik ringkas master proyek (total proyek, rasio selesai, total beban aktif, proyek terberat dan teringan).
* Hapus satu proyek, bersihkan seluruh proyek berstatus `Done`, atau hapus seluruh proyek (khusus CEO) — seluruhnya otomatis memutus relasi terkait pada daftar karyawan.

### Pencarian & Rekomendasi BST (Menu 25–29)
* Tampilkan daftar karyawan terurut berdasarkan ID (*In-Order Traversal*).
* Pencarian cepat karyawan berdasarkan ID melalui BST.
* Filter karyawan berdasarkan minimal sisa kapasitas kerja.
* Menampilkan semua rekomendasi kandidat yang memenuhi syarat proyek.
* **Cari & Tugaskan Kandidat Terbaik** secara otomatis berdasarkan prioritas:
  1. Karyawan berstatus *idle*/nganggur terlebih dahulu.
  2. Sisa kapasitas kerja terbesar.
  3. Total beban kerja aktif terkecil.

---

## Akun Login Default

| Role | Username | Password | Hak Akses |
| :--- | :--- | :--- | :--- |
| **CEO** | `ceo` | `ceo123` | Akses penuh (termasuk hapus semua proyek) |
| **Admin** | `admin` | `admin123` |
