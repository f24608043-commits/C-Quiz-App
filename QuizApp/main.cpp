#define UNICODE
#include <windows.h>
#include <commctrl.h>

#include "gui/MainWindow.h"
#include "gui/AdminWindow.h"
#include "core/QuestionManager.h"
#include "core/ScoreManager.h"

// Global handle to main window
HWND g_hwndMain = NULL;

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Initialize Common Controls (for modern-looking buttons, etc.)
    INITCOMMONCONTROLSEX icc;
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icc);

    // Initialize Data
    loadQuestionsFromFile();
    initializeLeaderboard();

    // Register Admin Window
    RegisterAdminWindow(hInstance);

    // Register main window class
    const wchar_t CLASS_NAME[] = L"QuizAppMainWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = MainWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    // Create main window
    g_hwndMain = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Online Quiz Application",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    if (g_hwndMain == NULL) {
        MessageBox(NULL, L"Failed to create main window!", L"Error", MB_ICONERROR);
        return 1;
    }

    ShowWindow(g_hwndMain, nCmdShow);
    UpdateWindow(g_hwndMain);

    // Message loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}