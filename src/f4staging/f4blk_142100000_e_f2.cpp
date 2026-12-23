// src/f4staging/f4blk_142100000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14210e020
namespace f4m_14210e020 {
// Tolerance used when deciding whether the incoming value changed.
extern "C" const float DAT_142c4caf0;

// Object whose cached scalar value is compared against the incoming one.
struct Target {
    uint8_t pad0[0x50];
    double value;              // +0x50
    uint8_t pad1[0x130 - 0x58];
    double stored;             // +0x130
    uint8_t pad2[0x1C4 - 0x138];
    uint16_t flags;            // +0x1C4
};

void FUN_14210e020(Target* self, float arg)
{
    float ref = (float)self->value;
    float diff = fabsf(arg - ref);
    if (diff > DAT_142c4caf0) {
        self->flags |= 0x200;
        self->stored = (double)arg;
    }
}
}   // namespace f4m_14210e020

// @f4 0x14210e070
namespace f4m_14210e070 {
extern "C" float DAT_142c4caf0;

struct SampledValue
{
    char reserved00[0x58];
    double currentValue;
    char reserved60[0x138 - 0x60];
    double storedValue;
    char reserved140[0x1c4 - 0x140];
    unsigned short changeFlags;
};

void FUN_14210e070(SampledValue* self, float value)
{
    if (fabsf(value - (float)self->currentValue) > DAT_142c4caf0)
    {
        self->changeFlags |= 0x0400u;
        self->storedValue = (double)value;
    }
}
}   // namespace f4m_14210e070

// @f4 0x14210e0c0
namespace f4m_14210e0c0 {
extern "C" float DAT_142c4caf0;

struct SampledValue
{
    char reserved00[0x60];
    double currentValue;
    char reserved68[0x140 - 0x68];
    double storedValue;
    char reserved148[0x1c4 - 0x148];
    unsigned short changeFlags;
};

void FUN_14210e0c0(SampledValue* self, float value)
{
    if (fabsf(value - (float)self->currentValue) > DAT_142c4caf0)
    {
        self->changeFlags |= 0x0800u;
        self->storedValue = (double)value;
    }
}
}   // namespace f4m_14210e0c0

// @f4 0x14210e110
namespace f4m_14210e110 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToWidth(float aWidth);
};

// src: PC_PDB_2019 0x14210e110
void BSGFxDisplayObjectScopedUpdate::ScaleToWidth(float aWidth)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aWidth / *(float *)(*(int64_t *)self + 0x48)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace f4m_14210e110

// @f4 0x14210e1a0
namespace f4m_14210e1a0 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToHeight(float aHeight);
};

// src: PC_PDB_2019 0x14210e1a0
void BSGFxDisplayObjectScopedUpdate::ScaleToHeight(float aHeight)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aHeight / *(float *)(*(int64_t *)self + 0x4c)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace f4m_14210e1a0

// @f4 0x14210e230
namespace f4m_14210e230 {
template <typename T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        double X;
        double Y;
        uint8_t pad10[0xC4];
        uint16_t VarsSet;
        uint8_t padD6[0x0A];
    };
};
}
}

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject {
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

class BSGFxDisplayObjectScopedUpdate {
public:
    enum VERTICAL_ALIGNMENT {
        kAlignTop = 0,
        kAlignCenter = 1,
        kAlignBottom = 2
    };

    BSGFxDisplayObject& RefDisplayObject;
    uint8_t pad08[8];
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;

    void AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY);
};

// src: PC_PDB_2019 0x14210e230
void BSGFxDisplayObjectScopedUpdate::AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY) {
    NiRect<float> currentBounds = RefDisplayObject.GetBounds("parent");
    float deltaY = 0.0f;
    switch (eAlignment) {
    case kAlignTop:
        deltaY = aY - currentBounds.m_bottom;
        break;
    case kAlignCenter:
        deltaY = aY - (currentBounds.m_top + currentBounds.m_bottom) * 0.5f;
        break;
    case kAlignBottom:
        deltaY = aY - currentBounds.m_top;
        break;
    }

    float oldY = static_cast<float>(BeginningDisplayInfo.Y);
    float newY = oldY + deltaY;
    if (fabsf(newY - oldY) > 0.0001f) {
        DisplayInfoUpdate.VarsSet |= 2;
        DisplayInfoUpdate.Y = static_cast<double>(newY);
    }
}
}   // namespace f4m_14210e230

// @f4 0x14210e3b0
namespace f4m_14210e3b0 {
// Adds a delta to the stored progress (kept as a double), clamps the result to [0, max], applies it and returns it.

extern const float DAT_142c4b7a8;  // the maximum

struct ProgressValue
{
	void FUN_14210def0(float a_value);  // apply
	float FUN_14210e3b0(float a_delta);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	double value;    // 38
};

float ProgressValue::FUN_14210e3b0(float a_delta)
{
	float result = (float)value + a_delta;
	float clamped;
	if (result > DAT_142c4b7a8)
		clamped = DAT_142c4b7a8;
	else if (result < 0.0f)
		clamped = 0.0f;
	else
		clamped = result;
	FUN_14210def0(clamped);
	return clamped;
}
}   // namespace f4m_14210e3b0
