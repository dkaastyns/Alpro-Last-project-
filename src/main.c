#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "ui.h"
#include "student.h"
#include "queue.h"
#include "stack.h"
#include "search.h"
#include "parallel.h"
#include "bigo.h"

/* ── Forward Declarations ─────────────────────────────────── */
void mainMenu(StudentDB* db, Queue* q, Stack* s);
void queueMenu(Queue* q, StudentDB* db);
void stackMenu(Stack* s, StudentDB* db);
void searchMenu(StudentDB* db);
void parallelMenu(StudentDB* db);
void studentMenu(StudentDB* db);
void showExitAnimation(void);

/* ── Global Pointer untuk Auto-Save saat tombol X ditekan ── */
static StudentDB* g_db_ptr = NULL;
static Queue*     g_q_ptr  = NULL;
static Stack*     g_s_ptr  = NULL;

BOOL WINAPI ConsoleHandler(DWORD signal) {
    if (signal == CTRL_CLOSE_EVENT || signal == CTRL_C_EVENT) {
        if (g_db_ptr != NULL) {
            saveStudentsToFile(g_db_ptr, "students.dat");
        }
        if (g_q_ptr != NULL) {
            saveQueueToFile(g_q_ptr, "queue.dat");
        }
        if (g_s_ptr != NULL) {
            saveStackToFile(g_s_ptr, "stack.dat");
        }
        return FALSE; /* Lanjutkan proses terminate OS */
    }
    return FALSE;
}

static int isNumeric(const char* str) {
    if (str == NULL || *str == '\0') return 0;
    while (*str) {
        if (*str < '0' || *str > '9') return 0;
        str++;
    }
    return 1;
}

static int isValidName(const char* str) {
    if (str == NULL || *str == '\0') return 0;
    int len = 0;
    while (*str) {
        char c = *str;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ' || c == '.' || c == '\'' || c == '`')) {
            return 0;
        }
        len++;
        str++;
    }
    return len > 0;
}

int main(void) {
    StudentDB db;
    Queue     queue;
    Stack     stack;

    /* Inisialisasi */
    initUI();
    showSplashScreen();
    initStudentDB(&db);
    
    /* Set pointer global dan daftarkan handler untuk Auto-Save (Tombol X) */
    g_db_ptr = &db;
    g_q_ptr  = &queue;
    g_s_ptr  = &stack;
    SetConsoleCtrlHandler(ConsoleHandler, TRUE);

    /* Coba muat dari file, jika gagal/kosong, pakai data bawaan */
    if (!loadStudentsFromFile(&db, "students.dat")) {
        loadSampleData(&db);
    }

    initQueue(&queue);
    loadQueueFromFile(&queue, "queue.dat");
    
    initStack(&stack);
    loadStackFromFile(&stack, "stack.dat");

    /* Jalankan menu utama */
    mainMenu(&db, &queue, &stack);

    /* Simpan data ke file sebelum program tertutup */
    saveStudentsToFile(&db, "students.dat");
    saveQueueToFile(&queue, "queue.dat");
    saveStackToFile(&stack, "stack.dat");

    /* Cleanup */
    freeQueue(&queue);
    freeStack(&stack);

    /* Animasi keluar */
    showExitAnimation();

    return 0;
}

void mainMenu(StudentDB* db, Queue* q, Stack* s) {
    int running = 1;

    while (running) {
        clearScreen();
        printBanner();

        printMenuHeader("MENU UTAMA");
        printMenuItem(1, "Antrian Layanan Akademik");
        printMenuItem(2, "Riwayat Perubahan KRS");
        printMenuItem(3, "Pencarian Mahasiswa");
        printMenuItem(4, "Rekap IPK per Angkatan");
        printMenuItem(5, "Analisis Big O");
        printSeparator();
        printMenuItem(6, "Kelola Data Mahasiswa");
        printSeparator();
        printMenuItem(0, "Keluar");
        printMenuFooter();

        switch (getMenuChoice(0, 6)) {
            case 1: queueMenu(q, db);       break;
            case 2: stackMenu(s, db);       break;
            case 3: searchMenu(db);         break;
            case 4: parallelMenu(db);       break;
            case 5: displayBigOAnalysis();
                    pressEnter();            break;
            case 6: studentMenu(db);        break;
            case 0: running = 0;            break;
        }
    }
}

