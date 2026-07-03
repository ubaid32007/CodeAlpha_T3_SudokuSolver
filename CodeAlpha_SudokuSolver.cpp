/*
    CodeAlpha C++ Internship - Task 3
    Sudoku Solver

    Design goals:
    - Attractive, colorful console UI consistent with the other
      CodeAlpha tasks (colored banner, boxed grid, color-coded output).
    - Classic backtracking algorithm:
        * Grid represented as a 9x9 2D array (0 = empty cell).
        * Row / column / 3x3 subgrid constraint checking.
        * Recursive backtracking to try numbers 1-9 in each empty cell.
    - Built-in sample puzzles (Easy / Medium / Hard) plus the option
      to enter a custom puzzle.
    - Validates the starting puzzle (no duplicate clues) before solving,
      so it never tries to "solve" a broken puzzle.
    - A step-by-step reveal animation once the puzzle is solved, so the
      solution appears to fill in on screen (nice for a demo video),
      with an option to skip straight to the final grid.
    - Given clues and solver-filled digits are shown in different
      colors so the result is easy to read at a glance.
    - Written in plain C++98-compatible style (no initializer lists,
      range-based for, auto, or to_string) so it compiles cleanly on
      any compiler/IDE, old or new.
*/

#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <cstdio>

#if defined(_WIN32)
    #include <windows.h>
    static void sleepMs(int ms) { Sleep(ms); }
#else
    #include <unistd.h>
    static void sleepMs(int ms) { usleep(ms * 1000); }
#endif

using namespace std;

const int GRID_SIZE = 9;

// ---------------------------------------------------------------------
// Colors (ANSI escape codes)
// ---------------------------------------------------------------------
const string RESET   = "\033[0m";
const string BOLD    = "\033[1m";
const string CYAN    = "\033[36m";
const string GREEN   = "\033[32m";
const string RED     = "\033[31m";
const string YELLOW  = "\033[33m";
const string MAGENTA = "\033[35m";
const string BLUE    = "\033[34m";
const string WHITE   = "\033[37m";

#if defined(_WIN32)
#include <io.h>
#define ISATTY _isatty
#define FILENO _fileno
#else
#define ISATTY isatty
#define FILENO fileno
#endif

void enableAnsiSupport() {
#if defined(_WIN32)
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD mode = 0;
    if (!GetConsoleMode(hOut, &mode)) return;
    mode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    SetConsoleMode(hOut, mode);
#endif
}

// ---------------------------------------------------------------------
// UI helpers
// ---------------------------------------------------------------------
void printLine(char ch, int count) {
    for (int i = 0; i < count; ++i) cout << ch;
    cout << "\n";
}

void printBanner() {
    cout << CYAN << BOLD;
    printLine('=', 45);
    cout << "||         SUDOKU SOLVER (C++)          ||\n";
    cout << "||        Backtracking Algorithm         ||\n";
    printLine('=', 45);
    cout << RESET;
}

void printSuccess(const string &msg) {
    cout << GREEN << BOLD << "  [SUCCESS] " << RESET << GREEN << msg << RESET << "\n";
}

void printError(const string &msg) {
    cout << RED << BOLD << "  [ERROR] " << RESET << RED << msg << RESET << "\n";
}

void printInfo(const string &msg) {
    cout << CYAN << "  [INFO] " << RESET << msg << "\n";
}

void pauseScreen() {
    if (!ISATTY(FILENO(stdin))) return; // skip on piped/non-interactive input
    cout << MAGENTA << "\n  Press Enter to continue..." << RESET;
    cin.ignore(10000, '\n');
    cin.get();
}

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

// ---------------------------------------------------------------------
// Grid printing
// original[][] is used to tell given clues (bold cyan) apart from
// solver-filled digits (green), for a clearer visual result.
// ---------------------------------------------------------------------
void printGrid(int grid[GRID_SIZE][GRID_SIZE], int original[GRID_SIZE][GRID_SIZE]) {
    cout << "\n    ";
    for (int c = 0; c < GRID_SIZE; ++c) {
        cout << c + 1 << " ";
        if ((c + 1) % 3 == 0 && c != GRID_SIZE - 1) cout << "  ";
    }
    cout << "\n";

    cout << "  " << YELLOW << "+-------+-------+-------+" << RESET << "\n";
    for (int r = 0; r < GRID_SIZE; ++r) {
        cout << YELLOW << (r + 1) << " " << "| " << RESET;
        for (int c = 0; c < GRID_SIZE; ++c) {
            int val = grid[r][c];
            if (val == 0) {
                cout << WHITE << ". " << RESET;
            } else if (original[r][c] != 0) {
                // given clue
                cout << BOLD << CYAN << val << " " << RESET;
            } else {
                // filled in by the solver
                cout << GREEN << val << " " << RESET;
            }
            if ((c + 1) % 3 == 0) cout << YELLOW << "| " << RESET;
        }
        cout << "\n";
        if ((r + 1) % 3 == 0) {
            cout << "  " << YELLOW << "+-------+-------+-------+" << RESET << "\n";
        }
    }
    cout << "  " << BOLD << CYAN << "Given clue" << RESET
         << "     " << GREEN << "Solved by algorithm" << RESET << "\n";
}

