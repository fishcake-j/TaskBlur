#include <Windows.h>

typedef void(*PFN_SetTBAlpha)(int);
typedef void(*PFN_RestoreTB)();

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    HMODULE hDll = LoadLibraryA("TaskBlurHost.dll");
    if (!hDll) {
        MessageBoxA(NULL, "无法加载TaskBlurHost.dll", "错误", MB_ICONERROR);
        return 1;
    }

    PFN_SetTBAlpha SetTBAlpha = (PFN_SetTBAlpha)GetProcAddress(hDll, "SetTBAlpha");
    PFN_RestoreTB RestoreTB = (PFN_RestoreTB)GetProcAddress(hDll, "RestoreTB");

    if (!SetTBAlpha || !RestoreTB) {
        MessageBoxA(NULL, "DLL函数加载失败", "错误", MB_ICONERROR);
        FreeLibrary(hDll);
        return 1;
    }

    int alpha = 150;
    BOOL running = TRUE;

    while (running) {
        int choice = MessageBoxA(NULL, 
            "任务栏透明度控制程序\n\n"
            "选择操作：\n"
            "是(Y): 启用/调整透明度\n"
            "否(N): 恢复原始状态\n"
            "取消: 退出程序",
            "任务栏透明度控制", MB_YESNOCANCEL | MB_ICONINFORMATION);

        switch (choice) {
        case IDYES: // 启用/调整透明度
            SetTBAlpha(alpha);
            MessageBoxA(NULL, 
                "任务栏半透明已启用！\n\n"
                "使用快捷键调整透明度：\n"
                "Shift + '+': 增加透明度\n"
                "Shift + '-': 降低透明度\n"
                "按 Esc 返回主菜单",
                "提示", MB_OK | MB_ICONINFORMATION);

            while (TRUE) {
                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) break;
                
                if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
                    if (GetAsyncKeyState(VK_OEM_PLUS) & 0x8000) {
                        alpha = (alpha < 245) ? alpha + 10 : 255;
                        SetTBAlpha(alpha);
                        Sleep(200);
                    }
                    if (GetAsyncKeyState(VK_OEM_MINUS) & 0x8000) {
                        alpha = (alpha > 10) ? alpha - 10 : 0;
                        SetTBAlpha(alpha);
                        Sleep(200);
                    }
                }
                Sleep(50);
            }
            break;

        case IDNO: // 恢复原始状态
            RestoreTB();
            MessageBoxA(NULL, "任务栏已恢复原始状态", "提示", MB_OK | MB_ICONINFORMATION);
            break;

        case IDCANCEL: // 退出程序
            RestoreTB();
            running = FALSE;
            break;
        }
    }

    FreeLibrary(hDll);
    return 0;
}