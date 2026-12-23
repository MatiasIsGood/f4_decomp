// src/f4staging/f4blk_1406a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x1406a8030
namespace f4m_1406a8030 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add();
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key, uint32_t start = 0) const
    {
        uint32_t result = (uint32_t)-1;
        for (uint32_t i = start; i < size && result == (uint32_t)-1; ++i)
        {
            if (((const T*)data)[i] == key)
                result = i;
        }
        return result;
    }
};

class BSIntrusiveRefCounted
{
public:
    uint32_t refCount;
};

class BGSPackageDataNameMap : public BSIntrusiveRefCounted
{
public:
    struct NameMapData
    {
        char sName[8];
        uint8_t ucUID;          // 0x08
        bool bPublic;           // 0x09
        char pad[6];
        bool operator==(uint8_t aucUID) const { return ucUID == aucUID; }
    };

    void SetPublic(uint8_t aucUID, bool abPublic);

    BSTArray<NameMapData, BSTArrayHeapAllocator> NameMap;   // 0x08
};

// src: PC_PDB_2019 0x1406a8030
void BGSPackageDataNameMap::SetPublic(uint8_t aucUID, bool abPublic)
{
    uint32_t index = NameMap.Find(aucUID);
    if (index == (uint32_t)-1)
    {
        index = NameMap.Add();
        NameMap[index].ucUID = aucUID;
    }
    NameMap[index].bPublic = abPublic;
}
}   // namespace f4m_1406a8030

// @f4 0x1406a80c0
namespace f4m_1406a80c0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Entry_1406a80c0
{
    BSFixedString name;         // 0x00
    uint8_t key;                // 0x08
};

template <class T>
struct EntryArray_1406a80c0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t Find(uint8_t key);
};

template <class T>
uint32_t EntryArray_1406a80c0<T>::Find(uint8_t key)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < size && result == 0xffffffff; ++i)
    {
        if ((*this)[i].key == key)
            result = i;
    }
    return result;
}

struct Registry_1406a80c0
{
    char pad00[8];
    EntryArray_1406a80c0<Entry_1406a80c0> entries;    // 0x08

    BSFixedString& FUN_1406a80c0(uint8_t key, const char* name);
};

uint32_t FUN_1406a8ba0(EntryArray_1406a80c0<Entry_1406a80c0>* list);

// Finds (or adds) the entry for key and assigns its name.
BSFixedString& Registry_1406a80c0::FUN_1406a80c0(uint8_t key, const char* name)
{
    uint32_t index = entries.Find(key);
    if (index == 0xffffffff)
    {
        index = FUN_1406a8ba0(&entries);
        entries[index].key = key;
    }
    return entries[index].name = name;
}
}   // namespace f4m_1406a80c0

// @f4 0x1406a8340
namespace f4m_1406a8340 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString* destination, const BSFixedString& source) throw();

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, other); }
private:
    const char* data;
};

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        unsigned char flags;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1406a8340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructItems<const BGSPackageDataNameMap::NameMapData&>(
    unsigned, unsigned, const BGSPackageDataNameMap::NameMapData&);
}   // namespace f4m_1406a8340

// @f4 0x1406a83a0
namespace f4m_1406a83a0 {
struct SearchEntry
{
    void* value;
    uint8_t key;
    uint8_t unknown009[0x7];
};

struct SearchObject
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint8_t key;
};

int FUN_1406a83a0(SearchObject* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint64_t offset = (uint64_t)startIndex << 4;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_1406a83a0

// @f4 0x1406a83f0
namespace f4m_1406a83f0 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_1406a83f0(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1406a83f0

// @f4 0x1406a8460
namespace f4m_1406a8460 {
// FUN_1406a8460: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void FUN_1406a8460(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

void ScatterTable::FUN_1406a8460(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1406a8460

// @f4 0x1406a8500
namespace f4m_1406a8500 {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IPackageData*>: a BSTArray<IPackageData*, BSScrapArrayAllocator>.
class IPackageDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapArray* IPackageDataPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(IPackageData*));
    return this;
}
}   // namespace f4m_1406a8500

// @f4 0x1406a8570
namespace f4m_1406a8570 {
class IPackageData;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
class IPackageDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IPackageDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IPackageDataPtrScrapBSTArray* IPackageDataPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(IPackageData*));
    return this;
}
}   // namespace f4m_1406a8570

