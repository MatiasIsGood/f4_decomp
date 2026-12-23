// src/f4staging/f4blk_1417e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417ea1a0
namespace f4m_1417ea1a0 {
void FUN_1417ea1a0(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417ea1a0

// @f4 0x1417ea1d0
namespace f4m_1417ea1d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417ea1d0)

struct hkMemoryAllocator_1417ea1d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417ea1d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417ea1d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea1d0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea1d0<Elem_1417ea1d0>;
}   // namespace f4m_1417ea1d0

// @f4 0x1417ea230
namespace f4m_1417ea230 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea230)

struct hkMemoryAllocator_1417ea230 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417ea230 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417ea230 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417ea230() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea230*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea230<Elem_1417ea230>;
}   // namespace f4m_1417ea230

// @f4 0x1417ea290
namespace f4m_1417ea290 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea290)

struct hkMemoryAllocator_1417ea290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417ea290 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_1417ea290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1417ea290() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417ea290*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417ea290<Elem_1417ea290>;
}   // namespace f4m_1417ea290

// @f4 0x1417ea2f0
namespace f4m_1417ea2f0 {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void FUN_1417ea1a0();

void FUN_1417ea2f0(Object* object, Entry* entry)
{
    FUN_1417ea1a0();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        entry->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace f4m_1417ea2f0

// @f4 0x1417ea370
namespace f4m_1417ea370 {
extern unsigned char DAT_14382a4c8[];

extern "C" void FUN_1414d7140(int* result, void* alloc, void* data, int newCapacity, int elemSize);

struct hkContainerTempAllocator;

template <typename T, typename ALLOC>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* expandBy(int n);
};

unsigned char* hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int n) // src: PC_PDB_2019 0x1417ea370
{
    int m_size = this->m_size;
    int newCapacity = m_size + n;
    int capacity = this->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < newCapacity)
    {
        int doubled = 2 * capacity;
        if (newCapacity < doubled)
            newCapacity = doubled;
        int result;
        FUN_1414d7140(&result, DAT_14382a4c8, (void*)&this->m_data, newCapacity, 1);
    }
    this->m_size += n;
    return &this->m_data[m_size];
}
}   // namespace f4m_1417ea370

