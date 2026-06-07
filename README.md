# Student Academic Service System (SASS)

Sistem Layanan Akademik Mahasiswa (SASS) adalah aplikasi *Command-Line Interface* (CLI) berbasis C native yang mensimulasikan layanan akademik terpadu di kampus. Aplikasi ini dibangun dengan struktur modular dan memanfaatkan algoritma tingkat lanjut untuk memenuhi standar efisiensi yang tinggi.

Aplikasi ini ditujukan untuk **Memenuhi Proyek Akhir Algoritma & Pemrograman**.

##  Fitur & Pemenuhan Rubrik Tugas

Sesuai dengan **Rubrik Penilaian Proyek**, aplikasi ini mengimplementasikan seluruh poin yang diwajibkan tanpa menggunakan library non-standar C++ (`std::`, `vector`, dll). Seluruhnya murni C (Native):

1. **Implementasi Queue (20%)**
   - *Menu:* `[1] Antrian Layanan Akademik`
   - *Penerapan:* Menggunakan *Linked-List based Queue (FIFO)* untuk mensimulasikan dan mengelola antrian loket layanan (cetak transkrip, legalisir, dll).

2. **Implementasi Stack (20%)**
   - *Menu:* `[2] Riwayat Perubahan KRS`
   - *Penerapan:* Menggunakan *Linked-List based Stack (LIFO)* untuk melacak histori perubahan (Tambah/Hapus/Ubah) mata kuliah dalam Kartu Rencana Studi (KRS).

3. **Implementasi Divide and Conquer (20%)**
   - *Menu:* `[3] Pencarian Mahasiswa`
   - *Penerapan:* 
     - **Merge Sort (O(n log n))** digunakan untuk mengurutkan data jutaan mahasiswa berdasarkan NIM.
     - **Binary Search (O(log n))** digunakan untuk mencari mahasiswa dari data terurut dengan sangat cepat, dibandingkan dengan *Linear Search* biasa.

4. **Implementasi Algoritma Paralel (20%)**
   - *Menu:* `[4] Rekap IPK per Angkatan`
   - *Penerapan:* Menggunakan **Multithreading** via Windows Threads API (`<windows.h>`) untuk menghitung statistik (Rata-rata, Min, Max IPK) setiap angkatan secara bersamaan.

5. **Analisis Big O (10%)**
   - *Menu:* `[5] Analisis Big O`
   - *Penerapan:* Menyediakan ringkasan langsung di dalam aplikasi tentang kompleksitas waktu dari semua algoritma yang digunakan dalam project (*Best, Average, Worst Case*).

6. **Dokumentasi & Program Modular (10%)**
   - Program dipecah dalam banyak *Header* (`.h`) dan *Source* (`.c`) yang spesifik (contoh: `queue.c`, `stack.c`, `parallel.c`).
   - Kode sumber bersih dan fully commented (Clean Code).

---

## 📊 Diagram Alur & UML (Mermaid Flowchart)

Berikut adalah diagram alur (flowchart) proses utama sistem dan struktur data UML yang digunakan dalam aplikasi SASS:

### 1. Diagram Alur Utama (System Flowchart)
```mermaid
graph TD
    Start([Mulai Program]) --> Init[Inisialisasi Terminal & UI]
    Init --> Splash[Tampilkan Splash Screen & Animasi]
    Splash --> LoadData[Load Database: students.dat, queue.dat, stack.dat]
    LoadData --> Menu{Pilih Menu Utama}
    
    Menu -- 1 --> QueueFlow[Antrian Layanan Akademik - FIFO]
    Menu -- 2 --> StackFlow[Riwayat KRS - LIFO]
    Menu -- 3 --> SearchFlow[Pencarian Mahasiswa - Merge Sort & Binary Search]
    Menu -- 4 --> ParallelFlow[Rekap IPK - Windows Multithreading]
    Menu -- 5 --> BigOFlow[Analisis Big O]
    Menu -- 6 --> CRUDFlow[Kelola Data Mahasiswa - CRUD & Validasi]
    Menu -- 0 --> SaveData[Auto-Save Data ke File .dat]
    
    QueueFlow --> Menu
    StackFlow --> Menu
    SearchFlow --> Menu
    ParallelFlow --> Menu
    BigOFlow --> Menu
    CRUDFlow --> Menu
    
    SaveData --> ExitAnim[Tampilkan Animasi Keluar]
    ExitAnim --> End([Selesai])
```

