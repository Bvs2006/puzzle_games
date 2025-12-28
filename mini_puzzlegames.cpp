#include <bits/stdc++.h>
using namespace std;

/* =========================================================
   Common helpers
   ========================================================= */

int getIntInRange(int lo, int hi) {
    int x;
    while (true) {
        cin >> x;
        if (!cin.fail() && x >= lo && x <= hi) return x;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter " << lo << "-" << hi << ": ";
    }
}

/* =========================================================
   Tic-Tac-Toe (2 players, 3x3)
   ========================================================= */

void drawTicTacToe(const vector<vector<char>>& b) {
    cout << "-------------\n";
    for (int i = 0; i < 3; ++i) {
        cout << "| ";
        for (int j = 0; j < 3; ++j) {
            cout << b[i][j] << " | ";
        }
        cout << "\n-------------\n";
    }
}

bool tttWin(const vector<vector<char>>& b, char s) {
    for (int i = 0; i < 3; ++i)
        if (b[i][0] == s && b[i][1] == s && b[i][2] == s) return true;
    for (int j = 0; j < 3; ++j)
        if (b[0][j] == s && b[1][j] == s && b[2][j] == s) return true;
    if (b[0][0] == s && b[1][1] == s && b[2][2] == s) return true;
    if (b[0][2] == s && b[1][1] == s && b[2][0] == s) return true;
    return false;
}

void gameTicTacToe() {
    vector<vector<char>> b(3, vector<char>(3, ' '));
    char cur = 'X';
    int moves = 0;
    cout << "=== Tic-Tac-Toe ===\n";
    while (true) {
        drawTicTacToe(b);
        cout << "Player " << cur << " enter row (1-3) and col (1-3): ";
        int r, c;
        r = getIntInRange(1, 3);
        c = getIntInRange(1, 3);
        r--; c--;
        if (b[r][c] != ' ') {
            cout << "Cell occupied. Try again.\n";
            continue;
        }
        b[r][c] = cur;
        moves++;
        if (tttWin(b, cur)) {
            drawTicTacToe(b);
            cout << "Player " << cur << " wins!\n";
            break;
        }
        if (moves == 9) {
            drawTicTacToe(b);
            cout << "Draw!\n";
            break;
        }
        cur = (cur == 'X' ? 'O' : 'X');
    }
}

/* =========================================================
   Minesweeper (simple, fixed size)
   ========================================================= */

struct Cell {
    bool mine = false;
    bool revealed = false;
    int adj = 0;
};

int dr8[8] = {-1,-1,-1,0,0,1,1,1};
int dc8[8] = {-1,0,1,-1,1,-1,0,1};

void calcAdj(vector<vector<Cell>>& g, int R, int C) {
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (g[r][c].mine) continue;
            int cnt = 0;
            for (int k = 0; k < 8; ++k) {
                int nr = r + dr8[k], nc = c + dc8[k];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc].mine)
                    cnt++;
            }
            g[r][c].adj = cnt;
        }
    }
}

void revealZero(vector<vector<Cell>>& g, int R, int C, int r, int c) {
    if (r < 0 || r >= R || c < 0 || c >= C) return;
    if (g[r][c].revealed || g[r][c].mine) return;
    g[r][c].revealed = true;
    if (g[r][c].adj != 0) return;
    for (int k = 0; k < 8; ++k)
        revealZero(g, R, C, r + dr8[k], c + dc8[k]);
}

void drawMines(const vector<vector<Cell>>& g, int R, int C, bool showAll = false) {
    cout << "   ";
    for (int c = 0; c < C; ++c) cout << c << " ";
    cout << "\n";
    for (int r = 0; r < R; ++r) {
        cout << r << "  ";
        for (int c = 0; c < C; ++c) {
            if (showAll) {
                if (g[r][c].mine) cout << "* ";
                else cout << g[r][c].adj << " ";
            } else if (!g[r][c].revealed) {
                cout << "# ";
            } else if (g[r][c].mine) {
                cout << "* ";
            } else {
                cout << g[r][c].adj << " ";
            }
        }
        cout << "\n";
    }
}

