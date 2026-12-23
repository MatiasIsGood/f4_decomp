// src/f4staging/f4blk_141f00000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141f03030
namespace f4m_141f03030 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f03030
{
    uint32_t value;
};

struct HashTable_141f03030
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f03030* FUN_141f03030(HashTable_141f03030* table, HashSlot_141f03030* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f03030

// @f4 0x141f03080
namespace f4m_141f03080 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03080 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f03080
template <>
hkResult hkArrayBase<Elem_141f03080>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03080)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f03080

// @f4 0x141f030d0
namespace f4m_141f030d0 {
struct HashSlot_141f02f40;
struct HashTable_141f02f40;

struct HashSlot_141f030d0
{
    uint32_t value;
};

struct HashTable_141f030d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f02f40*,void*,HashTable_141f02f40*,int,int);

HashSlot_141f030d0* FUN_141f030d0(HashTable_141f030d0* table, HashSlot_141f030d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f02f40*)slot, key, (HashTable_141f02f40*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f030d0

// @f4 0x141f03120
namespace f4m_141f03120 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03120 {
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

// src: PC_PDB_2019 0x141f03120
template <>
void hkArrayBase<Elem_141f03120>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03120)));
    }
    m_size = n;
}
}   // namespace f4m_141f03120

// @f4 0x141f03180
namespace f4m_141f03180 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f03180 {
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

// src: PC_PDB_2019 0x141f03180
template <>
void hkArrayBase<Elem_141f03180>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f03180)));
    }
    m_size = n;
}
}   // namespace f4m_141f03180

// @f4 0x141f031e0
namespace f4m_141f031e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f031e0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f031e0
template <>
void hkArrayBase<Elem_141f031e0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f031e0)));
    }
    m_size = n;
}
}   // namespace f4m_141f031e0

// @f4 0x141f03240
namespace f4m_141f03240 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141f03240)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f03240 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData_141f03240 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData_141f03240() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData_141f03240() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03240*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult_141f03240 {
    int m_enum;
};

extern "C" void FUN_1414d7140(hkResult_141f03240* out, hkMemoryAllocator_141f03240& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase_141f03240 {
    CellData_141f03240* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141f03240(hkMemoryAllocator_141f03240& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult_141f03240 res;
            FUN_1414d7140(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData_141f03240));
        }
        int numDestruct = m_size - n;
        CellData_141f03240* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData_141f03240();
        }
        int numConstruct = n - m_size;
        CellData_141f03240* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData_141f03240();
        }
        m_size = n;
    }
};

void call_141f03240(hkArrayBase_141f03240* a, hkMemoryAllocator_141f03240& alloc, int n) {
    a->FUN_141f03240(alloc, n);
}
}   // namespace f4m_141f03240

// @f4 0x141f03340
namespace f4m_141f03340 {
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
    hkRefPtr() : m_pntr(0) {}

    hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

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
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x141f03340
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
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

class hkcdPlanarSolid : public hkReferencedObject
{
};

template void hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_setSize(hkMemoryAllocator& alloc, int n, const hkRefPtr<hkcdPlanarSolid>& fill);
}   // namespace f4m_141f03340

// @f4 0x141f03870
namespace f4m_141f03870 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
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
    // src: PC_PDB_2019 0x141f03870
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarCsgOperand { struct GeomSource
{
    ~GeomSource();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
} 

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::clear();
}   // namespace f4m_141f03870

// @f4 0x141f038d0
namespace f4m_141f038d0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {};
struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant; };
template <typename T, T invalid, typename D> struct hkHandle { T m_value; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolyArray;

// src: PC_PDB_2019 0x141f038d0
template <>
void hkArrayBase<PolyArray>::clear()
{
    PolyArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~PolyArray();
    m_size = 0;
}
}   // namespace f4m_141f038d0

// @f4 0x141f03970
namespace f4m_141f03970 {
struct hkReferencedObject_141f03970 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f03970 {
    const hkReferencedObject_141f03970* m_pntr;
    ~hkRefPtr_141f03970() {
        const hkReferencedObject_141f03970* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141f03970 {
    hkRefPtr_141f03970* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f03970
void hkArrayBase_141f03970::clear() {
    hkRefPtr_141f03970* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141f03970();
    }
    m_size = 0;
}
}   // namespace f4m_141f03970

// @f4 0x141f03a20
namespace f4m_141f03a20 {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f03a20
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
public:
    void clear();

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::clear()
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace f4m_141f03a20

// @f4 0x141f03b70
namespace f4m_141f03b70 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03b70)

struct hkMemoryAllocator_141f03b70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03b70 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f03b70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03b70*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03b70<Elem_141f03b70>;
}   // namespace f4m_141f03b70

// @f4 0x141f03bd0
namespace f4m_141f03bd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03bd0)

struct hkMemoryAllocator_141f03bd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03bd0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03bd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03bd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03bd0<Elem_141f03bd0>;
}   // namespace f4m_141f03bd0

// @f4 0x141f03c30
namespace f4m_141f03c30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c30)

struct hkMemoryAllocator_141f03c30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03c30 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03c30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03c30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03c30<Elem_141f03c30>;
}   // namespace f4m_141f03c30

// @f4 0x141f03c90
namespace f4m_141f03c90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c90)

struct hkMemoryAllocator_141f03c90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03c90 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03c90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03c90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03c90<Elem_141f03c90>;
}   // namespace f4m_141f03c90

// @f4 0x141f03cf0
namespace f4m_141f03cf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03cf0)

struct hkMemoryAllocator_141f03cf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03cf0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141f03cf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03cf0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03cf0<Elem_141f03cf0>;
}   // namespace f4m_141f03cf0

// @f4 0x141f03d50
namespace f4m_141f03d50 {
// src: PC_PDB_2019 0x141f03d50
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

namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T, typename A>
class hkArrOuter
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOuter();
};

// src: PC_PDB_2019 0x141f03d50
template <typename T, typename A>
hkArrOuter<T, A>::~hkArrOuter()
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

template hkArrOuter<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArrOuter();
}   // namespace f4m_141f03d50

// @f4 0x141f03dd0
namespace f4m_141f03dd0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03dd0)

struct hkMemoryAllocator_141f03dd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f03dd0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141f03dd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03dd0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f03dd0<Elem_141f03dd0>;
}   // namespace f4m_141f03dd0

// @f4 0x141f03e30
namespace f4m_141f03e30 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f03e30)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141f03e30 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr_141f03e30 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    

    ~InnerArr_141f03e30() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f03e30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray_141f03e30 {
    InnerArr_141f03e30* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f03e30();
};

hkArray_141f03e30::~hkArray_141f03e30() {
    InnerArr_141f03e30* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr_141f03e30();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator_141f03e30*>(&DAT_14382a4d0)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr_141f03e30)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f03e30

// @f4 0x141f03ef0
namespace f4m_141f03ef0 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkcdPlanarSolid : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f03ef0
template <>
void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkcdPlanarSolid>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f03ef0