// ---------------------------------------------------------------------
// Backtracking solver
// ---------------------------------------------------------------------
bool isSafe(int grid[GRID_SIZE][GRID_SIZE], int row, int col, int num) {
    // Row and column check
    for (int i = 0; i < GRID_SIZE; ++i) {
        if (grid[row][i] == num) return false;
        if (grid[i][col] == num) return false;
    }
    // 3x3 subgrid check
    int boxRowStart = (row / 3) * 3;
    int boxColStart = (col / 3) * 3;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[boxRowStart + r][boxColStart + c] == num) return false;
        }
    }
    return true;
}

bool findEmptyCell(int grid[GRID_SIZE][GRID_SIZE], int &row, int &col) {
    for (row = 0; row < GRID_SIZE; ++row) {
        for (col = 0; col < GRID_SIZE; ++col) {
            if (grid[row][col] == 0) return true;
        }
    }
    return false;
}

long g_attempts = 0; // stat: how many placements the solver tried

bool solveSudoku(int grid[GRID_SIZE][GRID_SIZE]) {
    int row, col;
    if (!findEmptyCell(grid, row, col)) {
        return true; // no empty cells left - solved
    }

    for (int num = 1; num <= 9; ++num) {
        g_attempts++;
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid)) {
                return true;
            }
            grid[row][col] = 0; // backtrack
        }
    }
    return false; // triggers backtracking in the caller
}

// ---------------------------------------------------------------------
// Validate that the starting puzzle has no duplicate clues in any
// row, column, or 3x3 box before attempting to solve it.
// ---------------------------------------------------------------------
bool validatePuzzle(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            int val = grid[r][c];
            if (val == 0) continue;
            grid[r][c] = 0; // temporarily clear so isSafe checks against the rest
            bool safe = isSafe(grid, r, c, val);
            grid[r][c] = val; // restore
            if (!safe) return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------
// Copy helper (no std::copy dependency issues, just explicit loops)
// ---------------------------------------------------------------------
void copyGrid(int src[GRID_SIZE][GRID_SIZE], int dst[GRID_SIZE][GRID_SIZE]) {
    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            dst[r][c] = src[r][c];
        }
    }
}

// ---------------------------------------------------------------------
// Reveal animation: shows the solved grid filling in cell by cell,
// only for cells that were originally empty.
// ---------------------------------------------------------------------
void animateReveal(int solved[GRID_SIZE][GRID_SIZE], int original[GRID_SIZE][GRID_SIZE]) {
    int display[GRID_SIZE][GRID_SIZE];
    copyGrid(original, display);

    for (int r = 0; r < GRID_SIZE; ++r) {
        for (int c = 0; c < GRID_SIZE; ++c) {
            if (original[r][c] == 0) {
                display[r][c] = solved[r][c];
                clearScreen();
                printBanner();
                cout << "\n" << YELLOW << "  Solving..." << RESET << "\n";
                printGrid(display, original);
                sleepMs(25);
            }
        }
    }
}

// ---------------------------------------------------------------------
// Sample puzzles
// ---------------------------------------------------------------------
void loadEasyPuzzle(int grid[GRID_SIZE][GRID_SIZE]) {
    int puzzle[GRID_SIZE][GRID_SIZE] = {
        {5, 3, 0,  0, 7, 0,  0, 0, 0},
        {6, 0, 0,  1, 9, 5,  0, 0, 0},
        {0, 9, 8,  0, 0, 0,  0, 6, 0},

        {8, 0, 0,  0, 6, 0,  0, 0, 3},
        {4, 0, 0,  8, 0, 3,  0, 0, 1},
        {7, 0, 0,  0, 2, 0,  0, 0, 6},

        {0, 6, 0,  0, 0, 0,  2, 8, 0},
        {0, 0, 0,  4, 1, 9,  0, 0, 5},
        {0, 0, 0,  0, 8, 0,  0, 7, 9}
    };
    copyGrid(puzzle, grid);
}

void loadMediumPuzzle(int grid[GRID_SIZE][GRID_SIZE]) {
    int puzzle[GRID_SIZE][GRID_SIZE] = {
        {0, 0, 0,  2, 6, 0,  7, 0, 1},
        {6, 8, 0,  0, 7, 0,  0, 9, 0},
        {1, 9, 0,  0, 0, 4,  5, 0, 0},

        {8, 2, 0,  1, 0, 0,  0, 4, 0},
        {0, 0, 4,  6, 0, 2,  9, 0, 0},
        {0, 5, 0,  0, 0, 3,  0, 2, 8},

        {0, 0, 9,  3, 0, 0,  0, 7, 4},
        {0, 4, 0,  0, 5, 0,  0, 3, 6},
        {7, 0, 3,  0, 1, 8,  0, 0, 0}
    };
    copyGrid(puzzle, grid);
}

