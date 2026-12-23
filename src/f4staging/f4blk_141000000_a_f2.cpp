// src/f4staging/f4blk_141000000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14100a000
namespace f4m_14100a000 {
// Three-component point.
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

// Ring around a centre: inner radius at +0x10, outer radius at +0x14, centre at +0x3c.
struct Ring14100a000 {
    void* unk00;
    void* unk08;
    float innerRadius;
    float outerRadius;
    uint8_t unk18[0x24];
    NiPoint3 center;

    bool FUN_14100a000(const NiPoint3& point, float margin) const;
};

// True when the point lies between the inner radius and the outer radius plus the margin.
bool Ring14100a000::FUN_14100a000(const NiPoint3& point, float margin) const
{
    float distanceSquared = (point - center).SqrLength();
    float outer = margin + outerRadius;
    return distanceSquared >= innerRadius * innerRadius && distanceSquared <= outer * outer;
}
}   // namespace f4m_14100a000

// @f4 0x14100af70
namespace f4m_14100af70 {
// addr: 0x14100af70
// src: reasoned from the cover search layout and callee signatures

struct CoverEdge_14100af70
{
    char pad00[0x4c];
    uint32_t uiCoverKey;    // 0x4c
    char pad50[8];
};

struct CoverEdgeSegment_14100af70
{
    uint32_t uiKey;             // 0x00
    uint32_t pad04;
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10

    bool operator==(const CoverEdgeSegment_14100af70& arRHS) const { return uiKey == arRHS.uiKey && fOffsetArray[0] == arRHS.fOffsetArray[0] && fOffsetArray[1] == arRHS.fOffsetArray[1]; }
};

struct CoverEdgeLocation_14100af70
{
    unsigned short usCoverEdgeIndex;
    unsigned short usCoverEdgeSegmentIndex;
    float fCoverOffset;
};

struct CoverEdgeArray_14100af70
{
    CoverEdge_14100af70* data;  // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    CoverEdge_14100af70& back() { return data[size - 1]; }
    uint32_t FUN_14101b2d0(const CoverEdge_14100af70& arItem);
};

struct CoverEdgeSegmentArray_14100af70
{
    CoverEdgeSegment_14100af70* data;   // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CoverEdgeSegment_14100af70& back() { return data[size - 1]; }
    uint32_t FUN_14101b3e0(const CoverEdgeSegment_14100af70& arItem);
};

struct CoverEdgeLocationArray_14100af70
{
    CoverEdgeLocation_14100af70* data;  // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CoverEdgeLocation_14100af70& back() { return data[size - 1]; }
    uint32_t FUN_141014560(uint32_t auiEdgeIndex, uint32_t auiSegmentIndex, float afCoverOffset);
};

// CombatCoverSearch
struct CoverSearch_14100af70
{
    char pad00[0x88];
    CoverEdgeArray_14100af70 CoverEdgeArray;                    // 0x88
    CoverEdgeSegmentArray_14100af70 CoverEdgeSegmentArray;      // 0xa0
    CoverEdgeLocationArray_14100af70 CoverEdgeLocationArray;    // 0xb8

    const CoverEdgeLocation_14100af70& FUN_14100af70(const CoverEdge_14100af70& arCoverEdge, const CoverEdgeSegment_14100af70& arCoverEdgeSegment, float afCoverOffset);
};

// CombatCoverSearch::AddCoverEdgeLocation
const CoverEdgeLocation_14100af70& CoverSearch_14100af70::FUN_14100af70(const CoverEdge_14100af70& arCoverEdge, const CoverEdgeSegment_14100af70& arCoverEdgeSegment, float afCoverOffset)
{
    uint32_t edgeIndex;
    uint32_t segmentIndex;
    bool bAddSegment = true;
    if (CoverEdgeArray.size != 0 && arCoverEdge.uiCoverKey == CoverEdgeArray.back().uiCoverKey)
    {
        edgeIndex = CoverEdgeArray.size - 1;
        if (arCoverEdgeSegment == CoverEdgeSegmentArray.back())
            bAddSegment = false;
    }
    else
    {
        edgeIndex = CoverEdgeArray.FUN_14101b2d0(arCoverEdge);
    }
    if (bAddSegment)
        segmentIndex = CoverEdgeSegmentArray.FUN_14101b3e0(arCoverEdgeSegment);
    else
        segmentIndex = CoverEdgeSegmentArray.size - 1;
    CoverEdgeLocationArray.FUN_141014560(edgeIndex, segmentIndex, afCoverOffset);
    return CoverEdgeLocationArray.back();
}
}   // namespace f4m_14100af70
