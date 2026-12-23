// src/f4staging/f4blk_1427c0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427ca160
namespace f4m_1427ca160 {
// The material of a shader property (only the value set here).
struct ShaderMaterial
{
    char cData00[0x84];
    float fValue84;   // 0x84
};

// A shader property with its material at 0x58.
struct ShaderProperty
{
    char cData00[0x58];
    ShaderMaterial* pMaterial;   // 0x58
};

// The smaller and the larger of two values.
inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a < b ? b : a; }

// Sets the material's value at 0x84, clamped to [0, 1].
void FUN_1427ca160(ShaderProperty* apProperty, float afValue)
{
    apProperty->pMaterial->fValue84 = Min(Max(afValue, 0.0f), 1.0f);
}
}   // namespace f4m_1427ca160

// @f4 0x1427ca270
namespace f4m_1427ca270 {
// The value that means "leave the sink alone".  src: reasoned name
extern "C" float DAT_142c4b1f0;

// The object the new value is written into.  src: reasoned name
struct FloatSink {
    char pad00[0xa0];
    float value;      // +0xa0
};

// The object that owns a value sink.  src: reasoned name
struct SinkOwner {
    char pad00[0x58];
    FloatSink* sink;  // +0x58
};

// Stores the value in the sink unless it still holds the ignored value.
// src: reasoned name
void FUN_1427ca270(SinkOwner* self, float value)
{
    if (value == DAT_142c4b1f0)
        return;
    self->sink->value = value;
}
}   // namespace f4m_1427ca270

// @f4 0x1427ca290
namespace f4m_1427ca290 {
extern float DAT_142c4b1f0;
struct Target_1427ca290 {
    char pad00[0xa4];
    float value;  // A4
};
struct Object_1427ca290 {
    char pad00[0x58];
    Target_1427ca290* target;  // 58
};

// Stores the value at +0xa4 of the target unless it is the sentinel at 0x142c4b1f0.
void FUN_1427ca290(Object_1427ca290* object, float value)
{
    if (value != DAT_142c4b1f0) {
        object->target->value = value;
    }
}
}   // namespace f4m_1427ca290

// @f4 0x1427ca2b0
namespace f4m_1427ca2b0 {
struct Inner_1427ca2b0 {
    char pad[0xa8];
    float value;
};

struct Outer_1427ca2b0 {
    char pad[0x58];
    Inner_1427ca2b0* inner;
};

extern float DAT_142c4b1f0;

void FUN_1427ca2b0(Outer_1427ca2b0* self, float v)
{
    if (v != DAT_142c4b1f0)
        self->inner->value = v;
}
}   // namespace f4m_1427ca2b0

// @f4 0x1427ca2f0
namespace f4m_1427ca2f0 {
extern float DAT_142c4b1f0;
struct Target_1427ca2f0 {
    char pad00[0x9c];
    float value;  // 9C
};
struct Object_1427ca2f0 {
    char pad00[0x58];
    Target_1427ca2f0* target;  // 58
};

// Stores the value at +0x9c of the target unless it is the sentinel at 0x142c4b1f0.
void FUN_1427ca2f0(Object_1427ca2f0* object, float value)
{
    if (value != DAT_142c4b1f0) {
        object->target->value = value;
    }
}
}   // namespace f4m_1427ca2f0

// @f4 0x1427ca310
namespace f4m_1427ca310 {
extern float DAT_142c4b1f0;
struct Target_1427ca310 {
    char pad00[0x98];
    float value;  // 98
};
struct Object_1427ca310 {
    char pad00[0x58];
    Target_1427ca310* target;  // 58
};

// Stores the value at +0x98 of the target unless it is the sentinel at 0x142c4b1f0.
void FUN_1427ca310(Object_1427ca310* object, float value)
{
    if (value != DAT_142c4b1f0) {
        object->target->value = value;
    }
}
}   // namespace f4m_1427ca310

// @f4 0x1427ca330
namespace f4m_1427ca330 {
extern float DAT_142c4b1f0;
struct Target_1427ca330 {
    char pad00[0x94];
    float value;  // 94
};
struct Object_1427ca330 {
    char pad00[0x58];
    Target_1427ca330* target;  // 58
};

// Stores the value at +0x94 of the target unless it is the sentinel at 0x142c4b1f0.
void FUN_1427ca330(Object_1427ca330* object, float value)
{
    if (value != DAT_142c4b1f0) {
        object->target->value = value;
    }
}
}   // namespace f4m_1427ca330
