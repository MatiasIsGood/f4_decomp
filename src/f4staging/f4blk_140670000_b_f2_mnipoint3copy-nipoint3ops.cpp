// src/f4staging/f4blk_140670000_b_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14067b640
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14067b640 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// A bounding sphere: centre and radius (PC_PDB_2019 layout, 16 bytes).
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x0
    union
    {
        float m_fRadius;      // 0xc
        int m_iRadiusAsInt;   // 0xc
    };
};

// Walks NiPoint3 positions spread through a vertex buffer (PC_PDB_2019 layout, 24 bytes).
template <class T>
class NiTConvertingStrideIterator
{
public:
    NiTConvertingStrideIterator(const NiTConvertingStrideIterator& arCopy)
        : m_pvCurrentPosition(arCopy.m_pvCurrentPosition),
          m_iStride(arCopy.m_iStride), m_bCompressed(arCopy.m_bCompressed) {}

    const T& operator*() const { return *static_cast<const T*>(m_pvCurrentPosition); }
    NiTConvertingStrideIterator& operator++()
    {
        m_pvCurrentPosition = static_cast<char*>(m_pvCurrentPosition) + m_iStride;
        return *this;
    }
    NiTConvertingStrideIterator operator++(int)
    {
        NiTConvertingStrideIterator kPrevious(*this);
        ++*this;
        return kPrevious;
    }

    void* m_pvCurrentPosition;   // 0x0
    __int64 m_iStride;           // 0x8
    bool m_bCompressed;          // 0x10
};

class NiGeometryDataIteratorNiPoint3 : public NiTConvertingStrideIterator<NiPoint3>
{
};

namespace
{
    // The bound of a face model: the centre of its box, and the distance from there to its farthest vertex.
    void ComputeModelBound(NiBound& arBound, NiGeometryDataIteratorNiPoint3& arIterator, unsigned short auiVertices)   // src: PC_PDB_2019 0x14067b640
    {
        float fMaxRadiusSqr = 0.0f;
        NiGeometryDataIteratorNiPoint3 kBoundsIterator(arIterator);
        const NiPoint3* pkFirst = &*arIterator;

        // Box around the vertices (the first one is looked at twice, the last one never).
        float fMinX = pkFirst->x, fMinY = pkFirst->y, fMinZ = pkFirst->z;
        float fMaxX = fMinX, fMaxY = fMinY, fMaxZ = fMinZ;
        for (unsigned short i = 1; i < auiVertices; i++)
        {
            NiPoint3 kVertex = *kBoundsIterator;
            float fX = kVertex.x, fY = kVertex.y, fZ = kVertex.z;
            if (fMinX > fX)
                fMinX = fX;
            else if (fMaxX < fX)
                fMaxX = fX;
            if (fMinY > fY)
                fMinY = fY;
            else if (fMaxY < fY)
                fMaxY = fY;
            if (fMinZ > fZ)
                fMinZ = fZ;
            else if (fMaxZ < fZ)
                fMaxZ = fZ;
            kBoundsIterator++;
        }

        NiPoint3 kCenter;
        kCenter.x = (fMaxX + fMinX) * 0.5f;
        kCenter.y = (fMaxY + fMinY) * 0.5f;
        kCenter.z = (fMaxZ + fMinZ) * 0.5f;

        // Farthest vertex from the centre.
        NiGeometryDataIteratorNiPoint3 kRadiusIterator(arIterator);
        for (unsigned short i = 0; i < auiVertices; i++)
        {
            NiPoint3 kPoint = *kRadiusIterator;
            kPoint -= kCenter;
            float fSqrDist = kPoint.Dot(kPoint);
            if (fSqrDist > fMaxRadiusSqr)
                fMaxRadiusSqr = fSqrDist;
            kRadiusIterator++;
        }

        arBound.m_kCenter.x = kCenter.x;
        arBound.m_kCenter.y = kCenter.y;
        arBound.m_kCenter.z = kCenter.z;
        arBound.m_fRadius = sqrtf(fMaxRadiusSqr);
    }
}





}   // namespace f4m_14067b640
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
