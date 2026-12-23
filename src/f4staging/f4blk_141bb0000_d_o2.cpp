// src/f4staging/f4blk_141bb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <cstring>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bbd030
namespace f4m_141bbd030 {
class NiStream;
class NiObject;

void* FUN_141b3d6c0(size_t size);

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int count) { return static_cast<T*>(FUN_141b3d6c0(count * sizeof(T))); }
};

// src: RTTI
template <class T, class Allocator>
class NiTArray
{
public:
    NiTArray(unsigned short maxSize, unsigned short growBy)
        : m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        if (m_usMaxSize > 0)
            m_pBase = Allocator::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual void* DeleteThis(unsigned int flags);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned short maxSize, unsigned short growBy);
};

typedef void (*NiStreamLoadFunction)(NiStream&, NiObject*);

template <>
NiTPrimitiveArray<NiStreamLoadFunction>::NiTPrimitiveArray(unsigned short maxSize, unsigned short growBy)
    : NiTArray<NiStreamLoadFunction, NiTMallocInterface<NiStreamLoadFunction> >(maxSize, growBy)
{
}
}   // namespace f4m_141bbd030

// @f4 0x141bbd090
namespace f4m_141bbd090 {
void* FUN_141b3d6c0(uint32_t size);

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)FUN_141b3d6c0(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<unsigned short > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<unsigned short >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, unsigned short >, unsigned short >(hashSize, copy)
{
}
}   // namespace f4m_141bbd090

// @f4 0x141bbd100
namespace f4m_141bbd100 {
void* FUN_141b3d6c0(uint32_t size);

// src: RTTI
class NiObject;

// The map's item allocator.  src: RTTI
template <class T0>
class NiTPointerAllocator {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)FUN_141b3d6c0(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringPointerMap;

// src: RTTI
template <>
class NiTStringPointerMap<NiObject* (*)() > : public StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() > {
public:
    NiTStringPointerMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringPointerMap();
};

NiTStringPointerMap<NiObject* (*)() >::NiTStringPointerMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<NiTPointerAllocator<unsigned __int64 >, const char*, NiObject* (*)() >, NiObject* (*)() >(hashSize, copy)
{
}
}   // namespace f4m_141bbd100

// @f4 0x141bbd170
namespace f4m_141bbd170 {
void* FUN_141b3d6c0(unsigned int size);

template <class TKEY>
class NiTPointerAllocator
{
};

template <class TALLOC, class TKEY, class TVAL>
class NiTMapBase
{
public:
    NiTMapBase(unsigned int hashSize)
    {
        m_hashSize = hashSize;
        m_count = 0;
        m_hashTable = static_cast<void**>(FUN_141b3d6c0(sizeof(void*) * hashSize));
        memset(m_hashTable, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;   // 08
    void** m_hashTable;    // 10
    uint32_t m_count;      // 18
};

template <class TKEY, class TVAL>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>
{
public:
    NiTPointerMap(unsigned int hashSize) : NiTMapBase<NiTPointerAllocator<unsigned __int64>, TKEY, TVAL>(hashSize) {}
};

template <class TPARENT, class TVAL>
class NiTStringTemplateMap : public TPARENT
{
public:
    NiTStringTemplateMap(unsigned int hashSize, bool copy);
    virtual ~NiTStringTemplateMap();

    bool m_copy;  // 20
};

// src: RTTI (vtables of NiTMapBase and NiTStringTemplateMap stored by this constructor)
template <class TPARENT, class TVAL>
NiTStringTemplateMap<TPARENT, TVAL>::NiTStringTemplateMap(unsigned int hashSize, bool copy) : TPARENT(hashSize)
{
    m_copy = copy;
}

template NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>::NiTStringTemplateMap(unsigned int hashSize, bool copy);
}   // namespace f4m_141bbd170

// @f4 0x141bbd1e0
namespace f4m_141bbd1e0 {
extern const void* const DAT_142e172d8[];
extern const void* const DAT_142e17358[];
void* FUN_141b3d6c0(uint32_t bytes);

struct FactoryMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    void* buckets;
    uint32_t size;
};

struct StringFactoryMap : FactoryMap
{
    bool copiesKeys;
};

StringFactoryMap* FUN_141bbd1e0(StringFactoryMap* map, uint32_t bucketCount, bool copiesKeys)
{
    map->bucketCount = bucketCount;
    map->size = 0;
    map->dispatch = DAT_142e172d8;
    map->buckets = FUN_141b3d6c0(bucketCount * static_cast<uint32_t>(sizeof(void*)));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(void*));
    map->dispatch = DAT_142e17358;
    map->copiesKeys = copiesKeys;
    return map;
}
}   // namespace f4m_141bbd1e0

// @f4 0x141bbd250
namespace f4m_141bbd250 {
// FUN_141bbd250: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141bbd250 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141bbd250 {
    void FUN_141bbd250();