void queueMenu(Queue* q, StudentDB* db) {
    int running = 1;

    while (running) {
        clearScreen();
        printBanner();

        printMenuHeader("ANTRIAN LAYANAN AKADEMIK");
        printMenuItem(1, "Daftar Antrian Baru");
        printMenuItem(2, "Proses Antrian Berikutnya");
        printMenuItem(3, "Lihat Antrian Saat Ini");
        printMenuItem(4, "Info Antrian");
        printSeparator();
        printMenuItem(0, "Kembali ke Menu Utama");
        printMenuFooter();

        switch (getMenuChoice(0, 4)) {

        /* ── Daftar Antrian Baru ──────────────────────────── */
        case 1: {
            char nim[MAX_NIM];
            Student* s;
            int layanan, nomorAntrian;
            char msg[120];

            const char* jenisLayanan[] = {
                "",
                "Pengambilan KRS",
                "Cetak Transkrip",
                "Surat Keterangan Aktif",
                "Konsultasi Akademik",
                "Pengajuan Cuti"
            };

            clearScreen();
            printBanner();
            printMenuHeader("DAFTAR ANTRIAN BARU");
            printMenuFooter();

            printf("\n");
            getStringInput("Masukkan NIM Mahasiswa", nim, MAX_NIM);

            s = findStudentLinear(db, nim);
            if (s == NULL) {
                printf("\n");
                printError("Mahasiswa dengan NIM tersebut tidak ditemukan!");
                printInfo("Gunakan menu 'Kelola Data Mahasiswa' untuk menambah data.");
                pressEnter();
                break;
            }

            printf("\n");
            printSuccess("Data Mahasiswa Ditemukan:");
            displayStudent(s);

            printf("\n");
            printInfo("Pilih Jenis Layanan:");
            printf("    " YELLOW "[1]" RESET " Pengambilan KRS\n");
            printf("    " YELLOW "[2]" RESET " Cetak Transkrip\n");
            printf("    " YELLOW "[3]" RESET " Surat Keterangan Aktif\n");
            printf("    " YELLOW "[4]" RESET " Konsultasi Akademik\n");
            printf("    " YELLOW "[5]" RESET " Pengajuan Cuti\n");

            layanan = getMenuChoice(1, 5);

            printLoading("Mendaftarkan antrian");

            nomorAntrian = enqueue(q, s->nim, s->nama, jenisLayanan[layanan]);

            if (nomorAntrian > 0) {
                printf("\n");
                snprintf(msg, sizeof(msg),
                         "Berhasil masuk antrian! Nomor antrian: %d",
                         nomorAntrian);
                printSuccess(msg);
                printf("    " CYAN "Layanan  : " WHITE "%s\n" RESET,
                       jenisLayanan[layanan]);
                printf("    " CYAN "Posisi   : " WHITE "%d dari %d\n" RESET,
                       queueSize(q), queueSize(q));
            } else {
                printError("Gagal mendaftarkan antrian!");
            }
            pressEnter();
            break;
        }

        /* ── Proses Antrian Berikutnya ────────────────────── */
        case 2: {
            QueueData out;

            clearScreen();
            printBanner();
            printMenuHeader("PROSES ANTRIAN");
            printMenuFooter();
            printf("\n");

            if (dequeue(q, &out)) {
                printLoading("Memproses antrian");
                printf("\n");
                printSuccess("Antrian berhasil diproses!");
                printf("\n");
                printf("    " CYAN "Nomor Antrian : " BRIGHT_WHITE "%d\n" RESET,
                       out.nomor_antrian);
                printf("    " CYAN "NIM           : " BRIGHT_WHITE "%s\n" RESET,
                       out.nim);
                printf("    " CYAN "Nama          : " BRIGHT_WHITE "%s\n" RESET,
                       out.nama);
                printf("    " CYAN "Layanan       : " BRIGHT_WHITE "%s\n" RESET,
                       out.jenis_layanan);
                printf("\n");

                if (!isQueueEmpty(q)) {
                    QueueData next;
                    if (peekQueue(q, &next)) {
                        printf("    " GREEN ">> Antrian berikutnya: "
                               WHITE "%s (%s)\n" RESET,
                               next.nama, next.jenis_layanan);
                    }
                    printf("    " DIM "   Sisa antrian: %d\n" RESET,
                           queueSize(q));
                } else {
                    printInfo("Semua antrian telah diproses!");
                }
            } else {
                printWarning("Antrian kosong! Tidak ada yang perlu diproses.");
            }
            pressEnter();
            break;
        }

        /* ── Lihat Antrian ────────────────────────────────── */
        case 3: {
            clearScreen();
            printBanner();
            printMenuHeader("ANTRIAN SAAT INI");
            printMenuFooter();
            displayQueue(q);
            pressEnter();
            break;
        }

        /* ── Info Antrian ─────────────────────────────────── */
        case 4: {
            clearScreen();
            printBanner();
            printMenuHeader("INFO ANTRIAN");
            printMenuFooter();

            printf("\n");
            printf("    " CYAN "Jumlah dalam antrian : " BRIGHT_WHITE "%d\n" RESET,
                   queueSize(q));
            printf("    " CYAN "Status               : " RESET);

            if (isQueueEmpty(q)) {
                printf(GREEN "Tidak ada antrian\n" RESET);
            } else {
                QueueData front;
                printf(YELLOW "%d menunggu\n" RESET, queueSize(q));

                if (peekQueue(q, &front)) {
                    printf("    " CYAN "Berikutnya           : " BRIGHT_WHITE
                           "%s\n" RESET, front.nama);
                    printf("    " CYAN "Layanan              : " BRIGHT_WHITE
                           "%s\n" RESET, front.jenis_layanan);
                }
            }
            printf("\n");
            pressEnter();
            break;
        }

        case 0:
            running = 0;
            break;
        }
    }
}

