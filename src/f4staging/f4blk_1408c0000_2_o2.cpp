// src/f4staging/f4blk_1408c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1408c2090
namespace f4m_1408c2090 {
struct HandleObject
{
    virtual ~HandleObject();
    virtual void DeleteThis();
    long referenceCountAndFlags;

    void Release()
    {
        const unsigned referenceMask = 0x3ff;
        if ((_InterlockedDecrement(&referenceCountAndFlags) & referenceMask) == 0)
            DeleteThis();
    }
};

struct Actor
{
    void* formDispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    HandleObject handleObject;
};

struct ActorHandle
{
    uint32_t id;
};

struct SaveWriter;
struct PositionTracker;

bool FUN_140023740(const ActorHandle* handle, Actor** actor);
void FUN_140d09aa0(SaveWriter* writer, Actor* actor, unsigned flags);
void FUN_14108be50(PositionTracker* tracker, SaveWriter* writer);

struct PositionTracker
{
    void* dispatch;
    uint64_t trackerState;
    ActorHandle actorHandle;

    void FUN_1408c2090(SaveWriter* writer);
};

void PositionTracker::FUN_1408c2090(SaveWriter* writer)
{
    FUN_14108be50(this, writer);
    ActorHandle handle = actorHandle;
    Actor* resolvedActor = 0;
    FUN_140023740(&handle, &resolvedActor);

    Actor* actor = resolvedActor;
    FUN_140d09aa0(writer, actor, 0);
    if (actor)
        actor->handleObject.Release();
}
}   // namespace f4m_1408c2090

// @f4 0x1408c2110
namespace f4m_1408c2110 {
// src: PC_PDB_2019 0x1408c2110 (CombatPositionTracker::LoadGame, Game/AI/Combat/CombatPositionMap.cpp)
// After the base class has read its state, read the tracked actor's handle and, when that actor has a combat
// controller, register again for the path-state and movement events the tracker listens to.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(NiPointer&& arPointer)
    {
        T* p = arPointer.m_pObject;
        arPointer.m_pObject = 0;
        m_pObject = p;
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle Untyped;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSLoadGameBuffer
{
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

class CombatPtr
{
public:
    CombatPtr* FUN_1409b3be0(void* apObject);

    void* pThread;
    void* pObject;
};

class CombatDelegateBase
{
public:
    CombatPtr Ptr;  // 00
};

template <class Event>
class CombatDelegate : public CombatDelegateBase
{
public:
    void (*pFunction)(const CombatPtr&, const Event&);  // 10
};

class CombatPositionTracker;

class CombatEventSource
{
protected:
    void Register(unsigned int auiEventID, const CombatDelegateBase& arDelegate);

    friend class CombatPositionTracker;
};

class CombatController : public CombatEventSource
{
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char unk30[0x328 - 0x30];
    CombatController* pCombatController;  // 328
};

// Reasoned: looks an actor up through its handle; the reference it took is held by spActor.
struct ActorLookup
{
    ActorLookup(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

// Reasoned: keeps an actor looked up through its handle alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(BSPointerHandle<Actor> ahActor)
    {
        ActorLookup lookup(ahActor);
        pActor = lookup.pActor;
        spActor = static_cast<NiPointer<Actor>&&>(lookup.spActor);
    }

    NiPointer<Actor> spActor;   // 00
    Actor* pActor;              // 08
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*FUNC)(A)>
        static void EvaluateFunction(const CombatPtr& arPtr, A arg);
    };
}

class CombatPathStateChangeEvent;
class CombatMovementEvent;

extern unsigned int DAT_145a5ccec;  // CombatPathStateChangeEvent's combat event ID
extern unsigned int DAT_145a5cf38;  // CombatMovementEvent's combat event ID

class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* pUnknown08;
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;

template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public Base
{
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);
};

class CombatPositionTracker
    : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    void ProcessEvent(const CombatPathStateChangeEvent& arEvent);
    void ProcessEvent(const CombatMovementEvent& arEvent);

    BSPointerHandle<Actor> hActor;  // 10
};

void CombatPositionTracker::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw()
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);

    ActorReferenceLock spactor(hActor);
    if (spactor.pActor && spactor.pActor->pCombatController)
    {
        CombatDelegate<CombatPathStateChangeEvent> pathDelegate;
        pathDelegate.Ptr.FUN_1409b3be0(this);
        pathDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatPathStateChangeEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(DAT_145a5ccec, pathDelegate);

        CombatDelegate<CombatMovementEvent> movementDelegate;
        movementDelegate.Ptr.FUN_1409b3be0(this);
        movementDelegate.pFunction = &CombatDelegateUtilities::CombatDelegateFactory1<CombatPositionTracker, void, const CombatMovementEvent&>::EvaluateFunction<&CombatPositionTracker::ProcessEvent>;
        spactor.pActor->pCombatController->Register(DAT_145a5cf38, movementDelegate);
    }
}
}   // namespace f4m_1408c2110

