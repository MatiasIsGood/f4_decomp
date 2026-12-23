// src/f4staging/f4blk_141290000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14129c770
namespace f4m_14129c770 {
// LockpickingMenu::AdvanceMovie  // src: PDB 1.10.155

extern const float DAT_142c4b1ec;
extern const float DAT_142c54438;
extern const float DAT_142c54444;
extern unsigned DAT_143808728;
extern unsigned DAT_14380872c;
extern float DAT_1438087c0;
extern float DAT_143808898;
extern unsigned __int64 DAT_145aa4278;
extern unsigned __int64 DAT_145adbeb0;
extern float DAT_145b5b6d4;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

extern "C" void FUN_14210eed0(void* self, float afTimeDelta, unsigned __int64 auiTime);
extern "C" bool FUN_14210f680(void* self);
extern "C" void FUN_14129ccc0(void* self);
extern "C" void FUN_14129d3f0(void* self);
extern "C" void FUN_14129db60(void* self, void* manager, void* sequence);
extern "C" void FUN_14129d850(void* self);
extern "C" void FUN_14129e490(void* self, float angle);
extern "C" void FUN_14129dc00(void* self);
extern "C" void FUN_14129e830(void* self, float radians);
extern "C" void FUN_141ac8110(void* sound);
extern "C" void FUN_141b26390(unsigned rumbleId, float amount);
extern "C" void FUN_14129d910(void* self);

// src: PDB 1.10.155
struct LockpickingMenu
{
    char pad0[0x58];
    unsigned int uiMenuFlags;
    char pad1[0xC4];
    void* pLockAnimManager;
    void* pLockIntroAnim;
    char pad2[0x58];
    float fPickAngle;
    float fLockAngle;
    char pad3[8];
    unsigned __int64 hPickTensionSound;
    char pad4[0x10];
    bool bModelsInit;
    bool bAnimating;
    bool bTurningLock;
    bool bMenuCleanedUp;
    bool bTutorialMenuOpening;
};

void FUN_14129c770(LockpickingMenu* self, float afTimeDelta, unsigned __int64 auiTime)
{
    FUN_14210eed0(self, afTimeDelta, auiTime);

    if (!self->bModelsInit)
    {
        unsigned int threadId = GetCurrentThreadId();
        unsigned int mainThreadId = *(unsigned int*)(DAT_145aa4278 + 0x40);
        if (threadId == mainThreadId)
        {
            FUN_14129ccc0(self);
            FUN_14129d3f0(self);
            FUN_14129db60(self, self->pLockAnimManager, self->pLockIntroAnim);
            FUN_14129d850(self);
            FUN_14129e490(self, self->fPickAngle);
        }
    }

    if (self->bTutorialMenuOpening)
        self->bTutorialMenuOpening = false;

    FUN_14129dc00(self);

    if (!self->bTurningLock && self->fLockAngle != 0.0f && DAT_145adbeb0 == 0)
    {
        float radians = DAT_142c54444 * DAT_1438087c0 * DAT_145b5b6d4;
        FUN_14129e830(self, radians);
    }

    if ((self->uiMenuFlags & 0x80000u) > 0 && FUN_14210f680(self))
    {
        if (DAT_145adbeb0 != 0)
        {
            float elapsed = (float)(GetTickCount64() - DAT_145adbeb0);
            float delay = DAT_142c54438 * DAT_143808898;
            if (elapsed > delay)
            {
                FUN_14129d910(self);
                return;
            }
        }
    }
    else if (self->bTurningLock)
    {
        FUN_141ac8110(&self->hPickTensionSound);
        self->bTurningLock = false;
        FUN_141b26390(DAT_14380872c, 0.0f);
        FUN_141b26390(DAT_143808728, 0.0f);
    }
}
}   // namespace f4m_14129c770
