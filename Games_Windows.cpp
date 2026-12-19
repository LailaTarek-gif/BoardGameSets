// Games_Windows.cpp
// One simple Windows (Win32) window for all the games.
// Black side bar = list of games, white area = the game, black marks.
// The framework and the game files are used exactly as they are.

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS_Game.h"
#include "FourInARow.h"
#include "Pyramid.h"
#include "Misere_Game.h"
#include "Numerical_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"

// ==================== Settings ====================

const int SIDEBAR_W = 200;                 // black side bar
const int WIN_W = 860;                     // client area size
const int WIN_H = 600;

enum GameType {
    GT_XO, GT_SUS, GT_FOUR, GT_PYRAMID,
    GT_MISERE, GT_NUMERICAL, GT_INFINITY, GT_MEMORY,
    GT_COUNT
};

const char* const GAME_NAMES[GT_COUNT] = {
    "X-O", "SUS", "Four in a Row", "Pyramid",
    "Misere", "Numerical", "Infinity", "Memory"
};

// Control IDs
const int ID_MODE_HUMAN = 1;               // "2 Players"
const int ID_MODE_COMPUTER = 2;            // "vs Computer"
const int ID_GAME_FIRST = 10;              // side bar buttons: 10 .. 17
const int ID_NUM_FIRST = 50;               // number buttons (Numerical): 50 .. 58
const int ID_CELL_FIRST = 100;             // board cells: 100 + row * 7 + col

const int GRID_ROWS = 6;                   // the biggest board (Four in a Row)
const int GRID_COLS = 7;

// ==================== Global state ====================

HWND g_cells[GRID_ROWS][GRID_COLS];
HWND g_numButtons[9];
HWND g_status;
HFONT g_bigFont;                           // marks on the board
HFONT g_midFont;                           // buttons and text
HBRUSH g_whiteBrush;
HBRUSH g_blackBrush;

GameType g_type = GT_XO;
bool g_vsComputer = false;
int g_selectedNumber = 0;                  // Numerical: the number the player picked

// Every game uses char symbols except Numerical, which uses int
std::unique_ptr<bgf::GameEngine<char>> g_char;
std::unique_ptr<bgf::GameEngine<int>> g_int;

// ==================== Helpers ====================

// Rows and columns of the board of each game
void AppBoardSize(GameType type, int& rows, int& cols) {
    rows = 3;
    cols = 3;
    if (type == GT_FOUR) { rows = 6; cols = 7; }
    if (type == GT_PYRAMID) { rows = 3; cols = 5; }
}

bool AppGameIsOver() {
    if (g_int) return g_int->get_status() != bgf::GameStatus::IN_PROGRESS;
    if (g_char) return g_char->get_status() != bgf::GameStatus::IN_PROGRESS;
    return true;
}

std::string AppCurrentName() {
    if (g_int) return g_int->get_current_player().get_name();
    if (g_char) return g_char->get_current_player().get_name();
    return "";
}

// Place and show only the cells (and number buttons) that the current game needs
void AppLayoutBoard(HWND hwnd) {
    int rows, cols;
    AppBoardSize(g_type, rows, cols);

    int size = (rows > 3) ? 70 : 100;
    int pitch = size + 4;
    int x0 = SIDEBAR_W + (WIN_W - SIDEBAR_W - cols * pitch) / 2;
    int y0 = 110;

    for (int r = 0; r < GRID_ROWS; ++r) {
        for (int c = 0; c < GRID_COLS; ++c) {
            bool show = (r < rows && c < cols);
            if (show && g_type == GT_PYRAMID)
                show = bgf::PyramidBoard::is_pyramid_cell(r, c);   // pyramid shape

            if (show)
                MoveWindow(g_cells[r][c], x0 + c * pitch, y0 + r * pitch, size, size, TRUE);
            ShowWindow(g_cells[r][c], show ? SW_SHOW : SW_HIDE);
        }
    }

    // Number buttons only appear in Numerical
    int nx = SIDEBAR_W + (WIN_W - SIDEBAR_W - 9 * 60) / 2;
    int ny = y0 + rows * pitch + 20;
    for (int i = 0; i < 9; ++i) {
        if (g_type == GT_NUMERICAL)
            MoveWindow(g_numButtons[i], nx + i * 60, ny, 56, 50, TRUE);
        ShowWindow(g_numButtons[i], g_type == GT_NUMERICAL ? SW_SHOW : SW_HIDE);
    }

    InvalidateRect(hwnd, nullptr, TRUE);
}

