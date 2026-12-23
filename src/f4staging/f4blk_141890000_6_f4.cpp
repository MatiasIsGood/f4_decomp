// src/f4staging/f4blk_141890000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141896590
namespace f4m_141896590 {
namespace hkUtf8
{
	__declspec(noalias) int __cdecl utf8FromWide(char* const dst, wchar_t c);

	class Utf8FromWide
	{
	public:
		Utf8FromWide(const wchar_t* s);
		hkArray<char, hkContainerTempAllocator> m_utf8;
	};
}

// src: PC_PDB_2019 0x141896590
hkUtf8::Utf8FromWide::Utf8FromWide(const wchar_t* s)
{
	if( s )
	{
		char buf[4];
		int len = 0;
		for( int i = 0; s[i] != 0; ++i )
		{
			len += utf8FromWide(buf, s[i]);
		}
		m_utf8.setSize(len + 1);
		char* p = m_utf8.begin();
		for( int i = 0; s[i] != 0; ++i )
		{
			p += utf8FromWide(p, s[i]);
		}
		*p = 0;
	}
}
}   // namespace f4m_141896590
