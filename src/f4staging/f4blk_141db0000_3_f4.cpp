// src/f4staging/f4blk_141db0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141db3740
namespace f4m_141db3740 {
// hkBitFieldStorage is not part of the shared headers; its copy assignment is
// compiled into the game, so only its declaration is needed here.
// src: PDB 1.10.155
template <typename T>
struct hkBitFieldStorage
{
	hkBitFieldStorage& operator=(const hkBitFieldStorage& other);

	hkArray<unsigned int, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

// src: PDB 1.10.155
template <typename Storage>
struct hkBitFieldBase
{
	Storage m_storage;
};

// src: PDB 1.10.155
struct hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

namespace hclTransformSetUsage
{
	// src: PDB 1.10.155
	struct TransformTracker
	{
		TransformTracker(const TransformTracker& other);
		~TransformTracker();

		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
}

// The tracker set's array, with the copy routine the game compiles out of line.
struct TransformTrackerArray : public hkArrayBase<hclTransformSetUsage::TransformTracker>
{
	TransformTrackerArray& copyFromArray(hkMemoryAllocator& alloc, const TransformTrackerArray& a, hkTrait::TypeIsClass isClass);
};

// Copies a into this array: reserves room, destroys the elements past the new
// size, assigns the overlapping ones and constructs the rest from a.
// src: PC_PDB_2019 0x141db3740
TransformTrackerArray& TransformTrackerArray::copyFromArray(
	hkMemoryAllocator& alloc,
	const TransformTrackerArray& a,
	hkTrait::TypeIsClass isClass)
{
	int oldSize = m_size;
	int newSize = a.getSize();
	int copiedSize = newSize > oldSize ? oldSize : newSize;

	_reserve(alloc, newSize);

	hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
	copy(m_data, a.m_data, copiedSize);
	hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize, hkTrait::TypeIsClass());

	m_size = newSize;
	return *this;
}
}   // namespace f4m_141db3740
