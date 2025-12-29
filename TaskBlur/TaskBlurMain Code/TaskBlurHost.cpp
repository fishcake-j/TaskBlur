#include <Windows.h>
#pragma comment(lib, "dwmapi.lib")

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    return TRUE;
}

extern "C" {
    __declspec(dllexport) void SetTBAlpha(int a) {
        HWND h = FindWindowW(L"Shell_TrayWnd", NULL);
        if (h) {
            SetWindowLongW(h, GWL_EXSTYLE, GetWindowLongW(h, GWL_EXSTYLE) | WS_EX_LAYERED);
            SetLayeredWindowAttributes(h, 0, a, LWA_ALPHA);
        }
    }

    __declspec(dllexport) void RestoreTB() {
        HWND h = FindWindowW(L"Shell_TrayWnd", NULL);
        if (h) {
            SetWindowLongW(h, GWL_EXSTYLE, GetWindowLongW(h, GWL_EXSTYLE) & ~WS_EX_LAYERED);
            RedrawWindow(h, NULL, NULL, RDW_ERASE | RDW_INVALIDATE);
        }
    }
}