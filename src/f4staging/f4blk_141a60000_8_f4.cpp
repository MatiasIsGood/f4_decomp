// src/f4staging/f4blk_141a60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141a68d50
namespace f4m_141a68d50 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);
    const char* m_stringAndFlag;
};
struct NamedEntry {
    NamedEntry(hkFinishLoadedObjectFlag f) : m_name(f) {}
    uint64_t m_id;          // 00
    hkStringPtr m_name;     // 08
};

// Havok type-info finishLoadedObject callback
void FUN_141a68d50(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) NamedEntry(f);
}
}   // namespace f4m_141a68d50

// @f4 0x141a68d80
namespace f4m_141a68d80 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);
    const char* m_stringAndFlag;
};

// Havok type-info finishLoadedObject callback
void FUN_141a68d80(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) hkStringPtr(f);
}
}   // namespace f4m_141a68d80

// @f4 0x141a68f50
namespace f4m_141a68f50 {
// src: PC_PDB_2019 0x141a68f50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141a68f50
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141a68f50
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141a68f50()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141a68f50
{
	hkStringPtr m_str;
	RefHolder_141a68f50 m_ref;
};

template void hkArrayUtil::destruct<Elem_141a68f50>(Elem_141a68f50* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141a68f50
