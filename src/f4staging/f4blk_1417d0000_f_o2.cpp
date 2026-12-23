// src/f4staging/f4blk_1417d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417df060
namespace f4m_1417df060 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef Dummy* Iterator;

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef typename hkMapBase<KEY, VAL, OPS>::Iterator Iterator;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417df060
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkBool
{
public:
    char m_bool;
};

class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::removeKey(hkDataObject_Handle key);
}   // namespace f4m_1417df060

// @f4 0x1417df100
namespace f4m_1417df100 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417df100 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417df100 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417df100
template <>
hkResult hkArray<Elem_1417df100, Alloc_1417df100>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417df100::get(), this, newCap, static_cast<int>(sizeof(Elem_1417df100)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417df100

// @f4 0x1417df190
namespace f4m_1417df190 {
// src: PC_PDB_2019 0x1417df190
// Reserves map space by doubling a starting capacity of eight until it covers twice
// the requested element count, then resizes the table through the helper.

struct Allocator
{
    char unused[8];
};

struct Map
{
    char unused[16];
};

extern void FUN_1417df220(Map* self, int* result, Allocator* alloc, int capacity);

void FUN_1417df190(Map* self, Allocator* alloc, int numElements)
{
    int wanted = numElements + numElements;
    int capacity = 8;
    if (wanted > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < wanted);
    }
    int result;
    FUN_1417df220(self, &result, alloc, capacity);
}
}   // namespace f4m_1417df190

// @f4 0x1417df1c0
namespace f4m_1417df1c0 {
// hkMapBase: open-addressing hash map; reserve grows the table so that it can hold the
// requested number of elements without rehashing.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void  blockFree(void* p) = 0;
};

struct hkResult
{
    enum Result { RESULT_SUCCESS = 0, RESULT_FAILURE = 1 };

    int m_result;
};

struct hkDataObject_Handle
{
    void* m_object;
    void* m_owner;
};

template <typename T>
struct hkMapOperations
{
    static unsigned int hash(const T& key);
    static bool equal(const T& a, const T& b);
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    struct Pair
    {
        KEY   m_key;
        VALUE m_value;
    };

    void reserve(hkMemoryAllocator& alloc, int numElements);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newSize);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

// src: PC_PDB_2019 0x1417df1c0
template <typename KEY, typename VALUE, typename OPS>
void hkMapBase<KEY, VALUE, OPS>::reserve(hkMemoryAllocator& alloc, int numElements)
{
    numElements *= 2;

    int newSize = 8;
    while (newSize < numElements)
        newSize *= 2;

    resizeTable(alloc, newSize);
}

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle,
                        hkMapOperations<hkDataObject_Handle> >::reserve(hkMemoryAllocator&, int);
}   // namespace f4m_1417df1c0

// @f4 0x1417df1f0
namespace f4m_1417df1f0 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace Copier { struct LiveObjectInfo; }
template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void reserve(hkMemoryAllocator& alloc, int numElements);
protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);
};
typedef hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> > LiveMap;

// src: PC_PDB_2019 0x1417df1f0
template <>
void LiveMap::reserve(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    resizeTable(alloc, cap);
}
}   // namespace f4m_1417df1f0

// @f4 0x1417df220
namespace f4m_1417df220 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df220
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df220

// @f4 0x1417df340
namespace f4m_1417df340 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df340
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df340

// @f4 0x1417df460
namespace f4m_1417df460 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

class hkClass;

class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df460
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1417df460

// @f4 0x1417df5a0
namespace f4m_1417df5a0 {
struct hkDataObject_Handle {
    void *p0, *p1;
    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
};
class Dummy;
extern Dummy* FUN_1417dda10(void*, hkDataObject_Handle);
extern int FUN_1417ddf20(void*, hkDataObject_Handle);
extern unsigned FUN_1417de7b0(void*, hkDataObject_Handle, const void*);
struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
};

