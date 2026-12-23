// src/f4staging/f4blk_141290000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141290790
namespace f4m_141290790 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct InventoryPreviewBounds {
    unsigned char boundsState[0x30];
    float offsetX;
};
extern float DAT_143807c00;
struct InventoryScreenX {
    const NiPoint3& origin;
    const InventoryPreviewBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= DAT_143807c00 ? int(screenX > DAT_143807c00) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290790
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenX& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_141290790

// @f4 0x141290bb0
namespace f4m_141290bb0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x,float y,float z) : x(x),y(y),z(z) {}
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
};
class NiCamera {
public:
    void WorldPtToScreenPtNoClip(const NiPoint3&, float&, float&, float) const;
};
struct InventoryPreviewVerticalBounds {
    unsigned char boundsState[0x34];
    float halfHeight, centerZ;
};
extern float DAT_143807c18;
struct InventoryScreenBottomEdge {
    const NiPoint3& origin;
    const InventoryPreviewVerticalBounds& bounds;
    NiCamera* const& camera;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset - bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= DAT_143807c18 ? int(screenY > DAT_143807c18) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x141290bb0
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const InventoryScreenBottomEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace f4m_141290bb0
