// src/f4staging/f4blk_141e20000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e25170
namespace f4m_141e25170 {
extern void FUN_14165bf20(void* signal, unsigned char value);

// Signal slots of a shape; the mutated signal object starts at offset zero.
struct hknpShapeSignals
{
    unsigned char slots[0x10];
};

// hknpShape base fields occupy the first 0x30 bytes; the convex radius lives
// at 0x14, the axis-aligned box at 0x30 and the signals at 0x50.
struct hknpDummyShape
{
    unsigned char basePrefix[0x14];
    float m_convexRadius;
    unsigned char baseSuffix[0x18];
    hkAabb m_aabb;
    hknpShapeSignals m_signals;

    void setAabb(const hkAabb& aabb);
};

// src: PC_PDB_2019 0x141e25170
void hknpDummyShape::setAabb(const hkAabb& aabb)
{
    if (!m_aabb.equals(aabb) || m_convexRadius != 0.0f)
    {
        m_aabb = aabb;
        m_convexRadius = 0.0f;
        FUN_14165bf20(&m_signals, 1);
    }
}
}   // namespace f4m_141e25170
