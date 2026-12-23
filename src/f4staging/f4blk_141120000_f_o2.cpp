// src/f4staging/f4blk_141120000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14112f000
namespace f4m_14112f000 {
extern int DAT_145ad9428;
extern unsigned char DAT_145ad9420[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3c0();

void* FUN_14112f000()
{
    if ((DAT_145ad9428 & 1) == 0)
    {
        DAT_145ad9428 = DAT_145ad9428 | 1;
        FUN_141b41d40(DAT_145ad9420, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3c0);
    }
    return DAT_145ad9420;
}
}   // namespace f4m_14112f000

// @f4 0x14112f060
namespace f4m_14112f060 {
extern int DAT_145ad9478;
extern unsigned char DAT_145ad9470[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bec3d0();

void* FUN_14112f060()
{
    if ((DAT_145ad9478 & 1) == 0)
    {
        DAT_145ad9478 = DAT_145ad9478 | 1;
        FUN_141b41d40(DAT_145ad9470, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bec3d0);
    }
    return DAT_145ad9470;
}
}   // namespace f4m_14112f060

// @f4 0x14112f0c0
namespace f4m_14112f0c0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad9404;
extern uint32_t DAT_145ad9400;
extern uint32_t DAT_145ad9384;
extern uint32_t DAT_145ad9380;
extern uint32_t DAT_145ad938c;
extern uint32_t DAT_145ad9388;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract)
uint32_t GetCombatPathRequestGenericTypeId_14112f0c0()
{
    if (!(DAT_145ad9404 & 1)) {
        DAT_145ad9404 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad9384 & 1)) {
            DAT_145ad9384 |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyDistract", 0, 0);
            DAT_145ad9380 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9380;
        if (!(DAT_145ad938c & 1)) {
            DAT_145ad938c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyDistract", 0, 0);
            DAT_145ad9388 = searchHash;
        }
        uint32_t searchPolicy = DAT_145ad9388;
        DAT_145ad9400 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad9400;
}
}   // namespace f4m_14112f0c0

// @f4 0x14112f1a0
namespace f4m_14112f1a0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad93b4;
extern uint32_t DAT_145ad93b0;
extern uint32_t DAT_145ad936c;
extern uint32_t DAT_145ad9368;
extern uint32_t DAT_145ad9374;
extern uint32_t DAT_145ad9370;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank)
uint32_t GetCombatPathRequestGenericTypeId_14112f1a0()
{
    if (!(DAT_145ad93b4 & 1)) {
        DAT_145ad93b4 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad936c & 1)) {
            DAT_145ad936c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFlank", 0, 0);
            DAT_145ad9368 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9368;
        if (!(DAT_145ad9374 & 1)) {
            DAT_145ad9374 |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyFlank", 0, 0);
            DAT_145ad9370 = searchHash;
        }
        uint32_t searchPolicy = DAT_145ad9370;
        DAT_145ad93b0 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad93b0;
}
}   // namespace f4m_14112f1a0

// @f4 0x14112f280
namespace f4m_14112f280 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad93dc;
extern uint32_t DAT_145ad93d8;
extern uint32_t DAT_145ad937c;
extern uint32_t DAT_145ad9378;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_14112f280()
{
    if (!(DAT_145ad93dc & 1)) {
        DAT_145ad93dc |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad937c & 1)) {
            DAT_145ad937c |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFlankDistant", 0, 0);
            DAT_145ad9378 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad9378;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad93d8 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad93d8;
}
}   // namespace f4m_14112f280

// @f4 0x14112f360
namespace f4m_14112f360 {
extern uint32_t DAT_145ad941c;
extern uint32_t DAT_145ad9418;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f0c0();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f360()
{
    if ((DAT_145ad941c & 1) == 0) {
        DAT_145ad941c |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14112f0c0() ^ FUN_140872020() ^ base;
        DAT_145ad9418 = id;
        return id;
    }
    return DAT_145ad9418;
}
}   // namespace f4m_14112f360

// @f4 0x14112f3f0
namespace f4m_14112f3f0 {
extern uint32_t DAT_145ad93cc;
extern uint32_t DAT_145ad93c8;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f1a0();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f3f0()
{
    if ((DAT_145ad93cc & 1) == 0) {
        DAT_145ad93cc |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14112f1a0() ^ FUN_140872020() ^ base;
        DAT_145ad93c8 = id;
        return id;
    }
    return DAT_145ad93c8;
}
}   // namespace f4m_14112f3f0

