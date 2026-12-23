// src/f4staging/f4blk_142560000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>

// @f4 0x142563480
namespace f4m_142563480 {
template <unsigned N>
class BSTSmallArrayHeapAllocator { char storage[N]; };

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t Add(const T& item);
    char data[0x98 - 0x18];
};

namespace VelocityObstacle {

class Polygon
{
public:
    void AddVertex(const NiPoint3& arVertex);

    NiPoint3 BoundsMin;                                             // 0x00
    NiPoint3 BoundsMax;                                             // 0x0c
    BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> > Vertices;  // 0x18
};

// src: PC_PDB_2019 0x142563480
void Polygon::AddVertex(const NiPoint3& arVertex)
{
    float minX = BoundsMin.x;
    BoundsMin.x = (arVertex.x < minX) ? arVertex.x : minX;
    float maxX = BoundsMax.x;
    BoundsMax.x = (arVertex.x > maxX) ? arVertex.x : maxX;
    BoundsMin.y = (arVertex.y < BoundsMin.y) ? arVertex.y : BoundsMin.y;
    BoundsMax.y = (arVertex.y > BoundsMax.y) ? arVertex.y : BoundsMax.y;
    BoundsMin.z = (arVertex.z < BoundsMin.z) ? arVertex.z : BoundsMin.z;
    BoundsMax.z = (arVertex.z > BoundsMax.z) ? arVertex.z : BoundsMax.z;
    Vertices.Add(arVertex);
}

}
}   // namespace f4m_142563480

// @f4 0x142563520
namespace f4m_142563520 {
// Closest polygon edge to a point, then which side of that edge the point lies on.
// src: PDB 1.10.155

class BSNavmeshMath
{
public:
    static float DistanceFromSegment(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                                     bool* outFlag, NiPoint3* outClosest);
    static bool IsPointLeft(const NiPoint3& start, const NiPoint3& end, const NiPoint3& point);
};

// The polygon's point array: the count keeps the top bit of the size as the inline-storage mark,
// and the block below it holds either the heap pointer or the first inline point.
class PolygonPoints
{
public:
    NiPoint3* data() const
    {
        if ((m_base.size >> 31) != 0)
            return reinterpret_cast<NiPoint3*>(const_cast<BSTArrayHeapAllocator*>(&m_alloc));
        return static_cast<NiPoint3*>(m_alloc.data);
    }

    NiPoint3& operator[](uint32_t index) const { return data()[index]; }

    BSTArrayBase m_base;
    BSTArrayHeapAllocator m_alloc;
};

class Polygon
{
public:
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    PolygonPoints m_points;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    uint64_t m_unknown80;
    uint64_t m_unknown88;
    uint64_t m_unknown90;
    uint32_t m_numSides;
};

bool FUN_142563520(Polygon* self, const NiPoint3& point)
{
    float bestDist = FLT_MAX;
    int best = -1;
    for (uint32_t i = 0; i < self->m_numSides - 1; ++i)
    {
        float dist = BSNavmeshMath::DistanceFromSegment(point, self->m_points[i], self->m_points[i + 1], 0, 0);
        if (dist < bestDist)
        {
            bestDist = dist;
            best = i;
        }
    }
    return BSNavmeshMath::IsPointLeft(self->m_points[best], self->m_points[best + 1], point);
}
}   // namespace f4m_142563520

// @f4 0x142563670
namespace f4m_142563670 {
static const float s_kfDenomEpsilon = 0.001f;

// Private: the shared headers do not define the engine's small-array allocator or its 120-byte size yet.
class BSTSmallArrayHeapAllocatorCore
{
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[BUFFER_SIZE + 8];
    } ExtendedBuffer;
};

template <class T, unsigned int COUNT>
class BSTSmallArray : protected BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>::QBuffer())[index];
    }
};

namespace VelocityObstacle
{
    class Polygon
    {
    public:
        struct CheckRayResult
        {
            float fRetFirstIntersection;
            float fRetLastIntersection;
            unsigned int uiRetFirstIntersectionEdge;
            unsigned int uiRetLastIntersectionEdge;
            bool bRetFirstIntersectionSign;
            bool bRetLastIntersectionSign;
        };

        unsigned int CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                              CheckRayResult& arResult) const;

    private:
        NiPoint3 BoundsMin;
        NiPoint3 BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
    };

    // src: PC_PDB_2019 0x142563670
    unsigned int Polygon::CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                                   CheckRayResult& arResult) const
    {
        unsigned int uiCrossings = 0;
        arResult.fRetFirstIntersection = FLT_MAX;
        arResult.bRetFirstIntersectionSign = true;
        arResult.bRetLastIntersectionSign = false;
        arResult.fRetLastIntersection = -FLT_MAX;

        for (unsigned int i = 0; i < Vertices.QSize() - 1; ++i)
        {
            const NiPoint3& arV0 = Vertices[i];
            const NiPoint3& arV1 = Vertices[i + 1];

            float fSide1 = (arRayStart.x - arV1.x) * (arRayEnd.y - arV1.y)
                         - (arRayEnd.x - arV1.x) * (arRayStart.y - arV1.y);
            float fSide0 = (arRayStart.x - arV0.x) * (arRayEnd.y - arV0.y)
                         - (arRayEnd.x - arV0.x) * (arRayStart.y - arV0.y);
            if (fSide0 * fSide1 <= 0.0f)
            {
                float fCross = (arV0.x - arRayStart.x) * (arV1.y - arRayStart.y)
                             - (arV1.x - arRayStart.x) * (arV0.y - arRayStart.y);
                if (fabsf(fCross - (fCross + fSide0 - fSide1)) > s_kfDenomEpsilon)
                {
                    float fT = fCross / (fCross - (fCross + fSide0 - fSide1));
                    if (!abPositiveOnly || fT >= 0.0f)
                    {
                        if (fT < arResult.fRetFirstIntersection)
                        {
                            arResult.fRetFirstIntersection = fT;
                            arResult.uiRetFirstIntersectionEdge = i;
                            arResult.bRetFirstIntersectionSign = fCross >= 0.0f;
                        }
                        if (fT > arResult.fRetLastIntersection)
                        {
                            arResult.fRetLastIntersection = fT;
                            arResult.uiRetLastIntersectionEdge = i;
                            arResult.bRetLastIntersectionSign = fCross >= 0.0f;
                        }
                        ++uiCrossings;
                    }
                }
            }
        }
        return uiCrossings;
    }
}
}   // namespace f4m_142563670
