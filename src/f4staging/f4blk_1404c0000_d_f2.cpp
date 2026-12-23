// src/f4staging/f4blk_1404c0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404cd880
namespace f4m_1404cd880 {
class TESObjectREFR;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 2 of the faction's flag word.
inline bool FactionFlag2(const void* faction)
{
    return ((FactionFlags(faction) >> 2) & 1) != 0;
}

// Condition: 1 if the player is expelled from the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCExpelledConditionFunction, 0x005a20d0)
bool Script_GetPCExpelledConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag2(pFaction))
        afReturnValue = 1.0f;
    if (DAT_146a8c830) {
        if (afReturnValue != 0.0f)
            FUN_141262e90(DAT_1458e0ae0, "PC is expelled.");
        else
            FUN_141262e90(DAT_1458e0ae0, "PC is not expelled.");
    }
    return true;
}
}   // namespace f4m_1404cd880

// @f4 0x1404cd8f0
namespace f4m_1404cd8f0 {
class TESObjectREFR;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 5 of the faction's flag word: the player murdered a member.
inline bool FactionFlag5(const void* faction)
{
    return ((FactionFlags(faction) >> 5) & 1) != 0;
}

// Condition: 1 if the player murdered a member of the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCFactionMurderConditionFunction, 0x005a2150)
bool Script_GetPCFactionMurderConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag5(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (DAT_146a8c830) {
        if (afReturnValue != 0.0f) {
            FUN_141262e90(DAT_1458e0ae0, "PC murdered a faction member.");
        } else {
            FUN_141262e90(DAT_1458e0ae0, "PC did not Murder a faction member.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd8f0

// @f4 0x1404cd960
namespace f4m_1404cd960 {
class TESObjectREFR;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
class TESFaction;

bool FUN_1405a5510(TESFaction* faction);

// Condition: 1 if the player is an enemy of the faction in the first parameter, else 0.
// src: New Vegas twin (GetPCIsEnemyOfFaction, 0x005a21f0)
bool GetPCIsEnemyOfFaction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESFaction* pFaction = static_cast<TESFaction*>(apParam1);
    if (pFaction && FUN_1405a5510(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (DAT_146a8c830) {
        if (afReturnValue != 0.0f) {
            FUN_141262e90(DAT_1458e0ae0, "PC Is an Enemy of the faction.");
        } else {
            FUN_141262e90(DAT_1458e0ae0, "PC is not an enemy of this faction.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd960

// @f4 0x1404cd9e0
namespace f4m_1404cd9e0 {
struct FactionCrimeState
{
    uint8_t factionData[0x58];
    uint32_t crimeFlags;
};

struct ConditionLog;
extern ConditionLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141262e90(ConditionLog* log, const char* format, ...);

bool FUN_1404cd9e0(const void* subject, const FactionCrimeState* faction,
                   const void* context, float* result)
{
    *result = 0.0f;
    if (faction && ((static_cast<uint8_t>(faction->crimeFlags >> 4) & 1) == 1))
    {
        *result = 1.0f;
    }
    if (DAT_146a8c830)
    {
        ConditionLog* log = DAT_1458e0ae0;
        if (0.0f != *result)
        {
            FUN_141262e90(log, "PC attacked a faction member.");
        }
        else
        {
            FUN_141262e90(log, "PC did not attack a faction member.");
        }
    }
    return true;
}
}   // namespace f4m_1404cd9e0