// @f4 0x1417ea3e0
namespace f4m_1417ea3e0 {
struct QwordArray_1417ea3e0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4c8;

void FUN_1414d7200(void* lockBase, QwordArray_1417ea3e0* array, uint32_t itemSize);

uint64_t* FUN_1417ea3e0(QwordArray_1417ea3e0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1417ea3e0

// @f4 0x1417ea430
namespace f4m_1417ea430 {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void FUN_1414d7200(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator DAT_14382a4c8;

// A 24-byte element appended by expandOne.
struct ObjectDetails_1417ea430
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct ObjectDetailsArray_1417ea430
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    ObjectDetails_1417ea430* FUN_1417ea430();

    ObjectDetails_1417ea430* m_data;  // 00
    int m_size;                       // 08
    int m_capacityAndFlags;           // 0C
};

// src: PC_PDB_2019 0x1417ea430
ObjectDetails_1417ea430* ObjectDetailsArray_1417ea430::FUN_1417ea430()
{
    if (m_size == getCapacity()) {
        FUN_1414d7200(&DAT_14382a4c8, this, sizeof(ObjectDetails_1417ea430));
    }
    ObjectDetails_1417ea430& result = m_data[m_size++];
    return &result;
}
}   // namespace f4m_1417ea430

// @f4 0x1417ea480
namespace f4m_1417ea480 {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void FUN_1414d7200(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator DAT_14382a4c8;

// A 24-byte element appended by expandOne.
struct TodoItem_1417ea480
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct TodoItemArray_1417ea480
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    TodoItem_1417ea480* FUN_1417ea480();

    TodoItem_1417ea480* m_data;  // 00
    int m_size;                  // 08
    int m_capacityAndFlags;      // 0C
};

// src: PC_PDB_2019 0x1417ea480
TodoItem_1417ea480* TodoItemArray_1417ea480::FUN_1417ea480()
{
    if (m_size == getCapacity()) {
        FUN_1414d7200(&DAT_14382a4c8, this, sizeof(TodoItem_1417ea480));
    }
    TodoItem_1417ea480& result = m_data[m_size++];
    return &result;
}
}   // namespace f4m_1417ea480

// @f4 0x1417ea4d0
namespace f4m_1417ea4d0 {
// src: PC_PDB_2019 0x1417ea4d0
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

struct Pair {
    hkDataObject_Handle key;
    int value;
};

struct Dummy { };

struct hkMapBase {
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    Dummy* findKey(hkDataObject_Handle key) const;
};

Dummy* hkMapBase::findKey(hkDataObject_Handle key) const
{
    int mod = m_hashMod;
    if (mod > 0) {
        unsigned __int64 h = (unsigned __int64)key.p0 >> 4;
        unsigned int idx = (unsigned int)(h * 0x9e3779b1ULL) & (unsigned int)mod;
        while (m_elem[idx].key.p0 != (void*)-1) {
            Pair* elem = &m_elem[idx];
            if (elem->key.p0 == key.p0 && elem->key.p1 == key.p1)
                return (Dummy*)(unsigned __int64)idx;
            idx = (idx + 1) & (unsigned int)mod;
        }
    }
    return (Dummy*)(__int64)(mod + 1);
}
}   // namespace f4m_1417ea4d0

// @f4 0x1417ea530
namespace f4m_1417ea530 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal DAT_14382a4d0;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void FUN_1417ea560(MapGlobal& global, MapKey key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void FUN_1417ea530(MapKey key, int value);
};

// src: PC_PDB_2019 0x1417ea530

// src: PC_PDB_2019 0x1417ea530
void Map::FUN_1417ea530(MapKey key, int value)
{
    FUN_1417ea560(DAT_14382a4d0, key, value);
}
}   // namespace f4m_1417ea530

// @f4 0x1417ea560
namespace f4m_1417ea560 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot1417ea560
{
    hkUint32 m_enum;
};

extern "C" void FUN_1417eb0d0(void* self, ResultSlot1417ea560* pResult, hkMemoryAllocator& alloc, int newcap);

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

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase1417ea560
{
public:
    struct Entry1417ea560
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ea560
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot1417ea560 result;
                FUN_1417eb0d0(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Entry1417ea560* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase1417ea560<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase1417ea560<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace f4m_1417ea560

// @f4 0x1417ea620
namespace f4m_1417ea620 {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            void fromBytes(const unsigned char* inb, int numBytes);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417ea620
void Writer::MemberWriteFlags::fromBytes(const unsigned char* inb, int numBytes)
{
    int oldSize = m_flags.getSize();
    m_flags.setSize((oldSize + 7) & ~7, 0);
    int flagIndex = 0;
    for (int byteIndex = 0; byteIndex < numBytes; ++byteIndex)
    {
        unsigned char bits = inb[byteIndex];
        for (int bit = 0; bit < 8; ++bit)
        {
            m_flags[flagIndex++] = bits & 1;
            bits >>= 1;
        }
    }
    m_flags.setSize(oldSize);
}
}   // namespace f4m_1417ea620

// @f4 0x1417ea810
namespace f4m_1417ea810 {
struct Key_1417ea810 {
    __m128 value; 
};

struct ResultObject_1417ea810 {
    virtual void unk00() = 0;
    virtual Key_1417ea810* unk08(Key_1417ea810* out) = 0;
    uint16_t weakRefCount;   
    uint32_t strongRefCount; 
};

struct Object_1417ea810 {
    ResultObject_1417ea810* object; 
};

struct Container_1417ea810 {
    void* unk00;                  
    uint8_t unk08[0x10];          
    Object_1417ea810** valueArray; 
};

int32_t FUN_1417eaac0(void* table, Key_1417ea810* key, int32_t start);

ResultObject_1417ea810** FUN_1417ea810(Container_1417ea810* container, ResultObject_1417ea810** out, ResultObject_1417ea810** defaultHolder)
{
    ResultObject_1417ea810* result;
    if (container->unk00 == 0 || *defaultHolder == 0)
        goto fallback;
    {
        Key_1417ea810 key;
        Key_1417ea810* keyPtr = (*defaultHolder)->unk08(&key);
        key.value = _mm_loadu_ps(reinterpret_cast<const float*>(keyPtr));
        int32_t index = FUN_1417eaac0(&container->unk08, &key, -1);
        if (index == -1)
            goto fallback;
        result = container->valueArray[index]->object;
    }
    goto store;
fallback:
    result = *defaultHolder;
store:
    *out = result;
    if (result != 0)
    {
        ++result->weakRefCount;
        ++result->strongRefCount;
    }
    return out;
}
}   // namespace f4m_1417ea810

// @f4 0x1417ea9a0
namespace f4m_1417ea9a0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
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
    virtual void vf9(void*);
};


void* FUN_1417ea9a0(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf9(apArg2);
    return apArg2;
}
}   // namespace f4m_1417ea9a0

// @f4 0x1417eaac0
namespace f4m_1417eaac0 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct HandleMapPair
{
    hkDataObject_Handle key;
    int value;
};

class HandleMap_1417eaac0
{
public:
    int FUN_1417eaac0(hkDataObject_Handle key, int def) const;

    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }
int HandleMap_1417eaac0::FUN_1417eaac0(hkDataObject_Handle key, int def) const
{
    int mask = m_hashMod;
    if (mask > 0)
    {
        uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & mask;
        while (!IsEmpty(m_elem[i].key))
        {
            if (Equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & mask;
        }
    }
    return def;
}
}   // namespace f4m_1417eaac0

// @f4 0x1417eab50
namespace f4m_1417eab50 {
struct LookupSource1417eab50_1417eab50
{
    virtual void unk00();
    virtual void unk08();
    virtual long long unk10();
};

struct SearchContext1417eab50_1417eab50
{
    char unk00[0x38];          
    long long unk38;           
};

long long FUN_1417c8e30(long long* slot, long long key, long long notFound);

long long FUN_1417eab50(SearchContext1417eab50_1417eab50* context, LookupSource1417eab50_1417eab50** source)
{
    LookupSource1417eab50_1417eab50* provider = *source;
    if (provider == 0)
        return 0;

    long long key = provider->unk10();
    return FUN_1417c8e30(&context->unk38, key, -1);
}
}   // namespace f4m_1417eab50

// @f4 0x1417eab90
namespace f4m_1417eab90 {
class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps> from the packfile writer; its operations class lives in an
// anonymous namespace, so the members keep their placeholder names.
class HandleIndexMap {
public:
    struct Pair {
        hkDataObject_Handle key;
        int val;
    };

