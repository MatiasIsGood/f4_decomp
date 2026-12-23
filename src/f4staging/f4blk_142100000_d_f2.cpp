// src/f4staging/f4blk_142100000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14210ddb0
namespace f4m_14210ddb0 {
extern float DAT_142c4caf0[4];

struct Target
{
    uint8_t unknown000[0x10];
    double value010;
    uint8_t unknown018[0xd8];
    double value0f0;
    uint8_t unknown0f8[0xcc];
    uint16_t flags1c4;
};

void FUN_14210ddb0(Target* object, float input)
{
    float stored = (float)object->value010;
    float difference = input - stored;
    float magnitude = fabsf(difference);
    if (magnitude > DAT_142c4caf0[0]) {
        object->flags1c4 |= 1;
        object->value0f0 = (double)input;
    }
}
}   // namespace f4m_14210ddb0

// @f4 0x14210ddf0
namespace f4m_14210ddf0 {
struct Object
{
    uint8_t unknown000[0x18];
    double unknown018;
    uint8_t unknown020[0xd8];
    double unknown0f8;
    uint8_t unknown100[0xc4];
    uint16_t unknown1c4;
};

extern float DAT_142c48f30[4];
extern float DAT_142c4caf0[4];

void FUN_14210ddf0(Object* object, float value)
{
    float difference = value - (float)object->unknown018;
    if (fabsf(difference) > DAT_142c4caf0[0])
    {
        object->unknown1c4 |= 2;
        object->unknown0f8 = value;
    }
}
}   // namespace f4m_14210ddf0

// @f4 0x14210de70
namespace f4m_14210de70 {
extern float DAT_142c4caf0;

struct Obj_14210de70 {
    char pad0[0x28];
    double a;
    char pad1[0x108 - 0x30];
    double b;
    char pad2[0x1c4 - 0x110];
    uint16_t flags;
    void FUN_14210de70(float value);
};

void Obj_14210de70::FUN_14210de70(float value)
{
    if (fabsf(value - (float)a) > DAT_142c4caf0) {
        flags |= 8;
        b = value;
    }
}
}   // namespace f4m_14210de70

// @f4 0x14210deb0
namespace f4m_14210deb0 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void SetYScale(float yscale);
};

// src: PC_PDB_2019 0x14210deb0
void BSGFxDisplayObjectScopedUpdate::SetYScale(float yscale)
{
    uint8_t *self = (uint8_t *)this;
    if (fabs(yscale - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)yscale;
    }
    return;
}
}   // namespace f4m_14210deb0

// @f4 0x14210def0
namespace f4m_14210def0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            // src: Scaleform GFx 4 SDK (Value::DisplayInfo, 0xe0 bytes, 16-byte aligned)
            class __declspec(align(16)) DisplayInfo
            {
            public:
                enum Flags
                {
                    V_x = 0x01,
                    V_y = 0x02,
                    V_rotation = 0x04,
                    V_xscale = 0x08,
                    V_yscale = 0x10,
                    V_alpha = 0x20,
                    V_visible = 0x40
                };

                void SetAlpha(double aAlpha) { Alpha = aAlpha; SetFlags(V_alpha); }
                void SetVisible(bool abVisible) { SetFlags(V_visible); Visible = abVisible; }
                double GetAlpha() const { return Alpha; }
                bool GetVisible() const { return Visible; }
                void SetFlags(unsigned short ausFlags) { VarsSet |= ausFlags; }

                double X;                    // 0x00
                double Y;                    // 0x08
                double Rotation;             // 0x10
                double XScale;               // 0x18
                double YScale;               // 0x20
                double Alpha;                // 0x28
                char cData30[0xd4 - 0x30];
                unsigned short VarsSet;      // 0xd4
                bool Visible;                // 0xd6
            };
        };
    }
}

class BSGFxDisplayObject;

// src: PC_PDB_2019 (BSGFxDisplayObjectScopedUpdate, 464 bytes: the object, its display info as read and the update to write back)
class BSGFxDisplayObjectScopedUpdate
{
public:
    void SetAlpha(float alpha);

    BSGFxDisplayObject& RefDisplayObject;                            // 0x00
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;          // 0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;             // 0xf0
};

// Sets the object's alpha (0 to 100), hiding it at 0; snaps to 0 and 100 and skips changes too small to see.
// src: PC_PDB_2019 0x14210def0
void BSGFxDisplayObjectScopedUpdate::SetAlpha(float alpha)
{
    const bool bVisible = fabsf(alpha) > 0.0001f;
    if (bVisible != BeginningDisplayInfo.GetVisible())
    {
        DisplayInfoUpdate.SetVisible(bVisible);
    }
    const float fCurrentAlpha = static_cast<float>(BeginningDisplayInfo.GetAlpha());
    if (fabsf(alpha) <= 0.0001f && fCurrentAlpha != 0.0f)
    {
        DisplayInfoUpdate.SetAlpha(0.0);
    }
    else if (fabsf(alpha - 100.0f) <= 0.0001f && fCurrentAlpha != 100.0f)
    {
        DisplayInfoUpdate.SetAlpha(100.0);
    }
    else if (fabsf(fCurrentAlpha - alpha) > 0.0001f)
    {
        DisplayInfoUpdate.SetAlpha(alpha);
    }
}
}   // namespace f4m_14210def0
