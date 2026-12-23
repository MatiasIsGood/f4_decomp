// src/f4staging/f4blk_1418e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ec010
namespace f4m_1418ec010 {
extern char DAT_14382a4d0;

void FUN_1418ecb30(void* self, const char* name, uint32_t length);

struct State_1418ec010
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1418ec010* FUN_1418ec010(State_1418ec010* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1418ecb30(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1418ec010

// @f4 0x1418ec060
namespace f4m_1418ec060 {
void FUN_1418ec770(void*);

void* FUN_1418ec060(void* apArg1)
{
    FUN_1418ec770(apArg1);
    return apArg1;
}
}   // namespace f4m_1418ec060

// @f4 0x1418ec120
namespace f4m_1418ec120 {
struct Obj_1418ec120
{
    void FUN_1418ec120();
};

void Obj_1418ec120::FUN_1418ec120()
{
}
}   // namespace f4m_1418ec120

// @f4 0x1418ec130
namespace f4m_1418ec130 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1418ec130()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1418ec130

// @f4 0x1418ec180
namespace f4m_1418ec180 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1418ec180(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1418ec180

// @f4 0x1418ec1c0
namespace f4m_1418ec1c0 {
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

void FUN_1418ec1c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418ec1c0

// @f4 0x1418ec240
namespace f4m_1418ec240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14176ade0(void* self);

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

hkObj* target_1418ec240(hkObj* self, uint32_t flags) {
    FUN_14176ade0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418ec240

// @f4 0x1418ec2c0
namespace f4m_1418ec2c0 {
struct hknpBodyId
{
    uint32_t value;
};

struct hknpPairCollisionFilterKey
{
    uint32_t bodyIdA;
    uint32_t bodyIdB;
};

struct hknpPairCollisionFilterMap
{
    uint8_t pad00[0x0c];
    int32_t count;
};

struct hknpCollisionFilter
{
    uint8_t pad00[0x18];
};

struct hknpMapDummy;

hknpMapDummy* FUN_1418ec3e0(const hknpPairCollisionFilterMap* map, uint64_t key);

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    bool _isCollisionEnabled(hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;

private:
    hknpPairCollisionFilterMap m_disabledPairs;
    uint8_t pad28[0x10];
};

// src: PC_PDB_2019 0x1418ec2c0
bool hknpPairCollisionFilter::_isCollisionEnabled(hknpBodyId bodyIdA, hknpBodyId bodyIdB) const
{
    hknpPairCollisionFilterKey key;
    if (bodyIdA.value < bodyIdB.value) {
        key.bodyIdA = bodyIdA.value;
        key.bodyIdB = bodyIdB.value;
    }
    else {
        key.bodyIdA = bodyIdB.value;
        key.bodyIdB = bodyIdA.value;
    }
    const hknpPairCollisionFilterMap* map = &m_disabledPairs;
    return (int32_t)FUN_1418ec3e0(map, *(uint64_t*)&key) > map->count;
}
}   // namespace f4m_1418ec2c0

// @f4 0x1418ec320
namespace f4m_1418ec320 {
struct Object_1418ec320
{
    void* data;        
    uint32_t flags;    
    uint32_t count;    
};

void FUN_1418ec320(Object_1418ec320* array)
{
    int32_t count = (int32_t)array->count + 1;
    int64_t remaining = count;
    if (count > 0)
    {
        int32_t offset = 0;
        do
        {
            uint8_t* base = (uint8_t*)array->data;
            offset += 0xc;
            *(int32_t*)(base + offset - 0xc) = 0x7fffffff;
            *(int32_t*)(base + offset - 8) = 0x7fffffff;
            --remaining;
        } while (remaining != 0);
    }
    array->flags &= 0x80000000;
}
}   // namespace f4m_1418ec320

// @f4 0x1418ec360
namespace f4m_1418ec360 {
struct Allocator_1418ec360 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct Buffer_1418ec360 {
    void* data;       
    uint32_t flags;   
    uint32_t count;   
};

void FUN_1418ec320(Buffer_1418ec360* buffer, Allocator_1418ec360* allocator);

void FUN_1418ec360(Buffer_1418ec360* buffer, Allocator_1418ec360* allocator)
{
    FUN_1418ec320(buffer, allocator);
    if ((buffer->flags & 0x80000000u) == 0) {
        uint32_t count = buffer->count;
        allocator->unk10(buffer->data, (count + 1) * 12);
    }
    buffer->count = 0xffffffff;
    buffer->data = 0;
    buffer->flags = 0;
}
}   // namespace f4m_1418ec360

// @f4 0x1418ec510
namespace f4m_1418ec510 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h

typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// A private stand-in, cut to what this function uses.
// src: PC_PDB_2019 0x1418ec510 (the class and its nested types, named in the target's map name)
// src: PDB 1.10.155 (class keyword, Key's size)
class hknpPairCollisionFilter
{
public:
    struct Key
    {
        uint8_t unknown000[0x8];
    };

    struct MapOperations;
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    typedef class Dummy* Iterator;

    VAL getValue(Iterator it) const;
    hkBool isValid(Iterator it) const;
    // src: PC_PDB_2019 0x1418ec3e0
    Iterator findKey(KEY key) const;
    // src: PC_PDB_2019 0x1418ec510
    hkResult get(KEY key, VAL* out) const;

protected:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename KEY, typename VAL, typename OPS>
inline VAL hkMapBase<KEY, VAL, OPS>::getValue(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return m_elem[i].val;
}

template <typename KEY, typename VAL, typename OPS>
inline hkBool hkMapBase<KEY, VAL, OPS>::isValid(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return i <= m_hashMod;
}

// src: PC_PDB_2019 0x1418ec510 (function name)
template <typename KEY, typename VAL, typename OPS>
hkResult hkMapBase<KEY, VAL, OPS>::get(KEY key, VAL* out) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::get(
    hknpPairCollisionFilter::Key key, unsigned int* out) const;
}   // namespace f4m_1418ec510

// @f4 0x1418ec720
namespace f4m_1418ec720 {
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

int FUN_1418ec3e0(void*, void*, void*);

void* FUN_1418ec720(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (FUN_1418ec3e0(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1418ec720

// @f4 0x1418ec770
namespace f4m_1418ec770 {
class hknpPairCollisionFilter {
public:
    struct Key {
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
    };

    struct MapOperations {
        static void invalidate(Key& key) {
            key.m_bodyIdA = 0x7FFFFFFF;
            key.m_bodyIdB = 0x7FFFFFFF;
        }
    };
};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    enum {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair {
        KEY key;
        VAL val;
    };

    void init(void* ptr, int sizeInBytes) {
        int numSlots = int(unsigned(sizeInBytes) / sizeof(Pair));
        m_elem = static_cast<Pair*>(ptr);
        m_numElems = DONT_DEALLOCATE_FLAG;
        m_hashMod = numSlots - 1;
        for (int i = 0; i < numSlots; i++) {
            OPS::invalidate(m_elem[i].key);
        }
    }

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1418ec770
template void hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::init(void* ptr,
                                                                                                             int sizeInBytes);
}   // namespace f4m_1418ec770

// @f4 0x1418ec7d0
namespace f4m_1418ec7d0 {
// src: PC_PDB_2019 0x1418ec7d0

class hknpBodyId
{
public:
    unsigned int m_value;
};

class hkMemoryAllocator
{
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
    };

    struct MapOperations
    {
    };
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int FUN_1418ec7f0(hkMemoryAllocator& alloc, K key, V val);
};

template <typename K, typename V, typename Ops, typename Alloc>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    unsigned int insert(K key, V val)
    {
        return hkMapBase<K, V, Ops>::FUN_1418ec7f0(DAT_14382a4d0, key, val);
    }
};

template class hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations,
                     hkContainerHeapAllocator>;
}   // namespace f4m_1418ec7d0

// @f4 0x1418ec8d0
namespace f4m_1418ec8d0 {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

class hknpPairCollisionFilter
{
public:
	struct Key
	{
		unsigned int m_bodyIdA;
		unsigned int m_bodyIdB;
	};

	struct MapOperations
	{
		static unsigned int hash(Key key, unsigned int mod) { return (key.m_bodyIdB * 0x9e3779b1) & mod; }
		static bool equal(Key key0, Key key1) { return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB; }
		static bool isValid(Key key) { return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff; }
	};
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
	struct Pair
	{
		KEY key;
		VAL val;
	};

	hkBool isOk() const;

	Pair* m_elem;
	int m_numElems;
	int m_hashMod;
};

// src: PC_PDB_2019 0x1418ec8d0
template <typename KEY, typename VAL, typename OPS>
hkBool hkMapBase<KEY, VAL, OPS>::isOk() const
{
	// Every element must be reachable from its hash.
	for (int i = 0; i <= m_hashMod; ++i)
	{
		if (OPS::isValid(m_elem[i].key))
		{
			unsigned int j = OPS::hash(m_elem[i].key, m_hashMod);
			while (!OPS::equal(m_elem[j].key, m_elem[i].key))
			{
				j = (j + 1) & m_hashMod;
			}
		}
	}
	return true;
}

template class hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>;
}   // namespace f4m_1418ec8d0

// @f4 0x1418ec9a0
namespace f4m_1418ec9a0 {
extern "C" void* FUN_1418ec3e0(void* self, void* key);
extern "C" void FUN_1418ec9f0(void* self, void* item);

struct Map
{
    char m_pad[0xc];
    unsigned int m_count;
};

// src: PC_PDB_2019 0x1418ec9a0
// hkMapBase<Key,unsigned int,MapOperations>::remove: look up a key, erase it, report success
int* FUN_1418ec9a0(Map* self, int* result, void* key)
{
    void* found = FUN_1418ec3e0(self, key);
    if ((int)(unsigned __int64)found <= (int)self->m_count)
    {
        FUN_1418ec9f0(self, found);
        *result = 0;
    }
    else
    {
        *result = 1;
    }
    return result;
}
}   // namespace f4m_1418ec9a0

// @f4 0x1418ec9f0
namespace f4m_1418ec9f0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        Key& operator=(const Key& other)
        {
            m_bodyIdA = other.m_bodyIdA;
            m_bodyIdB = other.m_bodyIdB;
            return *this;
        }

        hkUint32 m_bodyIdA;
        hkUint32 m_bodyIdB;
    };

    struct MapOperations
    {
        static hkUint32 hash(Key key, hkUint32 mod)
        {
            return (key.m_bodyIdB * 2654435761U) & mod;
        }

        static void invalidate(Key& key)
        {
            key.m_bodyIdA = 0x7fffffff;
            key.m_bodyIdB = 0x7fffffff;
        }

        static hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff;
        }

        static hkBool32 equal(const Key& key0, const Key& key1)
        {
            return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB;
        }
    };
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

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1418ec9f0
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

template void hkMapBase<hknpPairCollisionFilter::Key, hkUint32, hknpPairCollisionFilter::MapOperations>::remove(Dummy* it);
}   // namespace f4m_1418ec9f0

// @f4 0x1418ecb30
namespace f4m_1418ecb30 {
// src: PC_PDB_2019 0x1418ecb30
struct hkResult { int m_a; };
struct hkMemoryAllocator { int m_x; };
struct hkMapBase { hkResult FUN_1418ecb60(hkMemoryAllocator&, int); };

void FUN_1418ecb30(hkMapBase* self, hkMemoryAllocator& alloc, int n)
{
    int need = n + n;
    int cap = 8;
    while (cap < need) cap += cap;
    self->FUN_1418ecb60(alloc, cap);
}
}   // namespace f4m_1418ecb30

// @f4 0x1418ecb60
namespace f4m_1418ecb60 {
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

class hknpPairCollisionFilter
{
public:
    struct Key
    {
        Key& operator=(const Key& other)
        {
            m_bodyIdA = other.m_bodyIdA;
            m_bodyIdB = other.m_bodyIdB;
            return *this;
        }

        hkUint32 m_bodyIdA;
        hkUint32 m_bodyIdB;
    };

    struct MapOperations
    {
        static hkUint32 hash(Key key, hkUint32 mod)
        {
            return (key.m_bodyIdB * 2654435761U) & mod;
        }

        static void invalidate(Key& key)
        {
            key.m_bodyIdA = 0x7fffffff;
            key.m_bodyIdB = 0x7fffffff;
        }

        static hkBool32 isValid(Key key)
        {
            return key.m_bodyIdA != 0x7fffffff && key.m_bodyIdB != 0x7fffffff;
        }

        static hkBool32 equal(const Key& key0, const Key& key1)
        {
            return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB;
        }
    };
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

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1418ecb60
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

template hkResult hkMapBase<hknpPairCollisionFilter::Key, hkUint32, hknpPairCollisionFilter::MapOperations>::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1418ecb60

// @f4 0x1418eccc0
#pragma push_macro("s_alloc")
namespace f4m_1418eccc0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

namespace hknpPairCollisionFilter
{
struct Key
{
	unsigned int m_bodyIdA;
	unsigned int m_bodyIdB;
};
struct MapOperations
{
};
}

typedef hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations> MapBase;

struct FUN_1418eccc0_class : MapBase
{
	unsigned int FUN_1418eccc0(hkMemoryAllocator& alloc, hknpPairCollisionFilter::Key key, unsigned int val, hkResult& res);
};

// src: PC_PDB_2019 0x1418eccc0
unsigned int FUN_1418eccc0_class::FUN_1418eccc0(hkMemoryAllocator& alloc, hknpPairCollisionFilter::Key key, unsigned int val, hkResult& res)
{
	int n = m_numElems & 0x7fffffff;
	if (2 * n > m_hashMod)
	{
		res = resizeTable(alloc, 2 * m_hashMod + 2);
		if (res != HK_SUCCESS)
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
}   // namespace f4m_1418eccc0
#pragma pop_macro("s_alloc")

// @f4 0x1418ecda0
namespace f4m_1418ecda0 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};

struct hknpMaterialId : hkHandle<unsigned short, 65535, struct hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 255, struct hknpBodyQualityIdBaseDiscriminant> {};
struct hknpBody {
  char transformAndMotion[0x70];
  hknpMaterialId m_materialId;
  hknpBodyQualityId m_qualityId;
  char motionAndShapeState[29];
};
class hknpMotion;
class hknpShape;
class hknpMaterial {
  char properties[80];
};
struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
class hknpMaterialLibrary {
public:
  char materialSignals[40];
  hkArray<hknpMaterial> m_entries;
};
class hknpBodyQualityLibrary {
public:
  char qualitySignals[32];
  hknpBodyQuality m_qualities[32];
};
class hknpWorld;
class hknpBodyManager {
public:
  hknpWorld *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
};
class hknpWorld {
public:
  char referencedObject[16];
  hknpBodyManager m_bodyManager;
  char motionAndSimulation[0x5c8 - 0x30];
  hknpMaterialLibrary *m_materialLibrary;
  void *m_motionPropertiesLibrary;
  hknpBodyQualityLibrary *m_qualityLibrary;
  char worldSystems[0x690 - 0x5e0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpBody &getBody(const hknpBodyId &id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[static_cast<int>(id.value())];
  }
  const hknpBodyQualityLibrary &getBodyQualityLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return *m_qualityLibrary;
  }
  const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return *m_materialLibrary;
  }
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
  const hknpShape *m_leafShape;
  const hkTransformf *m_transform;
};
class hknpModifierSharedData {
public:
  void initSt(hknpWorld *world);
  const void *m_lastFrameContactData, *m_spaceSplitter;
  int m_spaceSplitterSize;
  const struct hknpSolverInfo *m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
struct hknpCollisionCacheDestructReason {
  enum Enum {};
};
class hknpCollisionCacheStream;
class hknpSimulationThreadContext;
struct hknpCollisionCache;
class hknpCollisionDetector {
public:
  virtual ~hknpCollisionDetector();
  virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                       hknpCdBody *__restrict, const hknpShape *, hknpCdBody *__restrict, const hknpShape *,
                       hknpCollisionCache *__restrict, struct hknpCsContactJacInjector *__restrict);
  virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                                      hknpCollisionCache *, hknpCollisionCacheStream *,
                                      hknpCollisionCacheStream *, hknpCdBodyBase *__restrict,
                                      hknpCdBodyBase *__restrict, hknpCollisionCacheDestructReason::Enum) = 0;
  virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                                       hknpCollisionCache *, hknpCollisionCacheStream *,
                                       hknpCollisionCacheStream *, hknpCdBodyBase *__restrict,
                                       hknpCdBodyBase *__restrict, hknpCollisionCacheDestructReason::Enum) = 0;
};
class hknpModifierManager {
public:
  char modifiersAndSolvers[0x5a8];
  hknpCollisionDetector *m_collisionDetectors[8];
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char qualitiesAndMaterials[40];
  hknpModifierManager *m_modifierManager;
};
struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type;
  void destructAndKillJacobian(const hknpSimulationThreadContext &tl,
                               hknpCollisionCacheStream *childCacheStream,
                               hknpCollisionCacheStream *childCacheStreamPpu, hknpBodyId bodyIdA,
                               hknpBodyId bodyIdB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1418ecda0
void hknpCollisionCache::destructAndKillJacobian(const hknpSimulationThreadContext &tl,
                                                 hknpCollisionCacheStream *childCacheStream,
                                                 hknpCollisionCacheStream *childCacheStreamPpu,
                                                 hknpBodyId bodyIdA, hknpBodyId bodyIdB,
                                                 hknpCollisionCacheDestructReason::Enum reason) {
  hknpWorld *world = tl.m_world;
  const hknpBody &bodyA = world->getBody(bodyIdA);
  const hknpBody &bodyB = world->getBody(bodyIdB);
  const hknpBodyQualityLibrary &qualities = world->getBodyQualityLibrary();
  const hknpMaterialLibrary &materials = world->getMaterialLibrary();
  hknpCdBody cdBodyA;
  const hknpBodyQuality *qualityA = &qualities.m_qualities[bodyA.m_qualityId.value()];
  const hknpMaterial *materialA = &materials.m_entries[bodyA.m_materialId.value()];
  cdBodyA.m_body = &bodyA;
  cdBodyA.m_quality = qualityA;
  cdBodyA.m_rootShape = 0;
  cdBodyA.m_motion = 0;
  cdBodyA.m_material = materialA;
  cdBodyA.m_shapeKey = ~0u;
  hknpCdBody cdBodyB;
  const hknpBodyQuality *qualityB = &qualities.m_qualities[bodyB.m_qualityId.value()];
  const hknpMaterial *materialB = &materials.m_entries[bodyB.m_materialId.value()];
  cdBodyB.m_body = &bodyB;
  cdBodyB.m_quality = qualityB;
  cdBodyB.m_rootShape = 0;
  cdBodyB.m_motion = 0;
  cdBodyB.m_material = materialB;
  cdBodyB.m_shapeKey = ~0u;
  hknpModifierSharedData sharedData;
  sharedData.initSt(world);
  tl.m_modifierManager->m_collisionDetectors[m_type]->destructAndKillJacobian(
      tl, sharedData, this, childCacheStream, childCacheStreamPpu, &cdBodyA, &cdBodyB, reason);
}
}   // namespace f4m_1418ecda0

// @f4 0x1418ecf80
namespace f4m_1418ecf80 {
namespace hkBlockStreamBase
{
    struct Stream;
    class hkThreadLocalBlockStreamAllocator;

    struct Block
    {
        enum
        {
            BLOCK_TOTAL_SIZE = 4096,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE
        };

        hkUint16 m_numElements;
        hkUint16 m_bytesUsed;
        hkUint32 unk04;
        Block* m_next;
        void* m_allocator;
        hkUint32 unk18;
        hkUint32 unk1C;
        hkUint8 m_data[BLOCK_DATA_SIZE];

        hkUint8* begin() { return m_data; }
    };

    class Writer
    {
    public:
        __forceinline void* reserveBytes(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            return allocateAndAccessNewBlock();
        }

        __forceinline void advance(int numBytes)
        {
            m_currentByteLocation += numBytes;
            m_currentBlockNumElems++;
        }

    protected:
        void* allocateAndAccessNewBlock();

        hkPadSpu<Stream*> m_blockStream;
        hkPadSpu<Block*> m_currentBlock;
        hkPadSpu<int> m_currentByteLocation;
        hkPadSpu<int> m_currentBlockNumElems;
        hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tlAllocator;
        int unk20;
        int unk24;
    };
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    };
};

struct hknpCollisionCache
{
    hkUint32 m_bodyA;
    hkUint32 m_bodyB;
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hkUint16 unk0A;
    hkUint32 unk0C;
};

class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache
{
    int m_capacity;
    int m_numKeys;
    unsigned int m_firstKey;

    static hknpCollisionShapeKeyArrayCache* construct(unsigned int const* keys, int numKeys, hknpCollisionCacheWriter* cacheWriterInOut);
};

// src: PC_PDB_2019 0x1418ecf80
hknpCollisionShapeKeyArrayCache* hknpCollisionShapeKeyArrayCache::construct(unsigned int const* keys, int numKeys, hknpCollisionCacheWriter* cacheWriterInOut)
{
    int extraKeys = hkMath::max2(0, hkMath::min2(numKeys - 1, 501));
    int numBytes = ((static_cast<int>(sizeof(hknpCollisionShapeKeyArrayCache)) + extraKeys * static_cast<int>(sizeof(hkUint32))) & ~15) + 16;

    hknpCollisionShapeKeyArrayCache* cache = static_cast<hknpCollisionShapeKeyArrayCache*>(cacheWriterInOut->reserveBytes(numBytes));

    int clampedNumKeys = hkMath::min2(numKeys, 502);
    cache->m_type = 6;
    cache->unk0C = 0;
    cache->unk0A = 0;
    cache->m_sizeDiv16 = static_cast<hkUint8>(static_cast<hkUint32>(numBytes) >> 4);
    cache->m_numKeys = clampedNumKeys;
    cache->m_capacity = clampedNumKeys;

    // Q14: __restrict pointers let MSVC lower the word-copy loop to memcpy with hoisted dst and count.
    unsigned int* __restrict dst = &cache->m_firstKey;
    const unsigned int* __restrict src = keys;
    for (int i = 0; i < clampedNumKeys; ++i)
    {
        dst[i] = src[i];
    }

    cacheWriterInOut->advance(numBytes);
    return cache;
}
}   // namespace f4m_1418ecf80
