// src/f4staging/f4blk_1418a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>

// @f4 0x1418ae060
namespace f4m_1418ae060 {
struct Object;

struct Object
{
    uint8_t pad0[0x151];
    unsigned char m151; // +0x151
};


void FUN_1418ae060(Object* apArg1)
{
    apArg1->m151 = 0;
}
}   // namespace f4m_1418ae060

// @f4 0x1418ae070
namespace f4m_1418ae070 {
struct ScaleObject_1418ad890;

struct SubObject_1418ae070
{
    uint8_t unk00[0x9c];             
    float threshold;                 
};

struct State_1418ae070
{
    uint8_t unk00[0xd0];             
    SubObject_1418ae070* subObject;  
    uint8_t unkD8[0x68];             
    float bound;                     
    uint8_t unk144[0xc];             
    bool active;                     
};
float FUN_1418ad890(ScaleObject_1418ad890*);

void FUN_1418ae070(State_1418ae070* state)
{
    if (!state->active)
        return;

    float value = FUN_1418ad890(reinterpret_cast<ScaleObject_1418ad890*>(state));
    float threshold = state->subObject->threshold;
    if (threshold >= state->bound)
        state->active = !(value > 0.0f);
    else
        state->active = (value >= 0.0f);
}
}   // namespace f4m_1418ae070

// @f4 0x1418ae0e0
namespace f4m_1418ae0e0 {
struct Obj_1418ae0e0
{
    void FUN_1418ae0e0();
};

void Obj_1418ae0e0::FUN_1418ae0e0()
{
}
}   // namespace f4m_1418ae0e0

// @f4 0x1418ae470
namespace f4m_1418ae470 {
extern "C" int DAT_145b02960;
extern "C" unsigned char DAT_142dce238[];
extern "C" void* (*DAT_142c175d0)(unsigned long);
extern "C" void* FUN_141878470(void*);
extern "C" void FUN_1414b0100(void*);
extern "C" void FUN_1419ab740(void*);
extern "C" void* FUN_1419ae420(void*, void*, int, int);

struct HkRefObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkRefObj* o = (HkRefObj*)p;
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

void* FUN_1418ae470(void* a1, void* a2)
{
    void* result;
    void* p = *(void**)a1;
    void* q = ((void**)p)[20];
    if (q != 0)
    {
        void* r = ((void**)q)[36];
        if (r != 0)
        {
            result = ((void* (*)(void*, void*, void*))(*(void***)r)[4])(r, a1, a2);
            if (result != 0)
            {
                return result;
            }
        }
    }
    void** heap = (void **)(((void**)DAT_142c175d0(DAT_145b02960))[11]);
    void* mem = ((void* (*)(void*, unsigned __int64))(*(void***)heap)[1])(heap, 0x30);
    void* binding;
    if (mem != 0)
    {
        binding = FUN_141878470(mem);
    }
    else
    {
        binding = 0;
    }
    void** heap2 = (void **)(((void**)DAT_142c175d0(DAT_145b02960))[11]);
    void* str = ((void* (*)(void*, unsigned __int64))(*(void***)heap2)[1])(heap2, 0x58);
    if (str != 0)
    {
        *(unsigned __int32*)((char*)str + 8) = 0xffff0001;
        *(void**)str = (void*)DAT_142dce238;
        FUN_1414b0100((char*)str + 0x10);
        ((unsigned __int64*)str)[3] = 0;
        ((unsigned __int64*)str)[4] = 0;
        ((unsigned __int32*)str)[10] = 0;
        ((unsigned __int32*)str)[11] = 0x80000000;
        ((unsigned __int64*)str)[6] = 0;
        ((unsigned __int32*)str)[14] = 0;
        ((unsigned __int32*)str)[15] = 0x80000000;
        ((unsigned __int64*)str)[8] = 0;
        ((unsigned __int32*)str)[18] = 0;
        ((unsigned __int32*)str)[19] = 0x80000000;
        ((unsigned __int8*)str)[0x50] = 0;
    }
    else
    {
        str = 0;
    }
    void* old = ((void**)binding)[2];
    if (old != 0 && old != str)
    {
        HkRemoveReference(old);
    }
    ((void**)binding)[2] = str;
    FUN_1419ab740(str);
    void** heap3 = (void **)(((void**)DAT_142c175d0(DAT_145b02960))[11]);
    void* mem3 = ((void* (*)(void*, unsigned __int64))(*(void***)heap3)[1])(heap3, 0x40);
    void* anim = 0;
    if (mem3 != 0)
    {
        void* base = *(void**)a1;
        void* skel = ((void**)((void**)base)[15])[4];
        anim = FUN_1419ae420(mem3, skel, -1, -1);
    }
    void* bindObj = ((void**)binding)[2];
    void* old2 = ((void**)bindObj)[3];
    if (old2 != 0 && old2 != anim)
    {
        HkRemoveReference(old2);
    }
    ((void**)bindObj)[3] = anim;
    return binding;
}
}   // namespace f4m_1418ae470

