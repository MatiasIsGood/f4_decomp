// src/f4staging/f4blk_142180000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14218f3b0
namespace f4m_14218f3b0 {
extern "C" int32_t DAT_14657dac8;
extern "C" void (*DAT_14657dac0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14218f3b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657dac0(DAT_14657dac8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14218f3b0

// @f4 0x14218f3d0
namespace f4m_14218f3d0 {
extern "C" int32_t DAT_14657dae8;
extern "C" void (*DAT_14657dae0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14218f3d0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657dae0(DAT_14657dae8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14218f3d0

// @f4 0x14218f540
namespace f4m_14218f540 {
extern "C" int32_t DAT_14657db18;
extern "C" void (*DAT_14657db10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14218f540(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657db10(DAT_14657db18 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14218f540

// @f4 0x14218f560
namespace f4m_14218f560 {
extern "C" int32_t DAT_14657db28;
extern "C" void (*DAT_14657db20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14218f560(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657db20(DAT_14657db28 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14218f560

// @f4 0x14218f830
namespace f4m_14218f830 {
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

extern "C" int DAT_14657db98;
extern "C" void (*DAT_14657db90)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14218f830
void FUN_14218f830(Scaleform::GFx::AS3::ThunkInfo const& ti,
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
        DAT_14657db90((unsigned char*)objValue + DAT_14657db98, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_14218f830

// @f4 0x14218ff40
namespace f4m_14218ff40 {
extern "C" int32_t DAT_14657db38;
extern "C" void (*DAT_14657db30)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14218ff40(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657db30(DAT_14657db38 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14218ff40
