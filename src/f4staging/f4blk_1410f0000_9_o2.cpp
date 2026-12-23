// src/f4staging/f4blk_1410f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410f9550
namespace f4m_1410f9550 {
extern "C" void FUN_140e8f060(void* self, void* arg);
extern "C" void FUN_14108bbf0(void* self, void* arg);

extern "C" void FUN_1410f9550(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140e8f060(p + 8, arg);
    FUN_140e8f060(p + 0x10, arg);
    FUN_14108bbf0(arg, *reinterpret_cast<void**>(p));
}
}   // namespace f4m_1410f9550

// @f4 0x1410f9590
namespace f4m_1410f9590 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and members at +8 and +0x10; FUN_1410f9590 sets the members, then the pointer,
// from one source.
struct PointerAndMembers_1410f9590
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_first;    // 08
	Member08               m_second;   // 10

	void FUN_1410f9590(void* a_source);
};

void PointerAndMembers_1410f9590::FUN_1410f9590(void* a_source)
{
	FUN_140e8f110(&m_first, a_source);
	FUN_140e8f110(&m_second, a_source);
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1410f9590

// @f4 0x1410f9c20
namespace f4m_1410f9c20 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_1410f9c20(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_1410f9c20

// @f4 0x1410f9c60
namespace f4m_1410f9c60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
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
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* FUN_14108b190(void* a_source);
void FUN_140e8f110(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_1410f9c60.
struct PointerAndMember_1410f9c60
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_1410f9c60(void* a_source);
};

void PointerAndMember_1410f9c60::FUN_1410f9c60(void* a_source)
{
	NiRefObject* object = FUN_14108b190(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	FUN_140e8f110(&m_member, a_source);
}
}   // namespace f4m_1410f9c60
