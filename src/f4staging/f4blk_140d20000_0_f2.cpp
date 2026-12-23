// src/f4staging/f4blk_140d20000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d204c0
namespace f4m_140d204c0 {
extern int DAT_1438cce04;

extern "C" bool FUN_140d20b90(void*);
extern "C" bool FUN_140d20ac0(void*, float);
extern "C" void FUN_140d20ef0(void*);
extern "C" void FUN_140fac070(void*);

struct ChainExplosion
{
    uint8_t pad0[0x528];
    float f528;
    uint8_t pad52c[0x104];
    int hCurrentTarget;
    uint8_t pad634[0x2c];
    float fEffectiveness;
};

void FUN_140d204c0(ChainExplosion* thisPtr, float afDelta)
{
    if (0.0f >= thisPtr->fEffectiveness)
        goto L_kill;

    int target = DAT_1438cce04;

    if (thisPtr->f528 == 0.0f)
    {
        if (thisPtr->hCurrentTarget != target)
            goto L_process;
        if (!FUN_140d20b90(thisPtr))
            goto L_kill;
        FUN_140d20ef0(thisPtr);
        return;
    }

    if (thisPtr->hCurrentTarget != target)
        goto L_process;
    FUN_140d20b90(thisPtr);

L_process:
    bool failed = !FUN_140d20ac0(thisPtr, afDelta);
    if ((&failed)[0])
    {
L_kill:
        FUN_140fac070(thisPtr);
    }
}
}   // namespace f4m_140d204c0

// @f4 0x140d20ac0
namespace f4m_140d20ac0 {
struct Actor;

struct NiPointerActor
{
    Actor* object;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

extern "C" bool FUN_140023870(const uint32_t* handle, NiPointerActor* out);
extern "C" bool FUN_140d20b90(void* obj);
extern "C" void FUN_140d20ef0(void* obj);

class ChainExplosion
{
public:
    bool ProcessTarget(float afDelta);

    uint8_t pad00[0x630];
    uint32_t hCurrentTarget;
    uint8_t pad634[0x28];
    float fTimer;
    float fEffectiveness;
    float fProjectilePower;
    bool bWaiting;
};

// src: PC_PDB_2019 0x140d20ac0
bool ChainExplosion::ProcessTarget(float afDelta)
{
    uint32_t handle = hCurrentTarget;
    NiPointerActor sptarget;
    bool result = false;
    sptarget.object = 0;
    FUN_140023870(&handle, &sptarget);

    struct { Actor* actor; } target = { sptarget.object };

    if (target.actor != 0)
    {
        if (!bWaiting)
        {
            bWaiting = false;
            if (FUN_140d20b90(this))
            {
                FUN_140d20ef0(this);
                result = true;
            }
            goto cleanup;
        }

        fTimer = fTimer - afDelta;
        if (fTimer <= 0.0f)
            bWaiting = false;
        else
            result = true;

    cleanup:
        BSHandleRefObject* ref = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(target.actor) + 0x20);
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }

    return result;
}
}   // namespace f4m_140d20ac0
