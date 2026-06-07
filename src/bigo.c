
#include "bigo.h"
#include "ui.h"
#include <stdio.h>

void displayBigOAnalysis(void) {
    clearScreen();
    printBanner();

    /* ── Header ──────────────────────────────────────────── */
    printBoxTop();
    printBoxLineColored(BRIGHT_WHITE BOLD,
                        "ANALISIS KOMPLEKSITAS BIG O");
    printBoxLineColored(DIM,
                        "Analisis waktu dan ruang setiap algoritma");
    printBoxSep();

    /* ── Queue Operations ────────────────────────────────── */
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_CYAN BOLD,
                        "[1] QUEUE - Antrian Layanan Akademik");
    printBoxLineColored(DIM,
                        "    Implementasi: Linked List (FIFO)");
    printEmptyBoxLine();
    printBoxLineColored(YELLOW,
                        "    Operasi          Best    Avg     Worst");
    printBoxLine(       "    -------          ----    ---     -----");
    printBoxLineColored(GREEN,
                        "    Enqueue          O(1)    O(1)    O(1)");
    printBoxLineColored(GREEN,
                        "    Dequeue          O(1)    O(1)    O(1)");
    printBoxLineColored(GREEN,
                        "    Peek             O(1)    O(1)    O(1)");
    printBoxLineColored(YELLOW,
                        "    Display          O(n)    O(n)    O(n)");
    printBoxLineColored(DIM,
                        "    Space: O(n)");
    printBoxSep();

    /* ── Stack Operations ────────────────────────────────── */
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_CYAN BOLD,
                        "[2] STACK - Riwayat Perubahan KRS");
    printBoxLineColored(DIM,
                        "    Implementasi: Linked List (LIFO)");
    printEmptyBoxLine();
    printBoxLineColored(YELLOW,
                        "    Operasi          Best    Avg     Worst");
    printBoxLine(       "    -------          ----    ---     -----");
    printBoxLineColored(GREEN,
                        "    Push             O(1)    O(1)    O(1)");
    printBoxLineColored(GREEN,
                        "    Pop              O(1)    O(1)    O(1)");
    printBoxLineColored(GREEN,
                        "    Peek             O(1)    O(1)    O(1)");
    printBoxLineColored(YELLOW,
                        "    Display          O(n)    O(n)    O(n)");
    printBoxLineColored(DIM,
                        "    Space: O(n)");
    printBoxSep();

    /* ── Divide & Conquer ────────────────────────────────── */
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_CYAN BOLD,
                        "[3] DIVIDE & CONQUER - Pencarian Mahasiswa");
    printBoxLineColored(DIM,
                        "    Implementasi: Merge Sort + Binary Search");
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_MAGENTA BOLD,
                        "    A. Merge Sort (Pengurutan NIM)");
    printBoxLineColored(YELLOW,
                        "    Operasi          Best       Avg        Worst");
    printBoxLine(       "    -------          ----       ---        -----");
    printBoxLineColored(YELLOW,
                        "    Merge Sort       O(nlogn)   O(nlogn)   O(nlogn)");
    printBoxLineColored(DIM,
                        "    Space: O(n) - array sementara untuk merge");
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_MAGENTA BOLD,
                        "    B. Binary Search (Pencarian NIM)");
    printBoxLineColored(YELLOW,
                        "    Operasi          Best       Avg        Worst");
    printBoxLine(       "    -------          ----       ---        -----");
    printBoxLineColored(GREEN,
                        "    Binary Search    O(1)       O(logn)    O(logn)");
    printBoxLineColored(DIM,
                        "    Space: O(1) - iteratif");
    printBoxLineColored(DIM,
                        "    Prasyarat: Data harus terurut");
    printBoxSep();

    /* ── Algoritma Paralel ───────────────────────────────── */
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_CYAN BOLD,
                        "[4] PARALEL - Rekap IPK per Angkatan");
    printBoxLineColored(DIM,
                        "    Implementasi: Windows Threads (CreateThread)");
    printEmptyBoxLine();
    printBoxLineColored(YELLOW,
                        "    Metode           Kompleksitas");
    printBoxLine(       "    ------           ------------");
    printBoxLineColored(YELLOW,
                        "    Serial           O(n x k)");
    printBoxLineColored(GREEN,
                        "    Paralel          O(n)");
    printEmptyBoxLine();
    printBoxLineColored(DIM,
                        "    n = jumlah mahasiswa");
    printBoxLineColored(DIM,
                        "    k = jumlah angkatan (thread)");
    printBoxLineColored(DIM,
                        "    Space: O(k) - satu thread per angkatan");
    printBoxSep();

    /* ── Perbandingan Umum ───────────────────────────────── */
    printEmptyBoxLine();
    printBoxLineColored(BRIGHT_YELLOW BOLD,
                        "RINGKASAN PERBANDINGAN");
    printEmptyBoxLine();
    printBoxLineColored(YELLOW,
                        "    Algoritma        Waktu        Ruang");
    printBoxLine(       "    ---------        -----        -----");
    printBoxLineColored(GREEN,
                        "    Enqueue/Dequeue  O(1)         O(n)");
    printBoxLineColored(GREEN,
                        "    Push/Pop         O(1)         O(n)");
    printBoxLineColored(YELLOW,
                        "    Merge Sort       O(n log n)   O(n)");
    printBoxLineColored(GREEN,
                        "    Binary Search    O(log n)     O(1)");
    printBoxLineColored(GREEN,
                        "    Rekap Paralel    O(n)         O(k)");
    printEmptyBoxLine();

    printBoxBottom();
}
