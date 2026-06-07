#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

/* Define if not available in older MinGW headers */
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

/* ── Initialization ───────────────────────────────────────── */

void initUI(void) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    COORD size = { 115, 9000 };
    SMALL_RECT rect = { 0, 0, 114, 35 };

    /* Paksa ukuran buffer dan window terminal agar lebar dan tidak memotong UI tabel */
    SetConsoleScreenBufferSize(hOut, size);
    SetConsoleWindowInfo(hOut, TRUE, &rect);

    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    SetConsoleTitleA("Student Academic Service System - SASS v1.0");
}

void showSplashScreen(void) {
    clearScreen();
    printf("\n\n\n");
    printf("  " BRIGHT_CYAN BOLD "   ███████╗ █████╗ ███████╗███████╗\n");
    printf("  " BRIGHT_CYAN BOLD "   ██╔════╝██╔══██╗██╔════╝██╔════╝\n");
    printf("  " BRIGHT_CYAN BOLD "   ███████╗███████║███████╗███████╗\n");
    printf("  " BRIGHT_BLUE BOLD  "   ╚════██║██╔══██║╚════██║╚════██║\n");
    printf("  " BRIGHT_BLUE BOLD  "   ███████║██║  ██║███████║███████║\n");
    printf("  " BRIGHT_BLUE BOLD  "   ╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝\n" RESET);
    printf("  " CYAN "   Student Academic Service System - SASS v1.0\n\n" RESET);
    printf("  " DIM WHITE "   Sistem Layanan Akademik Mahasiswa Terpadu\n\n\n" RESET);

    /* Loading animation */
    printf("  " BRIGHT_WHITE "   Loading system modules...\n" RESET);
    printf("     " BRIGHT_CYAN "[");
    int i;
    for (i = 0; i < 30; i++) {
        printf("█");
        fflush(stdout);
        Sleep(40);
    }
    printf("] 100%%\n" RESET);
    Sleep(300);
}

void clearScreen(void) {
    system("cls");
}

/* ── Internal Helpers ─────────────────────────────────────── */

static void repeatChar(const char* ch, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s", ch);
    }
}

static void printSpaces(int count) {
    int i;
    for (i = 0; i < count; i++) {
        putchar(' ');
    }
}

/* ── Banner ───────────────────────────────────────────────── */

