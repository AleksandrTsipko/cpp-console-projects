# 💻 Programming Principles II — C++ Projects

A curated collection of **interactive console applications** written in C++ during my first year of university (*Programming Principles II*). Both projects tackle practical state-management and algorithmic problems from the ground up using **procedural decomposition, composite `struct` modelling, fixed-capacity arrays, and C-string manipulation** — with zero external dependencies.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.15%2B-064F8C?logo=cmake&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

---

## 📂 Projects

| Project | Summary | Core Concepts | Docs & Sample Run |
|---|---|---|---|
| 🎯 **[Mastermind](mastermind/)** | 5-digit code-breaking game with non-positional `B` / `W` / `_` clues, zero-penalty input validation, and 10-attempt round management | Two-pass peg matching, C-strings, RNG seeding, state loop | [README](mastermind/README.md) · [Sample Output](mastermind/docs/sample-output.txt) |
| 🎓 **[University Student System](university-student-system/)** | Menu-driven registrar managing up to 100 students, departmental rules, 6th-course overload eligibility, withdrawals, and ECTS-weighted GPA/CPA | Nested `struct`s, array compaction, weighted GPA/CPA, duplicate detection | [README](university-student-system/README.md) · [Sample Output](university-student-system/docs/sample-output.txt) |

---

## 💡 The Idea

First-year systems coursework focuses on understanding what happens **underneath** high-level abstractions before reaching for STL containers or frameworks:

- **Working directly with raw arrays & C-strings** — managing null-terminated `char[]` buffers, bounded stream reads (`std::setw`, `cin.getline`), and explicit in-place array shifting on deletion.
- **Translating domain rules into code** — from non-leaking clue ordering and duplicate-digit handling in *Mastermind* to credit-weighted GPA/CPA formulas and academic overload thresholds (`CPA > 3.00` or `ECTS >= 204`) in the *University Student System*.
- **Defensive interactive CLI flows** — validating input length, character ranges, major/degree codes, and array bounds before mutating program state.

## 🛠️ Tech Stack & Concepts

**Language & tooling**
- **C++17** — standard C/C++ library only (`<iostream>`, `<cstring>`, `<cstdlib>`, `<ctime>`, `<iomanip>`, `<cmath>`)
- **CMake 3.15+** — unified top-level build plus standalone `CMakeLists.txt` in each sub-project
- **MSVC / Visual Studio 2022** — primary development environment (GCC and Clang also supported)

**Concepts demonstrated across projects**

| Engineering Concept | 🎯 Mastermind | 🎓 University Student System |
|---|:---:|:---:|
| Procedural decomposition & `const`-correctness | ✅ | ✅ |
| Null-terminated C-strings (`strcmp`, `strcpy`, `strlen`) | ✅ | ✅ |
| Defensive CLI input validation & stream guards | ✅ | ✅ |
| Composite data modelling (nested `struct`s) | — | ✅ |
| Two-pass matching with boolean visitation masks | ✅ | — |
| In-place array deletion & compaction | — | ✅ |
| Credit-weighted floating-point aggregation (GPA / CPA) | — | ✅ |

## 🏗️ Architecture

```mermaid
flowchart LR
    Root["CMakeLists.txt (Root)"] --> MM["mastermind\nExecutable"]
    Root --> US["university_system\nExecutable"]

    subgraph P1 ["🎯 Mastermind"]
        MM --> Secret["Select_Secret()"]
        MM --> Eval["Evaluate_Guess()\nTwo-Pass B / W / _ Engine"]
        MM --> Replay["Ask_Play_Again()"]
    end

    subgraph P2 ["🎓 University Student System"]
        US --> Enroll["Read_Student() &\nRegister_to_Courses()"]
        US --> Drop["Withdraw_Course()\nArray Compaction"]
        US --> Grade["Enter_Grades_Calculate_Gpa()\nECTS-Weighted GPA & CPA"]
        US --> Query["Student_Details() &\nHighest_Cpa()"]
    end
```

Each sub-project is completely self-contained: you can build both executables at once from the repository root or open either folder as an independent CMake project.

## 📁 Repository Structure

```text
.
├── mastermind/
│   ├── src/
│   │   └── Mastermind.cpp             # 5-digit Mastermind game & two-pass clue evaluator
│   ├── docs/
│   │   └── sample-output.txt          # Example gameplay session
│   ├── CMakeLists.txt
│   └── README.md                      # Detailed architecture & usage guide
├── university-student-system/
│   ├── src/
│   │   └── UniversitySystem.cpp       # Student registry, course load & GPA/CPA calculator
│   ├── docs/
│   │   └── sample-output.txt          # Example enrollment, withdrawal & grading session
│   ├── CMakeLists.txt
│   └── README.md                      # Detailed architecture & usage guide
├── .gitignore
├── CMakeLists.txt                     # Top-level CMake file building both targets
└── README.md
```

## 🚀 Getting Started

### Prerequisites
- A C++17 compiler (MSVC, GCC or Clang)
- CMake 3.15+

### Build both projects

```bash
git clone https://github.com/AleksandrTsipko/Programming-Principles-2-Assignments.git
cd Programming-Principles-2-Assignments

cmake -S . -B build
cmake --build build --config Release
```

### Run

**Linux / macOS**
```bash
./build/mastermind/mastermind
./build/university-student-system/university_system
```

**Windows (Visual Studio generator)**
```powershell
.\build\mastermind\Release\mastermind.exe
.\build\university-student-system\Release\university_system.exe
```

> **Visual Studio users:** *File → Open → Folder…* and select this repository — Visual Studio 2022 automatically detects `CMakeLists.txt` and exposes both `mastermind.exe` and `university_system.exe` in the startup target dropdown.

## 🔭 Evolution & Next Steps

These projects represent my foundation in procedural C++ from Year 1. For a follow-up project demonstrating **object-oriented design, custom templated data structures (`List<T>`), the Rule of Three, operator overloading, and file persistence**, check out **[✈️ Airport Flight Control](https://github.com/AleksandrTsipko/airport-flight-control)**.
