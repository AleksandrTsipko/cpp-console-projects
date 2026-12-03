#include <iostream>
#include <cstring>
#include <iomanip>
#include <cmath>
using namespace std;

const int MAX = 100;
const int STANDARD_COURSES = 5;
const int MAX_COURSES = 6;

struct courseinfo
{
    char crscode[20];
    int ectscred;
};

struct studentinfo
{
    char name[50];
    char address[50];
    char phnum[20];
    char stid[20];
    char major[8];
    char deg[8];
    double cpa;
    int ects;
    double tgp;
    courseinfo courses[MAX_COURSES];
    int crsnum;
    double gpa;
    bool coursesGraded;
};

// Prototypes
void Read_Student(studentinfo student[], int snum);
bool Already_Registered(const studentinfo student[], const int maxsize, const int snum);
void Register_to_Courses(studentinfo student[], const int maxsize, const char stid[]);
int How_Many_Students(const studentinfo student[], const int maxsize);
bool Find_Student(const studentinfo student[], const int maxsize, const char id[]);
void Student_Details(const studentinfo student[], const int maxsize, const char name[]);
void Withdraw_Course(studentinfo student[], const int maxsize, const char id[]);
void Enter_Grades_Calculate_Gpa(studentinfo student[], const int maxsize, const char id[]);
void Display_Students_Acc_To_Criteria(const studentinfo student[], const int maxsize, int criteria);
void Highest_Cpa(const studentinfo student[], const int maxsize);
double Highest_CPA(const studentinfo student[], const int maxsize);

static void Clear_Line()
{
    cin.ignore(10000, '\n');
}

static bool Grade_To_Points(const char grade[], double& points)
{
    if (strcmp(grade, "A") == 0)       { points = 4.0; return true; }
    if (strcmp(grade, "A-") == 0)      { points = 3.7; return true; }
    if (strcmp(grade, "B+") == 0)      { points = 3.3; return true; }
    if (strcmp(grade, "B") == 0)       { points = 3.0; return true; }
    if (strcmp(grade, "B-") == 0)      { points = 2.7; return true; }
    if (strcmp(grade, "C+") == 0)      { points = 2.3; return true; }
    if (strcmp(grade, "C") == 0)       { points = 2.0; return true; }
    if (strcmp(grade, "C-") == 0)      { points = 1.7; return true; }
    if (strcmp(grade, "D+") == 0)      { points = 1.3; return true; }
    if (strcmp(grade, "D") == 0)       { points = 1.0; return true; }
    if (strcmp(grade, "D-") == 0)      { points = 0.7; return true; }
    if (strcmp(grade, "F") == 0)       { points = 0.0; return true; }
    return false;
}

int main()
{
    int choice = 0;
    studentinfo student[MAX] = {};

    cout << fixed << setprecision(2);
    cout << "Welcome to the University Student Management System\n";

    do
    {
        cout << "\n1) Read a student"
             << "\n2) Return number of students"
             << "\n3) Find student"
             << "\n4) Print student details"
             << "\n5) Withdraw course(s)"
             << "\n6) Enter grades and calculate GPA"
             << "\n7) Display students according to criteria"
             << "\n8) Highest CPA"
             << "\n9) Exit"
             << "\nEnter choice: ";

        if (!(cin >> choice))
        {
            break;
        }

        switch (choice)
        {
        case 1:
        {
            int studentindex;
            cout << "\nEnter student's index (0 - " << MAX - 1 << ") to read information: ";
            cin >> studentindex;
            if (studentindex < 0 || studentindex >= MAX)
            {
                cout << "Invalid index. Must be between 0 and " << MAX - 1 << ".\n";
            }
            else
            {
                Read_Student(student, studentindex);
            }
            break;
        }
        case 2:
        {
            cout << "\nNumber of registered students: "
                 << How_Many_Students(student, MAX) << "\n";
            break;
        }
        case 3:
        {
            char id[20];
            cout << "\nEnter student's ID: ";
            cin >> setw(20) >> id;
            if (Find_Student(student, MAX, id))
            {
                cout << "Student found.\n";
            }
            else
            {
                cout << "Student not found.\n";
            }
            break;
        }
        case 4:
        {
            char name[50];
            Clear_Line();
            cout << "\nEnter student's full name to print details: ";
            cin.getline(name, 50);
            Student_Details(student, MAX, name);
            break;
        }
        case 5:
        {
            char id[20];
            cout << "\nEnter ID of the student to withdraw course(s): ";
            cin >> setw(20) >> id;
            Withdraw_Course(student, MAX, id);
            break;
        }
        case 6:
        {
            char id[20];
            cout << "\nEnter ID of the student to enter grades and calculate GPA: ";
            cin >> setw(20) >> id;
            Enter_Grades_Calculate_Gpa(student, MAX, id);
            break;
        }
        case 7:
        {
            int criteria;
            cout << "\nEnter minimum completed ECTS credits: ";
            cin >> criteria;
            Display_Students_Acc_To_Criteria(student, MAX, criteria);
            break;
        }
        case 8:
        {
            Highest_Cpa(student, MAX);
            break;
        }
        case 9:
        {
            cout << "\nHope to see you again!\nBye!\n";
            break;
        }
        default:
        {
            cout << "\nInvalid choice, try again.\n";
            break;
        }
        }
    } while (choice != 9);

    return 0;
}

