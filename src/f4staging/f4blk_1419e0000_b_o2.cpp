// src/f4staging/f4blk_1419e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419eb010
namespace f4m_1419eb010 {
// A bool stored in one byte.
class hkBool {
public:
    hkBool(bool b) : m_bool((char)b) {}

    char m_bool;
};

struct hkContainerHeapAllocator {};

// Hashing of integer keys for hkMultiMap.
struct hkMultiMapIntegralOperations {
    static unsigned hash(uint64_t key, unsigned mod) { return (unsigned(key) * 2654435761U) & mod; }
    static uint64_t getEmptyKey() { return uint64_t(-1); }
};

// An open-addressed hash map allowing several values per key.
template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    struct Pair {
        KEY key;
        VAL value;
    };

    hkBool isOk() const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eb010
template <typename KEY, typename VAL, typename OPS, typename Allocator>
hkBool hkMultiMap<KEY, VAL, OPS, Allocator>::isOk() const
{
    // Every element must be reachable from its home bucket.
    for (int i = 0; i <= m_hashMod; ++i) {
        if (m_elem[i].key != OPS::getEmptyKey()) {
            unsigned j = OPS::hash(m_elem[i].key, m_hashMod);
            while (m_elem[j].key != m_elem[i].key)
                j = (j + 1) & m_hashMod;
        }
    }
    return true;
}

template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::isOk() const;
}   // namespace f4m_1419eb010

// @f4 0x1419eb0d0
namespace f4m_1419eb0d0 {
struct Context_1419eb0d0
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    int32_t limit;       
};

uint64_t FUN_1419ea6d0(Context_1419eb0d0* context, void* arg2, void* arg3);
void FUN_1419eb180(Context_1419eb0d0* context, uint64_t value);

int* FUN_1419eb0d0(Context_1419eb0d0* context, int* outFlag, void* arg3, void* arg4)
{
    uint64_t result = FUN_1419ea6d0(context, arg3, arg4);
    if ((int32_t)result <= context->limit)
    {
        FUN_1419eb180(context, result);
        *outFlag = 0;
        return outFlag;
    }
    *outFlag = 1;
    return outFlag;
}
}   // namespace f4m_1419eb0d0

