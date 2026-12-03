# 🎓 University Student System

A menu-driven **university student records and academic performance system** written in C++. It manages student profiles, enforces departmental enrollment rules, handles course registration and withdrawals, and computes **ECTS-weighted semester GPAs and cumulative CPAs** across up to 100 student records using structured C-style arrays.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.15%2B-064F8C?logo=cmake&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

---

## 💡 The Idea

University registrar systems don't just store contact details — every operation has academic rules attached: which majors and degrees are valid, who is allowed to take a 6th overload course, how course withdrawals compact a student's schedule, and how letter grades translate into credit-weighted semester and cumulative averages.

This project models that workflow end-to-end:

- **Duplicate-safe enrollment** — new student entries are validated against existing student IDs and phone numbers, as well as allowed majors (`COMP`, `DATA`, `CENG`, `MIS`) and degrees (`BSc`, `MSc`).
- **Rule-based course overload** — every student registers for 5 standard courses, while high-performing or senior students (`CPA > 3.00` or `ECTS >= 204`) automatically unlock an optional 6th course.
- **ECTS-weighted GPA & CPA engine** — maps 12 standard letter grades (`A` down to `F`) onto the `4.00` scale, weights each course by its ECTS credits, and updates cumulative TGP, CPA, and earned ECTS (excluding failed `F` credits).
- **Graduation honours lookup** — filters cohorts by completed ECTS thresholds and identifies graduating seniors (`ECTS >= 180`) tied for the highest CPA.

## ✨ Features

| Feature | Description |
|---|---|
| 📝 Student registration | Enrolls a student profile with duplicate detection, major/degree validation, and prior credit intake |
| 📚 Smart course load | Registers 5 core courses and unlocks a 6th overload slot when `CPA > 3.00` or `ECTS >= 204` |
| 🔎 Lookup & profiles | Counts active students, checks existence by ID, or prints full academic transcripts by name (handling homonyms) |
| ➖ Course withdrawal | Interactively drops courses by index while shifting remaining entries to keep the array contiguous |
| 📊 GPA & CPA calculator | Converts `A`–`F` letter grades into ECTS-weighted semester GPA and cumulative CPA |
| 🏆 Cohort & honours queries | Lists students meeting an ECTS threshold and finds graduating seniors (`ECTS >= 180`) with the top CPA |

## 🛠️ Tech Stack & Concepts

**Language & tooling**
- **C++17** — standard library headers (`<iostream>`, `<cstring>`, `<iomanip>`, `<cmath>`)
- **CMake** — cross-platform build configuration
- **MSVC / Visual Studio 2022** — primary development environment (GCC and Clang also supported)

**Engineering concepts demonstrated**
- **Composite data modelling** — nested `struct` composition (`studentinfo` owning a fixed-capacity array of `courseinfo` records)
- **Procedural decomposition** — clear `const`-correct function boundaries separating read-only queries (`Find_Student`, `Student_Details`, `Highest_CPA`) from state mutations (`Read_Student`, `Withdraw_Course`, `Enter_Grades_Calculate_Gpa`)
- **In-place array compaction** — shifting `courseinfo` elements left on withdrawal (`O(k)`) to maintain contiguous active indices `0..crsnum-1`
- **Floating-point & credit arithmetic** — weighted averages across prior and current ECTS credits, plus epsilon comparison (`std::fabs < 1e-6`) when matching tied top CPAs
- **Mixed stream input handling** — coordinating formatted extraction (`cin >>`) with line-oriented input (`cin.getline`) via explicit buffer flushing

## 🏗️ Architecture

