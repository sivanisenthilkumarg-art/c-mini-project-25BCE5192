/*
 * ============================================================
 *  Smart Student Performance Analyzer
 *  Language : C  (C99)
 *  Storage  : students.dat  (binary file)
 *  Build    : gcc student_analyzer.c -o student_analyzer
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* --- Data Definition --- */
#define MAX_STUDENTS 200
#define FILE_NAME    "students.dat"
#define NUM_SUBJECTS 3

typedef struct {
    char  regNo[15];
    char  name[50];
    float marks[NUM_SUBJECTS];   /* sub1, sub2, sub3 */
    float total;
    float average;
    char  grade[5];              /* "A", "B", "C", "FAIL" */
} Student;

/* --- Global storage --- */
Student db[MAX_STUDENTS];
int     count = 0;

/* ==========================================
   FUNCTION 1 --� computeGrade
   Fills total, average, grade fields
   ========================================== */
void computeGrade(Student *s)
{
    s->total = 0;
    for (int i = 0; i < NUM_SUBJECTS; i++)
        s->total += s->marks[i];

    s->average = s->total / NUM_SUBJECTS;

    if (s->average >= 75)        strcpy(s->grade, "A");
    else if (s->average >= 60)   strcpy(s->grade, "B");
    else if (s->average >= 50)   strcpy(s->grade, "C");
    else                          strcpy(s->grade, "FAIL");
}

/* ==========================================
   FUNCTION 2 --� saveToFile  (file handling)
   ========================================== */
void saveToFile(void)
{
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) { printf("  [ERROR] Cannot open file for writing.\n"); return; }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(db, sizeof(Student), count, fp);
    fclose(fp);
    printf("  [OK] Records saved to %s\n", FILE_NAME);
}

/* ==========================================
   FUNCTION 3 --� loadFromFile  (file handling)
   ========================================== */
void loadFromFile(void)
{
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("  [INFO] No existing data file found. Starting fresh.\n"); return; }
    fread(&count, sizeof(int), 1, fp);
    if (count < 0 || count > MAX_STUDENTS) count = 0;
    fread(db, sizeof(Student), count, fp);
    fclose(fp);
    printf("  [OK] Loaded %d record(s) from %s\n", count, FILE_NAME);
}

/* ==========================================
   FUNCTION 4 --� findByRegNo
   Returns index or -1 if not found
   ========================================== */
int findByRegNo(const char *reg)
{
    for (int i = 0; i < count; i++)
        if (strcasecmp(db[i].regNo, reg) == 0)
            return i;
    return -1;
}

/* ==========================================
   FUNCTION 5 --� printStudent
   Formatted display of one record
   ========================================== */
void printStudent(const Student *s)
{
    printf("  +-------------------------------------+\n");
    printf("  |  Reg No  : %-26s|\n", s->regNo);
    printf("  |  Name    : %-26s|\n", s->name);
    printf("  |  Sub 1   : %-26.2f|\n", s->marks[0]);
    printf("  |  Sub 2   : %-26.2f|\n", s->marks[1]);
    printf("  |  Sub 3   : %-26.2f|\n", s->marks[2]);
    printf("  |  Total   : %-26.2f|\n", s->total);
    printf("  |  Average : %-26.2f|\n", s->average);
    printf("  |  Grade   : %-26s|\n", s->grade);
    printf("  +-------------------------------------+\n");
}

/* ==========================================
   FUNCTION 6 --� addStudent
   ========================================== */
void addStudent(void)
{
    if (count >= MAX_STUDENTS) {
        printf("  [ERROR] Database full (%d students).\n", MAX_STUDENTS);
        return;
    }

    Student s;
    printf("\n  Enter Reg No  : "); scanf("%14s", s.regNo);

    /* Duplicate check */
    if (findByRegNo(s.regNo) != -1) {
        printf("  [ERROR] RegNo '%s' already exists.\n", s.regNo);
        return;
    }

    printf("  Enter Name    : "); 
    getchar();  /* consume newline */
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';  /* strip trailing newline */

    for (int i = 0; i < NUM_SUBJECTS; i++) {
        do {
            printf("  Marks Sub %d (0-100): ", i + 1);
            scanf("%f", &s.marks[i]);
            if (s.marks[i] < 0 || s.marks[i] > 100)
                printf("  [INVALID] Please enter a value between 0 and 100.\n");
        } while (s.marks[i] < 0 || s.marks[i] > 100);
    }

    computeGrade(&s);
    db[count++] = s;
    saveToFile();
    printf("\n  [OK] Student added successfully.\n");
    printStudent(&s);
}

/* ==========================================
   FUNCTION 7 --� searchStudent
   ========================================== */
void searchStudent(void)
{
    char reg[15];
    printf("\n  Enter Reg No to search: "); scanf("%14s", reg);
    int idx = findByRegNo(reg);
    if (idx == -1)
        printf("  [NOT FOUND] No student with Reg No '%s'.\n", reg);
    else
        printStudent(&db[idx]);
}

/* ==========================================
   FUNCTION 8 --� updateMarks
   ========================================== */
