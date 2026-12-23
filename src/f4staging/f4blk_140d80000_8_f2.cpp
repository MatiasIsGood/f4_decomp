// src/f4staging/f4blk_140d80000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140d888c0
namespace f4m_140d888c0 {
enum FALLOUT_BEHAVIORS { kTalk = 1 };
enum SIT_SLEEP_STATE { kNormal = 0, kSitting = 3 };

class ActorState
{
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return vtable->getSitSleepState(this); }

private:
    struct VTable
    {
        void* precedingMethods[0x120 / sizeof(void*)];
        SIT_SLEEP_STATE (*getSitSleepState)(const ActorState*);
    };
    const VTable* vtable;
    uint32_t stateFlags[2];
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cellFlags & kInterior) != 0; }

private:
    enum { kInterior = 1 };
    char precedingFlags[0x40];
    uint8_t cellFlags;
};

class TESObjectREFR
{
public:
    TESObjectCELL* GetParentCell() const { return parentCell; }
    float GetPositionZ() const { return position.z; }

private:
    char precedingParentCell[0xb8];
    TESObjectCELL* parentCell;
    char precedingPosition[0xd0 - 0xc0];
    NiPoint3 position;
    char followingPosition[0x110 - 0xdc];
};

class TESPackage
{
public:
    bool IsInterruptPackage();
    bool IsDialoguePackage() const { return packageType == kDialogue; }

private:
    enum { kDialogue = 0x1c };
    char precedingPackageType[0x24];
    uint8_t packageType;
};

class AIProcess
{
public:
    bool GetGreetingFlag() const;
    float GetAwarePlayerTimer() const;

    TESPackage* GetProcessPackage() const { return currentPackage; }

private:
    char precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldTalkTo(TESObjectREFR* target);
    bool ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS behavior);

private:
    bool AllowsConversation() const { return (uiFlags >> 13 & 1) != 0; }

    char precedingActorState[0x128 - 0x110];
    ActorState actorState;
    char precedingCurrentProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    char precedingFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140d888c0
bool Actor::ShouldTalkTo(TESObjectREFR* target)
{
    bool shouldTalk = false;
    if (pCurrentProcess && AllowsConversation() && !pCurrentProcess->GetGreetingFlag()) {
        TESObjectCELL* cell = GetParentCell();
        if (cell && !(cell->IsInterior() && fabsf(GetPositionZ() - target->GetPositionZ()) >= 90.0f)) {
            TESPackage* package = pCurrentProcess->GetProcessPackage();
            if (package && !ShouldSkipFallOutBehavior(kTalk)) {
                const SIT_SLEEP_STATE state = actorState.GetSitSleepState();
                if ((state == kSitting || state == kNormal) &&
                    (package->IsDialoguePackage() || !package->IsInterruptPackage()) &&
                    !(pCurrentProcess->GetAwarePlayerTimer() > 0.0f))
                    shouldTalk = true;
            }
        }
    }
    return shouldTalk;
}
}   // namespace f4m_140d888c0
