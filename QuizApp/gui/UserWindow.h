#ifndef USERWINDOW_H
#define USERWINDOW_H
#include <windows.h>

void CreateQuizWindow(HWND parent);
BOOL RegisterQuizWindow(HINSTANCE hInstance);
void UpdateQuizUI(HWND hwnd);
LRESULT CALLBACK QuizWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

#endif
