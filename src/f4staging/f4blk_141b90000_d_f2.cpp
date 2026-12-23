// src/f4staging/f4blk_141b90000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b9dd10
namespace f4m_141b9dd10 {
// src: PC_PDB_2019 0x141b9dd10
extern float DAT_142c48d68;
struct BSGeometrySegmentSharedData {
    unsigned int unk00; unsigned int unk04; unsigned int unk08; unsigned int unk0c; unsigned int unk10; unsigned int unk14;
    unsigned int* piSegmentStarts; // +0x18
    float* pfCutOffsets;           // +0x20
    volatile long refCount;
};
struct BSGeometrySegment { unsigned int a0; unsigned int a1; unsigned int a2; unsigned int uiNumSubSegments; unsigned int a4; };
class BSGeometrySegmentData {
public:
    virtual ~BSGeometrySegmentData();
    char pad[8];
    BSGeometrySegmentSharedData* spSharedData; // +0x10
    BSGeometrySegment* pSegments;              // +0x18
    void* pSegmentDrawData;                    // +0x20
    unsigned int uiNumDraws;                   // +0x28
    unsigned int uiNumSegments;                // +0x2c
    unsigned int uiTotalNumSegments;           // +0x30
    unsigned int uiTotalNumPrimitives;         // +0x34
    unsigned int uiSegToZeroMap;               // +0x38
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegmentIndex, unsigned int auiSubsegmentIndex);
};
unsigned int BSGeometrySegmentData::FindFirstEmptyCutOffsetEntry(unsigned int auiSegmentIndex, unsigned int auiSubsegmentIndex)
{
    unsigned int seg = auiSegmentIndex;
    if (seg == uiSegToZeroMap) seg = 0;
    unsigned int entry = 0xFFFFFFFF;
    if (seg < uiNumSegments) {
        if (spSharedData) {
            unsigned int start = spSharedData->piSegmentStarts[seg];
            if (auiSubsegmentIndex == 0xFF) entry = start;
            else if (pSegments[start].uiNumSubSegments > auiSubsegmentIndex) entry = start + auiSubsegmentIndex + 1;
        } else if (auiSubsegmentIndex == 0xFF) entry = seg;
    }
    size_t idx = entry;
    float* p = (float*)((char*)spSharedData->pfCutOffsets + (idx * 5 + 1) * 8);
    for (unsigned int i = 0; i < 8; i++) {
        if (DAT_142c48d68 == p[i]) return i;
    }
    return 0xFFFFFFFF;
}
}   // namespace f4m_141b9dd10
