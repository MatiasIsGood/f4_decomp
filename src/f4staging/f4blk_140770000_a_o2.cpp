// src/f4staging/f4blk_140770000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x14077a200
namespace f4m_14077a200 {
extern uint32_t DAT_1438cce04;

struct Handle_14077a200
{
    uint32_t value;                     
};

struct Object_14077a200
{
    uint64_t unk00;                     
};

struct Record_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint16_t unk18;                     
    uint8_t formType;                   
};

struct Block_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
};

struct Stream_14077a200
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool& value);
    virtual void unk58();
    virtual void unk60(uint32_t& value);
};

struct Part_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint32_t hActor;                    
    uint32_t unk14;                     
    Block_14077a200 LockData;   
    bool bRespectMinUse;                

// src: PC_PDB_2019 0x14077a200
    void FUN_14077a200(Stream_14077a200* arStream);
};

Record_14077a200* FUN_140152c90(uint32_t id);
Handle_14077a200* FUN_140d89690(Object_14077a200* actor, Handle_14077a200* handle);
Block_14077a200* FUN_14030acc0(Block_14077a200* p);
void FUN_14030b020(void* dest, const void* src);
void FUN_14030afc0(void* p);

void Part_14077a200::FUN_14077a200(Stream_14077a200* arStream)
{
    hActor = DAT_1438cce04;
    ((Part_14077a200*)this)[0].bRespectMinUse = true;

    bool bhasActor = false;
    arStream->unk50(bhasActor);
    if (bhasActor)
    {
        uint32_t uiactorID = 0;
        arStream->unk60(uiactorID);

        Record_14077a200* form = FUN_140152c90(uiactorID);
        if (form != 0)
        {
            Object_14077a200* actor = (form->formType == 0x41) ? (Object_14077a200*)form : 0;
            if (actor != 0)
            {
                Handle_14077a200 handle;
                hActor = FUN_140d89690(actor, &handle)->value;

                Block_14077a200 lockData;
                Block_14077a200* lockDataPtr = FUN_14030acc0(&lockData);
                FUN_14030b020(&LockData, lockDataPtr);
                FUN_14030afc0(&lockData);
            }
        }
        arStream->unk50(bRespectMinUse);
    }
}
}   // namespace f4m_14077a200

// @f4 0x14077a2e0
namespace f4m_14077a2e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14077a2e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077a2e0

