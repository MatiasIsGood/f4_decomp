extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

struct Type_141fc0830
{
	Type_141fc0830(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// src: PC_PDB_2019 0x141fc8610
template void hkArray<Type_141fc0830,hkContainerHeapAllocator>::setSize(int);