// @f4 0x1419eb130
namespace f4m_1419eb130 {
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

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    // Removes one entry with key.
    // src: PC_PDB_2019 0x1419eb130
    hkResult remove(KEY key)
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            remove(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::remove(unsigned __int64 key);
}   // namespace f4m_1419eb130

// @f4 0x1419eb180
namespace f4m_1419eb180 {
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

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1419eb180
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace f4m_1419eb180

// @f4 0x1419eb270
namespace f4m_1419eb270 {
extern "C" void* FUN_1419ea720(void*, unsigned __int64, unsigned __int64);
extern "C" void FUN_1419eb320(void*, void*);

struct hkResult { int m_value; };
struct Map
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkResult remove(unsigned __int64 key, unsigned __int64 val);
};

// src: PC_PDB_2019 0x1419eb270
hkResult Map::remove(unsigned __int64 key, unsigned __int64 val)
{
    hkResult r;
    void* found = FUN_1419ea720(this, key, val);
    if ((int)(__int64)found <= m_hashMod)
    {
        FUN_1419eb320(this, found);
        r.m_value = 0;
    }
    else
        r.m_value = 1;
    return r;
}
}   // namespace f4m_1419eb270

// @f4 0x1419eb2d0
namespace f4m_1419eb2d0 {
struct LookupTable_1419eb2d0 {
    uint8_t unk00[0xc];
    int count;           
};

int64_t FUN_1419ea680(LookupTable_1419eb2d0* table, const void* key);
void FUN_1419eb320(LookupTable_1419eb2d0* table, int64_t index);

int* FUN_1419eb2d0(LookupTable_1419eb2d0* table, int* result, const void* key)
{
    int64_t index = FUN_1419ea680(table, key);
    if ((int)index <= table->count)
    {
        FUN_1419eb320(table, index);
        *result = 0;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace f4m_1419eb2d0

// @f4 0x1419eb320
namespace f4m_1419eb320 {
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

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1419eb320
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

struct hkMultiMapIntegralOperations
{
    static hkUint32 hash(hkUlong key, hkUint32 mod)
    {
        return hkUint32(key) * 2654435761U & mod;
    }

    static void invalidate(hkUlong& key)
    {
        key = hkUlong(-1);
    }

    static hkBool32 isValid(hkUlong key)
    {
        return key != hkUlong(-1);
    }

    static hkBool32 equal(hkUlong key0, hkUlong key1)
    {
        return key0 == key1;
    }
};

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace f4m_1419eb320

// @f4 0x1419eb410
namespace f4m_1419eb410 {
void FUN_1419eb180(__int64, int, __int64);

int FUN_1419eb410(__int64 a0, __int64 a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1039;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((unsigned __int64)(v1006) >> (unsigned char)4);
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a1));
    v1011 = (unsigned int)((unsigned int)(v1008) * (unsigned int)(-1640531535));
    v1012 = (unsigned int)(v1011 & (unsigned int)*(int*)((char*)((__int64)(a0)) + 12));
    v1013 = (unsigned int)(v1012);
    v1014 = (unsigned int)(v1013);
    v1015 = (unsigned int)(v1012);
    v1016 = (__int64)(v1013 + v1013);
    if ((__int64)*(__int64*)((char*)(v1005) + (v1016)*8) != (__int64)(-1)) {
        do {
            v1017 = (__int64)(v1015);
            v1018 = (__int64)(v1017 + v1017);
            if ((__int64)*(__int64*)((char*)(v1005) + (v1018)*8) == v1010) {
                v1019 = (__int64)(v1007);
                FUN_1419eb180((__int64)(v1019), (int)((int)(v1015)), (__int64)(v1005));
                v1009 = (unsigned int)(v1009 + (unsigned int)1);
                v1014 = (unsigned int)(v1012);
            } else {
                v1033 = (unsigned int)(v1014 + (unsigned int)1);
                v1014 = (unsigned int)(v1033 & (unsigned int)*(int*)((char*)(v1007) + 12));
            }
            v1005 = (__int64)(*(__int64*)((char*)(v1007)));
            v1034 = (unsigned int)(v1014);
            v1015 = (unsigned int)(v1014);
            v1035 = (__int64)(v1034 + v1034);
        } while ((__int64)*(__int64*)((char*)(v1005) + (v1035)*8) != (__int64)(-1));
    }
    v1039 = (unsigned int)(v1009);
    return (int)((int)(v1039));
}
}   // namespace f4m_1419eb410

// @f4 0x1419eb4a0
namespace f4m_1419eb4a0 {
// src: PC_PDB_2019 0x1419eb4a0
// hkMultiMap<hkUint64, hkUint64>::removeAll: removes every value stored under a key and returns how many went.
// The probe restarts from the key's home slot after each removal, since remove() shifts later entries back.

typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

// src: Havok (hkMultiMap iterator type)
class Dummy;

// src: Havok (hkMultiMapIntegralOperations)
struct hkMultiMapIntegralOperations
{
    static unsigned int hash(hkUlong key, hkUlong mod) { return (unsigned int)(key * 0x9e3779b1) & (unsigned int)mod; }
    static bool isValid(hkUlong key) { return key != hkUlong(-1); }
    static bool equal(hkUlong key0, hkUlong key1) { return key0 == key1; }
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 (hkMultiMap)
template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    typedef class Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL value;
    };

    void remove(Iterator it);
    int removeAll(KEY key);

    Pair* m_elem;       // 00
    int m_numElems;     // 08
    int m_hashMod;      // 0c
};

template <typename KEY, typename VAL, typename OPS, typename Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::removeAll(KEY key)
{
    int numRemoved = 0;
    unsigned int start = OPS::hash(key, m_hashMod);
    unsigned int i = start;
    while (OPS::isValid(m_elem[i].key))
    {
        if (OPS::equal(m_elem[i].key, key))
        {
            remove(Iterator(hkUlong(i)));
            numRemoved++;
            i = start;
        }
        else
        {
            i = (i + 1) & m_hashMod;
        }
    }
    return numRemoved;
}

template int hkMultiMap<hkUint64, hkUint64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::removeAll(hkUint64);
}   // namespace f4m_1419eb4a0

// @f4 0x1419eb530
namespace f4m_1419eb530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkResult
{
    uint8_t unknown000[4];
    hkResult();
};

struct hkContainerHeapAllocator
{
};

template <typename T>
struct hkMultiMapOperations
{
};

template <typename KEY, typename VALUE, typename OPERATIONS, typename ALLOCATOR>
class hkMultiMap
{
protected:
    hkResult resizeTable(int tableSize);
    friend void FUN_1419eb530(hkMultiMap* object, int numElements);
};

void FUN_1419eb530(hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>* object, int numElements)
{
    int tableSize = 4;
    while (tableSize < numElements * 3)
        tableSize *= 2;
    object->resizeTable(tableSize);
}
}   // namespace f4m_1419eb530

// @f4 0x1419eb560
namespace f4m_1419eb560 {
// src: PC_PDB_2019 0x1419eb560

struct hkResult
{
    hkResult(int status = 0) : m_status(status) {}
    int m_status;
};

struct hkMultiMapIntegralOperations
{
};

struct hkContainerHeapAllocator
{
};

template <typename KEY, typename VALUE, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY m_key;
        VALUE m_value;
    };