void gameMinesweeper() {
    cout << "=== Minesweeper (5x5, 5 mines) ===\n";
    int R = 5, C = 5, M = 5;
    vector<vector<Cell>> g(R, vector<Cell>(C));
    srand((unsigned)time(nullptr));
    int placed = 0;
    while (placed < M) {
        int r = rand() % R;
        int c = rand() % C;
        if (!g[r][c].mine) {
            g[r][c].mine = true;
            placed++;
        }
    }
    calcAdj(g, R, C);
    int toReveal = R * C - M;
    while (true) {
        drawMines(g, R, C);
        cout << "Enter row and col to reveal: ";
        int r, c;
        r = getIntInRange(0, R - 1);
        c = getIntInRange(0, C - 1);
        if (g[r][c].revealed) {
            cout << "Already revealed.\n";
            continue;
        }
        if (g[r][c].mine) {
            cout << "BOOM! You hit a mine.\n";
            drawMines(g, R, C, true);
            break;
        }
        if (g[r][c].adj == 0) revealZero(g, R, C, r, c);
        else g[r][c].revealed = true;

        int cnt = 0;
        for (int i = 0; i < R; ++i)
            for (int j = 0; j < C; ++j)
                if (!g[i][j].mine && g[i][j].revealed) cnt++;
        if (cnt == toReveal) {
            cout << "You cleared all safe cells. You win!\n";
            drawMines(g, R, C, true);
            break;
        }
    }
}

/* =========================================================
   Sliding Puzzle (3x3, numbers 1..8 and 0 as blank)
   ========================================================= */

void drawSliding(const vector<vector<int>>& b) {
    cout << "Use W/A/S/D to move blank (0). Type Q to quit this game.\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (b[i][j] == 0) cout << "  . ";
            else cout << setw(2) << b[i][j] << " ";
        }
        cout << "\n";
    }
}

bool isSolvedSliding(const vector<vector<int>>& b) {
    int want = 1;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            if (i == 2 && j == 2) return b[i][j] == 0;
            if (b[i][j] != want) return false;
            want++;
        }
    return true;
}

void gameSlidingPuzzle() {
    cout << "=== Sliding Puzzle (3x3) ===\n";
    vector<int> arr = {1,2,3,4,5,6,7,8,0};
    srand((unsigned)time(nullptr));
    random_shuffle(arr.begin(), arr.end());
    vector<vector<int>> b(3, vector<int>(3));
    int idx = 0, br = 0, bc = 0;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) {
            b[i][j] = arr[idx++];
            if (b[i][j] == 0) { br = i; bc = j; }
        }
    while (true) {
        drawSliding(b);
        if (isSolvedSliding(b)) {
            cout << "Puzzle solved!\n";
            break;
        }
        cout << "Move: ";
        char ch;
        cin >> ch;
        ch = tolower(ch);
        if (ch == 'q') break;
        int nr = br, nc = bc;
        if (ch == 'w') nr++;
        else if (ch == 's') nr--;
        else if (ch == 'a') nc++;
        else if (ch == 'd') nc--;
        else {
            cout << "Use only W/A/S/D/Q.\n";
            continue;
        }
        if (nr < 0 || nr >= 3 || nc < 0 || nc >= 3) {
            cout << "Cannot move outside.\n";
            continue;
        }
        swap(b[br][bc], b[nr][nc]);
        br = nr; bc = nc;
    }
}

/* =========================================================
   Match-3 (very small Bejeweled-like, 6x6, ASCII)
   ========================================================= */

const int MR = 6, MC = 6;
const string COLORS = "ABCDEF";

void drawMatch3(const vector<vector<char>>& g, int score) {
    cout << "=== Match-3 (swap adjacent cells) ===\n";
    cout << "Score: " << score << "\n";
    cout << "   ";
    for (int c = 0; c < MC; ++c) cout << c << " ";
    cout << "\n";
    for (int r = 0; r < MR; ++r) {
        cout << r << "  ";
        for (int c = 0; c < MC; ++c) {
            cout << g[r][c] << " ";
        }
        cout << "\n";
    }
    cout << "Enter r1 c1 r2 c2 to swap, or -1 to quit.\n";
}

bool insideMatch3(int r, int c) {
    return r >= 0 && r < MR && c >= 0 && c < MC;
}

