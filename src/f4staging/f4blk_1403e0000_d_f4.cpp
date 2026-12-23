// src/f4staging/f4blk_1403e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403edd80
namespace f4m_1403edd80 {
struct Lock_1403edd80
{
};

struct Manager_1403edd80
{
    void* unk00;
    uint8_t lookup[0x18];
    Lock_1403edd80 lock;
};

struct Record_1403edd80
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Object_1403edd80
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x25];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* related;
};

struct Object2_1403edd80
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Source_1403edd80
{
    void** vtbl;
    uint8_t unk08[0xb0];
    Object_1403edd80* unkB8;
    uint32_t unkC0;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
    uint8_t unkDC[0x24];
    Manager_1403edd80* unk100;
};

typedef Object_1403edd80* (*GetObjectFn_1403edd80)(Source_1403edd80*);

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
Object_1403edd80* FUN_140096380(Manager_1403edd80* manager);
void* FUN_140080680(void* lookup, uint8_t kind);

struct ScopeLock_1403edd80
{
    explicit ScopeLock_1403edd80(Lock_1403edd80* lock) : ptr(lock) { FUN_141b10930(ptr); }
    ~ScopeLock_1403edd80() { if (ptr) FUN_141b10bf0(ptr); }

    Lock_1403edd80* ptr;
};

bool FUN_1403edd80(Source_1403edd80* self, Object2_1403edd80* outA, Object2_1403edd80* outB, Object_1403edd80** outHandle, Object_1403edd80* fallback)
{
    Object_1403edd80* found = FUN_140096380(self->unk100);
    *outHandle = found;
    if (found != 0)
        goto found_1403edd80;

    Object_1403edd80* candidate = 0;
    Object_1403edd80* parent = self->unkB8;
    if (parent == 0)
        parent = ((GetObjectFn_1403edd80)self->vtbl[0xbe])(self);

    if (parent != 0 && (parent->flags & 1) == 0)
        candidate = (Object_1403edd80*)parent->related;

    *outHandle = candidate;
    if (candidate != 0)
        goto found_1403edd80;

    Object_1403edd80* value = self->unkB8;
    if (value == 0)
    {
        value = fallback;
        if (value == 0)
            goto check_1403edd80;
        if (value->kind == 0x3f && (value->flags & 1) == 0)
            value = (Object_1403edd80*)value->related;
    }
    *outHandle = value;

check_1403edd80:
    if (*outHandle != 0)
        goto found_1403edd80;
    return false;

found_1403edd80:
    Manager_1403edd80* manager = self->unk100;
    Lock_1403edd80* lock = &manager->lock;
    Record_1403edd80* record;
    {
        ScopeLock_1403edd80 guard(lock);
        record = (Record_1403edd80*)FUN_140080680(&manager->lookup, 0xe);
    }

    if (record != 0)
    {
        outA->x = record->unk18;
        outA->y = record->unk1c;
        outA->z = record->unk20;
        outB->x = record->unk24;
        outB->y = record->unk28;
        outB->z = record->unk2c;
    }
    else
    {
        outA->x = self->unkD0;
        outA->y = self->unkD4;
        outA->z = self->unkD8;
        outB->x = self->unkC0;
        outB->y = self->unkC4;
        outB->z = self->unkC8;
    }

    return true;
}
}   // namespace f4m_1403edd80