// @f4 0x14112f480
namespace f4m_14112f480 {
extern uint32_t DAT_145ad93f4;
extern uint32_t DAT_145ad93f0;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f280();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f480()
{
    if ((DAT_145ad93f4 & 1) == 0) {
        DAT_145ad93f4 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_14112f280() ^ FUN_140872020() ^ base;
        DAT_145ad93f0 = id;
        return id;
    }
    return DAT_145ad93f0;
}
}   // namespace f4m_14112f480

// @f4 0x14112f510
namespace f4m_14112f510 {
extern uint32_t DAT_145ad9414;
extern uint32_t DAT_145ad9410;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f0c0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f510()
{
    if ((DAT_145ad9414 & 1) == 0) {
        DAT_145ad9414 |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14112f0c0() ^ FUN_1408720a0() ^ base;
        DAT_145ad9410 = id;
        return id;
    }
    return DAT_145ad9410;
}
}   // namespace f4m_14112f510

// @f4 0x14112f5a0
namespace f4m_14112f5a0 {
extern uint32_t DAT_145ad93c4;
extern uint32_t DAT_145ad93c0;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f1a0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f5a0()
{
    if ((DAT_145ad93c4 & 1) == 0) {
        DAT_145ad93c4 |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_14112f1a0() ^ FUN_1408720a0() ^ base;
        DAT_145ad93c0 = id;
        return id;
    }
    return DAT_145ad93c0;
}
}   // namespace f4m_14112f5a0

// @f4 0x14112f630
namespace f4m_14112f630 {
extern uint32_t DAT_145ad93ec;
extern uint32_t DAT_145ad93e8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14112f280();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14112f630()
{
    if ((DAT_145ad93ec & 1) == 0) {
        DAT_145ad93ec |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_14112f280() ^ FUN_1408720a0() ^ base;
        DAT_145ad93e8 = id;
        return id;
    }
    return DAT_145ad93e8;
}
}   // namespace f4m_14112f630

// @f4 0x14112f6c0
namespace f4m_14112f6c0 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad9408;
extern uint32_t DAT_145ad940c;

uint32_t FUN_14112f0c0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14112f6c0()
{
    if ((DAT_145ad940c & 1) == 0) {
        DAT_145ad940c |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145ad9408 = FUN_14112f0c0() ^ value2 ^ value;
    }
    return DAT_145ad9408;
}
}   // namespace f4m_14112f6c0

// @f4 0x14112f770
namespace f4m_14112f770 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad93b8;
extern uint32_t DAT_145ad93bc;

uint32_t FUN_14112f1a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14112f770()
{
    if ((DAT_145ad93bc & 1) == 0) {
        DAT_145ad93bc |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145ad93b8 = FUN_14112f1a0() ^ value2 ^ value;
    }
    return DAT_145ad93b8;
}
}   // namespace f4m_14112f770

// @f4 0x14112f820
namespace f4m_14112f820 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad93e0;
extern uint32_t DAT_145ad93e4;

uint32_t FUN_14112f280();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14112f820()
{
    if ((DAT_145ad93e4 & 1) == 0) {
        DAT_145ad93e4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad93e0 = FUN_14112f280() ^ value2 ^ value;
    }
    return DAT_145ad93e0;
}
}   // namespace f4m_14112f820

