// src/f4staging/f4blk_141a60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141a6a010
namespace f4m_141a6a010 {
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

struct hkRefPtr_141a6a010 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a6a010();
};

hkRefPtr_141a6a010::~hkRefPtr_141a6a010() {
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
}   // namespace f4m_141a6a010

// @f4 0x141a6a070
namespace f4m_141a6a070 {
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

void FUN_141a6a070(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a6a070

// @f4 0x141a6a0c0
namespace f4m_141a6a0c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a69b10(void* self);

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

hkObj* target_141a6a0c0(hkObj* self, uint32_t flags) {
    FUN_141a69b10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a6a0c0

// @f4 0x141a6a120
namespace f4m_141a6a120 {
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141a6a120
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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

typedef short hkInt16;

class hkaMeshBinding
{
public:
    struct Mapping
    {
        hkArray<hkInt16, hkContainerHeapAllocator> m_mapping;
    };
};

template void hkArrayBase<hkaMeshBinding::Mapping>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141a6a120

// @f4 0x141a6a1f0
namespace f4m_141a6a1f0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a6a1f0)

struct hkMemoryAllocator_141a6a1f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141a6a1f0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141a6a1f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141a6a1f0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141a6a1f0<Elem_141a6a1f0>;
}   // namespace f4m_141a6a1f0

// @f4 0x141a6a250
namespace f4m_141a6a250 {
// src: PC_PDB_2019 0x141a6a250
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			A& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkaMeshBinding
{
	struct Mapping
	{
		hkArray<short, hkContainerHeapAllocator> m_map;
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a6a250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

// src: PC_PDB_2019 0x141a6a250
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArrayBase<hkaMeshBinding::Mapping>::clear();
}   // namespace f4m_141a6a250

// @f4 0x141a6a300
namespace f4m_141a6a300 {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;
extern hkContainerTempAllocator DAT_14382a4c8;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

namespace hkaMeshBinding
{
	struct Mapping
	{
		hkArray<short, hkContainerHeapAllocator> m_map;
	};
}


// src: PC_PDB_2019 0x141a6a300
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

// src: PC_PDB_2019 0x141a6a300
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkaMeshBinding::Mapping, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141a6a300

// @f4 0x141a6a3c0
namespace f4m_141a6a3c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a6a3c0)

struct hkMemoryAllocator_141a6a3c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141a6a3c0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141a6a3c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141a6a3c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141a6a3c0<Elem_141a6a3c0>;
}   // namespace f4m_141a6a3c0

// @f4 0x141a6a440
namespace f4m_141a6a440 {
void FUN_1414b01b0(void* object);

void FUN_141a6a440(void* object)
{
    if (object != 0)
        FUN_1414b01b0(object);
}
}   // namespace f4m_141a6a440

// @f4 0x141a6a460
namespace f4m_141a6a460 {
void FUN_1414b01c0();

void FUN_141a6a460(void)
{
    FUN_1414b01c0();
    return;
}
}   // namespace f4m_141a6a460

// @f4 0x141a6a470
namespace f4m_141a6a470 {
void FUN_1414b01b0(void*);

void* FUN_141a6a470(void* apArg1)
{
    FUN_1414b01b0(apArg1);
    return apArg1;
}
}   // namespace f4m_141a6a470

// @f4 0x141a6a4c0
namespace f4m_141a6a4c0 {
void FUN_141a6a4c0()
{
}
}   // namespace f4m_141a6a4c0

// @f4 0x141a6a4d0
namespace f4m_141a6a4d0 {
void FUN_141a6a4d0()
{
}
}   // namespace f4m_141a6a4d0

// @f4 0x141a6a4e0
namespace f4m_141a6a4e0 {
extern unsigned char DAT_145b0af10[];

void* FUN_141a6a4e0()
{
    return DAT_145b0af10;
}
}   // namespace f4m_141a6a4e0

// @f4 0x141a6a4f0
namespace f4m_141a6a4f0 {
void FUN_141a6a4f0()
{
}
}   // namespace f4m_141a6a4f0

// @f4 0x141a6a500
namespace f4m_141a6a500 {
extern unsigned char DAT_145b0af60[];

void* FUN_141a6a500()
{
    return DAT_145b0af60;
}
}   // namespace f4m_141a6a500

// @f4 0x141a6a510
namespace f4m_141a6a510 {
extern uint8_t DAT_142dce780;

void FUN_141a6a510(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dce780;
    }
}
}   // namespace f4m_141a6a510

// @f4 0x141a6a530
namespace f4m_141a6a530 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141a6a530(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a6a530

// @f4 0x141a6a540
namespace f4m_141a6a540 {
extern unsigned char DAT_142dce780[];

void* FUN_141a6a540()
{
    return DAT_142dce780;
}
}   // namespace f4m_141a6a540

// @f4 0x141a6a550
namespace f4m_141a6a550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dce780[];

Object* FUN_141a6a550(Object* apArg1)
{
    apArg1->m0 = DAT_142dce780;
    return apArg1;
}
}   // namespace f4m_141a6a550

// @f4 0x141a6a560
namespace f4m_141a6a560 {
// src: PC_PDB_2019 0x141a6a560  static void* hkbBehaviorGraphStringData::operator new(unsigned __int64, void* p)
void* FUN_141a6a560(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6a560

// @f4 0x141a6a570
namespace f4m_141a6a570 {
extern unsigned char DAT_145b0afe0[];

void* FUN_141a6a570()
{
    return DAT_145b0afe0;
}
}   // namespace f4m_141a6a570

// @f4 0x141a6a580
namespace f4m_141a6a580 {
class hkBaseObject {
public:
    virtual void cleanupLoadedObjecthkbBlendCurveUtils();
};

// src: PC_PDB_2019 0x141a6a580
void hkBaseObject::cleanupLoadedObjecthkbBlendCurveUtils() {}
}   // namespace f4m_141a6a580

// @f4 0x141a6a590
namespace f4m_141a6a590 {
extern unsigned char DAT_145b0b030[];

void* FUN_141a6a590()
{
    return DAT_145b0b030;
}
}   // namespace f4m_141a6a590

// @f4 0x141a6a5a0
namespace f4m_141a6a5a0 {
extern unsigned char DAT_145b0b080[];

void* FUN_141a6a5a0()
{
    return DAT_145b0b080;
}
}   // namespace f4m_141a6a5a0

// @f4 0x141a6a5b0
namespace f4m_141a6a5b0 {
void FUN_141a6a5b0()
{
}
}   // namespace f4m_141a6a5b0

// @f4 0x141a6a5c0
namespace f4m_141a6a5c0 {
void FUN_1414b01b0(void* ptr);

void FUN_141a6a5c0(void* object)
{
    if (object != 0)
        FUN_1414b01b0((uint8_t*)object + 0x20);
}
}   // namespace f4m_141a6a5c0

// @f4 0x141a6a5e0
namespace f4m_141a6a5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};


void FUN_1414b01c0(void*);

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

void FUN_141a6a5e0(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    FUN_1414b01c0(&apArg1->m20);
}
}   // namespace f4m_141a6a5e0

// @f4 0x141a6a640
namespace f4m_141a6a640 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_1414b01b0(void*);

void* FUN_141a6a640(Object* apArg1)
{
    FUN_1414b01b0(&apArg1->m20);
    return apArg1;
}
}   // namespace f4m_141a6a640

// @f4 0x141a6a670
namespace f4m_141a6a670 {
void FUN_141a6a670()
{
}
}   // namespace f4m_141a6a670

// @f4 0x141a6a680
namespace f4m_141a6a680 {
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

struct hkRefPtr_141a6a680 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a6a680();
};

hkRefPtr_141a6a680::~hkRefPtr_141a6a680() {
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
}   // namespace f4m_141a6a680

// @f4 0x141a6a710
namespace f4m_141a6a710 {
void FUN_141a6a710()
{
}
}   // namespace f4m_141a6a710

// @f4 0x141a6a720
namespace f4m_141a6a720 {
void FUN_141a6a720()
{
}
}   // namespace f4m_141a6a720

// @f4 0x141a6a730
namespace f4m_141a6a730 {
// src: PC_PDB_2019 0x141a6a730  
struct FUN_141a6a730
{
    FUN_141a6a730();
};

FUN_141a6a730::FUN_141a6a730()
{
}
}   // namespace f4m_141a6a730

// @f4 0x141a6a740
namespace f4m_141a6a740 {
// src: PC_PDB_2019 0x141a6a740  static void* hknpMotionCinfo::operator new(unsigned __int64, void* p)
void* FUN_141a6a740(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6a740

// @f4 0x141a6a750
namespace f4m_141a6a750 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141a6a750(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141a6a750

// @f4 0x141a6a770
namespace f4m_141a6a770 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141a6a770(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141a6a770