// @f4 0x1406a8710
namespace f4m_1406a8710 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1406a8710 {
    void* data;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" BSFixedString_1406a8710* FUN_1406a8710(BSFixedString_1406a8710* self, const BSFixedString_1406a8710* other)
{
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk09 = other->unk09;
    return self;
}
}   // namespace f4m_1406a8710

// @f4 0x1406a8750
namespace f4m_1406a8750 {
struct FUN_1406a8750_Object;
void FUN_141b41ca0(FUN_1406a8750_Object* object);

// Reasoned: constructor; after the base part, sets the two bytes at 0x08 (0xff, 0x01).
struct FUN_1406a8750_Object
{
    FUN_1406a8750_Object* FUN_1406a8750();

    uint64_t unk00;
    uint8_t  low;  // 0x08
    uint8_t  high; // 0x09
};

FUN_1406a8750_Object* FUN_1406a8750_Object::FUN_1406a8750()
{
    FUN_141b41ca0(this);
    low = 0xff;
    high = 1;
    return this;
}
}   // namespace f4m_1406a8750

// @f4 0x1406a8770
namespace f4m_1406a8770 {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1406a8770();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IPackageDataPtrArrayScrap::FUN_1406a8770()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1406a8770

// @f4 0x1406a87a0
namespace f4m_1406a87a0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1406a87a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1406a87a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1406a87a0

// @f4 0x1406a8830
namespace f4m_1406a8830 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedEntry {
    BSFixedString key;
    uint64_t value;
    NamedEntry* next;
};

void FUN_1406a90a0(NamedEntry* entry, uint64_t* value);

struct NamedTable {
    void FUN_1406a8830();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t freeIndex;
    uint8_t unk10[0x1808];
    NamedEntry* entries;
};

// Destroys every used entry and resets the table.
void NamedTable::FUN_1406a8830() {
    NamedEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                FUN_1406a90a0(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        capacity = 0;
        free = 0;
        entries = 0;
        freeIndex = 0;
    } else {
        capacity = 0;
        free = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1406a8830

// @f4 0x1406a89d0
namespace f4m_1406a89d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1406a89d0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1406a89d0

// @f4 0x1406a8a30
namespace f4m_1406a8a30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const char* text;

    FixedString* FUN_1406a8a30(uint32_t deleteFlags);
};

void FUN_141b41e60(FixedString* text);

FixedString* FixedString::FUN_1406a8a30(uint32_t deleteFlags)
{
    FUN_141b41e60(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406a8a30

// @f4 0x1406a8a90
namespace f4m_1406a8a90 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1406a8a90(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1406a8a90

// @f4 0x1406a8af0
namespace f4m_1406a8af0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern "C" uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void FUN_141b41d70(void* a1, const void* a2);

struct Functor_1406a8af0 {
    void* vftable;
    void* m_o8;
    Functor_1406a8af0(void* a) : vftable(&DAT_142c4a948), m_o8(a) {}
    ~Functor_1406a8af0() { vftable = &DAT_142c496c8; }
};

struct Elem_1406a8af0 {
    uint64_t m_o0;
    uint8_t m_o8;
    uint8_t m_o9;
};

struct Obj_1406a8af0 {
    Elem_1406a8af0* m_o0;
    uint32_t m_o8;

    uint32_t FUN_1406a8af0(const Elem_1406a8af0* src);
};

uint32_t Obj_1406a8af0::FUN_1406a8af0(const Elem_1406a8af0* src) {
    uint32_t idx;
    {
        Functor_1406a8af0 f(this);
        idx = FUN_141b10d80(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_1406a8af0* dst = reinterpret_cast<Elem_1406a8af0*>(reinterpret_cast<char*>(m_o0) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            FUN_141b41d70(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_o9 = src->m_o9;
        }
    }
    return idx;
}
}   // namespace f4m_1406a8af0

// @f4 0x1406a8ba0
namespace f4m_1406a8ba0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1406a8ba0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString default constructor)
class BSFixedString {
public:
    BSFixedString() throw();

    const char* data;
};

// A named package data entry.  src: PC_PDB_2019 BGSPackageDataNameMap::NameMapData
struct Unknown1406a8ba0NameMapData {
    Unknown1406a8ba0NameMapData() : ucUID(0xff), bPublic(true) {}

    BSFixedString strName;
    uint8_t ucUID;
    bool bPublic;
};

// A BSTArray of name map entries on the heap allocator.
class Unknown1406a8ba0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default entry and returns its index.
    // src: PC_PDB_2019 0x1406a8ba0 (BSTArray<BGSPackageDataNameMap::NameMapData,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_1406a8ba0();
};

uint32_t Unknown1406a8ba0Array::FUN_1406a8ba0()
{
    Unknown1406a8ba0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1406a8ba0NameMapData));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1406a8ba0NameMapData*>(data) + index) Unknown1406a8ba0NameMapData();
    }
    return index;
}
}   // namespace f4m_1406a8ba0

