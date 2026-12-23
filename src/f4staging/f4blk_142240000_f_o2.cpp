// src/f4staging/f4blk_142240000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224f0a0
namespace f4m_14224f0a0 {
extern void FUN_142089f90(uint64_t);

void FUN_14224f0a0(int64_t argument1)
{
  FUN_142089f90((uint64_t)(*(int64_t *)(argument1 + 0x60) +
                (uint64_t)*(uint8_t *)(*(int64_t *)(argument1 + 0x60) + 0x6d) * 4));
  return;
}
}   // namespace f4m_14224f0a0

// @f4 0x14224f0c0
namespace f4m_14224f0c0 {
void FUN_1421e84a0(void* self);
void FUN_1421e71b0(void* self);
void FUN_1422658b0(void* self, uint8_t flag);

struct Controller_14224f0c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* target;               
    void* state;                
};

void FUN_14224f0c0(Controller_14224f0c0* controller, uint8_t flag)
{
    void* state = controller->state;
    uint8_t savedFlag = flag;
    FUN_1421e84a0(state);
    FUN_1421e71b0(controller->state);
    FUN_1422658b0(controller->target, savedFlag);
}
}   // namespace f4m_14224f0c0

// @f4 0x14224f100
namespace f4m_14224f100 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void* FUN_14210ebf0(void*);
void* FUN_14210ec90(void*);

void FUN_14224f100(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0)
    {
        if (apArg1->m98 == 0)
        {
            FUN_14210ebf0(apArg2);
            if (apArg1->m98 != 0)
            {
                FUN_14210ec90(apArg1->m98);
            }
            apArg1->m98 = apArg2;
            if (apArg2->m20 != 0)
            {
                FUN_14210ec90(apArg2->m20);
            }
            apArg2->m20 = 0;
            return;
        }
        FUN_14210ebf0(apArg1->m98);
        if (apArg2->m20 != 0)
        {
            FUN_14210ec90(apArg2->m20);
        }
        apArg2->m20 = apArg1->m98;
        FUN_14210ebf0(apArg2);
        if (apArg1->m98 != 0)
        {
            FUN_14210ec90(apArg1->m98);
        }
        apArg1->m98 = apArg2;
    }
}
}   // namespace f4m_14224f100

// @f4 0x14224f3f0
namespace f4m_14224f3f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class Value
{
public:
    void Assign(long v);

private:
    enum Kind
    {
        kInteger = 2,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(long v) : VInt(v) {}
        long VInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f3f0
void Value::Assign(long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
    Flags = (Flags & ~kKindMask) | kInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f3f0

// @f4 0x14224f450
namespace f4m_14224f450 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class Value
{
public:
    void Assign(unsigned long v);

private:
    enum Kind
    {
        kUnsignedInteger = 3,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(unsigned long v) : VUInt(v) {}
        unsigned long VUInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f450
void Value::Assign(unsigned long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
    Flags = (Flags & ~kKindMask) | kUnsignedInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f450

// @f4 0x14224f4b0
namespace f4m_14224f4b0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class Value
{
public:
    void Assign(double v);

private:
    enum Kind
    {
        kNumber = 4,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f4b0
void Value::Assign(double v)
{
    const VU number(v);
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
    Flags = (Flags & ~kKindMask) | kNumber;
    value = number;
}
}
}
}
}   // namespace f4m_14224f4b0

// @f4 0x14224f530
namespace f4m_14224f530 {
struct FrameScriptEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

struct FrameScriptHandler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void onDone(uint8_t* data);
};

extern "C" FrameScriptHandler* DAT_146577eb0;

extern "C" void FUN_1420c6890(FrameScriptEntry* entry, uint32_t kind) throw();
extern "C" void FUN_1420c6b30(void* value) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value_24f530 {
public:
    void ReleaseWeakRef();
};

namespace Instances {
namespace fl_display {
namespace MovieClip {

class FrameScript {
public:
    void Clear();

    uint8_t* pData;
    uint16_t DescrCnt;
    uint16_t FrameCnt;
};

}}}}}}

// src: PC_PDB_2019 0x14224f530
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear()
{
    uint8_t* data = pData;
    if (data == 0)
        return;

    int offset = ((FrameCnt + 31) / 32) * 4;
    FrameScriptEntry* entries = (FrameScriptEntry*)(data + offset);

    for (uint32_t index = 0; index < DescrCnt; ++index) {
        FrameScriptEntry* entry = &entries[index];
        uint32_t flags = entry->flags;
        uint32_t kind = flags & 31;
        if ((signed char)kind > 9) {
            uint8_t bit = (uint8_t)(flags >> 9);
            if ((bit & 1) != 0)
                FUN_1420c6b30(entry);
            else
                FUN_1420c6890(entry, kind);
        }
    }

    DAT_146577eb0->onDone(pData);
    pData = 0;
}
}   // namespace f4m_14224f530

// @f4 0x14224f600
namespace f4m_14224f600 {
struct Entry_14224f600 { unsigned char unknown[0x20]; unsigned key; };

bool FUN_14224f600(const Entry_14224f600* left, const Entry_14224f600* right)
{
    return left->key < right->key;
}
}   // namespace f4m_14224f600

// @f4 0x14224f6c0
namespace f4m_14224f6c0 {
extern void FUN_142122ec0(uint64_t);

void FUN_14224f6c0(int64_t argument1,int64_t argument2)
{
  if (argument2 != 0) {
    do {
      if (argument1 != 0) {
        FUN_142122ec0((uint64_t)(argument1));
      }
      argument1 = argument1 + 8;
      argument2 = argument2 + -1;
    } while (argument2 != 0);
  }
  return;
}
}   // namespace f4m_14224f6c0

// @f4 0x14224f700
namespace f4m_14224f700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object5* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct Object4
{
    Object6* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct StackObj30
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

extern unsigned char DAT_142ede080[];
void* FUN_1420a2ef0(void*, void*, void*);
void* FUN_1420dbef0(void*, void*, void*, int, __int64);
void* FUN_14210ecb0(void*);

void* FUN_14224f700(Object* apArg1, Object4* apArg2)
{
    StackObj30 tmp;
    Object2* value = apArg1->m28;
    tmp.m8 = 0x13;
    Object3* value2 = value->m80;
    tmp.m0 = DAT_142ede080;
    void* result = FUN_1420a2ef0(value2, &tmp, value2->m1a0);
    apArg2->m0 = 0;
    FUN_1420dbef0(value2, apArg2, result, 0, 0);
    void* value7 = apArg1->m60;
    Object6* value8 = apArg2->m0;
    if (apArg1->m60 != 0)
    {
        void* value5 = apArg1->m60;
        void* value6 = apArg2->m0;
        ++apArg1->m60->m8;
        value7 = value5;
        value8 = (Object6*)value6;
    }
    if (value8->m48 != 0)
    {
        FUN_14210ecb0(value8->m48);
    }
    value8->m48 = value7;
    return apArg2;
}
}   // namespace f4m_14224f700