```mermaid
classDiagram
    class UniversitySystem {
        +Read_Student(student, snum)
        +Already_Registered(student, maxsize, snum) bool
        +Register_to_Courses(student, maxsize, stid)
        +How_Many_Students(student, maxsize) int
        +Find_Student(student, maxsize, id) bool
        +Student_Details(student, maxsize, name)
        +Withdraw_Course(student, maxsize, id)
        +Enter_Grades_Calculate_Gpa(student, maxsize, id)
        +Display_Students_Acc_To_Criteria(student, maxsize, criteria)
        +Highest_Cpa(student, maxsize)
        +Highest_CPA(student, maxsize) double
    }
    class studentinfo {
        +char name[50]
        +char address[50]
        +char phnum[20]
        +char stid[20]
        +char major[8]
        +char deg[8]
        +double cpa
        +int ects
        +double tgp
        +courseinfo courses[6]
        +int crsnum
        +double gpa
        +bool coursesGraded
    }
    class courseinfo {
        +char crscode[20]
        +int ectscred
    }
    UniversitySystem --> studentinfo : manages [0..99]
    studentinfo *-- courseinfo : owns [0..5]
```

**How GPA & CPA calculation works:** For each registered course, the letter grade is mapped to grade points on the `0.0–4.0` scale (`A = 4.0`, `A- = 3.7`, `B+ = 3.3`, …, `D- = 0.7`, `F = 0.0`). Semester GPA is computed as `sum(ects * points) / sum(ects)`, cumulative CPA blends prior weighted points with the new semester's grade points, and only passed courses (`points > 0`) increment the student's completed ECTS total.

## 📁 Project Structure

```text
university-student-system/
├── src/
│   └── UniversitySystem.cpp   # Struct definitions, validation rules & menu operations
├── docs/
│   └── sample-output.txt      # Example session: registration, overload, withdrawal & GPA
├── CMakeLists.txt
└── README.md
```

## 🚀 Getting Started

### Prerequisites
- A C++17 compiler (MSVC, GCC or Clang)
- CMake 3.15+

### Build & run

From the repository root (builds all projects) or directly inside `university-student-system/`:

```bash
cmake -S university-student-system -B university-student-system/build
cmake --build university-student-system/build --config Release
```

Run the compiled executable:

```bash
# Linux / macOS
./university-student-system/build/university_system

# Windows (Visual Studio generator)
.\university-student-system\build\Release\university_system.exe
```

> **Visual Studio users:** *File → Open → Folder…* on either the repository root or `university-student-system/` — VS 2022 detects `CMakeLists.txt` automatically.

## 🖥️ Usage

```text
Welcome to the University Student Management System

1) Read a student
2) Return number of students
3) Find student
4) Print student details
5) Withdraw course(s)
6) Enter grades and calculate GPA
7) Display students according to criteria
8) Highest CPA
9) Exit
Enter choice:
```

### Supported Academic Codes

- **Majors:** `COMP` (Computer Science), `DATA` (Data Science), `CENG` (Computer Engineering), `MIS` (Management Information Systems)
- **Degrees:** `BSc`, `MSc`
- **Grading scale:** `A` (`4.0`), `A-` (`3.7`), `B+` (`3.3`), `B` (`3.0`), `B-` (`2.7`), `C+` (`2.3`), `C` (`2.0`), `C-` (`1.7`), `D+` (`1.3`), `D` (`1.0`), `D-` (`0.7`), `F` (`0.0`)

See [`docs/sample-output.txt`](docs/sample-output.txt) for a full walkthrough of enrolling an honours student, taking a 6th overload course, withdrawing a course, computing GPA/CPA, and querying top graduating seniors.

## 🔭 Possible Improvements

- Persist student records and transcripts between sessions using CSV/JSON file I/O or SQLite
- Replace fixed-size arrays (`student[100]`, `char[]`) with `std::vector`, `std::string`, and `std::unordered_map` for `O(1)` lookup by student ID
- Encapsulate `studentinfo` and registrar operations inside a `UniversityRegistry` class with separate `.h` / `.cpp` modules
- Add automated unit tests (GoogleTest / Catch2) for GPA/CPA edge cases, course withdrawal compaction, and duplicate enrollment checks