void Read_Student(studentinfo student[], int snum)
{
    Clear_Line();
    bool duplicate = false;

    do
    {
        if (duplicate)
        {
            cout << "\nA student with the same ID or phone number is already registered. Please re-enter.\n";
            Clear_Line();
        }

        student[snum] = {};
        cout << "\nReading data for student slot " << snum + 1;
        cout << "\nEnter student's name: ";
        cin.getline(student[snum].name, 50);
        cout << "Enter student's address: ";
        cin.getline(student[snum].address, 50);
        cout << "Enter student's phone number: ";
        cin.getline(student[snum].phnum, 20);
        cout << "Enter student's ID: ";
        cin.getline(student[snum].stid, 20);

        bool validMajor = false;
        do
        {
            cout << "Enter student's major (COMP / DATA / CENG / MIS): ";
            cin >> setw(8) >> student[snum].major;
            validMajor = (strcmp(student[snum].major, "COMP") == 0 ||
                          strcmp(student[snum].major, "DATA") == 0 ||
                          strcmp(student[snum].major, "CENG") == 0 ||
                          strcmp(student[snum].major, "MIS") == 0);
            if (!validMajor)
            {
                cout << "Invalid major, try again.\n";
            }
        } while (!validMajor);

        bool validDeg = false;
        do
        {
            cout << "Enter student's degree (BSc / MSc): ";
            cin >> setw(8) >> student[snum].deg;
            validDeg = (strcmp(student[snum].deg, "BSc") == 0 ||
                        strcmp(student[snum].deg, "MSc") == 0);
            if (!validDeg)
            {
                cout << "Invalid degree, try again.\n";
            }
        } while (!validDeg);

        do
        {
            cout << "Enter previously completed ECTS credits (0 for new student): ";
            cin >> student[snum].ects;
            if (student[snum].ects < 0)
            {
                cout << "ECTS credits cannot be negative.\n";
            }
        } while (student[snum].ects < 0);

        if (student[snum].ects > 0)
        {
            do
            {
                cout << "Enter current CPA (0.00 - 4.00): ";
                cin >> student[snum].cpa;
                if (student[snum].cpa < 0.0 || student[snum].cpa > 4.0)
                {
                    cout << "CPA must be between 0.00 and 4.00.\n";
                }
            } while (student[snum].cpa < 0.0 || student[snum].cpa > 4.0);
            student[snum].tgp = student[snum].cpa * student[snum].ects;
        }

        duplicate = Already_Registered(student, MAX, snum);
    } while (duplicate);

    Register_to_Courses(student, MAX, student[snum].stid);
}

bool Already_Registered(const studentinfo student[], const int maxsize, const int snum)
{
    for (int i = 0; i < maxsize; i++)
    {
        if (i != snum && student[i].stid[0] != '\0')
        {
            if (strcmp(student[snum].stid, student[i].stid) == 0 ||
                strcmp(student[snum].phnum, student[i].phnum) == 0)
            {
                return true;
            }
        }
    }
    return false;
}

