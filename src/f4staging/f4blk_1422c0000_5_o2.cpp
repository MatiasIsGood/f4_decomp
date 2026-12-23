// src/f4staging/f4blk_1422c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c50b0
namespace f4m_1422c50b0 {
extern "C" int32_t DAT_146581778;
extern "C" void (*DAT_146581770)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c50b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581770(DAT_146581778 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50b0

// @f4 0x1422c50d0
namespace f4m_1422c50d0 {
extern "C" int32_t DAT_1465817f8;
extern "C" void (*DAT_1465817f0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c50d0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465817f0(DAT_1465817f8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50d0

// @f4 0x1422c50f0
namespace f4m_1422c50f0 {
extern "C" int32_t DAT_146581818;
extern "C" void (*DAT_146581810)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c50f0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581810(DAT_146581818 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c50f0

// @f4 0x1422c5590
namespace f4m_1422c5590 {
extern "C" int32_t DAT_146581798;
extern "C" void (*DAT_146581790)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c5590(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581790(DAT_146581798 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5590

// @f4 0x1422c55b0
namespace f4m_1422c55b0 {
extern "C" int32_t DAT_1465817a8;
extern "C" void (*DAT_1465817a0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c55b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465817a0(DAT_1465817a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c55b0

// @f4 0x1422c5ad0
namespace f4m_1422c5ad0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void FUN_14207dae0(const Value* value);
extern "C" void FUN_14207db50(const Value* value);
extern "C" void FUN_1420c6890(Value* value);
extern "C" void FUN_1420c6b30(Value* value);
extern "C" const Value& FUN_1420a95a0();
extern "C" const Value& FUN_1420ae1d0();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_14207db50(value);
        else
            FUN_14207dae0(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int DAT_146581478;
extern "C" void (*DAT_146581470)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c5ad0
void FUN_1422c5ad0(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = FUN_1420a95a0();
    Value undefinedValue = FUN_1420ae1d0();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        DAT_146581470((unsigned char*)objValue + DAT_146581478, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c5ad0

// @f4 0x1422c5f90
namespace f4m_1422c5f90 {
extern "C" int32_t DAT_146581498;
extern "C" void (*DAT_146581490)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c5f90(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581490(DAT_146581498 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5f90

// @f4 0x1422c5fb0
namespace f4m_1422c5fb0 {
extern "C" int32_t DAT_146581518;
extern "C" void (*DAT_146581510)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c5fb0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581510(DAT_146581518 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5fb0

// @f4 0x1422c5fd0
namespace f4m_1422c5fd0 {
extern "C" int32_t DAT_146581538;
extern "C" void (*DAT_146581530)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c5fd0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581530(DAT_146581538 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c5fd0
