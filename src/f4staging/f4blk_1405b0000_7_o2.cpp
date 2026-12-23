// src/f4staging/f4blk_1405b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405b74a0
namespace f4m_1405b74a0 {
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

enum COMMAND_REFUSAL_TYPE { kAllowCommand = 0, kRefuseActorTarget = 1, kRefuseCrime = 3 };
enum FIGHT_REACTION { kAlly = 2, kFriend = 3 };
enum DIALOGUE_TYPE { kFavor = 4 };
enum DIALOGUE_SUBTYPE { kFavorRefusal = 0x14, kFavorMoralRefusal = 0x16 };

class AIProcess {
public:
    bool ProcessGreet(Actor* actor, DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* target,
                      BGSDialogueBranch* branch, bool force, bool allowCombat, bool command, bool forceSubtitle);
    void SetPCapLineFired(bool fired);
};

class TESObjectREFR {
public:
    bool IsDead(bool includeDying) const { return vtable->isDead(this, includeDying); }

private:
    struct VTable {
        const void* precedingEntries[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
    unsigned char referenceData[0x110 - sizeof(void*)];
};

class Actor : public TESObjectREFR {
public:
    FIGHT_REACTION GetFactionFightReaction(Actor* target);
    TESFaction* GetCrimeTrackingFaction() const;
    bool IsMount() const { return (uiFlags >> 1 & 1) != 0; }

private:
    unsigned char beforeCurrentProcess[0x300 - 0x110];

public:
    AIProcess* pCurrentProcess;

private:
    unsigned char beforeFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* DAT_145aa4388;

class TESNPC {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* commandedActor, bool crime, TESObjectREFR* target,
                                                 float crimeAmount) const;
};

// src: PC_PDB_2019 0x1405b74a0
COMMAND_REFUSAL_TYPE TESNPC::CalculateDoFavor(Actor* commandedActor, bool, TESObjectREFR* target,
                                             float crimeAmount) const {
    if (target && !target->IsDead(true) && !static_cast<Actor*>(target)->IsMount()) {
        Actor* targetActor = static_cast<Actor*>(target);
        const FIGHT_REACTION reaction = commandedActor->GetFactionFightReaction(targetActor);
        if (reaction == kAlly || reaction == kFriend) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorRefusal, DAT_145aa4388,
                                                          nullptr, false, false, true, false);
            commandedActor->pCurrentProcess->SetPCapLineFired(false);
            return kRefuseActorTarget;
        }
        if (targetActor->GetCrimeTrackingFaction() && crimeAmount > 0.0f) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorMoralRefusal, DAT_145aa4388,
                                                          nullptr, false, false, true, false);
            return kRefuseCrime;
        }
    }
    return kAllowCommand;
}
}   // namespace f4m_1405b74a0

// @f4 0x1405b75e0
namespace f4m_1405b75e0 {
// addr: 0x1405b75e0
// src: public symbol PC_PDB_2019 0x1405b75e0

struct BSFixedStringCS_1405b75e0 {
    const char* data;
};

struct Entry_1405b75e0 {
    uint64_t key;
    BSFixedStringCS_1405b75e0 value;
    Entry_1405b75e0* next;
};

struct ValueSlot_1405b75e0 {
    BSFixedStringCS_1405b75e0 value;
    Entry_1405b75e0* next;
    uint64_t key;
};

extern Entry_1405b75e0* DAT_1437153c0;
extern uint64_t DAT_1437153a4;
extern uint32_t DAT_1437153ac;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void FUN_14032c700(const void* key, void* value);
extern "C" void FUN_141b0f450(void* pool, int* initState);
extern "C" void FUN_141b0f2e0(void* pool, void* block, bool aligned);
extern "C" void FUN_141b427e0(BSFixedStringCS_1405b75e0* str);

void FUN_1405b75e0()
{
    Entry_1405b75e0* entries = DAT_1437153c0;
    if (entries) {
        uint32_t count = (uint32_t)DAT_1437153a4;
        if (count) {
            ValueSlot_1405b75e0* slot = (ValueSlot_1405b75e0*)&entries->value;
            do {
                --count;
                if (slot->next) {
                    FUN_14032c700(entries, slot);
                    slot->next = 0;
                    FUN_141b427e0(&slot->value);
                }
                ++entries;
                ++slot;
            } while (count);
            entries = DAT_1437153c0;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entries, false);
        DAT_1437153c0 = 0;
    }
    DAT_1437153a4 = 0;
    DAT_1437153ac = 0;
}
}   // namespace f4m_1405b75e0
