// src/f4staging/f4blk_141ed0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141edd0d0
namespace f4m_141edd0d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141ed8d40(void* self);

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

hkObj* target_141edd0d0(hkObj* self, uint32_t flags) {
    FUN_141ed8d40(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141edd0d0

// @f4 0x141edd130
namespace f4m_141edd130 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141edd130)

struct hkMemoryAllocator_141edd130 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141edd130 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141edd130 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141edd130& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141edd130<Elem_141edd130>;
}   // namespace f4m_141edd130

// @f4 0x141edd190
namespace f4m_141edd190 {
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
    // src: PC_PDB_2019 0x141edd190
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

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_141edd190

// @f4 0x141edd270
namespace f4m_141edd270 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd270
{
    uint32_t value;
};

struct HashTable_141edd270
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141edd270* FUN_141edd270(HashTable_141edd270* table, HashSlot_141edd270* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd270

// @f4 0x141edd2c0
namespace f4m_141edd2c0 {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd2c0
{
    uint32_t value;
};

struct HashTable_141edd2c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ed2640*, void*, HashTable_141ed2640*, int, int);

HashSlot_141edd2c0* FUN_141edd2c0(HashTable_141edd2c0* table, HashSlot_141edd2c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_141ed2640*>(slot), key, reinterpret_cast<HashTable_141ed2640*>(table), capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141edd2c0

// @f4 0x141edd310
namespace f4m_141edd310 {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141edd310
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}

    __m128 m_quad;
};

// An hkVector4f constant in the game's data (the default ground position).
extern const hkVector4f DAT_143828470;

class hkaFootPlacementIkSolver;

class hkbFootIkModifier
{
public:
    struct InternalLegData
    {
        InternalLegData() : m_groundPosition(DAT_143828470), m_footIkSolver(0) {}

        hkVector4f                m_groundPosition;
        hkaFootPlacementIkSolver* m_footIkSolver;
    };
};

template void hkArrayBase<hkbFootIkModifier::InternalLegData>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141edd310

// @f4 0x141edd3a0
namespace f4m_141edd3a0 {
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
    // src: PC_PDB_2019 0x141edd3a0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::clear();
}   // namespace f4m_141edd3a0

// @f4 0x141edd460
namespace f4m_141edd460 {
// src: PC_PDB_2019 0x140060630 (twin 0x141edd460)

struct hkMemoryAllocator_141edd460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141edd460 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141edd460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141edd460*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141edd460<Elem_141edd460>;
}   // namespace f4m_141edd460

// @f4 0x141edd4c0
namespace f4m_141edd4c0 {
// src: PC_PDB_2019 0x141edd4c0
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

struct Elem_141edd4c0
{
	char m_head[88];
	hkReferencedObject* m_ref;
	char m_tail[48];

	~Elem_141edd4c0()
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

// src: PC_PDB_2019 0x141edd4c0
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
template hkArray<Elem_141edd4c0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141edd4c0

// @f4 0x141edd590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141edd590 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141edd590

struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventProperty
{
    int m_id;
    int m_reserved;
    hkbEventPayload* m_payload;

    __forceinline void operator=(const hkbEventProperty& other)
    {
        m_id = other.m_id;
        hkbEventPayload* newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

namespace hkbFootIkModifier
{
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_verticalError;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        char m_hitSomething;
        char m_isPlantedMS;
        char m_isOriginalAnkleTransformMSSet;
    };
}

void FUN_141edd590(hkbFootIkModifier::Leg* dst, const hkbFootIkModifier::Leg* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141edd590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141edd8a0
namespace f4m_141edd8a0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;
extern __m128 DAT_143828470;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkbFootIkModifier
{
struct InternalLegData
{
    __m128 m_values;
    unsigned __int64 m_zero;
    unsigned __int64 m_pad;

    InternalLegData()
    {
        _mm_store_ps(reinterpret_cast<float*>(this), DAT_143828470);
        m_zero = 0;
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141edd8a0
template <>
void hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkbFootIkModifier::InternalLegData));
    }
    int count = size - m_size;
    hkbFootIkModifier::InternalLegData* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbFootIkModifier::InternalLegData();
    }
    m_size = size;
}
}   // namespace f4m_141edd8a0

// @f4 0x141edd930
namespace f4m_141edd930 {
enum hkbNodeType { HKB_NODE_TYPE_MODIFIER = 0x5e };
extern "C" void FUN_1414b0100(void* stringPtr);
extern "C" void* DAT_142e9ef78;   // hkbGetHandleOnBoneModifier vtable

class Flag {
public:
    Flag() { m_value = 1; }
    unsigned char m_value;
};

class hkbNode {
public:
    hkbNode(hkbNodeType type);
    char m_pad[0x50];
};

class hkbGetHandleOnBoneModifier : public hkbNode {
public:
    hkbGetHandleOnBoneModifier();

    Flag m_flag;                    // +0x50
    void* m_handleOut;              // +0x58
    void* m_localFrameName;         // +0x60
    short m_ragdollBoneIndex;       // +0x68
    short m_animationBoneIndex;     // +0x6a
};

// src: PC_PDB_2019 0x141edd930
hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier()
    : hkbNode(HKB_NODE_TYPE_MODIFIER)
{
    ((void**)this)[m_flag.m_value - 1] = &DAT_142e9ef78;
    m_handleOut = nullptr;
    FUN_1414b0100(&m_localFrameName);
    m_ragdollBoneIndex = -1;
    m_animationBoneIndex = -1;
}
}   // namespace f4m_141edd930

// @f4 0x141edd980
namespace f4m_141edd980 {
extern uint8_t DAT_142def588[];
extern uint8_t DAT_142e9ef78[];
extern void FUN_1414b0180(uint64_t, uint64_t);
extern void FUN_1418bb5a0(void);

uint64_t * FUN_141edd980(uint64_t *argument1,int64_t argument2)
{
  FUN_1418bb5a0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142def588);
  *(uint8_t *)(argument1 + 10) = *(uint8_t *)(argument2 + 0x50);
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e9ef78);
  argument1[0xb] = 0;
  FUN_1414b0180((uint64_t)(argument1 + 0xc), (uint64_t)(argument2 + 0x60));
  *(uint16_t *)(argument1 + 0xd) = *(uint16_t *)(argument2 + 0x68);
  *(uint16_t *)((int64_t)argument1 + 0x6a) = *(uint16_t *)(argument2 + 0x6a);
  return argument1;
}
}   // namespace f4m_141edd980

// @f4 0x141edd9f0
namespace f4m_141edd9f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* m58; // +0x58
    unsigned char m60; // +0x60
};


