// src/f4staging/f4blk_1422c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c3c00
namespace f4m_1422c3c00 {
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

extern "C" int DAT_1465818c8;
extern "C" void (*DAT_1465818c0)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c3c00
void FUN_1422c3c00(Scaleform::GFx::AS3::ThunkInfo const& ti,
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
        DAT_1465818c0((unsigned char*)objValue + DAT_1465818c8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace f4m_1422c3c00