// Copy the board from the framework to the buttons and update the text
void AppUpdateScreen() {
    int rows, cols;
    AppBoardSize(g_type, rows, cols);
    bool over = AppGameIsOver();

    std::vector<int> used;   // Numerical: numbers already on the board

    if (g_int) {
        auto matrix = g_int->get_board().get_display_matrix();
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                int v = matrix[r][c];
                SetWindowTextA(g_cells[r][c], v == 0 ? "" : std::to_string(v).c_str());
                if (v != 0) used.push_back(v);
            }
        }
    }
    else if (g_char) {
        auto matrix = g_char->get_board().get_display_matrix();
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                char text[2] = { matrix[r][c], '\0' };
                if (text[0] == ' ') text[0] = '\0';
                SetWindowTextA(g_cells[r][c], text);
            }
        }
    }

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            EnableWindow(g_cells[r][c], !over);

    // Numerical: a player can only pick his own unused numbers
    if (g_type == GT_NUMERICAL && g_int) {
        bool odd = (g_int->get_current_player().get_symbol() == 1);
        for (int i = 0; i < 9; ++i) {
            int number = i + 1;
            bool taken = false;
            for (int u : used) if (u == number) taken = true;
            bool mine = ((number % 2 == 1) == odd);
            EnableWindow(g_numButtons[i], !over && !taken && mine);
            InvalidateRect(g_numButtons[i], nullptr, TRUE);
        }
    }

    std::string text;
    if (over) {
        text = (g_int ? g_int->get_status_message()
                      : (g_char ? g_char->get_status_message() : ""));
    }
    else {
        text = "Turn: " + AppCurrentName();
        if (g_type == GT_NUMERICAL) text += "  (pick a number, then a cell)";
    }
    SetWindowTextA(g_status, text.c_str());
}

// Shows a short message without changing the turn
void AppShowInvalid() {
    std::string text = "Invalid move.  Turn: " + AppCurrentName();
    SetWindowTextA(g_status, text.c_str());
}

// ==================== Starting a game ====================

void AppBeginChar(std::shared_ptr<bgf::Board<char>> board,
                  std::shared_ptr<bgf::Player<char>> p1,
                  std::shared_ptr<bgf::Player<char>> p2) {
    // nullptr for the UI because the window handles the screen
    g_char = std::make_unique<bgf::GameEngine<char>>(
        board, std::array<std::shared_ptr<bgf::Player<char>>, 2>{ p1, p2 }, nullptr);
}

