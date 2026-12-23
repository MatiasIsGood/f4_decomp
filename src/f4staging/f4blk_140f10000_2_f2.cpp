// src/f4staging/f4blk_140f10000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f12080
namespace f4m_140f12080 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;

    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arRhs)
    {
        iBits = arRhs.iBits;
        return *this;
    }
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->iBits = 0; }
    BSPointerHandle(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; }
};

class TESObjectREFR
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef,
                                     bool abDisabled,
                                     bool abSameSpace,
                                     bool abDiffZHeight) const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class PlayerCharacter : public Actor
{
};

struct NearbyActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fDistanceSq;
};

extern PlayerCharacter* DAT_145aa4388;
extern unsigned int DAT_145ac8e80;
extern unsigned int DAT_145ac8e88[];
extern NearbyActor DAT_145ac8ef0[][64];

namespace ActorRelativeToPlayer
{
    // src: PC_PDB_2019 0x140f12080
    void Add(Actor* apActor);
}

void ActorRelativeToPlayer::Add(Actor* apActor)
{
    unsigned int uiCount = DAT_145ac8e88[1 - DAT_145ac8e80];
    if (apActor && apActor != DAT_145aa4388 && uiCount < 64)
    {
        float fDistanceSq = apActor->GetDistanceSqFromReference(DAT_145aa4388, false, false, true);
        NearbyActor* pEntry = DAT_145ac8ef0[1 - DAT_145ac8e80];
        unsigned int i = 0;
        for (; i < uiCount; ++i, ++pEntry)
        {
            if (fDistanceSq < pEntry->fDistanceSq)
                break;
        }
        if (i < uiCount)
        {
            unsigned int uiBytes = (uiCount - i) * sizeof(NearbyActor);
            memmove_s(pEntry + 1, uiBytes, pEntry, uiBytes);
        }
        pEntry->hActor = apActor->GetActorHandle();
        pEntry->fDistanceSq = fDistanceSq;
        ++DAT_145ac8e88[1 - DAT_145ac8e80];
    }
}
}   // namespace f4m_140f12080
