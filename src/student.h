#ifndef STUDENT_H
#define STUDENT_H


#define MAX_STUDENTS 100
#define MAX_NIM      15
#define MAX_NAMA     50
#define MAX_JURUSAN  40

typedef struct {
    char  nim[MAX_NIM];
    char  nama[MAX_NAMA];
    char  jurusan[MAX_JURUSAN];
    int   angkatan;
    float ipk;
} Student;

typedef struct {
    Student data[MAX_STUDENTS];
    int     count;
} StudentDB;

/* ── Functions ────────────────────────────────────────────── */
void     initStudentDB(StudentDB* db);
void     loadSampleData(StudentDB* db);
int      addStudent(StudentDB* db, const char* nim, const char* nama,
                    const char* jurusan, int angkatan, float ipk);
int      deleteStudent(StudentDB* db, const char* nim);
Student* findStudentLinear(StudentDB* db, const char* nim);
void     displayStudent(const Student* s);
void     displayAllStudents(const StudentDB* db);
void     copyStudent(Student* dest, const Student* src);
int      getStudentCount(const StudentDB* db);

/* ── File I/O ─────────────────────────────────────────────── */
int      saveStudentsToFile(const StudentDB* db, const char* filename);
int      loadStudentsFromFile(StudentDB* db, const char* filename);

#endif /* STUDENT_H */
