// src/f4staging/f4blk_140ef0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140efa010
namespace f4m_140efa010 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa010 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa010(Source_140efa010* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa010

// @f4 0x140efa030
namespace f4m_140efa030 {
// A value that is only valid while its guard is nonzero.
struct GuardedValue
{
    __int64 value;      // 0x00
    char pad[0x08];     // 0x08
    int guard;          // 0x10
};

// Copies the guarded value into *out (or zero when the guard is clear) and returns out.
__int64* FUN_140efa030(GuardedValue* obj, __int64* out)
{
    if (obj->guard == 0)
    {
        *out = 0;
    }
    else
    {
        *out = obj->value;
    }
    return out;
}
}   // namespace f4m_140efa030

// @f4 0x140efa050
namespace f4m_140efa050 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa050 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa050(Source_140efa050* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa050

// @f4 0x140efa070
namespace f4m_140efa070 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa070 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa070(Source_140efa070* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa070

// @f4 0x140efa090
namespace f4m_140efa090 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa090 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa090(Source_140efa090* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa090

// @f4 0x140efa0b0
namespace f4m_140efa0b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa0b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa0b0(Source_140efa0b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa0b0

// @f4 0x140efa0d0
namespace f4m_140efa0d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa0d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa0d0(Source_140efa0d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa0d0

// @f4 0x140efa0f0
namespace f4m_140efa0f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa0f0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa0f0(Source_140efa0f0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa0f0

// @f4 0x140efa110
namespace f4m_140efa110 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa110 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa110(Source_140efa110* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa110

// @f4 0x140efa130
namespace f4m_140efa130 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa130 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa130(Source_140efa130* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa130

// @f4 0x140efa150
namespace f4m_140efa150 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa150 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa150(Source_140efa150* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa150

// @f4 0x140efa170
namespace f4m_140efa170 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140efa170 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140efa170(Owner_140efa170* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140efa170

// @f4 0x140efa190
namespace f4m_140efa190 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa190 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa190(Source_140efa190* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa190

// @f4 0x140efa1b0
namespace f4m_140efa1b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa1b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa1b0(Source_140efa1b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa1b0

// @f4 0x140efa1d0
namespace f4m_140efa1d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa1d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa1d0(Source_140efa1d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa1d0

// @f4 0x140efa1f0
namespace f4m_140efa1f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa1f0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa1f0(Source_140efa1f0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa1f0

// @f4 0x140efa210
namespace f4m_140efa210 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa210 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa210(Source_140efa210* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa210

// @f4 0x140efa230
namespace f4m_140efa230 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa230 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa230(Source_140efa230* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa230

// @f4 0x140efa250
namespace f4m_140efa250 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa250 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa250(Source_140efa250* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa250

// @f4 0x140efa270
namespace f4m_140efa270 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa270 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa270(Source_140efa270* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa270

// @f4 0x140efa290
namespace f4m_140efa290 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa290 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa290(Source_140efa290* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa290

// @f4 0x140efa2b0
namespace f4m_140efa2b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa2b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa2b0(Source_140efa2b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa2b0

// @f4 0x140efa2d0
namespace f4m_140efa2d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa2d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa2d0(Source_140efa2d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa2d0

// @f4 0x140efa2f0
namespace f4m_140efa2f0 {
struct Obj { void* p0; uint8_t unknown8[8]; uint32_t f10; };
// Writes the held pointer to out when the count is nonzero, else null.
void** FUN_140efa2f0(Obj* a, void** out)
{
    if (a->f10 == 0) {
        *out = 0;
        return out;
    }
    *out = a->p0;
    return out;
}
}   // namespace f4m_140efa2f0

// @f4 0x140efa310
namespace f4m_140efa310 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa310 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa310(Source_140efa310* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa310

// @f4 0x140efa330
namespace f4m_140efa330 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa330 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa330(Source_140efa330* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa330

// @f4 0x140efa350
namespace f4m_140efa350 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa350 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa350(Source_140efa350* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa350

// @f4 0x140efa370
namespace f4m_140efa370 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa370 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa370(Source_140efa370* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa370

// @f4 0x140efa390
namespace f4m_140efa390 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa390 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa390(Source_140efa390* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa390

// @f4 0x140efa3b0
namespace f4m_140efa3b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa3b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa3b0(Source_140efa3b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa3b0

// @f4 0x140efa3d0
namespace f4m_140efa3d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa3d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa3d0(Source_140efa3d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa3d0

// @f4 0x140efa3f0
namespace f4m_140efa3f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa3f0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa3f0(Source_140efa3f0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa3f0

// @f4 0x140efa410
namespace f4m_140efa410 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa410 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa410(Source_140efa410* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa410

// @f4 0x140efa430
namespace f4m_140efa430 {
struct Entry;

struct Iterator
{
    Entry* current;

    explicit Iterator(Entry* entry) : current(entry) {}
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    Iterator FUN_140efa430() const;
};

Iterator EntryArray::FUN_140efa430() const
{
    if (count == 0)
        return Iterator(0);
    return Iterator(entries);
}
}   // namespace f4m_140efa430

// @f4 0x140efa450
namespace f4m_140efa450 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa450 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa450(Source_140efa450* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa450

// @f4 0x140efa470
namespace f4m_140efa470 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa470 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa470(Source_140efa470* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa470

// @f4 0x140efa490
namespace f4m_140efa490 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa490 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa490(Source_140efa490* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa490

// @f4 0x140efa4b0
namespace f4m_140efa4b0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa4b0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa4b0(Source_140efa4b0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa4b0

// @f4 0x140efa4d0
namespace f4m_140efa4d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa4d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa4d0(Source_140efa4d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa4d0

// @f4 0x140efa4f0
namespace f4m_140efa4f0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa4f0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa4f0(Source_140efa4f0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa4f0

// @f4 0x140efa510
namespace f4m_140efa510 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa510 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa510(Source_140efa510* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa510

// @f4 0x140efa530
namespace f4m_140efa530 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_140efa530(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140efa530

// @f4 0x140efa550
namespace f4m_140efa550 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x18];
    uint32_t unknown028;
};

uint64_t* FUN_140efa550(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown028 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140efa550

// @f4 0x140efa580
namespace f4m_140efa580 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa580 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa580(Source_140efa580* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa580

// @f4 0x140efa5a0
namespace f4m_140efa5a0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa5a0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa5a0(Source_140efa5a0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa5a0

// @f4 0x140efa5c0
namespace f4m_140efa5c0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_140efa5c0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_140efa5c0(Source_140efa5c0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_140efa5c0

// @f4 0x140efa5e0
namespace f4m_140efa5e0 {
// A pointer into the array, returned by value.
struct Iterator_140efa5e0
{
    Iterator_140efa5e0(uint32_t* p) : current(p) {}
    uint32_t* current;
};

// A small array: inline storage while bit 31 of the header is set.
struct Array_140efa5e0
{
    Iterator_140efa5e0 FUN_140efa5e0() const; // end()

    uint32_t* Data() const { return (header & 0x80000000) ? (uint32_t*)&heap : heap; }

    uint32_t  header; // 0x00
    uint32_t* heap;   // 0x08
    uint8_t   unk10[8];
    uint32_t  size;   // 0x18
};

Iterator_140efa5e0 Array_140efa5e0::FUN_140efa5e0() const
{
    if (!size)
    {
        return Iterator_140efa5e0(NULL);
    }
    return Iterator_140efa5e0(Data() + size);
}
}   // namespace f4m_140efa5e0

// @f4 0x140efa620
namespace f4m_140efa620 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa620(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa620

// @f4 0x140efa650
namespace f4m_140efa650 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa650(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa650

// @f4 0x140efa680
namespace f4m_140efa680 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa680(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa680

// @f4 0x140efa6b0
namespace f4m_140efa6b0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa6b0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa6b0

// @f4 0x140efa6e0
namespace f4m_140efa6e0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa6e0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa6e0

// @f4 0x140efa710
namespace f4m_140efa710 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa710(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa710

// @f4 0x140efa740
namespace f4m_140efa740 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa740(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa740

// @f4 0x140efa770
namespace f4m_140efa770 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa770(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa770

// @f4 0x140efa7a0
namespace f4m_140efa7a0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa7a0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa7a0

// @f4 0x140efa7d0
namespace f4m_140efa7d0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa7d0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa7d0

// @f4 0x140efa800
namespace f4m_140efa800 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa800(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa800

// @f4 0x140efa830
namespace f4m_140efa830 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa830(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa830

// @f4 0x140efa860
namespace f4m_140efa860 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa860(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa860

// @f4 0x140efa890
namespace f4m_140efa890 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa890(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa890

// @f4 0x140efa8c0
namespace f4m_140efa8c0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa8c0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa8c0

// @f4 0x140efa8f0
namespace f4m_140efa8f0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa8f0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa8f0

// @f4 0x140efa920
namespace f4m_140efa920 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa920(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa920

// @f4 0x140efa950
namespace f4m_140efa950 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa950(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa950

// @f4 0x140efa980
namespace f4m_140efa980 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa980(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa980

// @f4 0x140efa9b0
namespace f4m_140efa9b0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa9b0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa9b0

// @f4 0x140efa9e0
namespace f4m_140efa9e0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efa9e0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efa9e0

// @f4 0x140efaa10
namespace f4m_140efaa10 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaa10(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaa10

// @f4 0x140efaa40
namespace f4m_140efaa40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaa40(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaa40

// @f4 0x140efaa70
namespace f4m_140efaa70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaa70(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaa70

// @f4 0x140efaaa0
namespace f4m_140efaaa0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaaa0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaaa0

// @f4 0x140efaad0
namespace f4m_140efaad0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaad0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaad0

// @f4 0x140efab00
namespace f4m_140efab00 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efab00(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efab00

// @f4 0x140efab30
namespace f4m_140efab30 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efab30(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efab30

// @f4 0x140efab60
namespace f4m_140efab60 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efab60(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efab60

// @f4 0x140efab90
namespace f4m_140efab90 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efab90(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efab90

// @f4 0x140efabc0
namespace f4m_140efabc0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efabc0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efabc0

// @f4 0x140efabf0
namespace f4m_140efabf0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efabf0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efabf0

// @f4 0x140efac20
namespace f4m_140efac20 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efac20(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efac20

// @f4 0x140efac50
namespace f4m_140efac50 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efac50(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efac50

// @f4 0x140efac80
namespace f4m_140efac80 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efac80(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efac80

// @f4 0x140efacb0
namespace f4m_140efacb0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efacb0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efacb0

// @f4 0x140eface0
namespace f4m_140eface0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140eface0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140eface0

// @f4 0x140efad10
namespace f4m_140efad10 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efad10(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efad10

// @f4 0x140efad40
namespace f4m_140efad40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efad40(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efad40

// @f4 0x140efad70
namespace f4m_140efad70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efad70(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efad70

// @f4 0x140efada0
namespace f4m_140efada0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efada0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efada0

// @f4 0x140efadd0
namespace f4m_140efadd0 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efadd0(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efadd0

// @f4 0x140efae00
namespace f4m_140efae00 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efae00(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efae00

// @f4 0x140efae30
namespace f4m_140efae30 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efae30(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efae30

// @f4 0x140efae60
namespace f4m_140efae60 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efae60(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efae60

// @f4 0x140efae90
namespace f4m_140efae90 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efae90(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efae90

// @f4 0x140efaec0
namespace f4m_140efaec0 {
struct SourceStruct {
    uint64_t unk_0x00;
    void* field_0x08;
    uint32_t unk_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
};

extern "C" void* FUN_140efaec0(SourceStruct* self, void* dest) {
    uint32_t count = self->field_0x18;

    if (count == 0) {
        *(void**)dest = nullptr;
    } else {
        void* base = self->field_0x08;
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *(void**)dest = static_cast<void*>(static_cast<uint8_t*>(base) + offset);
    }

    return dest;
}
}   // namespace f4m_140efaec0

// @f4 0x140efaef0
namespace f4m_140efaef0 {
struct SmallBufferArray {
    uint32_t flags;
    uint32_t unk04;
    char* data;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t index;
};

void** FUN_140efaef0(SmallBufferArray* a1, void** out) {
    uint32_t n = a1->index;
    if (n == 0) {
        *out = nullptr;
        return out;
    }
    char* p;
    if (a1->flags & 0x80000000u) {
        p = reinterpret_cast<char*>(&a1->data);
    } else {
        p = a1->data;
    }
    size_t idx = n;
    p += idx * 8;
    *out = p;
    return out;
}
}   // namespace f4m_140efaef0

// @f4 0x140efaf30
namespace f4m_140efaf30 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaf30(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140efaf30

// @f4 0x140efaf60
namespace f4m_140efaf60 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaf60(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140efaf60

// @f4 0x140efaf80
namespace f4m_140efaf80 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140efaf80(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}
}   // namespace f4m_140efaf80

// @f4 0x140efafa0
namespace f4m_140efafa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_140efafa0(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140efafa0

// @f4 0x140efafb0
namespace f4m_140efafb0 {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace(__m128* destination, const __m128* value)
{
    *destination = _mm_sub_ps(*destination, *value);
}
}   // namespace f4m_140efafb0

// @f4 0x140efafc0
namespace f4m_140efafc0 {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace_140efafc0(__m128* destination, const __m128* value)
{
    *destination = _mm_sub_ps(*destination, *value);
}
}   // namespace f4m_140efafc0

// @f4 0x140efafd0
namespace f4m_140efafd0 {
__int64 FUN_140efafd0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafd0

// @f4 0x140efafe0
namespace f4m_140efafe0 {
__int64 FUN_140efafe0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafe0

// @f4 0x140efaff0
namespace f4m_140efaff0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140efaff0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140efaff0
