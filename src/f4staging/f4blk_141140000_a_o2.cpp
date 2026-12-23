// src/f4staging/f4blk_141140000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14114a000
namespace f4m_14114a000 {
extern int DAT_145ad9640;
extern unsigned char DAT_145ad9638[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec600();

void* FUN_14114a000()
{
    if ((DAT_145ad9640 & 1) == 0)
    {
        DAT_145ad9640 = DAT_145ad9640 | 1;
        FUN_141b41d40(DAT_145ad9638, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec600);
    }
    return DAT_145ad9638;
}
}   // namespace f4m_14114a000

// @f4 0x14114a060
namespace f4m_14114a060 {
extern int DAT_145ad96d0;
extern unsigned char DAT_145ad96c8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec610();

void* FUN_14114a060()
{
    if ((DAT_145ad96d0 & 1) == 0)
    {
        DAT_145ad96d0 = DAT_145ad96d0 | 1;
        FUN_141b41d40(DAT_145ad96c8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec610);
    }
    return DAT_145ad96c8;
}
}   // namespace f4m_14114a060

// @f4 0x14114a0c0
namespace f4m_14114a0c0 {
extern int DAT_145ad9690;
extern unsigned char DAT_145ad9688[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec620();

void* FUN_14114a0c0()
{
    if ((DAT_145ad9690 & 1) == 0)
    {
        DAT_145ad9690 = DAT_145ad9690 | 1;
        FUN_141b41d40(DAT_145ad9688, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec620);
    }
    return DAT_145ad9688;
}
}   // namespace f4m_14114a0c0

// @f4 0x14114a120
namespace f4m_14114a120 {
extern int DAT_145ad96c0;
extern unsigned char DAT_145ad96b8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec630();

void* FUN_14114a120()
{
    if ((DAT_145ad96c0 & 1) == 0)
    {
        DAT_145ad96c0 = DAT_145ad96c0 | 1;
        FUN_141b41d40(DAT_145ad96b8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec630);
    }
    return DAT_145ad96b8;
}
}   // namespace f4m_14114a120

// @f4 0x14114a180
namespace f4m_14114a180 {
extern int DAT_145ad9600;
extern unsigned char DAT_145ad95f8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec640();

void* FUN_14114a180()
{
    if ((DAT_145ad9600 & 1) == 0)
    {
        DAT_145ad9600 = DAT_145ad9600 | 1;
        FUN_141b41d40(DAT_145ad95f8, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec640);
    }
    return DAT_145ad95f8;
}
}   // namespace f4m_14114a180

// @f4 0x14114a1e0
namespace f4m_14114a1e0 {
extern int DAT_145ad9670;
extern unsigned char DAT_145ad9668[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec650();

void* FUN_14114a1e0()
{
    if ((DAT_145ad9670 & 1) == 0)
    {
        DAT_145ad9670 = DAT_145ad9670 | 1;
        FUN_141b41d40(DAT_145ad9668, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec650);
    }
    return DAT_145ad9668;
}
}   // namespace f4m_14114a1e0

// @f4 0x14114a240
namespace f4m_14114a240 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad95ac;
extern uint32_t DAT_145ad95a8;
extern uint32_t DAT_145ad9594;
extern uint32_t DAT_145ad9590;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_14114a240()
{
    if (!(DAT_145ad95ac & 1)) {
        DAT_145ad95ac |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad9594 & 1)) {
            DAT_145ad9594 |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFlee", 0, 0);
            DAT_145ad9590 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9590;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad95a8 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad95a8;
}
}   // namespace f4m_14114a240

// @f4 0x14114a320
namespace f4m_14114a320 {
extern uint32_t DAT_145ad95c4;
extern uint32_t DAT_145ad95c0;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14114a240();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14114a320()
{
    if ((DAT_145ad95c4 & 1) == 0) {
        DAT_145ad95c4 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14114a240() ^ FUN_140872020() ^ base;
        DAT_145ad95c0 = id;
        return id;
    }
    return DAT_145ad95c0;
}
}   // namespace f4m_14114a320

// @f4 0x14114a3b0
namespace f4m_14114a3b0 {
extern uint32_t DAT_145ad95bc;
extern uint32_t DAT_145ad95b8;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14114a240();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14114a3b0()
{
    if ((DAT_145ad95bc & 1) == 0) {
        DAT_145ad95bc |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14114a240() ^ FUN_1408720a0() ^ base;
        DAT_145ad95b8 = id;
        return id;
    }
    return DAT_145ad95b8;
}
}   // namespace f4m_14114a3b0

// @f4 0x14114a440
namespace f4m_14114a440 {
extern uint32_t DAT_145ad95b4;
extern uint32_t DAT_145ad95b0;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14114a240();

inline uint32_t GetCoveredPathId()
{
    uint32_t id;
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        id = FUN_14108a550("CombatCoveredPath");
        DAT_145a59524 = id;
    } else {
        id = DAT_145a59524;
    }
    return id;
}

inline uint32_t GetNoDestinationId()
{
    uint32_t id;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        id = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = id;
    } else {
        id = DAT_145a5ce30;
    }
    return id;
}

uint32_t FUN_14114a440()
{
    if (!(DAT_145ad95b4 & 1)) {
        DAT_145ad95b4 |= 1;
        uint32_t pathId = GetCoveredPathId();
        uint32_t destinationId = GetNoDestinationId();
        return DAT_145ad95b0 = FUN_14114a240() ^ destinationId ^ pathId;
    }
    return DAT_145ad95b0;
}
}   // namespace f4m_14114a440

