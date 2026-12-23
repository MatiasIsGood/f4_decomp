// src/f4staging/f4blk_1410f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410fa670
namespace f4m_1410fa670 {
extern "C" {
    void FUN_140e8f060(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

void FUN_1410fa670(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    FUN_140e8f060((uint8_t*)param_rcx + 0x8);

    void* arg_rdx = *(void**)((uint8_t*)param_rbx);
    FUN_14108bbf0(param_rdi, arg_rdx);
}
}   // namespace f4m_1410fa670

// @f4 0x1410fa6b0
namespace f4m_1410fa6b0 {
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

// A reference-counted pointer at +0 and a member at +8; FUN_1410fa6b0 sets the member, then the pointer, from one source.
struct PointerAndMember_1410fa6b0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_1410fa6b0(void* a_source);
};

void PointerAndMember_1410fa6b0::FUN_1410fa6b0(void* a_source)
{
	FUN_140e8f110(&m_member, a_source);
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
}   // namespace f4m_1410fa6b0

// @f4 0x1410fad60
namespace f4m_1410fad60 {
extern "C" {
    void FUN_140e8f060(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

void FUN_1410fad60(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    FUN_140e8f060((uint8_t*)param_rcx + 0x8);

    void* arg_rdx = *(void**)((uint8_t*)param_rbx);
    FUN_14108bbf0(param_rdi, arg_rdx);
}
}   // namespace f4m_1410fad60

// @f4 0x1410fada0
namespace f4m_1410fada0 {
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

// A reference-counted pointer at +0 and a member at +8; FUN_1410fada0 sets the member, then the pointer, from one source.
struct PointerAndMember_1410fada0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_1410fada0(void* a_source);
};

void PointerAndMember_1410fada0::FUN_1410fada0(void* a_source)
{
	FUN_140e8f110(&m_member, a_source);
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
}   // namespace f4m_1410fada0