void randomFill(vector<vector<char>>& g) {
    for (int r = 0; r < MR; ++r)
        for (int c = 0; c < MC; ++c)
            g[r][c] = COLORS[rand() % COLORS.size()];
}

int findMatches(vector<vector<char>>& g, vector<vector<bool>>& rem) {
    int removed = 0;
    for (int r = 0; r < MR; ++r)
        for (int c = 0; c < MC; ++c)
            rem[r][c] = false;

    // horizontal
    for (int r = 0; r < MR; ++r) {
        int c = 0;
        while (c < MC) {
            int j = c + 1;
            while (j < MC && g[r][j] == g[r][c]) j++;
            int len = j - c;
            if (g[r][c] != ' ' && len >= 3) {
                for (int k = c; k < j; ++k) {
                    rem[r][k] = true;
                }
            }
            c = j;
        }
    }
    // vertical
    for (int c = 0; c < MC; ++c) {
        int r = 0;
        while (r < MR) {
            int i = r + 1;
            while (i < MR && g[i][c] == g[r][c]) i++;
            int len = i - r;
            if (g[r][c] != ' ' && len >= 3) {
                for (int k = r; k < i; ++k) {
                    rem[k][c] = true;
                }
            }
            r = i;
        }
    }

    for (int r = 0; r < MR; ++r)
        for (int c = 0; c < MC; ++c)
            if (rem[r][c]) {
                g[r][c] = ' ';
                removed++;
            }
    return removed;
}

void applyGravity(vector<vector<char>>& g) {
    for (int c = 0; c < MC; ++c) {
        int write = MR - 1;
        for (int r = MR - 1; r >= 0; --r) {
            if (g[r][c] != ' ') {
                g[write][c] = g[r][c];
                write--;
            }
        }
        for (int r = write; r >= 0; --r) {
            g[r][c] = COLORS[rand() % COLORS.size()];
        }
    }
}

void resolveBoard(vector<vector<char>>& g, int& score) {
    vector<vector<bool>> rem(MR, vector<bool>(MC, false));
    while (true) {
        int removed = findMatches(g, rem);
        if (removed == 0) break;
        score += removed;
        applyGravity(g);
    }
}

void gameMatch3() {
    cout << "=== Match-3 ===\n";
    vector<vector<char>> g(MR, vector<char>(MC));
    srand((unsigned)time(nullptr));
    randomFill(g);
    int score = 0;
    resolveBoard(g, score);
    while (true) {
        drawMatch3(g, score);
        cout << "Input: ";
        int r1; cin >> r1;
        if (r1 == -1 || cin.fail()) break;
        int c1, r2, c2;
        cin >> c1 >> r2 >> c2;
        if (!insideMatch3(r1, c1) || !insideMatch3(r2, c2)) {
            cout << "Out of range.\n";
            continue;
        }
        if (abs(r1 - r2) + abs(c1 - c2) != 1) {
            cout << "Cells must be adjacent.\n";
            continue;
        }
        swap(g[r1][c1], g[r2][c2]);
        vector<vector<bool>> rem(MR, vector<bool>(MC, false));
        int removed = findMatches(g, rem);
        if (removed == 0) {
            cout << "No match from this swap. Reverting.\n";
            swap(g[r1][c1], g[r2][c2]);
        } else {
            score += removed;
            applyGravity(g);
            resolveBoard(g, score);
        }
    }
}

/* =========================================================
   Main menu
   ========================================================= */

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        cout << "\n===== Mini Game Hub =====\n";
        cout << "1. Tic-Tac-Toe\n";
        cout << "2. Minesweeper\n";
        cout << "3. Sliding Puzzle\n";
        cout << "4. Match-3 (Bejeweled-like)\n";
        cout << "5. Exit\n";
        cout << "Choose option: ";
        int ch = getIntInRange(1, 5);

        if (ch == 1) gameTicTacToe();
        else if (ch == 2) gameMinesweeper();
        else if (ch == 3) gameSlidingPuzzle();
        else if (ch == 4) gameMatch3();
        else if (ch == 5) {
            cout << "Goodbye!\n";
            break;
        }
    }
    return 0;
}