extern unsigned char DAT_142e9ef78[];
void FUN_1414b01c0(void*);
void FUN_14171ccb0(void*);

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

void FUN_141edd9f0(Object* apArg1)
{
    apArg1->m0 = DAT_142e9ef78;
    FUN_1414b01c0(&apArg1->m60);
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    FUN_14171ccb0(apArg1);
}
}   // namespace f4m_141edd9f0

// @f4 0x141edda60
#pragma push_macro("g_vectorfConstants")
namespace f4m_141edda60 {
#define g_vectorfConstants DAT_143828450

class hkLocalFrame;
class hkLocalFrameGroup;
class hkbCharacter;

class hkLocalFrameCollector : public hkReferencedObject {
public:
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() throw() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    (&m_character)[0] = 0;
    (&m_animationBoneIndex)[0] = -1;
  }
  __forceinline void setRigidBody(hkReferencedObject *rb) throw() {
    if (rb) rb->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = rb;
  }
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *localFrameName) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  virtual void addFrame(const hkLocalFrame *frame, float distance);
  void setRigidBody(hkReferencedObject *rb) throw();
  void setCharacterAndBone(hkbCharacter *character, short animationBoneIndex) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkLocalFrame {
public:
  virtual ~hkLocalFrame();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

struct hkaSkeletonX {
  struct LocalFrameOnBone {
    const hkLocalFrame *m_localFrame;
    short m_boneIndex;
  };
  char pad[0x68];
  hkArray<LocalFrameOnBone> m_localFrames;
};
struct hkbCharacterSetupX {
  char pad[0x20];
  hkaSkeletonX *m_skeleton;
};

class hkbRagdollInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual hkReferencedObject *getRigidBodyOfBone(int boneIndex);
  __forceinline hkReferencedObject *getRigidBody(int boneIndex) throw() { return getRigidBodyOfBone(boneIndex); }
};

class hkbCharacter {
public:
  char pad0[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char pad1[0x78 - 0x50];
  hkbCharacterSetupX *m_setup;
};

class hkbPhysicsLock {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void lock();
  virtual void unlock();
  __forceinline void lockSafe() throw() { lock(); }
  __forceinline void unlockSafe() throw() { unlock(); }
};

class hkbPhysicsInterface : public hkReferencedObject {
public:
  hkbPhysicsLock m_lock;
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual const hkLocalFrame *getLocalFrame(hkReferencedObject *rigidBody);
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void getCharacterOfRigidBody(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute);
  __forceinline const hkLocalFrame *getFrame(hkReferencedObject *rigidBody) throw() { return getLocalFrame(rigidBody); }
  __forceinline void getCharacter(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute) throw() {
    getCharacterOfRigidBody(out, rigidBody, attribute);
  }
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

extern int FUN_1416549e0(const char *src) throw();

class hkbGetHandleOnBoneModifier {
public:
  virtual void activate(const hkbContext &context);

