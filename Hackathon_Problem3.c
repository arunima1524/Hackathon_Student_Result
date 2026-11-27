/*
 * Student Result Processing System
 * --------------------------------
 * - Accepts marks in five subjects for multiple students
 * - Calculates total, percentage and grade
 * - Determines pass/fail using a minimum mark required in EACH subject
 * - Reports the class topper(s) and class average
 *
 * Compile:  gcc -Wall -o result_processor result_processor.c
 * Run:      ./result_processor
 */

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NUM_SUBJECTS 5
#define MAX_MARKS    100      /* maximum marks per subject */
#define NAME_LEN     50

static const char *SUBJECTS[NUM_SUBJECTS] = {
    "English", "Maths", "Physics", "Chemistry", "Computer Science"
};

/* Short names used as column headings in the result table */
static const char *SHORT_NAMES[NUM_SUBJECTS] = {
    "Eng", "Math", "Phy", "Chem", "CS"
};

typedef struct {
    int   roll;
    char  name[NAME_LEN];
    int   marks[NUM_SUBJECTS];
    int   total;
    float percentage;
    char  grade[3];
    int   passed;             /* 1 = pass, 0 = fail */
} Student;

/* ---------- input helpers ---------- */

static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Reads an integer in [lo, hi]; keeps asking until valid. */
static int read_int(const char *prompt, int lo, int hi)
{
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= lo && value <= hi) {
            clear_input();
            return value;
        }
        printf("  Invalid input. Enter a number between %d and %d.\n", lo, hi);
        clear_input();
    }
}

/* ---------- calculations ---------- */

static void assign_grade(Student *s, int pass_mark)
{
    (void)pass_mark;
    if (!s->passed)               strcpy(s->grade, "F");
    else if (s->percentage >= 90) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B");
    else if (s->percentage >= 60) strcpy(s->grade, "C");
    else if (s->percentage >= 50) strcpy(s->grade, "D");
    else                          strcpy(s->grade, "E");
}

static void evaluate(Student *s, int pass_mark)
{
    int i;
    s->total  = 0;
    s->passed = 1;

    for (i = 0; i < NUM_SUBJECTS; i++) {
        s->total += s->marks[i];
        if (s->marks[i] < pass_mark)
            s->passed = 0;        /* failing any one subject fails the student */
    }
    s->percentage = (float)s->total * 100.0f / (NUM_SUBJECTS * MAX_MARKS);
    assign_grade(s, pass_mark);
}

/* ---------- output ---------- */

static void print_line(char ch, int n)
{
    while (n-- > 0) putchar(ch);
    putchar('\n');
}

static void print_student_summary(const Student *st, int n, int pass_mark)
{
    int i, j;

    printf("\n");
    print_line('=', 96);
    printf("                          STUDENT-WISE RESULT SUMMARY\n");
    printf("                  (Minimum %d marks required in each subject)\n", pass_mark);
    print_line('=', 96);
    printf("%-5s %-20s", "Roll", "Name");
    for (j = 0; j < NUM_SUBJECTS; j++)
        printf(" %5s", SHORT_NAMES[j]);
    printf(" %6s %8s %6s %6s\n", "Total", "Percent", "Grade", "Result");
    print_line('-', 96);

    for (i = 0; i < n; i++) {
        printf("%-5d %-20.20s", st[i].roll, st[i].name);
        for (j = 0; j < NUM_SUBJECTS; j++)
            printf(" %5d", st[i].marks[j]);
        printf(" %6d %7.2f%% %6s %6s\n",
               st[i].total, st[i].percentage, st[i].grade,
               st[i].passed ? "PASS" : "FAIL");
    }
    print_line('=', 96);
}

static void print_class_report(const Student *st, int n)
{
    int i, j, pass_count = 0, best_total = -1, has_topper = 0;
    long grand_total = 0;
    double subj_sum[NUM_SUBJECTS] = {0};

    for (i = 0; i < n; i++) {
        grand_total += st[i].total;
        if (st[i].passed) {
            pass_count++;
            if (st[i].total > best_total) best_total = st[i].total;
        }
        for (j = 0; j < NUM_SUBJECTS; j++)
            subj_sum[j] += st[i].marks[j];
    }

    printf("\n");
    print_line('=', 60);
    printf("                  CLASS PERFORMANCE REPORT\n");
    print_line('=', 60);
    printf("Total students      : %d\n", n);
    printf("Passed              : %d\n", pass_count);
    printf("Failed              : %d\n", n - pass_count);
    printf("Pass percentage     : %.2f%%\n", pass_count * 100.0 / n);
    printf("Class average total : %.2f / %d\n",
           (double)grand_total / n, NUM_SUBJECTS * MAX_MARKS);
    printf("Class average %%     : %.2f%%\n",
           (double)grand_total * 100.0 / (n * NUM_SUBJECTS * MAX_MARKS));

    printf("\nSubject-wise class average:\n");
    for (j = 0; j < NUM_SUBJECTS; j++)
        printf("  %-17s : %.2f\n", SUBJECTS[j], subj_sum[j] / n);

    printf("\nClass topper (highest total among students who passed):\n");
    for (i = 0; i < n; i++) {
        if (st[i].passed && st[i].total == best_total) {
            has_topper = 1;
            printf("  Roll %d - %s | Total: %d | %.2f%% | Grade: %s\n",
                   st[i].roll, st[i].name, st[i].total,
                   st[i].percentage, st[i].grade);
        }
    }
    if (!has_topper)
        printf("  No topper - no student passed all subjects.\n");

    print_line('=', 60);
}

/* ---------- main ---------- */

int main(void)
{
    Student students[MAX_STUDENTS];
    int n, pass_mark, i, j;
    char prompt[80];

    printf("=== STUDENT RESULT PROCESSING SYSTEM ===\n\n");

    n = read_int("Number of students (1-100)         : ", 1, MAX_STUDENTS);
    pass_mark = read_int("Minimum pass mark in each subject  : ", 0, MAX_MARKS);

    for (i = 0; i < n; i++) {
        printf("\n--- Student %d of %d ---\n", i + 1, n);

        students[i].roll = read_int("Roll number : ", 1, 999999);

        for (;;) {
            printf("Name        : ");
            if (scanf(" %49[^\n]", students[i].name) == 1) {
                clear_input();
                break;
            }
            clear_input();
            printf("  Name cannot be empty.\n");
        }

        for (j = 0; j < NUM_SUBJECTS; j++) {
            snprintf(prompt, sizeof prompt,
                     "Marks in %s (0-%d) : ", SUBJECTS[j], MAX_MARKS);
            students[i].marks[j] = read_int(prompt, 0, MAX_MARKS);
        }

        evaluate(&students[i], pass_mark);
    }

    print_student_summary(students, n, pass_mark);
    print_class_report(students, n);

    return 0;
}