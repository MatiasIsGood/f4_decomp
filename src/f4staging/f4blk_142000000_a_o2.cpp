// src/f4staging/f4blk_142000000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14200a0c0
namespace f4m_14200a0c0 {
template <class T> struct MyArray_14200a0c0
{
    T* data;
    uint32_t size;
    uint32_t capacity;
};

struct MySkeleton_14200a0c0
{
    uint8_t pad00[0x18];
    MyArray_14200a0c0<int16_t> m_parentIndices;   // +0x18
    MyArray_14200a0c0<uint8_t> m_bones;           // +0x28
    MyArray_14200a0c0<hkQsTransformf> m_referencePose;  // +0x38
};

struct MyBoneData_14200a0c0
{
    int16_t m_index;   // +0
};

// src: PC_PDB_2019 0x14200a0c0
void FUN_14200a0c0(const MySkeleton_14200a0c0* arSkeletonC,
                   const MyBoneData_14200a0c0* arBoneC,
                   hkQsTransformf& arBoneMS)
{
    const hkQsTransformf* refPose = arSkeletonC->m_referencePose.data;
    int32_t idx = arBoneC->m_index;
    arBoneMS = refPose[idx];

    int32_t parent = arSkeletonC->m_parentIndices.data[arBoneC->m_index];
    if (parent > -1)
    {
        do
        {
            arBoneMS.setMul(refPose[parent], arBoneMS);
            parent = arSkeletonC->m_parentIndices.data[parent];
        } while (parent > -1);
    }
}
}   // namespace f4m_14200a0c0
