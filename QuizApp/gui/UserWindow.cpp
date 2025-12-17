#include <windows.h>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include "../gui/UserWindow.h"
#include "../core/QuizEngine.h"

#define MAX_QUESTIONS 100
static char g_selectedAnswers[MAX_QUESTIONS]; // 'A','B','C','D'
static int g_currentQuestion = 0;
static int g_totalQuestions = 0;
static char g_studentName[50] = {0};
static HWND hwndQuiz = NULL;

// Helper to create controls
void CreateQuizControls(HWND hwnd) {
    // Labels and Edit Boxes
    CreateWindowW(L"STATIC", L"Student Name:", WS_VISIBLE | WS_CHILD | SS_CENTERIMAGE, 
        50, 450, 100, 25, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 
        160, 450, 300, 25, hwnd, (HMENU)(INT_PTR)3020, NULL, NULL);

    // Question Text (ID 3100)
    CreateWindowW(L"STATIC", L"Question goes here...", 
        WS_VISIBLE | WS_CHILD | SS_CENTER, 
        50, 20, 600, 50, hwnd, (HMENU)(INT_PTR)3100, NULL, NULL);

    // Options (IDs 3000-3003)
    for (int i = 0; i < 4; i++) {
        CreateWindowW(L"BUTTON", L"Option", 
            WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 
            100, 100 + (i * 40), 500, 30, hwnd, (HMENU)(INT_PTR)(3000 + i), NULL, NULL);
    }

    // Navigation Buttons
    CreateWindowW(L"BUTTON", L"Previous", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 
        50, 350, 100, 30, hwnd, (HMENU)(INT_PTR)3011, NULL, NULL);
    CreateWindowW(L"BUTTON", L"Next", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 
        550, 350, 100, 30, hwnd, (HMENU)(INT_PTR)3010, NULL, NULL);

    // Submit & Cancel
    CreateWindowW(L"BUTTON", L"Submit Quiz", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 
        250, 400, 200, 40, hwnd, (HMENU)(INT_PTR)3012, NULL, NULL);
}

void UpdateQuizUI(HWND hwnd) {
    // Clear old
    SendMessageW(GetDlgItem(hwnd, 3100), WM_SETTEXT, 0, (LPARAM)L"");

    Question* q = getQuestionByIndex(g_currentQuestion);
    if (!q) return;

    wchar_t wtext[300];
    MultiByteToWideChar(CP_UTF8, 0, q->text, -1, wtext, 300);
    SetWindowTextW(GetDlgItem(hwnd, 3100), wtext);

    for (int i = 0; i < 4; i++) {
        wchar_t wopt[150];
        MultiByteToWideChar(CP_UTF8, 0, q->options[i], -1, wopt, 150);
        wchar_t label[200];
        wsprintfW(label, L"%c) %s", L'A' + i, wopt);
        SetWindowTextW(GetDlgItem(hwnd, 3000 + i), label);
        CheckRadioButton(hwnd, 3000, 3003, 
            (g_selectedAnswers[g_currentQuestion] == 'A' + i) ? (3000 + i) : 0);
    }
}

LRESULT CALLBACK QuizWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            CreateQuizControls(hwnd);
            UpdateQuizUI(hwnd); // Initialize with first question
            break;

        case WM_COMMAND:
            {
                int id = LOWORD(wParam);
                if (id >= 3000 && id < 3004) {
                    // Radio button selected
                    g_selectedAnswers[g_currentQuestion] = 'A' + (id - 3000);
                }
                else if (id == 3010) { // Next
                    if (g_currentQuestion < g_totalQuestions - 1) {
                        g_currentQuestion++;
                        UpdateQuizUI(hwnd);
                    }
                }
                else if (id == 3011) { // Prev
                    if (g_currentQuestion > 0) {
                        g_currentQuestion--;
                        UpdateQuizUI(hwnd);
                    }
                }
                else if (id == 3012) { // Submit
                    GetWindowTextA(GetDlgItem(hwnd, 3020), g_studentName, sizeof(g_studentName));
                    if (strlen(g_studentName) == 0) {
                        MessageBox(hwnd, L"Please enter your name!", L"Error", MB_ICONERROR);
                        return 0;
                    }

                    // Build answer list
                    QNode* answers = nullptr;
                    QNode* tail = nullptr;
                    for (int i = 0; i < g_totalQuestions; i++) {
                        QNode* node = new QNode;
                        // Avoid memset on object with constructor if any
                        node->data.id = 0; // minimal init
                        node->data.correct = g_selectedAnswers[i] ? g_selectedAnswers[i] : 'A';
                        node->next = nullptr;
                        if (!answers) {
                            answers = tail = node;
                        } else {
                            tail->next = node;
                            tail = node;
                        }
                    }

                    submitQuiz(g_studentName, answers, g_totalQuestions);

                    // Cleanup
                    while (answers) {
                        QNode* temp = answers;
                        answers = answers->next;
                        delete temp;
                    }

                    MessageBox(hwnd, L"Quiz submitted! Check leaderboard.", L"Success", MB_OK);
                    ShowWindow(GetParent(hwnd), SW_SHOW);
                    DestroyWindow(hwnd);
                }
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

void CreateQuizWindow(HWND parent) {
    g_totalQuestions = getQuestionCount();
    if (g_totalQuestions == 0) {
        MessageBox(parent, L"No questions available!", L"Error", MB_ICONERROR);
        return;
    }

    // Prompt for name
    MessageBox(parent, L"Enter your name in the quiz window.", L"Info", MB_OK);

    hwndQuiz = CreateWindowW(
        L"QuizWindowClass", L"Take Quiz",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 700, 500,
        parent, NULL, NULL, NULL
    );

    if (hwndQuiz) {
        ShowWindow(hwndQuiz, SW_SHOW);
        UpdateWindow(hwndQuiz);
    }
}

BOOL RegisterQuizWindow(HINSTANCE hInstance) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = QuizWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"QuizWindowClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    return RegisterClassW(&wc);
}