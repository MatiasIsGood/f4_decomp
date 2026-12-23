// src/f4staging/f4blk_140f30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140f3b030
namespace f4m_140f3b030 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementHandlerAgentStairsHelper (src: RTTI)
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6B@
extern const void* const DAT_142d48308[];
// src: RTTI vtable ??_7MovementHandlerAgentStairsHelper@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48380[];
void FUN_1424e84c0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentStairsHelper vtable)
MovementHandlerAgentStairsHelper* MovementHandlerAgentStairsHelper_ScalarDeletingDestructor(MovementHandlerAgentStairsHelper* object, uint32_t flags)
{
    object->vtable = DAT_142d48308;
    object->vtableIMovementHandlerAgent = DAT_142d48380;
    FUN_1424e84c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f3b030

// @f4 0x140f3b0a0
namespace f4m_140f3b0a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern uint8_t DAT_142d48380[]; // the helper's default settings

class MovementHandlerAgentStairsHelper;
void FUN_1424e8480(MovementHandlerAgentStairsHelper* helper) throw(); // base class constructor

// src: RTTI
class MovementHandlerAgentStairsHelper
{
public:
    // The base class constructor has no name to call it by yet, so this constructor installs the vtable and members.
    MovementHandlerAgentStairsHelper()
    {
        stairs = NULL;
        settings = DAT_142d48380;
    }
    virtual void unk00();

    uint8_t unk08[0x10];
    void*   settings; // 0x18
    void*   stairs;   // 0x20
    uint64_t unk28;
};

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>)
struct StairsHelperCreator_140f3b0a0
{
    virtual void Unk00();
    virtual MovementHandlerAgentStairsHelper* Create(); // slot 1
};

// Virtual slot 1: creates a stairs helper.
MovementHandlerAgentStairsHelper* StairsHelperCreator_140f3b0a0::Create()
{
    MovementHandlerAgentStairsHelper* helper =
        static_cast<MovementHandlerAgentStairsHelper*>(FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(MovementHandlerAgentStairsHelper), 0, false));
    if (helper)
    {
        FUN_1424e8480(helper);
        helper->MovementHandlerAgentStairsHelper::MovementHandlerAgentStairsHelper();
        return helper;
    }
    return NULL;
}
}   // namespace f4m_140f3b0a0

// @f4 0x140f3b120
namespace f4m_140f3b120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3b120

// @f4 0x140f3b140
namespace f4m_140f3b140 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageActorCollision : RC { virtual ~MovementMessageActorCollision(); unsigned int pad0c; W<unsigned int> m10; MovementMessageActorCollision(); };
// src: RTTI
MovementMessageActorCollision::MovementMessageActorCollision() : m10(0) {}
}   // namespace f4m_140f3b140

// @f4 0x140f3b160
namespace f4m_140f3b160 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142d48498[];

Object* FUN_140f3b160(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d48498;
	apThis->u10 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_140f3b160

// @f4 0x140f3b180
namespace f4m_140f3b180 {
struct DispatchObject140f3b180 { const void* dispatch; };
extern const char DAT_142d48498[];
void FUN_1425540c0(DispatchObject140f3b180* self);

void FUN_140f3b180(DispatchObject140f3b180* self)
{
    self->dispatch = DAT_142d48498;
    FUN_1425540c0(self);
}
}   // namespace f4m_140f3b180

// @f4 0x140f3b1a0
namespace f4m_140f3b1a0 {
extern uint32_t DAT_145ad3b08;
extern uint32_t DAT_145ad3b0c;

uint32_t FUN_141b10470(void*, const char*, int, int);

uint32_t FUN_140f3b1a0()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        DAT_145ad3b08 = FUN_141b10470(&DAT_145ad3b08, "MovementMessageActorCollision", 0, 0);
    }
    return DAT_145ad3b08;
}
}   // namespace f4m_140f3b1a0

// @f4 0x140f3b1f0
namespace f4m_140f3b1f0 {
extern uint32_t DAT_145ad3b08;
extern uint32_t DAT_145ad3b0c;

uint32_t FUN_141b10470(void*, const char*, int, int);

uint32_t FUN_140f3b1f0()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        DAT_145ad3b08 = FUN_141b10470(&DAT_145ad3b08, "MovementMessageActorCollision", 0, 0);
    }
    return DAT_145ad3b08;
}
}   // namespace f4m_140f3b1f0

