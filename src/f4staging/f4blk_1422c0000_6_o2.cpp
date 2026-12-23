// src/f4staging/f4blk_1422c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c6440
namespace f4m_1422c6440 {
extern "C" int32_t DAT_1465814b8;
extern "C" void (*DAT_1465814b0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c6440(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465814b0(DAT_1465814b8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6440

// @f4 0x1422c6460
namespace f4m_1422c6460 {
extern "C" int32_t DAT_1465814c8;
extern "C" void (*DAT_1465814c0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c6460(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465814c0(DAT_1465814c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6460

// @f4 0x1422c6980
namespace f4m_1422c6980 {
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

extern "C" int DAT_146581308;
extern "C" void (*DAT_146581300)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c6980
void FUN_1422c6980(Scaleform::GFx::AS3::ThunkInfo const& ti,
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
        DAT_146581300((unsigned char*)objValue + DAT_146581308, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c6980

// @f4 0x1422c6e40
namespace f4m_1422c6e40 {
extern "C" int32_t DAT_146581328;
extern "C" void (*DAT_146581320)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c6e40(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581320(DAT_146581328 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e40

// @f4 0x1422c6e60
namespace f4m_1422c6e60 {
extern "C" int32_t DAT_1465813a8;
extern "C" void (*DAT_1465813a0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c6e60(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465813a0(DAT_1465813a8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e60

// @f4 0x1422c6e80
namespace f4m_1422c6e80 {
extern "C" int32_t DAT_1465813c8;
extern "C" void (*DAT_1465813c0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c6e80(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465813c0(DAT_1465813c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c6e80
