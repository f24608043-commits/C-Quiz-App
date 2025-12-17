#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <windows.h>
#include "UIHelpers.h"
#include "../core/QuizEngine.h"
#include "../core/QuestionManager.h"
#include "../core/ScoreManager.h"

// The single Window Procedure for the entire application
LRESULT CALLBACK MainWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// Screen Navigation Functions
void ShowMainMenu(HWND hwnd);
void ShowQuizSetup(HWND hwnd);
void ShowQuizInterface(HWND hwnd);
void ShowAdminPanel(HWND hwnd);
void ShowResults(HWND hwnd);

// Helper to update question text/options during quiz
void UpdateQuizQuestionUI(HWND hwnd);

#endif
