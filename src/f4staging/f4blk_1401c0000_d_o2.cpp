// src/f4staging/f4blk_1401c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1401cd0b0
namespace f4m_1401cd0b0 {
struct Obj_1401cd0b0;

struct Vtbl_1401cd0b0 {
    void* unk00[18];
    void* (__fastcall* GetSomething)(Obj_1401cd0b0* self);
};

struct Obj_1401cd0b0 {
    Vtbl_1401cd0b0* vtable;
    uint8_t unk08[0x18C];
    uint32_t unk194;
};

extern "C" void* FUN_1401cd0b0(Obj_1401cd0b0* self, Obj_1401cd0b0* obj)
{
    void* p = obj->vtable->GetSomething(obj);
    if (p != nullptr) {
        Obj_1401cd0b0* q = static_cast<Obj_1401cd0b0*>(obj->vtable->GetSomething(obj));
        q->unk194 = 0;
    }
    return nullptr;
}
}   // namespace f4m_1401cd0b0

// @f4 0x1401cd0f0
namespace f4m_1401cd0f0 {
struct Vtbl_1401cd0f0 {
    uint8_t unk00[0x90];
    void* (__fastcall* fn90)(void* self);
};

struct Obj_1401cd0f0 {
    Vtbl_1401cd0f0* vtable;
};

extern "C" void* FUN_1401cd0f0(Obj_1401cd0f0* self)
{
    void* p = self->vtable->fn90(self);
    if (p != nullptr) {
        void* q = self->vtable->fn90(self);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 0x194) = 0;
    }
    return nullptr;
}
}   // namespace f4m_1401cd0f0

