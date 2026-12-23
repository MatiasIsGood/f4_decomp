// src/f4staging/f4blk_140d30000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x140d38b40
namespace f4m_140d38b40 {
// The menu mouse cursor (only what this unit uses).
class MenuCursor {
public:
    void GetCursorConstraints(float& afLeft, float& afRight, float& afTop, float& afBottom);

    bool HasCursorConstraints() const {
        return fConstraintLeft != 0.0f || fConstraintRight != 0.0f || fConstraintTop != 0.0f || fConstraintBottom != 0.0f;
    }

    uint8_t aUnknown[0x24];
    int32_t iCursorX;
    int32_t iCursorY;
    uint8_t aUnknown2[0x10];
    float fConstraintLeft;
    float fConstraintRight;
    float fConstraintTop;
    float fConstraintBottom;
    uint32_t uiUnknown4C;
    uint32_t uiShowCount;
    bool bSetCursorPosition;
};

// The renderer's window data (only what this unit uses).
struct RendererWindowData {
    uint8_t aUnknown[0x30];
    HWND hWnd;
};

class Main {
public:
    void Run_WindowsMessageLoop();
};

bool FUN_141b2bf70(void* apObject);

extern void* DAT_145a5f668;
extern RendererWindowData* DAT_145aa4278;
extern bool DAT_143846670;
extern MenuCursor* DAT_145a67210;
extern uint32_t DAT_146541f70;
extern uint32_t DAT_146541f74;

// Pumps the window messages; while the game window is active, the cursor is kept inside the window.
// src: PC_PDB_2019 0x140d38b40
void Main::Run_WindowsMessageLoop() {
    MSG kMsg;
    memset(&kMsg, 0, sizeof(kMsg));
    HWND hWnd = DAT_145aa4278->hWnd;
    bool bClipCursor = !FUN_141b2bf70(DAT_145a5f668) && GetActiveWindow() == hWnd && !DAT_143846670 &&
                       (DAT_145a67210->uiShowCount <= 0 || DAT_145a67210->HasCursorConstraints());
    RECT kOldClip;
    if (!DAT_143846670) {
        MenuCursor* pCursor = DAT_145a67210;
        bool bSetPosition = pCursor->bSetCursorPosition;
        pCursor->bSetCursorPosition = false;
        if (bSetPosition) {
            POINT kPoint;
            kPoint.x = DAT_145a67210->iCursorX;
            kPoint.y = DAT_145a67210->iCursorY;
            ClientToScreen(hWnd, &kPoint);
            SetCursorPos(kPoint.x, kPoint.y);
        }
        if (bClipCursor) {
            GetClipCursor(&kOldClip);
            RECT kClip;
            GetWindowRect(hWnd, &kClip);
            MenuCursor* pMenuCursor = DAT_145a67210;
            if (pMenuCursor->uiShowCount <= 0) {
                float fWidth = (float)DAT_146541f70;
                kClip.left += (int)(fWidth * 0.25f);
                float fHeight = (float)DAT_146541f74;
                kClip.top += (int)(fHeight * 0.25f);
                kClip.right += (int)(fWidth * -0.25f);
                kClip.bottom += (int)(fHeight * -0.25f);
            } else if (pMenuCursor->HasCursorConstraints()) {
                float fLeft = 0.0f;
                float fRight = 0.0f;
                float fTop = 0.0f;
                float fBottom = 0.0f;
                pMenuCursor->GetCursorConstraints(fLeft, fRight, fTop, fBottom);
                float fWidth = (float)DAT_146541f70;
                kClip.left += (int)(fWidth * fLeft);
                float fHeight = (float)DAT_146541f74;
                kClip.top += (int)(fHeight * fTop);
                kClip.right -= (int)(fWidth * fRight);
                kClip.bottom -= (int)(fHeight * fBottom);
            }
            ClipCursor(&kClip);
        }
    }
    while (PeekMessageA(&kMsg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&kMsg);
        DispatchMessageA(&kMsg);
    }
    if (bClipCursor) {
        ClipCursor(&kOldClip);
    }
}
}   // namespace f4m_140d38b40
