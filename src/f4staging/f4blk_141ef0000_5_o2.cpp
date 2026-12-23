// src/f4staging/f4blk_141ef0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5190
namespace f4m_141ef5190 {
// src: PC_PDB_2019 0x141ef5190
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

// src: PC_PDB_2019 0x141ef5190
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder_141ef5190
{
public:
	hkReferencedObject* m_p;

	~RefHolder_141ef5190()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_141ef5190
{
	char m_pad[8];
	RefHolder_141ef5190 m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem_141ef5190>(Elem_141ef5190* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_141ef5190

// @f4 0x141ef52a0
namespace f4m_141ef52a0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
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

Object2* FUN_141ef52a0(Object2* apArg1, Object* apArg2)
{
    int value = apArg2->m0;
    apArg1->m8 = 0;
    apArg1->m0 = value;
    void* value3 = apArg2->m8;
    if (apArg2->m8 != 0)
    {
        void* value2 = apArg2->m8;
        HkAddReference(apArg2->m8);
        value3 = value2;
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = value3;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace f4m_141ef52a0

// @f4 0x141ef5360
namespace f4m_141ef5360 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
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
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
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

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray();
    __forceinline void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    __forceinline void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEventBase {
public:
    int m_id;                               // 00
    hkRefPtr<hkbEventPayload> m_payload;    // 08
};
class hkbEventProperty : public hkbEventBase {};
class hkbSenseHandleModifier {
public:
    struct Range {
        hkbEventProperty m_event;   // 00
        float m_minDistance;        // 10
        float m_maxDistance;        // 14
        bool m_ignoreHandle;        // 18
    };
};

// src: PC_PDB_2019 0x141ef5360
template <>
hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator>::~hkArray() {
    clear();
    releaseMemory();
}
}   // namespace f4m_141ef5360

// @f4 0x141ef5440
namespace f4m_141ef5440 {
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

void FUN_141ef5440(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141ef5440

// @f4 0x141ef5470
namespace f4m_141ef5470 {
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

void FUN_141ef5470(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef5470

// @f4 0x141ef5610
namespace f4m_141ef5610 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    __forceinline void operator=(const hkRefPtr& rp)
    {
        *this = rp.m_pntr;
    }

    T* m_pntr;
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

class hkbSenseHandleModifier
{
public:
    struct Range
    {
        Range& operator=(const Range& __that);

        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x141ef5610
hkbSenseHandleModifier::Range& hkbSenseHandleModifier::Range::operator=(const Range& __that)
{
    m_event.m_id = __that.m_event.m_id;
    m_event.m_payload = __that.m_event.m_payload;
    m_minDistance = __that.m_minDistance;
    m_maxDistance = __that.m_maxDistance;
    m_ignoreHandle = __that.m_ignoreHandle;
    return *this;
}
}   // namespace f4m_141ef5610

// @f4 0x141ef5700
namespace f4m_141ef5700 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ef3500(void* self);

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

hkObj* target_141ef5700(hkObj* self, uint32_t flags) {
    FUN_141ef3500(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xf0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef5700

// @f4 0x141ef5760
namespace f4m_141ef5760 {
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

class hkbSenseHandleModifier {
public:
    struct Range {
        uint64_t m_unk00;
        hkRefPtr<hkReferencedObject> m_event;   // 08
        uint64_t m_unk10;
        uint64_t m_unk18;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ef5760
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkbSenseHandleModifier::Range));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ef5760

// @f4 0x141ef5840
namespace f4m_141ef5840 {
struct HashSlot_141ef5840
{
    uint32_t value;
};

struct HashTable_141ef5840
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141ef5840* slot, void* key, HashTable_141ef5840* table, int capacity, int mode);

HashSlot_141ef5840* FUN_141ef5840(HashTable_141ef5840* table, HashSlot_141ef5840* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ef5840

// @f4 0x141ef5890
namespace f4m_141ef5890 {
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
    // src: PC_PDB_2019 0x141ef5890
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141ef5890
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

class hkbSenseHandleModifier
{
public:
    struct Range
    {
        hkbEventProperty m_event;
        float            m_minDistance;
        float            m_maxDistance;
        hkBool           m_ignoreHandle;
    };
};

template void hkArrayBase<hkbSenseHandleModifier::Range>::clear();
}   // namespace f4m_141ef5890

// @f4 0x141ef5940
namespace f4m_141ef5940 {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator DAT_14382a4d0;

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

class hkxMaterial : public hkReferencedObject
{
};

struct Range_141ef5940
{
    ~Range_141ef5940()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    char pad00[8];
    hkxMaterial* m_pntr;    // 0x08
    char pad10[0x20 - 0x10];
};

struct hkArray_141ef5940
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void FUN_141ef5940();

    Range_141ef5940* m_data;   // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

void hkArray_141ef5940::FUN_141ef5940()
{
    Range_141ef5940* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Range_141ef5940();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        DAT_14382a4d0.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * 32);
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141ef5940

// @f4 0x141ef5a10
namespace f4m_141ef5a10 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
        }
    }

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkbEventPayload : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    void operator=(const hkRefPtr<T>& p)
    {
        T* e = p.m_pntr;
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* m_pntr;
};

struct hkBool
{
    char m_bool;
};

class hkbEventBase
{
public:
    int m_id;                               // 0x00
    hkRefPtr<hkbEventPayload> m_payload;    // 0x08
};

class hkbEventProperty : public hkbEventBase
{
};

namespace hkbSenseHandleModifier
{
    struct Range
    {
        hkbEventProperty m_event;   // 0x00
        float m_minDistance;        // 0x10
        float m_maxDistance;        // 0x14
        hkBool m_ignoreHandle;      // 0x18
    };
}

template <class T>
struct hkArrayBase
{
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ef5a10
template <>
void hkArrayBase<hkbSenseHandleModifier::Range>::copy(hkbSenseHandleModifier::Range* dst, const hkbSenseHandleModifier::Range* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i].m_event.m_id = src[i].m_event.m_id;
        dst[i].m_event.m_payload = src[i].m_event.m_payload.m_pntr;
        dst[i].m_minDistance = src[i].m_minDistance;
        dst[i].m_maxDistance = src[i].m_maxDistance;
        dst[i].m_ignoreHandle = src[i].m_ignoreHandle;
    }
}
}   // namespace f4m_141ef5a10

// @f4 0x141ef5c70
namespace f4m_141ef5c70 {
struct Local20_141ef5c70 {
    uint64_t unk00;  
    uint64_t unk08;  
};

struct Local30_141ef5c70 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
};

struct Result_141ef5c70;
struct Arg6_141ef5c70;

struct Arg2_141ef5c70 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38();  
    virtual void unk40();  
    virtual void unk48();  
    virtual void unk50();  
    virtual void unk58();  
    virtual void unk60();  
    virtual void unk68();  
    virtual void unk70(void* arg, Local30_141ef5c70* out);  
    virtual void unk78();  
    virtual Result_141ef5c70* unk80(void* arg);  
};

struct Result_141ef5c70 {
    virtual void unk00();  
    virtual void unk08();  
    virtual void unk10();  
    virtual void unk18();  
    virtual void unk20();  
    virtual void unk28();  
    virtual void unk30();  
    virtual void unk38(Local20_141ef5c70* out, float value, Arg6_141ef5c70* extra);  
};

void FUN_141654370(Local20_141ef5c70* out, Local30_141ef5c70* in, void* context);
void FUN_1419f7500(Arg6_141ef5c70* extra, void* target);

void FUN_141ef5c70(void* arg1, Arg2_141ef5c70* arg2, void* arg3, float arg4, void* arg5, Arg6_141ef5c70* arg6)
{
    Local20_141ef5c70 local20;
    Local30_141ef5c70 local30;
    if (arg5 != 0) {
        arg2->unk70(arg5, &local30);
        Result_141ef5c70* result = arg2->unk80(arg5);
        FUN_141654370(&local20, &local30, arg3);
        if (result != 0) {
            FUN_1419f7500(arg6, arg5);
            result->unk38(&local20, arg4, arg6);
        }
    }
}
}   // namespace f4m_141ef5c70

// @f4 0x141ef5d20
namespace f4m_141ef5d20 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
private:
    unsigned char nodeState[0x48];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

extern const hkVector4f DAT_143828650;     // g_vectorfConstants[HK_QUADREAL_0001]
extern const hkVector4f DAT_143828470;     // g_vectorfConstants[HK_QUADREAL_0]

// src: RTTI.
class hkbModifier : public hkbNode_FUN_1418bb520 {
public:
    hkbModifier() throw() : hkbNode_FUN_1418bb520(0x58), enabled(true) {}
    virtual void Update();
protected:
    hkBool enabled;               // 0x50
    char pad51[15];
};

// src: RTTI.
class hkbSetWorldFromModelModifier : public hkbModifier {
public:
    hkbSetWorldFromModelModifier() throw();
    virtual void Update();
private:
    hkVector4f m_translation;       // 0x60
    hkQuaternionf m_rotation;       // 0x70
    hkBool m_setTranslation;        // 0x80
    hkBool m_setRotation;           // 0x81
};

// src: PC_PDB_2019 0x141ef5d20
hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier() throw()
{
    m_translation = DAT_143828470;
    m_rotation.m_vec = DAT_143828650;
    m_setTranslation = true;
    m_setRotation = true;
}
}   // namespace f4m_141ef5d20

// @f4 0x141ef5d70
namespace f4m_141ef5d70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

extern unsigned char DAT_142def588[];
extern unsigned char DAT_142ea0c98[];
void FUN_1416550a0(void*, void*, int);
void FUN_1418bb5a0(void*, void*);

void* FUN_141ef5d70(Object2* apArg1, Object* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142ea0c98;
    FUN_1416550a0(&apArg1->m60, &apArg2->m60, 0x22);
    return apArg1;
}
}   // namespace f4m_141ef5d70

// @f4 0x141ef5dd0
namespace f4m_141ef5dd0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ef5d70(uint64_t, uint64_t);

void FUN_141ef5dd0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x90));
  if (value1 == 0) {
    return;
  }
  FUN_141ef5d70((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ef5dd0

// @f4 0x141ef5e20
namespace f4m_141ef5e20 {
struct Object_141ef5e20
{
    char pad00[0x60];
    __m128 unk60;   
    __m128 unk70;   
    uint8_t flag80;        
    uint8_t flag81;        
};

struct Target_141ef5e20
{
    char pad00[0x14];
    int16_t offset;   
};

void FUN_141ef5e20(Object_141ef5e20* obj, void* unused, Target_141ef5e20** targetPtr)
{
    if (obj->flag80 != 0)
    {
        Target_141ef5e20* target = *targetPtr;
        __m128 value = obj->unk60;
        *(__m128*)((uint8_t*)target + target->offset) = value;
    }

    if (obj->flag81 != 0)
    {
        Target_141ef5e20* target = *targetPtr;
        __m128 value = obj->unk70;
        *(__m128*)((uint8_t*)target + target->offset + 0x10) = value;
    }
}
}   // namespace f4m_141ef5e20

// @f4 0x141ef5e60
namespace f4m_141ef5e60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void FUN_141ef5e60(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141ef5e60

// @f4 0x141ef5e70
namespace f4m_141ef5e70 {
// src: PC_PDB_2019 0x141ef5e70

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_SET_WORLD_FROM_MODEL = 0x58
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbSetWorldFromModelModifier : public hkbModifier
{
public:
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_reserved[8];                 // 0x58
    float m_translation[4];             // 0x60
    float m_rotation[4];                // 0x70
    bool m_setTranslation;              // 0x80
    bool m_setRotation;                 // 0x81
};

hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_SET_WORLD_FROM_MODEL;
    }
}
}   // namespace f4m_141ef5e70

// @f4 0x141ef5eb0
namespace f4m_141ef5eb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbSetWorldFromModelModifier : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141ef5eb0 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkbSetWorldFromModelModifier::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141ef5eb0

// @f4 0x141ef5ee0
namespace f4m_141ef5ee0 {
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

void FUN_141ef5ee0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ef5ee0

// @f4 0x141ef5f30
namespace f4m_141ef5f30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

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

hkObj* target_141ef5f30(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef5f30

// @f4 0x141ef5f90
namespace f4m_141ef5f90 {
extern void* DAT_1465773a8;
extern uint8_t DAT_14386448b;

struct Object_141ef5f90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
};

uint8_t FUN_141ef5f90(Object_141ef5f90* object)
{
    void* fn = DAT_1465773a8;
    if (fn == 0)
        return DAT_14386448b;
    uint64_t arg = object->field10 & ~(uint64_t)1;
    return ((uint8_t (*)(uint64_t))fn)(arg);
}
}   // namespace f4m_141ef5f90

// @f4 0x141ef5fb0
namespace f4m_141ef5fb0 {
struct Object;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    unsigned int m60;
    uint8_t pad64[0x4];
    void* m68;
    int32_t m70;
};

extern unsigned char DAT_142ea0d78[];
void FUN_1418bb520(void*, int) throw();
void* FUN_141ef5fb0(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x59);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = DAT_142ea0d78;
    (&apArg1->m58)[0] = 0;
    apArg1->m68 = 0;
    (&apArg1->m60)[0] = 0xffffffff;
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace f4m_141ef5fb0