    void reserve(int numElements);

protected:
    hkResult resizeTable(int newSize);

private:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// Sizes the table for the given element count, keeping it at most one third full.
template <typename KEY, typename VALUE, typename OPS, typename ALLOC>
void hkMultiMap<KEY, VALUE, OPS, ALLOC>::reserve(int numElements)
{
    int newSize = 4;
    while (newSize < numElements * 3)
    {
        newSize *= 2;
    }
    resizeTable(newSize);
}

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::reserve(int numElements);
}   // namespace f4m_1419eb560

// @f4 0x1419eb590
namespace f4m_1419eb590 {
// src: PC_PDB_2019 0x1419eb590

template <typename K> struct hkMultiMapOperations {};

template <typename K, typename V, typename OPS, typename A>
class hkMultiMap
{
public:
    typedef struct { K key; V val; } Pair;
    void insert(K key, V val);
protected:
    hkResult resizeTable(int newcap);
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

typedef hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> MM;

hkResult MM::resizeTable(int newcap)
{
    hkMemoryAllocator& alloc = hkContainerHeapAllocator::s_alloc;
    int flags = m_numElems;
    int hashMod = m_hashMod;
    MM::Pair* oldElem = m_elem;
    flags &= 0x80000000;
    int oldCap = hashMod + 1;
    MM::Pair* fresh = (MM::Pair*)alloc.blockAlloc(newcap * 16);
    if (!fresh) return HK_FAILURE;
    m_elem = fresh;
    for (int i = 0; i < newcap; ++i)
        m_elem[i].key = 0xffffffffffffffffULL;
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldCap; ++i)
    {
        if (oldElem[i].key != 0xffffffffffffffffULL)
            insert(oldElem[i].key, oldElem[i].val);
    }
    if (!flags)
        alloc.blockFree(oldElem, oldCap * 16);
    return HK_SUCCESS;
}
}   // namespace f4m_1419eb590

// @f4 0x1419eb6a0
namespace f4m_1419eb6a0 {
// src: PC_PDB_2019 0x1419eb6a0 hkMultiMap<u64,u64,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj DAT_14382a4d0;
struct hkPair { uint64_t key; uint64_t value; };
struct hkMultiMapU64 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void FUN_1419eaec0(hkMultiMapU64* self, uint64_t key, uint64_t value);
hkResult* FUN_1419eb6a0(hkMultiMapU64* self, hkResult* ret, int newcap)
{
  int numElems = self->m_numElems & 0x80000000;
  int oldcap = self->m_hashMod + 1;
  hkPair* oldElem = self->m_elem;
  hkPair* e = (hkPair*)DAT_14382a4d0.vt->bufAlloc(&DAT_14382a4d0, newcap * 16);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int i = 0; i < newcap; i++) self->m_elem[i].key = (uint64_t)-1;
  self->m_numElems = 0;
  self->m_hashMod = newcap - 1;
  for (int i = 0; i < oldcap; i++) {
    if (oldElem[i].key != (uint64_t)-1) FUN_1419eaec0(self, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) DAT_14382a4d0.vt->bufFree(&DAT_14382a4d0, oldElem, oldcap * 16);
  ret->res = 0;
  return ret;
}
}   // namespace f4m_1419eb6a0

// @f4 0x1419eb830
namespace f4m_1419eb830 {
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

    bool operator!=(hkResultEnum e) const { return m_enum != e; }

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

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val; fails when the table cannot grow.
    // src: PC_PDB_2019 0x1419eb830
    hkResult tryInsert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                hkResult res = resizeTable(m_hashMod + m_hashMod + 2);
                if (res != HK_SUCCESS)
                {
                    return HK_FAILURE;
                }
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::tryInsert(unsigned __int64 key, unsigned __int64 val);
}   // namespace f4m_1419eb830

// @f4 0x1419eb900
namespace f4m_1419eb900 {
struct hkMultiMapIntegralOperations {};
struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_enum;
};

template <typename K, typename V, typename Ops, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        uint64_t key;
        uint64_t value;
    };

    hkResult tryInsert(uint64_t key, uint64_t val);

