// src/f4staging/f4blk_141000000_3_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>

// @f4 0x141003d30
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141003d30 {
extern const float DAT_142c48d60;
extern const float DAT_142c4caf0;
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    bool empty() const { return size == 0; }
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer()
    {
        return (uiCapacity & 0x80000000u) ? (void*)aLocalBuffer : pData;
    }
    unsigned int uiCapacity;
    unsigned int uiPad;
    union
    {
        void* pData;
        char aLocalBuffer[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    void Clear()
    {
        if (this->QBuffer())
            this->size = 0;
    }
};

class CombatCoverData
{
public:
    unsigned int uiType;
    unsigned short usPad;
    short sFlags;

    __forceinline bool TestFlag(unsigned int auiBit) const
    {
        return (bool)(((unsigned int)(int)sFlags >> auiBit) & 1);
    }
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverEdge
{
public:
    unsigned char hEdge[0x18];
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverLocation;

class CombatCoverSegment
{
public:
    CombatCoverLocation* pCoverLocation;
    float fOffsetArray[2];
};

class CombatCoverSearchData
{
public:
    unsigned int hActor;
    unsigned int uiFlags;
    unsigned char pad08[0x10];
    float fNavmeshRadius;
    unsigned char pad1C[0x20];
    NiPoint3 ThreatLocation;
    unsigned char pad48[0x78 - 0x48];

    __forceinline bool TestSearchFlag(unsigned int auiBit) const
    {
        return (bool)((uiFlags >> auiBit) & 1);
    }
    bool CheckUseEdges(const CombatCoverData& arData) const;
    bool CheckUseEdgeMiddle(const CombatCoverData& arData) const;
    float GetEdgeOffset(const CombatCoverEdgeSegment& arSegment, unsigned int auiEdge) const;
};

class CombatCoverSearch
{
public:
    unsigned char pad00[0x10];
    CombatCoverSearchData SearchData;
    unsigned char pad88[0x168 - 0x88];
    float fCurrentCoverOffset;
};

class CombatCoverUtilities
{
public:
    static float CalculateReservationWidth(float afWidth);
};

unsigned int FUN_141005930(const CombatCoverEdge& arCoverEdge, const CombatCoverSearchData& arSearchData, float afOffset);
void FUN_1410059c0(BSTSmallArray<float, 32>& arOffsetArray, float afOffset, unsigned int auiDirection, bool abEdge);

static __forceinline unsigned int CalculateCoverDirectionInline(const CombatCoverEdge& arCoverEdge, const CombatCoverSearchData& arSearchData, float afOffset)
{
    NiPoint3 kPos = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * afOffset;
    NiPoint3 kDiff = arSearchData.ThreatLocation - kPos;
    return kDiff.Dot(arCoverEdge.EdgeVector) >= 0.0f ? 1u : 0u;
}

static __forceinline float FloorFloat(float afVal)
{
    float f = (float)(int)afVal;
    if (afVal - f < 0.0f)
        f -= DAT_142c48d60;
    return f;
}

static __forceinline float CeilFloat(float afVal)
{
    float f = (float)(int)afVal;
    return (f - afVal < 0.0f) ? (f + DAT_142c48d60) : f;
}

static __forceinline float ClampFloat(float afVal, float afMin, float afMax)
{
    if (afVal > afMax)
        return afMax;
    if (afVal < afMin)
        return afMin;
    return afVal;
}

class CombatCoverReservation
{
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;

    bool FindCoverReservations(const CombatCoverEdge& arCoverEdge,
                               const CombatCoverEdgeSegment& arCoverEdgeSegment,
                               const CombatCoverSearch* apCoverSearch,
                               BSTSmallArray<float, 32>& arOffsetArray) const;
protected:
    bool CheckOffset(float afOffset, float afWidth) const;
    bool FindClosestFreeSegment(const CombatCoverSegment& arCoverSegment, float afWidth, float afOffset,
                                CombatCoverSegment& arClosestSegment) const;
};

// src: PC_PDB_2019 0x141003d30
bool CombatCoverReservation::FindCoverReservations(const CombatCoverEdge& arCoverEdge,
                                                   const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                   const CombatCoverSearch* apCoverSearch,
                                                   BSTSmallArray<float, 32>& arOffsetArray) const
{
    arOffsetArray.Clear();

    const CombatCoverSearchData& rSearchData = apCoverSearch->SearchData;
    float fWidth;
    if (arCoverEdgeSegment.TestFlag(2))
        fWidth = arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0];
    else
        fWidth = rSearchData.fNavmeshRadius * 2.0f;
    float fReservationWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);

    if (rSearchData.CheckUseEdges(arCoverEdgeSegment))
    {
        float fOffset0 = rSearchData.GetEdgeOffset(arCoverEdgeSegment, 0);
        if (arCoverEdgeSegment.TestFlag(0) && CheckOffset(fOffset0, fReservationWidth))
            FUN_1410059c0(arOffsetArray, fOffset0, 0, true);

        float fOffset1 = rSearchData.GetEdgeOffset(arCoverEdgeSegment, 1);
        if (arCoverEdgeSegment.TestFlag(1) && CheckOffset(fOffset1, fReservationWidth))
            FUN_1410059c0(arOffsetArray, fOffset1, 1, true);
    }

    if (rSearchData.CheckUseEdgeMiddle(arCoverEdgeSegment))
    {
        float fLength = arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0];
        float fCount = FloorFloat(fLength / fReservationWidth);
        if (fCount <= DAT_142c48d60)
            fCount = DAT_142c48d60;
        float fStep = fLength / fCount;
        float fHalfStep = fStep * 0.5f;

        CombatCoverSegment coverSegment;
        coverSegment.pCoverLocation = 0;
        coverSegment.fOffsetArray[0] = arCoverEdgeSegment.fOffsetArray[0];
        coverSegment.fOffsetArray[1] = arCoverEdgeSegment.fOffsetArray[1];

        float fDesired = apCoverSearch->fCurrentCoverOffset;
        if (!rSearchData.TestSearchFlag(9))
        {
            if (fDesired >= 0.0f)
                fDesired = ClampFloat(fDesired, arCoverEdgeSegment.fOffsetArray[0], arCoverEdgeSegment.fOffsetArray[1]);
            else
                fDesired = (arCoverEdgeSegment.fOffsetArray[0] + arCoverEdgeSegment.fOffsetArray[1]) * 0.5f;

            float fMaxStart = fLength - fStep;
            float fScaled = ((fDesired - arCoverEdgeSegment.fOffsetArray[0]) - fHalfStep) / fStep;
            int iIdx = (int)fScaled;
            iIdx += (int)(fScaled - (float)iIdx >= 0.5f);
            float fOffset = (float)iIdx * fStep;
            if (fOffset >= fMaxStart)
                fOffset = fMaxStart;
            fOffset = (fOffset + fHalfStep) + arCoverEdgeSegment.fOffsetArray[0];

            if (SegmentArray.empty())
            {
                fOffset = ClampFloat(fOffset, arCoverEdgeSegment.fOffsetArray[0], arCoverEdgeSegment.fOffsetArray[1]);
                unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                FUN_1410059c0(arOffsetArray, fOffset, uiDir, false);
            }
            else { CombatCoverSegment closestSegment; if (FindClosestFreeSegment(coverSegment, fReservationWidth, fOffset, closestSegment))
            {
                fOffset = ClampFloat(fOffset, closestSegment.fOffsetArray[0], closestSegment.fOffsetArray[1]);
                unsigned int uiDir = FUN_141005930(arCoverEdge, rSearchData, fOffset);
                FUN_1410059c0(arOffsetArray, fOffset, uiDir, false);
            } }
        }
        else
        {
            float fBase = (arCoverEdgeSegment.fOffsetArray[0] + fStep) - DAT_142c4caf0;
            float fInvStep = DAT_142c48d60 / fStep;
            int iStart = (int)CeilFloat((arCoverEdgeSegment.fOffsetArray[0] - fBase) * fInvStep);
            int iEnd = (int)FloorFloat((arCoverEdgeSegment.fOffsetArray[1] - fBase) * fInvStep);
            float fLastOffset = -FLT_MAX;
            for (int i = iStart; i <= iEnd; ++i)
            {
                float fOffset = ((float)i * fStep + fHalfStep) + arCoverEdgeSegment.fOffsetArray[0];
                if (SegmentArray.empty())
                {
                    unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                    FUN_1410059c0(arOffsetArray, fOffset, uiDir, false);
                }
                else { CombatCoverSegment closestSegment; if (FindClosestFreeSegment(coverSegment, fReservationWidth, fOffset, closestSegment))
                {
                    fOffset = ClampFloat(fOffset, closestSegment.fOffsetArray[0], closestSegment.fOffsetArray[1]);
                    if (fabsf(fOffset - fLastOffset) > DAT_142c4caf0)
                    {
                        unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                        FUN_1410059c0(arOffsetArray, fOffset, uiDir, false);
                        fLastOffset = fOffset;
                    }
                } }
            }
        }
    }

    return arOffsetArray.GetSize() > 0;
}
}   // namespace f4m_141003d30
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