void stackMenu(Stack* s, StudentDB* db) {
    int running = 1;

    while (running) {
        clearScreen();
        printBanner();

        printMenuHeader("RIWAYAT PERUBAHAN KRS");
        printMenuItem(1, "Tambah Perubahan KRS");
        printMenuItem(2, "Undo Perubahan Terakhir");
        printMenuItem(3, "Lihat Perubahan Terakhir");
        printMenuItem(4, "Lihat Semua Riwayat");
        printSeparator();
        printMenuItem(0, "Kembali ke Menu Utama");
        printMenuFooter();

        switch (getMenuChoice(0, 4)) {

        /* ── Tambah Perubahan KRS ─────────────────────────── */
        case 1: {
            char nim[MAX_NIM];
            Student* st;
            KRSChange change;
            int aksiChoice;

            clearScreen();
            printBanner();
            printMenuHeader("TAMBAH PERUBAHAN KRS");
            printMenuFooter();

            printf("\n");
            getStringInput("Masukkan NIM Mahasiswa", nim, MAX_NIM);

            st = findStudentLinear(db, nim);
            if (st == NULL) {
                printf("\n");
                printError("Mahasiswa dengan NIM tersebut tidak ditemukan!");
                pressEnter();
                break;
            }

            printf("\n");
            printSuccess("Data Mahasiswa Ditemukan:");
            displayStudent(st);

            printf("\n");

            /* Isi data KRS change */
            strncpy(change.nim,  st->nim,  MAX_NIM - 1);
            change.nim[MAX_NIM - 1] = '\0';
            strncpy(change.nama, st->nama, MAX_NAMA - 1);
            change.nama[MAX_NAMA - 1] = '\0';

            getStringInput("Nama Mata Kuliah", change.mata_kuliah, MAX_MATKUL);
            change.sks = getIntInput("Jumlah SKS");

            printf("\n");
            printInfo("Pilih Aksi:");
            printf("    " GREEN  "[1]" RESET " TAMBAH mata kuliah\n");
            printf("    " RED    "[2]" RESET " HAPUS mata kuliah\n");

            aksiChoice = getMenuChoice(1, 2);
            if (aksiChoice == 1) {
                strncpy(change.aksi, "TAMBAH", MAX_AKSI - 1);
            } else {
                strncpy(change.aksi, "HAPUS", MAX_AKSI - 1);
            }
            change.aksi[MAX_AKSI - 1] = '\0';

            printLoading("Menyimpan perubahan KRS");
            push(s, change);

            printf("\n");
            printSuccess("Perubahan KRS berhasil dicatat!");
            printf("    " CYAN "Mata Kuliah : " WHITE "%s\n" RESET,
                   change.mata_kuliah);
            printf("    " CYAN "SKS         : " WHITE "%d\n" RESET,
                   change.sks);
            printf("    " CYAN "Aksi        : " RESET);
            if (aksiChoice == 1) {
                printf(GREEN "TAMBAH\n" RESET);
            } else {
                printf(RED "HAPUS\n" RESET);
            }

            pressEnter();
            break;
        }

        /* ── Undo Perubahan Terakhir ─────────────────────── */
        case 2: {
            KRSChange undone;

            clearScreen();
            printBanner();
            printMenuHeader("UNDO PERUBAHAN KRS");
            printMenuFooter();

            printf("\n");

            if (pop(s, &undone)) {
                printLoading("Membatalkan perubahan terakhir");
                printf("\n");
                printSuccess("Perubahan berhasil di-undo!");
                printf("\n");
                printf("    " CYAN "NIM         : " BRIGHT_WHITE "%s\n" RESET,
                       undone.nim);
                printf("    " CYAN "Nama        : " BRIGHT_WHITE "%s\n" RESET,
                       undone.nama);
                printf("    " CYAN "Mata Kuliah : " BRIGHT_WHITE "%s\n" RESET,
                       undone.mata_kuliah);
                printf("    " CYAN "SKS         : " BRIGHT_WHITE "%d\n" RESET,
                       undone.sks);
                printf("    " CYAN "Aksi        : " RESET);
                if (strcmp(undone.aksi, "TAMBAH") == 0) {
                    printf(GREEN "%s" RESET, undone.aksi);
                    printf(RED " -> DIBATALKAN\n" RESET);
                } else {
                    printf(RED "%s" RESET, undone.aksi);
                    printf(RED " -> DIBATALKAN\n" RESET);
                }
                printf("    " CYAN "Waktu       : " DIM "%s\n" RESET,
                       undone.waktu);

                printf("\n");
                if (!isStackEmpty(s)) {
                    printf("    " DIM "Sisa riwayat: %d perubahan\n" RESET,
                           stackSize(s));
                } else {
                    printInfo("Semua riwayat telah di-undo.");
                }
            } else {
                printWarning("Tidak ada perubahan yang bisa di-undo!");
            }
            pressEnter();
            break;
        }

        /* ── Lihat Perubahan Terakhir ─────────────────────── */
        case 3: {
            KRSChange top;

            clearScreen();
            printBanner();
            printMenuHeader("PERUBAHAN TERAKHIR");
            printMenuFooter();

            printf("\n");

            if (peek(s, &top)) {
                printInfo("Perubahan KRS terakhir (TOP of stack):");
                printf("\n");
                printf("    " CYAN "NIM         : " BRIGHT_WHITE "%s\n" RESET,
                       top.nim);
                printf("    " CYAN "Nama        : " BRIGHT_WHITE "%s\n" RESET,
                       top.nama);
                printf("    " CYAN "Mata Kuliah : " BRIGHT_WHITE "%s\n" RESET,
                       top.mata_kuliah);
                printf("    " CYAN "SKS         : " BRIGHT_WHITE "%d\n" RESET,
                       top.sks);
                printf("    " CYAN "Aksi        : " RESET);
                if (strcmp(top.aksi, "TAMBAH") == 0) {
                    printf(GREEN "%s\n" RESET, top.aksi);
                } else {
                    printf(RED "%s\n" RESET, top.aksi);
                }
                printf("    " CYAN "Waktu       : " DIM "%s\n" RESET,
                       top.waktu);
                printf("\n");
                printf("    " DIM "Total riwayat: %d perubahan\n" RESET,
                       stackSize(s));
            } else {
                printWarning("Belum ada perubahan KRS yang dicatat.");
            }
            pressEnter();
            break;
        }

        /* ── Lihat Semua Riwayat ──────────────────────────── */
        case 4: {
            clearScreen();
            printBanner();
            printMenuHeader("RIWAYAT PERUBAHAN KRS");
            printMenuFooter();
            displayStack(s);
            pressEnter();
            break;
        }

        case 0:
            running = 0;
            break;
        }
    }
}

