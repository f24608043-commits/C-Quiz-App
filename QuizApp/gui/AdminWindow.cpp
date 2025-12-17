// gui/AdminWindow.cpp
#define UNICODE
#include <windows.h>
#include <commctrl.h>
#include <cstring>
#include <stdio.h>
#include "../core/QuestionManager.h"
#include "../filehandling/FileManager.h"
#include "../datastructures/BST.h"

// IDs for controls
#define ID_BTN_VIEW_SCORES 5001
#define ID_BTN_ADD_EDIT    5002
#define ID_BTN_RESET       5003
#define ID_BTN_BACK        5004
#define ID_EDIT_PASSWORD   5005
#define ID_BTN_LOGIN       5006

static HWND g_hwndAdmin = NULL;
static bool g_isLoggedIn = false;

// Simple admin password (for academic use only!)
const char* ADMIN_PASSWORD = "admin123";

// Forward declarations
void CreateLoginUI(HWND hwnd);
void CreateMainAdminUI(HWND hwnd);
void ShowHighScores(HWND parent);
void ShowAddEditForm(HWND parent);
void ResetData(HWND parent);
void CreateAdminWindow(HWND parent); // Forward decl
INT_PTR CALLBACK AddQuestionDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);


LRESULT CALLBACK AdminWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            if (!g_isLoggedIn) {
                CreateLoginUI(hwnd);
            } else {
                CreateMainAdminUI(hwnd);
            }
            break;

        case WM_COMMAND:
            if (LOWORD(wParam) == ID_BTN_LOGIN) {
                char pass[50];
                GetWindowTextA(GetDlgItem(hwnd, ID_EDIT_PASSWORD), pass, sizeof(pass));
                if (strcmp(pass, ADMIN_PASSWORD) == 0) {
                    g_isLoggedIn = true;
                    // Properly refresh the window by destroying children and recreating
                     HWND child = GetWindow(hwnd, GW_CHILD);
                    while (child) {
                        ShowWindow(child, SW_HIDE);
                        child = GetWindow(child, GW_HWNDNEXT);
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    CreateMainAdminUI(hwnd); 
                    // Alternatively: DestroyWindow(hwnd); CreateAdminWindow(GetParent(hwnd)); // But we are in the proc
                } else {
                    MessageBox(hwnd, L"Invalid password!", L"Error", MB_ICONERROR);
                }
            }
            else if (LOWORD(wParam) == ID_BTN_VIEW_SCORES) {
                ShowHighScores(hwnd);
            }
            else if (LOWORD(wParam) == ID_BTN_ADD_EDIT) {
                ShowAddEditForm(hwnd);
            }
            else if (LOWORD(wParam) == ID_BTN_RESET) {
                ResetData(hwnd);
            }
            else if (LOWORD(wParam) == ID_BTN_BACK) {
                ShowWindow(GetParent(hwnd), SW_SHOW);
                DestroyWindow(hwnd);
            }
            break;

        case WM_CLOSE:
            ShowWindow(GetParent(hwnd), SW_SHOW);
            DestroyWindow(hwnd);
            break;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

void CreateLoginUI(HWND hwnd) {
    CreateWindowW(L"STATIC", L"Admin Login", WS_VISIBLE | WS_CHILD | SS_CENTER,
                  0, 20, 400, 30, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"STATIC", L"Password:", WS_VISIBLE | WS_CHILD,
                  100, 80, 80, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | ES_PASSWORD | WS_BORDER,
                  190, 80, 150, 20, hwnd, (HMENU)(INT_PTR)ID_EDIT_PASSWORD, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Login", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                  170, 120, 80, 30, hwnd, (HMENU)(INT_PTR)ID_BTN_LOGIN, NULL, NULL);
}

void CreateMainAdminUI(HWND hwnd) {
    CreateWindowW(L"STATIC", L"Admin Panel", WS_VISIBLE | WS_CHILD | SS_CENTER,
                  0, 20, 400, 30, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"BUTTON", L"View High Scores", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                  100, 80, 200, 30, hwnd, (HMENU)(INT_PTR)ID_BTN_VIEW_SCORES, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Add/Edit Questions", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                  100, 130, 200, 30, hwnd, (HMENU)(INT_PTR)ID_BTN_ADD_EDIT, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Reset All Data", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                  100, 180, 200, 30, hwnd, (HMENU)(INT_PTR)ID_BTN_RESET, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Back to Main", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                  100, 230, 200, 30, hwnd, (HMENU)(INT_PTR)ID_BTN_BACK, NULL, NULL);
}

void ShowHighScores(HWND parent) {
    LeaderboardBST lb;
    FileManager::loadScores("data/scores.txt", lb);

    // Collect top 5
    char buffer[1000] = "Top Scores:\n\n";
    int count = 0;
    
    // We need a way to capture data from the recursive traversal. 
    // Since we can't easily pass a complex lambda with capture to a raw function pointer if the BST expects strict types,
    // we'll rely on the BST::inOrder taking a std::function or compatible.
    // The BST.h I viewed earlier took std::function<void(int, const char*)>.
    
    auto collect = [&](int score, const char* name) {
        if (count < 5) {
            char line[100];
            snprintf(line, sizeof(line), "%d. %s - %d\n", count + 1, name, score);
            strcat(buffer, line);
            count++;
        }
    };

    lb.inOrder(lb.root, collect);

    if (count == 0) {
        strcpy(buffer, "No scores recorded yet.");
    }

    wchar_t wBuf[1000];
    MultiByteToWideChar(CP_ACP, 0, buffer, -1, wBuf, 1000);
    MessageBox(parent, wBuf, L"High Scores", MB_OK | MB_ICONINFORMATION);
}

void ShowAddEditForm(HWND parent) {
    DialogBox(GetModuleHandle(NULL), MAKEINTRESOURCE(101), parent, AddQuestionDlgProc);
}

INT_PTR CALLBACK AddQuestionDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG:
            SetDlgItemText(hDlg, 1001, L"");
            SetDlgItemText(hDlg, 1002, L"");
            SetDlgItemText(hDlg, 1003, L"");
            SetDlgItemText(hDlg, 1004, L"");
            SetDlgItemText(hDlg, 1005, L"");
            SetDlgItemText(hDlg, 1006, L"");
            SetDlgItemText(hDlg, 1007, L"A");
            SetDlgItemText(hDlg, 1008, L"General");
            SetDlgItemText(hDlg, 1009, L"1");
            return TRUE;

        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                Question q;
                char buf[256];

                GetDlgItemTextA(hDlg, 1001, buf, sizeof(buf));
                q.id = atoi(buf);

                GetDlgItemTextA(hDlg, 1002, q.text, sizeof(q.text));

                GetDlgItemTextA(hDlg, 1003, q.options[0], sizeof(q.options[0]));
                GetDlgItemTextA(hDlg, 1004, q.options[1], sizeof(q.options[1]));
                GetDlgItemTextA(hDlg, 1005, q.options[2], sizeof(q.options[2]));
                GetDlgItemTextA(hDlg, 1006, q.options[3], sizeof(q.options[3]));

                GetDlgItemTextA(hDlg, 1007, buf, sizeof(buf));
                q.correct = buf[0]; 

                GetDlgItemTextA(hDlg, 1008, q.topic, sizeof(q.topic));

                GetDlgItemTextA(hDlg, 1009, buf, sizeof(buf));
                q.difficulty = atoi(buf);

                if (addQuestion(q)) {
                    saveQuestionsToFile();
                    MessageBox(hDlg, L"Question added successfully!", L"Success", MB_OK);
                    EndDialog(hDlg, IDOK);
                } else {
                    MessageBox(hDlg, L"Question ID already exists!", L"Error", MB_ICONERROR);
                }
            }
            else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(hDlg, IDCANCEL);
            }
            break;
    }
    return FALSE;
}

