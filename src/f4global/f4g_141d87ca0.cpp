extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#define clearAndDeallocate FUN_141d87ca0
#include "hkPlanarPrelude.h"

namespace hknpShapeScalingUtil
{
struct ShapePair
{
	~ShapePair();
	unsigned __int64 m_a;
	unsigned __int64 m_b;
};
}

// src: PC_PDB_2019 0x141d87ca0
template hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::~hkArray();