void searchMenu(StudentDB* db) {
    int running = 1;

    while (running) {
        clearScreen();
        printBanner();

        printMenuHeader("PENCARIAN MAHASISWA");
        printMenuItem(1, "Cari Mahasiswa (Binary Search)");
        printMenuItem(2, "Urutkan Data (Merge Sort)");
        printMenuItem(3, "Tampilkan Data Terurut");
        printSeparator();
        printMenuItem(0, "Kembali ke Menu Utama");
        printMenuFooter();

        switch (getMenuChoice(0, 3)) {

        /* ── Binary Search ────────────────────────────────── */
        case 1: {
            char nim[MAX_NIM];
            Student sorted[MAX_STUDENTS];
            int count = db->count;
            int result;
            int i;

            clearScreen();
            printBanner();
            printMenuHeader("BINARY SEARCH");
            printMenuFooter();

            if (count == 0) {
                printf("\n");
                printWarning("Belum ada data mahasiswa.");
                pressEnter();
                break;
            }

            /* Copy & sort data */
            for (i = 0; i < count; i++) {
                copyStudent(&sorted[i], &db->data[i]);
            }

            printLoading("Mengurutkan data dengan Merge Sort");
            mergeSort(sorted, 0, count - 1);
            printSuccess("Data berhasil diurutkan!");

            printf("\n");
            getStringInput("Masukkan NIM yang dicari", nim, MAX_NIM);

            printLoading("Mencari dengan Binary Search");

            result = binarySearch(sorted, count, nim);

            printf("\n");
            if (result >= 0) {
                printSuccess("Mahasiswa ditemukan!");
                displayStudent(&sorted[result]);

                printf("\n");
                printf("    " DIM "Ditemukan pada indeks: %d"
                       " (setelah sorting)\n" RESET, result);
                printf("    " DIM "Algoritma: Binary Search O(log n)"
                       " pada %d data\n" RESET, count);
            } else {
                printError("Mahasiswa dengan NIM tersebut tidak ditemukan.");
                printf("    " DIM "Binary Search selesai: NIM '%s'"
                       " tidak ada dalam %d data\n" RESET, nim, count);
            }
            pressEnter();
            break;
        }

        /* ── Merge Sort ───────────────────────────────────── */
        case 2: {
            Student sorted[MAX_STUDENTS];
            int count = db->count;
            int i;

            clearScreen();
            printBanner();
            printMenuHeader("MERGE SORT");
            printMenuFooter();

            if (count == 0) {
                printf("\n");
                printWarning("Belum ada data mahasiswa.");
                pressEnter();
                break;
            }

            /* Copy data */
            for (i = 0; i < count; i++) {
                copyStudent(&sorted[i], &db->data[i]);
            }

            printf("\n");
            printInfo("Data SEBELUM pengurutan (Merge Sort):");
            printf("\n");
            printf("  " DIM "  NIM Elemen Pertama (Indeks 0)   : %s\n" RESET, sorted[0].nim);
            printf("  " DIM "  NIM Elemen Terakhir (Indeks %d)  : %s\n" RESET,
                   count - 1, sorted[count - 1].nim);
            printf("  " DIM "  Total data                      : %d\n" RESET, count);

            printf("\n");
            printLoading("Menjalankan Merge Sort");
            mergeSort(sorted, 0, count - 1);
            printSuccess("Merge Sort berhasil!");

            printf("\n");
            printInfo("Data SESUDAH pengurutan (Merge Sort):");

            /* Display sorted data */
            printf("\n");
            printf("  " BRIGHT_CYAN BOLD
                   "  %-4s %-15s %-25s %-20s %-5s %-5s" RESET "\n",
                   "No", "NIM", "Nama", "Jurusan", "Thn", "IPK");
            printf("  " DIM "  ");
            {
                int j;
                for (j = 0; j < UI_WIDTH - 6; j++) putchar('-');
            }
            printf(RESET "\n");

            for (i = 0; i < count; i++) {
                const char* c = (i % 2 == 0) ? WHITE : DIM WHITE;
                printf("  %s  %-4d %-15s %-25.25s %-20.20s %-5d %-5.2f"
                       RESET "\n",
                       c, i + 1,
                       sorted[i].nim, sorted[i].nama,
                       sorted[i].jurusan, sorted[i].angkatan,
                       sorted[i].ipk);
            }

            printf("\n");
            printf("  " DIM "  Algoritma: Merge Sort O(n log n)"
                   " | n = %d\n" RESET, count);

            pressEnter();
            break;
        }

        /* ── Tampilkan Data Terurut ───────────────────────── */
        case 3: {
            Student sorted[MAX_STUDENTS];
            int count = db->count;
            int i;

            clearScreen();
            printBanner();
            printMenuHeader("DATA MAHASISWA TERURUT");
            printMenuFooter();

            if (count == 0) {
                printf("\n");
                printWarning("Belum ada data mahasiswa.");
                pressEnter();
                break;
            }

            for (i = 0; i < count; i++) {
                copyStudent(&sorted[i], &db->data[i]);
            }
            mergeSort(sorted, 0, count - 1);

            printf("\n");
            printf("  " BRIGHT_CYAN BOLD
                   "  %-4s %-15s %-25s %-20s %-5s %-5s" RESET "\n",
                   "No", "NIM", "Nama", "Jurusan", "Thn", "IPK");
            printf("  " DIM "  ");
            {
                int j;
                for (j = 0; j < UI_WIDTH - 6; j++) putchar('-');
            }
            printf(RESET "\n");

            for (i = 0; i < count; i++) {
                const char* c = (i % 2 == 0) ? WHITE : DIM WHITE;
                printf("  %s  %-4d %-15s %-25.25s %-20.20s %-5d %-5.2f"
                       RESET "\n",
                       c, i + 1,
                       sorted[i].nim, sorted[i].nama,
                       sorted[i].jurusan, sorted[i].angkatan,
                       sorted[i].ipk);
            }

            printf("\n");
            printf("  " GREEN "  Data terurut berdasarkan NIM"
                   " (ascending)\n" RESET);
            printf("  " DIM "  Total: %d mahasiswa\n" RESET, count);

            pressEnter();
            break;
        }

        case 0:
            running = 0;
            break;
        }
    }
}

