// src/f4staging/f4blk_140e90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"

// @f4 0x140e9e7a0
namespace f4m_140e9e7a0 {

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
public:
    void UpdateFreeCamera();
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

class NiLight;
class PlayerCharacter : public Actor
{
public:
    void UpdateFreeCamera(float afDelta, bool abFreezeTime);
    void PlayerSleep();
    NiLight*& PipboyLight()
    {
        return *reinterpret_cast<NiLight**>(reinterpret_cast<char*>(this) + 0xC48);
    }
    bool SleepRequested() const
    {
        return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0xDFD) & 4) != 0;
    }
};

extern PlayerCamera* DAT_1458ceb28;
extern PlayerCharacter* DAT_145aa4388;

struct EquippedItemUpdate
{
    float* deltaTime;
    PlayerCharacter* player;
};

extern void FUN_140e37930(AIProcess*, Actor*); // RandomlyPlaySpecialIdles
extern void FUN_140e2a670(AIProcess*, Actor&); // ClearCurrentPackage
extern TESPackage* FUN_140e72bb0(AIProcess*); // GetRunOncePackage
extern void FUN_140e72c50(AIProcess*, Actor&); // ClearRunOncePackage
extern void FUN_1403edee0(TESObjectREFR*, bool); // SetNoCollision
extern void FUN_140d7b020(Actor*, float); // Actor::Update
extern void FUN_140ecf980(AIProcess*, unsigned char, EquippedItemUpdate***); // ForEachEquippedItem
extern void FUN_140e38070(AIProcess*); // CheckForExpiredDetectionEvent
extern void FUN_140e76a60(AIProcess*, Actor*, bool); // CalculateLightValue

// src: PC_PDB_2019 0x140e9e7a0
void PlayerCharacter::UpdateFreeCamera(float afDelta, bool abFreezeTime)
{
    MemoryContextScope context(0x66);
    PipboyLight() = nullptr;
    DAT_1458ceb28->UpdateFreeCamera();

    if (!abFreezeTime)
    {
        if (DAT_1458ceb28->IsFreeRotation())
            FUN_140e37930(pCurrentProcess, this);

        if (DAT_145aa4388->pCurrentProcess->CurrentPackage.pPackage)
            FUN_140e2a670(DAT_145aa4388->pCurrentProcess, *DAT_145aa4388);

        if (FUN_140e72bb0(DAT_145aa4388->pCurrentProcess))
            FUN_140e72c50(DAT_145aa4388->pCurrentProcess, *DAT_145aa4388);

        if (SleepRequested())
            PlayerSleep();

        FUN_1403edee0(this, false);
        FUN_140d7b020(this, afDelta);
        EquippedItemUpdate update = { &afDelta, this };
        EquippedItemUpdate* action = &update;
        EquippedItemUpdate** callback = &action;
        FUN_140ecf980(pCurrentProcess, 0x2b, &callback);
        FUN_140e38070(pCurrentProcess);
        FUN_140e76a60(pCurrentProcess, this, false);
    }
}
}   // namespace f4m_140e9e7a0
