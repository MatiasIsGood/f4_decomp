// src/f4staging/f4blk_141130000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141130030
namespace f4m_141130030 {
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
char* GetThreadScopedEntryAddress_141130030()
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
}   // namespace f4m_141130030

// @f4 0x141130080
namespace f4m_141130080 {
// src: REASONED copies three fields from the referenced object into the output.
bool CopyThreeDwordsFromPointerAt28(const uint32_t* const* fields, uint32_t* dest) {
    const uint32_t* values = fields[5];
    dest[0] = values[13];
    dest[1] = values[14];
    dest[2] = values[15];
    return true;
}
}   // namespace f4m_141130080

// @f4 0x1411300a0
namespace f4m_1411300a0 {
// Always false (a trivial override).
bool FUN_1411300a0()
{
    return false;
}
}   // namespace f4m_1411300a0

// @f4 0x1411300b0
namespace f4m_1411300b0 {
struct DistractGoalInterface;

struct CombatPathingGoalPolicyDistract
{
    unsigned char pathRequestState[0x1d0];
    unsigned char distractInterface;
};

extern uint32_t DAT_145ad9380;
extern uint32_t DAT_145ad9384;
void FUN_141b10470(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

DistractGoalInterface* FUN_1411300b0(CombatPathingGoalPolicyDistract* request, uint32_t requestedType)
{
    uint32_t distractType;
    if ((DAT_145ad9384 & 1) == 0)
    {
        DAT_145ad9384 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyDistract", 0, 0);
        distractType = hash;
        DAT_145ad9380 = distractType;
    }
    else
    {
        distractType = DAT_145ad9380;
    }

    if (distractType == requestedType && request)
        return reinterpret_cast<DistractGoalInterface*>(&request->distractInterface);
    return 0;
}
}   // namespace f4m_1411300b0

// @f4 0x141130130
namespace f4m_141130130 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6c280[];
extern uint32_t DAT_145ad9384;
extern uint32_t DAT_145ad9380;
}

void* FUN_141130130(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad9384 & 1)) {
        DAT_145ad9384 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6c280, 0, 0);
        val = tmp;
        DAT_145ad9380 = val;
    } else {
        val = DAT_145ad9380;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141130130

// @f4 0x1411301b0
namespace f4m_1411301b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6ba78[];
extern uint32_t DAT_145ad936c;
extern uint32_t DAT_145ad9368;
}

void* FUN_1411301b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad936c & 1)) {
        DAT_145ad936c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6ba78, 0, 0);
        val = tmp;
        DAT_145ad9368 = val;
    } else {
        val = DAT_145ad9368;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411301b0

// @f4 0x141130230
namespace f4m_141130230 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6ba78[];
extern uint32_t DAT_145ad936c;
extern uint32_t DAT_145ad9368;
}

void* FUN_141130230(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad936c & 1)) {
        DAT_145ad936c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6ba78, 0, 0);
        val = tmp;
        DAT_145ad9368 = val;
    } else {
        val = DAT_145ad9368;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141130230

// @f4 0x1411302b0
namespace f4m_1411302b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6be88[];
extern uint32_t DAT_145ad937c;
extern uint32_t DAT_145ad9378;
}

void* FUN_1411302b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad937c & 1)) {
        DAT_145ad937c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6be88, 0, 0);
        val = tmp;
        DAT_145ad9378 = val;
    } else {
        val = DAT_145ad9378;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1411302b0

// @f4 0x141130330
namespace f4m_141130330 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6be88[];
extern uint32_t DAT_145ad937c;
extern uint32_t DAT_145ad9378;
}

void* FUN_141130330(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad937c & 1)) {
        DAT_145ad937c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6be88, 0, 0);
        val = tmp;
        DAT_145ad9378 = val;
    } else {
        val = DAT_145ad9378;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_141130330

// @f4 0x1411303b0
namespace f4m_1411303b0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1411367e0();

int FUN_1411303b0()
{
    Object* obj = FUN_1411367e0();
    return obj->field;
}
}   // namespace f4m_1411303b0
