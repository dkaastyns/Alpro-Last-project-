
#include "student.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── Initialization ───────────────────────────────────────── */

void initStudentDB(StudentDB* db) {
    db->count = 0;
    memset(db->data, 0, sizeof(db->data));
}

/* ── Sample Data (20 mahasiswa) ───────────────────────────── */

void loadSampleData(StudentDB* db) {
    /* Angkatan 2021 */
    addStudent(db, "2021001", "Ahmad Rizky Pratama",  "Teknik Informatika", 2021, 3.75f);
    addStudent(db, "2021002", "Siti Nurhaliza",       "Sistem Informasi",   2021, 3.82f);
    addStudent(db, "2021003", "Budi Santoso",         "Teknik Informatika", 2021, 3.45f);
    addStudent(db, "2021004", "Dewi Lestari",         "Sistem Informasi",   2021, 3.91f);
    addStudent(db, "2021005", "Farhan Abdullah",      "Teknik Komputer",    2021, 3.20f);

    /* Angkatan 2022 */
    addStudent(db, "2022001", "Rina Wati",            "Teknik Informatika", 2022, 3.65f);
    addStudent(db, "2022002", "Andi Wijaya",          "Sistem Informasi",   2022, 3.50f);
    addStudent(db, "2022003", "Maya Sari",            "Teknik Informatika", 2022, 3.88f);
    addStudent(db, "2022004", "Dimas Prayoga",        "Teknik Komputer",    2022, 3.33f);
    addStudent(db, "2022005", "Putri Handayani",      "Sistem Informasi",   2022, 3.70f);

    /* Angkatan 2023 */
    addStudent(db, "2023001", "Rizal Firmansyah",     "Teknik Informatika", 2023, 3.55f);
    addStudent(db, "2023002", "Anisa Rahma",          "Sistem Informasi",   2023, 3.78f);
    addStudent(db, "2023003", "Hendra Gunawan",       "Teknik Komputer",    2023, 3.42f);
    addStudent(db, "2023004", "Lina Marlina",         "Teknik Informatika", 2023, 3.95f);
    addStudent(db, "2023005", "Yoga Pratama",         "Sistem Informasi",   2023, 3.60f);

    /* Angkatan 2024 */
    addStudent(db, "2024001", "Nadia Safitri",        "Teknik Informatika", 2024, 3.80f);
    addStudent(db, "2024002", "Kevin Susanto",        "Sistem Informasi",   2024, 3.15f);
    addStudent(db, "2024003", "Sarah Amalia",         "Teknik Komputer",    2024, 3.67f);
    addStudent(db, "2024004", "Bayu Nugroho",         "Teknik Informatika", 2024, 3.48f);
    addStudent(db, "2024005", "Citra Dewi",           "Sistem Informasi",   2024, 3.85f);
    addStudent(db, "21120124130052", "Ahmad Dika Styansah", "Teknik Komputer", 2024, 3.85f);
    addStudent(db, "21120124130071", "Muhamad Ali Rohman",   "Teknik Komputer", 2024, 3.90f);
    addStudent(db, "21120124140121", "Muhammad Habiburrahman", "Teknik Komputer", 2024, 3.75f);
}

/* ── CRUD Operations ──────────────────────────────────────── */

int addStudent(StudentDB* db, const char* nim, const char* nama,
               const char* jurusan, int angkatan, float ipk) {
    if (db->count >= MAX_STUDENTS) {
        return 0;  /* Database penuh */
    }

    /* Cek duplikat NIM */
    if (findStudentLinear(db, nim) != NULL) {
        return -1; /* NIM sudah ada */
    }

    strncpy(db->data[db->count].nim,     nim,     MAX_NIM - 1);
    strncpy(db->data[db->count].nama,    nama,    MAX_NAMA - 1);
    strncpy(db->data[db->count].jurusan, jurusan, MAX_JURUSAN - 1);
    db->data[db->count].nim[MAX_NIM - 1]         = '\0';
    db->data[db->count].nama[MAX_NAMA - 1]       = '\0';
    db->data[db->count].jurusan[MAX_JURUSAN - 1] = '\0';
    db->data[db->count].angkatan = angkatan;
    db->data[db->count].ipk      = ipk;
    db->count++;

    return 1;  /* Berhasil */
}

