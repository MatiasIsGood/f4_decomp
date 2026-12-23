// src/f4staging/f4blk_140f30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f35770
namespace f4m_140f35770 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void* FUN_1424ff1f0();
extern "C" void* FUN_14253b1c0();
extern "C" void* FUN_1425429c0();
extern "C" void FUN_140f35fb0(void* self, void* a, void* b, void* c);
extern "C" void FUN_140f35dd0(void* self, void* a, void* b, void* c);
extern "C" void* DAT_145ac61b8;
extern "C" void* DAT_142d479ac;
extern "C" void* DAT_146594918;

struct Cls_140f35770 {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" Cls_140f35770* FUN_140f35770(Cls_140f35770* self)
{
    self->unk00 = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        DAT_145ac61b8 = p - 0x520;
    } else {
        DAT_145ac61b8 = nullptr;
    }
    FUN_140f35fb0(self, FUN_1424ff1f0(), &DAT_146594918, &DAT_142d479ac);
    FUN_140f35fb0(self, FUN_14253b1c0(), &DAT_146594918, &DAT_142d479ac);
    FUN_140f35dd0(self, FUN_1425429c0(), &DAT_146594918, &DAT_142d479ac);
    return self;
}
}   // namespace f4m_140f35770

// @f4 0x140f35830
namespace f4m_140f35830 {
extern "C" void FUN_141b10d00(void* self);
extern "C" void* FUN_1424ff1f0();
extern "C" void* FUN_14253b1c0();
extern "C" void* FUN_14253fff0();
extern "C" void FUN_140f35fb0(void* self, void* a, void* b, void* c);
extern "C" void FUN_140f35dd0(void* self, void* a, void* b, void* c);
extern "C" void* DAT_145ac61c0;
extern "C" void* DAT_142d479ac;
extern "C" void* DAT_146594918;

struct Cls_140f35770 {
    uint32_t unk00;
    uint8_t unk04[0x104];
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint8_t unk114[0x404];
    uint8_t unk518;
};

extern "C" Cls_140f35770* FUN_140f35830(Cls_140f35770* self)
{
    self->unk00 = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x108);
    self->unk110 = 0x80000000U;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(self) + 0x518);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x520;
    if (p != nullptr) {
        DAT_145ac61c0 = p - 0x520;
    } else {
        DAT_145ac61c0 = nullptr;
    }
    FUN_140f35fb0(self, FUN_1424ff1f0(), &DAT_146594918, &DAT_142d479ac);
    FUN_140f35fb0(self, FUN_14253b1c0(), &DAT_146594918, &DAT_142d479ac);
    FUN_140f35dd0(self, FUN_14253fff0(), &DAT_146594918, &DAT_142d479ac);
    return self;
}
}   // namespace f4m_140f35830

// @f4 0x140f35ca0
namespace f4m_140f35ca0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140f35ca0 {
    void* data;
};

struct Result_140f35ca0 {
    BSFixedString_140f35ca0 str0;
    BSFixedString_140f35ca0 str1;
    void* unk10;
    uint32_t unk18;
};

extern "C" Result_140f35ca0* FUN_140f35ca0(Result_140f35ca0* self, const BSFixedString_140f35ca0* a, const BSFixedString_140f35ca0* b, void* ptr)
{
    FUN_141b41d70(&self->str0, a);
    FUN_141b41d70(&self->str1, b);
    self->unk10 = ptr;
    self->unk18 = 4;
    return self;
}
}   // namespace f4m_140f35ca0

// @f4 0x140f35d10
namespace f4m_140f35d10 {
// FUN_140f35d10: initialises a record from two names, a value and a fixed kind of 8.

struct RecordName
{
    void* data;
};

void FUN_141b41d70(RecordName* a_name, const char* a_text);

struct NamedRecord
{
    NamedRecord* FUN_140f35d10(const char* a_first, const char* a_second, void* a_value);

    RecordName first;
    RecordName second;
    void* value;
    unsigned int kind;
};

NamedRecord* NamedRecord::FUN_140f35d10(const char* a_first, const char* a_second, void* a_value)
{
    FUN_141b41d70(&first, a_first);
    FUN_141b41d70(&second, a_second);
    value = a_value;
    kind = 8;
    return this;
}
}   // namespace f4m_140f35d10

// @f4 0x140f35d80
namespace f4m_140f35d80 {
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_140f35d80 {
    uint64_t unk00;
    uint64_t unk08;
    void* ptr10;
    uint32_t unk18;
};

extern "C" Cls_140f35d80* FUN_140f35d80(Cls_140f35d80* self, void* a, void* b, void* c)
{
    FUN_141b41d70(self, a);
    FUN_141b41d70(&self->unk08, b);
    self->ptr10 = c;
    self->unk18 = 0x100;
    return self;
}
}   // namespace f4m_140f35d80
