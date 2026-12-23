// src/f4staging/f4blk_141cd0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141cda910
namespace f4m_141cda910 {
extern const float DAT_14384e8b0;

namespace BSProceduralGeometry
{
namespace BendableSpline
{
struct GenerationParams
{
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult;
    float fSlack;
    float fFlexibility;
    float fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    float Color[3];
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
};

static inline NiPoint3 Add(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline NiPoint3 Sub(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline NiPoint3 Scale(const NiPoint3& a, float s)
{
    NiPoint3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline float Len(const NiPoint3& a)
{
    float s = a.x * a.x;
    s = a.y * a.y + s;
    return sqrtf(s + a.z * a.z);
}

// src: PC_PDB_2019 0x141cda910
void GetMidpoint(const GenerationParams& arParams, NiPoint3& arMidpoint)
{
    NiPoint3 delta = Sub(arParams.EndPos, arParams.StartPos);
    float drop = Len(delta) * DAT_14384e8b0 * arParams.fSlack;
    NiPoint3 mid = Scale(Add(arParams.StartPos, arParams.EndPos), 0.5f);
    arMidpoint = mid;
    if (arParams.StartPos.x != arParams.EndPos.x || arParams.StartPos.y != arParams.EndPos.y)
        arMidpoint.z = mid.z - drop;
}
}
}
}   // namespace f4m_141cda910

// @f4 0x141cdae20
namespace f4m_141cdae20 {
struct Params_141cdae20
{
    float v0;                           // 0x00
    float v1;                           // 0x04
    float v2;                           // 0x08
    float v3;                           // 0x0c
    float v4;                           // 0x10
    char pad14[4];
    uint8_t flag0;                      // 0x18
    uint8_t flag1;                      // 0x19

    bool FUN_141cdae20(const Params_141cdae20& o) const;
};

bool Params_141cdae20::FUN_141cdae20(const Params_141cdae20& o) const
{
    return v0 == o.v0 && v1 == o.v1 && v2 == o.v2 && v3 == o.v3 && v4 == o.v4
        && flag0 == o.flag0 && flag1 == o.flag1;
}
}   // namespace f4m_141cdae20
