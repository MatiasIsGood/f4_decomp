// src/f4staging/f4blk_140ff0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x140ffe010
namespace f4m_140ffe010 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ffe010(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffe010

// @f4 0x140ffe0a0
namespace f4m_140ffe0a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ffe0a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ffe0a0

// @f4 0x140ffe0c0
namespace f4m_140ffe0c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140ffe0c0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ffe0c0

// @f4 0x140ffe110
namespace f4m_140ffe110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ffe110(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ffe110

// @f4 0x140ffe160
namespace f4m_140ffe160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ffe160(ManagedObject* const& object)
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
}   // namespace f4m_140ffe160

// @f4 0x140ffe1d0
namespace f4m_140ffe1d0 {
void FUN_140c2fee0(void* apThis, void* apA, void* apB);

int FUN_140ffe1d0(char** apThis, void* apA)
{
	FUN_140c2fee0(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace f4m_140ffe1d0

// @f4 0x140ffe290
namespace f4m_140ffe290 {
void* FUN_140ffe290(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x60);
    return destination;
}
}   // namespace f4m_140ffe290

// @f4 0x140ffe2c0
namespace f4m_140ffe2c0 {
void* FUN_140ffe2c0(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x14);
    return destination;
}
}   // namespace f4m_140ffe2c0

// @f4 0x140ffe300
namespace f4m_140ffe300 {
struct RecursiveLock
{
    uint32_t owner;
    long depth;
};

void FUN_141b109b0(RecursiveLock* lock);
void FUN_141b10c00(RecursiveLock* lock);

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock* target)
    {
        lock = target;
        FUN_141b109b0(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10c00(lock);
    }
};

struct GroupKey;

struct Binding
{
    uint32_t id;
};

struct BindingTable
{
    uint8_t tableData[0x28];
};

struct BindingGroup
{
    void* key;
    BindingTable bindings;
};

struct BindingRegistry
{
    uint8_t registryData[0x40];
    RecursiveLock lock;

    BindingGroup* FUN_140ffea50(const GroupKey& key);
    void FUN_140ffe300(const GroupKey& key, const Binding& binding);
};

void FUN_140c2fee0(BindingTable* table, const uint32_t& id, const Binding& binding);

void BindingRegistry::FUN_140ffe300(const GroupKey& key, const Binding& binding)
{
    LockScope scope;
    scope.Enter(&lock);
    BindingGroup* group = FUN_140ffea50(key);
    FUN_140c2fee0(&group->bindings, binding.id, binding);
    scope.Leave();
}
}   // namespace f4m_140ffe300

// @f4 0x140ffe370
namespace f4m_140ffe370 {
// An element of the trailing array: the second word holds a reference that is
// released by FUN_140c2eac0 before the slot is cleared.
struct Element {
    void* unk00;
    void* ref;
};

// Container whose elements are released before it is reused as a source.
struct Source {
    void* unk00;      // 0x00
    uint32_t unk08;   // 0x08
    uint32_t count;   // 0x0c
    uint32_t field10; // 0x10
    uint32_t field14; // 0x14
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    Element* items;   // 0x28
};

// One-element array view handed to the copy helper.
struct ArrayView {
    void** data;
};

void FUN_140c2eac0(void* a1, void* a2);
void FUN_140ffe670(void* dst, ArrayView* src);

void FUN_140ffe370(Source* self, Source* other)
{
    if (self == other)
        return;

    Element* items = other->items;
    if (items != nullptr) {
        uint32_t remaining = other->count;
        if (remaining != 0) {
            while (remaining--) {
                if (items->ref != nullptr) {
                    FUN_140c2eac0(items, items);
                    items->ref = nullptr;
                }
                items = reinterpret_cast<Element*>(reinterpret_cast<char*>(items) + sizeof(Element));
            }
        }
    } else {
        other->count = 0;
    }

    uint32_t n = other->count;
    other->field10 = n;
    other->field14 = n;

    void* element = other;
    ArrayView view;
    view.data = &element;
    FUN_140ffe670(reinterpret_cast<void*>(reinterpret_cast<char*>(self) + 8), &view);
}
}   // namespace f4m_140ffe370

// @f4 0x140ffe410
namespace f4m_140ffe410 {
void FUN_1409b3be0(void*);
void FUN_140ffe4a0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_140ffe410(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_140ffe4a0;
    return apArg1;
}
}   // namespace f4m_140ffe410

// @f4 0x140ffe440
namespace f4m_140ffe440 {
// The object being set up: the base part, then the handler that acts on it.
// src: reasoned name
struct HandlerObject {
    unsigned char unknown00[0x10];  // 0x00
    void (*handler)(void*, void*);  // 0x10
};

extern "C" HandlerObject* FUN_1409b3be0(HandlerObject* self, void* arg);
extern "C" void FUN_140ffe510(void* self, void* arg);

// Builds the object on the caller's storage, installing the handler.
// src: reasoned name
HandlerObject* MakeHandlerObject(HandlerObject* self, void* arg)
{
    FUN_1409b3be0(self, arg);
    self->handler = &FUN_140ffe510;
    return self;
}
}   // namespace f4m_140ffe440

// @f4 0x140ffe470
namespace f4m_140ffe470 {
void FUN_1409b3be0(void*);
void FUN_140ffe590(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_140ffe470(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_140ffe590;
    return apArg1;
}
}   // namespace f4m_140ffe470

// @f4 0x140ffe4a0
namespace f4m_140ffe4a0 {
// src: PC_PDB_2019 0x140ffe4a0

class CombatActorKilledEvent
{
public:
    Actor& rActor;
    Actor* pAttacker;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1;
}

class CombatPtr
{
protected:
    void* GetObjectA() const;
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;
private:
    const void* pPointer;
    unsigned int uiOffset;
};

struct HoldAreaEntry
{
    int32_t iHoldArea;
    uint8_t unk04[0xb4];
};

class CombatAreaHoldPosition
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Unk28();
    virtual void Unk30();
    virtual bool CheckLocation(const NiPoint3& arPoint, float afRadius) const;

    void ProcessEvent(CombatActorKilledEvent const& arEvent);

protected:
    void InvalidateActiveArea();
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;

private:
    uint8_t unk08[0x24];
    uint8_t bAreaEnabled;
    uint8_t unk2d[0xbb];
    HoldAreaEntry* pAreas;
    uint8_t unkF0[0x18];
    int32_t iActiveArea;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*F)(A)>
        static void EvaluateFunction(CombatPtr const& arObjectPtr, A aArgument1);
    };

    template <>
    template <>
    void CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const&>
        ::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const& arObjectPtr, CombatActorKilledEvent const& aArgument1)
    {
        CombatAreaHoldPosition* pObject = (CombatAreaHoldPosition*)arObjectPtr.GetObjectA();
        if (!pObject->bAreaEnabled)
            return;
        if (pObject->iActiveArea < 0)
            return;
        if (pObject->pAreas[(uint32_t)pObject->iActiveArea].iHoldArea != 2)
            return;
        const NiPoint3& point = aArgument1.rActor.data.Location;
        if (pObject->CheckLocation(point, 0.0f))
            pObject->InvalidateActiveArea();
    }
}
}   // namespace f4m_140ffe4a0