protected:
    hkResult resizeTable(int newCap);

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1419eb900
template <>
hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::tryInsert(unsigned __int64 key, unsigned __int64 val)
{
    if ((m_numElems & 0x7fffffff) * 2 > m_hashMod)
    {
        hkResult res = resizeTable(m_hashMod * 2 + 2);
        if (res.m_enum != 0)
        {
            hkResult fail = { 1 };
            return fail;
        }
    }
    uint32_t i = ((uint32_t)key * 0x9e3779b1u) & m_hashMod;
    while (m_elem[i].key != (uint64_t)-1)
        i = (i + 1) & m_hashMod;
    m_numElems++;
    m_elem[i].key = key;
    m_elem[i].value = val;
    hkResult ok = { 0 };
    return ok;
}
}   // namespace f4m_1419eb900

// @f4 0x1419eb9e0
namespace f4m_1419eb9e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    int m50; // +0x50
};

extern unsigned char DAT_142df05b8[];
void FUN_141941900(void*);

void* FUN_1419eb9e0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142df05b8;
    FUN_141941900(&apArg1->m10);
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1419eb9e0

// @f4 0x1419eba20
namespace f4m_1419eba20 {
struct Object_1419eba20
{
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
    uint8_t flags;      
};

void FUN_141941cd0(void* sub);
void FUN_1419ebb10(Object_1419eba20* self);
void FUN_1419ebe30(Object_1419eba20* self);

void FUN_1419eba20(Object_1419eba20* self)
{
    FUN_141941cd0(&self->unk10);
    if (self->flags & 1)
        FUN_1419ebb10(self);
    else
        FUN_1419ebe30(self);
}
}   // namespace f4m_1419eba20

// @f4 0x1419eba60
namespace f4m_1419eba60 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		Token _lexComment();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419eba60
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexComment()
{
	const char endComment[] = "-->";
	hk_size_t matched = 0;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (endComment[matched] == c)
		{
			matched++;
			if (matched == 3)
			{
				return TOKEN_COMMENT;
			}
		}
		else
		{
			matched = 0;
		}
	}
	return _handleError("Badly formed comment");
}
}   // namespace f4m_1419eba60

// @f4 0x1419ebb10
namespace f4m_1419ebb10 {
class hkStreamReader;
class hkParserBuffer : public hkReferencedObject {
public:
  int m_bufferStart, m_lexemeStart;
  char *m_pos;
  hkArray<char> m_buffer;
  hkStreamReader *m_reader;
  int m_row, m_col;
  int read(int);
  void lexemeCommit();
  char getChar() {
    if (m_pos >= m_buffer.end()) {
      read(256);
      if (m_pos >= m_buffer.end())
        return 0;
    }
    return *m_pos++;
  }
  void rewindChar() {
    if (m_pos > m_buffer.begin() + m_lexemeStart)
      --m_pos;
  }
};
class hkXmlLexAnalyzer : public hkReferencedObject {
public:
  enum Token {
    TOKEN_EOF = 5,
    TOKEN_END_BRACKET,
    TOKEN_END_PROCESSING,
    TOKEN_EQUALS = 9,
    TOKEN_SLASH = 11
  };

protected:
  hkParserBuffer m_buffer;
  int m_state;
  Token _matchInBrackets(), _lexWhiteSpace(), _lexIdentifier(),
      _lexQuotedString(), _handleError(const char *);
};
// src: PC_PDB_2019 0x1419ebb10
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchInBrackets() {
  for (;;) {
    char c = m_buffer.getChar();
    switch (c) {
    case ' ':
    case '\t':
    case '\r':
    case '\n':
      _lexWhiteSpace();
      m_buffer.lexemeCommit();
      break;
    case '?':
      if (m_state & 2) {
        if (m_buffer.getChar() == '>') {
          m_state &= ~3;
          return TOKEN_END_PROCESSING;
        }
        m_buffer.rewindChar();
      }
      break;
    case 0:
      return TOKEN_EOF;
    case '=':
      return TOKEN_EQUALS;
    case '>':
      if (m_state & 2)
        return _handleError("Expecting ?> to close <? section");
      m_state &= ~1;
      return TOKEN_END_BRACKET;
    case '/':
      return TOKEN_SLASH;
    case '"':
      return _lexQuotedString();
    default:
      if ((static_cast<unsigned char>(c - 'a') <= 'z' - 'a') ||
          (static_cast<unsigned char>(c - 'A') <= 'Z' - 'A') || c == '_' ||
          c == ':')
        return _lexIdentifier();
      return _handleError("Unexpected token");
    }
  }
}
}   // namespace f4m_1419ebb10

