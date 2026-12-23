// src/f4staging/f4blk_142030000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142038c70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142038c70 {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019) via Geiger-1; body mirrors the compiler-generated member-wise copy; hkArray assignment is the prelude inline copyFromArray (2014 SDK hkArray.inl:136-148, hkArray.inl:576-580, TypeIsClass path)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkImage {
	enum DataType { DT_DUMMY };
	enum UsageType { UT_DUMMY };
	struct ChannelInfo {
		unsigned int m_offset;
		unsigned int m_pitch;
		unsigned short m_elementStride;
		hkEnum<enum hkImage::DataType, unsigned char> m_dataType;
		hkEnum<enum hkImage::UsageType, unsigned char> m_usage;
	};
	struct Descriptor {
		unsigned int m_imageWidth;
		unsigned int m_imageHeight;
		hkArray<hkImage::ChannelInfo, hkContainerHeapAllocator> m_channelInfos;
		hkImage::Descriptor& operator=(const hkImage::Descriptor& __that);
	};
};

hkImage::Descriptor& hkImage::Descriptor::operator=(const hkImage::Descriptor& __that)
{
	m_imageWidth = __that.m_imageWidth;
	m_imageHeight = __that.m_imageHeight;
	m_channelInfos = __that.m_channelInfos;
	return *this;
}
}   // namespace f4m_142038c70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