// @f4 0x1408c2210
namespace f4m_1408c2210 {
extern uint32_t DAT_145a5cf34;
extern const char DAT_142d0f7a8[];
extern uint32_t DAT_145a5cf30;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408c2210()
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = FUN_14108a550(DAT_142d0f7a8);
    }
    return DAT_145a5cf30;
}
}   // namespace f4m_1408c2210

// @f4 0x1408c2290
namespace f4m_1408c2290 {
struct Node_1408c2290
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408c2290* a_node, Node_1408c2290* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408c2290
{
    Node_1408c2290* node;
};

uint32_t FUN_1408c2290(NodeRef_1408c2290* a_this, Node_1408c2290* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408c2290

// @f4 0x1408c2300
namespace f4m_1408c2300 {
struct Node_1408c2300
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408c2300* a_node, Node_1408c2300* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408c2300
{
    Node_1408c2300* node;
};

uint32_t FUN_1408c2300(NodeRef_1408c2300* a_this, Node_1408c2300* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408c2300

// @f4 0x1408c2370
namespace f4m_1408c2370 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1408c2370(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408c2370

// @f4 0x1408c23e0
namespace f4m_1408c23e0 {
class BGSSaveGameBuffer;
class CombatPosition;
class TESForm;
uint64_t FUN_1408c23e0(uint64_t *a1,uint32_t *a2,uint8_t *a3);
class BGSSaveGameBuffer {
public:
    void SaveFormID(TESForm const *, unsigned int);
    void SaveDataEndian(void const *, unsigned int, unsigned int, unsigned int);
};
class CombatPosition {
public:
    void SaveGame(BGSSaveGameBuffer *) const;
};

bool FUN_140023740(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

uint64_t FUN_1408c23e0(uint64_t *a1,uint32_t *a2,uint8_t *a3)
{
    uint8_t *self;
    struct { uint8_t *v; } w_v3;
    uint32_t home_8;
    uint8_t *home_10;

    home_8 = *a2;
    self = *(uint8_t **)*a1;
    home_10 = (uint8_t *)0x0;
    FUN_140023740((uint8_t *)&home_8, (uint8_t *)&home_10);
    w_v3.v = home_10;
    ((BGSSaveGameBuffer *)(self))->SaveFormID((TESForm const *)(home_10), 0);
    if (w_v3.v != (uint8_t *)0x0) {
        DecRefCount(w_v3.v + 0x20);
    }
    ((BGSSaveGameBuffer *)(*(uint8_t **)*a1))->SaveDataEndian((void const *)((uint8_t *)(a2 + 1)), 4, 4, 0);
    ((CombatPosition *)(a3))->SaveGame((BGSSaveGameBuffer *)(*(uint8_t **)*a1));
    return 1;
}
}   // namespace f4m_1408c23e0

// @f4 0x1408c24b0
namespace f4m_1408c24b0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408c24b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c24b0

// @f4 0x1408c2530
namespace f4m_1408c2530 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408c2530(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408c2530

// @f4 0x1408c25c0
namespace f4m_1408c25c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408c25c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408c25c0

// @f4 0x1408c25e0
namespace f4m_1408c25e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1408c25e0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408c25e0

// @f4 0x1408c2630
namespace f4m_1408c2630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408c2630(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408c2630

// @f4 0x1408c2680
namespace f4m_1408c2680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408c2680(ManagedObject* const& object)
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
}   // namespace f4m_1408c2680

// @f4 0x1408c2740
namespace f4m_1408c2740 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1408c2740: hash a 64-bit value with the supplied seed.
uint32_t FUN_1408c2740(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1408c2740

// @f4 0x1408c2760
namespace f4m_1408c2760 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1408c2760(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1408c2760

// @f4 0x1408c2780
namespace f4m_1408c2780 {
struct ScatterKey
{
    uint32_t low;   // 00
    uint32_t high;  // 04
};

struct ScatterEntry
{
    ScatterKey key;       // 00
    uint64_t value;       // 08
    uint64_t extra;       // 10
    ScatterEntry* next;   // 18
};

struct ScatterTable
{
    uint32_t unk00;           // 00
    uint32_t capacity;        // 04
    uint32_t freeCount;       // 08
    uint32_t unk0C;           // 0C
    ScatterEntry* sentinel;   // 10

    bool FUN_1408c2780(ScatterEntry* entries, uint32_t hash, const ScatterKey& key);
};

// Removes the entry with the given key from its bucket chain; returns whether one was found.
bool ScatterTable::FUN_1408c2780(ScatterEntry* entries, uint32_t hash, const ScatterKey& key)
{
    bool removed = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry->next) {
            ScatterEntry* previous = 0;
            do {
                if (entry->key.low == key.low && entry->key.high == key.high) {
                    ScatterEntry* end = sentinel;
                    removed = true;
                    if (entry->next == end) {
                        if (previous)
                            previous->next = end;
                        entry->next = 0;
                    } else {
                        ScatterEntry* next = entry->next;
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1408c2780

// @f4 0x1408c2850
namespace f4m_1408c2850 {
void FUN_1409b3be0(void*);
void FUN_1408c28b0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1408c2850(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1408c28b0;
    return apArg1;
}
}   // namespace f4m_1408c2850

// @f4 0x1408c2880
namespace f4m_1408c2880 {
void FUN_1409b3be0(void*);
void FUN_1408c28e0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1408c2880(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1408c28e0;
    return apArg1;
}
}   // namespace f4m_1408c2880

// @f4 0x1408c28b0
namespace f4m_1408c28b0 {
struct Arg1;

struct Member8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned __int64 u0;
	Member8_Arg1 k8;
};

extern unsigned __int64 DAT_145a5cd58;
void FUN_1409b3c20();
void FUN_1408c0760(unsigned __int64, unsigned __int64, void*, unsigned int);

void FUN_1408c28b0(void*, Arg1* apArg1)
{
	FUN_1409b3c20();
	FUN_1408c0760(DAT_145a5cd58, apArg1->u0, &apArg1->k8, 0);
}
}   // namespace f4m_1408c28b0

// @f4 0x1408c28e0
namespace f4m_1408c28e0 {
void FUN_1408c1f10(void*, void*);
void* FUN_1409b3c20(void*, void*);

void FUN_1408c28e0(void* apArg1, void* apArg2)
{
    void* result = FUN_1409b3c20(apArg1, apArg2);
    FUN_1408c1f10(result, apArg2);
}
}   // namespace f4m_1408c28e0

// @f4 0x1408c2910
namespace f4m_1408c2910 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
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

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The map of combat positions.  src: modding community (Buffout 4 PDB, name)
class CombatPositionMap {
public:
    // The key of a combat position.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (8 bytes)
    struct Key {
        uint32_t data[2];
    };
};

// A combat position.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct CombatPosition {
    uint32_t data[4];
};

// A hash table: combat position keys to positions.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PositionTable {
public:
    struct Entry {
        CombatPositionMap::Key key;
        CombatPosition value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_522c9eb88a9daa13a9fb81cd1238e5b2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1408c2910(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_: the work done on each position (its type has no name in C++).
struct Work522c9eb8 {
    // _lambda_522c9eb88a9daa13a9fb81cd1238e5b2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1408c23e0(CombatPositionMap::Key& key, CombatPosition& value);

    BSContainer::ForEachResult operator()(CombatPositionMap::Key& key, CombatPosition& value) { return FUN_1408c23e0(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PositionTable::FUN_1408c2910<Work522c9eb8>(Work522c9eb8& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1408c2910

// @f4 0x1408c2a00
namespace f4m_1408c2a00 {
struct CombatPosition_1408c2a00
{
    float x;
    float y;
    float z;
    float data;
};

struct Key_1408c2a00
{
    uint32_t a;
    uint32_t b;
};

struct Entry_1408c2a00
{
    Key_1408c2a00 key;
    CombatPosition_1408c2a00 value;
    Entry_1408c2a00* next;
};

struct Table_1408c2a00
{
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    Entry_1408c2a00* sentinel;
    uint64_t pad18;
    Entry_1408c2a00* entries;
};

bool FUN_1408c2a00(Table_1408c2a00* table, Entry_1408c2a00* entries, uint32_t hashValue, const Key_1408c2a00& key, CombatPosition_1408c2a00& out)
{
    Entry_1408c2a00* result = 0;
    if (entries) {
        Entry_1408c2a00* e = &entries[hashValue & (table->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key.a == key.a && e->key.b == key.b) {
                    result = e;
                    break;
                }
                    e = e->next;
                
            } while (e && e != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        out.x = result->value.x;
        out.y = result->value.y;
        out.z = result->value.z;
        out.data = result->value.data;
    }
    return found;
}
}   // namespace f4m_1408c2a00

// @f4 0x1408c2ac0
namespace f4m_1408c2ac0 {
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

void FUN_1408c2ac0(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_1408c2ac0

// @f4 0x1408c2d70
namespace f4m_1408c2d70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1408c3fa0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1408c2b90(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1408c2d70(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1408c2b90(table, table->entries, keyHash, key, value, extra)) {
        FUN_1408c3fa0(table);
    }
}
}   // namespace f4m_1408c2d70

// @f4 0x1408c2e10
namespace f4m_1408c2e10 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0f810;
extern char DAT_142d0f850;
extern unsigned int DAT_145a5cf30;
extern unsigned int DAT_145a5cf34;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1408c2e10(Registrant* object)
{
    if ((DAT_145a5cf34 & 1) == 0) {
        DAT_145a5cf34 |= 1;
        DAT_145a5cf30 = FUN_14108a550("CombatPositionTracker");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5cf30;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0f810;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d0f850;
    return object;
}
}   // namespace f4m_1408c2e10

// @f4 0x1408c2f00
namespace f4m_1408c2f00 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPositionTracker;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPositionTracker, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPositionTracker, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1408c2f00

// @f4 0x1408c2f50
namespace f4m_1408c2f50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPositionTracker;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPositionTracker, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1408c2f50