void Register_to_Courses(studentinfo student[], const int maxsize, const char stid[])
{
    for (int i = 0; i < maxsize; i++)
    {
        if (strcmp(student[i].stid, stid) == 0)
        {
            cout << "\n--- Course Registration (" << STANDARD_COURSES << " standard courses) ---\n";
            int c = 0;
            while (c < STANDARD_COURSES)
            {
                cout << "Enter course " << c + 1 << " code: ";
                cin >> setw(20) >> student[i].courses[c].crscode;
                do
                {
                    cout << "Enter ECTS credits for " << student[i].courses[c].crscode << ": ";
                    cin >> student[i].courses[c].ectscred;
                    if (student[i].courses[c].ectscred <= 0)
                    {
                        cout << "ECTS credits must be positive.\n";
                    }
                } while (student[i].courses[c].ectscred <= 0);
                c++;
            }

            if (student[i].cpa > 3.0 || student[i].ects >= 204)
            {
                char takeExtra[8];
                cout << "\nStudent qualifies for an overload course (CPA > 3.00 or ECTS >= 204)."
                     << "\nRegister a 6th course? (y/n): ";
                cin >> setw(8) >> takeExtra;
                if (strcmp(takeExtra, "y") == 0 || strcmp(takeExtra, "Y") == 0)
                {
                    cout << "Enter course 6 code: ";
                    cin >> setw(20) >> student[i].courses[c].crscode;
                    do
                    {
                        cout << "Enter ECTS credits for " << student[i].courses[c].crscode << ": ";
                        cin >> student[i].courses[c].ectscred;
                        if (student[i].courses[c].ectscred <= 0)
                        {
                            cout << "ECTS credits must be positive.\n";
                        }
                    } while (student[i].courses[c].ectscred <= 0);
                    c++;
                }
            }

            student[i].crsnum = c;
            student[i].coursesGraded = false;
            cout << "Registered " << c << " course(s) for student " << student[i].name << ".\n";
            return;
        }
    }
}

int How_Many_Students(const studentinfo student[], const int maxsize)
{
    int amount = 0;
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0')
        {
            amount++;
        }
    }
    return amount;
}

bool Find_Student(const studentinfo student[], const int maxsize, const char id[])
{
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && strcmp(student[i].stid, id) == 0)
        {
            return true;
        }
    }
    return false;
}

void Student_Details(const studentinfo student[], const int maxsize, const char name[])
{
    int identicalstud[MAX];
    int samename = 0;

    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && strcmp(student[i].name, name) == 0)
        {
            identicalstud[samename++] = i;
        }
    }

    if (samename >= 1)
    {
        cout << "\nFound " << samename << " student(s) named \"" << name << "\":\n";
        for (int j = 0; j < samename; j++)
        {
            const studentinfo& s = student[identicalstud[j]];
            cout << "\n----------------------------------------"
                 << "\nName:                   " << s.name
                 << "\nAddress:                " << s.address
                 << "\nPhone number:           " << s.phnum
                 << "\nStudent ID:             " << s.stid
                 << "\nMajor:                  " << s.major
                 << "\nDegree:                 " << s.deg
                 << "\nCPA:                    " << s.cpa
                 << "\nLatest Semester GPA:    " << s.gpa
                 << "\nECTS Credits completed: " << s.ects
                 << "\nTotal Grade Points:     " << s.tgp
                 << "\nCurrent courses (" << s.crsnum << "):";

            for (int k = 0; k < s.crsnum; k++)
            {
                cout << "\n  [" << k << "] " << s.courses[k].crscode
                     << " | " << s.courses[k].ectscred << " ECTS";
            }
            cout << "\n----------------------------------------\n";
        }
    }
    else
    {
        cout << "\nNo registered students found with name: " << name << "\n";
    }
}

void Withdraw_Course(studentinfo student[], const int maxsize, const char id[])
{
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && strcmp(student[i].stid, id) == 0)
        {
            if (student[i].crsnum == 0)
            {
                cout << "Student has no active courses to withdraw.\n";
                return;
            }

            int todel = 0;
            while (student[i].crsnum > 0)
            {
                cout << "\nCurrent courses for " << student[i].name << ":";
                for (int k = 0; k < student[i].crsnum; k++)
                {
                    cout << "\n  [" << k << "] " << student[i].courses[k].crscode
                         << " (" << student[i].courses[k].ectscred << " ECTS)";
                }
                cout << "\nEnter index (0 - " << student[i].crsnum - 1
                     << ") of course to withdraw (-1 to stop): ";
                cin >> todel;

                if (todel == -1)
                {
                    break;
                }
                if (todel < 0 || todel >= student[i].crsnum)
                {
                    cout << "Invalid course index.\n";
                    continue;
                }

                cout << "Withdrew course " << student[i].courses[todel].crscode << ".\n";
                for (int k = todel; k < student[i].crsnum - 1; k++)
                {
                    strcpy(student[i].courses[k].crscode, student[i].courses[k + 1].crscode);
                    student[i].courses[k].ectscred = student[i].courses[k + 1].ectscred;
                }
                student[i].courses[student[i].crsnum - 1] = {};
                student[i].crsnum--;
            }
            return;
        }
    }
    cout << "Student with ID " << id << " not found.\n";
}

