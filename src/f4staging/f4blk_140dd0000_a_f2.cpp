// src/f4staging/f4blk_140dd0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dda3f0
namespace f4m_140dda3f0 {
// src: PC_PDB_2019 0x140dda3f0
namespace {

extern float DAT_14371c488;

struct HandleRefObject {
    void** vtable;
    long refCount;
};
struct SubObject { void** vtable; };
struct Actor {
    unsigned char pad00[0x20];
    HandleRefObject refObject;   // vtable +0x20, refCount +0x28
    unsigned char pad30[0x20];
    SubObject factions;          // +0x50
    unsigned char pad58[0x3e4];
    unsigned int flags43c;
};
struct NiPointerActor { Actor* ptr; };
struct BGSDefaultObjectManager { unsigned char pad00[0x660]; void* horseForm; };
struct Visitor { Actor* pActor; Actor* pHorse; bool bSteal; };
struct ProcessLists {
    unsigned char pad00[0x40];
    unsigned int* handles;
    unsigned char pad48[8];
    unsigned int count;
};

extern "C" {
bool FUN_140023740(unsigned int* handle, NiPointerActor* out);
BGSDefaultObjectManager* FUN_14006b2a0();
float FUN_14040f6f0(const void* self, const void* other, bool a, bool b, bool c);
bool FUN_14047f770(const void* self, const void* other, bool a, bool b);
bool FUN_1404de3d0(const void* self);
}

inline bool IsInFaction(SubObject* self, void* form, bool check)
{
    return ((bool (__fastcall *)(SubObject*, void*, bool))self->vtable[1])(self, form, check);
}

} // namespace

// src: PC_PDB_2019 0x140dda3f0
void FUN_140dda3f0(ProcessLists* self, Visitor* visitor)
{
    bool bResult = true;
    unsigned int index = 0;
    if (index >= self->count)
        return;
    do
    {
        if (!bResult)
            break;
        bResult = true;
        unsigned int raw = self->handles[index];
        unsigned int handle = raw;
        NiPointerActor candidate;
        candidate.ptr = nullptr;
        FUN_140023740(&handle, &candidate);
        Actor* pCandidate = candidate.ptr;
        if (pCandidate)
        {
            Actor* pActor = pCandidate;
            BGSDefaultObjectManager* manager = FUN_14006b2a0();
            if (IsInFaction(&pActor->factions, manager->horseForm, false))
            {
                if (!FUN_1404de3d0(pActor))
                {
                    float fLimit = DAT_14371c488;
                    float fDistanceSq = FUN_14040f6f0(pActor, visitor->pActor, false, false, bResult);
                    if (fDistanceSq <= fLimit * fLimit)
                    {
                        if (!((unsigned char)(pActor->flags43c >> 3) & (unsigned char)bResult))
                        {
                            if (visitor->bSteal || FUN_14047f770(pActor, visitor->pActor, bResult, bResult))
                            {
                                visitor->pHorse = pCandidate;
                                bResult = false;
                            }
                        }
                    }
                }
            }
            HandleRefObject* ref = &pActor->refObject;
            long remaining = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                ((void (__fastcall *)(HandleRefObject*))ref->vtable[1])(ref);
        }
        ++index;
    } while (index < self->count);
}
}   // namespace f4m_140dda3f0
