// src/f4staging/f4blk_1424a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1424a2870
namespace f4m_1424a2870 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1424a3770(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1424a2870(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1424a3770(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1424a2870

// @f4 0x1424a29e0
namespace f4m_1424a29e0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_1424a2870(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void FUN_1424a3a90(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_1424a29e0(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!FUN_1424a2870(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        FUN_1424a3a90(map);
    }
}
}   // namespace f4m_1424a29e0

// @f4 0x1424a2a80
namespace f4m_1424a2a80 {
struct Item48 {
    uint8_t unk00[0x48];
};

struct Arg2 {
    uint8_t unk00[0x08];
    Item48* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

struct Obj {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4(uint32_t n) = 0;
};

extern void FUN_1424caee0(Item48* it, Obj* obj);

// src: reasoned from disassembly
bool FUN_1424a2a80(Obj* obj, Arg2* a2) {
    uint32_t n = a2->count;
    obj->vfn4(n);
    for (uint32_t i = 0; i < n; ++i) {
        FUN_1424caee0(&a2->items[i], obj);
    }
    return true;
}
}   // namespace f4m_1424a2a80

// @f4 0x1424a2ae0
namespace f4m_1424a2ae0 {
extern "C" void FUN_1424caee0(void* elem, void* dst);

uint8_t FUN_1424a2ae0(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_1424caee0(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 72;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424a2ae0

// @f4 0x1424a2b50
namespace f4m_1424a2b50 {
class BSPathingSolution;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424a3d60(uint32_t& key, IBSTCreator<BSPathingSolution>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f413a0();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > : public BSTDerivedCreator<BSPathingSolution, BSPathingSolution > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingSolution>* creator = this;
        FUN_140f413a0()->creators.FUN_1424a3d60(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >(key)
{
}
}   // namespace f4m_1424a2b50

// @f4 0x1424a2ba0
namespace f4m_1424a2ba0 {
class BSPathingSolution;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424a3d60(uint32_t& key, IBSTCreator<BSPathingSolution>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f413a0();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution >, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingSolution>* creator = this;
    FUN_140f413a0()->creators.FUN_1424a3d60(key, creator);
}
}   // namespace f4m_1424a2ba0

// @f4 0x1424a2bf0
namespace f4m_1424a2bf0 {
extern const uint8_t DAT_14302e200;
extern const uint8_t DAT_14302e240;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f413a0();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_1424a2870(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_1424a3a90(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1424a2bf0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_14302e200;
    FactoryManager* manager = &FUN_140f413a0()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_1424a2870(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_1424a3a90(manager);
    }
    factory->vtable = &DAT_14302e240;
    return factory;
}
}   // namespace f4m_1424a2bf0

// @f4 0x1424a2cb0
namespace f4m_1424a2cb0 {
struct InitializedOwner1424a2cb0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424a2cb0* FUN_1424a2cb0(InitializedOwner1424a2cb0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424a2cb0

// @f4 0x1424a2ce0
namespace f4m_1424a2ce0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1424a2ce0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1424a2ce0

// @f4 0x1424a2d10
namespace f4m_1424a2d10 {
struct InitializedOwner1424a2d10 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424a2d10* FUN_1424a2d10(InitializedOwner1424a2d10* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424a2d10

// @f4 0x1424a2d40
namespace f4m_1424a2d40 {
struct InitializedOwner1424a2d40 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1424a2d40* FUN_1424a2d40(InitializedOwner1424a2d40* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1424a2d40

// @f4 0x1424a2d70
namespace f4m_1424a2d70 {
void FUN_141b10d00(BSTArrayBase* array);

// Allocator of a small array: bit 31 of capacity marks the inline buffer as in use.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heap;
        void* local[14];
    } storage;
};

// Small array: the allocator with its 0x70-byte inline buffer, then the element count at +0x78.
struct SmallPointerArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;

    SmallPointerArray* FUN_1424a2d70();
};

// Constructor: marks the inline buffer as the storage and constructs the element count.
SmallPointerArray* SmallPointerArray::FUN_1424a2d70()
{
    allocator.capacity = 0x80000000;
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_1424a2d70

// @f4 0x1424a2df0
namespace f4m_1424a2df0 {
extern "C" {
    void FUN_141b10d00(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* FUN_1424a2df0(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    FUN_141b10d00((uint8_t*)self + 0x78);
    return self;
}
}   // namespace f4m_1424a2df0

// @f4 0x1424a2ec0
namespace f4m_1424a2ec0 {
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

    void FUN_1424a2ec0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424a2ec0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424a2ec0

// @f4 0x1424a2ef0
namespace f4m_1424a2ef0 {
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

    void FUN_1424a2ef0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424a2ef0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424a2ef0

// @f4 0x1424a2f20
namespace f4m_1424a2f20 {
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

    void FUN_1424a2f20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424a2f20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424a2f20

// @f4 0x1424a2f50
namespace f4m_1424a2f50 {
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

    void FUN_1424a2f50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424a2f50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424a2f50

// @f4 0x1424a2f80
namespace f4m_1424a2f80 {
extern "C" {
void FUN_1424fb4f0(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _1424a2f80_Elem {
    uint8_t bytes[56];
};

struct _SmallArr_1424a2f80 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[112];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_1424a2f80();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_1424a2f80::Clear_1424a2f80() {
    if (Data()) {
        uint32_t n = size;
        _1424a2f80_Elem* p = (_1424a2f80_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424fb4f0(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_1424a2f80