    int FUN_1417ea4d0(hkDataObject_Handle key) const;
    hkBool FUN_1417eab90(hkDataObject_Handle key) const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eab90 (hkMapBase<...>::hasKey)
hkBool HandleIndexMap::FUN_1417eab90(hkDataObject_Handle key) const {
    return FUN_1417ea4d0(key) <= m_hashMod;
}
}   // namespace f4m_1417eab90

// @f4 0x1417eabe0
namespace f4m_1417eabe0 {
// One entry of the map: an object handle and the value stored with it.
struct hkMapPair
{
    uint64_t key;
    uint64_t value;
    uint64_t reserved;
};

class hkWriterMap
{
public:
    void init(void* ptr, int sizeInBytes);

    hkMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eabe0
void hkWriterMap::init(void* ptr, int sizeInBytes)
{
    m_numElems = (int)0x80000000u;

    int numElems = (int)((unsigned)sizeInBytes / sizeof(hkMapPair));
    m_elem = (hkMapPair*)ptr;
    m_hashMod = numElems - 1;

    for (int i = 0; i < numElems; ++i)
        m_elem[i].key = 0xFFFFFFFFFFFFFFFF;
}
}   // namespace f4m_1417eabe0

// @f4 0x1417eac40
namespace f4m_1417eac40 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// A handle of a tagfile data object.
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

// hkMapBase<hkDataObject_Handle,int,Writer::HandleOps>::insert(hkMemoryAllocator&, key, val)
unsigned int FUN_1417eac70(void* map, hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// src: PC_PDB_2019 0x1417eac40
// hkMap<hkDataObject_Handle,int,Writer::HandleOps,hkContainerHeapAllocator>::insert:
// inserts through the map base with the container heap allocator.
unsigned int FUN_1417eac40(void* map, hkDataObject_Handle key, int val)
{
    return FUN_1417eac70(map, DAT_14382a4d0, key, val);
}
}   // namespace f4m_1417eac40

// @f4 0x1417eac70
namespace f4m_1417eac70 {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

namespace {
struct Writer { struct HandleOps {}; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult FUN_1417eb0d0(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417eac70
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        FUN_1417eb0d0(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace f4m_1417eac70

// @f4 0x1417ead60
namespace f4m_1417ead60 {
struct hkPair
{
    unsigned __int64 m_key;
    unsigned __int64 m_value;
    unsigned __int64 m_other;
};

struct hkMap
{
    hkPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417ead60
void* FUN_1417ead60(const hkMap* self, unsigned char* valid)
{
    unsigned char* out = valid;
    int mod = self->m_hashMod;
    if (mod >= 0)
    {
        unsigned __int64* table = (unsigned __int64*)self->m_elem;
        hkPair* pairs = self->m_elem;
        unsigned __int64 left = (unsigned __int64)mod + 1;
        do
        {
            unsigned __int64 key = pairs->m_key;
            if (key != (unsigned __int64)-1)
            {
                unsigned int slot = (unsigned int)(key >> 4) * 0x9e3779b1u & (unsigned int)mod;
                for (;;)
                {
                    unsigned __int64 idx = (unsigned __int64)slot * 3;
                    if (table[idx] == key && table[idx + 1] == pairs->m_value)
                        break;
                    slot = (slot + 1) & (unsigned int)mod;
                }
            }
            ++pairs;
        } while (--left != 0);
        *out = 1;
        return out;
    }
    *valid = 1;
    return out;
}
}   // namespace f4m_1417ead60

// @f4 0x1417eae10
namespace f4m_1417eae10 {
class hkTypeManager {
public:
    enum SubType { SUB_TYPE_POINTER = 6 };
    struct Type {
        Type* findTerminal();
        SubType m_subType;
        Type* m_parent;
        uint64_t m_extra;
    };
};

// (anonymous namespace)::Writer::mayContainPointers(hkTypeManager::Type* t)
unsigned int FUN_1417eae10(void* apWriter, hkTypeManager::Type* t) {
    return t->findTerminal()->m_subType == hkTypeManager::SUB_TYPE_POINTER;
}
}   // namespace f4m_1417eae10

// @f4 0x1417eae50
namespace f4m_1417eae50 {
struct hkDataObject_Handle { long long p0; long long p1; };
struct hkResult { int res; };
class HandleMap
{
public:
    char unk00[0xc];
    int m_hashMod;
    unsigned long long FUN_1417ea4d0(hkDataObject_Handle key) const;
    void FUN_1417eaeb0(unsigned long long idx);
    hkResult FUN_1417eae50(hkDataObject_Handle key);
};
// src: PC_PDB_2019 0x1417eae50
hkResult HandleMap::FUN_1417eae50(hkDataObject_Handle key)
{
    unsigned long long idx = FUN_1417ea4d0(key);
    hkResult r;
    if ((int)idx <= m_hashMod)
    {
        FUN_1417eaeb0(idx);
        r.res = 0;
        return r;
    }
    r.res = 1;
    return r;
}
}   // namespace f4m_1417eae50

// @f4 0x1417eaeb0
namespace f4m_1417eaeb0 {
struct Handle
{
    void* p0;
    void* p1;
};

struct Entry
{
    Handle key;
    int val;
};

struct Map
{
    void FUN_1417eaeb0(void* it);

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline uint32_t hashHandle(const Handle& key, uint32_t mod)
{
    return (uint32_t)((uint64_t)key.p0 >> 4) * 2654435761U & mod;
}

static inline void invalidateHandle(Handle& key)
{
    key.p0 = (void*)(uint64_t)-1;
}

static inline int isValidHandle(const Handle& key)
{
    return key.p0 != (void*)(uint64_t)-1;
}

void Map::FUN_1417eaeb0(void* it)
{
    uint32_t i = (uint32_t)(uint64_t)it;

    --m_numElems;
    invalidateHandle(m_elem[i].key);

    uint32_t lo = (i + m_hashMod) & m_hashMod;
    while (isValidHandle(m_elem[lo].key))
    {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    uint32_t empty = i;

    for (i = (i + 1) & m_hashMod; isValidHandle(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        uint32_t hash = hashHandle(m_elem[i].key, m_hashMod);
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
        invalidateHandle(m_elem[i].key);
        empty = i;
    }
}
}   // namespace f4m_1417eaeb0

// @f4 0x1417eafd0
namespace f4m_1417eafd0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417eafd0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417eafd0 {
    uint8_t unk00[24];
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

// src: PC_PDB_2019 0x1417eafd0
template <>
hkResult hkArray<Elem_1417eafd0, Alloc_1417eafd0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417eafd0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417eafd0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417eafd0
