// src/f4staging/f4blk_140540000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14054f540
namespace f4m_14054f540 {
// src: PC_PDB_2019 0x14054f540
// bool BSTArray<BSFixedString,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The layout follows this function's own bytes:
// the item block is read at +8 (mov rbx, [this + 8]) and the BSTArrayBase subobject sits at +0x18
// (lea r14, [this + 0x18]); the field at +0 is not touched here.
class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* scrapPool;
	void* data;
	unsigned int capacity;
};

class BSFixedString
{
public:
	BSFixedString();

	const char* stringData;
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool FUN_14054f540(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		BSTArrayAllocatorFunctor<A> functor(this);
		bool reserved = FUN_141b10d50(base, functor, requested, sizeof(T));
		if (reserved && initialSize != 0)
		{
			T* items = reinterpret_cast<T*>(data);
			for (unsigned int i = 0; i < initialSize; ++i)
			{
				new (items + i) T();
			}
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<BSFixedString, BSScrapArrayAllocator>::FUN_14054f540(unsigned int, unsigned int);
}   // namespace f4m_14054f540