void parallelMenu(StudentDB* db) {
    GPAResult parallelResults[MAX_ANGKATAN];
    GPAResult serialResults[MAX_ANGKATAN];
    int numParallel = 0, numSerial = 0;
    double parallelTime = 0.0, serialTime = 0.0;
    int i;

    clearScreen();
    printBanner();
    printMenuHeader("REKAP IPK PER ANGKATAN");
    printMenuFooter();

    if (db->count == 0) {
        printf("\n");
        printWarning("Belum ada data mahasiswa.");
        pressEnter();
        return;
    }

    /* ── Serial calculation ───────────────────────────────── */
    printf("\n");
    printLoading("Menghitung IPK secara SERIAL");
    rekapIPKSerial(db->data, db->count,
                   serialResults, &numSerial, &serialTime);
    printSuccess("Perhitungan serial selesai!");

    /* ── Parallel calculation ─────────────────────────────── */
    printLoading("Menghitung IPK secara PARALEL");
    rekapIPKParallel(db->data, db->count,
                     parallelResults, &numParallel, &parallelTime);
    printSuccess("Perhitungan paralel selesai!");

    /* ── Display Results ──────────────────────────────────── */
    printf("\n");
    printInfo("Hasil Rekap IPK per Angkatan (Paralel):");
    printf("\n");

    printf("  " BRIGHT_CYAN BOLD
           "  %-10s %-10s %-15s %-15s %-15s" RESET "\n",
           "Angkatan", "Jumlah", "Min IPK", "Max IPK", "Rata-rata");
    printf("  " DIM "  ");
    {
        int j;
        for (j = 0; j < UI_WIDTH - 6; j++) putchar('-');
    }
    printf(RESET "\n");

    for (i = 0; i < numParallel; i++) {
        const char* c = (i % 2 == 0) ? WHITE : DIM WHITE;
        const char* gpaColor;

        if (parallelResults[i].avg_ipk >= 3.7f) {
            gpaColor = BRIGHT_GREEN;
        } else if (parallelResults[i].avg_ipk >= 3.5f) {
            gpaColor = GREEN;
        } else if (parallelResults[i].avg_ipk >= 3.0f) {
            gpaColor = YELLOW;
        } else {
            gpaColor = RED;
        }

        printf("  %s  %-10d %-10d %-15.2f %-15.2f " RESET,
               c,
               parallelResults[i].angkatan,
               parallelResults[i].count,
               parallelResults[i].min_ipk,
               parallelResults[i].max_ipk);
        printf("%s%-15.2f" RESET "\n",
               gpaColor,
               parallelResults[i].avg_ipk);
    }

    /* ── Performance Comparison ───────────────────────────── */
    printf("\n");
    printBoxTop();
    printBoxLineColored(BRIGHT_YELLOW BOLD,
                        "PERBANDINGAN PERFORMA");
    printBoxSep();
    {
        char buf[60];
        snprintf(buf, sizeof(buf),
                 "Serial   : %.6f ms", serialTime);
        printBoxLineColored(WHITE, buf);

        snprintf(buf, sizeof(buf),
                 "Paralel  : %.6f ms", parallelTime);
        printBoxLineColored(BRIGHT_GREEN, buf);

        printEmptyBoxLine();

        if (parallelTime > 0 && serialTime > parallelTime) {
            snprintf(buf, sizeof(buf),
                     "Speedup  : %.2fx lebih cepat (paralel)",
                     serialTime / parallelTime);
            printBoxLineColored(GREEN, buf);
        } else {
            printBoxLineColored(DIM,
                "Catatan: Dengan data kecil, overhead thread");
            printBoxLineColored(DIM,
                "mungkin membuat paralel lebih lambat.");
        }

        printEmptyBoxLine();

        snprintf(buf, sizeof(buf),
                 "Jumlah thread : %d (satu per angkatan)",
                 numParallel);
        printBoxLineColored(DIM, buf);

        snprintf(buf, sizeof(buf),
                 "Total data    : %d mahasiswa",
                 db->count);
        printBoxLineColored(DIM, buf);
    }
    printBoxBottom();

    pressEnter();
}