// @f4 0x14112f8d0
namespace f4m_14112f8d0 {
// Lazy, one-time computation of a cached value: the guard words keep bit 0 set once
// their companion value has been initialised. FUN_14112f8d0 has no proven name.
extern "C" {
extern uint32_t DAT_145ad93fc;  // guard for the combined value
extern uint32_t DAT_145ad93f8;  // cached combined value
extern uint32_t DAT_145a594f4;  // guard for the CombatPath id
extern uint32_t DAT_145a594f0;  // cached CombatPath id
extern uint32_t DAT_145a59504;  // guard for the CombatPathDestinationActor id
extern uint32_t DAT_145a59500;  // cached CombatPathDestinationActor id
extern int FUN_14108a550(const char* name);
extern int FUN_14112f0c0();
}

int FUN_14112f8d0() {
    const uint32_t guard = DAT_145ad93fc;
    if ((guard & 1u) == 0) {
        DAT_145ad93fc = guard | 1u;

        int pathId;
        const uint32_t pathGuard = DAT_145a594f4;
        if ((pathGuard & 1u) == 0) {
            DAT_145a594f4 = pathGuard | 1u;
            pathId = FUN_14108a550("CombatPath");
            DAT_145a594f0 = pathId;
        } else {
            pathId = DAT_145a594f0;
        }

        int destId;
        const uint32_t destGuard = DAT_145a59504;
        if ((destGuard & 1u) == 0) {
            DAT_145a59504 = destGuard | 1u;
            destId = FUN_14108a550("CombatPathDestinationActor");
            DAT_145a59500 = destId;
        } else {
            destId = DAT_145a59500;
        }

        const int combined = FUN_14112f0c0() ^ pathId ^ destId;
        DAT_145ad93f8 = combined;
        return combined;
    }
    return DAT_145ad93f8;
}
}   // namespace f4m_14112f8d0

// @f4 0x14112f980
namespace f4m_14112f980 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad93a8;
extern uint32_t DAT_145ad93ac;

uint32_t FUN_14112f1a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14112f980()
{
    if ((DAT_145ad93ac & 1) == 0) {
        DAT_145ad93ac |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145ad93a8 = FUN_14112f1a0() ^ value2 ^ value;
    }
    return DAT_145ad93a8;
}
}   // namespace f4m_14112f980

// @f4 0x14112fa30
namespace f4m_14112fa30 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad93d0;
extern uint32_t DAT_145ad93d4;

uint32_t FUN_14112f280();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14112fa30()
{
    if ((DAT_145ad93d4 & 1) == 0) {
        DAT_145ad93d4 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ad93d0 = FUN_14112f280() ^ value2 ^ value;
    }
    return DAT_145ad93d0;
}
}   // namespace f4m_14112fa30

