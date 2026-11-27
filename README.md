# Hackathon_Student_Result

Student Result and Grade Analyzer
C Programming Mini Hackathon - Problem 3

Batch: 26
Team members: 1) Arunima Saxena 590034107
              2) Bhumi Choudhary 590033936

Faculty: Mr. Milton Kumar

1. Problem Statement

Develop a result-processing program that calculates student performance across multiple subjects.
Requirements

. Accept marks for five subjects for multiple students.
· Calculate total marks, percentage and grade.
. Identify pass/fail status using a specified minimum mark in each subject.
. Display the class topper and class average.

Expected output: a student-wise result summary and a class performance report.

2. Objectives and Features

Objectives:
. Apply core C concepts (arrays, structures, functions, loops, conditionals, strings) to a practical
problem.
. Build a reliable program that never accepts invalid marks.
. Work as a team: design, code, test and document together.

Features:
. Handles 1 to 100 students, each with 5 subjects (English, Maths, Physics, Chemistry,
Computer Science).
. The minimum pass mark per subject is entered by the user at run time.
· Calculates total, percentage and grade for every student automatically.
. Strict pass rule: failing any one subject fails the student (grade F).
. Class performance report: total, passed and failed counts, pass percentage, class average
(marks and %), subject-wise averages, and the class topper(s).
. Topper rule: highest total among students who passed. Ties are all listed. If nobody passes, the
report says so.


3. Grading Scheme

      Condition                                                                   Grade                      
Any subject below the pass mark                                                  F (Fail)
Percentage≥90                                                                       A+
80 ≤ Percentage <90                                                                 A
70 ≤ Percentage <80                                                                 B
60 Percentage < 70                                                                  C                                                       
50 Percentage <60                                                                   D
Percentage < 50 (all subjects passed)                                               E

Percentage = Total marks x 100 / (5 x 100)

4. Algorithm

i) Start.
ii) Read the number of students n (1-100) and the minimum pass mark (0-100). Re-ask on invalid input.
iii) For each student i from 1 to n:
     a) Read roll number and name (name cannot be empty).
     b) Read marks for the 5 subjects (each 0-100).
     c) Set total = 0 and passed = 1.
     d) For each subject: add the mark to total ; if the mark is below the pass mark, set passed = 0.
     e) Compute percentage = total x 100 / 500.
     f) Assign the grade (F if passed = 0, otherwise by percentage).
iv) Print the student-wise result table.
v) Class report: count passes, sum the totals and each subject's marks, find the highest total
among students who passed.
vi) Print pass/fail counts, pass %, class averages, subject-wise averages and topper(s).

5. C Programming Concepts Used

Variables, constants (#define): MAX_STUDENTS, NUM_SUBJECTS, MAX_MARKS, totals and counters
Operators: arithmetic for total, percentage and averages; relational and logical for pass checks
Conditional statements: if / else if grade ladder, pass/fail decision, topper check
Loops: for loops over students and subjects; for(;;) validation loops; while in print_line()
Arrays: marks[5], students[100], subj_sum[5], subject-name tables
Strings: name[], strcpy() for grades, %49[^\n] to read names with spaces
Functions: read_int, evaluate, assign_grade, print_student_summary, print_class_report, print_line, clear_input
Structures: Student struct grouping roll, name, marks, total, percentage, grade and status
Pointers: pass-by-reference (Student *s) and const Student *st


6. Test summary

Pass Mark: 33
1. Input:  Roll No. : 1
           Name: M
           Marks in English: 65 
           Marks in Maths: 55 
           Marks in Physics: 35 
           Marks in Chemistry: 64 
           Marks in Computer Science: 57  
   Expected Result: 276, 55.20%, D, PASS. 
   Output Result: : 276, 55.20%, D, PASS.
   Result: ✔
2. Input:  Roll No. : 2
           Name: N
           Marks in English: 32 
           Marks in Maths: 34 
           Marks in Physics: 35 
           Marks in Chemistry: 30 
           Marks in Computer Science: 55  
   Expected Result: 186, 37.20%, F, FAIL 
   Output Result: : 186, 37.20%, F, FAIL 
   Result: ✔
3. Input:  Roll No. : 2
           Name: K
           Marks in English: 85
           Marks in Maths: 74
           Marks in Physics: 46 
           Marks in Chemistry: 55 
           Marks in Computer Science: 75  
   Expected Result: 335, 67.00%, C, PASS
   Output Result: : 335, 67.00%, C, PASS 
   Result: ✔
5. Input: Class report for Tests 1–3. 
   Expected: 2 pass, 1 fail, 66.67%, average 265.67 / 500 (53.13%), topper Roll 3 – K. 
   Actual: 2 pass, 1 fail, 66.67%, average 265.67 / 500 (53.13%), topper Roll 3 – K.  
   Result: ✔
6. Input: Subject averages for Tests 1–3. 
   Expected: Eng 60.67, Math 54.33, Phy 38.67, Chem 49.67, CS 62.33. 
   Actual: 60.67, Math 54.33, Phy 38.67, Chem 49.67, CS 62.33.  
   Result: ✔
7. Input: Number of students = 0, 101 or abc. 
   Expected: "Invalid input. Enter a number between 1 and 100." and asks again.
   Actual: "Invalid input. Enter a number between 1 and 100." and asks again. 
   Result: ✔
8. Input: Marks = 105, -5 or xyz. 
   Expected: "Invalid input. Enter a number between 0 and 100." and asks again.
   Actual: "Invalid input. Enter a number between 0 and 100." and asks again.
   Result: ✔
9. Input: Two students tied on the highest total (300 and 300). 
   Expected: Both listed as toppers. 
   Actual: Both listed. 
   Result: ✔
10. Input: Nobody passes. 
    Expected: "No topper - no student passed all subjects." 
    Actual: Handled in code. 
    Result: ✔

7. Repositary Content
   README.md
   Hackathon_Problem3.c
   Presentation
   Flowchart



