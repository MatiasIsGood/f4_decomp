// src/f4staging/f4blk_141870000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141878000
namespace f4m_141878000 {
typedef int16_t hkInt16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

protected:
    // Assigns a's elements (plain-data version): reallocates exactly when the capacity is too small, then copies.
    // src: PC_PDB_2019 0x141878000
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
            int n = a.getSize();
            m_data = alloc._bufAlloc<T>(n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        copy(m_data, a.m_data, m_size);
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperData::ChainMapping>& hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray(
    hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::ChainMapping>& a, hkTrait::TraitBool<true>);
}   // namespace f4m_141878000

// @f4 0x141878130
namespace f4m_141878130 {
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* memory, int numBytes) = 0;
    virtual void* blockRealloc(void* memory, int numBytes) = 0;
    virtual void* bufAlloc(int& numBytes) = 0;
    virtual void bufFree(void* memory, int numBytes) = 0;
};

struct hkaSkeletonMapperData
{
    struct PartitionMappingRange
    {
        int partitionIndex;
        int rangeIndex;
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        ELEMENT_SIZE = sizeof(T)
    };

    hkArrayBase& copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < array.m_size)
    {
        if (m_capacityAndFlags >= 0)
        {
            allocator->bufFree(m_data, capacity * ELEMENT_SIZE);
        }

        int numBytes = array.m_size * ELEMENT_SIZE;
        m_data = static_cast<T*>(allocator->bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / ELEMENT_SIZE;
    }

    int count = array.m_size;
    m_size = count;
    T* dst = m_data;
    const T* src = array.m_data;
    for (int i = 0; i < count; ++i)
    {
        dst[i] = src[i];
    }
    return *this;
}

template class hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>;
}   // namespace f4m_141878130

// @f4 0x1418781f0
namespace f4m_1418781f0 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

struct hkaSkeletonMapperData {
    struct __declspec(align(16)) SimpleMapping {
        int16_t m_boneA;
        int16_t m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_1418781f0(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray_1418781f0(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }
    int n = a.m_size;
    m_size = n;
    hkaSkeletonMapperData::SimpleMapping* dst = m_data;
    const hkaSkeletonMapperData::SimpleMapping* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_1418781f0

// @f4 0x141878330
namespace f4m_141878330 {
struct Object_141878330
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
    uint32_t unk0c;
};

struct EntryArray_141878330
{
    Object_141878330* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t DAT_14382a4d0;

void FUN_1414d7200(void* lock, void* owner, int size);
void FUN_1414b0180(void*,void*);

void FUN_141878330(EntryArray_141878330* array, const Object_141878330* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x10);

    Object_141878330* slot = &array->data[array->size];
    if (slot != 0)
    {
        FUN_1414b0180((void*)slot, (void*)entry);
        slot->unk08 = entry->unk08;
        slot->unk0a = entry->unk0a;
    }

    ++array->size;
}
}   // namespace f4m_141878330

// @f4 0x1418783b0
namespace f4m_1418783b0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418783b0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::setSize(int n, short const& fill);
}   // namespace f4m_1418783b0

// @f4 0x141878470
namespace f4m_141878470 {
extern void* DAT_142dcc490;

struct Object_141878470
{
    void* vtable;               
    uint32_t unk08;             
    uint32_t unk0c;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint32_t unk20;             
    uint32_t unk24;             
};

void FUN_1414b0100(void* arg);

Object_141878470* FUN_141878470(Object_141878470* object)
{
    object->unk08 = 0xffff0001;
    object->vtable = &DAT_142dcc490;
    uint8_t* base = (uint8_t*)object;
    uint64_t* p10 = (uint64_t*)(base + 0x10);
    *p10 = 0;
    *(uint64_t*)(base + 0x18) = 0;
    *(uint32_t*)(base + 0x20) = 0;
    *(uint32_t*)(base + 0x24) = 0x80000000;
    FUN_1414b0100(base + 0x28);
    return object;
}
}   // namespace f4m_141878470

// @f4 0x141878770
namespace f4m_141878770 {
// hkbAnimationBindingSet::clear
// src: PC_PDB_2019 0x141878770

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
};

class hkbAssetBundle : public hkReferencedObject {
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    void clear();

    hkArray<hkbAssetBundle*> m_assetBundles;                       // 10
    hkArray<hkRefPtr<hkbAnimationBindingWithTriggers> > m_bindings; // 20
};

void hkbAnimationBindingSet::clear()
{
    m_bindings.clear();
    const int numBundles = m_assetBundles.getSize();
    for (int i = 0; i < numBundles; ++i) {
        if (m_assetBundles[i] != 0) {
            m_assetBundles[i]->removeReference();
        }
    }
    m_assetBundles.clear();
}
}   // namespace f4m_141878770

// @f4 0x141878870
namespace f4m_141878870 {
// src: PC_PDB_2019 0x141878870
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

// src: PC_PDB_2019 0x141878870
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141878870
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141878870()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141878870
{
	char m_pad[0x10];
	RefHolder_141878870 m_ref;
};

template void hkArrayUtil::destruct<Elem_141878870>(Elem_141878870* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141878870

// @f4 0x141878930
namespace f4m_141878930 {
void FUN_1414b0100(void*);

void* FUN_141878930(void* apArg1)
{
    FUN_1414b0100(apArg1);
    return apArg1;
}
}   // namespace f4m_141878930

// @f4 0x1418789a0
namespace f4m_1418789a0 {
// src: PC_PDB_2019 0x1418789a0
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

struct Elem_1418789a0
{
	char m_head[16];
	hkReferencedObject* m_ref;

	~Elem_1418789a0()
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

// src: PC_PDB_2019 0x1418789a0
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
template hkArray<Elem_1418789a0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_1418789a0

// @f4 0x141878a90
namespace f4m_141878a90 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141878a90 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141878a90();
};

hkRefPtr_141878a90::~hkRefPtr_141878a90() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141878a90

// @f4 0x141878af0
namespace f4m_141878af0 {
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

void FUN_141878af0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141878af0

// @f4 0x141878b50
namespace f4m_141878b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void FUN_140003110(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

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

Object* FUN_141878b50(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141878b50

// @f4 0x141878bd0
namespace f4m_141878bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418784c0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141878bd0(hkObj* self, uint32_t flags) {
    FUN_1418784c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141878bd0

// @f4 0x141878c30
namespace f4m_141878c30 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkbAnimationBindingWithTriggers
{
    struct Trigger
    {
        char pad[0x10];
        hkReferencedObject* m_event;   // 0x10

        ~Trigger()
        {
            if (m_event)
                m_event->removeReference();
            m_event = 0;
        }
    };
};

template <typename T>
class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141878c30
template <>
void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkbAnimationBindingWithTriggers::Trigger* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Trigger();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkbAnimationBindingWithTriggers::Trigger));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_141878c30

// @f4 0x141878d10
namespace f4m_141878d10 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141878d10
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141878d10
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbAnimationBindingWithTriggers
{
public:
    struct Trigger
    {
        float            m_time;
        hkbEventProperty m_event;
    };
};

template void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::clear();
}   // namespace f4m_141878d10

// @f4 0x141878dc0
namespace f4m_141878dc0 {
// src: PC_PDB_2019 0x141878dc0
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

struct Elem_141878dc0
{
	char m_head[16];
	hkReferencedObject* m_ref;

	~Elem_141878dc0()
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

// src: PC_PDB_2019 0x141878dc0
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
template hkArray<Elem_141878dc0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141878dc0