// @f4 0x140ffe510
namespace f4m_140ffe510 {
extern "C" unsigned char DAT_145ad7328[];

// src: PDB 1.10.155
struct HoldAreaEntry_140ffe510
{
    unsigned int areaType;               // +0x00
    unsigned char pad[0xac];             // +0x04
    unsigned __int64 invalidatedHandle;  // +0xb0
};

// src: PDB 1.10.155  CombatAreaHoldPosition
struct CombatAreaHoldPosition_140ffe510
{
    unsigned char pad0[0x2c];
    bool bEnabled;                        // +0x2c
    unsigned char pad1[0xe8 - 0x2d];
    HoldAreaEntry_140ffe510* holdAreas;   // +0xe8
    unsigned char pad2[0x108 - 0xf0];
    int activeAreaIndex;                  // +0x108
};

struct CombatGroup_140ffe510
{
    unsigned char pad[0x78];
    void* blackboard;    // +0x78
};

// src: PDB 1.10.155  CombatGroupMergedEvent
struct CombatGroupMergedEvent_140ffe510
{
    CombatGroup_140ffe510* newGroup;      // +0x00  (CombatGroup& rNewGroup)
    CombatGroup_140ffe510* mergingGroup;  // +0x08
};

extern "C" {
void* FUN_1409b3c20(void* combatPtr);  // CombatPtr::GetObjectA
bool FUN_140ffed10(void* blackboard, const unsigned char* key, const void* handle);
void FUN_140ffd7b0(void* object, int index);  // CombatAreaHoldPosition::SetActiveArea
}

// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void,
// CombatGroupMergedEvent const&>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>
// src: PC_PDB_2019 0x140ffe510
void FUN_140ffe510(void* arObjectPtr, CombatGroupMergedEvent_140ffe510* aArgument1)
{
    CombatAreaHoldPosition_140ffe510* objectA =
        (CombatAreaHoldPosition_140ffe510*)FUN_1409b3c20(arObjectPtr);
    if (objectA->bEnabled)
    {
        int activeIndex = objectA->activeAreaIndex;
        if (activeIndex >= 0)
        {
            unsigned __int64 slot = (unsigned int)activeIndex;
            HoldAreaEntry_140ffe510* entries = objectA->holdAreas;
            if (entries[slot].areaType == 2)
            {
                void* blackboard = aArgument1->newGroup->blackboard;
                if (FUN_140ffed10(blackboard, DAT_145ad7328,
                                  &entries[slot].invalidatedHandle))
                {
                    FUN_140ffd7b0(objectA, objectA->activeAreaIndex - 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ffe510

// @f4 0x140ffe590
namespace f4m_140ffe590 {
struct Entry_140ffe590 {
    int kind;
    char pad[0xac];
    int id;
    int pad2;
};

struct Info_140ffe590 {
    int pad[2];
    int id;
    int kind;
};

struct Arr_140ffe590 {
    Entry_140ffe590* data;
    uint32_t cap;
    uint32_t size;
};

struct State_140ffe590 {
    char pad0[0x2c];
    char active;
    char pad1[0xbb];
    Arr_140ffe590 entries;
    char pad2[0xc];
    float threshold;
    int index;
};

extern const float DAT_142c4b1f4;
State_140ffe590* FUN_1409b3c20(void* self) throw();
void FUN_140ffd7b0(State_140ffe590* state, int index) throw();

void FUN_140ffe590(void* self, Info_140ffe590* info) {
    State_140ffe590* s = FUN_1409b3c20(self);
    if (s->active) {
        int idx = s->index;
        if (idx >= 0) {
            Entry_140ffe590* data = s->entries.data;
            uint32_t i = idx;
            if (data[i].kind == info->kind && data[i].id == info->id) {
                if (data[i].kind != 1 || !(DAT_142c4b1f4 >= s->threshold))
                    FUN_140ffd7b0(s, idx - 1);
            }
        }
    }
}
}   // namespace f4m_140ffe590

// @f4 0x140ffe610
namespace f4m_140ffe610 {
void FUN_140ffe670(void* self, void** value);

void FUN_140ffe610(void* self, void* value)
{
    void* saved = value;
    FUN_140ffe670((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140ffe610

// @f4 0x140ffe630
namespace f4m_140ffe630 {
void FUN_140ffe780(void* self, void** value);

void FUN_140ffe630(void* self, void* value)
{
    void* saved = value;
    FUN_140ffe780((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140ffe630

// @f4 0x140ffe650
namespace f4m_140ffe650 {
void FUN_140ffe890(void* self, void** value);

void FUN_140ffe650(void* self, void* value)
{
    void* saved = value;
    FUN_140ffe890((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140ffe650

// @f4 0x140ffe670
namespace f4m_140ffe670 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_140c2af90(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_140c2f2e0(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_140ffe670(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_140c2af90(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_140c2f2e0(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140ffe670

// @f4 0x140ffe780
namespace f4m_140ffe780 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_140c2af90(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_140c2f2e0(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_140ffe780(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_140c2af90(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_140c2f2e0(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140ffe780

// @f4 0x140ffe990
namespace f4m_140ffe990 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern "C" void FUN_141b10930(void* lock);
extern "C" void FUN_141b10830(uint32_t* out, uint64_t key, int seed);
extern "C" void FUN_141b10bf0(void* lock);

struct LockGuard {
    void* lock;
    LockGuard(void* l) : lock(l) { FUN_141b10930(lock); }
    ~LockGuard() { if (lock) FUN_141b10bf0(lock); }
};

class HashTable {
public:
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
    uint32_t capacity;
    uint64_t unk10;
    Entry* sentinel;
    uint64_t unk20;
    Entry* table;

    bool Find(uint64_t key, Entry** out) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry* tbl = table;
        Entry* found = 0;
        if (tbl) {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok) {
            *out = found;
        }
        return ok;
    }
};

class Owner {
public:
    uint64_t FUN_140ffe990(uint64_t key);

    HashTable table;
    uint64_t base;
    uint64_t unk38;
    uint64_t lock;
};

uint64_t Owner::FUN_140ffe990(uint64_t key)
{
    LockGuard guard((uint8_t*)this + 0x40);
    uint64_t result = 0;
    Entry* found = 0;
    if (table.Find(key, &found)) {
        uint32_t val = found->value;
        if (!(val & 0xf0000000)) {
            result = base + val;
        }
    }
    return result;
}
}   // namespace f4m_140ffe990

// @f4 0x140ffea50
namespace f4m_140ffea50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RefHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x140ffea50
template <>
RefHandleSet& CombatBlackboard::GetData<RefHandleSet>(const CombatBlackboardKey<RefHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    RefHandleSet& rdata = *(RefHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace f4m_140ffea50

// @f4 0x140ffed10
namespace f4m_140ffed10 {
// The holder owns a lock at +0x40 and a table of entries searched by key.
// src: reasoned from the lock and lookup helpers the holder calls.
struct EntryHolder {
    char pad00[0x40];
    BSSpinLock lock;  // +0x40
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void* FUN_140ffe990(EntryHolder* holder, const void* key);
bool FUN_140c2e650(const void* entry, const void* key);
}

// Keeps the holder's lock held until the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* value) : lock(value) { FUN_141b10930(lock); }
    ~SpinLockGuard() {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

bool FUN_140ffed10(EntryHolder* holder, const void* key, const void* value)
{
    SpinLockGuard guard(&holder->lock);
    const void* entry = FUN_140ffe990(holder, key);
    bool result;
    if (entry && FUN_140c2e650(entry, value))
        result = true;
    else
        result = false;
    return result;
}
}   // namespace f4m_140ffed10

// @f4 0x140ffeeb0
namespace f4m_140ffeeb0 {
extern int DAT_1438cce04;
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cb328[];

extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);
int FUN_140d06dc0(void*);
void* FUN_140d06bc0(void*, void*);
void* FUN_140152c90(int);
void FUN_141b107a0(void*, int, int);
void FUN_140c2f2e0(void*);

struct TESObjectREFRHandle
{
    uint32_t m_handle;

    TESObjectREFRHandle() { m_handle = DAT_1438cce04; }
    TESObjectREFRHandle(const TESObjectREFRHandle& other) : m_handle(other.m_handle) {}
    TESObjectREFRHandle& operator=(const TESObjectREFRHandle& other) { m_handle = other.m_handle; return *this; }
    bool operator==(const TESObjectREFRHandle& other) const { return m_handle == other.m_handle; }
};

TESObjectREFRHandle FUN_14000a8a0(TESObjectREFR*);

static TESObjectREFRHandle GetHandle(TESObjectREFR* apPointer)
{
    if (!apPointer || (apPointer->m_uiRefCount & 0x3ff) != 0)
        return FUN_14000a8a0(apPointer);
    return TESObjectREFRHandle();
}

struct HandleSetEntry
{
    TESObjectREFRHandle key;
    HandleSetEntry* next;
};

struct HandleSetTable
{
    static uint32_t CalcHash(const TESObjectREFRHandle& arKey)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, arKey.m_handle, 0);
        return hash;
    }

    HandleSetEntry* GetFreeEntry(HandleSetEntry* apEntries)
    {
        HandleSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                HandleSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    __forceinline void Insert(TESObjectREFRHandle aKey)
    {
        const uint32_t hash = CalcHash(aKey);
        for (;;) {
            HandleSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                HandleSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    HandleSetEntry* sentinel = m_sentinel;
                    entry->key = aKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                HandleSetEntry* iter = entry;
                do {
                    if (iter->key == aKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                HandleSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    HandleSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        HandleSetEntry* next = entry->next;
                        free->key = aKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        HandleSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(HandleSetEntry), entry, sizeof(HandleSetEntry));
                        prev->next = free;
                        HandleSetEntry* sentinel = m_sentinel;
                        entry->key = aKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            FUN_140c2f2e0(this);
        }
    }

    uint32_t m_pad00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIndex;
    HandleSetEntry* m_sentinel;
    uint64_t m_pad18;
    HandleSetEntry* m_entries;
};

struct HandleSet
{
    uint64_t m_pad00;
    HandleSetTable m_table;
};

void FUN_140ffeeb0(void* apLoadGameBuffer, HandleSet& arObject)
{
    const uint32_t uiCount = FUN_140d06dc0(apLoadGameBuffer);
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t uiFormID = 0;
        FUN_140d06bc0(apLoadGameBuffer, &uiFormID);
        TESObjectREFR* refr = (TESObjectREFR*)__RTDynamicCast(FUN_140152c90(uiFormID), 0, DAT_1436cb140, DAT_1436cb328, 0);
        TESObjectREFRHandle handle = GetHandle(refr);
        arObject.m_table.Insert(handle);
    }
}
}   // namespace f4m_140ffeeb0
