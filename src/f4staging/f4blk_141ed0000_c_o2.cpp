// src/f4staging/f4blk_141ed0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141edc6e0
namespace f4m_141edc6e0 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

// src: RTTI.
class hkbModifier : public hkbNode_FUN_1418bb890
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    unsigned char modifierData[0x58 - 0x50];
};

struct hkArrayInternal
{
    hkArrayInternal() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: RTTI.
class hkbFootIkModifier : public hkbModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char fields[0xc8 - 0x58];
    hkArrayInternal m_internalLegData;      // 0xc8
    char tail[0xe0 - 0xd8];
};

// src: PC_PDB_2019 0x141edc6e0
hkbFootIkModifier::hkbFootIkModifier(hkFinishLoadedObjectFlag flag) throw()
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0x67;
}
}   // namespace f4m_141edc6e0

// @f4 0x141edc950
namespace f4m_141edc950 {
// src: PC_PDB_2019 0x141edc950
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

// src: PC_PDB_2019 0x141edc950
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141edc950
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141edc950()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141edc950
{
	char m_pad[0x58];
	RefHolder_141edc950 m_ref;
	char m_tail[0x30];
};

template void hkArrayUtil::destruct<Elem_141edc950>(Elem_141edc950* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141edc950

// @f4 0x141edcad0
namespace f4m_141edcad0 {
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141edcad0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    int value6 = apArg2->m50;
    apArg1->m58 = 0;
    apArg1->m50 = value6;
    void* value8 = apArg2->m58;
    if (apArg2->m58 != 0)
    {
        void* value7 = apArg2->m58;
        HkAddReference(apArg2->m58);
        value8 = value7;
    }
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = value8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = apArg2->m7c;
    apArg1->m7e = apArg2->m7e;
    apArg1->m80 = apArg2->m80;
    apArg1->m82 = apArg2->m82;
    apArg1->m83 = apArg2->m83;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141edcad0

// @f4 0x141edcc10
namespace f4m_141edcc10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edcc10)

struct hkMemoryAllocator_141edcc10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141edcc10 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edcc10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edcc10*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edcc10<Elem_141edcc10>;
}   // namespace f4m_141edcc10

// @f4 0x141edcc70
namespace f4m_141edcc70 {
// src: PC_PDB_2019 0x141edcc70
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

struct Elem_141edcc70
{
	char m_head[88];
	hkReferencedObject* m_ref;
	char m_tail[48];

	~Elem_141edcc70()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141edcc70
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_141edcc70, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141edcc70

// @f4 0x141edcd60
namespace f4m_141edcd60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141edcd60(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141edcd60

// @f4 0x141edcd90
namespace f4m_141edcd90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141edcd90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141edcd90

// @f4 0x141edcf50
namespace f4m_141edcf50 {
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    unsigned short m7c; // +0x7c
    unsigned short m7e; // +0x7e
    unsigned short m80; // +0x80
    unsigned char m82; // +0x82
    unsigned char m83; // +0x83
    unsigned char m84; // +0x84
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_141edcf50(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    void* value8 = apArg2->m58;
    if (apArg2->m58 != 0)
    {
        void* value7 = apArg2->m58;
        HkAddReference(apArg2->m58);
        value8 = value7;
    }
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = value8;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = apArg2->m7c;
    apArg1->m7e = apArg2->m7e;
    apArg1->m80 = apArg2->m80;
    apArg1->m82 = apArg2->m82;
    apArg1->m83 = apArg2->m83;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141edcf50
