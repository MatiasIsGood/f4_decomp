// src/f4staging/f4blk_142540000_9_o2_mbstarrayheap-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"

// @f4 0x142549f90
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142549f90 {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiPoint2
{
public:
    NiPoint2(float afX, float afY) : x(afX), y(afY) {}

    float x;
    float y;
};

class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2& arStartA, const NiPoint2& arEndA, const NiPoint2& arStartB,
                                   const NiPoint2& arEndB);
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? kData.cLocalBuffer : kData.pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return uiSize; }

    unsigned int uiSize;
};

namespace
{
struct CheckPathAgainstPolygonFunctor
{
    // @f4-second-body 0x14254a8b0
    // src: PC_PDB_2019 0x14254a8b0
    BSContainer::ForEachResult operator()(const NiPoint3A& aStart, const NiPoint3A& aEnd)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < kPath.size - 1; ++i) {
            if (eResult != BSContainer::kContinue)
                break;

            const NiPoint3A* pPoints = static_cast<const NiPoint3A*>(kPath.QBuffer());
            const NiPoint3A& kNext = pPoints[i + 1];
            const NiPoint3A& kCurrent = pPoints[i];
            bIntersects = BSNavmeshMath::Find2DIntersection(NiPoint2(kCurrent.x, kCurrent.y), NiPoint2(kNext.x, kNext.y),
                                                            NiPoint2(aStart.x, aStart.y), NiPoint2(aEnd.x, aEnd.y));
            if (bIntersects)
                eResult = BSContainer::kStop;
        }
        return eResult;
    }

    void* pUnknown00;
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> kPath;
    void* pUnknown20;
    bool bIntersects;
};
}

namespace VelocityObstacle
{
class Polygon
{
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    BSTSmallArray<NiPoint3, 10> Points;
};

class ObstaclePolygon
{
public:
    enum VO_TYPE
    {
        VO_CLOSED = 0
    };

    template <class T>
    void ForEachEdge(T& arFunctor) const;

    Polygon PolygonData;
    VO_TYPE eType;
};

// src: PC_PDB_2019 0x142549f90
template <>
void ObstaclePolygon::ForEachEdge<CheckPathAgainstPolygonFunctor>(CheckPathAgainstPolygonFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < PolygonData.Points.QSize() - 1 && eResult == BSContainer::kContinue; ++i)
    {
        const NiPoint3& kEndPoint = PolygonData.Points[i + 1];
        NiPoint3A kEnd;
        kEnd.x = kEndPoint.x;
        kEnd.y = kEndPoint.y;
        kEnd.z = kEndPoint.z;
        const NiPoint3& kStartPoint = PolygonData.Points[i];
        NiPoint3A kStart;
        kStart.x = kStartPoint.x;
        kStart.y = kStartPoint.y;
        kStart.z = kStartPoint.z;
        eResult = arFunctor(kStart, kEnd);
    }

    if (eType == VO_CLOSED && eResult == BSContainer::kContinue)
    {
        const NiPoint3& kFirstPoint = PolygonData.Points[0];
        NiPoint3A kFirst;
        kFirst.x = kFirstPoint.x;
        kFirst.y = kFirstPoint.y;
        kFirst.z = kFirstPoint.z;
        const NiPoint3& kLastPoint = PolygonData.Points[PolygonData.Points.QSize() - 1];
        NiPoint3A kLast;
        kLast.x = kLastPoint.x;
        kLast.y = kLastPoint.y;
        kLast.z = kLastPoint.z;
        arFunctor(kLast, kFirst);
    }
}
}
}   // namespace f4m_142549f90
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
