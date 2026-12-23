// src/f4staging/f4blk_141220000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141225020
namespace f4m_141225020 {
extern uint32_t DAT_145ada964, DAT_145ada960;
extern const char DAT_142d7ab98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t FUN_141225020() {
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        return DAT_145ada960 = FUN_14108a550(DAT_142d7ab98);
    }
    return DAT_145ada960;
}
}   // namespace f4m_141225020

// @f4 0x141225060
namespace f4m_141225060 {
extern uint32_t DAT_145ada984, DAT_145ada980;
extern const char DAT_142d7ac00[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t FUN_141225060() {
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        return DAT_145ada980 = FUN_14108a550(DAT_142d7ac00);
    }
    return DAT_145ada980;
}
}   // namespace f4m_141225060

// @f4 0x1412250a0
namespace f4m_1412250a0 {
extern uint32_t DAT_145ada97c, DAT_145ada978;
extern const char DAT_142d7abe8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t FUN_1412250a0() {
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        return DAT_145ada978 = FUN_14108a550(DAT_142d7abe8);
    }
    return DAT_145ada978;
}
}   // namespace f4m_1412250a0

// @f4 0x1412250e0
namespace f4m_1412250e0 {
extern uint32_t DAT_145ada974, DAT_145ada970;
extern const char DAT_142d7abc8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t FUN_1412250e0() {
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        return DAT_145ada970 = FUN_14108a550(DAT_142d7abc8);
    }
    return DAT_145ada970;
}
}   // namespace f4m_1412250e0

// @f4 0x141225120
namespace f4m_141225120 {
extern uint32_t DAT_145ada94c, DAT_145ada948;
extern const char DAT_142d7ab30[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t FUN_141225120() {
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        return DAT_145ada948 = FUN_14108a550(DAT_142d7ab30);
    }
    return DAT_145ada948;
}
}   // namespace f4m_141225120

// @f4 0x141225160
namespace f4m_141225160 {
extern uint32_t DAT_145ada96c, DAT_145ada968;
extern const char DAT_142d7abb0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t FUN_141225160() {
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        return DAT_145ada968 = FUN_14108a550(DAT_142d7abb0);
    }
    return DAT_145ada968;
}
}   // namespace f4m_141225160

// @f4 0x1412251a0
namespace f4m_1412251a0 {
extern uint32_t DAT_145ada944, DAT_145ada940;
extern const char DAT_142d7ab10[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t FUN_1412251a0() {
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        return DAT_145ada940 = FUN_14108a550(DAT_142d7ab10);
    }
    return DAT_145ada940;
}
}   // namespace f4m_1412251a0

// @f4 0x1412251e0
namespace f4m_1412251e0 {
extern uint32_t DAT_145ada95c, DAT_145ada958;
extern const char DAT_142d7ab78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t FUN_1412251e0() {
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        return DAT_145ada958 = FUN_14108a550(DAT_142d7ab78);
    }
    return DAT_145ada958;
}
}   // namespace f4m_1412251e0

// @f4 0x141225220
namespace f4m_141225220 {
extern uint32_t DAT_145ada954, DAT_145ada950;
extern const char DAT_142d7ab50[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t FUN_141225220() {
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        return DAT_145ada950 = FUN_14108a550(DAT_142d7ab50);
    }
    return DAT_145ada950;
}
}   // namespace f4m_141225220

// @f4 0x141225260
namespace f4m_141225260 {
extern unsigned int DAT_145ada9ac;
extern unsigned int DAT_145ada9a8;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFollow", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFollow()
{
    if (!(DAT_145ada9ac & 1))
    {
        DAT_145ada9ac |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFollow", 0, 0);
        DAT_145ada9a8 = crc;
    }
    return DAT_145ada9a8;
}
}   // namespace f4m_141225260

// @f4 0x1412252b0
namespace f4m_1412252b0 {
extern uint32_t DAT_145ada9b4, DAT_145ada9b0;
extern const char DAT_142d7ad70[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t FUN_1412252b0() {
    if (!(DAT_145ada9b4 & 1)) {
        DAT_145ada9b4 |= 1;
        return DAT_145ada9b0 = FUN_14108a550(DAT_142d7ad70);
    }
    return DAT_145ada9b0;
}
}   // namespace f4m_1412252b0

// @f4 0x141225320
namespace f4m_141225320 {
// src: reasoned name - lazily resolved goal-policy type ID for a combat navmesh search.
// The search object embeds its follow goal policy at offset 0x1d0.
struct CombatNavmeshSearch
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    void* followGoalPolicy; // +0x1d0
};

// Cached hash of "CombatPathingGoalPolicyFollow" and the one-time initialization flag.
extern uint32_t DAT_145ada9a8;
extern uint32_t DAT_145ada9ac;

// String hash: stores the hash of name into out and returns the number of characters consumed.
extern uint32_t FUN_141b10470(uint32_t* out, const char* name, int caseMode, uint32_t seed);

void* FUN_141225320(CombatNavmeshSearch* self, uint32_t policyId)
{
    uint32_t flags = DAT_145ada9ac;
    uint32_t hash;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        DAT_145ada9ac = flags;
        uint32_t value = 0;
        FUN_141b10470(&value, "CombatPathingGoalPolicyFollow", 0, 0);
        DAT_145ada9a8 = value;
        hash = value;
    }
    else
    {
        hash = DAT_145ada9a8;
    }

    if (hash == policyId && self != nullptr)
        return &self->followGoalPolicy;
    return nullptr;
}
}   // namespace f4m_141225320

// @f4 0x1412253a0
namespace f4m_1412253a0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d7ad20[];
extern uint32_t DAT_145ada9ac;
extern uint32_t DAT_145ada9a8;
}

void* FUN_1412253a0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada9ac & 1)) {
        DAT_145ada9ac |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d7ad20, 0, 0);
        val = tmp;
        DAT_145ada9a8 = val;
    } else {
        val = DAT_145ada9a8;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1412253a0

// @f4 0x141225ff0
namespace f4m_141225ff0 {
void FUN_141221990();

void FUN_141225ff0(void)
{
    FUN_141221990();
    return;
}
}   // namespace f4m_141225ff0
