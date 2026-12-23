// src/f4staging/f4blk_140870000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140871000
namespace f4m_140871000 {
extern int DAT_145a5c6a8;
extern unsigned char DAT_145a5c6a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fc0();

void* FUN_140871000()
{
    if ((DAT_145a5c6a8 & 1) == 0)
    {
        DAT_145a5c6a8 = DAT_145a5c6a8 | 1;
        FUN_141b41d40(DAT_145a5c6a0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fc0);
    }
    return DAT_145a5c6a0;
}
}   // namespace f4m_140871000

// @f4 0x140871060
namespace f4m_140871060 {
extern int DAT_145a5c758;
extern unsigned char DAT_145a5c750[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fd0();

void* FUN_140871060()
{
    if ((DAT_145a5c758 & 1) == 0)
    {
        DAT_145a5c758 = DAT_145a5c758 | 1;
        FUN_141b41d40(DAT_145a5c750, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fd0);
    }
    return DAT_145a5c750;
}
}   // namespace f4m_140871060

// @f4 0x1408710c0
namespace f4m_1408710c0 {
extern int DAT_145a5c748;
extern unsigned char DAT_145a5c740[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4fe0();

void* FUN_1408710c0()
{
    if ((DAT_145a5c748 & 1) == 0)
    {
        DAT_145a5c748 = DAT_145a5c748 | 1;
        FUN_141b41d40(DAT_145a5c740, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4fe0);
    }
    return DAT_145a5c740;
}
}   // namespace f4m_1408710c0

// @f4 0x140871120
namespace f4m_140871120 {
extern int DAT_145a5c668;
extern unsigned char DAT_145a5c660[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc4ff0();

void* FUN_140871120()
{
    if ((DAT_145a5c668 & 1) == 0)
    {
        DAT_145a5c668 = DAT_145a5c668 | 1;
        FUN_141b41d40(DAT_145a5c660, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc4ff0);
    }
    return DAT_145a5c660;
}
}   // namespace f4m_140871120

// @f4 0x140871180
namespace f4m_140871180 {
extern int DAT_145a5c6e8;
extern unsigned char DAT_145a5c6e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5000();

void* FUN_140871180()
{
    if ((DAT_145a5c6e8 & 1) == 0)
    {
        DAT_145a5c6e8 = DAT_145a5c6e8 | 1;
        FUN_141b41d40(DAT_145a5c6e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5000);
    }
    return DAT_145a5c6e0;
}
}   // namespace f4m_140871180

// @f4 0x1408711e0
namespace f4m_1408711e0 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString DAT_145a5c710;
extern uint32_t DAT_145a5c718;

void FUN_141b41d40(FixedString* name, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bc5010();

FixedString* FUN_1408711e0()
{
    if (!(DAT_145a5c718 & 1))
    {
        DAT_145a5c718 |= 1;
        FUN_141b41d40(&DAT_145a5c710, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc5010);
    }
    return &DAT_145a5c710;
}
}   // namespace f4m_1408711e0

// @f4 0x140871240
namespace f4m_140871240 {
extern int DAT_145a5c608;
extern unsigned char DAT_145a5c600[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5020();

void* FUN_140871240()
{
    if ((DAT_145a5c608 & 1) == 0)
    {
        DAT_145a5c608 = DAT_145a5c608 | 1;
        FUN_141b41d40(DAT_145a5c600, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5020);
    }
    return DAT_145a5c600;
}
}   // namespace f4m_140871240

// @f4 0x1408712a0
namespace f4m_1408712a0 {
extern int DAT_145a5c728;
extern unsigned char DAT_145a5c720[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5030();

void* FUN_1408712a0()
{
    if ((DAT_145a5c728 & 1) == 0)
    {
        DAT_145a5c728 = DAT_145a5c728 | 1;
        FUN_141b41d40(DAT_145a5c720, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5030);
    }
    return DAT_145a5c720;
}
}   // namespace f4m_1408712a0

// @f4 0x140871300
namespace f4m_140871300 {
extern int DAT_145a5c628;
extern unsigned char DAT_145a5c620[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5040();

void* FUN_140871300()
{
    if ((DAT_145a5c628 & 1) == 0)
    {
        DAT_145a5c628 = DAT_145a5c628 | 1;
        FUN_141b41d40(DAT_145a5c620, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5040);
    }
    return DAT_145a5c620;
}
}   // namespace f4m_140871300

// @f4 0x140871360
namespace f4m_140871360 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString DAT_145a5c640;
extern uint32_t DAT_145a5c648;

void FUN_141b41d40(FixedString* name, const char* text);
int FUN_142936bcc(void (*cleanup)());
void DAT_142bc5050();

FixedString* FUN_140871360()
{
    if (!(DAT_145a5c648 & 1))
    {
        DAT_145a5c648 |= 1;
        FUN_141b41d40(&DAT_145a5c640, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc5050);
    }
    return &DAT_145a5c640;
}
}   // namespace f4m_140871360

// @f4 0x1408713c0
namespace f4m_1408713c0 {
extern int DAT_145a5c6c8;
extern unsigned char DAT_145a5c6c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5060();

void* FUN_1408713c0()
{
    if ((DAT_145a5c6c8 & 1) == 0)
    {
        DAT_145a5c6c8 = DAT_145a5c6c8 | 1;
        FUN_141b41d40(DAT_145a5c6c0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5060);
    }
    return DAT_145a5c6c0;
}
}   // namespace f4m_1408713c0

// @f4 0x140871420
namespace f4m_140871420 {
extern int DAT_145a5c6b8;
extern unsigned char DAT_145a5c6b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5070();

void* FUN_140871420()
{
    if ((DAT_145a5c6b8 & 1) == 0)
    {
        DAT_145a5c6b8 = DAT_145a5c6b8 | 1;
        FUN_141b41d40(DAT_145a5c6b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5070);
    }
    return DAT_145a5c6b0;
}
}   // namespace f4m_140871420

// @f4 0x140871480
namespace f4m_140871480 {
extern int DAT_145a5c708;
extern unsigned char DAT_145a5c700[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5080();

void* FUN_140871480()
{
    if ((DAT_145a5c708 & 1) == 0)
    {
        DAT_145a5c708 = DAT_145a5c708 | 1;
        FUN_141b41d40(DAT_145a5c700, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5080);
    }
    return DAT_145a5c700;
}
}   // namespace f4m_140871480

// @f4 0x1408714e0
namespace f4m_1408714e0 {
extern const char DAT_142d0bd58[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char DAT_145a5c680[];
extern unsigned DAT_145a5c688;

extern void FUN_141b41d40(void* aString, const void* aSource);
extern void FUN_142936bcc(void (*aFunc)());
extern void FUN_142bc5090();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWithdraw>::GetClassType  // src: PDB 1.10.155
void* FUN_1408714e0()
{
    unsigned guard = DAT_145a5c688;
    if ((guard & 1) == 0) {
        DAT_145a5c688 = guard | 1;
        FUN_141b41d40(DAT_145a5c680, DAT_142d0bd58);
        FUN_142936bcc(FUN_142bc5090);
    }
    return DAT_145a5c680;
}
}   // namespace f4m_1408714e0

// @f4 0x140871740
namespace f4m_140871740 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_140871740: an id that combines the hashes of two pathing policy names with the request id; each is computed once.

uint32_t FUN_14108a550(const char* name);
void FUN_141b10470(uint32_t* hash, const char* text, int unknown1, int unknown2);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, name, 0, 0);
    return hash;
}
extern uint32_t DAT_145a59578;   // guard bit of the combined id
extern uint32_t DAT_145a59574;   // the combined id
extern uint32_t DAT_145a59540;   // guard bit of the goal policy hash
extern uint32_t DAT_145a5953c;   // the goal policy hash
extern uint32_t DAT_145a59548;   // guard bit of the search policy hash
extern uint32_t DAT_145a59544;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((DAT_145a59540 & 1) == 0)
    {
        DAT_145a59540 |= 1;
        DAT_145a5953c = HashName("CombatPathingGoalPolicyCharge");
    }
    return DAT_145a5953c;
}

static inline uint32_t SearchPolicyId()
{
    if ((DAT_145a59548 & 1) == 0)
    {
        DAT_145a59548 |= 1;
        DAT_145a59544 = HashName("CombatPathingSearchPolicyCharge");
    }
    return DAT_145a59544;
}

uint32_t FUN_140871740()
{
    if ((DAT_145a59578 & 1) == 0)
    {
        DAT_145a59578 |= 1;
        DAT_145a59574 = GoalPolicyId() ^ SearchPolicyId() ^ FUN_14108a550("CombatPathRequestGeneric");
    }
    return DAT_145a59574;
}
}   // namespace f4m_140871740

// @f4 0x140871820
namespace f4m_140871820 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145a595b0;
extern uint32_t DAT_145a595ac;
extern uint32_t DAT_145a59558;
extern uint32_t DAT_145a59554;
extern uint32_t DAT_145a59550;
extern uint32_t DAT_145a5954c;

// src: reasoned name (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes)
uint32_t GetCombatPathRequestTypeId_140871820()
{
    if (!(DAT_145a595b0 & 1)) {
        DAT_145a595b0 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145a59558 & 1)) {
            DAT_145a59558 |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyWithdraw", 0, 0);
            DAT_145a59554 = goalHash;
        }
        uint32_t goalPolicy = DAT_145a59554;
        if (!(DAT_145a59550 & 1)) {
            DAT_145a59550 |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyWithdraw", 0, 0);
            DAT_145a5954c = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5954c;
        DAT_145a595ac = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145a595ac;
}
}   // namespace f4m_140871820

// @f4 0x140871900
namespace f4m_140871900 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_140871900: an id that combines the destination-actor id with the ids of FUN_140871740 and FUN_140872020;
// each is computed once.

extern uint32_t DAT_145a59598;   // guard bit of the combined id
extern uint32_t DAT_145a59594;   // the combined id
extern uint32_t DAT_145a59504;   // guard bit of the destination-actor id
extern uint32_t DAT_145a59500;   // the destination-actor id

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_140871740();
uint32_t FUN_140872020();

static inline uint32_t DestinationActorId()
{
    if ((DAT_145a59504 & 1) == 0)
    {
        DAT_145a59504 |= 1;
        DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
    }
    return DAT_145a59500;
}

uint32_t FUN_140871900()
{
    if ((DAT_145a59598 & 1) == 0)
    {
        DAT_145a59598 |= 1;
        DAT_145a59594 = DestinationActorId() ^ FUN_140871740() ^ FUN_140872020();
    }
    return DAT_145a59594;
}
}   // namespace f4m_140871900

// @f4 0x140871990
namespace f4m_140871990 {
extern uint32_t DAT_145a595c8;
extern uint32_t DAT_145a595c4;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_140871820();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_140871990()
{
    if ((DAT_145a595c8 & 1) == 0) {
        DAT_145a595c8 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_140871820() ^ FUN_140872020() ^ base;
        DAT_145a595c4 = id;
        return id;
    }
    return DAT_145a595c4;
}
}   // namespace f4m_140871990

// @f4 0x140871a20
namespace f4m_140871a20 {
extern uint32_t DAT_145a59588;
extern uint32_t DAT_145a59584;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_140871740();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_140871a20()
{
    if ((DAT_145a59588 & 1) == 0) {
        DAT_145a59588 |= 1;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t base = DAT_145a59500;
        uint32_t id = FUN_140871740() ^ FUN_1408720a0() ^ base;
        DAT_145a59584 = id;
        return id;
    }
    return DAT_145a59584;
}
}   // namespace f4m_140871a20

// @f4 0x140871ab0
namespace f4m_140871ab0 {
extern uint32_t DAT_145a595c0;
extern uint32_t DAT_145a595bc;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_140871820();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_140871ab0()
{
    if ((DAT_145a595c0 & 1) == 0) {
        DAT_145a595c0 |= 1;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t base = DAT_145a594f8;
        uint32_t id = FUN_140871820() ^ FUN_1408720a0() ^ base;
        DAT_145a595bc = id;
        return id;
    }
    return DAT_145a595bc;
}
}   // namespace f4m_140871ab0

// @f4 0x140871b40
namespace f4m_140871b40 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a5957c;
extern uint32_t DAT_145a59580;

uint32_t FUN_140871740();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_140871b40()
{
    if ((DAT_145a59580 & 1) == 0) {
        DAT_145a59580 |= 1;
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
        DAT_145a5957c = FUN_140871740() ^ value2 ^ value;
    }
    return DAT_145a5957c;
}
}   // namespace f4m_140871b40

