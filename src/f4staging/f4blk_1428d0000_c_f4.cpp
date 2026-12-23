// src/f4staging/f4blk_1428d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1428dc240
namespace f4m_1428dc240 {
// The count of live reference-counted objects, decremented by NiRefObject's destructor.
extern volatile long DAT_145c08e70;

// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
// src: RTTI (??_7NiRefObject@@6B@, the vtable its destructor installs)
class NiRefObject
{
public:
	virtual ~NiRefObject()
	{
		_InterlockedDecrement(&DAT_145c08e70);
	}
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	~NiPointer()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

void FUN_141b11720(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11790(BSTArrayHeapAllocator* a_allocator);

// The array at +0x10: its heap block, then its count; cleared through FUN_141b11720 when it has a block.
struct DebrisArray
{
	struct Allocator
	{
		~Allocator() { FUN_141b11790(&m_block); }
		BSTArrayHeapAllocator m_block;  // 00
	};
	struct Count
	{
		~Count() { FUN_141b10fc0(&m_base); }
		BSTArrayBase m_base;  // 00
	};

	~DebrisArray()
	{
		if (m_allocator.m_block.data) {
			FUN_141b11720(&m_allocator.m_block);
			m_count.m_base.size = 0;
		}
	}

	Allocator m_allocator;  // 00
	Count     m_count;      // 10
};

namespace NVFlex
{
	// src: RTTI (??_7DebrisInstanceData@NVFlex@@6B@, the vtable this destructor installs)
	class DebrisInstanceData : public NiRefObject
	{
	public:
		virtual ~DebrisInstanceData();

		DebrisArray            m_array;     // 10
		NiPointer<NiRefObject> m_object28;  // 28
	};
}

// Releases the pointer at +0x28, clears and tears down the array at +0x10, then the base part.
NVFlex::DebrisInstanceData::~DebrisInstanceData()
{
}
}   // namespace f4m_1428dc240
