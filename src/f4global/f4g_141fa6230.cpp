extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkaPredictiveCompressedAnimationUtil
{
struct Range
{
	hkSimdFloat32 m_min;
	hkSimdFloat32 m_max;
	hkSimdFloat32 m_tolerance;
};
}

// src: PC_PDB_2019 0x141fa6230
template hkArray<hkaPredictiveCompressedAnimationUtil::Range,hkContainerHeapAllocator>::hkArray(int, hkaPredictiveCompressedAnimationUtil::Range const&);