// @f4 0x140871bf0
namespace f4m_140871bf0 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a595b4;
extern uint32_t DAT_145a595b8;

uint32_t FUN_140871820();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_140871bf0()
{
    if ((DAT_145a595b8 & 1) == 0) {
        DAT_145a595b8 |= 1;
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
        DAT_145a595b4 = FUN_140871820() ^ value2 ^ value;
    }
    return DAT_145a595b4;
}
}   // namespace f4m_140871bf0

// @f4 0x140871ca0
namespace f4m_140871ca0 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a5956c;
extern uint32_t DAT_145a59570;

uint32_t FUN_140871740();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_140871ca0()
{
    if ((DAT_145a59570 & 1) == 0) {
        DAT_145a59570 |= 1;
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
        DAT_145a5956c = FUN_140871740() ^ value2 ^ value;
    }
    return DAT_145a5956c;
}
}   // namespace f4m_140871ca0

// @f4 0x140871d50
namespace f4m_140871d50 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a595a4;
extern uint32_t DAT_145a595a8;

uint32_t FUN_140871820();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_140871d50()
{
    if ((DAT_145a595a8 & 1) == 0) {
        DAT_145a595a8 |= 1;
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
        DAT_145a595a4 = FUN_140871820() ^ value2 ^ value;
    }
    return DAT_145a595a4;
}
}   // namespace f4m_140871d50