void loadHardPuzzle(int grid[GRID_SIZE][GRID_SIZE]) {
    int puzzle[GRID_SIZE][GRID_SIZE] = {
        {0, 0, 0,  0, 0, 0,  0, 1, 2},
        {0, 0, 0,  0, 0, 0,  0, 0, 3},
        {0, 0, 2,  3, 0, 0,  4, 0, 0},

        {0, 0, 1,  8, 0, 0,  0, 0, 5},
        {0, 6, 0,  0, 7, 0,  8, 0, 0},
        {0, 0, 0,  0, 0, 9,  0, 0, 0},

        {0, 0, 8,  5, 0, 0,  0, 0, 0},
        {9, 0, 0,  0, 4, 0,  5, 0, 0},
        {4, 7, 0,  0, 0, 6,  0, 0, 0}
    };
    copyGrid(puzzle, grid);
}

// ---------------------------------------------------------------------
// Custom puzzle input
// ---------------------------------------------------------------------
bool readCustomPuzzle(int grid[GRID_SIZE][GRID_SIZE]) {
    cout << "\n" << YELLOW << BOLD << "  --- ENTER YOUR PUZZLE ---" << RESET << "\n";
    printInfo("Enter each row as 9 digits (0 for empty cells), separated by spaces.");
    printInfo("Example row: 5 3 0 0 7 0 0 0 0");

    for (int r = 0; r < GRID_SIZE; ++r) {
        cout << "  Row " << (r + 1) << ": ";
        for (int c = 0; c < GRID_SIZE; ++c) {
            int val;
            if (!(cin >> val) || val < 0 || val > 9) {
                printError("Invalid input. Each cell must be a digit from 0-9.");
                cin.clear();
                cin.ignore(10000, '\n');
                return false;
            }
            grid[r][c] = val;
        }
    }
    return true;
}

// ---------------------------------------------------------------------
// Runs the full solve workflow for a given starting grid.
// ---------------------------------------------------------------------
void runSolver(int grid[GRID_SIZE][GRID_SIZE]) {
    int original[GRID_SIZE][GRID_SIZE];
    copyGrid(grid, original);

    cout << "\n" << YELLOW << "  Starting puzzle:" << RESET << "\n";
    printGrid(grid, original);

    if (!validatePuzzle(grid)) {
        printError("This puzzle has conflicting clues (a repeated number in a row, column, or box). Cannot solve.");
        return;
    }

    char watch = 'n';
    cout << "\n  Watch the solving animation? (y/n): ";
    cin >> watch;

    g_attempts = 0;
    int solved[GRID_SIZE][GRID_SIZE];
    copyGrid(grid, solved);
    bool success = solveSudoku(solved);

    if (!success) {
        printError("No solution exists for this puzzle.");
        return;
    }

    if (tolower(static_cast<unsigned char>(watch)) == 'y') {
        animateReveal(solved, original);
    }

    clearScreen();
    printBanner();
    cout << "\n" << GREEN << BOLD << "  Solved!" << RESET << "\n";
    printGrid(solved, original);
    printSuccess("Puzzle solved successfully.");
    ostringstream attemptsStream;
    attemptsStream << g_attempts;
    printInfo("Total placement attempts by the algorithm: " + attemptsStream.str());
}

// ---------------------------------------------------------------------
// Main menu
// ---------------------------------------------------------------------
int main() {
    enableAnsiSupport();

    bool running = true;
    while (running) {
        clearScreen();
        printBanner();

        cout << "\n" << YELLOW << BOLD << "  MAIN MENU" << RESET << "\n";
        printLine('-', 45);
        cout << "  " << GREEN   << "[1]" << RESET << " Solve Easy sample puzzle\n";
        cout << "  " << BLUE    << "[2]" << RESET << " Solve Medium sample puzzle\n";
        cout << "  " << MAGENTA << "[3]" << RESET << " Solve Hard sample puzzle\n";
        cout << "  " << CYAN    << "[4]" << RESET << " Enter your own puzzle\n";
        cout << "  " << RED     << "[5]" << RESET << " Exit\n";
        printLine('-', 45);
        cout << "  Select an option: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            printError("Please enter a valid number (1-5).");
            pauseScreen();
            continue;
        }

        int grid[GRID_SIZE][GRID_SIZE];

        switch (choice) {
            case 1:
                loadEasyPuzzle(grid);
                runSolver(grid);
                pauseScreen();
                break;
            case 2:
                loadMediumPuzzle(grid);
                runSolver(grid);
                pauseScreen();
                break;
            case 3:
                loadHardPuzzle(grid);
                runSolver(grid);
                pauseScreen();
                break;
            case 4:
                if (readCustomPuzzle(grid)) {
                    runSolver(grid);
                }
                pauseScreen();
                break;
            case 5:
                cout << "\n" << CYAN << "  Thanks for using the Sudoku Solver. Goodbye!" << RESET << "\n\n";
                running = false;
                break;
            default:
                printError("Invalid option. Please choose 1-5.");
                pauseScreen();
                break;
        }
    }

    return 0;
}
