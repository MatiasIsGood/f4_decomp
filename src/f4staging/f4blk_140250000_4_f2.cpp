// src/f4staging/f4blk_140250000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140254390
namespace f4m_140254390 {
// addr: 0x140254390
// src: reasoned; PC_PDB_2019 0x140254390 (Workshop::hknpClosestConnectPointCollector::getSnappedToPoint, params arSnappedToPoint, aCandidateIndex)

struct ParentPtr_140254390
{
    void* pPtr;
};

// smart pointer copy assignment
const ParentPtr_140254390& FUN_14023b410(ParentPtr_140254390* apThis, const ParentPtr_140254390& arOther);

struct MatchingConnectPoint_140254390
{
    char pad00[0x10];
    ParentPtr_140254390 spConnectPoint;   // 0x10
    char pad18[0x48];
    float fDistance;                      // 0x60
    char pad64[0xc];
};

struct hknpClosestConnectPointCollector_140254390
{
    char pad000[0x420];
    MatchingConnectPoint_140254390** pCandidates;         // 0x420
    char pad428[8];
    unsigned int uiCandidateCount;                        // 0x430
    char pad434[0xc];
    MatchingConnectPoint_140254390 ClosestConnectPoint;   // 0x440
};

bool FUN_140254390(const hknpClosestConnectPointCollector_140254390* apThis, ParentPtr_140254390& arSnappedToPoint, unsigned int aCandidateIndex)
{
    bool result = false;
    if (3.402823466e+38F != apThis->ClosestConnectPoint.fDistance) {
        const MatchingConnectPoint_140254390* pPoint;
        if (aCandidateIndex != 0 && aCandidateIndex <= apThis->uiCandidateCount)
            pPoint = apThis->pCandidates[aCandidateIndex - 1];
        else
            pPoint = &apThis->ClosestConnectPoint;
        if (pPoint) {
            FUN_14023b410(&arSnappedToPoint, pPoint->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140254390