// @f4 0x14112fae0
namespace f4m_14112fae0 {
extern "C" {
    extern uint32_t DAT_145ad93a4;
    extern uint32_t DAT_145ad93a0;
    extern uint32_t DAT_145ad9384;
    extern uint32_t DAT_145ad9380;
    extern uint32_t DAT_145ad938c;
    extern uint32_t DAT_145ad9388;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_14112fae0() {
    if (!(DAT_145ad9384 & 1)) {
        DAT_145ad9384 |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyDistract", 0, 0);
        DAT_145ad9380 = v;
    }
    return DAT_145ad9380;
}

static __forceinline uint32_t GetPolicy2_14112fae0() {
    if (!(DAT_145ad938c & 1)) {
        DAT_145ad938c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyDistract", 0, 0);
        DAT_145ad9388 = v;
    }
    return DAT_145ad9388;
}

static __forceinline uint32_t CalcStrCrc_14112fae0(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_14112fae0(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyDistract + CombatPathingSearchPolicyDistract.
// src: reasoned name
uint32_t GetPolicyHash_14112fae0() {
    if (!(DAT_145ad93a4 & 1)) {
        DAT_145ad93a4 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_14112fae0() << 32) | GetPolicy2_14112fae0();
        DAT_145ad93a0 = CalcStrCrc_14112fae0("CombatPathingRequestGeneric") ^ CalcPairHash_14112fae0(comb);
    }
    return DAT_145ad93a0;
}
}   // namespace f4m_14112fae0

// @f4 0x14112fbf0
namespace f4m_14112fbf0 {
extern "C" {
    extern uint32_t DAT_145ad9394;
    extern uint32_t DAT_145ad9390;
    extern uint32_t DAT_145ad936c;
    extern uint32_t DAT_145ad9368;
    extern uint32_t DAT_145ad9374;
    extern uint32_t DAT_145ad9370;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_14112fbf0() {
    if (!(DAT_145ad936c & 1)) {
        DAT_145ad936c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyFlank", 0, 0);
        DAT_145ad9368 = v;
    }
    return DAT_145ad9368;
}

static __forceinline uint32_t GetPolicy2_14112fbf0() {
    if (!(DAT_145ad9374 & 1)) {
        DAT_145ad9374 |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyFlank", 0, 0);
        DAT_145ad9370 = v;
    }
    return DAT_145ad9370;
}

static __forceinline uint32_t CalcStrCrc_14112fbf0(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_14112fbf0(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFlank + CombatPathingSearchPolicyFlank.
// src: reasoned name
uint32_t GetPolicyHash_14112fbf0() {
    if (!(DAT_145ad9394 & 1)) {
        DAT_145ad9394 |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_14112fbf0() << 32) | GetPolicy2_14112fbf0();
        DAT_145ad9390 = CalcStrCrc_14112fbf0("CombatPathingRequestGeneric") ^ CalcPairHash_14112fbf0(comb);
    }
    return DAT_145ad9390;
}
}   // namespace f4m_14112fbf0

// @f4 0x14112fd00
namespace f4m_14112fd00 {
extern "C" {
    extern uint32_t DAT_145ad939c;
    extern uint32_t DAT_145ad9398;
    extern uint32_t DAT_145ad937c;
    extern uint32_t DAT_145ad9378;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_14112fd00() {
    if (!(DAT_145ad937c & 1)) {
        DAT_145ad937c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyFlankDistant", 0, 0);
        DAT_145ad9378 = v;
    }
    return DAT_145ad9378;
}

static __forceinline uint32_t GetPolicy2_14112fd00() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_14112fd00(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_14112fd00(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyFlankDistant + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_14112fd00() {
    if (!(DAT_145ad939c & 1)) {
        DAT_145ad939c |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_14112fd00() << 32) | GetPolicy2_14112fd00();
        DAT_145ad9398 = CalcStrCrc_14112fd00("CombatPathingRequestGeneric") ^ CalcPairHash_14112fd00(comb);
    }
    return DAT_145ad9398;
}
}   // namespace f4m_14112fd00

// @f4 0x14112fe10
namespace f4m_14112fe10 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t FUN_14108a550(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t FUN_14112fe10()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = FUN_14108a550("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_14112fe10

// @f4 0x14112fe50
namespace f4m_14112fe50 {
extern uint32_t DAT_145ad9384;
extern uint32_t DAT_145ad9380;

void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

uint32_t FUN_14112fe50()
{
    if (!(DAT_145ad9384 & 1))
    {
        DAT_145ad9384 |= 1;
        uint32_t policyHash = 0;
        FUN_141b10470(&policyHash, "CombatPathingGoalPolicyDistract", 0, 0);
        DAT_145ad9380 = policyHash;
        return policyHash;
    }
    return DAT_145ad9380;
}
}   // namespace f4m_14112fe50

// @f4 0x14112fea0
namespace f4m_14112fea0 {
extern unsigned int DAT_145ad936c;
extern unsigned int DAT_145ad9368;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFlank()
{
    if (!(DAT_145ad936c & 1))
    {
        DAT_145ad936c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFlank", 0, 0);
        DAT_145ad9368 = crc;
    }
    return DAT_145ad9368;
}
}   // namespace f4m_14112fea0

// @f4 0x14112fef0
namespace f4m_14112fef0 {
extern uint32_t DAT_145ad937c;
extern uint32_t DAT_145ad9378;

void FUN_141b10470(uint32_t* hash, const char* name, uint32_t encoding, uint32_t seed);

uint32_t FUN_14112fef0()
{
    const uint32_t guard = DAT_145ad937c;
    if (!(guard & 1))
    {
        DAT_145ad937c = guard | 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFlankDistant", 0, 0);
        DAT_145ad9378 = hash;
        return hash;
    }
    return DAT_145ad9378;
}
}   // namespace f4m_14112fef0

// @f4 0x14112ff40
namespace f4m_14112ff40 {
extern unsigned int DAT_145ad938c;
extern unsigned int DAT_145ad9388;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyDistract", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyDistract()
{
    if (!(DAT_145ad938c & 1))
    {
        DAT_145ad938c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingSearchPolicyDistract", 0, 0);
        DAT_145ad9388 = crc;
    }
    return DAT_145ad9388;
}
}   // namespace f4m_14112ff40

// @f4 0x14112ff90
namespace f4m_14112ff90 {
extern unsigned int DAT_145ad9374;
extern unsigned int DAT_145ad9370;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyFlank()
{
    if (!(DAT_145ad9374 & 1))
    {
        DAT_145ad9374 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingSearchPolicyFlank", 0, 0);
        DAT_145ad9370 = crc;
    }
    return DAT_145ad9370;
}
}   // namespace f4m_14112ff90
