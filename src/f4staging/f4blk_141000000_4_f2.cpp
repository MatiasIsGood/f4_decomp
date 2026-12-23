// src/f4staging/f4blk_141000000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <string.h>

// @f4 0x141004ca0
namespace f4m_141004ca0 {
class CombatCoverLocation;

// Layout not used here; the pdb gives only its size (24 bytes).
class BSNavmeshEdgeHandle {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverSegment {
public:
    CombatCoverSegment(CombatCoverLocation* apCoverLocation, float afStart, float afEnd)
        : pCoverLocation(apCoverLocation), fStart(afStart), fEnd(afEnd) {}

    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class CombatCoverReservation {
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;

protected:
    bool FindClosestFreeSegment(const CombatCoverSegment& arSegment, float afWidth, float afCoverOffset,
                                CombatCoverSegment& arClosestSegment) const;
};

// src: PC_PDB_2019 0x141004ca0
bool CombatCoverReservation::FindClosestFreeSegment(const CombatCoverSegment& arSegment, float afWidth,
                                                    float afCoverOffset, CombatCoverSegment& arClosestSegment) const
{
    bool bFound = false;
    float fBestDistance = FLT_MAX;
    for (uint32_t i = 0; i < SegmentArray.size; ++i) {
        const CombatCoverSegment& rSegment = SegmentArray[i];
        if (rSegment.pCoverLocation == 0 && rSegment.fEnd - rSegment.fStart >= afWidth) {
            float fDistance = 0.0f;
            if (afCoverOffset > rSegment.fEnd) {
                fDistance = afCoverOffset - rSegment.fEnd;
            } else if (afCoverOffset < rSegment.fStart) {
                fDistance = rSegment.fStart - afCoverOffset;
            }
            if (fDistance < fBestDistance) {
                float fHalfWidth = afWidth * 0.5f;
                float fMinStart = rSegment.fStart + fHalfWidth;
                float fStart = arSegment.fStart > fMinStart ? arSegment.fStart : fMinStart;
                float fMaxEnd = rSegment.fEnd - fHalfWidth;
                float fEnd = arSegment.fEnd < fMaxEnd ? arSegment.fEnd : fMaxEnd;
                if (fStart < fEnd) {
                    arClosestSegment = CombatCoverSegment(0, fStart, fEnd);
                    bFound = true;
                    fBestDistance = fDistance;
                    if (fDistance == 0.0f) {
                        break;
                    }
                }
            }
        }
    }
    return bFound;
}
}   // namespace f4m_141004ca0

// @f4 0x141004de0
namespace f4m_141004de0 {
struct CombatCoverLocation;

struct CombatCoverSegment {
    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

class CombatCoverReservation {
 public:
    bool FindSegmentIntersection(const CombatCoverSegment& arSegment1,
                                 const CombatCoverSegment& arSegment2,
                                 float afWidth,
                                 CombatCoverSegment& arIntersectionSegment) const;
};

extern "C" float DAT_142c4b1a0;

// src: PC_PDB_2019 0x141004de0
bool CombatCoverReservation::FindSegmentIntersection(const CombatCoverSegment& arSegment1,
                                                     const CombatCoverSegment& arSegment2,
                                                     float afWidth,
                                                     CombatCoverSegment& arIntersectionSegment) const
{
    afWidth *= DAT_142c4b1a0;
    float start = arSegment1.fStart;
    float lower = afWidth + arSegment2.fStart;
    if (!(start > lower))
        start = lower;
    float end = arSegment1.fEnd;
    float upper = arSegment2.fEnd - afWidth;
    if (!(end < upper))
        end = upper;
    if (!(start >= end))
    {
        CombatCoverSegment segment;
        segment.pCoverLocation = nullptr;
        segment.fStart = start;
        segment.fEnd = end;
        memcpy(&arIntersectionSegment, &segment, sizeof(CombatCoverSegment));
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace f4m_141004de0