void updateMarks(void)
{
    char reg[15];
    printf("\n  Enter Reg No to update: "); scanf("%14s", reg);
    int idx = findByRegNo(reg);
    if (idx == -1) {
        printf("  [NOT FOUND] No student with Reg No '%s'.\n", reg);
        return;
    }

    printf("  Updating marks for: %s\n", db[idx].name);
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        do {
            printf("  New Marks Sub %d (0-100): ", i + 1);
            scanf("%f", &db[idx].marks[i]);
            if (db[idx].marks[i] < 0 || db[idx].marks[i] > 100)
                printf("  [INVALID] Enter 0-100.\n");
        } while (db[idx].marks[i] < 0 || db[idx].marks[i] > 100);
    }

    computeGrade(&db[idx]);
    saveToFile();
    printf("\n  [OK] Marks updated.\n");
    printStudent(&db[idx]);
}

/* ==========================================
   FUNCTION 9 --� displayToppers
   ========================================== */
void displayToppers(void)
{
    if (count == 0) { printf("  [INFO] No records found.\n"); return; }

    float maxTotal = db[0].total;
    for (int i = 1; i < count; i++)
        if (db[i].total > maxTotal) maxTotal = db[i].total;

    printf("\n  *  TOPPER(S)  *\n");
    for (int i = 0; i < count; i++)
        if (db[i].total == maxTotal)
            printStudent(&db[i]);
}

/* ==========================================
   FUNCTION 10 --� classStatistics
   ========================================== */
void classStatistics(void)
{
    if (count == 0) { printf("  [INFO] No records found.\n"); return; }

    float sumAvg = 0, maxT = db[0].total, minT = db[0].total;

    for (int i = 0; i < count; i++) {
        sumAvg += db[i].average;
        if (db[i].total > maxT) maxT = db[i].total;
        if (db[i].total < minT) minT = db[i].total;
    }

    printf("\n  +======================================+\n");
    printf("  |         CLASS  STATISTICS            |\n");
    printf("  +======================================+\n");
    printf("  |  Total Students : %-18d|\n", count);
    printf("  |  Class Average  : %-18.2f|\n", sumAvg / count);
    printf("  |  Highest Total  : %-18.2f|\n", maxT);
    printf("  |  Lowest Total   : %-18.2f|\n", minT);
    printf("  +======================================+\n");
}

/* ==========================================
   FUNCTION 11 --� gradeDistribution
   ========================================== */
void gradeDistribution(void)
{
    if (count == 0) { printf("  [INFO] No records found.\n"); return; }

    int cntA = 0, cntB = 0, cntC = 0, cntF = 0;
    for (int i = 0; i < count; i++) {
        if      (strcmp(db[i].grade, "A")    == 0) cntA++;
        else if (strcmp(db[i].grade, "B")    == 0) cntB++;
        else if (strcmp(db[i].grade, "C")    == 0) cntC++;
        else if (strcmp(db[i].grade, "FAIL") == 0) cntF++;
    }

    printf("\n  +======================================+\n");
    printf("  |         GRADE  DISTRIBUTION          |\n");
    printf("  +======================================+\n");
    printf("  |  Grade A (>=75%%) : %-17d|\n", cntA);
    printf("  |  Grade B (>=60%%) : %-17d|\n", cntB);
    printf("  |  Grade C (>=50%%) : %-17d|\n", cntC);
    printf("  |  FAIL    (<50%%)  : %-17d|\n", cntF);
    printf("  +======================================+\n");
}

/* ==========================================
   FUNCTION 12 --� displayAll
   ========================================== */
void displayAll(void)
{
    if (count == 0) { printf("  [INFO] No records found.\n"); return; }
    printf("\n  All %d Student Record(s):\n", count);
    for (int i = 0; i < count; i++) {
        printf("\n  [%d]\n", i + 1);
        printStudent(&db[i]);
    }
}

/* ==========================================
   MAIN --� Menu-driven interface
   ========================================== */
int main(void)
{
    loadFromFile();

    int choice;
    do {
        printf("\n");
        printf("  +======================================+\n");
        printf("  |   SMART STUDENT PERFORMANCE ANALYZER |\n");
        printf("  +======================================+\n");
        printf("  |  1. Add Student Record               |\n");
        printf("  |  2. Display All Records              |\n");
        printf("  |  3. Search by Reg No                 |\n");
        printf("  |  4. Update Marks                     |\n");
        printf("  |  5. Display Topper(s)                |\n");
        printf("  |  6. Class Statistics                 |\n");
        printf("  |  7. Grade Distribution               |\n");
        printf("  |  0. Exit                             |\n");
        printf("  +======================================+\n");
        printf("  Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            /* flush bad input */
            while (getchar() != '\n');
            printf("  [INVALID] Please enter a number (0-7).\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAll();        break;
            case 3: searchStudent();     break;
            case 4: updateMarks();       break;
            case 5: displayToppers();    break;
            case 6: classStatistics();   break;
            case 7: gradeDistribution(); break;
            case 0: printf("  Goodbye!\n"); break;
            default: printf("  [INVALID] Choice must be 0-7.\n");
        }
    } while (choice != 0);

    return 0;
}