// @f4 0x1418ae6c0
namespace f4m_1418ae6c0 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                vfn2();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

class hkbEventPayload : public hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __declspec(nothrow) hkbEventBase() : m_id(0), m_payload(nullptr) {}

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

class hkbEventProperty : public hkbEventBase
{
public:
    __declspec(nothrow) hkbEventProperty() : hkbEventBase() {}

    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

typedef signed char hkBool;

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

template <>
void hkArrayUtil::constructWithArray<hkbClipTrigger>(
    hkbClipTrigger* t, int n, const hkbClipTrigger* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbClipTrigger(tcopy[i]);
}
}   // namespace f4m_1418ae6c0

// @f4 0x1418ae8e0
namespace f4m_1418ae8e0 {
// src: PC_PDB_2019 0x1418ae8e0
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

class ClipTrigger_1418ae8e0
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~ClipTrigger_1418ae8e0()
	{
		if (m_pData != 0)
			m_pData->removeReference();
		m_pData = 0;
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

// src: PC_PDB_2019 0x1418ae8e0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<ClipTrigger_1418ae8e0>(ClipTrigger_1418ae8e0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_1418ae8e0

// @f4 0x1418aebf0
namespace f4m_1418aebf0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char m1a; // +0x1a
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

void* FUN_1418aebf0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    int value = apArg2->m8;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    apArg1->m1a = apArg2->m1a;
    return apArg1;
}
}   // namespace f4m_1418aebf0

// @f4 0x1418aecc0
namespace f4m_1418aecc0 {
struct Object;
struct Object2;

struct Object
{
    float m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned char m18;
    unsigned char m19;
    unsigned char m1a;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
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

Object* FUN_1418aecc0(Object* apArg1, float apArg2, Object2* apArg3, unsigned char apArg4, unsigned char apArg5, unsigned char apArg6)
{
    apArg1->m0 = apArg2;
    int value = apArg3->m0;
    apArg1->m10 = 0;
    apArg1->m8 = value;
    void* value3 = apArg3->m8;
    if (apArg3->m8 != 0)
    {
        void* value2 = apArg3->m8;
        HkAddReference(apArg3->m8);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    (&apArg1->m18)[0] = apArg4;
    apArg1->m19 = apArg5;
    apArg1->m1a = apArg6;
    return apArg1;
}
}   // namespace f4m_1418aecc0

// @f4 0x1418aee00
namespace f4m_1418aee00 {
// src: PC_PDB_2019 0x1418aee00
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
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

// src: PC_PDB_2019 0x1418aee00
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem_1418aee00
{
	char m_pad[240];
};

template <typename T, typename A>
class hkArray_1418aee00
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray_1418aee00();
};

// src: PC_PDB_2019 0x1418aee00
template <typename T, typename A>
hkArray_1418aee00<T, A>::~hkArray_1418aee00()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray_1418aee00<Elem_1418aee00, hkContainerHeapAllocator>::~hkArray_1418aee00();
}   // namespace f4m_1418aee00

// @f4 0x1418aee70
namespace f4m_1418aee70 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418aee70)

struct hkMemoryAllocator_1418aee70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418aee70 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1418aee70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418aee70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418aee70<Elem_1418aee70>;
}   // namespace f4m_1418aee70

// @f4 0x1418aeed0
namespace f4m_1418aeed0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase { public: int m_id; int m_pad04; hkRefPtr<hkbEventPayload> m_payload; };
class hkbEventProperty : public hkbEventBase {};
class hkbClipTrigger {
public:
    float m_localTime;            // 00
    int m_pad04;
    hkbEventProperty m_event;     // 08 (payload 10)
    bool m_relativeToEndOfClip;   // 18
    bool m_acyclic;
    bool m_isAnnotation;
};

// src: PC_PDB_2019 0x1418aeed0
template <>
hkArray<hkbClipTrigger, hkContainerHeapAllocator>::~hkArray() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1418aeed0

// @f4 0x1418aefd0
namespace f4m_1418aefd0 {
// src: reasoned - Havok-style reference counted object (count in the low half of +8,
// memory size in the high half; size 0 = not heap owned, never released).
class hkReferencedObject
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void deleteThisReferencedObject();  // 18

	union
	{
		uint32_t memSizeAndRefCount;  // 08
		struct
		{
			uint16_t referenceCount;  // 08
			uint16_t memSize;         // 0A
		};
	};

	void removeReference()
	{
		if (memSize != 0) {
			uint32_t oldValue;
			uint32_t newValue;
			do {
				oldValue = memSizeAndRefCount;
				newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
			} while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, newValue, oldValue) != oldValue);
			if ((uint16_t)newValue == 0)
				deleteThisReferencedObject();
		}
	}
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
	~hkRefPtr();
	T* m_pntr;
};

// src: PC_PDB_2019 0x1418aefd0
template <>
hkRefPtr<hkaDefaultAnimationControl>::~hkRefPtr()
{
	if (m_pntr)
		m_pntr->removeReference();
	m_pntr = 0;
}
}   // namespace f4m_1418aefd0
