#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "AIProcess.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"

// The description an area is built from: where to keep away from, that point's offset from the
// actor, its radius and its height above the point.  // src: reasoned
struct AvoidAreaData
{
    AvoidAreaData() {}

    NiPoint3 kPoint;                 // 0x00
    NiPoint3 kOffset;                // 0x0c
    float fRadius;                   // 0x18
    float fHeight;                   // 0x1c
    float fHeightOffset;             // 0x20
};

// One avoid area of an actor's high process.  // src: PDB 1.10.155
struct AvoidAreaStruct
{
    AvoidAreaData kData;             // 0x00
    float fTimeToExpire;             // 0x24
    TESObjectREFR* pRef;             // 0x28  the reference the area is centred on
    AvoidAreaStruct* pNext;          // 0x30  newest area of the chain
};

// The high level process data, of which this function only touches the avoid area chain.
//   // src: PDB 1.10.155
struct HighProcessData
{
    unsigned char pad_0000[0x2d0];
    AvoidAreaStruct* pAvoidAreas;    // 0x2d0  head of the chain, newest first
};

void FUN_1403f4c10(TESObjectREFR* apRef, bool abTargeted);                        // TESObjectREFR::SetTargeted  // src: PDB 1.10.155
void FUN_140d80c20(Actor* apActor, TESObjectREFR* apRef, float afTimeToExpire);   // Actor::InitiateAvoidPackage  // src: PDB 1.10.155
bool FUN_140daf800(Actor* apActor);                                              // Actor::IsPathing  // src: PDB 1.10.155

extern const float DAT_142c48d68;   // 3.4028235e38f, the expiry that never runs out

// AIProcess::AddAvoidPathingArea  // src: PC_PDB_2019 0x140e3a1e0
// Chains a new avoid area around aPoint in front of the actor's existing areas and starts the
// avoid package that walks the actor out of it. The area only expires on a timer when the actor
// is not already on its way somewhere.
void FUN_140e3a1e0(AIProcess* this_, Actor* apActor, NiPoint3 const& aPoint, float afRadius,
                   float afTimeToExpire, TESObjectREFR* apRef)
{
    if (this_->pHigh == nullptr)
        return;

    AvoidAreaStruct* pArea = static_cast<AvoidAreaStruct*>(MemoryManager::Instance().Allocate(sizeof(AvoidAreaStruct), 0, false));
    if (pArea != nullptr)
    {
        pArea->fTimeToExpire = FLT_MAX;
        pArea->pRef = nullptr;
        pArea->pNext = nullptr;
    }
    else
    {
        pArea = nullptr;
    }

    AvoidAreaData kData;
    kData.kPoint = aPoint;
    kData.fRadius = afRadius;
    kData.fHeight = 50.0f;
    kData.fHeightOffset = 0.0f;

    pArea->kData = kData;
    pArea->pRef = apRef;
    pArea->fTimeToExpire = afTimeToExpire;

    FUN_1403f4c10(apRef, true);

    pArea->pNext = this_->pHigh->pAvoidAreas;
    this_->pHigh->pAvoidAreas = pArea;

    float fExpire = 0.0f;
    if (afTimeToExpire != FLT_MAX && !FUN_140daf800(apActor))
        fExpire = afTimeToExpire;

    FUN_140d80c20(apActor, apRef, fExpire);
}