// src: PC_PDB_2019 0x1417df5a0
hkResult Copier::resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle) {
    if (m_allocatedOnHeap && patch.m_isOwning && m_copyStack.indexOf(handle) != -1) return HK_FAILURE;
    int index = int(hkLong(FUN_1417dda10(&m_liveInfoFromHandle, handle)));
    if (index <= m_liveInfoFromHandle.mask) {
        LiveObjectInfo info = m_liveInfoFromHandle.entries[index].value;
        hkVariant* dest = static_cast<hkVariant*>(patch.m_addr);
        if (patch.m_isVariant) *dest = info.m_variant;
        else *static_cast<void**>(patch.m_addr) = info.m_variant.m_object;
        info.m_refCount += patch.m_isOwning;
        m_liveInfoFromHandle.entries[index].value = info;
    } else {
        if (FUN_1417ddf20(&m_pointerPatchesFromHandle, handle) == -1) {
            if (patch.m_isOwning) m_todos.pushBack(handle);
        } else if (patch.m_isOwning) {
            int i = FUN_1417ddf20(&m_pointerPatchesFromHandle, handle);
            for (; i != -1; i=m_pointerPatchesFromHandle.nodes[i].next)
                if (m_pointerPatchesFromHandle.nodes[i].value.m_isOwning) break;
            if (i == -1) m_todos.pushBack(handle);
        }
        FUN_1417de7b0(&m_pointerPatchesFromHandle, handle, &patch);
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417df5a0

// @f4 0x1417df7d0
namespace f4m_1417df7d0 {
class hkReferencedObject {
public:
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

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1417df7d0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417df7d0
template <>
void hkRefPtr<Obj_1417df7d0>::setAndDontIncrementRefCount(Obj_1417df7d0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1417df7d0

// @f4 0x1417df910
namespace f4m_1417df910 {
extern uint32_t DAT_145b02960;
extern "C" void* (*DAT_142c175d0)(uint32_t index);

struct Allocator_1417df910 {
    virtual void* unk00_1417df910();
    virtual void* allocate_1417df910(uint32_t size);
};

struct ThreadData_1417df910 {
    uint8_t unk00[0x58];              
    Allocator_1417df910* allocator;   
};

struct CountedObject_1417df910 {
    virtual void unk00_1417df910();
    virtual void unk08_1417df910();
    virtual void unk10_1417df910();
    virtual void release_1417df910();

    union {
        uint32_t value;               
        struct {
            uint16_t strong;          
            uint16_t weak;            
        };
    } refCount;                       
    uint8_t unk0c[0x44];              
    uint32_t unk50;                   
    uint8_t unk54[0x0c];              
    uint32_t unk60;                   
    uint8_t unk64[0x0c];              
    uint32_t unk70;                   
};

struct Variant_1417df910 {
    void* object;                     
    void* klass;                      
};

struct Copier_1417df910 {
    uint8_t unk00[0x68];              
    const void* classReg;             
    CountedObject_1417df910* trackedData; 
    uint32_t allocatedOnHeap;         
    uint32_t destroyOnCopy;           
};

struct ObjectResource_1417df910;

CountedObject_1417df910* FUN_14193f120(void* memory, const void* registry);
void FUN_1417dd550(Copier_1417df910* copier, Variant_1417df910* result, const void* obj);
void FUN_1417ddb60(Copier_1417df910* copier, const void* typeReg);
void FUN_1417dead0(Copier_1417df910* copier);
ObjectResource_1417df910* FUN_141940aa0(void* memory, const Variant_1417df910* variant);
void FUN_141940de0(ObjectResource_1417df910* resource, const void* classReg);
void FUN_141940e70(ObjectResource_1417df910* resource, const void* typeReg);

static inline void* AllocateMemory_1417df910(uint32_t size)
{
    ThreadData_1417df910* threadData = (ThreadData_1417df910*)DAT_142c175d0(DAT_145b02960);
    return threadData->allocator->allocate_1417df910(size);
}

static inline void ReleaseRef_1417df910(CountedObject_1417df910* object)
{
    uint32_t newValue;
    for (;;) {
        uint32_t oldValue = object->refCount.value;
        uint32_t diff = (oldValue - 1) ^ oldValue;
        newValue = (diff & 0xffffu) ^ oldValue;
        if (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }
    if ((newValue & 0xffffu) == 0)
        object->release_1417df910();
}

// src: PC_PDB_2019 0x1417df910
ObjectResource_1417df910* FUN_1417df910(Copier_1417df910* copier, const void* obj, const void* typeReg)
{
    void* memory = AllocateMemory_1417df910(0xa8);
    CountedObject_1417df910* data = memory ? FUN_14193f120(memory, 0) : 0;

    CountedObject_1417df910* oldData = copier->trackedData;
    if (oldData != 0 && oldData != data && oldData->refCount.weak != 0)
        ReleaseRef_1417df910(oldData);

    copier->trackedData = data;

    Variant_1417df910 result;
    FUN_1417dd550(copier, &result, obj);

    if (result.object == 0) {
        copier->trackedData->unk50 = 0;
        CountedObject_1417df910* old = copier->trackedData;
        if (old != 0 && old->refCount.weak != 0)
            ReleaseRef_1417df910(old);
        copier->trackedData = 0;
        return 0;
    }

    FUN_1417ddb60(copier, typeReg);
    FUN_1417dead0(copier);

    void* resourceMemory = AllocateMemory_1417df910(0x30);
    ObjectResource_1417df910* resource = resourceMemory ? FUN_141940aa0(resourceMemory, &result) : 0;

    FUN_141940de0(resource, copier->classReg);
    FUN_141940e70(resource, typeReg);

    CountedObject_1417df910* tracked = copier->trackedData;
    tracked->unk50 = 0;
    tracked->unk60 = 0;
    tracked->unk70 = 0;
    oldData = copier->trackedData;
    if (oldData != 0 && oldData->refCount.weak != 0)
        ReleaseRef_1417df910(oldData);

    copier->trackedData = 0;
    return resource;
}
}   // namespace f4m_1417df910

// @f4 0x1417dfcc0
namespace f4m_1417dfcc0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};


template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key, reporting allocation failure in res.
    // src: PC_PDB_2019 0x1417dfcc0
    hkBool32 tryInsert(KEY key, VAL val, hkResult& res)
    {
        return ParentType::tryInsert(Allocator::get(this), key, val, res);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace f4m_1417dfcc0

// @f4 0x1417dfd00
namespace f4m_1417dfd00 {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x1417dfd00
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace f4m_1417dfd00

// @f4 0x1417dfdc0
namespace f4m_1417dfdc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc9bc8[];
extern unsigned char DAT_145b07c80[];
extern unsigned char DAT_145b07cd0[];
extern unsigned char DAT_145b07d20[];
extern unsigned char DAT_145b07d70[];
extern void* DAT_143830420;
extern void* DAT_143830a70;
void FUN_1417c6360(void*);
void FUN_1417c69f0(void*, void*);
void FUN_1417c6a50(void*, void*, void*);

void* FUN_1417dfdc0(Object* apArg1)
{
    FUN_1417c6360(apArg1);
    apArg1->m0 = DAT_142dc9bc8;
    FUN_1417c69f0(apArg1, DAT_143830a70);
    FUN_1417c6a50(apArg1, DAT_145b07d70, DAT_143830420);
    FUN_1417c6a50(apArg1, DAT_145b07c80, DAT_143830420);
    FUN_1417c6a50(apArg1, DAT_145b07d20, DAT_143830420);
    FUN_1417c6a50(apArg1, DAT_145b07cd0, DAT_143830420);
    return apArg1;
}
}   // namespace f4m_1417dfdc0

// @f4 0x1417dfe50
namespace f4m_1417dfe50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc9bc8[];
void FUN_1417c6550(Object*);

void FUN_1417dfe50(Object* apArg1)
{
    apArg1->m0 = DAT_142dc9bc8;
    FUN_1417c6550(apArg1);
}
}   // namespace f4m_1417dfe50
