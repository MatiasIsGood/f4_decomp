#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int DAT_1438cce04;    // the null handle bits

enum PROCESS_TYPE { kHigh = 0, kMiddleHigh = 1, kMiddleLow = 2, kLow = 3 };

// src: PC_PDB_2019 (class key); only what this function needs
class AIProcess {
public:
    int GetProcessLevel() const { return ucProcessLevel; }
    PROCESS_TYPE GetLevel() const { return static_cast<PROCESS_TYPE>(ucProcessLevel); }

    char acUnknown000[0xdf];
    unsigned char ucProcessLevel;     // 0xdf
};

ObjectRefHandle* FUN_140411410(TESObjectREFR* apRef, ObjectRefHandle* apResult);                 // TESObjectREFR::GetHandle (returns by value)
void FUN_140e77e90(AIProcess* apProcess, Actor& arActor, const ObjectRefHandle* apFurniture);     // AIProcess::SetFurniture (handle by value; it has a copy ctor)
unsigned int* FUN_140e75370(AIProcess* apProcess, unsigned int* apResult);                       // AIProcess::GetOccupiedFurniture
bool FUN_140e75840(AIProcess* apProcess, Actor& arActor, bool abFlag);                           // AIProcess::CalculateFurnitureEntryPointandAnimation
unsigned int FUN_140e75750(const AIProcess* apProcess);                                          // AIProcess::GetFurnitureIndex
bool FUN_14047c180(TESObjectREFR* apRef, unsigned int auiIndex, Actor* apActor, bool abReserve, bool abFlag);  // TESObjectREFR::SetMarkerReserved
void FUN_140e6fbc0(AIProcess* apProcess, Actor& arActor, int aeSitSleepState);                   // AIProcess::ClearFurniture

// src: PC_PDB_2019 0x140d79b80
// Actor::ReserveFurniture (Actor.h does not declare it)
bool FUN_140d79b80(Actor* apActor, TESObjectREFR* apFurniture)
{
    bool bResult = false;
    int iLevel = apActor->pCurrentProcess ? apActor->pCurrentProcess->GetProcessLevel() : 0;
    if (iLevel <= 1) {
        ObjectRefHandle kHandle;
        FUN_140e77e90(apActor->pCurrentProcess, *apActor, FUN_140411410(apFurniture, &kHandle));
        if (*FUN_140e75370(apActor->pCurrentProcess, &kHandle.iBits) != DAT_1438cce04
            && FUN_140e75840(apActor->pCurrentProcess, *apActor, false)) {
            bResult = FUN_14047c180(apFurniture, FUN_140e75750(apActor->pCurrentProcess), apActor, true, false);
            if (!bResult)
                FUN_140e6fbc0(apActor->pCurrentProcess, *apActor, 9);
        }
    }
    return bResult;
}
