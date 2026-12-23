// src/f4staging/f4blk_1410e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410ed010
namespace f4m_1410ed010 {
void* FUN_1410ed010(void* value)
{
    return value;
}
}   // namespace f4m_1410ed010

// @f4 0x1410ed020
namespace f4m_1410ed020 {
void FUN_1410e6e60();

void FUN_1410ed020(void)
{
    FUN_1410e6e60();
    return;
}
}   // namespace f4m_1410ed020

// @f4 0x1410ed030
namespace f4m_1410ed030 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* FUN_1410ed030(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1410ed030

// @f4 0x1410ed060
namespace f4m_1410ed060 {
extern int DAT_145ad8ec8;
extern unsigned char DAT_145ad8ec0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc40();

void* FUN_1410ed060()
{
    if ((DAT_145ad8ec8 & 1) == 0)
    {
        DAT_145ad8ec8 = DAT_145ad8ec8 | 1;
        FUN_141b41d40(DAT_145ad8ec0, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bebc40);
    }
    return DAT_145ad8ec0;
}
}   // namespace f4m_1410ed060

// @f4 0x1410ed0c0
namespace f4m_1410ed0c0 {
extern int DAT_145ad8e40;
extern unsigned char DAT_145ad8e38[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc50();

void* FUN_1410ed0c0()
{
    if ((DAT_145ad8e40 & 1) == 0)
    {
        DAT_145ad8e40 = DAT_145ad8e40 | 1;
        FUN_141b41d40(DAT_145ad8e38, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bebc50);
    }
    return DAT_145ad8e38;
}
}   // namespace f4m_1410ed0c0

// @f4 0x1410ed120
namespace f4m_1410ed120 {
extern int DAT_145ad8e30;
extern unsigned char DAT_145ad8e28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc60();

void* FUN_1410ed120()
{
    if ((DAT_145ad8e30 & 1) == 0)
    {
        DAT_145ad8e30 = DAT_145ad8e30 | 1;
        FUN_141b41d40(DAT_145ad8e28, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc60);
    }
    return DAT_145ad8e28;
}
}   // namespace f4m_1410ed120

// @f4 0x1410ed180
namespace f4m_1410ed180 {
extern int DAT_145ad8e20;
extern unsigned char DAT_145ad8e18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc70();

void* FUN_1410ed180()
{
    if ((DAT_145ad8e20 & 1) == 0)
    {
        DAT_145ad8e20 = DAT_145ad8e20 | 1;
        FUN_141b41d40(DAT_145ad8e18, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc70);
    }
    return DAT_145ad8e18;
}
}   // namespace f4m_1410ed180

// @f4 0x1410ed1e0
namespace f4m_1410ed1e0 {
extern int DAT_145ad8e80;
extern unsigned char DAT_145ad8e78[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc80();

void* FUN_1410ed1e0()
{
    if ((DAT_145ad8e80 & 1) == 0)
    {
        DAT_145ad8e80 = DAT_145ad8e80 | 1;
        FUN_141b41d40(DAT_145ad8e78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc80);
    }
    return DAT_145ad8e78;
}
}   // namespace f4m_1410ed1e0

// @f4 0x1410ed240
namespace f4m_1410ed240 {
extern int DAT_145ad8e70;
extern unsigned char DAT_145ad8e68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebc90();

void* FUN_1410ed240()
{
    if ((DAT_145ad8e70 & 1) == 0)
    {
        DAT_145ad8e70 = DAT_145ad8e70 | 1;
        FUN_141b41d40(DAT_145ad8e68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebc90);
    }
    return DAT_145ad8e68;
}
}   // namespace f4m_1410ed240

// @f4 0x1410ed2a0
namespace f4m_1410ed2a0 {
extern int DAT_145ad8e60;
extern unsigned char DAT_145ad8e58[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebca0();

void* FUN_1410ed2a0()
{
    if ((DAT_145ad8e60 & 1) == 0)
    {
        DAT_145ad8e60 = DAT_145ad8e60 | 1;
        FUN_141b41d40(DAT_145ad8e58, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebca0);
    }
    return DAT_145ad8e58;
}
}   // namespace f4m_1410ed2a0

// @f4 0x1410ed300
namespace f4m_1410ed300 {
extern int DAT_145ad8e50;
extern unsigned char DAT_145ad8e48[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebcb0();

void* FUN_1410ed300()
{
    if ((DAT_145ad8e50 & 1) == 0)
    {
        DAT_145ad8e50 = DAT_145ad8e50 | 1;
        FUN_141b41d40(DAT_145ad8e48, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebcb0);
    }
    return DAT_145ad8e48;
}
}   // namespace f4m_1410ed300

// @f4 0x1410ed360
namespace f4m_1410ed360 {
extern int DAT_145ad8e90;
extern unsigned char DAT_145ad8e88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bebcc0();

void* FUN_1410ed360()
{
    if ((DAT_145ad8e90 & 1) == 0)
    {
        DAT_145ad8e90 = DAT_145ad8e90 | 1;
        FUN_141b41d40(DAT_145ad8e88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bebcc0);
    }
    return DAT_145ad8e88;
}
}   // namespace f4m_1410ed360

// @f4 0x1410ed3c0
namespace f4m_1410ed3c0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad8dfc;
extern uint32_t DAT_145ad8df8;
extern uint32_t DAT_145ad8de4;
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_1410ed3c0()
{
    if (!(DAT_145ad8dfc & 1)) {
        DAT_145ad8dfc |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad8de4 & 1)) {
            DAT_145ad8de4 |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
            DAT_145ad8de0 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad8de0;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad8df8 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad8df8;
}
}   // namespace f4m_1410ed3c0

// @f4 0x1410ed4a0
namespace f4m_1410ed4a0 {
extern uint32_t DAT_145ad8e14;
extern uint32_t DAT_145ad8e10;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1410ed3c0();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1410ed4a0()
{
    if ((DAT_145ad8e14 & 1) == 0) {
        DAT_145ad8e14 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1410ed3c0() ^ FUN_140872020() ^ base;
        DAT_145ad8e10 = id;
        return id;
    }
    return DAT_145ad8e10;
}
}   // namespace f4m_1410ed4a0

// @f4 0x1410ed530
namespace f4m_1410ed530 {
extern uint32_t DAT_145ad8e0c;
extern uint32_t DAT_145ad8e08;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1410ed3c0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1410ed530()
{
    if ((DAT_145ad8e0c & 1) == 0) {
        DAT_145ad8e0c |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1410ed3c0() ^ FUN_1408720a0() ^ base;
        DAT_145ad8e08 = id;
        return id;
    }
    return DAT_145ad8e08;
}
}   // namespace f4m_1410ed530

// @f4 0x1410ed5c0
namespace f4m_1410ed5c0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ad8e00;
extern uint32_t DAT_145ad8e04;

uint32_t FUN_1410ed3c0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410ed5c0()
{
    if ((DAT_145ad8e04 & 1) == 0) {
        DAT_145ad8e04 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad8e00 = FUN_1410ed3c0() ^ value2 ^ value;
    }
    return DAT_145ad8e00;
}
}   // namespace f4m_1410ed5c0

// @f4 0x1410ed670
namespace f4m_1410ed670 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad8df0;
extern uint32_t DAT_145ad8df4;

uint32_t FUN_1410ed3c0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1410ed670()
{
    if ((DAT_145ad8df4 & 1) == 0) {
        DAT_145ad8df4 |= 1;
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
        DAT_145ad8df0 = FUN_1410ed3c0() ^ value2 ^ value;
    }
    return DAT_145ad8df0;
}
}   // namespace f4m_1410ed670

// @f4 0x1410ed720
namespace f4m_1410ed720 {
extern "C" {
    extern uint32_t DAT_145ad8dec;
    extern uint32_t DAT_145ad8de8;
    extern uint32_t DAT_145ad8de4;
    extern uint32_t DAT_145ad8de0;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_1410ed720() {
    if (!(DAT_145ad8de4 & 1)) {
        DAT_145ad8de4 |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = v;
    }
    return DAT_145ad8de0;
}

static __forceinline uint32_t GetPolicy2_1410ed720() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_1410ed720(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_1410ed720(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyAvoidThreat + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_1410ed720() {
    if (!(DAT_145ad8dec & 1)) {
        DAT_145ad8dec |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_1410ed720() << 32) | GetPolicy2_1410ed720();
        DAT_145ad8de8 = CalcStrCrc_1410ed720("CombatPathingRequestGeneric") ^ CalcPairHash_1410ed720(comb);
    }
    return DAT_145ad8de8;
}
}   // namespace f4m_1410ed720

// @f4 0x1410ed830
namespace f4m_1410ed830 {
void FUN_141b10470(uint32_t* id, const char* name, uint64_t unk3, uint64_t unk4); // computes a type id from a name

// The function's static id and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145ad8de4;

// Returns the type id of CombatPathingGoalPolicyAvoidThreat.  src: STRING "CombatPathingGoalPolicyAvoidThreat"
uint32_t FUN_1410ed830()
{
    if (!(DAT_145ad8de4 & 1))
    {
        DAT_145ad8de4 |= 1;
        uint32_t id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = id;
    }
    return DAT_145ad8de0;
}
}   // namespace f4m_1410ed830

// @f4 0x1410ed8d0
namespace f4m_1410ed8d0 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* DAT_146a8c8f0;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1410ed8d0()
{
    ScopedOffsetContext* context = DAT_146a8c8f0;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1410ed8d0

// @f4 0x1410ed920
namespace f4m_1410ed920 {
// Always false (a trivial override).
bool FUN_1410ed920()
{
    return false;
}
}   // namespace f4m_1410ed920

// @f4 0x1410ed930
namespace f4m_1410ed930 {
// Cached type id of the goal policy class, and the flag that guards its lookup.
extern uint32_t DAT_145ad8de0;
extern uint32_t DAT_145ad8de4;

// Resolves a class name to the engine's type id.
void FUN_141b10470(uint32_t* typeId, const char* className, int flags, int reserved);

struct CombatPathingGoalPolicyAvoidThreat {
};

// The search object; the goal policy sub-object follows the search state.
struct CombatNavmeshSearchT {
    unsigned char searchState[0x1d0];
    CombatPathingGoalPolicyAvoidThreat goalPolicy;
};

CombatPathingGoalPolicyAvoidThreat* FUN_1410ed930(CombatNavmeshSearchT* self, uint32_t typeId)
{
    if ((DAT_145ad8de4 & 1) == 0) {
        DAT_145ad8de4 |= 1;
        uint32_t resolved = 0;
        FUN_141b10470(&resolved, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = resolved;
    }

    if (DAT_145ad8de0 == typeId && self != 0)
        return &self->goalPolicy;
    return 0;
}
}   // namespace f4m_1410ed930

// @f4 0x1410ed9b0
namespace f4m_1410ed9b0 {
// Lazily computed goal-policy type hash and its one-time initialization flag.
extern "C" uint32_t DAT_145ad8de0;
extern "C" uint32_t DAT_145ad8de4;

// String hash: writes the hash of `text` into `out`.  src: callee of this virtual slot.
extern "C" uint32_t FUN_141b10470(uint32_t* out, const char* text, uint32_t mode, uint32_t seed);

// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
// virtual slot 8: returns the avoid-threat goal policy stored at offset 0x1d0 when the
// requested policy id matches this search's cached goal-policy type id.
void* FUN_1410ed9b0(void* self, uint32_t goalPolicyId)
{
    uint32_t state = DAT_145ad8de4;
    uint32_t policyHash;
    if ((state & 1) == 0) {
        DAT_145ad8de4 = state | 1;
        policyHash = 0;
        FUN_141b10470(&policyHash, "CombatPathingGoalPolicyAvoidThreat", 0, 0);
        DAT_145ad8de0 = policyHash;
    } else {
        policyHash = DAT_145ad8de0;
    }

    if (policyHash == goalPolicyId && self != nullptr) {
        return (char*)self + 0x1d0;
    }
    return nullptr;
}
}   // namespace f4m_1410ed9b0

// @f4 0x1410eda30
namespace f4m_1410eda30 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1410effb0();

int FUN_1410eda30()
{
    Object* obj = FUN_1410effb0();
    return obj->field;
}
}   // namespace f4m_1410eda30