// @f4 0x140f3b240
namespace f4m_140f3b240 {
class MovementMessageActorCollision;

// src: RTTI (slot 3 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3b240(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b240

// @f4 0x140f3b250
namespace f4m_140f3b250 {
class MovementMessageActorCollision;

// src: RTTI (slot 4 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3b250(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b250

// @f4 0x140f3b260
namespace f4m_140f3b260 {
class MovementMessageActorCollision;

// src: RTTI (slot 5 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3b260(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b260

// @f4 0x140f3b270
namespace f4m_140f3b270 {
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

extern HashEntry* FUN_140f3b9c0(HashTable* table, HashEntry* entries);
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
bool FUN_140f3b270(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_140f3b9c0(table, entries);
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
}   // namespace f4m_140f3b270

// @f4 0x140f3b3e0
namespace f4m_140f3b3e0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140f3b270(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void FUN_140f3ba80(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140f3b3e0(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!FUN_140f3b270(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        FUN_140f3ba80(map);
    }
}
}   // namespace f4m_140f3b3e0

// @f4 0x140f3b480
namespace f4m_140f3b480 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActorCollision;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_140f3b480

// @f4 0x140f3b4d0
namespace f4m_140f3b4d0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActorCollision;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_140f3b4d0

// @f4 0x140f3b520
namespace f4m_140f3b520 {
extern const uint8_t DAT_142d48518;
extern const uint8_t DAT_142d48558;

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

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140f3b520(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d48518;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_142d48558;
    return factory;
}
}   // namespace f4m_140f3b520

// @f4 0x140f3b6b0
namespace f4m_140f3b6b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b6b0

// @f4 0x140f3b700
namespace f4m_140f3b700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b700

// @f4 0x140f3b750
namespace f4m_140f3b750 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1> struct AutoRegisterPathing;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterPathing@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterPathing() {}
};

// src: RTTI (slot 0 of AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b750

// @f4 0x140f3b7a0
namespace f4m_140f3b7a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b7a0

// @f4 0x140f3b7f0
namespace f4m_140f3b7f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, unsigned int flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b7f0

// @f4 0x140f3b840
namespace f4m_140f3b840 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

void FUN_1425540c0(MovementMessage* object);  // MovementMessage's destructor

// src: RTTI (slot 0 of MovementMessage's vtable, .?AVMovementMessage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementMessage* object, unsigned int flags)
{
    FUN_1425540c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b840

// @f4 0x140f3b8a0
namespace f4m_140f3b8a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1425540c0(void* object);

// src: RTTI (MovementMessageActorCollision, vtable slot 0 is its scalar deleting destructor)
class MovementMessageActorCollision
{
public:
	virtual ~MovementMessageActorCollision() { FUN_1425540c0(this); }

	void* FUN_140f3b8a0(unsigned int flags);
};

void* MovementMessageActorCollision::FUN_140f3b8a0(unsigned int flags)
{
	this->MovementMessageActorCollision::~MovementMessageActorCollision();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3b8a0

// @f4 0x140f3b930
namespace f4m_140f3b930 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct MessageHeader {
    MessageHeader() : type(0) {}

    uint32_t type;
};

struct ActorRef {
    ActorRef() : handle(0) {}

    uint32_t handle;
};

class MovementMessageActorCollision : public MessageHeader {
public:
    MovementMessageActorCollision() {}
    virtual ~MovementMessageActorCollision();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t unk0c;
    ActorRef actor;
};

// Creates an actor-collision movement message.
MovementMessageActorCollision* FUN_140f3b930() {
    return new MovementMessageActorCollision();
}
}   // namespace f4m_140f3b930

// @f4 0x140f3b990
namespace f4m_140f3b990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessageActorCollision;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementMessage@@)
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* creator, MovementMessage* object)
{
    delete object;
}
}   // namespace f4m_140f3b990

// @f4 0x140f3b9b0
namespace f4m_140f3b9b0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void FUN_140f3b9b0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_140f3b9b0

// @f4 0x140f3b9c0
namespace f4m_140f3b9c0 {
// BSTScatterTableEntry<uint, IBSTCreator<MovementMessage>*>: one slot of the hash table.
struct UintIBSTCreatorMovementMessageEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorMovementMessageEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<MovementMessage>*: the counts of a hash table.
struct UintIBSTCreatorMovementMessageEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorMovementMessageEntry* GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorMovementMessageEntry* UintIBSTCreatorMovementMessageEntryKernel::GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries)
{
    UintIBSTCreatorMovementMessageEntry* entry = nullptr;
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
}   // namespace f4m_140f3b9c0

// @f4 0x140f3ba60
namespace f4m_140f3ba60 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_140f3ba60(Arg* first, Arg* second);
};

void FUN_140f3bc90(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_140f3ba60(Arg* first, Arg* second)
{
    FUN_140f3bc90(&member, first, &second);
    return true;
}
}   // namespace f4m_140f3ba60

// @f4 0x140f3ba80
namespace f4m_140f3ba80 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_140f3bb40(void* table, void* entries, uint32_t hash, void* entry);

void FUN_140f3ba80(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_140f3bb40(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140f3ba80

// @f4 0x140f3bb40
namespace f4m_140f3bb40 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140f3b9c0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140f3bb40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140f3b9c0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140f3bb40

// @f4 0x140f3bc90
namespace f4m_140f3bc90 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140f3b270(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_140f3ba80(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140f3bc90(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140f3b270(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_140f3ba80(a_map);
	}
}
}   // namespace f4m_140f3bc90

// @f4 0x140f3be10
namespace f4m_140f3be10 {
uint64_t FUN_1424ef0d0(uint64_t);
uint64_t FUN_14253cd10(uint64_t);
class DispatchInterface140f3be10_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142d485d8[];
extern unsigned char DAT_142d48650[];
extern unsigned char DAT_142d48678[];
extern unsigned char DAT_142d485b0[];
extern unsigned char DAT_146594890[];

uint64_t FUN_140f3be10(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d485d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d48650);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142d48678);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142d485b0);
        const uint64_t callResult1 = FUN_1424ef0d0(arg1 + 0x20);
        return FUN_14253cd10(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140f3be10_40*>(value4)->Invoke(reinterpret_cast<uintptr_t>(DAT_146594890));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142d485b0);
    FUN_1424ef0d0(arg1 + 0x20);
    return FUN_14253cd10(arg1);
}
}   // namespace f4m_140f3be10

// @f4 0x140f3be90
namespace f4m_140f3be90 {
struct Holder
{
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    uint8_t unknown021[0x7];
    void* unknown028;
};

class Listener
{
public:
    virtual void unknown000();
    virtual void unknown008(const unsigned char* global, uint8_t* field);
};

extern unsigned char DAT_146594890[];

void FUN_140f3be90(Holder* holder, Listener* listener)
{
    holder->unknown028 = listener;
    listener->unknown008(DAT_146594890, &holder->unknown020);
}
}   // namespace f4m_140f3be90

// @f4 0x140f3bec0
namespace f4m_140f3bec0 {
// src: reasoned layout from this function: the held object (slot 4 takes a key)
class KeyedReleaseTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const void* key);
};