void Enter_Grades_Calculate_Gpa(studentinfo student[], const int maxsize, const char id[])
{
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && strcmp(student[i].stid, id) == 0)
        {
            if (student[i].crsnum == 0)
            {
                cout << "Student has no registered courses to grade.\n";
                return;
            }
            if (student[i].coursesGraded)
            {
                cout << "Grades for this student's current courses have already been recorded.\n";
                return;
            }

            double semGradePoints = 0.0;
            int semAttemptedEcts = 0;
            int semPassedEcts = 0;

            for (int j = 0; j < student[i].crsnum; j++)
            {
                char grade[8];
                double points = 0.0;
                bool valid = false;

                do
                {
                    cout << "Enter letter grade (A, A-, B+, B, B-, C+, C, C-, D+, D, D-, F) for "
                         << student[i].courses[j].crscode << " ("
                         << student[i].courses[j].ectscred << " ECTS): ";
                    cin >> setw(8) >> grade;
                    valid = Grade_To_Points(grade, points);
                    if (!valid)
                    {
                        cout << "Invalid grade. Please use standard letter grades (e.g. A, B+, C-).\n";
                    }
                } while (!valid);

                int cred = student[i].courses[j].ectscred;
                semAttemptedEcts += cred;
                semGradePoints += cred * points;
                if (strcmp(grade, "F") != 0)
                {
                    semPassedEcts += cred;
                }
            }

            student[i].gpa = (semAttemptedEcts > 0) ? (semGradePoints / semAttemptedEcts) : 0.0;

            int priorEcts = student[i].ects;
            double priorPoints = student[i].cpa * priorEcts;
            int totalWeightedEcts = priorEcts + semAttemptedEcts;

            student[i].tgp += semGradePoints;
            student[i].ects += semPassedEcts;
            student[i].cpa = (totalWeightedEcts > 0) ? ((priorPoints + semGradePoints) / totalWeightedEcts) : 0.0;
            student[i].coursesGraded = true;

            cout << "\nSemester GPA: " << student[i].gpa
                 << "\nUpdated CPA:  " << student[i].cpa
                 << "\nCompleted ECTS: " << student[i].ects << "\n";
            return;
        }
    }
    cout << "Student with ID " << id << " not found.\n";
}

void Display_Students_Acc_To_Criteria(const studentinfo student[], const int maxsize, int criteria)
{
    int matches = 0;
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && student[i].ects >= criteria)
        {
            cout << "\nStudent's name: " << student[i].name
                 << " | ID: " << student[i].stid
                 << " | ECTS: " << student[i].ects
                 << " | CPA: " << student[i].cpa;
            matches++;
        }
    }
    if (matches == 0)
    {
        cout << "No students found with at least " << criteria << " completed ECTS credits.\n";
    }
    else
    {
        cout << "\n";
    }
}

void Highest_Cpa(const studentinfo student[], const int maxsize)
{
    double maxCpa = Highest_CPA(student, maxsize);
    if (maxCpa < 0.0)
    {
        cout << "\nNo registered students currently meet the >= 180 ECTS graduation honours threshold.\n";
        return;
    }

    cout << "\nGraduating student(s) (ECTS >= 180) with the highest CPA (" << maxCpa << "):\n";
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && student[i].ects >= 180)
        {
            if (fabs(student[i].cpa - maxCpa) < 1e-6)
            {
                cout << "  - " << student[i].name << " (ID: " << student[i].stid
                     << ", Major: " << student[i].major
                     << ", ECTS: " << student[i].ects
                     << ", CPA: " << student[i].cpa << ")\n";
            }
        }
    }
}

double Highest_CPA(const studentinfo student[], const int maxsize)
{
    double maxCpa = -1.0;
    for (int i = 0; i < maxsize; i++)
    {
        if (student[i].stid[0] != '\0' && student[i].ects >= 180)
        {
            if (student[i].cpa > maxCpa)
            {
                maxCpa = student[i].cpa;
            }
        }
    }
    return maxCpa;
}
