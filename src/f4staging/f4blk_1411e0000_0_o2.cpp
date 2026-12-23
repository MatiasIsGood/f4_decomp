// src/f4staging/f4blk_1411e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x1411e0020
namespace f4m_1411e0020 {
extern "C" void FUN_142488de0(void* self, void* src);
extern "C" void FUN_1424891c0(void* self);

struct Cls_1411e0020 {
    uint8_t unk00[0x30];
    float unk30;
    uint8_t unk34[4];
    float unk38;
};

extern "C" void FUN_1411e0020(void* self, uint32_t index, uint32_t count, void* src, float a, float b)
{
    Cls_1411e0020* rbx = reinterpret_cast<Cls_1411e0020*>(
        reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(self)) + (static_cast<uint64_t>(index) << 6));
    if (count != 0) {
        uint64_t edi = count;
        do {
            if (rbx != nullptr) {
                FUN_142488de0(rbx, src);
                rbx->unk30 = a;
                rbx->unk38 = b;
            }
            rbx = reinterpret_cast<Cls_1411e0020*>(reinterpret_cast<uint8_t*>(rbx) + 0x40);
            --edi;
        } while (edi != 0);
    }
    FUN_1424891c0(src);
}
}   // namespace f4m_1411e0020

// @f4 0x1411e00b0
namespace f4m_1411e00b0 {
class Node_1411e00b0;

struct Container_1411e00b0
{
    uint8_t field00[0x30];
    Node_1411e00b0* head;
};

class Node_1411e00b0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40(void* arg);

    uint8_t field08[0x8];
    Node_1411e00b0* next;
};

void FUN_1411e00b0(Container_1411e00b0* container, void** arg)
{
    Node_1411e00b0* current = container->head;
    if (current == 0)
        return;
    Node_1411e00b0* next;
    do
    {
        next = current->next;
        current->unk40(*arg);
        current = next;
    } while (current != 0);
}
}   // namespace f4m_1411e00b0

// @f4 0x1411e00f0
namespace f4m_1411e00f0 {
struct Event;
struct EventListener;

struct ListenerDispatch
{
    void* otherCallbacks[6];
    void (*notify)(EventListener* listener, Event* event);
};

struct EventListener
{
    ListenerDispatch* dispatch;
    EventListener* previous;
    EventListener* next;
};

struct EventSource
{
    char sourceState[0x30];
    EventListener* listeners;

    void FUN_1411e00f0(Event* const& event);
};

void EventSource::FUN_1411e00f0(Event* const& event)
{
    EventListener* listener = listeners;
    while (listener)
    {
        EventListener* next = listener->next;
        listener->dispatch->notify(listener, event);
        listener = next;
    }
}
}   // namespace f4m_1411e00f0

// @f4 0x1411e0130
namespace f4m_1411e0130 {
class DispatchInterface1411e0130_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void FUN_1411e0130(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value61;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(loopValue1);
            const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg2);
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x10);
            reinterpret_cast<DispatchInterface1411e0130_2a*>(loopValue1)->Invoke(value351);
            loopValue1 = value381;
            if (value381 != 0) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1411e0130

// @f4 0x1411e0170
namespace f4m_1411e0170 {
// The owner's child list head lives at +0x30; each node has a vtable, a link at +0x10.  src: reasoned name
struct Node;

struct NodeVTable {
    void* pad000[0x48 / 8];
    void (*visit)(Node* node, void* value);  // +0x48
};

struct Node {
    NodeVTable* vtable;  // +0x00
    void* pad008;
    Node* next;          // +0x10
};

struct Owner {
    char pad000[0x30];
    Node* head;  // +0x30
};

// Visits every node of the owner's list with the value held by the argument.  src: reasoned name
void FUN_1411e0170(Owner* self, void** value)
{
    Node* node = self->head;
    if (node != NULL) {
        do {
            Node* next = node->next;
            node->vtable->visit(node, *value);
            node = next;
        } while (node != NULL);
    }
}
}   // namespace f4m_1411e0170

// @f4 0x1411e01b0
namespace f4m_1411e01b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct CombatPath;

namespace CombatPathManager
{
    struct QueuedPathData
    {
        uint8_t unknown000[0x18];
        QueuedPathData& operator=(const QueuedPathData& source);
    };
}

struct ScatterEntry
{
    const CombatPath* key;
    CombatPathManager::QueuedPathData value;
    ScatterEntry* next;
};

struct ScatterKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    ScatterEntry* pTerminator;
};

bool FUN_1411e01b0(const ScatterKernel* table, const ScatterEntry* entries, unsigned int hash, const CombatPath* const& key, CombatPathManager::QueuedPathData& value)
{
    const ScatterEntry* found = NULL;
    if (entries != NULL)
    {
        unsigned int index = (table->uiSize - 1) & hash;
        const ScatterEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            const CombatPath* wanted = key;
            do
            {
                if (entry->key == wanted)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->pTerminator);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        value = found->value;
    return matched;
}
}   // namespace f4m_1411e01b0

// @f4 0x1411e0330
namespace f4m_1411e0330 {
struct MapEntry_1411e0330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;                    
};