// src: reasoned layout from this function: the owner (the held object at +0x28)
struct KeyedReleaseOwner {
    uint8_t unk00[0x28];
    KeyedReleaseTarget* target;   // 28
};

extern uint8_t DAT_146594890;   // the key

// src: the function's name is not known. Passes DAT_146594890 to the held object's slot 4 and forgets the object.
void FUN_140f3bec0(KeyedReleaseOwner* owner)
{
    if (owner->target) {
        owner->target->v04(&DAT_146594890);
        owner->target = 0;
    }
}
}   // namespace f4m_140f3bec0

// @f4 0x140f3bf00
namespace f4m_140f3bf00 {
extern int DAT_145ad3b38;
extern unsigned char DAT_145ad3b30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be54d0();

void* FUN_140f3bf00()
{
    if ((DAT_145ad3b38 & 1) == 0)
    {
        DAT_145ad3b38 = DAT_145ad3b38 | 1;
        FUN_141b41d40(DAT_145ad3b30, "Planner Direct Control");
        FUN_142936bcc(FUN_142be54d0);
    }
    return DAT_145ad3b30;
}
}   // namespace f4m_140f3bf00

// @f4 0x140f3bf60
namespace f4m_140f3bf60 {
extern int DAT_145ad3b38;
extern unsigned char DAT_145ad3b30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be54d0();

void* FUN_140f3bf60()
{
    if ((DAT_145ad3b38 & 1) == 0)
    {
        DAT_145ad3b38 = DAT_145ad3b38 | 1;
        FUN_141b41d40(DAT_145ad3b30, "Planner Direct Control");
        FUN_142936bcc(FUN_142be54d0);
    }
    return DAT_145ad3b30;
}
}   // namespace f4m_140f3bf60

// @f4 0x140f3bfc0
namespace f4m_140f3bfc0 {
uint8_t FUN_140f3bfc0()
{
    return 0x88;
}
}   // namespace f4m_140f3bfc0

// @f4 0x140f3bfd0
namespace f4m_140f3bfd0 {
unsigned char FUN_140f3bfd0()
{
    return 0x88;
}
}   // namespace f4m_140f3bfd0
