// src/f4staging/f4blk_140880000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14088b000
namespace f4m_14088b000 {
extern void* DAT_142d0cf98[];
void FUN_1410cb900(void* apThis);

void** FUN_14088b000(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d0cf98;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_14088b000

// @f4 0x14088b040
namespace f4m_14088b040 {
extern char DAT_142d0cf38;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b040(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0cf38;
    return object;
}
}   // namespace f4m_14088b040

// @f4 0x14088b070
namespace f4m_14088b070 {
extern char DAT_142d0d118;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b070(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d118;
    return object;
}
}   // namespace f4m_14088b070

// @f4 0x14088b0a0
namespace f4m_14088b0a0 {
extern char DAT_142d0d058;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b0a0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d058;
    return object;
}
}   // namespace f4m_14088b0a0

// @f4 0x14088b0d0
namespace f4m_14088b0d0 {
extern char DAT_142d0d1d8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b0d0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d1d8;
    return object;
}
}   // namespace f4m_14088b0d0

// @f4 0x14088b100
namespace f4m_14088b100 {
extern char DAT_142d0d0b8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b100(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d0b8;
    return object;
}
}   // namespace f4m_14088b100

// @f4 0x14088b130
namespace f4m_14088b130 {
extern char DAT_142d0cff8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b130(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0cff8;
    return object;
}
}   // namespace f4m_14088b130

// @f4 0x14088b160
namespace f4m_14088b160 {
// Behavior tree node wrapping the grenade-throw-at-group behavior.  src: RTTI
struct CombatGrenadeThrowAtGroupNode {
    const void* const* vtable;
};

// Vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorGrenadeThrowAtGroup>.
extern const void* const DAT_142d0d178[];

void FUN_1410cb900(CombatGrenadeThrowAtGroupNode* node);

// Constructs the grenade-throw-at-group behavior node on top of its base.  src: RTTI
CombatGrenadeThrowAtGroupNode* FUN_14088b160(CombatGrenadeThrowAtGroupNode* node)
{
    FUN_1410cb900(node);
    node->vtable = DAT_142d0d178;
    return node;
}
}   // namespace f4m_14088b160

// @f4 0x14088b190
namespace f4m_14088b190 {
extern void* DAT_142d0ce28[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void FUN_141001360(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* FUN_14088d9d0();  // the registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* FUN_14088b190(CombatBlackboardKeyView_AITimeStamp* key)
{
    FUN_141001360(key);
    key->vtable = DAT_142d0ce28;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), key);
    DAT_146a8c9c0 = saved;
    return key;
}
}   // namespace f4m_14088b190

// @f4 0x14088b200
namespace f4m_14088b200 {
extern char DAT_142d0cdd8;

struct VtableObject {
    void* vtable;
};

void FUN_141001360(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14088b200(VtableObject* object)
{
    FUN_141001360(object);
    object->vtable = &DAT_142d0cdd8;
    return object;
}
}   // namespace f4m_14088b200

// @f4 0x14088b230
namespace f4m_14088b230 {
struct IndexedRange
{
    const int32_t* firstIndex;
    int32_t length;
};

struct RangeView
{
    IndexedRange range;
    const void* owner;
};

IndexedRange* FUN_1409b3c00(IndexedRange* range, const int32_t* firstIndex, int32_t endIndex);

RangeView* FUN_14088b230(RangeView* view, const int32_t* firstIndex, int32_t endIndex,
                         const void* owner)
{
    FUN_1409b3c00(&view->range, firstIndex, endIndex);
    view->owner = owner;
    return view;
}
}   // namespace f4m_14088b230

// @f4 0x14088b260
namespace f4m_14088b260 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x30 is described by a layout.
struct LayoutData30 {
    char unk00[0x30];
    char block[1];  // 30
};

DataLayout* FUN_14088d920();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData30* FUN_14088b260(LayoutData30* object)
{
    DataLayout* layout = FUN_14088d920();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14088b260

// @f4 0x14088b2e0
namespace f4m_14088b2e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14088b2e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14088b2e0

// @f4 0x14088b310
namespace f4m_14088b310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGrenade {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGrenade (src: RTTI)
extern const void* const DAT_142d0ce90[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Grenade": constructor of CombatBehaviorTreeGrenade
CombatBehaviorTreeGrenade* ConstructCombatBehaviorTreeGrenade(CombatBehaviorTreeGrenade* tree)
{
    FUN_1410c9500(tree, "Grenade");
    tree->vtable = DAT_142d0ce90;
    return tree;
}
}   // namespace f4m_14088b310

// @f4 0x14088b390
namespace f4m_14088b390 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;  // 08
};

class Actor : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    T* pObject;  // 00
};

// A two-member value type, as the array stores it.
// src: PC_PDB_2019 0x14088b390
template <class First, class Second>
struct BSTTuple
{
    First first;    // 00
    Second second;  // sizeof(First)
};

// The scrap heap block a BSTArray's elements come from.  src: RTTI
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;   // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// The base's out-of-line destructor (not declared in BSTArray.h yet).
void FUN_141b10fc0(BSTArrayBase* apArray);

// The engine's dynamic array.
// src: PC_PDB_2019 0x14088b390 (Game/AI/Combat/CombatBehaviorRangedGrenade.cpp)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(Allocator::data);
        if (pItems) {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].first.~NiPointer<Actor>();
            }
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(static_cast<BSTArrayBase*>(this));
    }
};

