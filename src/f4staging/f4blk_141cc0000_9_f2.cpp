// src/f4staging/f4blk_141cc0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cc90f0
namespace f4m_141cc90f0 {
// A plane equation: normal and offset.  src: reasoned name
struct Plane
{
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

// Six planes and the mask of active ones.  src: reasoned name
struct PlaneSet
{
    Plane m_akPlanes[6];   // 0x00
    uint32_t m_uiMask;     // 0x60
};

// One volume vertex (only x, y, z are used).  src: reasoned name
struct Vertex
{
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fPad;
};

// The volume with its eight vertices.  src: reasoned name
struct Volume
{
    uint8_t m_auUnk000[0x150];
    Vertex m_akVertices[8];  // 0x150
};

// Tests whether every vertex is inside all active planes.  src: reasoned name
bool FUN_141cc90f0(Volume* pVolume, PlaneSet* pPlanes)
{
    uint32_t uiMask = pPlanes->m_uiMask;
    for (int i = 0; i < 6; ++i)
    {
        if ((uiMask & (1u << i)) == 0)
            continue;

        const Plane& plane = pPlanes->m_akPlanes[i];
        for (int j = 0; j < 8; ++j)
        {
            const Vertex& vertex = pVolume->m_akVertices[j];
            float fDot = plane.m_fX * vertex.m_fX + plane.m_fY * vertex.m_fY +
                         plane.m_fZ * vertex.m_fZ - plane.m_fW;
            if (fDot < 0.0f)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141cc90f0
