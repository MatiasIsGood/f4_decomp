// src/f4staging/f4blk_140f20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <stdlib.h>

// @f4 0x140f23070
namespace f4m_140f23070 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140f23070(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140f23070

// @f4 0x140f230b0
namespace f4m_140f230b0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_140f230b0(void* self, VisitFn fn, bool resetCount)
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
}   // namespace f4m_140f230b0

// @f4 0x140f23140
namespace f4m_140f23140 {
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

extern HashEntry* FUN_140f23e70(HashTable* table, HashEntry* entries);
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
bool FUN_140f23140(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_140f23e70(table, entries);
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
}   // namespace f4m_140f23140

// @f4 0x140f232b0
namespace f4m_140f232b0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140f23140(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void FUN_140f24090(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140f232b0(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!FUN_140f23140(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        FUN_140f24090(map);
    }
}
}   // namespace f4m_140f232b0

// @f4 0x140f23350
namespace f4m_140f23350 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParameters;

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
    bool FUN_140f242c0(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f23f40();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParameters, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        FUN_140f23f40()->creators.FUN_140f242c0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace f4m_140f23350

// @f4 0x140f233a0
namespace f4m_140f233a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool FUN_140f242c0(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f23f40();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<IMovementParameters>* creator = this;
        FUN_140f23f40()->creators.FUN_140f242c0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >(key)
{
}
}   // namespace f4m_140f233a0

// @f4 0x140f233f0
namespace f4m_140f233f0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParameters;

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
    bool FUN_140f242c0(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f23f40();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    FUN_140f23f40()->creators.FUN_140f242c0(key, creator);
}
}   // namespace f4m_140f233f0

// @f4 0x140f23440
namespace f4m_140f23440 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class IMovementParameters;
class MovementParametersFixed;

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
    bool FUN_140f242c0(uint32_t& key, IBSTCreator<IMovementParameters>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f23f40();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters >, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<IMovementParameters>* creator = this;
    FUN_140f23f40()->creators.FUN_140f242c0(key, creator);
}
}   // namespace f4m_140f23440

// @f4 0x140f23490
namespace f4m_140f23490 {
extern const uint8_t DAT_142d47090;
extern const uint8_t DAT_142d470d0;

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

FactoryInstance* FUN_140f23f40();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f23140(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f24090(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140f23490(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d47090;
    FactoryManager* manager = &FUN_140f23f40()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f23140(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f24090(manager);
    }
    factory->vtable = &DAT_142d470d0;
    return factory;
}
}   // namespace f4m_140f23490

// @f4 0x140f23550
namespace f4m_140f23550 {
extern const uint8_t DAT_142d47110;
extern const uint8_t DAT_142d47150;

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

FactoryInstance* FUN_140f23f40();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f23140(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f24090(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140f23550(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d47110;
    FactoryManager* manager = &FUN_140f23f40()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f23140(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f24090(manager);
    }
    factory->vtable = &DAT_142d47150;
    return factory;
}
}   // namespace f4m_140f23550

// @f4 0x140f23850
namespace f4m_140f23850 {
struct HashEntry {
    uint64_t key;      // 00
    uint64_t value;    // 08
    HashEntry* next;   // 10

    void FUN_140f23f30(uint64_t* item);
};

struct StaticHashTable {
    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t good;         // 0C
    const void* sentinel;  // 10
    HashEntry buffer[64];  // 18
    HashEntry* entries;    // 618

    void FUN_140f23850();
};

// Destroys every occupied entry, releases the entry block and resets the counters.
void StaticHashTable::FUN_140f23850()
{
    HashEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                entry->FUN_140f23f30(&entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        free = 0;
        entries = 0;
    } else {
        capacity = 0;
        free = 0;
    }
    good = 0;
}
}   // namespace f4m_140f23850

// @f4 0x140f23990
namespace f4m_140f23990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23990

// @f4 0x140f239e0
namespace f4m_140f239e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f239e0

// @f4 0x140f23a30
namespace f4m_140f23a30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23a30

// @f4 0x140f23a80
namespace f4m_140f23a80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23a80

// @f4 0x140f23ad0
namespace f4m_140f23ad0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParameters, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParameters@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParameters, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParameters@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64> : public AutoRegisterCreator<MovementParameters, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParameters, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23ad0

// @f4 0x140f23b20
namespace f4m_140f23b20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementParametersFixed@@V?$BSTSmartPointerPathingFactoryManager@VIMovementParameters@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementParametersFixed, IMovementParameters>, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@VMovementParametersFixed@@VIMovementParameters@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64> : public AutoRegisterCreator<MovementParametersFixed, BSTSmartPointerPathingFactoryManager<IMovementParameters, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23b20

// @f4 0x140f23b70
namespace f4m_140f23b70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParameters@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParameters, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParameters, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParameters, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23b70

// @f4 0x140f23bc0
namespace f4m_140f23bc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementParametersFixed@@VIMovementParameters@@@@)
template <>
struct BSTDerivedCreator<MovementParametersFixed, IMovementParameters> : public IBSTCreator<IMovementParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23bc0

// @f4 0x140f23c10
namespace f4m_140f23c10 {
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

void* FUN_140f23c10(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f23c10

// @f4 0x140f23c60
namespace f4m_140f23c60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VIMovementParameters@@@@)
template <>
struct IBSTCreator<IMovementParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<IMovementParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<IMovementParameters>* object, unsigned int flags)
{
    object->IBSTCreator<IMovementParameters>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f23c60

// @f4 0x140f23cb0
namespace f4m_140f23cb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVActorMover@@)
class ActorMover {
public:
    virtual ~ActorMover() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ActorMover's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ActorMover::ScalarDeletingDestructor(unsigned int flags)
{
    this->ActorMover::~ActorMover();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140f23cb0

// @f4 0x140f23d30
namespace f4m_140f23d30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The settings of a moving actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class IMovementParameters {
public:
    IMovementParameters() : refCount(0) {}
    virtual ~IMovementParameters();

    uint32_t refCount;
};

// A speed that starts unset (-1).  src: reasoned
struct Speed {
    Speed() : value(-1.0f) {}

    float value;
};

// How fast an actor moves and turns.  src: RTTI (vtable name); layout src: reasoned
class MovementParameters : public IMovementParameters {
public:
    MovementParameters()
    {
    }
    ~MovementParameters();

    Speed walkSpeed;
    Speed runSpeed;
    Speed rotateSpeed;
    Speed rotateRunSpeed;
    Speed acceleration;
    Speed deceleration;
    Speed turnSpeed;
};

// Allocates and constructs a new MovementParameters.  src: modding community (Buffout 4 PDB)
template <>
IMovementParameters* BSTDerivedCreator<MovementParameters, IMovementParameters>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x30, 0, false);  // sizeof(MovementParameters)
    return memory ? new (memory) MovementParameters : 0;
}
}   // namespace f4m_140f23d30

// @f4 0x140f23dc0
namespace f4m_140f23dc0 {
class MemoryManager;
class MovementParametersFixed;
class IMovementParameters;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementParametersFixed* FUN_1409c3c50(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementParametersFixed, IMovementParameters> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementParametersFixed* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementParametersFixed* BSTDerivedCreator<MovementParametersFixed, IMovementParameters>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1409c3c50(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f23dc0

// @f4 0x140f23e20
namespace f4m_140f23e20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParameters, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParameters, IMovementParameters>* creator, IMovementParameters* object)
{
    delete object;
}
}   // namespace f4m_140f23e20

// @f4 0x140f23e40
namespace f4m_140f23e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementParametersFixed;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMovementParameters@@)
class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementParametersFixed, IMovementParameters>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementParametersFixed, IMovementParameters>* creator, IMovementParameters* object)
{
    delete object;
}
}   // namespace f4m_140f23e40

// @f4 0x140f23e60
namespace f4m_140f23e60 {
struct Self140f23e60 {
    void* f0;
    void* f1;
    void* value;
};

void FUN_140f23e60(Self140f23e60* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140f23e60

// @f4 0x140f23e70
namespace f4m_140f23e70 {
// BSTScatterTableEntry<uint, IBSTCreator<IMovementParameters>*>: one slot of the hash table.
struct UintIBSTCreatorIMovementParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorIMovementParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<IMovementParameters>*: the counts of a hash table.
struct UintIBSTCreatorIMovementParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorIMovementParametersEntry* GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorIMovementParametersEntry* UintIBSTCreatorIMovementParametersEntryKernel::GetNewEntry(UintIBSTCreatorIMovementParametersEntry* entries)
{
    UintIBSTCreatorIMovementParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140f23e70

// @f4 0x140f23f30
namespace f4m_140f23f30 {
// Does nothing (an empty override or callback).
void FUN_140f23f30()
{
}
}   // namespace f4m_140f23f30

// @f4 0x140f23f40
namespace f4m_140f23f40 {
// src: PC_PDB_2019 0x140f23f40
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IMovementParameters>,64,BSTSingletonImplicit> >::QInstance
// (Game/AI/Movement/ActorMover.cpp): waits on the init barrier, constructs the movement-parameters factory map once and
// returns it.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IMovementParameters;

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
extern char DAT_143797f50;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143797f50), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<IMovementParameters>, 64, BSTSingletonImplicit> MovementParametersFactory;

extern unsigned int DAT_145ad28f0;
extern uint32_t DAT_145ad2f28;
extern MovementParametersFactory DAT_145ad2900;
void FUN_142be4f20();

template <>
MovementParametersFactory& BSTSingletonImplicit<MovementParametersFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad28f0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad28f0, 1, 0);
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
                uiBarrier = DAT_145ad28f0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad2f28 & 1))
    {
        DAT_145ad2f28 |= 1;
        new (&DAT_145ad2900) MovementParametersFactory;
        atexit(FUN_142be4f20);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad28f0 = 2;
    }
    return DAT_145ad2900;
}
}   // namespace f4m_140f23f40
