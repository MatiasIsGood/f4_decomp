#include <stdlib.h>
#include <string.h>

// Win32 declarations (no platform SDK header is available to this unit)
struct HWND__;
typedef HWND__* HWND;
struct HRAWINPUT__;
typedef HRAWINPUT__* HRAWINPUT;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned short WORD;
typedef wchar_t WCHAR;

struct RAWINPUTDEVICE {
    unsigned short usUsagePage;
    unsigned short usUsage;
    DWORD dwFlags;
    HWND hwndTarget;
};
struct RAWINPUTHEADER {
    DWORD dwType;
    DWORD dwSize;
    void* hDevice;
    unsigned __int64 wParam;
};
struct tagRAWINPUT {
    RAWINPUTHEADER header;
    unsigned char data[0x28];
};
typedef tagRAWINPUT RAWINPUT;
struct WINDOWPOS {
    HWND hwnd;
    HWND hwndInsertAfter;
    int x;
    int y;
    int cx;
    int cy;
    UINT flags;
};

extern "C" {
__declspec(dllimport) int __stdcall RegisterRawInputDevices(const RAWINPUTDEVICE* pRawInputDevices, UINT uiNumDevices, UINT cbSize);
__declspec(dllimport) __int64 __stdcall DefWindowProcA(HWND hWnd, UINT Msg, unsigned __int64 wParam, __int64 lParam);
__declspec(dllimport) int __stdcall ShowCursor(int bShow);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char* lpAppName, const char* lpKeyName, const char* lpString, const char* lpFileName);
__declspec(dllimport) UINT __stdcall GetRawInputData(HRAWINPUT hRawInput, UINT uiCommand, void* pData, UINT* pcbSize, UINT cbSizeHeader);
__declspec(dllimport) int __stdcall GetKeyboardLayoutNameA(char* pwszKLID);
__declspec(dllimport) int __stdcall GetLocaleInfoA(DWORD Locale, DWORD LCType, char* lpLCData, int cchData);
__declspec(dllimport) int __stdcall MultiByteToWideChar(UINT CodePage, DWORD dwFlags, const char* lpMultiByteStr, int cbMultiByte, WCHAR* lpWideCharStr, int cchWideChar);
}

enum {
    WM_CREATE = 0x0001,
    WM_DESTROY = 0x0002,
    WM_ACTIVATE = 0x0006,
    WM_SETCURSOR = 0x0020,
    WM_WINDOWPOSCHANGED = 0x0047,
    WM_NCACTIVATE = 0x0086,
    WM_INPUT = 0x00ff,
    WM_CHAR = 0x0102,
    WM_SYSKEYUP = 0x0105,
    WM_SYSCOMMAND = 0x0112,
    WM_MOUSEMOVE = 0x0200,
    WM_IME_SETCONTEXT = 0x0281,
    WA_INACTIVE = 0,
    WA_ACTIVE = 1,
    WA_CLICKACTIVE = 2,
    HTCLIENT = 1,
    SC_SCREENSAVE = 0xf140,
    SC_MONITORPOWER = 0xf170,
    RID_INPUT = 0x10000003,
    RIM_TYPEMOUSE = 0,
    RIM_TYPEKEYBOARD = 1,
    KL_NAMELENGTH = 9,
    LOCALE_IDEFAULTANSICODEPAGE = 0x1004,
    MB_ERR_INVALID_CHARS = 8,
    MAX_PATH = 260
};
inline WORD LOWORD(unsigned __int64 aValue) { return static_cast<WORD>(aValue & 0xffff); }
inline WORD HIWORD(unsigned __int64 aValue) { return static_cast<WORD>((aValue >> 16) & 0xffff); }

void* operator new[](size_t aSize);
void operator delete[](void* apPtr);

class Main {
public:
    void SetActive(bool abValue);
    char pad00[0x24];
    bool bQuitGame;       // 0x24
    bool bResetGame;      // 0x25
    bool bFullReset;      // 0x26
    bool bGameActive;     // 0x27
};
extern Main* DAT_145aa4278;
extern void* DAT_145aa4398;
extern bool DAT_145aa43e0;

