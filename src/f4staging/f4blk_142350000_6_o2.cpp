// src/f4staging/f4blk_142350000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142356000
namespace f4m_142356000 {
// Reasoned: the current read address (base at 0x228 plus the consumed bytes, truncated), or -1 without a base.
struct FUN_142356000_Reader
{
    int32_t FUN_142356000() const;

    uint8_t  unk000[0x48];
    uint32_t end;   // 0x48
    uint32_t unk4C;
    uint32_t left;  // 0x50
    uint8_t  unk54[0x1d4];
    uint8_t* base;  // 0x228
};

int32_t FUN_142356000_Reader::FUN_142356000() const
{
    if (base)
        return (int32_t)(uintptr_t)(base + (uint32_t)(end - left));
    return -1;
}
}   // namespace f4m_142356000

// @f4 0x142356020
namespace f4m_142356020 {
struct TargetStruct
{
    uint8_t unk00[0x228];
    uint64_t sub_228;
    uint64_t sub_230;
};

extern "C" int64_t FUN_142356020(TargetStruct* self)
{
    if (self->sub_230 != 0)
    {
        if (self->sub_228 != 0)
        {
            return self->sub_230 - self->sub_228;
        }
    }

    return 0;
}
}   // namespace f4m_142356020

// @f4 0x142356040
namespace f4m_142356040 {
uint64_t FUN_142356040(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x228);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x228);
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            *reinterpret_cast<uint32_t*>(arg2) = (value3 - value4);
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            *reinterpret_cast<uint32_t*>(arg3) = (value6 - value7);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_142356040

// @f4 0x1423562b0
namespace f4m_1423562b0 {
char FUN_1423561d0(int64_t);
int FUN_14235b510(int64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, bool);

int FUN_1423562b0(int64_t a1,uint64_t a2,uint64_t a3,uint64_t a4)
{
    char v1;
    struct { int v; } w_v2;

    w_v2.v = FUN_14235b510(a1,1,*(uint64_t *)(a1 + 0x120),a2,a3,a4, *(char *)(a1 + 900) == '\0');
    if ((w_v2.v == 0) && (v1 = FUN_1423561d0(a1), v1 == '\0')) {
        return 1;
    }
    return w_v2.v;
}
}   // namespace f4m_1423562b0

// @f4 0x1423568a0
namespace f4m_1423568a0 {
// Same code as 0x142355ff0 (matched). Original name unknown.
struct Obj {
    char m_pad[0x220];
    int m_value;
};

int FUN_1423568a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1423568a0

// @f4 0x1423568b0
namespace f4m_1423568b0 {
// FUN_1423568b0: normalizes CRLF and lone CR line endings to LF in place.
void FUN_1423568b0(char* text)
{
    char* read = text;
    for (;;) {
        if (!*read)
            return;
        if (*read == '\r')
            break;
        ++read;
    }

    char* write = read;
    do {
        if (*read == '\r') {
            *write++ = '\n';
            ++read;
            if (*read == '\n')
                ++read;
        } else {
            *write++ = *read++;
        }
    } while (*read);
    *write = '\0';
}
}   // namespace f4m_1423568b0

// @f4 0x142356b80
namespace f4m_142356b80 {
bool FUN_142356b80(const char* left, const char* right)
{
    while (*left == *right)
    {
        if (*left == '\0')
            return true;
        ++left;
        ++right;
    }
    return false;
}
}   // namespace f4m_142356b80

// @f4 0x142356f30
namespace f4m_142356f30 {
struct Cls_142356f30 {
    void** data;
    uint8_t unk08[0x8];
    uint64_t count;
    uint8_t unk18[0x8];
    void** vtable;
};

extern "C" void FUN_142356f30(Cls_142356f30* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->data[i];
            void** vt = self->vtable;
            reinterpret_cast<void(*)(void*)>(vt[2])(item);
            ++i;
        } while (i < self->count);
    }
    void** vt = self->vtable;
    reinterpret_cast<void(*)(void*)>(vt[2])(self->data);
}
}   // namespace f4m_142356f30

// @f4 0x142356f80
namespace f4m_142356f80 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt8And20And10And18And0(uint8_t* fields, uint64_t value) {
    fields[8] = 0x0;
    *reinterpret_cast<uint64_t*>(fields + 32) = value;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
}
}   // namespace f4m_142356f80

// @f4 0x142356fa0
namespace f4m_142356fa0 {
struct SourceStruct {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

struct TargetStruct {
    uint64_t field_0x00;
    uint64_t field_0x08;
};

extern "C" void FUN_142356fa0(TargetStruct* a, SourceStruct* b);

void FUN_142356fa0(TargetStruct* a, SourceStruct* b) {
    uint64_t r8 = b->unk_field_0x00;
    a->field_0x00 = r8;
    uint64_t rax = b->unk_field_0x10;
    uint64_t rdx = r8 + (rax * 8);
    a->field_0x08 = rdx;
}
}   // namespace f4m_142356fa0

// @f4 0x142356fc0
namespace f4m_142356fc0 {
// src: PC_PDB_2019 0x142356fc0
struct Stack
{
    void** sp;                // 0x00
    void** volatile end;      // 0x08
};

void* FUN_142356fc0(Stack* self)
{
    while (self->sp != self->end)
    {
        void* v = *self->sp++;
        if (v)
            return v;
    }
    return nullptr;
}
}   // namespace f4m_142356fc0
