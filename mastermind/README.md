# 🎯 Mastermind

A console-based **5-digit code-breaking game** written in C++. Inspired by the classic *Mastermind* board game, the player has **10 attempts** to deduce a randomly selected secret code using non-positional clue tokens (`B`, `W`, `_`) generated after every valid guess.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.15%2B-064F8C?logo=cmake&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-5C2D91?logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)

---

## 💡 The Idea

In *Mastermind*, giving feedback directly at each digit index would make cracking the code trivial. Instead, a real code-breaker only learns **how many** digits are in the exact spot and **how many** belong elsewhere in the code — forcing deductive reasoning across turns.

This project implements that feedback loop from scratch using C-style character arrays:

- **Non-positional clue ordering** — exact matches (`B`) are emitted first, followed by partial matches (`W`) and misses (`_`), so clue positions never leak which specific digit matched.
- **Two-pass peg evaluation** — exact hits lock both the secret slot and the guess slot before partial matches are scanned, preventing duplicate digits in a guess from double-counting against the same secret digit.
- **Zero-penalty input validation** — malformed inputs (wrong length or non-numeric characters) are rejected immediately without consuming one of the player's 10 attempts.
- **Continuous session loop** — players can quit mid-round (`q`) or start a fresh round with a newly randomized code after winning or running out of attempts.

## ✨ Features

| Feature | Description |
|---|---|
| 🎲 Randomized secret code | Picks a 5-digit secret sequence pseudo-randomly at the start of every round |
| 🔍 Two-pass clue engine | Computes `B` (exact position), `W` (wrong position) and `_` (absent) without double-counting |
| 🛡️ Input validation | Enforces exact 5-character length and numeric-only (`0–9`) input without wasting attempts |
| 🔢 Attempt counter | Tracks up to 10 valid tries and reveals the secret code if attempts run out |
| 🔁 Replay & quit controls | Supports instant exit (`q`) mid-game or re-rolling a new secret code (`y` / `n`) after a round |

## 🛠️ Tech Stack & Concepts

**Language & tooling**
- **C++17** — standard C/C++ headers (`<iostream>`, `<cstring>`, `<cstdlib>`, `<ctime>`, `<iomanip>`)
- **CMake** — cross-platform build configuration
- **MSVC / Visual Studio 2022** — primary development environment (GCC and Clang also supported)

**Engineering concepts demonstrated**
- **C-string manipulation** — null-terminated character buffers, `strcpy`, `strcmp`, `strlen`, and bounded stream extraction (`std::setw`) to prevent buffer overflows
- **Two-pass matching algorithm** — boolean visitation masks (`secUsed[]`, `guessUsed[]`) ensuring `O(k^2)` peg evaluation (`k = 5`) with strict one-to-one digit pairing
- **State-driven game loop** — clean separation between secret generation (`Select_Secret`), guess scoring (`Evaluate_Guess`), and interactive turn control
- **Defensive CLI input handling** — length checks, ASCII digit range checks (`'0'`–`'9'`), and stream EOF guards

## 🏗️ Architecture

```mermaid
flowchart TD
    Start(["Start Game / Seed RNG"]) --> Pick["Select_Secret(secnum)"]
    Pick --> CheckTries{"attempt == 10?"}
    CheckTries -- Yes --> Lose["Reveal Secret & Loss Message"]
    Lose --> Replay{"Ask_Play_Again()?"}
    CheckTries -- No --> ReadGuess["Read Input (guess or 'q')"]
    ReadGuess --> IsQuit{"guess == 'q'?"}
    IsQuit -- Yes --> End(["Exit Game"])
    IsQuit -- No --> ValidLen{"Length == 5 &\nAll Digits?"}
    ValidLen -- No --> Warn["Print Validation Error\n(Attempt Not Counted)"]
    Warn --> CheckTries
    ValidLen -- Yes --> Eval["Evaluate_Guess(secnum, guess, resp)\nPass 1: 'B' | Pass 2: 'W' | Pad: '_'"]
    Eval --> IncTry["attempt++"]
    IncTry --> IsWin{"resp == 'BBBBB'?"}
    IsWin -- No --> ShowClue["Display Attempt & Clue"]
    ShowClue --> CheckTries
    IsWin -- Yes --> Win["Print Victory Message"]
    Win --> Replay
    Replay -- Yes --> Reset["attempt = 0"] --> Pick
    Replay -- No --> End
```

**How two-pass evaluation works:** Pass 1 scans indices `0..4` where `secnum[i] == guess[i]`, writing `'B'` and marking both `secUsed[i]` and `guessUsed[i]`. Pass 2 scans remaining unmarked secret digits against unmarked guess digits, writing `'W'` on the first match and marking `guessUsed[j]` so a repeated digit in the player's guess (e.g. `77777`) can never trigger multiple clues from a single `'7'` in the secret code.

## 📁 Project Structure

```text
mastermind/
├── src/
│   └── Mastermind.cpp        # Game loop, input validation & two-pass clue evaluator
├── docs/
│   └── sample-output.txt     # Example terminal session from start to victory
├── CMakeLists.txt
└── README.md
```

## 🚀 Getting Started

### Prerequisites
- A C++17 compiler (MSVC, GCC or Clang)
- CMake 3.15+

### Build & run

From the repository root (builds all projects) or directly inside `mastermind/`:

```bash
cmake -S mastermind -B mastermind/build
cmake --build mastermind/build --config Release
```

Run the compiled executable:

```bash
# Linux / macOS
./mastermind/build/mastermind

# Windows (Visual Studio generator)
.\mastermind\build\Release\mastermind.exe
```

> **Visual Studio users:** *File → Open → Folder…* on either the repository root or `mastermind/` — VS 2022 detects `CMakeLists.txt` automatically.

## 🖥️ Usage

```text
Welcome to the Mastermind game!
Response characters:
B: correct digit in correct position
W: correct digit in incorrect position
_: incorrect digit

Order of response characters does not necessarily match digits!
Good Luck!
!You got 10 attempts!

Enter a 5-digit guess (q to quit): 92601

On try number: 1, response: BBW__
```

See [`docs/sample-output.txt`](docs/sample-output.txt) for a complete walkthrough session including validation prompts and winning output.

## 🔭 Possible Improvements

- Generate random 5-digit codes dynamically (with configurable unique vs. repeatable digits) rather than sampling from a fixed preset pool
- Replace fixed C-style `char[]` buffers with `std::string` and `std::mt19937` (`<random>`) for uniform randomness
- Add difficulty presets (code length, digit range, attempt cap) and ANSI-colored terminal pegs
- Extract `Evaluate_Guess` into a header and add unit tests with Catch2 / GoogleTest covering duplicate-digit edge cases
