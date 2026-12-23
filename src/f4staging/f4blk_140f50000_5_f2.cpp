// src/f4staging/f4blk_140f50000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f55a00
namespace f4m_140f55a00 {
// The remove-reference callback used by FleePackage's target pruning.
// src: PDB 1.10.155 - <lambda_41e3272f1f56f0340fab86ef8250fa28>::operator()

struct BSPointerHandleY {
    unsigned int iBits;
};

struct BSHandleRefObjectY {
    void** vtable;
    volatile long refCount;
};

struct TESObjectREFRY {
    void** vtable;
    char pad08[8];
    unsigned int iFormFlags;
    char pad14[12];
    BSHandleRefObjectY handleRef;
};

struct PackageTargetY {
    unsigned int iBits;
};

struct FleeTargetHolderY {
    char pad00[0x40];
    PackageTargetY* target;
    char pad48[0xf4 - 0x48];
    unsigned int removedHandle;
};

struct FleeContextY {
    TESObjectREFRY** targetRef;
    float* bestDistance;
    unsigned int* bestHandle;
    FleeTargetHolderY* holder;
    unsigned char* wasRemoved;
    unsigned int* targetHandle;
};

struct SmartPointerY {
    TESObjectREFRY* m_pObject;
};

extern "C" {
void FUN_14000ac90(const BSPointerHandleY* handle, SmartPointerY* out);
float FUN_14040f6f0(TESObjectREFRY* source, TESObjectREFRY* target, bool a3, bool a4, bool a5);
BSPointerHandleY* FUN_14072a210(PackageTargetY* target, BSPointerHandleY* out);
}

typedef bool (__fastcall* IsDeadFn)(TESObjectREFRY*, bool);
typedef void (__fastcall* DeleteThisFn)(BSHandleRefObjectY*);

extern "C" __int64 FUN_140f55a00(FleeContextY* ctx, const BSPointerHandleY* abRemove, unsigned char* outFlag)
{
    SmartPointerY spref;
    spref.m_pObject = nullptr;
    FUN_14000ac90(abRemove, &spref);
    TESObjectREFRY* object = spref.m_pObject;
    unsigned int flags = object ? object->iFormFlags : 0;

    if (object != nullptr
        && (((unsigned char)(flags >> 0xb) & 1) == 0)
        && !((IsDeadFn)object->vtable[0x600 / 8])(object, false))
    {
        TESObjectREFRY* refTarget = *ctx->targetRef;
        float distance = FUN_14040f6f0(object, refTarget, false, false, true);
        if (*ctx->bestDistance > distance)
        {
            *ctx->bestDistance = distance;
            *ctx->bestHandle = abRemove->iBits;
        }
    }
    else
    {
        PackageTargetY* target = ctx->holder->target;
        BSPointerHandleY targHandle;
        int matched = (target != nullptr
            && FUN_14072a210(target, &targHandle)->iBits == abRemove->iBits) ? 1 : 0;
        *ctx->wasRemoved |= (unsigned char)matched;
        FleeTargetHolderY* holder = ctx->holder;
        unsigned int* targetHandle = ctx->targetHandle;
        if (*targetHandle == holder->removedHandle)
            holder->removedHandle = 0;
        *outFlag = 1;
    }

    if (object != nullptr)
    {
        BSHandleRefObjectY* ref = &object->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((DeleteThisFn)ref->vtable[1])(ref);
    }
    return 1;
}
}   // namespace f4m_140f55a00
