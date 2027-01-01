#include <windows.h>
#include <stdint.h>
#include <string>



static BOOL CALLBACK guitarProFinder(HWND window, LPARAM data) {
    std::wstring title(256,L'\0');
    GetWindowTextW(window, title.data(), 256);
    if (title.contains(L" - Guitar Pro")) {
        *reinterpret_cast<HWND*>(data) = window;
        return FALSE;
    }
    return TRUE;
}


static HWND findGuitarProWindow() {
    HWND gp = nullptr;
    EnumWindows(guitarProFinder, reinterpret_cast<LPARAM>(&gp));
    return gp;
}

extern "C" int32_t sendRecord() {
    HWND gp = findGuitarProWindow();
    HWND previous = GetForegroundWindow();

    if (!gp) return -1;

    AllowSetForegroundWindow(ASFW_ANY);
    BringWindowToTop(gp);
    BOOL foregroundSet = SetForegroundWindow(gp);
    ShowWindow(gp, SW_RESTORE);

    Sleep(50);
    if (!foregroundSet || GetForegroundWindow() != gp) {
        SetForegroundWindow(previous);
        return -2;
    }
    INPUT inputs[2] {
        INPUT {
            .type = INPUT_KEYBOARD,
            .ki.wVk = VK_SPACE
        },
        INPUT {
            .type = INPUT_KEYBOARD,
            .ki.wVk = VK_SPACE,
            .ki.dwFlags = KEYEVENTF_KEYUP
        }
    };

    UINT result = SendInput(2, &inputs[0], sizeof(INPUT));

    SetForegroundWindow(previous);
    return result == 2 ? 0 : -3;
}