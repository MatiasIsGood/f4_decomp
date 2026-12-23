// src/f4staging/f4blk_141ac0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ac4030
namespace f4m_141ac4030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141ac4030(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141ac4030

// @f4 0x141ac4080
namespace f4m_141ac4080 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator* DAT_145b0d130;

namespace hkString
{
    void FUN_1416550a0(void* dst, const void* src, int n);
}

struct hkStringMapOperations
{
};

struct hkDefaultMemoryTrackerAllocator
{
};

template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    struct Elem
    {
        char data[24];
    };

    hkCachedHashMap& operator=(const hkCachedHashMap* other);

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

// src: PC_PDB_2019 0x141ac4080
template <>
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>&
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator=(const hkCachedHashMap* other)
{
    hkMemoryAllocator& allocator = *DAT_145b0d130;
    allocator.blockFree(m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = (Elem*)allocator.blockAlloc((m_hashMod + 1) * (int)sizeof(Elem));
    hkString::FUN_1416550a0(m_elem, other->m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    return *this;
}
}   // namespace f4m_141ac4080

// @f4 0x141ac4110
namespace f4m_141ac4110 {
void FUN_141ac3f40(void*);

void* FUN_141ac4110(void* apArg1)
{
    FUN_141ac3f40(apArg1);
    return apArg1;
}
}   // namespace f4m_141ac4110

// @f4 0x141ac41c0
namespace f4m_141ac41c0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // The slot holding key, or the end iterator (capacity) when absent.
    // src: PC_PDB_2019 0x141ac41c0
    Iterator findKey(hkUlong key) const
    {
        hkUlong hash = m_ops.hash(key);
        for (hkUlong i = hash & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

struct hkDefaultMemoryTrackerAllocator;

template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findKey(hkUlong key) const;
}   // namespace f4m_141ac41c0

// @f4 0x141ac42a0
namespace f4m_141ac42a0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkDefaultMemoryTrackerAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // The slot of key, inserting it with value when absent.
    // src: PC_PDB_2019 0x141ac42a0
    Iterator findOrInsertKey(hkUlong key, hkUlong value)
    {
        if ((m_numElems + m_numElems) > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUlong hash = m_ops.hash(key);
        hkUlong i;
        for (i = hash & m_hashMod; true; i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
            else if (m_elem[i].hash == hkUlong(-1))
            {
                break;
            }
        }

        m_elem[i].hash = hash;
        m_elem[i].key = key;
        m_elem[i].value = value;
        m_numElems += 1;
        return reinterpret_cast<Iterator>(i);
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findOrInsertKey(hkUlong key, hkUlong value);
}   // namespace f4m_141ac42a0

// @f4 0x141ac43a0
namespace f4m_141ac43a0 {
typedef uint64_t hkUlong;

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};

class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkStringMapOperations {
    void* m_unused;
};

struct hkDefaultMemoryTrackerAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong FUN_141ac4580(Iterator it) const;

    hkResult get(hkUlong key, hkUlong* out) const;

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// src: PC_PDB_2019 0x141ac43a0
template <typename Operations, typename Allocator>
hkResult hkCachedHashMap<Operations, Allocator>::get(hkUlong key, hkUlong* out) const
{
    Iterator it = findKey(key);
    if (isValid(it)) {
        *out = FUN_141ac4580(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::get(hkUlong key, hkUlong* out) const;
}   // namespace f4m_141ac43a0

// @f4 0x141ac4440
namespace f4m_141ac4440 {
extern unsigned char DAT_145b0d140[];

void* FUN_141ac4440()
{
    return DAT_145b0d140;
}
}   // namespace f4m_141ac4440

// @f4 0x141ac4450
namespace f4m_141ac4450 {
struct hkStringMapOperations
{
    char m_unused;
};

struct hkDefaultMemoryTrackerAllocator
{
    char m_unused;
};

class Dummy
{
    char m_unused;
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    struct Elem
    {
        long long m_key;
        char m_pad[16];
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    Dummy* getIterator() const;
};

// src: PC_PDB_2019 0x141ac4450
Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getIterator() const
{
    int result = 0;
    long long counter = result;
    if (counter <= m_hashMod)
    {
        Elem* elem = m_elem;
        do
        {
            if (elem->m_key != -1)
            {
                break;
            }
            ++counter;
            ++result;
            elem = (Elem*)((char*)elem + sizeof(Elem));
        } while (counter <= m_hashMod);
    }
    return (Dummy*)(__int64)result;
}
}   // namespace f4m_141ac4450

// @f4 0x141ac4480
namespace f4m_141ac4480 {
void FUN_141ac4450();

void FUN_141ac4480(void)
{
    FUN_141ac4450();
    return;
}
}   // namespace f4m_141ac4480

// @f4 0x141ac4490
namespace f4m_141ac4490 {
struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};
template <class Ops, class Allocator>
class hkCachedHashMap {
public:
    struct Dummy;
    struct Elem { size_t hash; size_t key; size_t value; };
    size_t getKey(Dummy* it) const;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
};
typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> TrackerStrMap;

// src: PC_PDB_2019 0x141ac4490
template <>
size_t TrackerStrMap::getKey(Dummy* it) const {
    int i = static_cast<int>(reinterpret_cast<size_t>(it));
    return m_elem[i].key;
}
}   // namespace f4m_141ac4490

// @f4 0x141ac44a0
namespace f4m_141ac44a0 {
typedef size_t hkUlong;

class Dummy;

struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};

template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    struct Elem {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Iterator getNext(Iterator it) const {
        int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
        for (i += 1; i <= m_hashMod; ++i) {
            if (m_elem[i].hash != hkUlong(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

// src: PC_PDB_2019 0x141ac44a0
template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getNext(Dummy* it) const;
}   // namespace f4m_141ac44a0

// @f4 0x141ac44e0
namespace f4m_141ac44e0 {
void FUN_141ac44a0();

void FUN_141ac44e0(void)
{
    FUN_141ac44a0();
    return;
}
}   // namespace f4m_141ac44e0

// @f4 0x141ac44f0
namespace f4m_141ac44f0 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint64_t m0;
};

void* FUN_141ac41c0(void*, uint64_t);
Object* FUN_141ac4870(void*, void*, void*);
uint64_t FUN_141ac4580(void*, void*);
void FUN_141ac4630(void*, uint64_t, uint64_t);

uint64_t FUN_141ac44f0(void* apArg1, uint64_t apArg2, uint64_t apArg3)
{
    void* tmp;
    void* result = FUN_141ac41c0(apArg1, apArg2);
    Object* result2 = FUN_141ac4870(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        return FUN_141ac4580(apArg1, result);
    }
    FUN_141ac4630(apArg1, apArg2, apArg3);
    return apArg3;
}
}   // namespace f4m_141ac44f0

// @f4 0x141ac4580
namespace f4m_141ac4580 {
uint64_t FUN_141ac4580(int64_t *argument1,int argument2)
{
  return *(uint64_t *)(*argument1 + 0x10 + (int64_t)argument2 * 0x18);
}
}   // namespace f4m_141ac4580

// @f4 0x141ac4590
namespace f4m_141ac4590 {
class Dummy;
struct hkStringMapOperations;
struct hkDefaultMemoryTrackerAllocator;

class hkMemoryTracker
{
public:
    struct TypeDefinition;
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
    // getValue(Iterator): the 64-bit value stored in the entry the iterator points at.
    unsigned __int64 FUN_141ac4580(Dummy* it) const;
};

template <typename V, typename ALLOC>
class hkStringMap
{
public:
    typedef Dummy* Iterator;

    V getValue(Iterator it) const;

protected:
    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// Returns the value of the entry the iterator points at.
// src: reasoned name; sits with getIterator (0x141ac4480) and getNext (0x141ac44e0) of the same
// hkStringMap instance, which forward to hkCachedHashMap in the same way.
template <typename V, typename ALLOC>
V hkStringMap<V, ALLOC>::getValue(Iterator it) const
{
    return (V)m_map.FUN_141ac4580(it);
}

template const hkMemoryTracker::TypeDefinition*
hkStringMap<const hkMemoryTracker::TypeDefinition*, hkDefaultMemoryTrackerAllocator>::getValue(Dummy* it) const;
}   // namespace f4m_141ac4590

// @f4 0x141ac45a0
namespace f4m_141ac45a0 {
struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};

struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_result;
    hkResult(Result r) : m_result(r) {}
};

template<class OPS, class ALLOC>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    hkResult get(unsigned __int64 key, unsigned __int64* value) const;
    unsigned __int64 FUN_141ac45a0(unsigned __int64 key, unsigned __int64 def) const;
};

// src: PC_PDB_2019 0x141ac45a0
template<class OPS, class ALLOC>
unsigned __int64 hkCachedHashMap<OPS, ALLOC>::FUN_141ac45a0(unsigned __int64 key, unsigned __int64 def) const {
    unsigned __int64 ret = def;
    get(key, &ret);
    return ret;
}

template unsigned __int64 hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::FUN_141ac45a0(unsigned __int64, unsigned __int64) const;
}   // namespace f4m_141ac45a0

// @f4 0x141ac45f0
namespace f4m_141ac45f0 {
extern uint64_t FUN_141ac41c0(uint64_t, uint64_t);
extern void FUN_141ac4870(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141ac45f0(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_141ac41c0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_141ac4870((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_141ac45f0

// @f4 0x141ac4630
namespace f4m_141ac4630 {
// src: PC_PDB_2019 0x141654840
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 (hkStringMapOperations: string keys hashed as h = 31 * h + c)
struct hkStringMapOperations {
    unsigned __int64 hash(unsigned __int64 key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        unsigned __int64 h = 0;
        for (int i = 0; p[i] != 0; ++i) {
            h = 31 * h + p[i];
        }
        return h & 0x7fffffffffffffffULL;
    }
    bool equal(unsigned __int64 a, unsigned __int64 b) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(a), reinterpret_cast<const char*>(b)) == 0;
    }
};

// src: PC_PDB_2019 (allocator tag type)
struct hkDefaultMemoryTrackerAllocator;

// src: PC_PDB_2019 (hkCachedHashMap: open-addressing map that keeps each key's hash)
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    void insert(unsigned __int64 key, unsigned __int64 value);

protected:
    // src: PC_PDB_2019 0x141ac4b40 (this instantiation)
    void resizeTable(int newSize);

    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0C
    Operations m_ops;  // 10
};

// src: PC_PDB_2019 0x141ac4630
template <class Operations, class Allocator>
void hkCachedHashMap<Operations, Allocator>::insert(unsigned __int64 key, unsigned __int64 value)
{
    unsigned __int64 hash = m_ops.hash(key);
    if (m_numElems + m_numElems > m_hashMod) {
        resizeTable(m_hashMod + m_hashMod + 2);
    }
    unsigned __int64 i;
    for (i = hash & m_hashMod; m_elem[i].hash != static_cast<unsigned __int64>(-1); i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            m_elem[i].hash = hash;
            m_elem[i].key = key;
            m_elem[i].value = value;
            return;
        }
    }
    m_numElems += 1;
    m_elem[i].hash = hash;
    m_elem[i].key = key;
    m_elem[i].value = value;
}

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::insert(unsigned __int64, unsigned __int64);
}   // namespace f4m_141ac4630

// @f4 0x141ac47b0
namespace f4m_141ac47b0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Checks that every entry can be found again from its hash.
    // src: PC_PDB_2019 0x141ac47b0
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            hkUlong hash = m_elem[i].hash;
            if (hash != hkUlong(-1))
            {
                hkUlong key = m_elem[i].key;
                for (hkUlong j = hash & m_hashMod; true; j = (j + 1) & m_hashMod)
                {
                    if (m_elem[j].hash == hash && m_ops.equal(key, m_elem[j].key))
                    {
                        break;
                    }
                }
            }
        }
        return true;
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

struct hkDefaultMemoryTrackerAllocator;

template hkBool hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::isOk() const;
}   // namespace f4m_141ac47b0

// @f4 0x141ac4870
namespace f4m_141ac4870 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141ac4870(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141ac4870

// @f4 0x141ac4880
namespace f4m_141ac4880 {
void FUN_141ac4870(void*, void*);

void* FUN_141ac4880(void* apArg1, void* apArg2)
{
    FUN_141ac4870(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141ac4880

// @f4 0x141ac48a0
namespace f4m_141ac48a0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Inserts every entry of other into this map.
    // src: PC_PDB_2019 0x141ac48a0
    void merge(const hkCachedHashMap& other)
    {
        const int hashMod = other.m_hashMod;
        for (int i = 0; i <= hashMod; ++i)
        {
            if (other.m_elem[i].hash != hkUlong(-1))
            {
                insert(other.m_elem[i].key, other.m_elem[i].value);
            }
        }
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

struct hkDefaultMemoryTrackerAllocator;

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::merge(const hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>& other);
}   // namespace f4m_141ac48a0

// @f4 0x141ac4910
namespace f4m_141ac4910 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

void* FUN_141ac41c0(void*, void*, void*);
Object* FUN_141ac4870(void*, void*, void*);
void FUN_141ac4990(void*, void*);

void* FUN_141ac4910(void* apArg1, Object2* apArg2, void* apArg3)
{
    __int64 tmp;
    void* result = FUN_141ac41c0(apArg1, apArg3, apArg3);
    Object* result2 = FUN_141ac4870(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        FUN_141ac4990(apArg1, result);
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141ac4910

// @f4 0x141ac4990
namespace f4m_141ac4990 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkDefaultMemoryTrackerAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x141ac4990
    void remove(Iterator it)
    {
        hkUlong i = reinterpret_cast<hkUlong>(it);

        --m_numElems;
        m_elem[i].hash = hkUlong(-1);

        // find lowest free slot
        hkUlong lo = (i + m_hashMod) & m_hashMod;
        while (m_elem[lo].hash != hkUlong(-1))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUlong empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            hkUlong hash = m_elem[i].hash & m_hashMod;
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
            m_elem[empty].hash = m_elem[i].hash;
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].value = m_elem[i].value;
            m_elem[i].hash = hkUlong(-1);
            empty = i;
        }
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::remove(Dummy* it);
}   // namespace f4m_141ac4990

// @f4 0x141ac4b00
namespace f4m_141ac4b00 {
// addr: 0x141ac4b00
// src: reasoned name -- map swap helper

struct hkStringMapOperations_141ac4b00 {};

struct hkCachedHashMap_141ac4b00 {
    uint8_t storage[0x20];
};

extern "C" {
void FUN_141ac3d80(hkCachedHashMap_141ac4b00* self, hkStringMapOperations_141ac4b00 ops);
void FUN_141ac4c10(hkCachedHashMap_141ac4b00* self, hkCachedHashMap_141ac4b00* other);
void FUN_141ac3e70(hkCachedHashMap_141ac4b00* self);
}

void FUN_141ac4b00(void* object)
{
    hkCachedHashMap_141ac4b00 map;
    FUN_141ac3d80(&map, hkStringMapOperations_141ac4b00());
    FUN_141ac4c10(reinterpret_cast<hkCachedHashMap_141ac4b00*>(object), &map);
    FUN_141ac3e70(&map);
}
}   // namespace f4m_141ac4b00

// @f4 0x141ac4b40
namespace f4m_141ac4b40 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

struct hkDefaultMemoryTrackerAllocator
{
    static hkMemoryAllocator& get(const void*);
};

// The memory tracker's allocator.
extern hkMemoryAllocator* DAT_145b0d130;

inline hkMemoryAllocator& hkDefaultMemoryTrackerAllocator::get(const void*)
{
    return *DAT_145b0d130;
}

// An unnamed memset wrapper (count passed as 32 bits).
void FUN_1416550c0(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

protected:
    // Rehashes every entry into a fresh table of newcap slots.
    // src: PC_PDB_2019 0x141ac4b40
    void resizeTable(int newcap)
    {
        hkMemoryAllocator& alloc = Allocator::get(this);
        int oldcap = m_hashMod + 1;
        Elem* oldelem = m_elem;
        m_elem = static_cast<Elem*>(alloc.blockAlloc(newcap * static_cast<int>(sizeof(Elem))));
        FUN_1416550c0(m_elem, 0xff, newcap * static_cast<int>(sizeof(Elem)));
        m_numElems = 0;
        m_hashMod = newcap - 1;

        for (int i = 0; i < oldcap; ++i)
        {
            if (oldelem[i].hash != hkUlong(-1))
            {
                insert(oldelem[i].key, oldelem[i].value);
            }
        }

        alloc.blockFree(oldelem, oldcap * static_cast<int>(sizeof(Elem)));
    }

public:

    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::resizeTable(int newcap);
}   // namespace f4m_141ac4b40

// @f4 0x141ac4c10
namespace f4m_141ac4c10 {
// src: PC_PDB_2019 0x141ac4c10
struct MapPair
{
    void* elem;
    int numElems;
    int hashMod;
};

void FUN_141ac4c10(MapPair* self, MapPair* other)
{
    void* savedElem = self->elem;
    long long savedNum = self->numElems;
    long long savedMod = self->hashMod;

    self->elem = other->elem;
    self->numElems = other->numElems;
    self->hashMod = other->hashMod;

    other->elem = savedElem;
    other->numElems = static_cast<int>(savedNum);
    other->hashMod = static_cast<int>(savedMod);
}
}   // namespace f4m_141ac4c10

// @f4 0x141ac4c40
namespace f4m_141ac4c40 {
struct hkSubString {
    const char *m_start;
    const char *m_end;
    hkBool operator==(const char *) const;
};
class hkTrackerTypeTreeNode {
  public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_POINTER,
        TYPE_REFERENCE,
        TYPE_CLASS_TEMPLATE,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_UINT8,
        TYPE_UINT16,
        TYPE_UINT32,
        TYPE_UINT64,
        TYPE_FLOAT32,
        TYPE_FLOAT64,
        TYPE_BOOL,
        TYPE_VOID,
        TYPE_NAMED,
        TYPE_ENUM,
        TYPE_CLASS,
        TYPE_ARRAY,
        TYPE_INT_VALUE
    };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode *m_contains;
    const hkTrackerTypeTreeNode *m_next;
};

struct hkTrackerLayoutBlock {
    const hkTrackerTypeTreeNode *m_type;
    const void *m_start;
    hk_size_t m_size;
    int m_arraySize;
    hkArray<const void *> m_references;

    void *operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
    void operator delete(void *p) {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkTrackerLayoutBlock));
    }
    hkTrackerLayoutBlock(const hkTrackerTypeTreeNode *type, const void *start, hk_size_t size)
        : m_type(type), m_start(start), m_size(size), m_arraySize(-1) {}
};
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
typedef hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> BlockList;
class hkTrackerTypeTreeCache {
  public:
    const hkTrackerTypeTreeNode *newNamedNode(hkTrackerTypeTreeNode::Type, const char *, hkBool);
};
class hkTrackerTypeLayout;
class hkTrackerLayoutCalculator : public hkReferencedObject {
  public:
    hkPointerMap<const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *> m_layoutMap;
    hkPointerMap<const hkTrackerTypeTreeNode *, int> m_reportedType;
    hkTrackerTypeTreeCache *m_typeCache;
    hk_size_t calcTypeSize(const hkTrackerTypeTreeNode *);
    void getReferencesRecursive(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *,
                                BlockList &);
};
class hkTrackerArrayLayoutHandler {
  public:
    virtual void getReferences(hkTrackerLayoutBlock *curBlock, const void *curData,
                               const hkTrackerTypeTreeNode *curType, hkTrackerLayoutCalculator *layoutCalc,
                               BlockList &newBlocks);
};

// src: PC_PDB_2019 0x141ac4c40
void hkTrackerArrayLayoutHandler::getReferences(hkTrackerLayoutBlock *curBlock, const void *curData,
                                                const hkTrackerTypeTreeNode *curType,
                                                hkTrackerLayoutCalculator *layoutCalc, BlockList &newBlocks) {
    hkTrackerTypeTreeCache *cache = layoutCalc->m_typeCache;
    const hkTrackerTypeTreeNode *element = curType->m_contains;
    hk_size_t elementSize = layoutCalc->calcTypeSize(element);
    const char *data;
    int count, capacity;
    hkTrackerLayoutBlock *block = 0;
    if (curType->m_name == "hkInplaceArray") {
        const hkArrayBase<char> *array = static_cast<const hkArrayBase<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            block = curBlock;
            if (data != reinterpret_cast<const char *>(array + 1)) {
                hk_size_t size = capacity * elementSize;
                curBlock->m_references.pushBack(data);
                const hkTrackerTypeTreeNode *type =
                    cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkInplaceArray", false);
                block = new hkTrackerLayoutBlock(type, data, size);
                newBlocks._pushBack(DAT_14382a4c8, block);
            }
        }
    } else if (curType->m_name == "hkSmallArray") {
        const hkSmallArray<char> *array = static_cast<const hkSmallArray<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            hk_size_t size = capacity * elementSize;
            curBlock->m_references.pushBack(data);
            const hkTrackerTypeTreeNode *type =
                cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkSmallArray", false);
            block = new hkTrackerLayoutBlock(type, data, size);
            newBlocks._pushBack(DAT_14382a4c8, block);
        }
    } else {
        const hkArrayBase<char> *array = static_cast<const hkArrayBase<char> *>(curData);
        data = array->begin();
        count = array->getSize();
        capacity = array->getCapacity();
        if (capacity > 0) {
            hk_size_t size = capacity * elementSize;
            curBlock->m_references.pushBack(data);
            const hkTrackerTypeTreeNode *type =
                cache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkArray", false);
            block = new hkTrackerLayoutBlock(type, data, size);
            newBlocks._pushBack(DAT_14382a4c8, block);
        }
    }
    for (int i = 0; i < count; ++i, data += elementSize)
        layoutCalc->getReferencesRecursive(block, data, element, newBlocks);
}
}   // namespace f4m_141ac4c40

// @f4 0x141ac4ed0
namespace f4m_141ac4ed0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    hkBool operator==(const char* s) const;
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    int m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

class hkTrackerLayoutCalculator
{
public:
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

class hkTrackerLayoutHandler
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

class hkTrackerArrayLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141ac4ed0
uint64_t hkTrackerArrayLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc)
{
    if (curType->m_name == "hkInplaceArray")
    {
        uint64_t size = layoutCalc->calcTypeSize(curType->m_contains);
        return size * curType->m_contains->m_next->m_dimension + 0x10;
    }
    curType->m_name == "hkSmallArray";
    return 0x10;
}
}   // namespace f4m_141ac4ed0

// @f4 0x141ac4f90
namespace f4m_141ac4f90 {
struct EntryArray_141ac0a70;

struct PtrArray_141ac4f90 {
    uint64_t* data;     
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct Owner_141ac4f90 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    PtrArray_141ac4f90 array;  
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,EntryArray_141ac0a70*,uint32_t);

void FUN_141ac4f90(Owner_141ac4f90* unused, Owner_141ac4f90* owner, uint64_t* source)
{
    if (source == 0)
        return;

    PtrArray_141ac4f90* array = &owner->array;
    uint64_t value = *source;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (EntryArray_141ac0a70*)array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_141ac4f90

// @f4 0x141ac4ff0
namespace f4m_141ac4ff0 {
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int FUN_141ac4ff0()
{
    return 8;
}
}   // namespace f4m_141ac4ff0
