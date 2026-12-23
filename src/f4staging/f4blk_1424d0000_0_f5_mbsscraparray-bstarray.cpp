// src/f4staging/f4blk_1424d0000_0_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include <new>
#include <math.h>

// @f4 0x1424d0b20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424d0b20 {
// src: PC_PDB_2019 0x1424d0b20 (function name, parameters, locals, layouts of Sphere and AngleSinCos)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts of the navmesh types)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

struct AngleSinCos
{
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    int QQuadrant() const
    {
        int iQuadrant = 0;
        if (fSin < 0.0f)
            iQuadrant = 3;
        if (fCos < 0.0f)
            iQuadrant ^= 1;
        return iQuadrant;
    }

    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        float fOtherSin = arOther.fSin;
        float fThisSin = fSin;
        float fThisCos = fCos;
        float fOtherCos = arOther.fCos;
        return AngleSinCos(fOtherCos * fThisCos + fThisSin * fOtherSin, fOtherCos * fThisSin - fOtherSin * fThisCos);
    }

    bool operator<(const AngleSinCos& arOther) const
    {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arOther.QQuadrant();
        if (iQuadrant < iOtherQuadrant)
            return true;
        if (iQuadrant == iOtherQuadrant)
        {
            if ((iQuadrant == 0 || iQuadrant == 3) && fSin < arOther.fSin)
                return true;
            if ((iQuadrant == 1 || iQuadrant == 2) && fSin > arOther.fSin)
                return true;
        }
        return false;
    }

    bool operator>(const AngleSinCos& arOther) const
    {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arOther.QQuadrant();
        if (iQuadrant > iOtherQuadrant)
            return true;
        if (iQuadrant == iOtherQuadrant)
        {
            if ((iQuadrant == 0 || iQuadrant == 3) && fSin > arOther.fSin)
                return true;
            if ((iQuadrant == 1 || iQuadrant == 2) && fSin < arOther.fSin)
                return true;
        }
        return false;
    }

    float fCos;
    float fSin;
};

struct AngleSinCosArc
{
    AngleSinCosArc(const AngleSinCosArc& arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}
    AngleSinCosArc(AngleSinCos arStart, AngleSinCos arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}

    bool WithinRange(const AngleSinCos& arAngle) const
    {
        const AngleSinCos& rFrom = Dir ? End : Start;
        const AngleSinCos& rTo = Dir ? Start : End;
        AngleSinCos angleDelta = arAngle - rFrom;
        AngleSinCos rangeDelta = rTo - rFrom;
        return !(rangeDelta < angleDelta);
    }

    void GetMidAngle(AngleSinCos& arOutMidAngle) const;

    AngleSinCos GetCWDelta() const
    {
        float fStartCos = Start.fCos;
        float fStartSin = Start.fSin;
        float fEndSin = End.fSin;
        float fEndCos = End.fCos;
        AngleSinCos kDelta;
        kDelta.fCos = fEndCos * fStartCos;
        kDelta.fSin = fEndCos * fStartSin;
        kDelta.fCos += fEndSin * fStartSin;
        kDelta.fSin -= fEndSin * fStartCos;
        return kDelta;
    }

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

struct Segment
{
    NiPoint3 Start;
    NiPoint3 End;
};

class BSNavmesh
{
public:
    bool GetEdgeVertices(unsigned short ausTriangle, int aiEdge, NiPoint3* apStart, NiPoint3* apEnd);
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& rhs_) { BSFastNavmeshEdgeHandle::operator=(rhs_); Location = rhs_.Location; return *this; }
};

class BSNavmeshMath
{
public:
    struct CSIResults
    {
        int iType;
        float fParam1;
        NiPoint3 Point1;
        float fParam2;
        NiPoint3 Point2;
    };

    static bool CircleSegmentIntersection(const Sphere& arSphere, const Segment& arSegment, CSIResults& arResults);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase::InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    unsigned int QSize() const { return this->size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { const T* pData = static_cast<const T*>(this->data); return pData[auiIndex]; }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class T1, class T2, class T3>
    unsigned int Add(T1 a1, T2 a2, T3 a3)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (&(*this)[uiIndex]) T(a1, a2, a3);
        return uiIndex;
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMoveCount = (this->size - auiIndex - auiCount) < auiCount ? (this->size - auiIndex - auiCount) : auiCount;
        BSTArrayBase::MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

inline void Unitize(NiPoint2& arPoint)
{
    float fSqrLength = arPoint.x * arPoint.x;
    fSqrLength += arPoint.y * arPoint.y;
    float fLength = sqrtf(fSqrLength);
    if (fLength > 1e-06f)
    {
        float fRecip = 1.0f / fLength;
        arPoint.x *= fRecip;
        arPoint.y *= fRecip;
    }
    else
    {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
    }
}

template <class T, class Compare, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast);
template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast);

template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, Compare& arCompare, unsigned int auiFirst, unsigned int auiLast)
{
    if (auiFirst < auiLast)
    {
        unsigned int uiPivot = ArrayPartitionRecursive(arArray, arCompare, auiFirst, auiLast);
        if (uiPivot > auiFirst)
            ArrayQuickSortRecursive(arArray, arCompare, auiFirst, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arCompare, uiPivot + 1, auiLast);
    }
}

extern const float DAT_1438ad390;
extern const float DAT_1438ad394;
int DAT_1424d0a60(const AngleSinCosArc& arFirst, const AngleSinCosArc& arSecond);