void AppStartGame(HWND hwnd, GameType type, bool vsComputer) {
    g_char.reset();
    g_int.reset();
    g_type = type;
    g_vsComputer = vsComputer;
    g_selectedNumber = 0;

    auto human = [](const std::string& name, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    // Second player: the computer or a second human
    auto second = [&](std::shared_ptr<bgf::Player<char>> computer,
                      const std::string& name, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        return vsComputer ? computer : human(name, symbol);
    };

    switch (type) {
    case GT_XO:
        AppBeginChar(std::make_shared<XOBoard>(), human("Player X", 'X'),
            second(std::make_shared<XOMinimaxPlayer>("Computer", 'O'), "Player O", 'O'));
        break;
    case GT_SUS:
        AppBeginChar(std::make_shared<SUSBoard>(), human("Player S", 'S'),
            second(std::make_shared<SUSMinimaxPlayer>("Computer", 'U'), "Player U", 'U'));
        break;
    case GT_FOUR:
        AppBeginChar(std::make_shared<FourBoard>(), human("Player X", 'X'),
            second(std::make_shared<FourAIPlayer>("Computer", 'O'), "Player O", 'O'));
        break;
    case GT_PYRAMID:
        AppBeginChar(std::make_shared<bgf::PyramidBoard>(), human("Player X", 'X'),
            second(std::make_shared<bgf::PyramidAIPlayer>("Computer", 'O', 'X'), "Player O", 'O'));
        break;
    case GT_MISERE:
        AppBeginChar(std::make_shared<MisereBoard>(), human("Player X", 'X'),
            second(std::make_shared<MisereMinimaxPlayer>("Computer", 'O'), "Player O", 'O'));
        break;
    case GT_INFINITY:
        AppBeginChar(std::make_shared<InfinityBoard>(), human("Player X", 'X'),
            second(std::make_shared<bgf::RandomPlayer<char>>("Computer", 'O'), "Player O", 'O'));
        break;
    case GT_MEMORY:
        // Memory has no smart AI, so the computer plays randomly
        AppBeginChar(std::make_shared<bgf::MemoryTicTacToeBoard>(), human("Player X", 'X'),
            second(std::make_shared<bgf::RandomPlayer<char>>("Computer", 'O'), "Player O", 'O'));
        break;
    case GT_NUMERICAL: {
        // Symbol 1 = odd numbers, symbol 2 = even numbers
        auto p1 = std::make_shared<bgf::Player<int>>("Player 1 (odd)", 1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<int>> p2;
        if (vsComputer)
            p2 = std::make_shared<bgf::RandomPlayer<int>>("Computer (even)", 2);
        else
            p2 = std::make_shared<bgf::Player<int>>("Player 2 (even)", 2, bgf::PlayerType::HUMAN);

        g_int = std::make_unique<bgf::GameEngine<int>>(
            std::make_shared<NumericalBoard>(),
            std::array<std::shared_ptr<bgf::Player<int>>, 2>{ p1, p2 }, nullptr);
        break;
    }
    default:
        break;
    }

    AppLayoutBoard(hwnd);
    AppUpdateScreen();
    InvalidateRect(hwnd, nullptr, TRUE);
}

// ==================== Clicks ====================

void AppOnCellClick(int row, int col) {
    if (AppGameIsOver()) return;

    if (g_type == GT_NUMERICAL) {
        if (g_selectedNumber == 0) {
            SetWindowTextA(g_status, "Pick a number first.");
            return;
        }
        if (g_int->submit_move(bgf::Move<int>(row, col, g_selectedNumber))) {
            g_selectedNumber = 0;
            g_int->step_ai();      // the computer plays if it is its turn
            AppUpdateScreen();
        }
        else {
            AppShowInvalid();
        }
        return;
    }

    // Four in a Row: the player chooses a column, the board finds the row
    if (g_type == GT_FOUR) {
        auto* board = dynamic_cast<const FourBoard*>(&g_char->get_board());
        row = board ? board->lowest_row(col) : -1;
        if (row < 0) { AppShowInvalid(); return; }
    }

    char symbol = g_char->get_current_player().get_symbol();
    if (g_char->submit_move(bgf::Move<char>(row, col, symbol))) {
        g_char->step_ai();         // the computer plays if it is its turn
        AppUpdateScreen();
    }
    else {
        AppShowInvalid();
    }
}

// ==================== Drawing ====================

// Draws every button: side bar = black, game area = white with black text
void AppDrawButton(const DRAWITEMSTRUCT* d) {
    int id = (int)d->CtlID;
    bool sidebar = (id >= ID_GAME_FIRST && id < ID_GAME_FIRST + GT_COUNT);
    bool cell = (id >= ID_CELL_FIRST);
    bool number = (id >= ID_NUM_FIRST && id < ID_NUM_FIRST + 9);

    COLORREF bg = RGB(255, 255, 255);
    COLORREF fg = RGB(0, 0, 0);

    if (sidebar) {
        bool selected = (id - ID_GAME_FIRST == (int)g_type);
        bg = selected ? RGB(255, 255, 255) : RGB(0, 0, 0);
        fg = selected ? RGB(0, 0, 0) : RGB(255, 255, 255);
    }
    else {
        bool active = (id == ID_MODE_HUMAN && !g_vsComputer) ||
                      (id == ID_MODE_COMPUTER && g_vsComputer) ||
                      (number && id - ID_NUM_FIRST + 1 == g_selectedNumber);
        if (active) bg = RGB(215, 215, 215);
        if (number && (d->itemState & ODS_DISABLED)) fg = RGB(170, 170, 170);
    }

    RECT rc = d->rcItem;
    HBRUSH fill = CreateSolidBrush(bg);
    FillRect(d->hDC, &rc, fill);
    DeleteObject(fill);

    if (!sidebar) FrameRect(d->hDC, &rc, g_blackBrush);   // thin black border

    char text[64];
    GetWindowTextA(d->hwndItem, text, 64);
    SelectObject(d->hDC, cell ? g_bigFont : g_midFont);
    SetBkMode(d->hDC, TRANSPARENT);
    SetTextColor(d->hDC, fg);
    DrawTextA(d->hDC, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

// ==================== Window ====================

HWND AppMakeButton(HWND parent, const char* text, int x, int y, int w, int h, int id) {
    return CreateWindowA("BUTTON", text, WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, nullptr, nullptr);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_blackBrush = CreateSolidBrush(RGB(0, 0, 0));
        g_bigFont = CreateFontA(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        g_midFont = CreateFontA(20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        // Side bar: one button per game
        for (int i = 0; i < GT_COUNT; ++i)
            AppMakeButton(hwnd, GAME_NAMES[i], 20, 30 + i * 56, 160, 44, ID_GAME_FIRST + i);

        // Game area: status text and the two modes
        g_status = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTER,
            SIDEBAR_W + 20, 20, WIN_W - SIDEBAR_W - 40, 30, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_status, WM_SETFONT, (WPARAM)g_midFont, TRUE);

        int mx = SIDEBAR_W + (WIN_W - SIDEBAR_W - 290) / 2;
        AppMakeButton(hwnd, "2 Players", mx, 60, 140, 34, ID_MODE_HUMAN);
        AppMakeButton(hwnd, "vs Computer", mx + 150, 60, 140, 34, ID_MODE_COMPUTER);

        // Board cells (the biggest board is created once and reused by every game)
        for (int r = 0; r < GRID_ROWS; ++r)
            for (int c = 0; c < GRID_COLS; ++c)
                g_cells[r][c] = AppMakeButton(hwnd, "", 0, 0, 10, 10, ID_CELL_FIRST + r * GRID_COLS + c);

        // Number buttons for Numerical
        for (int i = 0; i < 9; ++i)
            g_numButtons[i] = AppMakeButton(hwnd, std::to_string(i + 1).c_str(), 0, 0, 10, 10, ID_NUM_FIRST + i);

        AppStartGame(hwnd, GT_XO, false);
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);

        if (id == ID_MODE_HUMAN) AppStartGame(hwnd, g_type, false);
        else if (id == ID_MODE_COMPUTER) AppStartGame(hwnd, g_type, true);
        else if (id >= ID_GAME_FIRST && id < ID_GAME_FIRST + GT_COUNT)
            AppStartGame(hwnd, (GameType)(id - ID_GAME_FIRST), g_vsComputer);
        else if (id >= ID_NUM_FIRST && id < ID_NUM_FIRST + 9) {
            g_selectedNumber = id - ID_NUM_FIRST + 1;
            for (int i = 0; i < 9; ++i) InvalidateRect(g_numButtons[i], nullptr, TRUE);
        }
        else if (id >= ID_CELL_FIRST)
            AppOnCellClick((id - ID_CELL_FIRST) / GRID_COLS, (id - ID_CELL_FIRST) % GRID_COLS);
        return 0;
    }

    case WM_DRAWITEM:
        AppDrawButton((const DRAWITEMSTRUCT*)lParam);
        return TRUE;

    case WM_CTLCOLORSTATIC:   // the status text: black on white
        SetTextColor((HDC)wParam, RGB(0, 0, 0));
        SetBkColor((HDC)wParam, RGB(255, 255, 255));
        return (LRESULT)g_whiteBrush;

    case WM_ERASEBKGND: {     // white game area, black side bar
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect((HDC)wParam, &rc, g_whiteBrush);
        RECT bar = { 0, 0, SIDEBAR_W, rc.bottom };
        FillRect((HDC)wParam, &bar, g_blackBrush);
        return 1;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "GamesWindow";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    RegisterClassA(&wc);

    // Make the drawing area exactly WIN_W x WIN_H (fixed size window)
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT size = { 0, 0, WIN_W, WIN_H };
    AdjustWindowRect(&size, style, FALSE);

    HWND hwnd = CreateWindowA("GamesWindow", "Board Games", style,
        CW_USEDEFAULT, CW_USEDEFAULT, size.right - size.left, size.bottom - size.top,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