### 2. Diagram Kelas Struktur Data (UML Class Diagram)
```mermaid
classDiagram
    class Student {
        +char nim[15]
        +char nama[50]
        +char jurusan[40]
        +int angkatan
        +float ipk
    }
    class StudentDB {
        +Student data[100]
        +int count
    }
    class QueueNode {
        +char nim[15]
        +char nama[50]
        +char jenis_layanan[50]
        +int nomor_antrian
        +QueueNode* next
    }
    class Queue {
        +QueueNode* front
        +QueueNode* rear
        +int size
        +int next_number
    }
    class StackNode {
        +char nim[15]
        +char nama[50]
        +char mata_kuliah[50]
        +int sks
        +char aksi[10]
        +char waktu[30]
        +StackNode* next
    }
    class Stack {
        +StackNode* top
        +int size
    }
    
    StudentDB "1" *-- "many" Student : menampung
    Queue "1" *-- "many" QueueNode : menampung
    Stack "1" *-- "many" StackNode : menampung
```

### 3. Alur Pencarian Mahasiswa (Divide & Conquer Flowchart)
```mermaid
graph TD
    StartSearch([Mulai Pencarian NIM]) --> CheckEmpty{Apakah DB Kosong?}
    CheckEmpty -- Ya --> Warn[Tampilkan Warning & Kembali]
    CheckEmpty -- Tidak --> CopyDB[Copy Data Mahasiswa ke Array Sementara]
    CopyDB --> MS[Urutkan dengan Merge Sort - O n log n]
    MS --> InputNIM[Input NIM yang Dicari]
    InputNIM --> BS[Pencarian dengan Binary Search - O log n]
    BS --> Found{Apakah NIM Ditemukan?}
    Found -- Ya --> Display[Tampilkan Detail Mahasiswa]
    Found -- Tidak --> Error[Tampilkan Pesan NIM Tidak Ditemukan]
    Display --> End([Selesai])
    Error --> End
    Warn --> End
```

### 4. Alur Perhitungan IPK Paralel (Multithreading Flowchart)
```mermaid
graph TD
    StartP([Mulai Perhitungan Paralel]) --> FindAngkatan[Cari Daftar Angkatan Unik]
    FindAngkatan --> SpawnThreads[Spawn 1 Windows Thread per Angkatan]
    SpawnThreads --> ThreadWork[Setiap Thread Menghitung IPK secara Independen]
    ThreadWork --> WaitThreads[Tunggu Semua Thread Selesai - WaitForMultipleObjects]
    WaitThreads --> CalTime[Hitung Waktu Tempuh & Bandingkan dengan Serial]
    CalTime --> DisplayP[Tampilkan Hasil Rekap IPK & Speedup]
    DisplayP --> EndP([Selesai])
```

---

## Cara Menjalankan (Build & Run)

Aplikasi dibangun murni dengan standar `C99/C11`. Dibutuhkan kompilator GCC (MinGW pada Windows).

### 1. Kompilasi (Build)
Buka terminal/Command Prompt di folder proyek `alpro ytta` lalu jalankan perintah berikut:

```bash
gcc -o student_system.exe src/main.c src/ui.c src/student.c src/queue.c src/stack.c src/search.c src/parallel.c src/bigo.c -Wall
```

### 2. Menjalankan (Run)
Setelah sukses ter-compile (tidak ada error), jalankan file executable-nya:

```bash
student_system.exe
```

> **Catatan Windows:** Terminal akan otomatis meresize ukurannya menjadi lebar agar tampilan tabel UI tidak rusak.

---

## Anggota  Kelompok

Aplikasi ini dikembangkan oleh:
1. **Ahmad Dika Styansah** (NIM: `21120124130052`)
2. **Muhamad Ali Rohman** (NIM: `21120124130071`)
3. **Muhammad Habiburrahman** (NIM: `21120124140121`)

*Program Studi Teknik Komputer, Universitas Diponegoro.*

---

## Panduan Pengujian Sistem (Step-by-Step)

Untuk mempermudah verifikasi fungsionalitas program, gunakan skenario pengujian di bawah ini:

### 1. Pengujian Kelola Data Mahasiswa (CRUD & Validasi)
*   **Tujuan:** Menguji penyimpanan data mahasiswa dan validasi input yang kuat.
*   **Langkah Pengujian:**
    1.  Buka menu **`[6] Kelola Data Mahasiswa`** -> **`[1] Lihat Semua Data Mahasiswa`**. Pastikan data ketiga anggota kelompok di atas sudah ter-load otomatis sebagai data bawaan.
    2.  Pilih menu **`[2] Tambah Mahasiswa Baru`**.
    3.  Uji Validasi NIM: Masukkan `2112a124` (mengandung huruf). Sistem harus menolak dan meminta input ulang. Masukkan NIM yang valid: `21120124159999`.
    4.  Uji Validasi Nama: Masukkan `Bud1 S4ntoso` (mengandung angka). Sistem harus menolak. Masukkan nama yang valid: `Budi Santoso`.
    5.  Masukkan Jurusan `Teknik Komputer` dan Angkatan `2024`.
    6.  Masukkan IPK `4.25` (melebihi batas). Sistem harus menolak. Masukkan IPK `3.80`.
    7.  Pilih menu **`[1] Tampilkan Semua Data`** untuk memastikan data baru telah masuk.
    8.  Pilih menu **`[4] Hapus Data Mahasiswa`** dan ketik NIM `21120124159999` untuk menguji penghapusan data. Konfirmasi dengan mengetik `y`.

