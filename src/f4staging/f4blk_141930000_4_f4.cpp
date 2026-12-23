// src/f4staging/f4blk_141930000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141934950
namespace f4m_141934950 {
// src: PC_PDB_2019 0x141934950

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern "C" unsigned long DAT_145b02960;

struct hkMemoryAllocator141934950 {
    virtual void dtor_0() {}
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter141934950 {
    char f00[0x58];
    hkMemoryAllocator141934950* m_heap; // 0x58
};

extern "C" void* DAT_14382a4d0[];

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    ~hkCachedHashMap();
};

template <class V, class Alloc>
class hkStorageStringMap {
public:
    void clear();
};

template <class T>
struct hkArray141934950 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray141934950() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator141934950*)DAT_14382a4d0)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkRelocElem16 { char d[16]; };
struct hkRelocElem32 { char d[32]; };
struct hkRelocElem8  { char d[8]; };

class hkRelocationInfo {
public:
    hkArray141934950<hkRelocElem8> m_a00;   // 0x00
    hkArray141934950<hkRelocElem32> m_a10;  // 0x10
    hkArray141934950<hkRelocElem16> m_a20;  // 0x20
    hkArray141934950<hkRelocElem16> m_a30;  // 0x30
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_map; // 0x40

    ~hkRelocationInfo();
};

hkRelocationInfo::~hkRelocationInfo() {
    hkStorageStringMap<int, hkContainerHeapAllocator>* p = m_map;
    if (p) {
        p->clear();
        ((hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>*)p)->~hkCachedHashMap();
        hkMemoryRouter141934950* router = (hkMemoryRouter141934950*)TlsGetValue(DAT_145b02960);
        router->m_heap->blockFree(p, 0x18);
    }
}
}   // namespace f4m_141934950

// @f4 0x141934a90
namespace f4m_141934a90 {
// hkRelocationInfo::addImport
// src: PC_PDB_2019 0x141934a90

struct hkStringMapOperations {
};

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    hkCachedHashMap(Operations ops = Operations());

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);

    void* m_elem;    // 00
    int m_numElems;  // 08
    int m_hashMod;   // 0C
    void* m_unk10;   // 10
};

// hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::setValue
void FUN_1417c93d0(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, class Dummy* it, hkUlong val);

namespace hkString {
char* __cdecl strDup(const char* src, hkMemoryAllocator& alloc);
}

// A string map that owns copies of its keys.
template <typename V>
class hkStorageStringMap {
public:
    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
    typedef Map::Iterator Iterator;

    __forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkStorageStringMap)); return obj; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkStorageStringMap)); } }

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }

    __forceinline const char* insert(const char* key, V val)
    {
        Iterator it = findKey(key);
        if (!isValid(it)) {
            const char* k = hkString::strDup(key, hkContainerHeapAllocator::s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        } else {
            const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
            FUN_1417c93d0(&m_map, it, hkUlong(val));
            return k;
        }
    }

    Map m_map;
};

class hkRelocationInfo {
public:
    struct Import {
        Import(int off, const char* id) : m_fromOffset(off), m_identifier(id) {}
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_fromOffset;          // 00
        const char* m_identifier;  // 08
    };

    void addImport(int off, const char* name);

    char pad00[0x30];                 // 00
    hkArray<Import> m_imports;        // 30
    hkStorageStringMap<int>* m_pool;  // 40
};

void hkRelocationInfo::addImport(int off, const char* name)
{
    if (m_pool == 0) {
        m_pool = new hkStorageStringMap<int>();
    }
    m_imports.pushBack(Import(off, m_pool->insert(name, 0)));
}
}   // namespace f4m_141934a90

// @f4 0x141934e50
namespace f4m_141934e50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator DAT_14382a4d0;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return DAT_14382a4d0; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    ~hkPointerMap() { clearAndDeallocate(DAT_14382a4d0); }
};

struct hkResult { hkResult(int e) : m_enum(e) {} int m_enum; };
namespace hkDeepCopier
{
    hkResult freeDeepCopy(void* p);
}

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkClass;

class hkPlatformObjectWriter
{
public:
    class Cache : public hkReferencedObject
    {
    public:
        virtual ~Cache();

        hkPointerMap<const void*, void*, hkContainerHeapAllocator> m_platformClassFromHostClass;
        hkPointerMap<const hkClass*, int, hkContainerHeapAllocator> m_platformClassComputed;
        hkArray<void*, hkContainerHeapAllocator> m_allocations;
    };
};

// src: PC_PDB_2019 0x141934e50
hkPlatformObjectWriter::Cache::~Cache()
{
    for (int i = 0; i < m_allocations.m_size; ++i)
        hkDeepCopier::freeDeepCopy(m_allocations.m_data[i]);
}
}   // namespace f4m_141934e50
