// src/f4staging/f4blk_141190000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include <stdint.h>

// @f4 0x141196240
namespace f4m_141196240 {
class CountedObject
{
public:
    virtual ~CountedObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&refCount)) DeleteThis(); }

    volatile long refCount;     // 0x08
};

// Stores a counted object in the context of the search behavior.
void FUN_141196240(NiPointer<CountedObject>& target, CountedObject* object)
{
    target = object;
}
}   // namespace f4m_141196240

// @f4 0x141196280
namespace f4m_141196280 {
uint64_t FUN_1411b7670();
uint64_t FUN_14108bbf0(uint64_t, uint64_t);
uint64_t FUN_140390f00(uint64_t, uint64_t);
uint64_t FUN_140e8f060(uint64_t, uint64_t);
uint64_t FUN_140e8f180(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_141196280(uint64_t arg1, uint64_t arg2)
{
    FUN_1411b7670();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14108bbf0(arg2, value261);
    FUN_140390f00(arg1 + 0x8, arg2);
    FUN_140e8f060(arg1 + 0x20, arg2);
    FUN_140e8f180(arg1 + 0x28, arg2);
    const uint32_t value731 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2c);
    const uint32_t value761 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value821 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value761 + 4) <= value821)) {
        FUN_140d0a110(arg2, (value761 + 4));
    }
    const uint32_t value971 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value1001 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value971) + value1001) = value731;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value761 + 4);
    return value1001;
}
}   // namespace f4m_141196280

// @f4 0x141196310
namespace f4m_141196310 {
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

// Two floats read from a source by FUN_140e8f110 (which then adjusts the first when it is out of range).
struct FloatPair
{
	float m_first;   // 0
	float m_second;  // 4
};

// The member at +8, read from a source by FUN_140390fa0 (its contents are not used here).
struct LoadedMember08_141196310
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

// The four-byte member at +0x28, read from a source by FUN_140e8f200 (its contents are not used here).
struct LoadedMember28_141196310
{
	unsigned int unk00;  // 00
};

struct LoadedObject_141196310;

NiRefObject* FUN_14108b190(void* a_source);
void FUN_1411b5d50(LoadedObject_141196310* a_object, void* a_source);
void FUN_140390fa0(LoadedMember08_141196310* a_member, void* a_source);
void FUN_140e8f110(FloatPair* a_pair, void* a_source);
void FUN_140e8f200(LoadedMember28_141196310* a_member, void* a_source);
void FUN_140d06e20(void* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);

// An object loaded from a source: a reference-counted pointer at +0, a member at +8, a float pair at +0x20, a member
// at +0x28 and a four-byte value at +0x2c.
struct LoadedObject_141196310
{
	NiPointer<NiRefObject>   m_pointer;   // 00
	LoadedMember08_141196310 m_member08;  // 08
	FloatPair                m_pair;      // 20
	LoadedMember28_141196310 m_member28;  // 28
	unsigned int             m_value;     // 2C

	void FUN_141196310(void* a_source);
};

// Runs FUN_1411b5d50 on the object first, then assigns the pointer from the source (counted assignment written out)
// and reads every other member in order; the last read is the tail call.
void LoadedObject_141196310::FUN_141196310(void* a_source)
{
	FUN_1411b5d50(this, a_source);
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
	FUN_140390fa0(&m_member08, a_source);
	FUN_140e8f110(&m_pair, a_source);
	FUN_140e8f200(&m_member28, a_source);
	FUN_140d06e20(a_source, &m_value, 4, 4);
}
}   // namespace f4m_141196310

// @f4 0x141196d10
namespace f4m_141196d10 {
void FUN_140e8f060(void*, void*);
void FUN_14108bbf0(void*, void*);

void FUN_141196d10(void* apArg1, void* apArg2)
{
    FUN_14108bbf0(apArg2, *reinterpret_cast<void**>(apArg1));
    FUN_140e8f060(reinterpret_cast<uint8_t*>(apArg1) + 8, apArg2);
}
}   // namespace f4m_141196d10

// @f4 0x141196d50
namespace f4m_141196d50 {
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

// A reference-counted pointer at +0 and a member at +8, both set from one source by FUN_141196d50.
struct PointerAndMember_141196d50
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void FUN_141196d50(void* a_source);
};

void PointerAndMember_141196d50::FUN_141196d50(void* a_source)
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
}   // namespace f4m_141196d50
