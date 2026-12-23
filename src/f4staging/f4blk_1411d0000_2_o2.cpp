// src/f4staging/f4blk_1411d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1411d2010
namespace f4m_1411d2010 {
extern uint32_t DAT_145ada2e4, DAT_145ada2e0;
extern const char DAT_142d78040[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t FUN_1411d2010() {
    if (!(DAT_145ada2e4 & 1)) {
        DAT_145ada2e4 |= 1;
        return DAT_145ada2e0 = FUN_14108a550(DAT_142d78040);
    }
    return DAT_145ada2e0;
}
}   // namespace f4m_1411d2010

// @f4 0x1411d2050
namespace f4m_1411d2050 {
extern uint32_t DAT_145ada2d4, DAT_145ada2d0;
extern const char DAT_142d77b40[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t FUN_1411d2050() {
    if (!(DAT_145ada2d4 & 1)) {
        DAT_145ada2d4 |= 1;
        return DAT_145ada2d0 = FUN_14108a550(DAT_142d77b40);
    }
    return DAT_145ada2d0;
}
}   // namespace f4m_1411d2050

// @f4 0x1411d2090
namespace f4m_1411d2090 {
extern unsigned int DAT_145ada2dc;
extern unsigned int DAT_145ada2d8;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindFlankCover", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindFlankCover()
{
    if (!(DAT_145ada2dc & 1))
    {
        DAT_145ada2dc |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
        DAT_145ada2d8 = crc;
    }
    return DAT_145ada2d8;
}
}   // namespace f4m_1411d2090

// @f4 0x1411d2130
namespace f4m_1411d2130 {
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
char* GetThreadScopedEntryAddress_1411d2130()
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
}   // namespace f4m_1411d2130

// @f4 0x1411d2180
namespace f4m_1411d2180 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1410086f0(void*);

void FUN_1411d2180(Object* apArg1)
{
    FUN_1410086f0(&apArg1->m10);
}
}   // namespace f4m_1411d2180

// @f4 0x1411d2190
namespace f4m_1411d2190 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d77be8[];
extern uint32_t DAT_145ada2dc;
extern uint32_t DAT_145ada2d8;
}

void* FUN_1411d2190(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d77be8, 0, 0);
        val = tmp;
        DAT_145ada2d8 = val;
    } else {
        val = DAT_145ada2d8;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411d2190

// @f4 0x1411d2210
namespace f4m_1411d2210 {
extern unsigned int DAT_145ada2dc;
extern unsigned int DAT_145ada2d8;
extern void FUN_141b10470(unsigned int* identifier, const char* name, unsigned int flags, unsigned int category);
// src: executable string CombatPathingGoalPolicyFindFlankCover identifies the queried policy.
void* QueryFindFlankCoverPolicy(void* object, unsigned int requestedType)
{
    unsigned int identifier;
    if (!(DAT_145ada2dc & 1)) {
        DAT_145ada2dc |= 1;
        unsigned int resolved = 0;
        FUN_141b10470(&resolved, "CombatPathingGoalPolicyFindFlankCover", 0, 0);
        DAT_145ada2d8 = resolved;
        identifier = resolved;
    } else {
        identifier = DAT_145ada2d8;
    }
    if (identifier == requestedType && object)
        return static_cast<char*>(object) + 0x1d0;
    return 0;
}
}   // namespace f4m_1411d2210

// @f4 0x1411d2290
namespace f4m_1411d2290 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1411d50b0();

int FUN_1411d2290()
{
    Object* obj = FUN_1411d50b0();
    return obj->field;
}
}   // namespace f4m_1411d2290

// @f4 0x1411d2e80
namespace f4m_1411d2e80 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1411d50b0();

extern "C" uint32_t FUN_1411d2e80()
{
    UnkStruct_1410d8d10* ptr = FUN_1411d50b0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1411d2e80

// @f4 0x1411d2ea0
namespace f4m_1411d2ea0 {
void FUN_1411d1c80();

void FUN_1411d2ea0(void)
{
    FUN_1411d1c80();
    return;
}
}   // namespace f4m_1411d2ea0

// @f4 0x1411d2eb0
namespace f4m_1411d2eb0 {
void FUN_1411d1d10();

void FUN_1411d2eb0(void)
{
    FUN_1411d1d10();
    return;
}
}   // namespace f4m_1411d2eb0

// @f4 0x1411d2ec0
namespace f4m_1411d2ec0 {
void FUN_1411d1da0();

void FUN_1411d2ec0(void)
{
    FUN_1411d1da0();
    return;
}
}   // namespace f4m_1411d2ec0

// @f4 0x1411d2ed0
namespace f4m_1411d2ed0 {
void FUN_1411d1e50();

void FUN_1411d2ed0(void)
{
    FUN_1411d1e50();
    return;
}
}   // namespace f4m_1411d2ed0

// @f4 0x1411d2ee0
namespace f4m_1411d2ee0 {
extern uint32_t DAT_145ada2e4, DAT_145ada2e0;
extern const char DAT_142d78040[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t FUN_1411d2ee0() {
    if (!(DAT_145ada2e4 & 1)) {
        DAT_145ada2e4 |= 1;
        return DAT_145ada2e0 = FUN_14108a550(DAT_142d78040);
    }
    return DAT_145ada2e0;
}
}   // namespace f4m_1411d2ee0

// @f4 0x1411d2f20
namespace f4m_1411d2f20 {
extern uint32_t DAT_145ada2d4, DAT_145ada2d0;
extern const char DAT_142d77b40[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t FUN_1411d2f20() {
    if (!(DAT_145ada2d4 & 1)) {
        DAT_145ada2d4 |= 1;
        return DAT_145ada2d0 = FUN_14108a550(DAT_142d77b40);
    }
    return DAT_145ada2d0;
}
}   // namespace f4m_1411d2f20

// @f4 0x1411d2f60
namespace f4m_1411d2f60 {
extern const char DAT_142d0e8d8[]; // "CombatPathDestinationNone"
extern unsigned int DAT_145a5ce30; // CombatPathDestinationNone::GetClassType class type
extern unsigned int DAT_145a5ce34; // CombatPathDestinationNone::GetClassType static guard

// CombatObjectBase::GenerateClassType
unsigned int FUN_14108a550(const char* apClassName);

// src: PDB 1.10.155
class CombatPathDestinationNone
{
public:
    char m_Data[0x108];
};

// src: PDB 1.10.155
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>
class CombatPathTFindFlankCover
{
public:
    char m_Path[0x108];
    CombatPathDestinationNone m_Destination;
};

CombatPathDestinationNone* FUN_1411d2f60(CombatPathTFindFlankCover* apThis, unsigned int auiType)
{
    unsigned int classType;

    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        classType = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = classType;
    }
    else
    {
        classType = DAT_145a5ce30;
    }

    if (classType == auiType && apThis != nullptr)
        return &apThis->m_Destination;
    return nullptr;
}
}   // namespace f4m_1411d2f60

// @f4 0x1411d2fd0
namespace f4m_1411d2fd0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int FUN_14108a550(const char*);

void* FUN_1411d2fd0(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_1411d2fd0
