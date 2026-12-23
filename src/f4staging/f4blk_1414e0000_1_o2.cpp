// src/f4staging/f4blk_1414e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstddef>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1414e1020
namespace f4m_1414e1020 {
// Grow a hkArrayBase by one element and hand back a reference to the new slot. The storage is
// widened first, through the caller's allocator, when the element count has reached the capacity
// stored in the low 30 bits of the capacity-and-flags word. The fresh slot is cleared through the
// members that carry a zero-initialisation convention; the plain integer members keep whatever the
// allocator returned. The count is published as the slot is handed out, so the caller sees the
// array as one element longer than it was.
// src: PC_PDB_2019 0x1414e1020

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

class hkpConstraintData;

template<class T>
class hkRefPtr {
public:
    T* m_pRef;
};

template<class TEnum, class TStorage>
class hkFlags {
public:
    TStorage m_flags;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    int m_id;
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<int, unsigned char> m_flags;
};

extern "C" hknpConstraintCinfo& FUN_1414e1020(hkArrayBase<hknpConstraintCinfo>* pArray, hkMemoryAllocator& arAlloc) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(arAlloc, pArray, 24);
    }

    hknpConstraintCinfo* pItem = &pArray->m_data[pArray->m_size];
    if (pItem) {
        pItem->m_constraintData.m_pRef = NULL;
        pItem->m_flags.m_flags = 0;
    }

    return pArray->m_data[pArray->m_size++];
}
}   // namespace f4m_1414e1020

// @f4 0x1414e1090
namespace f4m_1414e1090 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
struct hknpMotionPropertiesId { enum Preset { PRESET_0, PRESET_1 }; };

extern const float DAT_142c48d60;
extern const float DAT_142dbc0e0;

class hknpMotionProperties {
public:
    hknpMotionProperties() throw() { float t = DAT_142c48d60; float g = DAT_142dbc0e0; m_isExclusive = 0; setPreset(hknpMotionPropertiesId::PRESET_1, g, t); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    void setPreset(hknpMotionPropertiesId::Preset preset, float a, float b) throw();
    unsigned int m_isExclusive;
    char pad[60];
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <typename T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e1090
template <>
hknpMotionProperties& hkArrayBase<hknpMotionProperties>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    new (m_data + m_size) hknpMotionProperties();
    return m_data[m_size++];
}
}   // namespace f4m_1414e1090

// @f4 0x1414e1100
namespace f4m_1414e1100 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

struct hknpMaterialId
{
public:
    short unk00;
};

// src: PC_PDB_2019 0x1414e1100
template <>
void hkArrayBase<hknpMaterialId>::_pushBack(hkMemoryAllocator& alloc, hknpMaterialId const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hknpMaterialId)));
    hkArrayUtil::constructWithCopy<hknpMaterialId>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1414e1100

// @f4 0x1414e1150
namespace f4m_1414e1150 {
struct QwordArray_1414e37c0;

struct Object_1414e1150
{
    __m128 unk00; 
    __m128 unk10; 
    __m128 unk20; 
    __m128 unk30; 
    __m128 unk40; 
    __m128 unk50; 
    __m128 unk60; 
};

struct EntryArray_1414e1150
{
    Object_1414e1150* data; 
    int32_t size;          
    uint32_t capacityBits; 
};
void FUN_1414d7200(void*,QwordArray_1414e37c0*,uint32_t);

void FUN_1414e1150(EntryArray_1414e1150* array, void* lock, const Object_1414e1150* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_1414e37c0*)array, 0x70);

    Object_1414e1150* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace f4m_1414e1150

