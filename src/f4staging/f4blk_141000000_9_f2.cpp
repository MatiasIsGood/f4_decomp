// src/f4staging/f4blk_141000000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141009ce0
namespace f4m_141009ce0 {
// src: PC_PDB_2019 0x141009ce0

class CombatCoverEdgeSegment {
public:
    int type;                      // +0x00
    short pad4;                    // +0x04
    short flags;                   // +0x06
    float fOffsetArray[2];         // +0x08
    float fLOSOffsetArray[2];      // +0x10
};

struct CombatFlagsT_int {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
};

class CombatCoverSearchData {
public:
    char pad0[4];                      // +0x00
    CombatFlagsT_int Flags;            // +0x04
    char pad8[16];                     // +0x08
    float fActorRadius;                // +0x18
    float fActorHighAttackOffset;      // +0x1c
    float fActorLowAttackOffset;       // +0x20
    char pad36[84];                    // +0x24
    float GetEdgeOffset(const CombatCoverEdgeSegment& seg, unsigned int dir) const;
};

extern "C" {
    extern const float DAT_142c48d68;   // FLT_MAX
    extern const float DAT_1437201b0;   // 24.0f
    extern const float DAT_142c4b1a0;   // 0.5f
    extern const float DAT_142c4caf0;   // 1e-4f
}

float CombatCoverSearchData::GetEdgeOffset(const CombatCoverEdgeSegment& seg, unsigned int dir) const
{
    float maxv = DAT_142c48d68;
    float offset = seg.fLOSOffsetArray[dir];
    if (offset >= maxv)
        return maxv;

    float height;
    if (Flags.b2 & 1) {
        if (seg.type == 6)
            height = fActorHighAttackOffset;
        else
            height = fActorLowAttackOffset;
    } else {
        height = DAT_1437201b0 + fActorRadius;
    }

    if (!(Flags.b2 & 1))
        offset = seg.fOffsetArray[dir];

    float radius = fActorRadius;
    if ((unsigned char)((unsigned int)(short)seg.flags >> 2) & 1) {
        offset = (seg.fOffsetArray[1] + seg.fOffsetArray[0]) * DAT_142c4b1a0;
    } else {
        float lim;
        if (dir == 0) {
            lim = seg.fOffsetArray[1] - radius - DAT_142c4caf0;
            offset += height;
            if (offset >= lim)
                offset = lim;
        } else {
            lim = radius + seg.fOffsetArray[0] + DAT_142c4caf0;
            offset -= height;
            if (offset <= lim)
                offset = lim;
        }
    }

    if (!((unsigned char)((unsigned int)(short)seg.flags >> 2) & 1)) {
        float check;
        if (dir == 0)
            check = offset;
        else
            check = seg.fOffsetArray[1] - offset;
        if (check < radius)
            return maxv;
    }
    return offset;
}
}   // namespace f4m_141009ce0

// @f4 0x141009dc0
namespace f4m_141009dc0 {
// src: PC_PDB_2019 0x141009dc0
// CombatCoverSearchData::GetCoverOffset (Game/AI/Combat/CombatCoverUtilities.cpp): where along a cover edge
// segment an actor should stand: the middle of a single-position segment, otherwise the wanted offset clamped
// so the actor's radius stays inside the segment end it moves toward.

// src: PC_PDB_2019 (CombatCoverData, reduced)
class CombatCoverData
{
public:
    enum { FLAG_SINGLE_POSITION = 1 << 2 };

    bool QSinglePosition() const { return ((unsigned int)sFlags >> 2) & 1; }

    char unk00[6];
    short sFlags;    // 06
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];       // 08
    float fLOSOffsetArray[2];    // 10
};

extern const float DAT_142c4b1a0;    // 0.5
extern const float DAT_142c4caf0;    // 0.0001

class CombatCoverSearchData
{
public:
    static float GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius);
};

float CombatCoverSearchData::GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius)
{
    if (arCoverEdgeSegment.QSinglePosition())
        return (arCoverEdgeSegment.fOffsetArray[1] + arCoverEdgeSegment.fOffsetArray[0]) * DAT_142c4b1a0;

    if (auiDirection == 0)
    {
        float fMaxOffset = arCoverEdgeSegment.fOffsetArray[1] - afActorRadius - DAT_142c4caf0;
        float fOffset = afEdgeOffset + afActorOffset;
        return fOffset >= fMaxOffset ? fMaxOffset : fOffset;
    }
    else
    {
        float fMinOffset = afActorRadius + arCoverEdgeSegment.fOffsetArray[0] + DAT_142c4caf0;
        float fOffset = afEdgeOffset - afActorOffset;
        return fOffset <= fMinOffset ? fMinOffset : fOffset;
    }
}
}   // namespace f4m_141009dc0

// @f4 0x141009e30
namespace f4m_141009e30 {
struct UnkObject_141009e30
{
    int32_t unk00;
    uint32_t unk04;
};

struct SampleKey_141009e30
{
    uint8_t kind;
    uint8_t form;
    uint8_t negative;

    void Reset(uint8_t newKind)
    {
        kind = newKind;
        form = 1;
        negative = 0;
    }
};

struct ScanKey_141009e30
{
    uint8_t kind;
    uint8_t form;
    uint8_t negative;
};

struct Vec3_141009e30
{
    float x;
    float y;
    float z;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142c4b1f0;

extern "C" float FUN_140e04a80(void* object, int index, SampleKey_141009e30* key);
extern "C" float FUN_140e04b60(void* object, int index, ScanKey_141009e30* key);
extern "C" bool FUN_140e04ce0(void* object, int index, SampleKey_141009e30* key, Vec3_141009e30* out);

float FUN_141009e30(UnkObject_141009e30* self, void* object, int kind, int* index)
{
    SampleKey_141009e30 key;
    float value;
    if (kind >= 4)
    {
        key.Reset((uint8_t)kind);
        value = FUN_140e04a80(object, *index, &key);
    }
    else
    {
        ScanKey_141009e30 scanKey = { (uint8_t)kind, 1, 0 };
        value = FUN_140e04b60(object, *index, &scanKey);
    }

    Vec3_141009e30 found = { DAT_145c08da0, DAT_145c08da4, DAT_145c08da8 };
    if (value <= 0.0f)
    {
        const uint8_t shifted = (uint8_t)(self->unk04 >> 2);
        if (shifted & 1)
        {
            key.Reset((uint8_t)kind);
            if (FUN_140e04ce0(object, 0, &key, &found))
                value = (kind >= 4) ? found.x : found.z;
        }
    }
    if (value > 0.0f)
        return value;
    else
        return DAT_142c4b1f0;
}
}   // namespace f4m_141009e30
