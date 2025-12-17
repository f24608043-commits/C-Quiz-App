#ifndef UIHELPERS_H
#define UIHELPERS_H

#include <windows.h>

// Application States
enum AppState {
    STATE_MENU,
    STATE_QUIZ_SETUP,
    STATE_QUIZ_RUNNING,
    STATE_ADMIN,
    STATE_RESULT
};

// Control IDs (Unique across the app to avoid conflicts in single WndProc)
// Start with high numbers to avoid conflict with standard IDs
#define ID_BTN_START_QUIZ   1001
#define ID_BTN_ADMIN        1002
#define ID_BTN_EXIT         1003

#define ID_EDIT_NAME        2001
#define ID_BTN_START_GAME   2002
#define ID_BTN_BACK_MENU    2003

#define ID_BTN_NEXT         3001
#define ID_BTN_PREV         3002
#define ID_BTN_SUBMIT       3003
#define ID_LBL_QUESTION     3004
#define ID_RADIO_OPT1       3005
#define ID_RADIO_OPT2       3006
#define ID_RADIO_OPT3       3007
#define ID_RADIO_OPT4       3008

#define ID_LBL_RESULT       4001
#define ID_BTN_TO_MENU      4002

// Admin IDs
#define ID_ADMIN_MSG        5001
#define ID_BTN_ADMIN_BACK   5002

// Helper helper to clear all children (simulating "cls")
inline void ClearScreen(HWND parent) {
    // [GUI FIX] Removed system("cls") — now we destroy child controls to repaint the client area
    HWND child = GetWindow(parent, GW_CHILD);
    while (child) {
        HWND next = GetWindow(child, GW_HWNDNEXT);
        DestroyWindow(child);
        child = next;
    }
    InvalidateRect(parent, NULL, TRUE);
}

#endif
