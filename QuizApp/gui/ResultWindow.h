#ifndef RESULTWINDOW_H
#define RESULTWINDOW_H
#include <windows.h>

void ShowResultWindow(HWND parent, const char* studentName, int score);
BOOL RegisterResultWindow(HINSTANCE hInstance);

#endif
