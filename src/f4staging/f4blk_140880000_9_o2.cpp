// src/f4staging/f4blk_140880000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x140889010
namespace f4m_140889010 {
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
bool FUN_140889010(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140889010

// @f4 0x140889090
namespace f4m_140889090 {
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
bool FUN_140889090(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140889090

// @f4 0x140889120
namespace f4m_140889120 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140889120(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140889120

// @f4 0x140889140
namespace f4m_140889140 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140889140(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140889140

// @f4 0x140889190
namespace f4m_140889190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140889190(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140889190

// @f4 0x1408891e0
namespace f4m_1408891e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408891e0(ManagedObject* const& object)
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
}   // namespace f4m_1408891e0

// @f4 0x140889300
namespace f4m_140889300 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = DAT_146a8c8f0->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889300
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace f4m_140889300

// @f4 0x140889360
namespace f4m_140889360 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = DAT_146a8c8f0->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x140889360
template <>
template <>
EquipItemFunc::operator const CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace f4m_140889360

// @f4 0x1408893d0
namespace f4m_1408893d0 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_1408893d0(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_1408893d0

// @f4 0x140889440
namespace f4m_140889440 {
void* FUN_1410c97a0(void* context); // the callback argument

// src: reasoned (a bound callback)
struct Callback_140889440
{
    void* FUN_140889440();

    void* (*function)(void* argument); // 0x00
    uint8_t context[8];                // 0x08
};

// Calls the callback with the argument its context gives.
void* Callback_140889440::FUN_140889440()
{
    return function(FUN_1410c97a0(context));
}
}   // namespace f4m_140889440

// @f4 0x140889460
namespace f4m_140889460 {
// addr: 0x1408893d0
// src: reasoned; PC_PDB_2019 0x1408893d0 (CombatBehaviorExpression conversion to bool)

struct ValueEntry1408893d0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408893d0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408893d0* heapEntries;
        ValueEntry1408893d0 localEntries[1];
    };

    ValueEntry1408893d0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408893d0
{
    ValueArray1408893d0* values;
    uint32_t index;
};

struct ThreadContext1408893d0
{
    char pad000[0x128];
    ValueHandle1408893d0 handle;
};

extern __declspec(thread) ThreadContext1408893d0* DAT_146a8c8f0;

inline void* GetValuePointer1408893d0(ValueArray1408893d0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408893d0
{
    uint64_t unk00;
};

struct ContextBaseB1408893d0
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA1408893d0, ContextBaseB1408893d0
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc1408893d0)() const;

struct Expression1408893d0
{
    bool (*func)(float);
    MemberFunc1408893d0 member;
};

bool FUN_140889460(const Expression1408893d0* expr)
{
    return expr->func((((CombatBehaviorContextGrenade*)GetValuePointer1408893d0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*expr->member)());
}
}   // namespace f4m_140889460

// @f4 0x1408894d0
namespace f4m_1408894d0 {
// An object holding a callback pointer first and a sub-object at 0x08.
struct CallbackObject
{
    void (*callback)(void* value);  // 00
    int unk08;                      // 08
    int unk0C;
};

void* FUN_1410c97a0(void* slot);

// Hands the sub-object's value to the object's callback.
void FUN_1408894d0(CallbackObject* self)
{
    self->callback(FUN_1410c97a0(&self->unk08));
}
}   // namespace f4m_1408894d0

// @f4 0x1408894f0
namespace f4m_1408894f0 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int FUN_1408894f0(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm28, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->u8 = auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1408894f0

// @f4 0x140889560
namespace f4m_140889560 {
class Actor;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template <class T>
class NiPointer {
public:
    T* object;
};

template <class A, class B>
struct BSTTuple {
public:
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

private:
    template <class A, class B>
    void ConstructItems(uint32_t index, uint32_t count, A a, B b);

public:
};

typedef BSTArray<BSTTuple<NiPointer<Actor>, NiPoint3>, BSScrapArrayAllocator> ActorPointArray;

template <class T, class Allocator>
template <class A, class B>
uint32_t BSTArray<T, Allocator>::Add(A actor, B point)  // src: PC_PDB_2019 0x140889560
{
    uint32_t index;
    {
        uint32_t cap = capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        index = AddUninitialized(functor, cap, sizeof(T));
    }
    if (index != 0xFFFFFFFF) {
        ConstructItems<A, B>(index, 1, actor, point);
    }
    return index;
}

template uint32_t ActorPointArray::Add<Actor*, NiPoint3>(Actor*, NiPoint3);
}   // namespace f4m_140889560

// @f4 0x1408897d0
namespace f4m_1408897d0 {
extern "C" void* FUN_14088d920(void* self);
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14088b260(void* object);
extern "C" void FUN_14088ade0(void* object);
extern "C" void FUN_1402f7b50(void* slot, void* first, void* second);

// The pool descriptor returned by FUN_14088d920.  src: reasoned name
struct PoolDescriptor
{
    uint8_t* m_pData;       // 0x00
    uint8_t m_auGap08[8];   // 0x08
    uint32_t m_uCount;      // 0x10
    uint32_t m_uPad14;      // 0x14
    uint32_t m_uItemSize;   // 0x18
};

// The bump allocator the object is carved from.  src: reasoned name
struct BumpAllocator
{
    uint8_t* m_pBase;       // 0x00
    uint32_t m_uCapacity;   // 0x08
    uint32_t m_uOffset;     // 0x0c
};

// The handle returned to the caller.  src: reasoned name
struct AllocationHandle
{
    BumpAllocator* m_pAllocator;  // 0x00
    uint32_t m_uOffset;           // 0x08
};

// src: reasoned name — carves a new entry out of the allocator.
AllocationHandle* FUN_1408897d0(BumpAllocator* self, AllocationHandle* result)
{
    PoolDescriptor* pool = (PoolDescriptor*)FUN_14088d920(self);

    uint32_t size = (pool->m_uItemSize + 3) & ~3u;
    size = (size + 0x30) & ~3u;
    size += self->m_uOffset;

    FUN_14086c050(self, size);

    uint32_t previous = self->m_uOffset;
    self->m_uOffset = size;
    result->m_pAllocator = self;
    result->m_uOffset = previous;

    uint8_t* object = self->m_pBase + previous;
    if (object)
    {
        FUN_14088b260(object);
        FUN_14088ade0(object + 1);
        *(void**)(object + 8) = NULL;
        FUN_1402f7b50(object + 0x10, NULL, NULL);
        *(uint32_t*)(object + 0x20) = 0xffffffffu;
        *(float*)(object + 0x28) = -FLT_MAX;
    }

    return result;
}
}   // namespace f4m_1408897d0

// @f4 0x140889870
namespace f4m_140889870 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret FUN_140889870(Callback* cb);
};

Info* FUN_14088d920(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_140886f80(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_140889870(Callback* cb)
{
    Info* info = FUN_14088d920(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x30) + this->used;
    FUN_14086c050(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = DAT_146a8c8f0;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        FUN_140886f80(ptr, *res);
    }
    return r;
}
}   // namespace f4m_140889870

// @f4 0x140889930
namespace f4m_140889930 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_140889930(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889930

// @f4 0x140889980
namespace f4m_140889980 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_140889980(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_140889980

// @f4 0x1408899d0
namespace f4m_1408899d0 {
// CombatBehaviorStack  // src: PDB 1.10.155
struct CombatBehaviorStack {
    unsigned __int8* pBuffer;    // +0x00
    unsigned int uiBufferSize;   // +0x08
    unsigned int uiSize;         // +0x0C

    // CombatBehaviorStack::ObjectPtr  // src: PDB 1.10.155
    struct ObjectPtr {
        CombatBehaviorStack* pStack;    // +0x00
        unsigned int uiPosition;        // +0x08
    };

    // CombatBehaviorStack::CheckBuffer  // src: PDB 1.10.155
    void FUN_14086c050(unsigned int uiRequiredSize);

    // CombatBehaviorStack::Allocate<CombatBehaviorGrenadeThrowAtGroup>  // src: PDB 1.10.155
    ObjectPtr FUN_1408899d0();
};

// Makes room for one more 4-byte slot on the behavior stack and returns an ObjectPtr
// that pins the stack and remembers the offset the new slot starts at.
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::FUN_1408899d0()
{
    unsigned int uiNewSize = uiSize + 4;
    FUN_14086c050(uiNewSize);
    CombatBehaviorStack::ObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    uiSize = uiNewSize;
    return result;
}
}   // namespace f4m_1408899d0

// @f4 0x140889a20
namespace f4m_140889a20 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140889a20: hash a 64-bit value with the supplied seed.
uint32_t FUN_140889a20(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140889a20

// @f4 0x140889a40
namespace f4m_140889a40 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140889a40(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140889a40

// @f4 0x140889a90
namespace f4m_140889a90 {
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};


template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer(T* value) : ptr(value) {
        if (value)
            _InterlockedIncrement(&value->refCount);
    }
    NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
    }
    ~NiPointer() {
        if (ptr) {
            BSHandleRefObject* handle = ptr;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const T& a, const U& b) : first(a), second(b) {}
};


class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};


typedef BSTTuple<NiPointer<Actor>, NiPoint3> ActorPoint;

template<> template<>
// src: PC_PDB_2019 0x140889a90
void BSTArray<ActorPoint, BSScrapArrayAllocator>::ConstructItems<Actor*, NiPoint3>(
    unsigned aiStartIndex, unsigned aiCount, Actor* aP0, NiPoint3 aP1)
{
    ActorPoint* next = static_cast<ActorPoint*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActorPoint(aP0, aP1);
}
}   // namespace f4m_140889a90

// @f4 0x140889b70
namespace f4m_140889b70 {
// Type from PDB 1.10.155: CombatBehaviorTreeNode, size 0x48
struct CombatBehaviorTreeNode // src: PDB 1.10.155
{
    uint64_t _vftable;      // +0x00
    char pad_0x08[0x20];    // +0x08
    uint64_t field_0x28;    // +0x28
    uint64_t field_0x30;    // +0x30
    uint64_t field_0x38;    // +0x38
    uint8_t field_0x40;     // +0x40 (bool flag)
    char pad_0x41[0x7];     // +0x41
};

struct CombatBehaviorExpression_Base // src: PDB 1.10.155
{
    uint64_t Value[3];
};

// Callee declarations
extern CombatBehaviorTreeNode *FUN_1410cb900(CombatBehaviorTreeNode *thisPtr);
extern void *FUN_141b0efd0(void *cbuffer, size_t size, unsigned align, bool zero);
extern void FUN_141b0f450(void *cbuffer, void *initFence);

// Globals from DECLS.txt
extern const unsigned char DAT_142d0d238[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

CombatBehaviorTreeNode *FUN_140889b70(CombatBehaviorExpression_Base *arCondition, bool abFail)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    CombatBehaviorTreeNode *node = (CombatBehaviorTreeNode *)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    if (node != nullptr)
    {
        FUN_1410cb900(node);
        node->_vftable = (uint64_t)DAT_142d0d238;
        node->field_0x28 = arCondition->Value[0];
        node->field_0x30 = arCondition->Value[1];
        node->field_0x38 = arCondition->Value[2];
        node->field_0x40 = abFail;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_140889b70

// @f4 0x140889c10
namespace f4m_140889c10 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void FUN_1410cb900(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d0d298[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        FUN_1410cb900(this);
        vtable = DAT_142d0d298;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* FUN_140889c10(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_140889c10

// @f4 0x140889cb0
namespace f4m_140889cb0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0cf98;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_140889cb0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d0cf98;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_140889cb0

// @f4 0x140889d50
namespace f4m_140889d50 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_140889d50: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_140889d50(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_140889d50

// @f4 0x140889da0
namespace f4m_140889da0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeFlushTarget;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeFlushTarget>::Create();
}   // namespace f4m_140889da0

// @f4 0x140889e10
namespace f4m_140889e10 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeThrow;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrow>::Create();
}   // namespace f4m_140889e10

// @f4 0x140889e80
namespace f4m_140889e80 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGrenadeThrowAtGroup;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGrenadeThrowAtGroup>::Create();
}   // namespace f4m_140889e80

// @f4 0x140889ef0
namespace f4m_140889ef0 {
extern "C" void* FUN_14088d920(void* self);
extern "C" void FUN_14088b9a0(void* ptr);

struct Cls_140889ef0 {
    void* data;
    uint32_t unk08;
    uint32_t offset;
};

extern "C" void FUN_140889ef0(Cls_140889ef0* self)
{
    void* p = FUN_14088d920(self);
    uint32_t ebx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    ebx = (ebx + 3) & 0xFFFFFFFCU;
    ebx += 0x30;
    uint32_t ecx = self->offset;
    ecx -= ebx;
    FUN_14088b9a0(reinterpret_cast<uint8_t*>(self->data) + ecx);
    self->offset -= (ebx + 3) & 0xFFFFFFFCU;
}
}   // namespace f4m_140889ef0

// @f4 0x140889f60
namespace f4m_140889f60 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct SimpleValue_140889f60 { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is FUN_140888f30
struct Functor_140889f60
{
    BSContainer::ForEachResult FUN_140888f30(SimpleValue_140889f60& value) const;
};

struct BSScrapArrayAllocator_140889f60
{
    void* allocator;                 // 0x00
    SimpleValue_140889f60* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array_140889f60 : BSScrapArrayAllocator_140889f60, BSTArrayBase
{
    SimpleValue_140889f60* begin() { return size == 0 ? 0 : data; }
    SimpleValue_140889f60* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor_140889f60& functor);
};

// src: PC_PDB_2019 0x140889f60
BSContainer::ForEachResult Array_140889f60::ForEach(const Functor_140889f60& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (SimpleValue_140889f60* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.FUN_140888f30(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140889f60

// @f4 0x140889ff0
namespace f4m_140889ff0 {
// A reference-counted object whose second virtual slot runs when the count
// lands on a multiple of 0x400.  Layout: vtable at +0, count at +8.
// src: reasoned from the interlocked decrement and the virtual call
struct CountedLock {
    virtual void firstSlot() {}
    virtual void onCountReached() {}
    long count;                 // +8
};

// The object returned by the lookup carries the lock at offset 0x20.
struct FoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CountedLock lock;           // +0x20
};

// One 0xd0-byte record in the owner's array.
struct Record {
    uint32_t key;               // +0
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
};

struct OwnerArray {
    void* unk00;                // +0
    Record* data;               // +8
    uint32_t unk10;             // +0x10
    uint32_t unk14;             // +0x14
    uint32_t size;              // +0x18
};

// Scratch result of one lookup: the raw out-pointer and the typed object.
struct LookupResult {
    void* ptr;
    FoundObject* found;
};

extern "C" void FUN_140023740(uint32_t* key, void** out);
extern "C" uint32_t FUN_140888e40(void* context, FoundObject* found);

uint32_t FUN_140889ff0(OwnerArray* owner, void* context, void* skip)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < owner->size; ++i)
    {
        if (result != 1)
            break;

        uint32_t key = owner->data[i].key;
        LookupResult r;
        r.ptr = nullptr;
        FUN_140023740(&key, &r.ptr);
        FoundObject* found = (FoundObject*)r.ptr;
        r.found = found;
        if (found)
        {
            if ((void*)found != skip)
                result = FUN_140888e40(context, found);

            CountedLock* lock = &found->lock;
            if ((_InterlockedDecrement(&lock->count) & 0x3ff) == 0)
                lock->onCountReached();
        }
    }
    return result;
}
}   // namespace f4m_140889ff0