namespace
{

// src: PC_PDB_2019 0x1424d0b20
bool FindBestExitAngle(const BSScrapArray<BSFastNavmeshEdgeLocation>& arClosestEdges, const Sphere& arActorSphere, AngleSinCos& arOutBestExitAngle)
{
    BSScrapArray<AngleSinCosArc> invalidArcsA(arClosestEdges.QSize());

    Segment edgeSegment;
    BSNavmeshMath::CSIResults results;
    for (unsigned int i = 0; i < arClosestEdges.QSize(); ++i)
    {
        if (!arClosestEdges[i].pNavMesh->GetEdgeVertices(arClosestEdges[i].usTriangle, arClosestEdges[i].iEdgeIndex, &edgeSegment.Start, &edgeSegment.End))
            continue;
        NiPoint2 edgeDir;
        edgeDir.x = edgeSegment.End.x - edgeSegment.Start.x;
        edgeDir.y = edgeSegment.End.y - edgeSegment.Start.y;
        NiPoint2 toEnd;
        toEnd.x = edgeSegment.End.x - arActorSphere.Center.x;
        toEnd.y = edgeSegment.End.y - arActorSphere.Center.y;
        if (toEnd.x * edgeDir.y - toEnd.y * edgeDir.x <= 0.0f)
            continue;

        BSNavmeshMath::CircleSegmentIntersection(arActorSphere, edgeSegment, results);
        switch (results.iType)
        {
        case 1:
            {
                NiPoint2 startDir;
                startDir.x = edgeSegment.Start.x - arActorSphere.Center.x;
                startDir.y = edgeSegment.Start.y - arActorSphere.Center.y;
                Unitize(startDir);
                invalidArcsA.Add(AngleSinCos(results.Point1.x, results.Point1.y), AngleSinCos(startDir.x, startDir.y), AD_CW);
            }
            break;
        case 2:
            {
                NiPoint2 endDir;
                endDir.x = edgeSegment.End.x - arActorSphere.Center.x;
                endDir.y = edgeSegment.End.y - arActorSphere.Center.y;
                Unitize(endDir);
                invalidArcsA.Add(AngleSinCos(endDir.x, endDir.y), AngleSinCos(results.Point1.x, results.Point1.y), AD_CW);
            }
            break;
        case 4:
            invalidArcsA.Add(AngleSinCos(results.Point2.x, results.Point2.y), AngleSinCos(results.Point1.x, results.Point1.y), AD_CW);
            break;
        case 5:
            {
                NiPoint2 startDir;
                NiPoint2 endDir;
                startDir.x = edgeSegment.Start.x - arActorSphere.Center.x;
                startDir.y = edgeSegment.Start.y - arActorSphere.Center.y;
                Unitize(startDir);

                endDir.x = edgeSegment.End.x - arActorSphere.Center.x;
                endDir.y = edgeSegment.End.y - arActorSphere.Center.y;
                Unitize(endDir);
                invalidArcsA.Add(AngleSinCos(endDir.x, endDir.y), AngleSinCos(startDir.x, startDir.y), AD_CW);
            }
            break;
        default:
            break;
        }
    }

    bool bValid = invalidArcsA.QSize() != 0;
    unsigned int uiArcCount = invalidArcsA.QSize();
    if (bValid)
    {
        bool bChanged;
        do
        {
            bChanged = false;
            for (unsigned int j = 0; j < uiArcCount && bValid; ++j)
            {
                for (unsigned int i = j + 1; i < uiArcCount && bValid; ++i)
                {
                    AngleSinCosArc& rArcI = invalidArcsA[i];
                    AngleSinCosArc& rArcJ = invalidArcsA[j];
                    bool bStartWithin = rArcJ.WithinRange(rArcI.Start);
                    bool bEndWithin = rArcJ.WithinRange(rArcI.End);
                    if (bStartWithin && !bEndWithin)
                    {
                        invalidArcsA[j].End = rArcI.End;
                    }
                    else if (bStartWithin && bEndWithin)
                    {
                        const AngleSinCos& rJStart = rArcJ.Start;
                        AngleSinCos startDelta = rArcI.Start - rJStart;
                        AngleSinCos endDelta = rArcI.End - rJStart;
                        if (startDelta < endDelta)
                        {
                            bValid = false;
                            continue;
                        }
                    }
                    else if (bEndWithin)
                    {
                        rArcJ.Start = rArcI.Start;
                    }
                    else
                    {
                        continue;
                    }
                    invalidArcsA.RemoveFast(i, 1);
                    uiArcCount = invalidArcsA.QSize();
                    --i;
                    bChanged = true;
                }
            }
        } while (bChanged && bValid);

        if (bValid)
        {
            if (uiArcCount > 1)
                ArrayQuickSort(invalidArcsA, DAT_1424d0a60, 0, uiArcCount - 1);

            BSScrapArray<AngleSinCosArc> validArcs(invalidArcsA.QSize());
            {
                unsigned int i = 0;
                for (; i < invalidArcsA.QSize() - 1; ++i)
                    validArcs.Add(AngleSinCosArc(invalidArcsA[i].End, invalidArcsA[i + 1].Start, AD_CW));
                validArcs.Add(AngleSinCosArc(invalidArcsA[i].End, invalidArcsA[0].Start, AD_CW));
            }

            AngleSinCos bestDelta(DAT_1438ad390, DAT_1438ad394);
            unsigned int uiBestIndex = 0xFFFFFFFF;
            for (unsigned int k = 0; k < validArcs.QSize(); ++k)
            {
                AngleSinCos delta = validArcs[k].GetCWDelta();
                if (delta > bestDelta)
                {
                    bestDelta = delta;
                    uiBestIndex = k;
                }
            }
            bValid = uiBestIndex != 0xFFFFFFFF;
            if (bValid)
                validArcs[uiBestIndex].GetMidAngle(arOutBestExitAngle);
        }
    }
    return bValid;
}

}
}   // namespace f4m_1424d0b20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
