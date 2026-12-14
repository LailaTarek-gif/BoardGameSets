#define NOMINMAX
#include <windows.h>        // must come before the game files
#include "SUS_Game.h"
#include "FourInARow.h"
#include "Misere_Game.h"
#include "Pyramid.h"

// ===== Things the window needs to remember =====
vector<HWND> g_controls;                // everything on the current screen
vector<HWND> g_cells;                   // the board buttons
HWND g_status;                          // text above the board
HFONT g_font;                           // big font for the marks

shared_ptr<Board<char>> g_board;        // current board (any game)
unique_ptr<GameEngine<char>> g_game;    // current game
int g_number = 0;                       // the game number in the menu

const char* GAME_NAMES[8] = {
    "SUS", "Four-in-a-row", "5x5 Tic-Tac-Toe", "Word Tic-Tac-Toe",
    "Misere Tic-Tac-Toe", "Diamond Tic-Tac-Toe", "4x4 Tic-Tac-Toe", "Pyramid Tic-Tac-Toe"
};

// Create a button or a text and remember it
HWND AddControl(HWND window, const char* type, const char* text, int x, int y, int w, int h, int id) {
    HWND control = CreateWindowA(type, text, WS_VISIBLE | WS_CHILD,
        x, y, w, h, window, (HMENU)(INT_PTR)id, nullptr, nullptr);
    g_controls.push_back(control);
    return control;
}

void ClearScreen() {
    for (HWND control : g_controls) DestroyWindow(control);
    g_controls.clear();
    g_cells.clear();
}

// ===== Screen 1: main menu (buttons 1 to 8) =====
void ShowMenu(HWND window) {
    ClearScreen();
    AddControl(window, "STATIC", "Choose a game:", 140, 30, 200, 25, 0);
    for (int i = 0; i < 8; ++i)
        AddControl(window, "BUTTON", GAME_NAMES[i], 140, 70 + i * 45, 200, 35, i + 1);
}

// Show the marks and whose turn it is
void UpdateScreen(HWND window) {
    int cols = g_board->get_columns();
    for (int i = 0; i < (int)g_cells.size(); ++i) {
        char text[2] = { g_board->get_cell(i / cols, i % cols), '\0' };
        SetWindowTextA(g_cells[i], text);
    }

    bool over = g_game->get_status() != GameStatus::IN_PROGRESS;
    string message = over ? g_game->get_status_message()
                          : "Turn: " + g_game->get_current_player().get_name();

    if (g_number == 1) {    // SUS also shows the score
        auto sus = static_pointer_cast<SUSBoard>(g_board);
        message += "     S: " + to_string(sus->get_score('S')) + "   U: " + to_string(sus->get_score('U'));
    }

    SetWindowTextA(g_status, message.c_str());
    if (over) MessageBoxA(window, message.c_str(), "Game Over", MB_OK);
}

// ===== Screen 2: the game =====
void StartGame(HWND window, bool vsAI) {
    ClearScreen();

    // 1. Create the board
    if (g_number == 1) g_board = make_shared<SUSBoard>();
    else if (g_number == 2) g_board = make_shared<FourBoard>();
    else if (g_number == 5) g_board = make_shared<MisereBoard>();
    else g_board = make_shared<PyramidBoard>();

    char first = (g_number == 1) ? 'S' : 'X';
    char second = (g_number == 1) ? 'U' : 'O';

    // 2. Create the players
    auto p1 = make_shared<Player<char>>(string("Player ") + first, first, PlayerType::HUMAN);
    shared_ptr<Player<char>> p2;
    if (!vsAI)
        p2 = make_shared<Player<char>>(string("Player ") + second, second, PlayerType::HUMAN);
    else if (g_number == 1)
        p2 = make_shared<SUSMinimaxPlayer>("Smart AI", second);
    else if (g_number == 2)
        p2 = make_shared<FourAIPlayer>("Smart AI", second);
    else if (g_number == 5)
        p2 = make_shared<MisereMinimaxPlayer>("Smart AI", second);
    else
        p2 = make_shared<PyramidAIPlayer>("Smart AI", second, first);

    // No console UI here, the window does that job
    g_game = make_unique<GameEngine<char>>(g_board, array<shared_ptr<Player<char>>, 2>{ p1, p2 });

    // 3. Draw the buttons (IDs: 20 = back, 21 = vs AI, 22 = two players, 100+ = cells)
    AddControl(window, "BUTTON", "Menu", 20, 15, 100, 30, 20);
    AddControl(window, "BUTTON", "New: vs AI", 130, 15, 140, 30, 21);
    AddControl(window, "BUTTON", "New: 2 Players", 280, 15, 140, 30, 22);
    g_status = AddControl(window, "STATIC", "", 20, 60, 440, 25, 0);

    int rows = g_board->get_rows(), cols = g_board->get_columns();
    for (int i = 0; i < rows * cols; ++i) {
        HWND cell = AddControl(window, "BUTTON", "", 20 + (i % cols) * 65, 95 + (i / cols) * 65, 60, 60, 100 + i);
        SendMessageA(cell, WM_SETFONT, (WPARAM)g_font, TRUE);

        // Pyramid: hide the squares that are outside the pyramid
        if (g_number == 8 && !PyramidBoard::is_pyramid_cell(i / cols, i % cols))
            ShowWindow(cell, SW_HIDE);
        g_cells.push_back(cell);
    }
    UpdateScreen(window);
}

void CellClicked(HWND window, int index) {
    if (g_game->get_status() != GameStatus::IN_PROGRESS) return;

    int row = index / g_board->get_columns();
    int col = index % g_board->get_columns();

    // Four-in-a-row: the mark falls to the lowest empty square
    if (g_number == 2) row = static_pointer_cast<FourBoard>(g_board)->lowest_row(col);

    char symbol = g_game->get_current_player().get_symbol();
    if (g_game->submit_move(Move<char>(row, col, symbol))) {   // false = not allowed
        g_game->step_ai();                                     // does nothing for humans
        UpdateScreen(window);
    }
}

// ===== Windows calls this function when something happens =====
LRESULT CALLBACK WindowProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_font = CreateFontA(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, "Segoe UI");
        ShowMenu(window);
        return 0;
    }

    if (msg == WM_COMMAND) {    // a button was clicked
        int id = LOWORD(wParam);

        if (id == 1 || id == 2 || id == 5 || id == 8) {
            g_number = id;
            StartGame(window, true);
        }
        else if (id >= 1 && id <= 8) {
            MessageBoxA(window, "This game is not added yet.", "Board Games", MB_OK);
        }
        else if (id == 20) ShowMenu(window);
        else if (id == 21) StartGame(window, true);
        else if (id == 22) StartGame(window, false);
        else if (id >= 100) CellClicked(window, id - 100);
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(window, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = "GamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassA(&wc);

    HWND window = CreateWindowA("GamesWindow", "Board Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 505, 535,
        nullptr, nullptr, instance, nullptr);
    ShowWindow(window, show);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
