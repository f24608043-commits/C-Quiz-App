// gui/ResultWindow.cpp
#include <windows.h>
#include <commctrl.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include "../datastructures/BST.h"
#include "../filehandling/FileManager.h"

#define ID_BTN_OK 4001

static char g_resultName[20] = {0};
static int g_resultScore = 0;

// Forward declaration
void InitializeResultWindow(HWND hwnd);

static LRESULT CALLBACK ResultWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            InitializeResultWindow(hwnd);
            break;
        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_OK) {
                ShowWindow(GetParent(hwnd), SW_SHOW);
                DestroyWindow(hwnd);
            }
            break;
        case WM_CLOSE:
            ShowWindow(GetParent(hwnd), SW_SHOW);
            DestroyWindow(hwnd);
            break;
        default:
            return DefWindowProcW(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

void ShowResultWindow(HWND parent, const char* studentName, int score) {
    strncpy(g_resultName, studentName, sizeof(g_resultName) - 1);
    g_resultName[sizeof(g_resultName) - 1] = '\0';
    g_resultScore = score;

    HWND hwnd = CreateWindowW(
        L"ResultWindowClass",
        L"Quiz Result",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 400,
        parent, NULL, NULL, NULL
    );

    if (hwnd) {
        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
    }
}

void InitializeResultWindow(HWND hwnd) {
    CreateWindowW(L"STATIC", L"🎉 Quiz Completed! 🎉",
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 20, 500, 30, hwnd, NULL, NULL, NULL);

    char resultText[100];
    snprintf(resultText, sizeof(resultText), "Student: %s\nScore: %d", g_resultName, g_resultScore);
    
    // Convert to wide string for CreateWindowW
    wchar_t wResultText[100];
    MultiByteToWideChar(CP_UTF8, 0, resultText, -1, wResultText, 100);

    HWND hResult = CreateWindowW(L"STATIC", wResultText,
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 60, 500, 50, hwnd, NULL, NULL, NULL);
    SendMessageW(hResult, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);

    CreateWindowW(L"STATIC", L"🏆 Top Scores:",
        WS_VISIBLE | WS_CHILD,
        20, 120, 150, 20, hwnd, NULL, NULL, NULL);

    HWND hwndList = CreateWindowW(L"LISTBOX", NULL,
        WS_VISIBLE | WS_CHILD | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
        20, 150, 460, 180,
        hwnd, NULL, NULL, NULL);

    // Load leaderboard
    LeaderboardBST leaderboard;
    FileManager::loadScores("data/scores.txt", leaderboard);

    // Collect top 5 in descending order
    char topScores[5][100];
    int count = 0;

    // Recursive helper to fill array
    // Explicitly define recursive lambda with std::function to avoid type deduction issues
    std::function<void(ScoreNode*)> collect;
    collect = [&](ScoreNode* node) {
        if (!node || count >= 5) return;
        collect(node->right); // higher scores first
        if (count < 5) {
            snprintf(topScores[count], sizeof(topScores[count]), "%d. %s - %d", count + 1, node->name, node->score);
            count++;
        }
        collect(node->left);
    };

    collect(leaderboard.root);

    // Add to listbox
    if (count == 0) {
        SendMessageW(hwndList, LB_ADDSTRING, 0, (LPARAM)L"No scores recorded yet.");
    } else {
        for (int i = 0; i < count; i++) {
            wchar_t wScore[100];
            MultiByteToWideChar(CP_UTF8, 0, topScores[i], -1, wScore, 100);
            SendMessageW(hwndList, LB_ADDSTRING, 0, (LPARAM)wScore);
        }
    }

    CreateWindowW(L"BUTTON", L"OK",
        WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
        200, 340, 100, 30,
        hwnd, (HMENU)(INT_PTR)ID_BTN_OK, NULL, NULL);
}

BOOL RegisterResultWindow(HINSTANCE hInstance) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = ResultWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"ResultWindowClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    return RegisterClassW(&wc);
}