struct HashMap_1411e0330
{
    uint32_t unk00;
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1411e0330* buckets;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1411e1190(void* entry);
void FUN_141b0f450(uint64_t* global, int* flag);
struct OwnedObject;
void FUN_141b0f2e0(uint64_t* global, OwnedObject* block, int mode);

void FUN_1411e0330(HashMap_1411e0330* map, void (*callback)(MapEntry_1411e0330*, MapEntry_1411e0330*), bool freeBuckets)
{
    MapEntry_1411e0330* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            MapEntry_1411e0330* sub = (MapEntry_1411e0330*)((uint8_t*)entry + 8);
            do {
                --remaining;
                if (sub->unk18 != 0) {
                    callback(entry, sub);
                    sub->unk18 = 0;
                    FUN_1411e1190(sub);
                }
                entry = (MapEntry_1411e0330*)((uint8_t*)entry + 0x28);
                sub = (MapEntry_1411e0330*)((uint8_t*)sub + 0x28);
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1411e0330

// @f4 0x1411e0410
namespace f4m_1411e0410 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b190(void* apThis);

void FUN_1411e0410(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b190(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1411e0410

// @f4 0x1411e0650
namespace f4m_1411e0650 {
// src: reasoned name

void FUN_142503a00(void*, void*);

bool FUN_1411e0650(char* rcx, char* rdx)
{
    FUN_142503a00(rdx, rcx);
    return 1;
}
}   // namespace f4m_1411e0650

// @f4 0x1411e0670
namespace f4m_1411e0670 {
struct Ref0 { volatile long refCount; };
struct Ref8 { void* vt; volatile long refCount; };
struct Ptr0 {
    Ref0* ptr;
    __forceinline Ptr0(const Ptr0& o) {
        ptr = o.ptr;
        if (o.ptr) { _InterlockedIncrement(&o.ptr->refCount); }
    }
};
struct Ptr8 {
    Ref8* ptr;
    __forceinline Ptr8(const Ptr8& o) {
        ptr = o.ptr;
        if (o.ptr) { _InterlockedIncrement(&o.ptr->refCount); }
    }
};
struct ScatterVal {
    Ptr0 p0;
    Ptr8 p1;
    Ptr0 p2;
    __forceinline ScatterVal(const ScatterVal& o) : p0(o.p0), p1(o.p1), p2(o.p2) {}
};
typedef uint64_t ScatterKey;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_1411e1b10(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall FUN_1411e1810(ScatterEntry* dst, ScatterEntry* next, const ScatterKey& key, const ScatterVal& val);
ScatterVal* __fastcall FUN_1411e12c0(ScatterVal* dst, const ScatterVal& src);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x1411e0670
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    FUN_1411e12c0(&cur->val, val);
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_1411e1b10(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FUN_1411e1810(spare, slot->next, key, val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        FUN_1411e1810(slot, sentinel, key, val);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1411e0670

// @f4 0x1411e0810
namespace f4m_1411e0810 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1411e1f30(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1411e0670(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1411e0810(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1411e0670(table, table->entries, keyHash, key, value, extra)) {
        FUN_1411e1f30(table);
    }
}
}   // namespace f4m_1411e0810

// @f4 0x1411e08a0
namespace f4m_1411e08a0 {
// src: reasoned name

void FUN_142503970(void*, void*);

bool FUN_1411e08a0(char* rcx, char* rdx)
{
    FUN_142503970(rdx, rcx);
    return 1;
}
}   // namespace f4m_1411e08a0

// @f4 0x1411e08c0
namespace f4m_1411e08c0 {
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

extern char DAT_142d79c10;
extern char DAT_142d79c50;
extern unsigned int DAT_145a5cad0;
extern unsigned int DAT_145a5cad4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1411e08c0(Registrant* object)
{
    if ((DAT_145a5cad4 & 1) == 0) {
        DAT_145a5cad4 |= 1;
        DAT_145a5cad0 = FUN_14108a550("CombatAnimatedPath");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5cad0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d79c10;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d79c50;
    return object;
}
}   // namespace f4m_1411e08c0

// @f4 0x1411e09b0
namespace f4m_1411e09b0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAnimatedPath;
class CombatObjectBase;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase > {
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
class AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411e09b0

// @f4 0x1411e0a00
namespace f4m_1411e0a00 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAnimatedPath;
class CombatObjectBase;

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
AutoRegisterFactory<BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411e0a00

// @f4 0x1411e0d80
namespace f4m_1411e0d80 {
struct Object;

struct Object
{
	char pad00[0x30];
	float f30;
};

void FUN_142488de0();

Object* FUN_1411e0d80(Object* apThis, void*, float afArg2)
{
	FUN_142488de0();
	apThis->f30 = afArg2;
	return apThis;
}
}   // namespace f4m_1411e0d80

// @f4 0x1411e0db0
namespace f4m_1411e0db0 {
struct Object;

struct Object
{
	char pad00[0x30];
	float f30;
	char pad34[0x4];
	float f38;
};

void FUN_142488de0();

Object* FUN_1411e0db0(Object* apThis, void*, float afArg2, float afArg3)
{
	FUN_142488de0();
	apThis->f30 = afArg2;
	apThis->f38 = afArg3;
	return apThis;
}
}   // namespace f4m_1411e0db0

// @f4 0x1411e0ee0
namespace f4m_1411e0ee0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct EntryData {
    uint8_t unk00[0x18];
    void* object;
};

struct Entry {
    uint64_t key;
    EntryData data;
};

void FUN_1411e1e70(Entry* entry, EntryData* data);
void FUN_1411e1190(EntryData* data);

struct EntryTable {
    void FUN_1411e0ee0();

    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

// Releases every entry and frees the table.
void EntryTable::FUN_1411e0ee0() {
    Entry* entry = entries;
    if (entry) {
        for (uint32_t remaining = count; remaining; ++entry) {
            --remaining;
            if (entry->data.object) {
                FUN_1411e1e70(entry, &entry->data);
                entry->data.object = 0;
                FUN_1411e1190(&entry->data);
            }
        }
        void* memory = entries;
        GetMemoryManager()->Deallocate(memory, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        capacity = 0;
    } else {
        count = 0;
        unk08 = 0;
        capacity = 0;
    }
}
}   // namespace f4m_1411e0ee0
