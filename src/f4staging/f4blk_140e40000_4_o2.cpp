// src/f4staging/f4blk_140e40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140e447d0
namespace f4m_140e447d0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e447d0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x581] = v; }
}   // namespace f4m_140e447d0

// @f4 0x140e447f0
namespace f4m_140e447f0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset581(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1409]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e447f0

// @f4 0x140e44890
namespace f4m_140e44890 {
// The part's setting at +0x2c8.  src: reasoned name
struct Part {
    char unknown000[0x2c8];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e44890(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e44890(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e44890

// @f4 0x140e448b0
namespace f4m_140e448b0 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x2c8];
    uint32_t unk2c8;
};

extern "C" uint32_t FUN_140e448b0(TargetStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk2c8;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140e448b0

// @f4 0x140e448d0
namespace f4m_140e448d0 {
extern float DAT_14371c410;
extern float DAT_145ac7a08;

struct FUN_140e448d0_Target
{
    uint8_t unk00[0x2c4];
    float   value; // 0x2c4
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct FUN_140e448d0_Object
{
    void FUN_140e448d0();

    uint8_t           unk00[0x10];
    FUN_140e448d0_Target*    target; // 0x10
};

void FUN_140e448d0_Object::FUN_140e448d0()
{
    if (target)
        target->value = DAT_145ac7a08 + DAT_14371c410;
}
}   // namespace f4m_140e448d0

// @f4 0x140e44900
namespace f4m_140e44900 {
extern "C" {
    extern float DAT_142c4b1f4;
}

struct FUN_140e44900_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140e44900(FUN_140e44900_Object* self) {
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0) {
        float val = DAT_142c4b1f4;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x2c4 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}
}   // namespace f4m_140e44900

// @f4 0x140e44ad0
namespace f4m_140e44ad0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e44ad0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x220) : 0; }
}   // namespace f4m_140e44ad0

// @f4 0x140e44af0
namespace f4m_140e44af0 {
// The middle-high AI data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MiddleHighProcessData {
    uint8_t pad000[0x220];
    int32_t fadeState;  // src: reasoned
};

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    bool DoesFadeProhibitAction();

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;  // src: modding community
};

// True while the actor is fading (states 3 to 6).  src: modding community (Buffout 4 PDB, name); body src: reasoned
bool AIProcess::DoesFadeProhibitAction()
{
    bool prohibited = false;
    if (middleHigh) {
        switch (middleHigh->fadeState) {
        case 3:
        case 4:
        case 5:
        case 6:
            prohibited = true;
            break;
        }
    }
    return prohibited;
}
}   // namespace f4m_140e44af0

// @f4 0x140e44b20
namespace f4m_140e44b20 {
extern float DAT_142c48d60;

void FUN_140e44b20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x220);
    if ((value2 - 5) <= 1) {
        return;
    }
    const float value3 = DAT_142c48d60;
    *reinterpret_cast<uint32_t*>(value1 + 0x220) = (static_cast<uint8_t>(arg3) != 0) ? 3 : 1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(value5 + 0x228) = static_cast<uint64_t>(0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const float value8 = *reinterpret_cast<const float*>(value7 + 0x224);
    if (value3 > value8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value7 + 0x224) = 0;
    return;
}
}   // namespace f4m_140e44b20
