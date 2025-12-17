#include "MainWindow.h"
#include "AdminWindow.h"
#include "../datastructures/BST.h"
#include "../datastructures/LinkedList.h"
#include <windows.h>
#include <commctrl.h>
#include <cstdio>
#include <cstring>
#include <string>

// Current App State
static AppState g_currentState = STATE_MENU;

// State Data
static char g_studentName[50] = {0};
static int g_currentScore = 0;
static int g_currentQuestionIndex = 0;
static int g_totalQuestions = 0;
// Selected answers for current quiz session (A-D)
static char g_answers[100]; 

// Forward Declarations
void OnStartQuizClicked(HWND hwnd);
void OnAdminClicked(HWND hwnd);
void OnExitClicked(HWND hwnd);
void OnSubmitName(HWND hwnd);
void OnNextQuestion(HWND hwnd);
void OnPrevQuestion(HWND hwnd);
void OnSubmitQuiz(HWND hwnd);

LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            ShowMainMenu(hwnd);
            break;

        case WM_COMMAND:
            {
                int id = LOWORD(wParam);
                switch(id) {
                    // Menu Buttons
                    case ID_BTN_START_QUIZ: ShowQuizSetup(hwnd); break;
                    case ID_BTN_ADMIN:      ShowAdminPanel(hwnd); break;
                    case ID_BTN_EXIT:       PostQuitMessage(0); break;

                    // Quiz Setup
                    case ID_BTN_START_GAME: OnSubmitName(hwnd); break;
                    case ID_BTN_BACK_MENU:  ShowMainMenu(hwnd); break;

                    // Quiz Running
                    case ID_BTN_NEXT:       OnNextQuestion(hwnd); break;
                    case ID_BTN_PREV:       OnPrevQuestion(hwnd); break;
                    case ID_BTN_SUBMIT:     OnSubmitQuiz(hwnd); break;
                    
                    // Radio Buttons (Answer Selection)
                    case ID_RADIO_OPT1: g_answers[g_currentQuestionIndex] = 'A'; break;
                    case ID_RADIO_OPT2: g_answers[g_currentQuestionIndex] = 'B'; break;
                    case ID_RADIO_OPT3: g_answers[g_currentQuestionIndex] = 'C'; break;
                    case ID_RADIO_OPT4: g_answers[g_currentQuestionIndex] = 'D'; break;

                    // Admin / Results
                    case ID_BTN_TO_MENU:    ShowMainMenu(hwnd); break;
                    case ID_BTN_ADMIN_BACK: ShowMainMenu(hwnd); break;
                }
            }
            break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return 0;
}

// ---------------------------------------------------------
// Layout Functions
// ---------------------------------------------------------

