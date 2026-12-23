// src/f4staging/f4blk_141150000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141150320
namespace f4m_141150320 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_141150320(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141150320

// @f4 0x141150360
namespace f4m_141150360 {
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

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_141150360.
struct PointerAndMember50360
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_141150360(void* a_source);
};

void PointerAndMember50360::FUN_141150360(void* a_source)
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
}   // namespace f4m_141150360

// @f4 0x141150c10
namespace f4m_141150c10 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_141150c10(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apArg1) + 8));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 0x10, apArg2);
}
}   // namespace f4m_141150c10

// @f4 0x141150c60
namespace f4m_141150c60 {
// An object shared through a reference count; the count sits at +8 and the second virtual function destroys it.
class SharedObject {
public:
    virtual void Unk00() throw();
    virtual void Destroy() throw();

    void AddReference() throw() { _InterlockedIncrement(&refCount); }
    void RemoveReference() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            Destroy();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a SharedObject.
struct SharedHandle {
    void Assign(SharedObject* other) throw()
    {
        SharedObject* previous = object;
        if (previous != other) {
            if (other) {
                other->AddReference();
            }
            object = other;
            if (previous) {
                previous->RemoveReference();
            }
        }
    }

    SharedObject* object;
};

struct Source;

// The rest of the holder, copied from the source by FUN_140e8f110.
struct Tail {
    void* data;
};

SharedObject* FUN_14108b190(Source* source) throw();
void FUN_140e8f110(Tail* tail, Source* source) throw();

struct Holder {
    void FUN_141150c60(Source* source) throw();

    SharedHandle first;
    SharedHandle second;
    Tail tail;
};

// Takes the two shared objects of the source and then lets the tail part copy the rest.
void Holder::FUN_141150c60(Source* source) throw()
{
    first.Assign(FUN_14108b190(source));
    second.Assign(FUN_14108b190(source));
    FUN_140e8f110(&tail, source);
}
}   // namespace f4m_141150c60
