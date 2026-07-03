# Sudoku Solver (C++)

A console-based **Sudoku Solver** using a classic backtracking algorithm, with an attractive colored terminal UI and a step-by-step solving animation. Built as **Task 3** of the **CodeAlpha C++ Programming Internship**.

---

## ✨ Features

- 🧠 **Backtracking algorithm** — recursively tries digits 1–9 in each empty cell, checking row / column / 3×3 box constraints, and backtracks whenever a placement leads to a dead end
- 🎨 **Attractive console UI** — colored banner, boxed 9×9 grid with 3×3 subgrid dividers, and given clues (cyan) shown in a different color from digits filled in by the solver (green)
- 🎬 **Solving animation** — optionally watch the solution reveal itself cell by cell, great for a demo/LinkedIn video (skip it for an instant result if you prefer)
- 📋 **3 built-in sample puzzles** — Easy, Medium, and Hard difficulty
- ✍️ **Custom puzzle input** — enter your own 9×9 puzzle row by row
- ✅ **Puzzle validation** — checks the starting puzzle for conflicting clues (duplicate number in a row/column/box) before attempting to solve, so it never wastes time on a broken puzzle
- 📊 Reports the number of placement attempts the algorithm made, as a fun stat
- Written in **plain C++98-compatible style**, so it compiles cleanly on any compiler/IDE, old or new (Code::Blocks, Dev-C++, g++, MSVC, etc.)

---

## 🛠 How to Compile & Run

### Using g++ (Linux / macOS / Windows with MinGW)
```bash
g++ -o sudoku CodeAlpha_SudokuSolver.cpp
./sudoku
```

### Using Code::Blocks / Dev-C++
1. Create a new **Console Application** project.
2. Replace the generated `main.cpp` with `CodeAlpha_SudokuSolver.cpp`.
3. Build and Run (`F9`).

No special compiler flags or C++ standard are required — it compiles as-is under C++98 or later.

---

## ▶️ How It Works

1. Pick a sample puzzle (Easy/Medium/Hard) or enter your own.
2. The program checks the puzzle is valid (no duplicate clues).
3. Choose whether to watch the step-by-step solving animation.
4. The backtracking algorithm solves the puzzle, and the final grid is shown with clues and solved digits color-coded.

```
    1 2 3   4 5 6   7 8 9 
  +-------+-------+-------+
1 | 5 3 4 | 6 7 8 | 9 1 2 | 
2 | 6 7 2 | 1 9 5 | 3 4 8 | 
3 | 1 9 8 | 3 4 2 | 5 6 7 | 
  +-------+-------+-------+
4 | 8 5 9 | 7 6 1 | 4 2 3 | 
5 | 4 2 6 | 8 5 3 | 7 9 1 | 
6 | 7 1 3 | 9 2 4 | 8 5 6 | 
  +-------+-------+-------+
7 | 9 6 1 | 5 3 7 | 2 8 4 | 
8 | 2 8 7 | 4 1 9 | 6 3 5 | 
9 | 3 4 5 | 2 8 6 | 1 7 9 | 
  +-------+-------+-------+
  Given clue     Solved by algorithm

  [SUCCESS] Puzzle solved successfully.
  [INFO] Total placement attempts by the algorithm: 37652
```

---

## 🧩 How the Algorithm Works

1. Find the next empty cell (scanning left-to-right, top-to-bottom).
2. Try placing digits 1–9 in that cell.
3. For each digit, check it doesn't already appear in the same row, column, or 3×3 box (`isSafe`).
4. If safe, place it and recursively try to solve the rest of the grid.
5. If the recursive call fails (a later cell has no valid options), undo the placement (**backtrack**) and try the next digit.
6. If no digit works, backtrack further up the call stack. If every cell fills successfully, the puzzle is solved.

---

## 📁 Project Structure

```
CodeAlpha_SudokuSolver/
├── CodeAlpha_SudokuSolver.cpp   # Main source file
└── README.md                    # Project documentation
```

---

## 📌 About This Task

- **Internship:** C++ Programming — CodeAlpha
- **Task:** Sudoku Solver
- **Language:** C++
- **Concepts used:** recursion, backtracking, 2D arrays, constraint checking, cross-platform console styling and timing

---

## 👤 Author

**Ubaid**
Computer Science Undergraduate, UET Mardan
CodeAlpha C++ Programming Intern

GitHub: [github.com/ubaid32007](https://github.com/ubaid32007)

---

## 📄 License

This project is submitted as part of the CodeAlpha internship program and is free to use for learning purposes.
