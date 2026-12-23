// src/f4staging/f4blk_140290000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140296b30
namespace f4m_140296b30 {
extern "C" float DAT_142c4b1f0;

// Computes the Euclidean distance between two 2D points, or returns a default if the second point is null.
// src: reasoned name
float Distance2D_140296b30(float* p1, float* p2)
{
    if (p2 == 0)
    {
        return DAT_142c4b1f0;
    }

    float dx = p1[0] - p2[0];
    float dy = p1[1] - p2[1];
    return sqrtf(dx * dx + dy * dy);
}
}   // namespace f4m_140296b30

// @f4 0x140296bb0
namespace f4m_140296bb0 {
struct Point2
{
    float x;
    float y;

    bool FUN_140296bb0(const Point2* other, uint32_t radius) const;
};

// True when other lies strictly inside the given radius of this point, or equals it when the radius is zero.
bool Point2::FUN_140296bb0(const Point2* other, uint32_t radius) const
{
    bool inside = false;
    if (other)
    {
        if (radius)
        {
            float dx = x - other->x;
            float dy = y - other->y;
            if (dx * dx + dy * dy < static_cast<float>(radius * radius))
                inside = true;
        }
        else if (x == other->x && y == other->y)
            inside = true;
    }
    return inside;
}
}   // namespace f4m_140296bb0

// @f4 0x140296c50
namespace f4m_140296c50 {
struct NiPoint2 {
    float x;
    float y;
};

// Returns whether segment p1-p2 intersects segment p3-p4 (collinear segments count as intersecting).
bool FUN_140296c50(const NiPoint2* p1, const NiPoint2* p2, const NiPoint2* p3, const NiPoint2* p4)
{
    if (!p1 || !p2 || !p3 || !p4) {
        return false;
    }

    float low;
    float high;

    float ax = p2->x - p1->x;
    float bx = p3->x - p4->x;
    if (ax < 0) {
        low = p2->x;
        high = p1->x;
    } else {
        high = p2->x;
        low = p1->x;
    }
    if (bx > 0) {
        if (high < p4->x || p3->x < low) {
            return false;
        }
    } else {
        if (high < p3->x || p4->x < low) {
            return false;
        }
    }

    float ay = p2->y - p1->y;
    float by = p3->y - p4->y;
    if (ay < 0) {
        low = p2->y;
        high = p1->y;
    } else {
        high = p2->y;
        low = p1->y;
    }
    if (by > 0) {
        if (high < p4->y || p3->y < low) {
            return false;
        }
    } else {
        if (high < p3->y || p4->y < low) {
            return false;
        }
    }

    float cx = p1->x - p3->x;
    float cy = p1->y - p3->y;
    float f = ay * bx - ax * by;
    float e = ax * cy - ay * cx;
    float d = by * cx - bx * cy;
    if (f == 0) {
        return true;
    }
    if (f > 0) {
        if (d < 0 || d > f) {
            return false;
        }
        if (e < 0 || e > f) {
            return false;
        }
    } else {
        if (d > 0 || d < f) {
            return false;
        }
        if (e > 0 || e < f) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140296c50

// @f4 0x140296e20
namespace f4m_140296e20 {
// src: PC_PDB_2019 (class NiPoint2, 8 bytes)
struct NiPoint2
{
    float x;
    float y;
};

// src: PC_PDB_2019 (class TESRegionPoint, 8 bytes)
class TESRegionPoint
{
public:
    static bool PointLiesOnLine(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, const TESRegionPoint* apTest, float afDelta);

    NiPoint2 Point;
};

// src: PC_PDB_2019 0x140296e20
bool TESRegionPoint::PointLiesOnLine(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, const TESRegionPoint* apTest, float afDelta)
{
    const float fDeltaSq = afDelta * afDelta;
    if (!apVertex1 || !apVertex2 || !apTest || afDelta < 0.0f)
        return false;

    const float fLineX = apVertex1->Point.x - apVertex2->Point.x;
    const float fLineY = apVertex1->Point.y - apVertex2->Point.y;
    const float fLineSq = fLineX * fLineX + fLineY * fLineY;
    const float fDist1X = apTest->Point.x - apVertex1->Point.x;
    const float fDist1Y = apTest->Point.y - apVertex1->Point.y;
    const float fDist1Sq = fDist1X * fDist1X + fDist1Y * fDist1Y;
    const float fDist2X = apTest->Point.x - apVertex2->Point.x;
    const float fDist2Y = apTest->Point.y - apVertex2->Point.y;
    const float fDist2Sq = fDist2X * fDist2X + fDist2Y * fDist2Y;
    if (fDist1Sq + fLineSq == fDist2Sq)
    {
        if (fDist1Sq <= fDeltaSq)
            return true;
    }
    else if (fDist2Sq + fLineSq == fDist1Sq)
    {
        if (fDist2Sq <= fDeltaSq)
            return true;
    }
    else if (fDist1Sq + fLineSq > fDist2Sq)
    {
        const float fAlong = (fDist1Sq + fLineSq - fDist2Sq) / (sqrtf(fLineSq) * 2.0f);
        if (fDist1Sq - fAlong * fAlong <= fDeltaSq)
            return true;
    }
    return false;
}
}   // namespace f4m_140296e20
