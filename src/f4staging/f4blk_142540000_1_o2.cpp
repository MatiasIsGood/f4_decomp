// src/f4staging/f4blk_142540000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142541f40
namespace f4m_142541f40 {
// Serialization methods, in vtable order.  src: PDB 1.10.155
struct BSPathingStreamWrite {
    virtual void DoWrite(const void* value) = 0;
    virtual void DoWrite_2(float value) = 0;
    virtual void DoWrite_3(uint64_t value) = 0;
    virtual void DoWrite_4(int64_t value) = 0;
    virtual void DoWrite_5(uint32_t count) = 0;
};

// src: PDB 1.10.155  BSBezierCurve::PointsA / SamplesA
struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct SampleArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct BSBezierCurve {
    PointArray PointsA;
    SampleArray SamplesA;
};

// `anonymous namespace'::WriteBezierCurve  // src: PC_PDB_2019 0x142541f40
void FUN_142541f40(BSPathingStreamWrite& arStream, const BSBezierCurve& arCurve)
{
    uint32_t iSize = arCurve.PointsA.size;
    arStream.DoWrite_5(iSize);
    if (iSize != 0) {
        uintptr_t points = (uintptr_t)arCurve.PointsA.data;
        uintptr_t offset = 0;
        uint64_t remaining = iSize;
        do {
            points = (uintptr_t)arCurve.PointsA.data;
            arStream.DoWrite_2(*(const float*)(offset + points));
            arStream.DoWrite_2(*(const float*)(offset + points + 4));
            arStream.DoWrite_2(*(const float*)(offset + points + 8));
            offset += 12;
            --remaining;
        } while (remaining != 0);
    }
    arStream.DoWrite_5(arCurve.SamplesA.size);
}
}   // namespace f4m_142541f40
