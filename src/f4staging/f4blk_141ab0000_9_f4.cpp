// src/f4staging/f4blk_141ab0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab91a0
namespace f4m_141ab91a0 {
// Havok 2014.1 hkxSparselyAnimatedString.h
class __declspec(novtable) hkxSparselyAnimatedString : public hkReferencedObject
{
	public:
		virtual ~hkxSparselyAnimatedString();

		hkArray<hkStringPtr> m_strings;
		hkArray<float> m_times;
};

// src: PC_PDB_2019 0x141ab91a0
hkxSparselyAnimatedString::~hkxSparselyAnimatedString()
{
}
}   // namespace f4m_141ab91a0
