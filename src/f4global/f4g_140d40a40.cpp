#include "Setting.h"

class BSTimer;
class IMessageBoxCallback;
class MessageMenuManager;

extern void FUN_141b13ad0(BSTimer *self);
extern void FUN_141b13a80(BSTimer *self);
extern void * FUN_1400030d0(unsigned __int64 aSize);
extern void FUN_1412ad190(MessageMenuManager *self, char const * apHeaderText, char const * apBodyText, IMessageBoxCallback * apCallback, int aWarningContext, char const * apBtn1, char const * apBtn2, char const * apBtn3, char const * apBtn4, bool aEnsureUnique);

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(struct HWND__ *hWnd, const char *lpText, const char *lpCaption, unsigned int uType);

extern bool DAT_14378f248;
extern bool DAT_14378f309;
extern void *DAT_145a5f668;
extern bool DAT_1461e0943;
extern bool DAT_1461e0940;
extern MessageMenuManager *DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern BSTimer DAT_145b5b6c0;
extern const void *DAT_142d3d5e8[];
extern SettingT<GameSettingCollection> pYesText;
extern SettingT<GameSettingCollection> pNoText;
extern SettingT<GameSettingCollection> pYesToAllText;

struct MessageMenuCallback {
    const void *const *vtable;
    int iButton;
};

static __forceinline IMessageBoxCallback *NewMessageMenuCallback()
{
    MessageMenuCallback *pCallback = (MessageMenuCallback *)FUN_1400030d0(sizeof(MessageMenuCallback));
    if (pCallback) {
        pCallback->vtable = DAT_142d3d5e8;
        pCallback->iButton = 0;
    }
    return (IMessageBoxCallback *)pCallback;
}

static __forceinline char GetAutoResult(unsigned int aiType)
{
    char cType = aiType & 0xF;
    switch (cType) {
    case 2:
        return 5;
    default:
        return 6;
    }
}

// src: PC_PDB_2019 0x140d40a40
int MessageBoxA(const char *apText, const char *apCaption, unsigned int aiType)
{
    int iResult = 1;
    if (DAT_14378f248)
        return GetAutoResult(aiType);
    FUN_141b13ad0(&DAT_145b5b6c0);
    char cType = aiType & 0xF;
    if (DAT_14378f309 && DAT_145a5f668) {
        DAT_14378f309 = false;
        const char *pBtn1 = 0;
        const char *pBtn2 = 0;
        const char *pBtn3 = 0;
        switch (cType) {
        case 3:
            pBtn3 = pYesToAllText.uValue.str;
        case 4:
            pBtn1 = pYesText.uValue.str;
            pBtn2 = pNoText.uValue.str;
        }
        if (cType != 0 && cType != 2) {
            FUN_1412ad190(DAT_1458d0ae8, DAT_142c4bb83, apText, NewMessageMenuCallback(), 0, pBtn1, pBtn2, pBtn3, 0, false);
        } else if (DAT_1461e0943 && DAT_1461e0940) {
            switch (cType) {
            case 2:
                iResult = 5;
                break;
            case 3:
            case 4:
                iResult = 6;
                break;
            }
        } else {
            iResult = ::MessageBoxA(0, apText, apCaption, aiType);
        }
        DAT_14378f309 = true;
    } else if (!DAT_1461e0943 || !DAT_1461e0940) {
        iResult = ::MessageBoxA(0, apText, apCaption, aiType);
    }
    FUN_141b13a80(&DAT_145b5b6c0);
    return iResult;
}