// @f4 0x14114a4f0
namespace f4m_14114a4f0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad95a0;
extern uint32_t DAT_145ad95a4;

uint32_t FUN_14114a240();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14114a4f0()
{
    if ((DAT_145ad95a4 & 1) == 0) {
        DAT_145ad95a4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad95a0 = FUN_14114a240() ^ value2 ^ value;
    }
    return DAT_145ad95a0;
}
}   // namespace f4m_14114a4f0

// @f4 0x14114a5a0
namespace f4m_14114a5a0 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad959c;
extern uint32_t DAT_145ad9598;
extern uint32_t DAT_145ad9594;
extern uint32_t DAT_145ad9590;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d6e1b8[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ad9594 & 1)) {
        DAT_145ad9594 |= 1;
        DAT_145ad9590 = StringHash(DAT_142d6e1b8);
    }
    return DAT_145ad9590;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_14114a5a0()
{
    if (!(DAT_145ad959c & 1)) {
        DAT_145ad959c |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad9598 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad9598;
}
}   // namespace f4m_14114a5a0

// @f4 0x14114a6b0
namespace f4m_14114a6b0 {
extern unsigned int DAT_145ad9594;
extern unsigned int DAT_145ad9590;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFlee", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFlee()
{
    if (!(DAT_145ad9594 & 1))
    {
        DAT_145ad9594 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFlee", 0, 0);
        DAT_145ad9590 = crc;
    }
    return DAT_145ad9590;
}
}   // namespace f4m_14114a6b0

// @f4 0x14114a7d0
namespace f4m_14114a7d0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6e1b8[];
extern uint32_t DAT_145ad9594;
extern uint32_t DAT_145ad9590;
}

void* FUN_14114a7d0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad9594 & 1)) {
        DAT_145ad9594 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6e1b8, 0, 0);
        val = tmp;
        DAT_145ad9590 = val;
    } else {
        val = DAT_145ad9590;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_14114a7d0

// @f4 0x14114a850
namespace f4m_14114a850 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6e1b8[];
extern uint32_t DAT_145ad9594;
extern uint32_t DAT_145ad9590;
}

void* FUN_14114a850(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad9594 & 1)) {
        DAT_145ad9594 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6e1b8, 0, 0);
        val = tmp;
        DAT_145ad9590 = val;
    } else {
        val = DAT_145ad9590;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_14114a850

// @f4 0x14114a8e0
namespace f4m_14114a8e0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_14114d0e0();

int FUN_14114a8e0()
{
    Object* obj = FUN_14114d0e0();
    return obj->field;
}
}   // namespace f4m_14114a8e0
