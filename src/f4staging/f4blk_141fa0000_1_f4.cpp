// src/f4staging/f4blk_141fa0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa1190
namespace f4m_141fa1190 {
// src: PC_PDB_2019 0x141fa1190
// Havok/Animation/Animation/Animation/Interleaved/hkaInterleavedUncompressedAnimation.cpp

class hkaAnimation
{
public:
	virtual ~hkaAnimation();
protected:
	hkaAnimation(const hkaAnimation& that);
private:
	char m_pad[48];
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
	hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation& that);
private:
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_transforms;
	hkArray<float, hkContainerHeapAllocator> m_floats;
};

hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaInterleavedUncompressedAnimation& that)
	: hkaAnimation(that)
{
	m_transforms = that.m_transforms;
	m_floats = that.m_floats;
}
}   // namespace f4m_141fa1190