// @f4 0x1419ebd80
namespace f4m_1419ebd80 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		inline void rewindChar()
		{
			if (m_pos > m_buffer.begin() + m_lexemeStart)
			{
				m_pos--;
			}
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		__forceinline static hkBool isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

		Token _lexText();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebd80
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexText()
{
	m_buffer.rewindChar();
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (c == '<' || isWhiteSpace(c))
		{
			m_buffer.rewindChar();
			break;
		}
	}
	return TOKEN_TEXT;
}
}   // namespace f4m_1419ebd80

// @f4 0x1419ebe30
namespace f4m_1419ebe30 {
class hkStreamReader;

// Havok 2014.1 hkParserBuffer.h, hkParserBuffer.inl
class hkParserBuffer : public hkReferencedObject
{
	public:

		hkBool matchAndConsume(const char* text);

		inline char getChar();

		__forceinline char nextChar();

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
		hkStreamReader* m_reader;
		int m_row;
		int m_col;
};

inline char hkParserBuffer::getChar()
{
	char c = *m_pos;
	if (c == 0)
	{
		read(MIN_READ_SIZE);
		c = *m_pos;
	}
	return c;
}

__forceinline char hkParserBuffer::nextChar()
{
	if (m_pos >= m_buffer.end())
	{
		// Try reading
		read(MIN_READ_SIZE);
		if (m_pos >= m_buffer.end())
		{
			return 0;
		}
	}
	return *m_pos++;
}

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum
		{
			IN_BRACKETS = 0x1,
			IN_QBLOCK   = 0x2
		};

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

		__forceinline static hkBool __cdecl isWhiteSpace(char c) { return c == ' ' || c == '\t' || c == 0xd || c == 0xa; }

	protected:

		Token _lexComment();
		Token _lexText();
		Token _matchOutsideBrackets();
		Token _lexWhiteSpace();

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebe30
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_matchOutsideBrackets()
{
	const char c = m_buffer.nextChar();
	switch (c)
	{
		case 0:
		{
			return TOKEN_EOF;
		}
		case '<':
		{
			if (m_buffer.getChar() == '?')
			{
				m_buffer.nextChar();
				m_state |= IN_BRACKETS | IN_QBLOCK;
				return TOKEN_START_QBLOCK;
			}
			if (m_buffer.matchAndConsume("!--"))
			{
				return _lexComment();
			}
			m_state |= IN_BRACKETS;
			return TOKEN_START_BLOCK;
		}
		default:
		{
			if (isWhiteSpace(c))
			{
				return _lexWhiteSpace();
			}
			return _lexText();
		}
	}
}
}   // namespace f4m_1419ebe30

// @f4 0x1419ebf90
namespace f4m_1419ebf90 {
// Havok 2014.1 hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
	public:

		__forceinline char nextChar()
		{
			if (m_pos >= m_buffer.end())
			{
				// Try reading
				read(MIN_READ_SIZE);
				if (m_pos >= m_buffer.end())
				{
					return 0;
				}
			}
			return *m_pos++;
		}

		int read(int size);

	protected:

		enum { MIN_READ_SIZE = 256 };

		int m_bufferStart;
		int m_lexemeStart;
		char* m_pos;
		hkArray<char> m_buffer;
};

// Havok 2014.1 hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
	public:

		enum Token
		{
			TOKEN_START_BLOCK = 0,
			TOKEN_START_QBLOCK,
			TOKEN_TEXT,
			TOKEN_WHITESPACE,
			TOKEN_COMMENT,
			TOKEN_EOF,
			TOKEN_END_BLOCK,
			TOKEN_END_QBLOCK,
			TOKEN_IDENTIFIER,
			TOKEN_EQUALS,
			TOKEN_QUOTED_STRING,
			TOKEN_SLASH,
			TOKEN_ERROR,
			TOKEN_COUNT_OF,
		};

	protected:

		Token _lexQuotedString();
		Token _handleError(const char* desc);

		hkParserBuffer m_buffer;
		int m_state;
};

// src: PC_PDB_2019 0x1419ebf90
hkXmlLexAnalyzer::Token hkXmlLexAnalyzer::_lexQuotedString()
{
	hkBool escaped = false;
	for (;;)
	{
		const char c = m_buffer.nextChar();
		if (c == 0)
		{
			break;
		}
		if (escaped)
		{
			escaped = false;
		}
		else if (c == '\\')
		{
			escaped = true;
		}
		else if (c == '"')
		{
			return TOKEN_QUOTED_STRING;
		}
	}
	return _handleError("Didn't hit terminating \"");
}
}   // namespace f4m_1419ebf90