// @f4 0x14077a360
namespace f4m_14077a360 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14077a360(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077a360

// @f4 0x14077a410
namespace f4m_14077a410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14077a410(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077a410

// @f4 0x14077a460
namespace f4m_14077a460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14077a460(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077a460

// @f4 0x14077a4e0
namespace f4m_14077a4e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14077a4e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077a4e0

// @f4 0x14077a500
namespace f4m_14077a500 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14077a500(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077a500

// @f4 0x14077a530
namespace f4m_14077a530 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_14077a530(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_14077a530

// @f4 0x14077a5c0
namespace f4m_14077a5c0 {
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

extern HashEntry* FUN_14077aef0(HashTable* table, HashEntry* entries);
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
bool FUN_14077a5c0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_14077aef0(table, entries);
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
}   // namespace f4m_14077a5c0

// @f4 0x14077a730
namespace f4m_14077a730 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_14077a5c0(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void FUN_14077b100(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_14077a730(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!FUN_14077a5c0(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        FUN_14077b100(map);
    }
}
}   // namespace f4m_14077a730

// @f4 0x14077a7e0
namespace f4m_14077a7e0 {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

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
    bool FUN_14077b310(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14077afb0();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public BSTDerivedCreator<PathingLockData, BSPathingLockData > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingLockData>* creator = this;
        FUN_14077afb0()->creators.FUN_14077b310(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >(key)
{
}
}   // namespace f4m_14077a7e0

// @f4 0x14077a830
namespace f4m_14077a830 {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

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
    bool FUN_14077b310(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14077afb0();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingLockData>* creator = this;
    FUN_14077afb0()->creators.FUN_14077b310(key, creator);
}
}   // namespace f4m_14077a830

// @f4 0x14077aa70
namespace f4m_14077aa70 {
void FUN_14077afa0(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void FUN_14077aa70(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                FUN_14077afa0(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_14077aa70

// @f4 0x14077abb0
namespace f4m_14077abb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffdc0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077abb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffdc0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077abb0

// @f4 0x14077ac00
namespace f4m_14077ac00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffdc0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077ac00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffdc0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077ac00

// @f4 0x14077ac50
namespace f4m_14077ac50 {
class BSPathingLockData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingLockData, BSPathingLockData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingLockData>* BSTDerivedCreator_PathingLockData_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14077ac50

// @f4 0x14077aca0
namespace f4m_14077aca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14077aca0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14077aca0

// @f4 0x14077acf0
namespace f4m_14077acf0 {
class BSPathingLockData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSPathingLockData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingLockData>* IBSTCreator_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14077acf0

// @f4 0x14077ad40
namespace f4m_14077ad40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffd38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14077ad40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffd38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077ad40

// @f4 0x14077ad90
namespace f4m_14077ad90 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct PathingLockList;

void FUN_14030afc0(PathingLockList* list) throw();

// Container of lock entries released by its destructor.
struct PathingLockList
{
    uint8_t data[0x10];

    ~PathingLockList() { FUN_14030afc0(this); }
};

// Base of pathing lock data.
class BSPathingLockData
{
public:
    virtual ~BSPathingLockData() {}

    uint8_t pad08[0x10];
};

// Pathing lock data owning a list of locks.
class PathingLockData : public BSPathingLockData
{
public:
    ~PathingLockData() throw() {}

    PathingLockData* FUN_14077ad90(uint32_t flags);

    PathingLockList locks;  // 0x18
};

// Deleting destructor: destroys the object and frees it when asked to.
PathingLockData* PathingLockData::FUN_14077ad90(uint32_t flags)
{
    this->PathingLockData::~PathingLockData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14077ad90

// @f4 0x14077ae30
namespace f4m_14077ae30 {
struct MemoryManager;
struct PathingLockStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_14030acc0(PathingLockStorage* storage) throw();

struct PathingLockStorage
{
    void* entries;
    uint64_t capacity;
    void* pendingEntries;
    uint64_t pendingCapacity;
    uint32_t count;

    PathingLockStorage() throw() { FUN_14030acc0(this); }
};

struct RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t referenceCount;

    RefCountedPathingData() throw() : referenceCount(0) {}
};

struct PathingLockData : RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t ownerThread;
    PathingLockStorage storage;
    bool enabled;

    PathingLockData() throw() : ownerThread(0), enabled(true) {}
};

PathingLockData* FUN_14077ae30()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(PathingLockData), 0, false);
    return new (memory) PathingLockData;
}
}   // namespace f4m_14077ae30

// @f4 0x14077aec0
#pragma push_macro("BSPathingLockData_DESTRUCTOR_DECLARED")
namespace f4m_14077aec0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingLockData_DESTRUCTOR_DECLARED
#define BSPathingLockData_DESTRUCTOR_DECLARED
class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
};
#endif

void FUN_14077aec0(void*, BSPathingLockData* product)
{
    delete product;
}
}   // namespace f4m_14077aec0
#pragma pop_macro("BSPathingLockData_DESTRUCTOR_DECLARED")

// @f4 0x14077aee0
namespace f4m_14077aee0 {
void FUN_14077aee0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14077aee0

// @f4 0x14077aef0
namespace f4m_14077aef0 {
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

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14077aef0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14077aef0

// @f4 0x14077afa0
namespace f4m_14077afa0 {
// Does nothing (an empty override or callback).
void FUN_14077afa0()
{
}
}   // namespace f4m_14077afa0

// @f4 0x14077afb0
namespace f4m_14077afb0 {
// src: PC_PDB_2019 0x14077afb0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingLockData;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143744f78;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143744f78), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingLockData>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a06e00;
extern uint32_t DAT_145a07438;
extern FactoryInstance DAT_145a06e10;
void FUN_142bbe210();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a06e00;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a06e00, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a06e00;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a07438 & 1))
    {
        DAT_145a07438 |= 1;
        new (&DAT_145a06e10) FactoryInstance;
        atexit(FUN_142bbe210);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a06e00 = 2;
    }
    return DAT_145a06e10;
}
}   // namespace f4m_14077afb0