void ResetData(HWND parent) {
    int res = MessageBox(parent, L"Are you sure you want to reset ALL data? This cannot be undone.", L"Confirm Reset", MB_YESNO | MB_ICONWARNING);
    if (res == IDYES) {
        // Clear questions
        FILE* f = fopen("data/questions.txt", "w");
        if (f) fclose(f);

        // Clear scores
        f = fopen("data/scores.txt", "w");
        if (f) fclose(f);

        // Clear global lists
        g_questions.clear();

        MessageBox(parent, L"All data has been reset.", L"Success", MB_OK);
    }
}

void CreateAdminWindow(HWND parent) {
    if (g_hwndAdmin) {
        SetForegroundWindow(g_hwndAdmin);
        return;
    }

    g_hwndAdmin = CreateWindowW(
        L"AdminWindowClass",
        L"Admin Panel",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
        parent,
        NULL,
        NULL,
        NULL
    );

    if (g_hwndAdmin) {
        ShowWindow(g_hwndAdmin, SW_SHOW);
        UpdateWindow(g_hwndAdmin);
    }
}

BOOL RegisterAdminWindow(HINSTANCE hInstance) {
    WNDCLASS wc = {};
    wc.lpfnWndProc = AdminWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"AdminWindowClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    return RegisterClass(&wc);
}