namespace BSGraphics {
class Renderer {
public:
    void SetWindowActiveState(bool abActive);
    void SetWindowPosition(unsigned int auiIndex, int aiX, int aiY);
};
}
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0a960(BSGraphics::Renderer* self, unsigned int auiWidth, unsigned int auiHeight);

class BSPCMouseDevice {
public:
    void ProcessWinPCRawInput(const tagRAWINPUT* apInputData);
    void ProcessWinPCStandardInput(unsigned __int64 awParam, __int64 alParam);
};
class BSPCKeyboardDevice {
public:
    void ProcessWinPCRawInput(const tagRAWINPUT* apInputData);
    void ProcessWinPCCharInput(unsigned __int64 awParam, __int64 alParam);
};
class BSInputDeviceManager;
extern BSPCMouseDevice* FUN_141b2c010(BSInputDeviceManager* self);
extern BSPCKeyboardDevice* FUN_141b2bff0(BSInputDeviceManager* self);
extern bool FUN_141b2bf70(const BSInputDeviceManager* self);
extern BSInputDeviceManager* DAT_145a5f668;

extern int FUN_1400431d0(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...);

extern bool DAT_14378e3ac;
extern bool DAT_143846670;
extern bool DAT_14378f308;
extern char DAT_145edb640[];
extern const char* DAT_14378e418;
extern RAWINPUT DAT_145aa43f0;