// @f4 0x1401cd150
namespace f4m_1401cd150 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401cd150(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401cd150

// @f4 0x1401cd1d0
namespace f4m_1401cd1d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401cd1d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401cd1d0

// @f4 0x1401cd260
namespace f4m_1401cd260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401cd260(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401cd260

// @f4 0x1401cd2b0
namespace f4m_1401cd2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401cd2b0(ManagedObject* const& object)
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
}   // namespace f4m_1401cd2b0

// @f4 0x1401cd330
namespace f4m_1401cd330 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401cd330(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401cd330

// @f4 0x1401cd350
namespace f4m_1401cd350 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1401cd350(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1401cd350

// @f4 0x1401cd380
namespace f4m_1401cd380 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1401cd380()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1401cd380

// @f4 0x1401cd3e0
namespace f4m_1401cd3e0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1401cd3e0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1401cd3e0

// @f4 0x1401cd450
namespace f4m_1401cd450 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1401cd450(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1401cd450

// @f4 0x1401cd600
namespace f4m_1401cd600 {
struct SubMap_1401cd600 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1401cd600* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1401cd600* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1401cd540(SubMap_1401cd600* sub, void* a2, void* a3);

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1401cd600() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1401cd600 {
    void* lock;
    AutoWriteLock_1401cd600(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1401cd600() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1401cd600 {
    uint32_t prev;
    AutoTag_1401cd600(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_1401cd600() { DAT_146a8c9c0 = prev; }
};

struct Handler_1401cd600 {
    uint64_t unk00[4];
    SubMap_1401cd600* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: PC_PDB_2019 0x1401cd600
void Handler_1401cd600::Dispatch(void* a2, void* a3) {
    AutoTag_1401cd600 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1401cd600(), sizeof(SubMap_1401cd600), 0, false);
        SubMap_1401cd600* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1401cd600 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1401cd600(), created, false);
        }
    }
    FUN_1401cd540(subMap, a2, a3);
}
}   // namespace f4m_1401cd600

// @f4 0x1401cd760
namespace f4m_1401cd760 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1401ccf30(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401cd760(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401ccf30(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401cd760(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd760

// @f4 0x1401cd830
namespace f4m_1401cd830 {
class NiNode;
struct VisitContext;

// Attached record whose counter this pass resets.
struct ObjectExtra
{
    uint8_t headerData[0x194];
    int counter;  // 0x194
};

// Scene graph object. Only the queries this function uses are named; the slot numbers come from the calls.
class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* AsNode();  // slot 4
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual ObjectExtra* GetExtra();  // slot 18
};

// The node's child list (NiTObjectArray<NiAVObject>, public modding-community layout).
struct NiAVObjectArray
{
    void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t firstFree;
};

class NiNode : public NiAVObject
{
public:
    uint8_t avObjectData[0x118];
    NiAVObjectArray children;  // 0x120
};

// Resets the counter on every object under object; stops once a call returns 1.
int FUN_1401cd830(NiAVObject* object, VisitContext* context)
{
    int result = 0;
    if (object)
    {
        if (object->GetExtra())
            object->GetExtra()->counter = 0;

        NiNode* node = object->AsNode();
        if (node)
        {
            unsigned int count = node->children.firstFree;
            for (unsigned int i = 0; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->children.entries[i];
                result = FUN_1401cd830(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd830

// @f4 0x1401cd900
namespace f4m_1401cd900 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1401ccd50(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401cd900(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401ccd50(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401cd900(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401cd900

// @f4 0x1401cd9d0
namespace f4m_1401cd9d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401cd9d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401cd9d0

// @f4 0x1401cd9f0
namespace f4m_1401cd9f0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1401cd9f0
{
    void* value;
};

// BSTArray<PointerEntry_1401cd9f0, BSTArrayHeapAllocator>
struct PointerEntryArray_1401cd9f0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1401cd9f0* FUN_1401cd9f0(PointerEntryArray_1401cd9f0* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_1401cd9f0));
    return array;
}
}   // namespace f4m_1401cd9f0

// @f4 0x1401cdab0
namespace f4m_1401cdab0 {
void FUN_141b10fd0(void* self) throw();
void FUN_141b10d00(void* self) throw();

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// BSSpinLock constructed out of line (FUN_141b10910).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};


class ArrayOwner_1401cdab0
{
public:
    ArrayOwner_1401cdab0* FUN_1401cdab0(uint32_t count);

    BSTArrayHeapAllocator allocator;      // 0x00
    BSTArrayBase base;                    // 0x10
    char pad14[4];
    BSSpinLock_FUN_141b10910 lock;        // 0x18
};

ArrayOwner_1401cdab0* ArrayOwner_1401cdab0::FUN_1401cdab0(uint32_t count)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    return this;
}
}   // namespace f4m_1401cdab0

// @f4 0x1401cdb20
namespace f4m_1401cdb20 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401cdb20();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPSysMeshEmitterPtrArray::FUN_1401cdb20()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401cdb20

// @f4 0x1401cdb60
namespace f4m_1401cdb60 {
struct RefBase_1401cdb60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1401cdb60 { RefBase_1401cdb60* obj; };

struct ScrapArr_1401cdb60 {
    Elem_1401cdb60* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1401cdb60();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1401cdb60::FUN_1401cdb60() {
    Elem_1401cdb60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1401cdb60

// @f4 0x1401cdc10
namespace f4m_1401cdc10 {
extern "C" void FUN_141b109b0(void* self);
extern "C" void FUN_141b10c00(void* self);
extern "C" void FUN_1401cdb60(void* self);

struct Cls_1401cdc10 {
    uint8_t unk00[0x18];
    uint8_t lock[0x10];
};

extern "C" void FUN_1401cdc10(Cls_1401cdc10* self)
{
    uint8_t* lock = self->unk00 + 0x18;
    FUN_141b109b0(lock);
    if (lock != nullptr) {
        FUN_141b10c00(lock);
    }
    FUN_1401cdb60(self);
}
}   // namespace f4m_1401cdc10

// @f4 0x1401cdc90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace f4m_1401cdc90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** FUN_1401cdc90(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401cdc90
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1401cdd90
namespace f4m_1401cdd90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1401cdd90(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1401cdd90

// @f4 0x1401cddf0
namespace f4m_1401cddf0 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPSysMeshEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPSysMeshEmitter*));
}
}   // namespace f4m_1401cddf0

// @f4 0x1401cde30
namespace f4m_1401cde30 {
struct NiPointerNiExtraData;  // NiPointer<NiExtraData>

// BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
struct NiPointerNiExtraDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiExtraDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiExtraData>) */);
}
}   // namespace f4m_1401cde30

// @f4 0x1401cdea0
namespace f4m_1401cdea0 {
struct NiPSysMeshEmitter;  // NiPSysMeshEmitter

// BSTArray<NiPSysMeshEmitter*, BSTArrayHeapAllocator>
struct NiPSysMeshEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPSysMeshEmitterPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401cdea0

// @f4 0x1401cded0
namespace f4m_1401cded0 {
struct RefBase_1401cded0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1401cded0 {
    RefBase_1401cded0* obj;
};
struct Elem16_1401cded0 {
    RefBase_1401cded0* obj;
    uint64_t unk08;
};

struct ScrapArr_1401cded0 {
    Elem8_1401cded0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1401cded0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1401cded0::FUN_1401cded0(bool freeMem) {
    Elem8_1401cded0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1401cded0

// @f4 0x1401cdf80
namespace f4m_1401cdf80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1401cdf80(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1401cdf80