void studentMenu(StudentDB* db) {
    int running = 1;

    while (running) {
        clearScreen();
        printBanner();

        printMenuHeader("KELOLA DATA MAHASISWA");
        printMenuItem(1, "Lihat Semua Data Mahasiswa");
        printMenuItem(2, "Tambah Mahasiswa Baru");
        printMenuItem(3, "Cari Mahasiswa (Linear Search)");
        printMenuItem(4, "Hapus Data Mahasiswa");
        printSeparator();
        printMenuItem(0, "Kembali ke Menu Utama");
        printMenuFooter();

        switch (getMenuChoice(0, 4)) {

        /* ── Lihat Semua ──────────────────────────────────── */
        case 1: {
            clearScreen();
            printBanner();
            printMenuHeader("DATA MAHASISWA");
            printMenuFooter();
            displayAllStudents(db);
            pressEnter();
            break;
        }

        /* ── Tambah Mahasiswa ─────────────────────────────── */
        case 2: {
            char nim[MAX_NIM];
            char nama[MAX_NAMA];
            char jurusan[MAX_JURUSAN];
            int angkatan;
            float ipk;
            int result;

            clearScreen();
            printBanner();
            printMenuHeader("TAMBAH MAHASISWA BARU");
            printMenuFooter();

            printf("\n");
            printInfo("Masukkan data mahasiswa baru:");
            printf("\n");

            /* Input NIM dengan validasi */
            while (1) {
                getStringInput("NIM (hanya angka, min 7 digit)", nim, MAX_NIM);
                if (strlen(nim) >= 7 && isNumeric(nim)) {
                    break;
                }
                printError("NIM tidak valid! Harus berupa angka saja dan minimal 7 digit.");
                printf("\n");
            }

            /* Input Nama dengan validasi */
            while (1) {
                getStringInput("Nama Lengkap (huruf saja)", nama, MAX_NAMA);
                if (isValidName(nama)) {
                    break;
                }
                printError("Nama tidak valid! Hanya boleh berisi huruf, spasi, titik, atau kutip.");
                printf("\n");
            }

            /* Input Jurusan dengan validasi */
            while (1) {
                getStringInput("Jurusan", jurusan, MAX_JURUSAN);
                if (strlen(jurusan) > 0) {
                    break;
                }
                printError("Jurusan tidak boleh kosong!");
                printf("\n");
            }

            /* Input Angkatan dengan validasi */
            while (1) {
                angkatan = getIntInput("Angkatan (2000 - 2026)");
                if (angkatan >= 2000 && angkatan <= 2026) {
                    break;
                }
                printError("Angkatan tidak valid! Harus berkisar antara 2000 sampai 2026.");
                printf("\n");
            }

            ipk = getFloatInput("IPK (0.00 - 4.00)");

            printLoading("Menyimpan data");

            result = addStudent(db, nim, nama, jurusan, angkatan, ipk);

            if (result == 1) {
                printSuccess("Mahasiswa berhasil ditambahkan!");
                displayStudent(findStudentLinear(db, nim));
                printf("\n");
                {
                    char msg[80];
                    snprintf(msg, sizeof(msg),
                             "Total mahasiswa: %d", db->count);
                    printInfo(msg);
                }
            } else if (result == -1) {
                printError("NIM sudah terdaftar! Gunakan NIM yang berbeda.");
            } else {
                printError("Database penuh! Maksimal 100 mahasiswa.");
            }
            pressEnter();
            break;
        }

        /* ── Cari Mahasiswa (Linear) ──────────────────────── */
        case 3: {
            char nim[MAX_NIM];
            Student* s;

            clearScreen();
            printBanner();
            printMenuHeader("CARI MAHASISWA");
            printMenuFooter();

            printf("\n");
            getStringInput("Masukkan NIM", nim, MAX_NIM);

            printLoading("Mencari (Linear Search)");

            s = findStudentLinear(db, nim);

            if (s != NULL) {
                printSuccess("Mahasiswa ditemukan!");
                displayStudent(s);
                printf("\n");
                printf("    " DIM "Algoritma: Linear Search O(n)\n" RESET);
            } else {
                printError("Mahasiswa dengan NIM tersebut tidak ditemukan.");
            }
            pressEnter();
            break;
        }

        /* ── Hapus Data Mahasiswa ─────────────────────────── */
        case 4: {
            char nim[MAX_NIM];
            Student* s;

            clearScreen();
            printBanner();
            printMenuHeader("HAPUS DATA MAHASISWA");
            printMenuFooter();

            printf("\n");
            getStringInput("Masukkan NIM yang ingin dihapus", nim, MAX_NIM);

            s = findStudentLinear(db, nim);
            if (s == NULL) {
                printError("Mahasiswa dengan NIM tersebut tidak ditemukan!");
                pressEnter();
                break;
            }

            printWarning("Data berikut akan dihapus:");
            displayStudent(s);

            printf("\n");
            if (getYesNo("Yakin ingin menghapus data ini?")) {
                printLoading("Menghapus data");

                if (deleteStudent(db, nim)) {
                    printSuccess("Data mahasiswa berhasil dihapus!");
                    {
                        char msg[80];
                        snprintf(msg, sizeof(msg),
                                 "Sisa data: %d mahasiswa", db->count);
                        printInfo(msg);
                    }
                } else {
                    printError("Gagal menghapus data!");
                }
            } else {
                printInfo("Penghapusan dibatalkan.");
            }
            pressEnter();
            break;
        }

        case 0:
            running = 0;
            break;
        }
    }
}

void showExitAnimation(void) {
    int i;

    clearScreen();
    printf("\n\n\n");

    /* Animasi sederhana */
    for (i = 0; i < 3; i++) {
        printf("\r  " BRIGHT_CYAN BOLD
               "  Menutup program");
        {
            int d;
            for (d = 0; d <= i; d++) printf(".");
        }
        printf("   " RESET);
        fflush(stdout);
        Sleep(400);
    }

    clearScreen();
    printf("\n\n");
    printf("  " BRIGHT_CYAN BOLD
           "  ========================================\n");
    printf("  " BRIGHT_WHITE
           "    Terima kasih telah menggunakan\n");
    printf("  " BRIGHT_WHITE
           "    Student Academic Service System!\n");
    printf("  " BRIGHT_CYAN BOLD
           "  ========================================\n" RESET);
    printf("\n");
    printf("  " DIM "  SASS v1.0 - Proyek Algoritma & Pemrograman\n" RESET);
    printf("\n\n");
}
