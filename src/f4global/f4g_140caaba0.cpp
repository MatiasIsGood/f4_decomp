#include "f4_common.h"
#include "Setting.h"
#include <stdarg.h>

// src: Windows SDK (winuser.h)
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, unsigned int uType);

// The game's clock.  src: PC_PDB_2019 (class name)
class BSTimer {
public:
    // src: PC_PDB_2019 (bound names)
    void Disable();
    void Enable();
};
// src: PC_PDB_2019 (class name)
class IMessageBoxCallback;
// src: PC_PDB_2019 (enum name)
enum WARNING_TYPES { WARNING_NONE = 0 };
// Shows the game's own message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void Create(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                const char* apButton1, const char* apButton2, const char* apButton3, const char* apButton4, bool abFlag);
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> sYes;
extern SettingT<GameSettingCollection> sNo;
extern SettingT<GameSettingCollection> pYesToAllText;
// The game clock.  src: reasoned
extern BSTimer DAT_145b5b6c0;
// The message menu manager.  src: reasoned
extern MessageMenuManager* DAT_1458d0ae8;
// Whether the game's message menu may be used (false while one is being made).  src: reasoned
extern bool DAT_143788c48;
// Set to hide Windows message boxes.  src: reasoned
extern bool DAT_14384fc58;
// The interface; the game's message menu needs it.  src: reasoned
extern void* DAT_145a5f668;

// src: PC_PDB_2019 (namespace name)
namespace BGSMessageBox {
    // src: PC_PDB_2019 (bound name)
    int BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...);
}

int BGSMessageBox::BGSMessageBox(unsigned int uiType, const char* apText, const char* apCaption, ...)
{
    int iResult = 1;
    va_list args;
    va_start(args, apCaption);
    DAT_145b5b6c0.Disable();
    char cType = uiType & 0xf;
    if (DAT_143788c48 && DAT_145a5f668) {
        DAT_143788c48 = false;
        const char* pButton1 = 0;
        const char* pButton2 = 0;
        const char* pButton3 = 0;
        switch (cType) {
        case 3:
            pButton3 = pYesToAllText.uValue.str;
        case 4:
            pButton1 = sYes.uValue.str;
            pButton2 = sNo.uValue.str;
            break;
        }
        if (cType != 0 && cType != 2) {
            DAT_1458d0ae8->Create("", apText, 0, WARNING_NONE, pButton1, pButton2, pButton3, 0, false);
        } else if (!DAT_14384fc58) {
            iResult = MessageBoxA(0, apText, apCaption, uiType);
        }
        DAT_143788c48 = true;
    } else if (!DAT_14384fc58) {
        iResult = MessageBoxA(0, apText, apCaption, uiType);
    }
    DAT_145b5b6c0.Enable();
    va_end(args);
    return iResult;
}
