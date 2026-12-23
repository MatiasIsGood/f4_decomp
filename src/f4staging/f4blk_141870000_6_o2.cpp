// src/f4staging/f4blk_141870000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141876ef0
namespace f4m_141876ef0 {
// src: PC_PDB_2019 0x141876ef0
// Normalizes two vectors (xyz) with one inverse square root.
void FUN_141876ef0(hkVector4f& a, hkVector4f& b)
{
	hkVector4f lenSq;
	lenSq.setAll(a.lengthSquared<3>());
	lenSq.setXYZ_W(lenSq, b.lengthSquared<3>());
	hkVector4f invLen;
	invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
	a.mul(invLen.getComponent<0>());
	b.mul(invLen.getComponent<3>());
}
}   // namespace f4m_141876ef0

// @f4 0x141876f90
namespace f4m_141876f90 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int FUN_141876f90(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
    if (mapToFullPose)
        return boneIndex;
    return offset + boneIndex - partitionStartIndex;
}
}   // namespace f4m_141876f90

// @f4 0x141876fb0
namespace f4m_141876fb0 {
namespace hkMath {

// Returns the larger of the two values, converted to the first argument's type.
template <typename T1, typename T2> T1 max2(T1 x, T2 y) // src: PC_PDB_2019 0x141876fb0
{
    return x > y ? x : static_cast<T1>(y);
}

template short max2<short, short>(short x, short y);

} // namespace hkMath
}   // namespace f4m_141876fb0

// @f4 0x141876fc0
namespace f4m_141876fc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ChainMapping
{
    uint8_t unknown000[0x70];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

ChainMapping* FUN_141876fc0(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 0x70;
    void* memory = object->unknown018(bytes);
    size = bytes / 0x70;
    return static_cast<ChainMapping*>(memory);
}
}   // namespace f4m_141876fc0