// @f4 0x140871e00
namespace f4m_140871e00 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145a59560;
extern uint32_t DAT_145a5955c;
extern uint32_t DAT_145a59540;
extern uint32_t DAT_145a5953c;
extern uint32_t DAT_145a59548;
extern uint32_t DAT_145a59544;
extern "C" const char DAT_142d09750[];
extern "C" const char DAT_142d09770[];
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
    if (!(DAT_145a59540 & 1)) {
        DAT_145a59540 |= 1;
        DAT_145a5953c = StringHash(DAT_142d09750);
    }
    return DAT_145a5953c;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a59548 & 1)) {
        DAT_145a59548 |= 1;
        DAT_145a59544 = StringHash(DAT_142d09770);
    }
    return DAT_145a59544;
}

uint32_t FUN_140871e00()
{
    if (!(DAT_145a59560 & 1)) {
        DAT_145a59560 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145a5955c = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145a5955c;
}
}   // namespace f4m_140871e00

// @f4 0x140871f10
namespace f4m_140871f10 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_140871f10: an id made from the hashes of two pathing policy names (one 64-bit key, hashed again) and the hash of
// the request name; each value is computed once.

void FUN_141b10470(uint32_t* hash, const char* text, int unknown1, int unknown2);
void FUN_141b10830(uint32_t* hash, uint64_t key, int unknown);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, name, 0, 0);
    return hash;
}

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

