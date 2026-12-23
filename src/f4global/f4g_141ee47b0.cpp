extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkbHandIkModifier
{
struct Hand
{
	hkVector4f m_a;
	hkVector4f m_b;
	hkVector4f m_c;
	hkVector4f m_d;
	int m_i0;
	int m_i1;
	short m_s0;
	short m_s1;
	short m_s2;
	short m_s3;
	short m_s4;
	char m_c0;
	char m_c1;
	hkStringPtr m_name;
};
}

// src: PC_PDB_2019 0x141ee47b0
template hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>& hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator>::operator=(hkArray<hkbHandIkModifier::Hand,hkContainerHeapAllocator> const&);
