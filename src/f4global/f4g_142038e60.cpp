extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0
#include "hkPlanarPrelude.h"

namespace hkImage
{
struct ChannelInfo
{
	unsigned int m_offset;
	unsigned int m_pitch;
	unsigned int m_elementStride;
};
}

// src: PC_PDB_2019 0x142038e60
template void hkArrayBase<hkImage::ChannelInfo>::_append(hkMemoryAllocator&, hkImage::ChannelInfo const*, int);