// @f4 0x1406a8c30
namespace f4m_1406a8c30 {
struct IPackageData;  // IPackageData
class ScrapHeap;

// BSTArray<IPackageData*, BSScrapArrayAllocator>
struct IPackageDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPackageDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPackageData*));
}
}   // namespace f4m_1406a8c30

// @f4 0x1406a8c70
namespace f4m_1406a8c70 {
struct BGSPackageDataNameMap_NameMapData;  // BGSPackageDataNameMap::NameMapData

// BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
struct BGSPackageDataNameMap_NameMapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPackageDataNameMap_NameMapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSPackageDataNameMap::NameMapData) */);
}
}   // namespace f4m_1406a8c70

// @f4 0x1406a8cb0
namespace f4m_1406a8cb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1406a8cb0(bool enable);
};

void NiCamera::FUN_1406a8cb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1406a8cb0

// @f4 0x1406a8ce0
namespace f4m_1406a8ce0 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1406a8ce0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1406a8ce0

// @f4 0x1406a8d50
namespace f4m_1406a8d50 {
class BSFixedString { const void* entry; };
extern void FUN_141b41ca0(BSFixedString* string) throw();

class BGSPackageDataNameMap {
public:
    struct NameMapData {
        BSFixedString name;
        unsigned char index;
        bool enabled;

        NameMapData() {
            FUN_141b41ca0(&name);
            index = 0xff;
            enabled = true;
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1406a8d50
void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSPackageDataNameMap::NameMapData Element;
    Element* next = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Element;
}
}   // namespace f4m_1406a8d50

// @f4 0x1406a8da0
namespace f4m_1406a8da0 {
class BSFixedString;
class FactoryManager_1406a8da0;

class FactoryCreator_1406a8da0
{
public:
    virtual ~FactoryCreator_1406a8da0();
    virtual void* Create();
};

FactoryManager_1406a8da0* FUN_1406a90b0();
FactoryCreator_1406a8da0* FUN_1406a8f70(FactoryManager_1406a8da0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_1406a8da0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_1406a8da0* creator = FUN_1406a8f70(FUN_1406a90b0(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_1406a8da0

// @f4 0x1406a8e10
namespace f4m_1406a8e10 {
void FUN_141b41e60(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_1406a8e10(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(entry);
        ++entry;
    }
}
}   // namespace f4m_1406a8e10

// @f4 0x1406a8e70
namespace f4m_1406a8e70 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1406a8e70(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406a8e70

// @f4 0x1406a8ed0
namespace f4m_1406a8ed0 {
// FUN_1406a8ed0: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_1406a8ed0(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::FUN_1406a8ed0(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1406a8ed0

// @f4 0x1406a8f70
namespace f4m_1406a8f70 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1406a8f70 { uint64_t key; void* value; Entry_1406a8f70* next; };

struct Table_1406a8f70 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1406a8f70* sentinel;
    uint8_t pad18[0x1800];
    Entry_1406a8f70* entries;

    __forceinline Entry_1406a8f70* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1406a8f70* result = 0;
        if (entries) {
            Entry_1406a8f70* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1406a8f70 {
    uint8_t pad0[0x8];
    Table_1406a8f70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1406a8f70(Owner_1406a8f70* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1406a8f70* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1406a8f70