void ShowMainMenu(HWND hwnd) {
    g_currentState = STATE_MENU;
    ClearScreen(hwnd);

    CreateWindowW(L"STATIC", L"Welcome to Online Quiz App", 
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        0, 50, 800, 30, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Start Quiz", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 150, 200, 40, hwnd, (HMENU)(INT_PTR)ID_BTN_START_QUIZ, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Admin Panel", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 220, 200, 40, hwnd, (HMENU)(INT_PTR)ID_BTN_ADMIN, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Exit", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 290, 200, 40, hwnd, (HMENU)(INT_PTR)ID_BTN_EXIT, NULL, NULL);
}

void ShowQuizSetup(HWND hwnd) {
    g_currentState = STATE_QUIZ_SETUP;
    ClearScreen(hwnd);

    CreateWindowW(L"STATIC", L"Enter Your Name:", 
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        200, 150, 400, 20, hwnd, NULL, NULL, NULL);

    CreateWindowW(L"EDIT", L"", 
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
        300, 180, 200, 25, hwnd, (HMENU)ID_EDIT_NAME, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Start Game", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 230, 200, 40, hwnd, (HMENU)ID_BTN_START_GAME, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Back", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 300, 200, 40, hwnd, (HMENU)ID_BTN_BACK_MENU, NULL, NULL);
}

void ShowQuizInterface(HWND hwnd) {
    g_currentState = STATE_QUIZ_RUNNING;
    ClearScreen(hwnd);

    // Question Label
    CreateWindowW(L"STATIC", L"Question loading...", 
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        50, 50, 700, 60, hwnd, (HMENU)ID_LBL_QUESTION, NULL, NULL);

    // Options
    for(int i=0; i<4; i++) {
        CreateWindowW(L"BUTTON", L"Option", 
            WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
            150, 150 + (i*50), 500, 30, hwnd, (HMENU)(ID_RADIO_OPT1 + i), NULL, NULL);
    }

    // Navigation
    CreateWindowW(L"BUTTON", L"Previous", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        150, 400, 100, 30, hwnd, (HMENU)ID_BTN_PREV, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Next", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        550, 400, 100, 30, hwnd, (HMENU)ID_BTN_NEXT, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Submit Quiz", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        350, 450, 100, 40, hwnd, (HMENU)ID_BTN_SUBMIT, NULL, NULL);

    // Initial load
    UpdateQuizQuestionUI(hwnd);
}

void ShowResults(HWND hwnd) {
    g_currentState = STATE_RESULT;
    ClearScreen(hwnd);

    wchar_t resultText[100];
    wsprintf(resultText, L"Quiz Completed!\n\n%S\nScore: %d / %d", g_studentName, g_currentScore, g_totalQuestions);

    CreateWindowW(L"STATIC", resultText, 
        WS_VISIBLE | WS_CHILD | SS_CENTER,
        100, 100, 600, 200, hwnd, (HMENU)ID_LBL_RESULT, NULL, NULL);

    CreateWindowW(L"BUTTON", L"Back to Menu", 
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        300, 350, 200, 40, hwnd, (HMENU)ID_BTN_TO_MENU, NULL, NULL);
}

void ShowAdminPanel(HWND hwnd) {
    // Instead of placeholder, open the actual Admin Window
    CreateAdminWindow(hwnd);
    
    // We don't change state here because Admin Window is a separate popup.
    // If we wanted to hide main window we could: ShowWindow(hwnd, SW_HIDE);
    // But AdminWindow.cpp handles "Back" by showing parent.
    ShowWindow(hwnd, SW_HIDE); 
}

// ---------------------------------------------------------
// Logic Helpers
// ---------------------------------------------------------

void OnSubmitName(HWND hwnd) {
    GetWindowTextA(GetDlgItem(hwnd, ID_EDIT_NAME), g_studentName, 50);
    if(strlen(g_studentName) == 0) {
        MessageBox(hwnd, L"Please enter a name.", L"Error", MB_OK);
        return;
    }
    
    // Init Quiz
    g_totalQuestions = getQuestionCount();
    g_currentQuestionIndex = 0;
    memset(g_answers, 0, sizeof(g_answers)); // Clear previous answers

    ShowQuizInterface(hwnd);
}

void UpdateQuizQuestionUI(HWND hwnd) {
    Question* q = getQuestionByIndex(g_currentQuestionIndex);
    if(!q) return;

    // Update Text
    wchar_t wText[300];
    MultiByteToWideChar(CP_UTF8, 0, q->text, -1, wText, 300);
    SetWindowText(GetDlgItem(hwnd, ID_LBL_QUESTION), wText);

    // Update Options
    for(int i=0; i<4; i++) {
        wchar_t wOpt[100];
        MultiByteToWideChar(CP_UTF8, 0, q->options[i], -1, wOpt, 100);
        SetWindowText(GetDlgItem(hwnd, ID_RADIO_OPT1 + i), wOpt);
        
        // Restore selection
        if(g_answers[g_currentQuestionIndex] == ('A' + i)) {
            CheckRadioButton(hwnd, ID_RADIO_OPT1, ID_RADIO_OPT4, ID_RADIO_OPT1 + i);
        } else if (g_answers[g_currentQuestionIndex] == 0) {
            // If no answer selected, clear radio
             CheckRadioButton(hwnd, ID_RADIO_OPT1, ID_RADIO_OPT4, 0); 
             // Note: 0 might not clear in all styles but BS_AUTORADIOBUTTON usually handles changes.
             // To strictly clear, we might need manual message.
             SendMessage(GetDlgItem(hwnd, ID_RADIO_OPT1 + i), BM_SETCHECK, BST_UNCHECKED, 0);
        }
    }
}

void OnNextQuestion(HWND hwnd) {
    if(g_currentQuestionIndex < g_totalQuestions - 1) {
        g_currentQuestionIndex++;
        UpdateQuizQuestionUI(hwnd);
    }
}

void OnPrevQuestion(HWND hwnd) {
    if(g_currentQuestionIndex > 0) {
        g_currentQuestionIndex--;
        UpdateQuizQuestionUI(hwnd);
    }
}

void OnSubmitQuiz(HWND hwnd) {
    // Calculate Score
    g_currentScore = 0;
    for(int i=0; i<g_totalQuestions; i++) {
        Question* q = getQuestionByIndex(i);
        if(q && g_answers[i] == q->correct) {
            g_currentScore++;
        }
    }
    
    // Save to Leaderboard
    LeaderboardBST lb;
    // (Ideally load existing, insert, save. For now just fire-and-forget insert if manager supports it)
    // Actually our submitQuiz helper does this. Let's use it.
    
    QNode* answerList = nullptr; 
    QNode* tail = nullptr;
    for(int i=0; i<g_totalQuestions; i++) {
        QNode* node = new QNode;
        memset(&node->data, 0, sizeof(Question));
        node->data.correct = g_answers[i];
        node->next = nullptr;
        if(!answerList) answerList = tail = node;
        else { tail->next = node; tail = node; }
    }
    
    submitQuiz(g_studentName, answerList, g_totalQuestions);
    
    // Clean up temp list
    while(answerList) { QNode* t = answerList; answerList = answerList->next; delete t; }

    ShowResults(hwnd);
}