  char m_pad[0x58 - 8];
  hkbHandle *m_handleOut;
  hkStringPtr m_localFrameName;
  short m_ragdollBoneIndex;
  short m_animationBoneIndex;
};

// src: PC_PDB_2019 0x141edda60
void hkbGetHandleOnBoneModifier::activate(const hkbContext &context) {
  if (m_handleOut) {
    m_handleOut->clear();
    if (m_ragdollBoneIndex >= 0) {
      hkbRagdollInterface *ragdoll = context.m_character ? context.m_character->m_ragdollInterface : 0;
      hkbPhysicsInterface *physics = context.getPhysicsInterface();
      if (ragdoll && physics) {
        hkReferencedObject *rigidBody = ragdoll->getRigidBody(m_ragdollBoneIndex);
        if (rigidBody) {
          const char *name = m_localFrameName.cString();
          if (name && FUN_1416549e0(name) > 0) {
            const hkLocalFrame *localFrame = physics->getFrame(rigidBody);
            if (localFrame) {
              hkbClosestLocalFrameCollector collector(m_localFrameName.cString());
              collector.setRigidBody(rigidBody);
              localFrame->getNearby(hkVector4f::getZero(), 3.40282e+38f, collector);
              if (collector.m_handle.isValid()) {
                *m_handleOut = collector.m_handle;
                physics->m_lock.lockSafe();
                hkbCharacter *character;
                physics->getCharacter(character, m_handleOut->m_rigidBody, 0x1400);
                physics->m_lock.unlockSafe();
                m_handleOut->m_character = character;
              }
            }
          } else {
            m_handleOut->m_character = context.m_character;
            m_handleOut->setRigidBody(rigidBody);
          }
        }
      }
    } else if (m_animationBoneIndex != -1) {
      const char *name = m_localFrameName.cString();
      if (name && FUN_1416549e0(name) > 0) {
        const hkaSkeletonX *skeleton = context.m_character->m_setup->m_skeleton;
        if (skeleton) {
          const hkLocalFrame *localFrame = 0;
          const int boneIndex = m_animationBoneIndex;
          for (int i = 0; i < skeleton->m_localFrames.getSize(); i++) {
            if (skeleton->m_localFrames[i].m_boneIndex == boneIndex) {
              localFrame = skeleton->m_localFrames[i].m_localFrame;
              break;
            }
            if (skeleton->m_localFrames[i].m_boneIndex > boneIndex)
              break;
          }
          if (localFrame) {
            hkbClosestLocalFrameCollector collector(m_localFrameName.cString());
            collector.setCharacterAndBone(context.m_character, m_animationBoneIndex);
            localFrame->getNearby(hkVector4f::getZero(), 3.40282e+38f, collector);
            if (collector.m_handle.isValid())
              *m_handleOut = collector.m_handle;
          }
        }
      } else {
        m_handleOut->m_character = context.m_character;
        m_handleOut->m_animationBoneIndex = m_animationBoneIndex;
      }
    } else {
      m_handleOut->m_character = context.m_character;
    }
  }
}
}   // namespace f4m_141edda60
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141eddee0
namespace f4m_141eddee0 {
// src: PC_PDB_2019 0x141eddee0

struct hkRefObj_141eddee0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141eddee0 {
    uint8_t unk00[0x58];
    hkRefObj_141eddee0* m_pntr;
};

void target_141eddee0(hkbClipTrigger_141eddee0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141eddee0

// @f4 0x141eddf50
namespace f4m_141eddf50 {
extern void FUN_1414b01e0(uint64_t, uint64_t);
extern uint64_t FUN_1419b65e0(uint64_t, uint64_t);

uint8_t FUN_141eddf50(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int64_t value2;
  bool value3;
  bool value4;
  uint8_t value5;

  value1 = *(int64_t *)(argument1 + 0x10);
  if (*(short *)(argument1 + 0x68) < 0) {
    if (value1 != 0) {
      value2 = FUN_1419b65e0((uint64_t)(value1), (uint64_t)("ragdollBoneIndex"));
      if (value2 != 0) goto finish;
    }
    value3 = false;
  }
  else {
finish:
    value3 = true;
  }
  if (*(short *)(argument1 + 0x6a) < 0) {
    if (value1 != 0) {
      value1 = FUN_1419b65e0((uint64_t)(value1), (uint64_t)("animationBoneIndex"));
      if (value1 != 0) goto done;
    }
    value4 = false;
  }
  else {
done:
    value4 = true;
  }
  if ((value3) && (value4)) {
    FUN_1414b01e0((uint64_t)(argument3), (uint64_t)("The animation and the ragdoll bone cannot both be set."));
    value5 = 0;
  }
  else {
    value5 = 1;
  }
  return value5;
}
}   // namespace f4m_141eddf50