/* ── Delete Student — O(n) ────────────────────────────────── */
int deleteStudent(StudentDB* db, const char* nim) {
    int i, found = -1;

    /* Cari index mahasiswa */
    for (i = 0; i < db->count; i++) {
        if (strcmp(db->data[i].nim, nim) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        return 0;  /* Tidak ditemukan */
    }

    /* Geser data ke kiri untuk mengisi gap */
    for (i = found; i < db->count - 1; i++) {
        memcpy(&db->data[i], &db->data[i + 1], sizeof(Student));
    }

    /* Bersihkan slot terakhir */
    memset(&db->data[db->count - 1], 0, sizeof(Student));
    db->count--;

    return 1;  /* Berhasil */
}

Student* findStudentLinear(StudentDB* db, const char* nim) {
    int i;
    for (i = 0; i < db->count; i++) {
        if (strcmp(db->data[i].nim, nim) == 0) {
            return &db->data[i];
        }
    }
    return NULL;
}

/* ── Display ──────────────────────────────────────────────── */

void displayStudent(const Student* s) {
    if (s == NULL) return;

    printf("\n");
    printBoxTop();
    {
        char buf[60];
        snprintf(buf, sizeof(buf), "NIM       : %s", s->nim);
        printBoxLineColored(BRIGHT_WHITE, buf);
        snprintf(buf, sizeof(buf), "Nama      : %s", s->nama);
        printBoxLineColored(BRIGHT_CYAN, buf);
        snprintf(buf, sizeof(buf), "Jurusan   : %s", s->jurusan);
        printBoxLineColored(WHITE, buf);
        snprintf(buf, sizeof(buf), "Angkatan  : %d", s->angkatan);
        printBoxLineColored(WHITE, buf);

        /* IPK with color coding */
        if (s->ipk >= 3.7f) {
            snprintf(buf, sizeof(buf), "IPK       : %.2f  (Cum Laude)", s->ipk);
            printBoxLineColored(BRIGHT_GREEN, buf);
        } else if (s->ipk >= 3.5f) {
            snprintf(buf, sizeof(buf), "IPK       : %.2f  (Sangat Memuaskan)", s->ipk);
            printBoxLineColored(GREEN, buf);
        } else if (s->ipk >= 3.0f) {
            snprintf(buf, sizeof(buf), "IPK       : %.2f  (Memuaskan)", s->ipk);
            printBoxLineColored(YELLOW, buf);
        } else {
            snprintf(buf, sizeof(buf), "IPK       : %.2f", s->ipk);
            printBoxLineColored(RED, buf);
        }
    }
    printBoxBottom();
}

void displayAllStudents(const StudentDB* db) {
    int i;

    if (db->count == 0) {
        printWarning("Belum ada data mahasiswa.");
        return;
    }

    printf("\n");

    /* Table header with background */
    printf("  " BOLD BRIGHT_CYAN
           "  %-4s %-15s %-25s %-20s %-5s %-5s" RESET "\n",
           "No", "NIM", "Nama", "Jurusan", "Thn", "IPK");

    /* Separator line */
    printf("  " CYAN "  ");
    {
        int j;
        for (j = 0; j < UI_WIDTH - 6; j++) printf("\xe2\x94\x80"); /* ─ */
    }
    printf(RESET "\n");

    for (i = 0; i < db->count; i++) {
        const char* rowColor;
        const char* ipkColor;

        /* Alternating row style */
        if (i % 2 == 0) {
            rowColor = WHITE;
        } else {
            rowColor = DIM WHITE;
        }

        /* IPK color coding */
        if (db->data[i].ipk >= 3.7f) {
            ipkColor = BRIGHT_GREEN;
        } else if (db->data[i].ipk >= 3.5f) {
            ipkColor = GREEN;
        } else if (db->data[i].ipk >= 3.0f) {
            ipkColor = YELLOW;
        } else {
            ipkColor = RED;
        }

        printf("  %s  %-4d %-15s %-25.25s %-20.20s %-5d" RESET " %s%-5.2f" RESET "\n",
               rowColor,
               i + 1,
               db->data[i].nim,
               db->data[i].nama,
               db->data[i].jurusan,
               db->data[i].angkatan,
               ipkColor,
               db->data[i].ipk);
    }

    /* Footer */
    printf("  " CYAN "  ");
    {
        int j;
        for (j = 0; j < UI_WIDTH - 6; j++) printf("\xe2\x94\x80"); /* ─ */
    }
    printf(RESET "\n");
    printf("  " BRIGHT_WHITE "  Total: " BRIGHT_CYAN "%d" BRIGHT_WHITE " mahasiswa" RESET "\n", db->count);
}

/* ── Utility ──────────────────────────────────────────────── */

void copyStudent(Student* dest, const Student* src) {
    memcpy(dest, src, sizeof(Student));
}

int getStudentCount(const StudentDB* db) {
    return db->count;
}

/* ── File I/O ─────────────────────────────────────────────── */

int saveStudentsToFile(const StudentDB* db, const char* filename) {
    FILE* fp = fopen(filename, "w");
    int i;
    if (fp == NULL) {
        return 0; /* Gagal membuka file */
    }

    for (i = 0; i < db->count; i++) {
        fprintf(fp, "%s;%s;%s;%d;%.2f\n",
                db->data[i].nim,
                db->data[i].nama,
                db->data[i].jurusan,
                db->data[i].angkatan,
                db->data[i].ipk);
    }

    fclose(fp);
    return 1;
}

int loadStudentsFromFile(StudentDB* db, const char* filename) {
    FILE* fp = fopen(filename, "r");
    char line[256];

    if (fp == NULL) {
        return 0; /* File tidak ada atau gagal dibuka */
    }

    /* Reset database */
    db->count = 0;
    memset(db->data, 0, sizeof(db->data));

    while (fgets(line, sizeof(line), fp)) {
        char nim[MAX_NIM], nama[MAX_NAMA], jurusan[MAX_JURUSAN];
        int angkatan;
        float ipk;
        char* token;

        /* Hapus karakter newline */
        line[strcspn(line, "\n")] = '\0';
        line[strcspn(line, "\r")] = '\0';

        /* Parsing format: NIM;Nama;Jurusan;Angkatan;IPK */
        token = strtok(line, ";");
        if (!token) continue;
        strncpy(nim, token, MAX_NIM - 1);
        nim[MAX_NIM - 1] = '\0';

        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(nama, token, MAX_NAMA - 1);
        nama[MAX_NAMA - 1] = '\0';

        token = strtok(NULL, ";");
        if (!token) continue;
        strncpy(jurusan, token, MAX_JURUSAN - 1);
        jurusan[MAX_JURUSAN - 1] = '\0';

        token = strtok(NULL, ";");
        if (!token) continue;
        angkatan = atoi(token);

        token = strtok(NULL, ";");
        if (!token) continue;
        ipk = (float)atof(token);

        /* Tambahkan tanpa validasi duplikat karena dari file tepercaya */
        if (db->count < MAX_STUDENTS) {
            strncpy(db->data[db->count].nim, nim, MAX_NIM - 1);
            strncpy(db->data[db->count].nama, nama, MAX_NAMA - 1);
            strncpy(db->data[db->count].jurusan, jurusan, MAX_JURUSAN - 1);
            db->data[db->count].angkatan = angkatan;
            db->data[db->count].ipk = ipk;
            db->count++;
        }
    }

    fclose(fp);
    return 1;
}
