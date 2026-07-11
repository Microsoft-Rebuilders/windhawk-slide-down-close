// ==WindhawkMod==
// @id              slide-down-close
// @name            Slide Down Close Animation
// @description     Adds a smooth slide-down animation when closing windows.
// @version         1.2
// @author          JakeOS
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Slide Down Close Animation

This mod adds a custom close animation to all windows:
- Medium speed
- Ease-in curve
- No fade
- Full drop off the screen

Windows will slide downward smoothly when closed.
*/
// ==/WindhawkModReadme==

#include <windows.h>

// -------------------------------------------------------------
// SLIDE-DOWN CLOSE ANIMATION
// -------------------------------------------------------------

static void SlideDownClose(HWND hwnd) {
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd))
        return;

    RECT rect;
    if (!GetWindowRect(hwnd, &rect))
        return;

    int startX = rect.left;
    int startY = rect.top;
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    const int totalFrames = 20;     // medium speed
    const int frameDelay = 10;      // smooth timing

    for (int i = 0; i < totalFrames; i++) {
        float t = (float)i / totalFrames;
        float eased = t * t;        // ease-in curve

        int offsetY = (int)(eased * (screenHeight - startY));

        SetWindowPos(
            hwnd,
            NULL,
            startX,
            startY + offsetY,
            width,
            height,
            SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSIZE
        );

        Sleep(frameDelay);
    }
}

typedef BOOL(WINAPI* DestroyWindow_t)(HWND hwnd);
DestroyWindow_t DestroyWindow_Original;

BOOL WINAPI DestroyWindow_Hook(HWND hwnd) {
    SlideDownClose(hwnd);
    return DestroyWindow_Original(hwnd);
}

// -------------------------------------------------------------
// INIT
// -------------------------------------------------------------

BOOL Wh_ModInit() {
    void* destroyWindowAddr = (void*)GetProcAddress(
        GetModuleHandleW(L"user32.dll"),
        "DestroyWindow"
    );

    if (destroyWindowAddr) {
        Wh_SetFunctionHook(
            destroyWindowAddr,
            (void*)DestroyWindow_Hook,
            (void**)&DestroyWindow_Original
        );
    }

    return TRUE;
}

void Wh_ModUninit() {}

void Wh_ModSettingsChanged() {}