extern uint32_t DAT_145a59568;   // guard bit of the combined id
extern uint32_t DAT_145a59564;   // the combined id
extern uint32_t DAT_145a59558;   // guard bit of the goal policy hash
extern uint32_t DAT_145a59554;   // the goal policy hash
extern uint32_t DAT_145a59550;   // guard bit of the search policy hash
extern uint32_t DAT_145a5954c;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((DAT_145a59558 & 1) == 0)
    {
        DAT_145a59558 |= 1;
        DAT_145a59554 = HashName("CombatPathingGoalPolicyWithdraw");
    }
    return DAT_145a59554;
}

static inline uint32_t SearchPolicyId()
{
    if ((DAT_145a59550 & 1) == 0)
    {
        DAT_145a59550 |= 1;
        DAT_145a5954c = HashName("CombatPathingSearchPolicyWithdraw");
    }
    return DAT_145a5954c;
}

uint32_t FUN_140871f10()
{
    if ((DAT_145a59568 & 1) == 0)
    {
        DAT_145a59568 |= 1;
        uint64_t key = (static_cast<uint64_t>(GoalPolicyId()) << 32) | SearchPolicyId();
        DAT_145a59564 = HashName("CombatPathingRequestGeneric") ^ HashKey(key);
    }
    return DAT_145a59564;
}
}   // namespace f4m_140871f10