    SmallArrayAllocator_141bbd250 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141bbd250::FUN_141bbd250()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141bbd250

// @f4 0x141bbd290
namespace f4m_141bbd290 {
// FUN_141bbd290: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141bbd290 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141bbd290 {
    void FUN_141bbd290();

    SmallArrayAllocator_141bbd290 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_141bbd290::FUN_141bbd290()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141bbd290

// @f4 0x141bbd3d0
namespace f4m_141bbd3d0 {
uint64_t FUN_141bbeb10();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142e17568[];

uint64_t FUN_141bbd3d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17568);
    FUN_141bbeb10();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_141bbd3d0

// @f4 0x141bbd400
namespace f4m_141bbd400 {
uint64_t FUN_141bbebc0();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142e172d8[];

uint64_t FUN_141bbd400(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e172d8);
    FUN_141bbebc0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_141bbd400

// @f4 0x141bbd430
namespace f4m_141bbd430 {
uint64_t FUN_141bbec70();
uint64_t FUN_141b3d920(uint64_t);

extern unsigned char DAT_142e17198[];

uint64_t FUN_141bbd430(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e17198);
    FUN_141bbec70();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    return FUN_141b3d920(value3);
}
}   // namespace f4m_141bbd430

// @f4 0x141bbd460
namespace f4m_141bbd460 {
// NiTPointerMap<const char*, unsigned short> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_char_unsignedshort {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142e175a8[];
extern const void* const DAT_142e17568[];
// RemoveAll of this map type
void FUN_141bbeb10(NiTPointerMap_char_unsignedshort* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTPointerMap<const char*, unsigned short> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_char_unsignedshort(NiTPointerMap_char_unsignedshort* map)
{
    map->vtable = DAT_142e175a8;
    FUN_141bbeb10(map);
    map->vtable = DAT_142e17568;
    FUN_141bbeb10(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_141bbd460

// @f4 0x141bbd4a0
namespace f4m_141bbd4a0 {
// ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_141bbd4a0 {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142e17318[];
extern const void* const DAT_142e172d8[];
// RemoveAll of this map type
void FUN_141bbebc0(NiTPointerMap_141bbd4a0* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of ??_7?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@6B@ (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_141bbd4a0(NiTPointerMap_141bbd4a0* map)
{
    map->vtable = DAT_142e17318;
    FUN_141bbebc0(map);
    map->vtable = DAT_142e172d8;
    FUN_141bbebc0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_141bbd4a0

// @f4 0x141bbd4e0
namespace f4m_141bbd4e0 {
// NiTPointerMap<const NiObject*, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTPointerMap_NiObject_unsignedint {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTPointerMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142e171d8[];
extern const void* const DAT_142e17198[];
// RemoveAll of this map type
void FUN_141bbec70(NiTPointerMap_NiObject_unsignedint* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTPointerMap<const NiObject*, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTPointerMap_NiObject_unsignedint(NiTPointerMap_NiObject_unsignedint* map)
{
    map->vtable = DAT_142e171d8;
    FUN_141bbec70(map);
    map->vtable = DAT_142e17198;
    FUN_141bbec70(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_141bbd4e0

// @f4 0x141bbd560
namespace f4m_141bbd560 {
struct StringMapNode
{
    StringMapNode* next;
    const char* key;
    uint16_t value;
};

struct StringMap
{
    const void* dispatch;
    uint32_t bucketCount;
    StringMapNode** buckets;
    uint32_t entryCount;
    uint32_t allocationState;
    bool ownsKeys;
};

extern const void* DAT_142e175e8[];
extern const void* DAT_142e175a8[];
extern const void* DAT_142e17568[];

void FUN_141b3d920(const void* storage);
void FUN_141bbeb10(StringMap* map);

void FUN_141bbd560(StringMap* map)
{
    map->dispatch = DAT_142e175e8;
    if (map->ownsKeys)
    {
        for (uint32_t bucket = 0; bucket < map->bucketCount; ++bucket)
        {
            StringMapNode* node = map->buckets[bucket];
            while (node)
            {
                const char* key = node->key;
                node = node->next;
                FUN_141b3d920(key);
            }
        }
    }
    map->dispatch = DAT_142e175a8;
    FUN_141bbeb10(map);
    map->dispatch = DAT_142e17568;
    FUN_141bbeb10(map);
    return FUN_141b3d920(map->buckets);
}
}   // namespace f4m_141bbd560

// @f4 0x141bbd600
namespace f4m_141bbd600 {
extern "C" void FUN_141b3d920(void* p);
extern "C" void FUN_141bbebc0(void* self);
extern "C" void* DAT_142e17358;
extern "C" void* DAT_142e17318;
extern "C" void* DAT_142e172d8;

struct Node_141bbd600 {
    Node_141bbd600* next;
    void* unk08;
};

struct Cls_141bbd600 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    Node_141bbd600** unk10;
    uint8_t unk18[8];
    uint8_t unk20;
};

extern "C" void FUN_141bbd600(Cls_141bbd600* self)
{
    self->vtable = &DAT_142e17358;
    if (self->unk20 != 0) {
        uint32_t i = 0;
        if (self->unk08 > 0) {
            do {
                Node_141bbd600* node = self->unk10[i];
                while (node != nullptr) {
                    void* p = node->unk08;
                    node = node->next;
                    FUN_141b3d920(p);
                }
                ++i;
            } while (i < self->unk08);
        }
    }
    self->vtable = &DAT_142e17318;
    FUN_141bbebc0(self);
    self->vtable = &DAT_142e172d8;
    FUN_141bbebc0(self);
    FUN_141b3d920(self->unk10);
}
}   // namespace f4m_141bbd600

// @f4 0x141bbd710
namespace f4m_141bbd710 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e173d8;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd710(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e173d8;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd710

// @f4 0x141bbd780
namespace f4m_141bbd780 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17150;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd780(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17150;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd780

// @f4 0x141bbd7f0
namespace f4m_141bbd7f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17130;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b95850(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd7f0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17130;
    FUN_141b95850(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd7f0

// @f4 0x141bbd860
namespace f4m_141bbd860 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17170;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141bbe410(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd860(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17170;
    FUN_141bbe410(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd860

// @f4 0x141bbd8d0
namespace f4m_141bbd8d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17130;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b95850(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd8d0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17130;
    FUN_141b95850(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd8d0

// @f4 0x141bbd940
namespace f4m_141bbd940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17170;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141bbe410(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd940(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17170;
    FUN_141bbe410(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd940

// @f4 0x141bbd9b0
namespace f4m_141bbd9b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e17150;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbd9b0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e17150;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbd9b0

// @f4 0x141bbda20
namespace f4m_141bbda20 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern void* DAT_142e17568[]; // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBDG@@6B@

void FUN_141b3d920(void* block) throw(); // NiFree

// src: RTTI (NiTMapBase<NiTPointerAllocator<unsigned __int64>, const char*, unsigned short>)
struct NiTMapBase_141bbda20
{
    NiTMapBase_141bbda20* FUN_141bbda20(uint32_t flags);
    void                  FUN_141bbeb10() throw(); // RemoveAll

    void**   vtable;    // 0x00
    uint32_t hashSize;  // 0x08
    void**   hashTable; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: empties the map, frees the table and the block when asked.
NiTMapBase_141bbda20* NiTMapBase_141bbda20::FUN_141bbda20(uint32_t flags)
{
    vtable = DAT_142e17568;
    FUN_141bbeb10();
    FUN_141b3d920(hashTable);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_141bbda20

// @f4 0x141bbda90
namespace f4m_141bbda90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e172d8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void* FUN_141bbebc0(Object*, int);

void* FUN_141bbda90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e172d8;
    FUN_141bbebc0(apArg1, apArg2);
    FUN_141b3d920(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bbda90

// @f4 0x141bbdb00
namespace f4m_141bbdb00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e17198[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void* FUN_141bbec70(Object*, int);

void* FUN_141bbdb00(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e17198;
    FUN_141bbec70(apArg1, apArg2);
    FUN_141b3d920(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bbdb00

// @f4 0x141bbdb70
namespace f4m_141bbdb70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e17568[];
extern unsigned char DAT_142e175a8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void* FUN_141bbeb10(void*);

void* FUN_141bbdb70(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e175a8;
    FUN_141bbeb10(apArg1);
    apArg1->m0 = DAT_142e17568;
    FUN_141bbeb10(apArg1);
    FUN_141b3d920(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bbdb70

// @f4 0x141bbdbf0
namespace f4m_141bbdbf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e172d8[];
extern unsigned char DAT_142e17318[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b3d920(void*);
void* FUN_141bbebc0(void*);

void* FUN_141bbdbf0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e17318;
    FUN_141bbebc0(apArg1);
    apArg1->m0 = DAT_142e172d8;
    FUN_141bbebc0(apArg1);
    FUN_141b3d920(apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141bbdbf0

// @f4 0x141bbdc70
namespace f4m_141bbdc70 {
// src: RTTI (??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@) — deleting destructor of
// the NiTPointerMap<const NiObject*,unsigned int> template instance.

extern "C" char DAT_142e171d8[];  // ??_7?$NiTPointerMap@PEBVNiObject@@I@@6B@
extern "C" char DAT_142e17198[];  // ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@

extern "C" void FUN_141bbec70(void* self);
extern "C" void FUN_141b0f450(void* manager, int32_t* mode);
void NiFree(void* block);

extern "C" char DAT_1438cc980[];   // the global memory manager
extern "C" int32_t DAT_1438cce00;  // memory mode

struct NiTMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uBuckets;  // 0x08
    uint32_t m_uPad0c;    // 0x0c
    void* m_pData;        // 0x10
};

void* FUN_141bbdc70(NiTMap* self, unsigned int flags)
{
    *(char**)self = DAT_142e171d8;
    FUN_141bbec70(self);
    *(char**)self = DAT_142e17198;
    FUN_141bbec70(self);
    NiFree(self->m_pData);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_141bbdc70

// @f4 0x141bbdcf0
namespace f4m_141bbdcf0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e173d8;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141bbdcf0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e173d8;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141bbdcf0

// @f4 0x141bbdd60
namespace f4m_141bbdd60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T> class NiTStringPointerMap;

void FUN_141bbd560(NiTStringPointerMap<unsigned short>* object);  // NiTStringPointerMap<unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<unsigned short>'s vtable, .?AV?$NiTStringPointerMap@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<unsigned short>* object, unsigned int flags)
{
    FUN_141bbd560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbdd60

// @f4 0x141bbddc0
namespace f4m_141bbddc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiObject;

template <class T> class NiTStringPointerMap;

void FUN_141bbd600(NiTStringPointerMap<NiObject* (*)()>* object);  // NiTStringPointerMap<NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringPointerMap<NiObject* (*)()>'s vtable, .?AV?$NiTStringPointerMap@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringPointerMap<NiObject* (*)()>* object, unsigned int flags)
{
    FUN_141bbd600(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbddc0

// @f4 0x141bbde20
namespace f4m_141bbde20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void FUN_141bbd560(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDG@@G@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, unsigned short>, unsigned short>* object, unsigned int flags)
{
    FUN_141bbd560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbde20

// @f4 0x141bbde80
namespace f4m_141bbde80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiObject;

template <class T0, class T1> class NiTPointerMap;

template <class T0, class T1> class NiTStringTemplateMap;

void FUN_141bbd600(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object);  // NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s destructor

// src: RTTI (slot 0 of NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>'s vtable, .?AV?$NiTStringTemplateMap@V?$NiTPointerMap@PEBDP6APEAVNiObject@@XZ@@P6APEAVNiObject@@XZ@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTStringTemplateMap<NiTPointerMap<const char*, NiObject* (*)()>, NiObject* (*)()>* object, unsigned int flags)
{
    FUN_141bbd600(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbde80

// @f4 0x141bbdee0
namespace f4m_141bbdee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiStream;

void FUN_141bb91c0(NiStream* object);  // NiStream's destructor

// src: RTTI (slot 0 of NiStream's vtable, .?AVNiStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStream* object, unsigned int flags)
{
    FUN_141bb91c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bbdee0

// @f4 0x141bbdf50
namespace f4m_141bbdf50 {
extern void* DAT_142c62ea8;
extern "C" uint32_t FUN_141b10d80(void* base, void* functor, uint32_t capacity, uint32_t elemSize);

struct Functor_141bbdf50 {
    void* vftable;
    void* allocator;
};

struct Array_141bbdf50 {
    uint32_t m_o0;
    uint32_t m_o4;
    union {
        uint64_t* m_o8;
        uint64_t m_inline[4];
    };
    uint32_t m_o28;
};

uint32_t FUN_141bbdf50(Array_141bbdf50* self, const uint64_t* item) {
    Functor_141bbdf50 functor;
    functor.vftable = &DAT_142c62ea8;
    functor.allocator = self;
    uint32_t idx = FUN_141b10d80(&self->m_o28, &functor, self->m_o0 & 0x7FFFFFFF, 8);
    uint64_t* data = (self->m_o0 & 0x80000000) ? self->m_inline : self->m_o8;
    uint64_t* elem = &data[idx];
    if (elem) {
        *elem = *item;
    }
    return idx;
}
}   // namespace f4m_141bbdf50

// @f4 0x141bbdfc0
namespace f4m_141bbdfc0 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_141bbdfc0;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_141bbdfc0> SmallPointerAllocator_141bbdfc0;

// An array of up to four pointers held inline, growing to a heap block as needed.
class SmallPointerArray_141bbdfc0 : public SmallPointerStorage_141bbdfc0
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_141bbdfc0(SmallPointerArray_141bbdfc0* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_141bbdfc0 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_141bbdfc0