template class BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator>;
}   // namespace f4m_14088b390

// @f4 0x14088b4b0
namespace f4m_14088b4b0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14088d820(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14088b4b0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14088d820(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14088b4b0

// @f4 0x14088b570
namespace f4m_14088b570 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14088d830(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14088b570(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14088d830(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14088b570

// @f4 0x14088b700
namespace f4m_14088b700 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14088d920(void* object);

void FUN_14088b700(void* object) {
    PointerArray* children = FUN_14088d920(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b700

// @f4 0x14088b760
namespace f4m_14088b760 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c970;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_14088b760(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c970, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_14088b760

// @f4 0x14088b7c0
namespace f4m_14088b7c0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14088d920(void* object);

void FUN_14088b7c0(void* object) {
    PointerArray* children = FUN_14088d920(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14088b7c0

// @f4 0x14088b8e0
namespace f4m_14088b8e0 {
struct FieldDescriptor;
struct FieldDispatch
{
    void* metadataMethods[4];
    void (*visit)(FieldDescriptor* descriptor, void* field);
};

struct FieldDescriptor
{
    FieldDispatch* dispatch;
    const char* name;
    uint32_t offset;
};

struct FieldArray
{
    FieldDescriptor** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct FieldOwner
{
    void FUN_14088b8e0();
};

FieldArray* FUN_14088d920(FieldOwner* owner);

void FieldOwner::FUN_14088b8e0()
{
    FieldArray* fields = FUN_14088d920(this);
    if (fields->count)
    {
        for (uint32_t index = 0; index < fields->count; ++index)
        {
            FieldDescriptor* descriptor = fields->entries[index];
            descriptor->dispatch->visit(descriptor, reinterpret_cast<unsigned char*>(this) + descriptor->offset);
        }
    }
}
}   // namespace f4m_14088b8e0

// @f4 0x14088b940
namespace f4m_14088b940 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_14088b940(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_14088b940

// @f4 0x14088b9a0
namespace f4m_14088b9a0 {
extern unsigned DAT_145a5c970;
extern unsigned DAT_1467347b4;

struct CombatBehaviorThread;
struct CombatController;

struct CombatProjectileAimController
{
    virtual void unk00();
    virtual void DeleteThis() = 0;
    long m_uiRefCount; // +8  // src: PDB 1.10.155
};

struct WeaponInstanceData
{
    virtual void Release(int flags) = 0;
    long BSIntrusiveRefCounted; // +8  // src: PDB 1.10.155
};

struct CombatPtr
{
    void* ptr;
    void* extension;
};

struct CombatBehaviorThread
{
    char pad[0x158];
    CombatController* pController; // +0x158  // src: PDB 1.10.155
};

struct CombatController
{
    char pad[0x68];
    void* pCombatController; // +0x68  // src: PDB 1.10.155
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

CombatPtr* FUN_1409b3c00(CombatPtr* out, CombatBehaviorThread* thread, void* context);
void FUN_14087ecd0(void* controller, unsigned int eventId, const CombatPtr* combatPtr);

struct CombatBlackboardMember
{
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void apply(void* target) = 0;
    unsigned long long pad; // +8
    unsigned int field10; // +0x10
};

struct SingletonArray
{
    CombatBlackboardMember** pBuffer; // +0
    char pad[8];
    int iSize; // +0x10
};

SingletonArray* FUN_14088d920();

class CombatBehaviorContextGrenade
{
public:
    ~CombatBehaviorContextGrenade(); // src: PC_PDB_2019 0x14088b9a0
private:
    char gap0; // +0  // src: PDB 1.10.155
    char pad1[7];
    CombatProjectileAimController* spAimController; // +8  // src: PDB 1.10.155
    struct WeaponInstance
    {
        void* pObject;
        WeaponInstanceData* spInstanceData; // +8
    };
    WeaponInstance Weapon; // +0x10  // src: PDB 1.10.155
};

CombatBehaviorContextGrenade::~CombatBehaviorContextGrenade()
{
    WeaponInstanceData* instanceData = Weapon.spInstanceData;
    if (instanceData != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&instanceData->BSIntrusiveRefCounted);
        if (newRefCount == 0)
            instanceData->Release(1);
    }

    CombatProjectileAimController* aimController = spAimController;
    if (aimController != nullptr)
    {
        unsigned int newRefCount = _InterlockedDecrement(&aimController->m_uiRefCount);
        if (newRefCount == 0)
            aimController->DeleteThis();
    }

    uintptr_t contextAddress = reinterpret_cast<uintptr_t>(this) + 1;
    unsigned int zero = 0;
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    CombatBehaviorContextGrenade* context;
    if (contextAddress != 0)
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(contextAddress - 1);
    else
        context = reinterpret_cast<CombatBehaviorContextGrenade*>(zero);

    void* combatController = thread->pController->pCombatController;
    CombatPtr combatPtr;
    CombatPtr* result = FUN_1409b3c00(&combatPtr, thread, context);
    FUN_14087ecd0(combatController, DAT_145a5c970, result);

    SingletonArray* array = FUN_14088d920();
    bool hasMembers = array->iSize != 0;
    if (hasMembers)
    {
        for (unsigned int memberIndex = 0; memberIndex < (unsigned int)array->iSize; ++memberIndex)
        {
            CombatBlackboardMember* member = array->pBuffer[memberIndex];
            char* target = &this->gap0 + member->field10;
            member->apply(target);
        }
    }
}
}   // namespace f4m_14088b9a0

// @f4 0x14088ba90
namespace f4m_14088ba90 {
// src: reasoned name. The part at +0x38, handled first.
class Part38 {
public:
    void FUN_14088b4b0();
};

// src: reasoned name. The part at +8, handled second.
class Part08 {
public:
    void FUN_14088b570();
};

// src: reasoned name. An object with two embedded parts.
class TwoPartOwner {
public:
    void FUN_14088ba90();

    void* unk00;    // 00
    Part08 second;  // 08
    char unk09[0x38 - 9];
    Part38 first;  // 38
};

// Handles the part at +0x38, then the part at +8.
void TwoPartOwner::FUN_14088ba90()
{
    first.FUN_14088b4b0();
    second.FUN_14088b570();
}
}   // namespace f4m_14088ba90

// @f4 0x14088bab0
namespace f4m_14088bab0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_14088bab0(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_14088bab0

// @f4 0x14088bbd0
namespace f4m_14088bbd0 {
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

void* FUN_14088bbd0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14088bbd0

// @f4 0x14088bc20
namespace f4m_14088bc20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14088bc20(void* apArg1, int apArg2)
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
}   // namespace f4m_14088bc20

// @f4 0x14088bc80
namespace f4m_14088bc80 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

typedef void (*FUN_VTABLE_DTOR_140108ae0)(void*);

struct RefCounted_140108ae0 {
    void** vtable;
    volatile long refCount;
};

struct FUN_140108ae0_Struct {
    RefCounted_140108ae0* ptr;
};

extern "C" FUN_140108ae0_Struct* FUN_14088bc80(FUN_140108ae0_Struct* self, int flags)
{
    RefCounted_140108ae0* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted_140108ae0* base = reinterpret_cast<RefCounted_140108ae0*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR_140108ae0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_140108ae0>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14088bc80

// @f4 0x14088bd00
namespace f4m_14088bd00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bd00(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bd00

// @f4 0x14088bd60
namespace f4m_14088bd60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bd60(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bd60

// @f4 0x14088bdc0
namespace f4m_14088bdc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bdc0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bdc0

// @f4 0x14088be20
namespace f4m_14088be20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088be20(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088be20

// @f4 0x14088be80
namespace f4m_14088be80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088be80(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088be80

// @f4 0x14088bee0
namespace f4m_14088bee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bee0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bee0

// @f4 0x14088bf40
namespace f4m_14088bf40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bf40(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bf40

// @f4 0x14088bfa0
namespace f4m_14088bfa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14088bfa0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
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
}   // namespace f4m_14088bfa0