void printBanner(void) {
    int innerW = UI_WIDTH - 2;
    int padL, padR;

    /* ASCII art lines */
    const char* art1 = "[ S A S S ]";
    const char* title    = "STUDENT ACADEMIC SERVICE SYSTEM";
    const char* subtitle = "Sistem Layanan Akademik Mahasiswa";
    const char* version  = "~ v1.0 ~";

    printf("\n");

    /* ═══ Top double border ═══ */
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x94");
    repeatChar("\xe2\x95\x90", innerW);
    printf("\xe2\x95\x97" RESET "\n");

    /* Empty line */
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printSpaces(innerW);
    printf(BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Decorative accent line */
    padL = (innerW - 50) / 2;
    padR = innerW - 50 - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printSpaces(padL);
    printf(DIM CYAN);
    repeatChar("\xe2\x96\x91", 50); /* ░ decorative fill */
    printf(RESET);
    printSpaces(padR);
    printf(BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Art label */
    padL = (innerW - (int)strlen(art1)) / 2;
    padR = innerW - (int)strlen(art1) - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printf(BRIGHT_MAGENTA BOLD);
    printSpaces(padL);
    printf("%s", art1);
    printSpaces(padR);
    printf(RESET BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Title */
    padL = (innerW - (int)strlen(title)) / 2;
    padR = innerW - (int)strlen(title) - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printf(BRIGHT_WHITE BOLD);
    printSpaces(padL);
    printf("%s", title);
    printSpaces(padR);
    printf(RESET BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Subtitle */
    padL = (innerW - (int)strlen(subtitle)) / 2;
    padR = innerW - (int)strlen(subtitle) - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printf(CYAN);
    printSpaces(padL);
    printf("%s", subtitle);
    printSpaces(padR);
    printf(RESET BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Version */
    padL = (innerW - (int)strlen(version)) / 2;
    padR = innerW - (int)strlen(version) - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printf(DIM WHITE);
    printSpaces(padL);
    printf("%s", version);
    printSpaces(padR);
    printf(RESET BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Decorative accent line */
    padL = (innerW - 50) / 2;
    padR = innerW - 50 - padL;
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printSpaces(padL);
    printf(DIM CYAN);
    repeatChar("\xe2\x96\x91", 50);
    printf(RESET);
    printSpaces(padR);
    printf(BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* Empty line */
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET);
    printSpaces(innerW);
    printf(BRIGHT_CYAN BOLD "\xe2\x95\x91" RESET "\n");

    /* ═══ Bottom double border ═══ */
    printf("  " BRIGHT_CYAN BOLD "\xe2\x95\x9a");
    repeatChar("\xe2\x95\x90", innerW);
    printf("\xe2\x95\x9d" RESET "\n");

    printf("\n");
}

/* ── Menu Header / Footer ────────────────────────────────── */

void printMenuHeader(const char* title) {
    int innerW   = UI_WIDTH - 2;
    int titleLen = (int)strlen(title);
    int dashes   = UI_WIDTH - titleLen - 4;  /* -4 for " ── " spacing */
    int leftD, rightD;

    if (dashes < 4) dashes = 4;
    leftD  = dashes / 2;
    rightD = dashes - leftD;

    printf("\n  " BRIGHT_CYAN);
    printf("\xe2\x94\x8c"); /* ┌ */
    repeatChar("\xe2\x94\x80", leftD);
    printf(RESET " " BRIGHT_YELLOW BOLD "%s" RESET " " BRIGHT_CYAN, title);
    repeatChar("\xe2\x94\x80", rightD);
    printf("\xe2\x94\x90" RESET "\n");

    /* Empty line inside menu */
    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET);
    printSpaces(innerW);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

void printMenuFooter(void) {
    int innerW = UI_WIDTH - 2;

    /* Empty line */
    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET);
    printSpaces(innerW);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");

    /* Bottom border */
    printf("  " BRIGHT_CYAN);
    printf("\xe2\x94\x94");
    repeatChar("\xe2\x94\x80", innerW);
    printf("\xe2\x94\x98" RESET "\n");
}

/* ── Menu Items ───────────────────────────────────────────── */

void printMenuItem(int num, const char* text) {
    int innerW    = UI_WIDTH - 2;
    int textLen   = (int)strlen(text);
    int contentW  = 9 + textLen;  /* "   [X]  text" = 3+3+3+textLen */
    int pad       = innerW - contentW;

    if (pad < 0) pad = 0;

    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET);

    if (num == 0) {
        /* Exit/back item */
        printf("   " RED "[%d]" RESET "  " DIM "%s" RESET, num, text);
    } else {
        /* Normal item with arrow */
        printf("   " BRIGHT_YELLOW "[%d]" RESET "  " BRIGHT_WHITE "%s" RESET, num, text);
    }

    printSpaces(pad);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

void printSeparator(void) {
    int innerW = UI_WIDTH - 2;
    int lineW  = innerW - 6;  /* padding on each side */

    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET "   " DIM CYAN);
    repeatChar("\xe2\x94\x80", lineW);
    printf(RESET "   " BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

void printDoubleSeparator(void) {
    int innerW = UI_WIDTH - 2;
    int lineW  = innerW - 6;

    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET "   " DIM CYAN);
    repeatChar("\xe2\x95\x90", lineW);
    printf(RESET "   " BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

/* ── Messages ─────────────────────────────────────────────── */

void printSuccess(const char* msg) {
    printf("\n  " GREEN BOLD " \xe2\x9c\x94 " RESET GREEN "%s" RESET "\n", msg);
}

void printError(const char* msg) {
    printf("\n  " RED BOLD " \xe2\x9c\x98 " RESET RED "%s" RESET "\n", msg);
}

void printWarning(const char* msg) {
    printf("\n  " YELLOW BOLD " \xe2\x96\xb2 " RESET YELLOW "%s" RESET "\n", msg);
}

void printInfo(const char* msg) {
    printf("\n  " BRIGHT_CYAN BOLD " \xe2\x96\xb6 " RESET CYAN "%s" RESET "\n", msg);
}

void printLoading(const char* msg) {
    int i;
    printf("  " BRIGHT_YELLOW "  %s", msg);
    fflush(stdout);
    for (i = 0; i < 3; i++) {
        Sleep(250);
        printf(" \xe2\x96\xaa"); /* ▪ */
        fflush(stdout);
    }
    Sleep(150);
    printf(RESET "\n");
}

/* ── Input ────────────────────────────────────────────────── */

void pressEnter(void) {
    printf("\n  " DIM "  Tekan Enter untuk melanjutkan..." RESET);
    fflush(stdout);
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

int getMenuChoice(int min, int max) {
    char buffer[50];
    int  choice;

    while (1) {
        printf("\n  " BRIGHT_YELLOW " \xe2\x96\xb6 " BRIGHT_WHITE "Pilih menu: " RESET);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = '\0';
            if (sscanf(buffer, "%d", &choice) == 1) {
                if (choice >= min && choice <= max) {
                    return choice;
                }
            }
        }
        printf("  " RED "  \xe2\x9c\x98 Pilihan tidak valid! Masukkan angka %d-%d." RESET "\n",
               min, max);
    }
}

void getStringInput(const char* prompt, char* buffer, int size) {
    printf("  " BRIGHT_YELLOW " \xe2\x96\xb6 " BRIGHT_WHITE "%s: " RESET, prompt);
    fflush(stdout);

    if (fgets(buffer, size, stdin) != NULL) {
        /* Check if newline was captured */
        char* nl = strchr(buffer, '\n');
        if (nl) {
            *nl = '\0';
        } else {
            /* Buffer penuh, newline masih di stdin — flush sisa input */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
        /* Strip carriage return \r if present */
        char* cr = strchr(buffer, '\r');
        if (cr) {
            *cr = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

int getIntInput(const char* prompt) {
    char buffer[50];
    int  value;

    while (1) {
        printf("  " BRIGHT_YELLOW " \xe2\x96\xb6 " BRIGHT_WHITE "%s: " RESET, prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = '\0';
            if (sscanf(buffer, "%d", &value) == 1) {
                return value;
            }
        }
        printf("  " RED "  \xe2\x9c\x98 Input tidak valid! Masukkan angka." RESET "\n");
    }
}

float getFloatInput(const char* prompt) {
    char  buffer[50];
    float value;

    while (1) {
        printf("  " BRIGHT_YELLOW " \xe2\x96\xb6 " BRIGHT_WHITE "%s: " RESET, prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = '\0';
            if (sscanf(buffer, "%f", &value) == 1) {
                if (value >= 0.0f && value <= 4.0f) {
                    return value;
                }
                printf("  " RED "  \xe2\x9c\x98 IPK harus antara 0.00 - 4.00." RESET "\n");
            } else {
                printf("  " RED "  \xe2\x9c\x98 Input tidak valid!" RESET "\n");
            }
        }
    }
}

/* ── Box Drawing Helpers ──────────────────────────────────── */

void printBoxTop(void) {
    int innerW = UI_WIDTH - 2;
    printf("  " BRIGHT_CYAN);
    printf("\xe2\x94\x8c");
    repeatChar("\xe2\x94\x80", innerW);
    printf("\xe2\x94\x90" RESET "\n");
}

void printBoxBottom(void) {
    int innerW = UI_WIDTH - 2;
    printf("  " BRIGHT_CYAN);
    printf("\xe2\x94\x94");
    repeatChar("\xe2\x94\x80", innerW);
    printf("\xe2\x94\x98" RESET "\n");
}

void printBoxSep(void) {
    int innerW = UI_WIDTH - 2;
    printf("  " BRIGHT_CYAN);
    printf("\xe2\x94\x9c");
    repeatChar("\xe2\x94\x80", innerW);
    printf("\xe2\x94\xa4" RESET "\n");
}

void printBoxLine(const char* text) {
    int innerW = UI_WIDTH - 2;
    int textLen = (int)strlen(text);
    int pad = innerW - textLen - 1;

    if (pad < 0) pad = 0;

    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET " %s", text);
    printSpaces(pad);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

void printBoxLineColored(const char* color, const char* text) {
    int innerW  = UI_WIDTH - 2;
    int textLen = (int)strlen(text);
    int pad     = innerW - textLen - 1;

    if (pad < 0) pad = 0;

    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET " %s%s" RESET, color, text);
    printSpaces(pad);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

void printEmptyBoxLine(void) {
    int innerW = UI_WIDTH - 2;
    printf("  " BRIGHT_CYAN "\xe2\x94\x82" RESET);
    printSpaces(innerW);
    printf(BRIGHT_CYAN "\xe2\x94\x82" RESET "\n");
}

/* ── Confirmation ─────────────────────────────────────────── */

int getYesNo(const char* prompt) {
    char buffer[20];

    while (1) {
        printf("  " BRIGHT_YELLOW " \xe2\x96\xb6 " BRIGHT_WHITE "%s " YELLOW "(y/n): " RESET, prompt);
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = '\0';
            if (buffer[0] == 'y' || buffer[0] == 'Y') return 1;
            if (buffer[0] == 'n' || buffer[0] == 'N') return 0;
        }
        printf("  " RED "  \xe2\x9c\x98 Masukkan 'y' atau 'n'." RESET "\n");
    }
}
