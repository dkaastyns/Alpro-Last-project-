#ifndef UI_H
#define UI_H


/* ── ANSI Color Codes ─────────────────────────────────────── */
#define RESET           "\033[0m"
#define BOLD            "\033[1m"
#define DIM             "\033[2m"

#define RED             "\033[31m"
#define GREEN           "\033[32m"
#define YELLOW          "\033[33m"
#define BLUE            "\033[34m"
#define MAGENTA         "\033[35m"
#define CYAN            "\033[36m"
#define WHITE           "\033[37m"

#define BRIGHT_RED      "\033[91m"
#define BRIGHT_GREEN    "\033[92m"
#define BRIGHT_YELLOW   "\033[93m"
#define BRIGHT_BLUE     "\033[94m"
#define BRIGHT_MAGENTA  "\033[95m"
#define BRIGHT_CYAN     "\033[96m"
#define BRIGHT_WHITE    "\033[97m"

#define BG_BLUE         "\033[44m"
#define BG_CYAN         "\033[46m"
#define BG_MAGENTA      "\033[45m"
#define BG_GREEN        "\033[42m"

/* ── UI Constants ─────────────────────────────────────────── */
#define UI_WIDTH 90

/* ── Initialization ───────────────────────────────────────── */
void initUI(void);
void showSplashScreen(void);
void clearScreen(void);

/* ── Banner & Headers ─────────────────────────────────────── */
void printBanner(void);
void printMenuHeader(const char* title);
void printMenuFooter(void);

/* ── Menu Items ───────────────────────────────────────────── */
void printMenuItem(int num, const char* text);
void printSeparator(void);
void printDoubleSeparator(void);

/* ── Messages ─────────────────────────────────────────────── */
void printSuccess(const char* msg);
void printError(const char* msg);
void printWarning(const char* msg);
void printInfo(const char* msg);
void printLoading(const char* msg);

/* ── Input ────────────────────────────────────────────────── */
void pressEnter(void);
int  getMenuChoice(int min, int max);
void getStringInput(const char* prompt, char* buffer, int size);
int  getIntInput(const char* prompt);
float getFloatInput(const char* prompt);
int  getYesNo(const char* prompt);

/* ── Box Drawing Helpers ──────────────────────────────────── */
void printBoxTop(void);
void printBoxBottom(void);
void printBoxSep(void);
void printBoxLine(const char* text);
void printBoxLineColored(const char* color, const char* text);
void printEmptyBoxLine(void);

#endif /* UI_H */