// @f4 0x1414e11e0
namespace f4m_1414e11e0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::FUN_1414e11e0(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_1414e11e0(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_1414e11e0(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::FUN_1414e11e0(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace f4m_1414e11e0

// @f4 0x1414e1240
namespace f4m_1414e1240 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::FUN_1414e1240(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void FUN_1414e1240(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::FUN_1414e1240(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::FUN_1414e1240(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace f4m_1414e1240

// @f4 0x1414e12a0
namespace f4m_1414e12a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hknpMotionProperties {
public:
    hknpMotionProperties();
    unsigned m_isExclusive;
    unsigned m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    hkVector4f m_maxLinearSpeedEtc;
    hkVector4f m_linearDampingEtc;
    hkVector4f m_deactivation;
};

// src: PC_PDB_2019 0x1414e12a0
template <>
void hkArrayBase<hknpMotionProperties>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionProperties& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    ::new (static_cast<void*>(m_data + m_size)) hknpMotionProperties(t);
    m_size++;
}
}   // namespace f4m_1414e12a0

// @f4 0x1414e1310
namespace f4m_1414e1310 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e1310
{
    uint32_t value;
};

struct HashTable_1414e1310
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e1310* FUN_1414e1310(HashTable_1414e1310* table, HashSlot_1414e1310* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1310

// @f4 0x1414e1360
namespace f4m_1414e1360 {
// Havok result of an array operation.
struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResultEnum m_enum;
};

struct hkMemoryAllocator
{
};

struct hknpMaterialId
{
};

// Havok array storage: data pointer, element count, and (capacity | flags).
template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Reserves raw storage through the array utility; alignment is passed on the stack.
void FUN_1414d7140(hkResult* result, hkMemoryAllocator* alloc, void** data, int n, int alignment);

hkResult* FUN_1414e1360(hkArrayBase<hknpMaterialId>* array, hkResult* result, hkMemoryAllocator* alloc, int n)
{
    int capacity = array->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        if (n < doubled)
            n = doubled;

        FUN_1414d7140(result, alloc, (void**)&array->m_data, n, 2);
    }
    else
    {
        result->m_enum = hkResult::HK_SUCCESS;
    }
    return result;
}
}   // namespace f4m_1414e1360

// @f4 0x1414e13b0
namespace f4m_1414e13b0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e13b0
{
    uint32_t value;
};

struct HashTable_1414e13b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e13b0* FUN_1414e13b0(HashTable_1414e13b0* table, HashSlot_1414e13b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e13b0

// @f4 0x1414e1400
namespace f4m_1414e1400 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e1400
{
    uint32_t value;
};

struct HashTable_1414e1400
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e1400* FUN_1414e1400(HashTable_1414e1400* table, HashSlot_1414e1400* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1400

// @f4 0x1414e1450
namespace f4m_1414e1450 {
struct HashSlot_1414e1450
{
    uint32_t value;
};

struct HashTable_1414e1450
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1414e1450* slot, void* key, HashTable_1414e1450* table, int capacity, int mode);

HashSlot_1414e1450* FUN_1414e1450(HashTable_1414e1450* table, HashSlot_1414e1450* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e1450

// @f4 0x1414e14a0
namespace f4m_1414e14a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e14a0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14a0
template <>
hkResult hkArrayBase<Elem_1414e14a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e14a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1414e14a0

// @f4 0x1414e14f0
namespace f4m_1414e14f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e14f0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14f0
template <>
void hkArrayBase<Elem_1414e14f0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e14f0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e14f0

// @f4 0x1414e1550
namespace f4m_1414e1550 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414e1550 (void hkArrayBase<struct hknpMaterialId>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

struct hknpMaterialId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpMaterialId>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1414e1550

// @f4 0x1414e15b0
namespace f4m_1414e15b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e15b0 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e15b0
template <>
void hkArrayBase<Elem_1414e15b0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e15b0)));
    }
    m_size = n;
}
}   // namespace f4m_1414e15b0

// @f4 0x1414e1750
namespace f4m_1414e1750 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hknpConstraintIdDiscriminant;

struct hkContainerHeapAllocator {
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e1750
template <>
void hkArray<hknpConstraintId, hkContainerHeapAllocator>::clearAndDeallocate()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &DAT_14382a4d0;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpConstraintId));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414e1750

// @f4 0x1414e17b0
namespace f4m_1414e17b0 {
// src: PC_PDB_2019 0x1414e17b0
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

class hknpMaterialId;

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

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMaterialId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_1414e17b0

// @f4 0x1414e1810
namespace f4m_1414e1810 {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e1810)

struct hkMemoryAllocator_1414e1810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1414e1810 {
    uint32_t f;
};

template <typename T>
struct hkArray_1414e1810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414e1810*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414e1810<Elem_1414e1810>;
}   // namespace f4m_1414e1810

// @f4 0x1414e1870
namespace f4m_1414e1870 {
// src: PC_PDB_2019 0x1414e1870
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

class hknpMotionPropertiesId;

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

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = DAT_14382a4c8;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace f4m_1414e1870

// @f4 0x1414e18d0
namespace f4m_1414e18d0 {
template <typename T>
class hkArrayBase {
public:
    static void __cdecl copy(T* dst, const T* src, int32_t n);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    __forceinline hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e18d0
template <>
void __cdecl hkArrayBase<hknpMotionCinfo>::copy(hknpMotionCinfo* dst, const hknpMotionCinfo* src, int32_t n)
{
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_1414e18d0

// @f4 0x1414e1d10
namespace f4m_1414e1d10 {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e1d10
template <>
hkArrayBase<hknpMotionCinfo>&
hkArrayBase<hknpMotionCinfo>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hknpMotionCinfo>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hknpMotionCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1414e1d10