// src: PC_PDB_2019 0x140d40190
__int64 WinProc(HWND ahWnd, unsigned int aiMsg, unsigned __int64 awParam, __int64 alParam)
{
    switch (aiMsg) {
    case WM_CREATE: {
        RAWINPUTDEVICE Rid[2];
        Rid[0].usUsagePage = 1;
        Rid[0].usUsage = 6;
        Rid[0].dwFlags = 0;
        Rid[0].hwndTarget = ahWnd;
        Rid[1].usUsagePage = 1;
        Rid[1].usUsage = 2;
        Rid[1].dwFlags = 0;
        Rid[1].hwndTarget = ahWnd;
        RegisterRawInputDevices(Rid, 2, sizeof(RAWINPUTDEVICE));
        break;
    }
    case WM_ACTIVATE:
        switch (LOWORD(awParam)) {
        case WA_ACTIVE:
        case WA_CLICKACTIVE:
            if (!HIWORD(awParam) && DAT_145aa4278)
                DAT_145aa4278->SetActive(true);
            DAT_1461e0900.SetWindowActiveState(true);
            break;
        case WA_INACTIVE:
            if (DAT_145aa4278 && DAT_145aa4278->bGameActive && !DAT_145aa4398)
                DAT_145aa4278->SetActive(false);
            DAT_1461e0900.SetWindowActiveState(false);
            break;
        }
        return 0;
    case WM_NCACTIVATE:
        if (!awParam)
            DAT_145aa43e0 = true;
        break;
    case WM_SETCURSOR:
        if (DAT_145a5f668) {
            __int64 result = DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
            if (!result) {
                bool bShowCursor = false;
                if (DAT_143846670)
                    bShowCursor = LOWORD(alParam) != HTCLIENT;
                if (bShowCursor) {
                    if (!DAT_14378f308) {
                        ShowCursor(1);
                        DAT_14378f308 = true;
                    }
                } else if (DAT_14378f308) {
                    while (ShowCursor(0) > 0)
                        ;
                    DAT_14378f308 = false;
                }
            }
            return result;
        }
        break;
    case WM_WINDOWPOSCHANGED: {
        WINDOWPOS* pPos = reinterpret_cast<WINDOWPOS*>(alParam);
        DAT_1461e0900.SetWindowPosition(0, pPos->x, pPos->y);
        FUN_141d0a960(&DAT_1461e0900, pPos->cx, pPos->cy);
        if (DAT_145aa4278 && DAT_145aa4278->bGameActive && !DAT_145aa4278->bQuitGame) {
            char pmessage[MAX_PATH];
            char piniPath[MAX_PATH];
            strcpy_s(piniPath, MAX_PATH, DAT_145edb640);
            strcat_s(piniPath, MAX_PATH, DAT_14378e418);
            FUN_1400431d0(pmessage, MAX_PATH, "%d", pPos->x);
            WritePrivateProfileStringA("Display", "iLocation X", pmessage, piniPath);
            FUN_1400431d0(pmessage, MAX_PATH, "%d", pPos->y);
            WritePrivateProfileStringA("Display", "iLocation Y", pmessage, piniPath);
        }
        return 0;
    }
    case WM_DESTROY:
        if (DAT_145aa4278)
            DAT_145aa4278->bQuitGame = true;
        break;
    case WM_INPUT:
        if (DAT_14378e3ac && DAT_145a5f668) {
            UINT dwSize = 0;
            RAWINPUT* pInput = &DAT_145aa43f0;
            GetRawInputData(reinterpret_cast<HRAWINPUT>(alParam), RID_INPUT, 0, &dwSize, sizeof(RAWINPUTHEADER));
            if (dwSize > 0x100)
                pInput = reinterpret_cast<RAWINPUT*>(new char[dwSize]);
            else
                dwSize = 0x100;
            GetRawInputData(reinterpret_cast<HRAWINPUT>(alParam), RID_INPUT, &DAT_145aa43f0, &dwSize, sizeof(RAWINPUTHEADER));
            if (DAT_145aa43f0.header.dwType == RIM_TYPEMOUSE)
                FUN_141b2c010(DAT_145a5f668)->ProcessWinPCRawInput(&DAT_145aa43f0);
            else if (DAT_145aa43f0.header.dwType == RIM_TYPEKEYBOARD)
                FUN_141b2bff0(DAT_145a5f668)->ProcessWinPCRawInput(&DAT_145aa43f0);
            if (dwSize > 0x100)
                delete[] reinterpret_cast<char*>(pInput);
            return 0;
        }
        break;
    case WM_IME_SETCONTEXT:
        return DefWindowProcA(ahWnd, aiMsg, awParam, 0);
    case WM_MOUSEMOVE:
        if (DAT_14378e3ac && DAT_145a5f668) {
            FUN_141b2c010(DAT_145a5f668)->ProcessWinPCStandardInput(awParam, alParam);
            return 0;
        }
        break;
    case WM_SYSCOMMAND:
        if (DAT_145a5f668 && FUN_141b2bf70(DAT_145a5f668)) {
            switch (LOWORD(awParam)) {
            case SC_SCREENSAVE:
            case SC_MONITORPOWER:
                return 0;
            }
        }
        break;
    case WM_CHAR:
        if (DAT_14378e3ac && DAT_145a5f668) {
            WCHAR ucs2[9];
            char klid[KL_NAMELENGTH];
            char* lastchar = &klid[KL_NAMELENGTH - 1];
            memset(ucs2, 0, sizeof(ucs2));
            if (GetKeyboardLayoutNameA(klid)) {
                char localeinfo[9];
                GetLocaleInfoA(static_cast<WORD>(strtol(klid, &lastchar, 16)), LOCALE_IDEFAULTANSICODEPAGE, localeinfo, 9);
                int iCodePage = atoi(localeinfo);
                char ansi = static_cast<char>(awParam);
                MultiByteToWideChar(iCodePage, MB_ERR_INVALID_CHARS, &ansi, 1, ucs2, 9);
                awParam = ucs2[0];
            }
            FUN_141b2bff0(DAT_145a5f668)->ProcessWinPCCharInput(awParam, alParam);
            return 0;
        }
        break;
    case WM_SYSKEYUP:
        return 0;
    }
    return DefWindowProcA(ahWnd, aiMsg, awParam, alParam);
}