### 2. Pengujian Antrian Layanan Akademik (Queue - FIFO)
*   **Tujuan:** Menguji antrian pelayanan mahasiswa dengan sistem First-In-First-Out.
*   **Langkah Pengujian:**
    1.  Buka menu **`[1] Antrian Layanan Akademik`**.
    2.  Pilih menu **`[1] Daftar Antrian Baru`**, lalu masukkan NIM anggota kelompok: `21120124130052` (Ahmad Dika).
    3.  Pilih Jenis Layanan: **`[1] Pengambilan KRS`**.
    4.  Ulangi langkah pendaftaran antrian untuk mahasiswa kedua: NIM `21120124130071` (Muhamad Ali) dengan layanan **`[2] Cetak Transkrip`**.
    5.  Pilih menu **`[3] Lihat Antrian Saat Ini`**. Pastikan Ahmad Dika berada di antrian pertama dan Muhamad Ali di antrian kedua.
    6.  Pilih menu **`[2] Proses Antrian Berikutnya`**. Sistem harus memproses Ahmad Dika terlebih dahulu (FIFO) dan menyisakan Muhamad Ali di dalam antrian.

### 3. Pengujian Riwayat Perubahan KRS (Stack - LIFO)
*   **Tujuan:** Menguji pencatatan riwayat KRS dengan sistem Last-In-First-Out untuk fitur Undo.
*   **Langkah Pengujian:**
    1.  Buka menu **`[2] Riwayat Perubahan KRS`** -> **`[1] Tambah Perubahan KRS`**.
    2.  Masukkan NIM `21120124140121` (Muhammad Habiburrahman).
    3.  Masukkan nama mata kuliah `Algoritma & Pemrograman`, SKS `4`, dan pilih aksi **`[1] TAMBAH`**.
    4.  Tambahkan perubahan kedua untuk mahasiswa yang sama dengan mata kuliah `Dasar Sistem Digital`, SKS `3`, dan pilih aksi **`[1] TAMBAH`**.
    5.  Pilih menu **`[3] Lihat Perubahan Terakhir`**. Pastikan yang tampil adalah `Dasar Sistem Digital` karena merupakan entri terakhir (Top of Stack).
    6.  Pilih menu **`[4] Lihat Semua Riwayat`** untuk melihat keseluruhan histori.
    7.  Pilih menu **`[2] Undo Perubahan Terakhir`**. Perubahan `Dasar Sistem Digital` akan dihapus dari riwayat. Jika diperiksa kembali, riwayat yang tersisa hanyalah `Algoritma & Pemrograman`.

### 5. Pengujian Pencarian Mahasiswa (Divide & Conquer)
*   **Tujuan:** Menguji pengurutan Merge Sort dan pencarian cepat Binary Search.
*   **Langkah Pengujian:**
    1.  Buka menu **`[3] Pencarian Mahasiswa`**.
    2.  Pilih menu **`[2] Urutkan Data (Merge Sort)`**. Sistem akan mengurutkan seluruh mahasiswa (termasuk data sampel bawaan) berdasarkan NIM secara naik (ascending).
    3.  Pilih menu **`[1] Cari Mahasiswa (Binary Search)`**. Masukkan NIM `21120124130071` (Muhamad Ali). Sistem akan menemukan datanya secara instan dengan efisiensi kompleksitas waktu O(log n).

### 6. Pengujian Rekap IPK per Angkatan (Algoritma Paralel)
*   **Tujuan:** Menguji komputasi multithread Windows API untuk rekap data statistik IPK.
*   **Langkah Pengujian:**
    1.  Buka menu **`[4] Rekap IPK per Angkatan`**.
    2.  Program akan otomatis menjalankan perhitungan secara serial dan paralel menggunakan beberapa thread secara bersamaan (satu thread per angkatan).
    3.  Sistem akan menampilkan tabel rata-rata, min, dan max IPK per angkatan beserta perbandingan waktu eksekusi (Serial vs Paralel).

---
