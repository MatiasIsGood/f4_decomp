// src/f4staging/f4blk_140fd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x140fdd010
namespace f4m_140fdd010 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140fdd010();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::FUN_140fdd010()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140fdd010

// @f4 0x140fdd050
namespace f4m_140fdd050 {
// src: reasoned name unknown; kept as the placeholder.

// The handle reference count of a projectile.
class HandleRefObject140fdd050 {
public:
    virtual ~HandleRefObject140fdd050();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

struct Projectile140fdd050 {
    uint8_t unk00[0x20];
    HandleRefObject140fdd050 HandleRefs;
};

// A counted reference to a projectile.
struct ProjectilePointer140fdd050 {
    Projectile140fdd050* pObject;

    ~ProjectilePointer140fdd050()
    {
        if (pObject)
            pObject->HandleRefs.DecRefCount();
    }
};

void FUN_141b10fc0(BSTArrayBase* apArray);
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// An array of projectile references.
struct ProjectileArray140fdd050 : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140fdd050();
};

// Releases every reference, frees the block and destroys the bases.
void ProjectileArray140fdd050::FUN_140fdd050()
{
    ProjectilePointer140fdd050* pItems = static_cast<ProjectilePointer140fdd050*>(data);
    if (pItems) {
        if (size) {
            for (size_t i = size; i; --i, ++pItems)
                pItems->~ProjectilePointer140fdd050();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140fdd050

// @f4 0x140fdd0d0
namespace f4m_140fdd0d0 {
// An intrusively reference-counted object; slot 1 is the deleting virtual.
// src: reasoned name
struct RefCounted {
    virtual void Unknown00();
    virtual void DeleteThis();
    long count;  // +0x08
};

// One stored element of the array.  src: reasoned name
struct StoredElement {
    intptr_t key;         // +0x00
    char pad08[8];
    RefCounted* first;    // +0x10
    char pad18[0x10];
    RefCounted* second;   // +0x28
    char pad30[0x30];
};

// The array that owns the elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
    uint32_t pad14;
};

// Destroys the element's payload.  src: reasoned name
extern "C" void FUN_141dbcde0(StoredElement* element);

// Rewinds the array's element count.  src: BSTArray
extern "C" void FUN_141b10fc0(uint32_t* size);

// Destroys the allocator part.  src: BSTArray
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Releases every stored element and frees the array's block.  src: reasoned name
void FUN_140fdd0d0(ElementArray* self)
{
    if (self->allocator.data != NULL)
    {
        uint32_t count = self->size;
        if (count != 0)
        {
            StoredElement* element = reinterpret_cast<StoredElement*>(
                static_cast<char*>(self->allocator.data) + 0x18);

            size_t remaining = count;
            do
            {
                if (element->key != -1)
                    FUN_141dbcde0(element);

                RefCounted* second = element->second;
                if (second != NULL)
                {
                    long refs = _InterlockedDecrement(&second->count);
                    if (refs == 0)
                        second->DeleteThis();
                }

                RefCounted* first = element->first;
                if (first != NULL)
                {
                    long refs = _InterlockedDecrement(&first->count);
                    if (refs == 0)
                        first->DeleteThis();
                }

                element = reinterpret_cast<StoredElement*>(
                    reinterpret_cast<char*>(element) + 0x60);
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    FUN_141b10fc0(&self->size);
    FUN_141b11250(&self->allocator);
}
}   // namespace f4m_140fdd0d0

// @f4 0x140fdd170
namespace f4m_140fdd170 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140fdd170();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Projectile_WobbleControlArray::FUN_140fdd170()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140fdd170

// @f4 0x140fdd210
namespace f4m_140fdd210 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140fdd210(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140fdd210

// @f4 0x140fdd2b0
namespace f4m_140fdd2b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140fdd2b0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140fdd2b0

// @f4 0x140fdd5b0
namespace f4m_140fdd5b0 {
extern "C" float FUN_14006d1d0(void* self);
extern "C" void FUN_1403ef2d0(void* self, void* a, float f, int c);

struct Cls_140fdd5b0 {
    uint8_t unk00[0x10];
    void* f10;
};

struct Cls_140fdd5b0_arg {
    uint8_t unk00[0x10];
    uint8_t* f10;
};

extern "C" int FUN_140fdd5b0(Cls_140fdd5b0* self, Cls_140fdd5b0_arg* arg)
{
    if (arg != nullptr) {
        uint8_t* p = arg->f10;
        if (*reinterpret_cast<int*>(p + 0xd0) == 0x2d) {
            void* rbx = *reinterpret_cast<void**>(p + 0x78);
            float f = FUN_14006d1d0(arg);
            FUN_1403ef2d0(self->f10, rbx, f, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140fdd5b0

// @f4 0x140fdd680
namespace f4m_140fdd680 {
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

extern "C" FUN_140108ae0_Struct* FUN_140fdd680(FUN_140108ae0_Struct* self, int flags)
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
}   // namespace f4m_140fdd680

// @f4 0x140fdd700
namespace f4m_140fdd700 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVApplyTypedDamageFunctor@?A0x3b4f66ec@@; in an anonymous namespace in the original)
class ApplyTypedDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~ApplyTypedDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ApplyTypedDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ApplyTypedDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ApplyTypedDamageFunctor::~ApplyTypedDamageFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140fdd700

// @f4 0x140fdd750
namespace f4m_140fdd750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401ca040(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140fdd750(void* apArg1, int apArg2)
{
    FUN_1401ca040(apArg1, apArg2);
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
}   // namespace f4m_140fdd750

// @f4 0x140fdd7b0
namespace f4m_140fdd7b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVHealthDamageFunctor@@)
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~HealthDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HealthDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HealthDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HealthDamageFunctor::~HealthDamageFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140fdd7b0

// @f4 0x140fdd800
namespace f4m_140fdd800 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Projectile;

void FUN_140fc9df0(Projectile* object);  // Projectile's destructor

// src: RTTI (slot 0 of Projectile's vtable, .?AVProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Projectile* object, unsigned int flags)
{
    FUN_140fc9df0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fdd800

// @f4 0x140fdd860
namespace f4m_140fdd860 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInventoryKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::Add(BSTEventSinkInventoryKill_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryKill_Event**>(data)[index]) BSTEventSinkInventoryKill_Event*(item);
    }
    return index;
}
}   // namespace f4m_140fdd860

// @f4 0x140fdd8c0
namespace f4m_140fdd8c0 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkProjectileBeginUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::Add(BSTEventSinkProjectileBeginUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(data)[index]) BSTEventSinkProjectileBeginUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_140fdd8c0

// @f4 0x140fdd920
namespace f4m_140fdd920 {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t FUN_140fdd920(RefArray* array, RefObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = item;
            RefObject* object = item;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_140fdd920

// @f4 0x140fdd990
namespace f4m_140fdd990 {
extern const void* const DAT_142c4a948[];
extern void FUN_140fddc50(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSize60(uint8_t* fields) {
    const void* callback[] = {DAT_142c4a948, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
    if (index != UINT32_MAX) {
        FUN_140fddc50(fields, index, 1);
    }
    return index;
}
}   // namespace f4m_140fdd990

// @f4 0x140fdd9f0
namespace f4m_140fdd9f0 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace f4m_140fdd9f0

// @f4 0x140fdda30
namespace f4m_140fdda30 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace f4m_140fdda30

// @f4 0x140fdda70
namespace f4m_140fdda70 {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace f4m_140fdda70

// @f4 0x140fddab0
namespace f4m_140fddab0 {
struct Projectile_ImpactData;  // Projectile::ImpactData

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_ImpactDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(Projectile::ImpactData) */);
}
}   // namespace f4m_140fddab0

// @f4 0x140fddaf0
namespace f4m_140fddaf0 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_WobbleControlArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace f4m_140fddaf0

// @f4 0x140fddb30
namespace f4m_140fddb30 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddb30

// @f4 0x140fddb60
namespace f4m_140fddb60 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddb60

// @f4 0x140fddb90
namespace f4m_140fddb90 {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct HandleRefObject
{
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, HandleRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void FUN_140fddb90(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::FUN_140fddb90(bool a_freeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (a_freeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace f4m_140fddb90

// @f4 0x140fddc20
namespace f4m_140fddc20 {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Projectile_WobbleControlArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fddc20

// @f4 0x140fddc50
namespace f4m_140fddc50 {
extern "C" const float DAT_145c08da0;
extern "C" const float DAT_145c08da4;
extern "C" const float DAT_145c08da8;
extern "C" const uint32_t DAT_1438cce04;

namespace bst_cdi_140fddc50 {
struct Vec3 {
    float x, y, z;
    __forceinline Vec3() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
};
struct HandleVal {
    uint32_t v;
    __forceinline HandleVal() : v(DAT_1438cce04) {}
};
struct Elem {
    Vec3 v00;
    Vec3 v0c;
    uint64_t f18;
    HandleVal f20;
    uint32_t f24;
    uint64_t f28;
    uint64_t f30;
    uint32_t f38;
    uint32_t f3c;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    __forceinline Elem()
        : f18(static_cast<uint64_t>(-1))
        , f20()
        , f28(0)
        , f30(0)
        , f38(0xffffffffu)
        , f3c(0)
        , f40(0)
        , f48(0)
        , f50(0xffffffffu)
        , f54(0)
        , f58(0) {}
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi_140fddc50

extern "C" void FUN_140fddc50(bst_cdi_140fddc50::Arr* self, uint32_t startIdx, uint32_t count) {
    using namespace bst_cdi_140fddc50;
    Elem* p = static_cast<Elem*>(self->alloc.data) + startIdx;
    for (uint32_t i = 0; i < count; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace f4m_140fddc50

// @f4 0x140fddd10
namespace f4m_140fddd10 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }

    // The index of the first element equal to the item, or 0xFFFFFFFF.
    uint32_t Find(void* const& item)
    {
        uint32_t result = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }
};

// Three lists of the same kind of item.
struct TripleList {
    bool FUN_140fddd10(void* item);

    uint64_t unk00;
    PointerArray first;
    PointerArray second;
    PointerArray third;
};

// Whether the item is in any of the three lists.
bool TripleList::FUN_140fddd10(void* item)
{
    return first.Find(item) != 0xFFFFFFFF || second.Find(item) != 0xFFFFFFFF || third.Find(item) != 0xFFFFFFFF;
}
}   // namespace f4m_140fddd10

// @f4 0x140fdddc0
namespace f4m_140fdddc0 {
extern uint8_t DAT_145ad6fe0;
void* FUN_1401c9f70(void*);

void* FUN_140fdddc0(void) {
    return FUN_1401c9f70(&DAT_145ad6fe0);
}
}   // namespace f4m_140fdddc0

// @f4 0x140fdddd0
namespace f4m_140fdddd0 {
void FUN_1401ca040();

void FUN_140fdddd0(void)
{
    FUN_1401ca040();
    return;
}
}   // namespace f4m_140fdddd0

// @f4 0x140fddde0
namespace f4m_140fddde0 {
// Does nothing (an empty override or callback).
void FUN_140fddde0()
{
}
}   // namespace f4m_140fddde0

// @f4 0x140fdddf0
namespace f4m_140fdddf0 {
// Does nothing (an empty override or callback).
void FUN_140fdddf0()
{
}
}   // namespace f4m_140fdddf0

// @f4 0x140fdde00
namespace f4m_140fdde00 {
// FUN_140fdde00: destroys a_count reference pointers starting at a_first (dropping each
// reference).

struct RangeHandleRef
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct RangeReference
{
    unsigned char pad00[0x20];
    RangeHandleRef handleRef;
};

struct ReferencePtrArray
{
    void FUN_140fdde00(unsigned int a_first, unsigned int a_count);

    RangeReference** data;
};

void ReferencePtrArray::FUN_140fdde00(unsigned int a_first, unsigned int a_count)
{
    RangeReference** entry = &data[a_first];
    for (unsigned int i = 0; i < a_count; ++i, ++entry) {
        RangeReference* reference = *entry;
        if (reference) {
            RangeHandleRef* ref = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fdde00

// @f4 0x140fddf50
namespace f4m_140fddf50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bf0;
extern SingletonSource DAT_145ad6fe0;
Singleton* FUN_1401c9f70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140fddf50()
{
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = FUN_1401c9f70(&DAT_145ad6fe0);
}
}   // namespace f4m_140fddf50

// @f4 0x140fddf80
namespace f4m_140fddf80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bf0;
extern SingletonSource DAT_145ad6fe0;
Singleton* FUN_1401c9f70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140fddf80()
{
    if (!DAT_1458d4bf0)
        DAT_1458d4bf0 = FUN_1401c9f70(&DAT_145ad6fe0);
}
}   // namespace f4m_140fddf80

// @f4 0x140fddfb0
namespace f4m_140fddfb0 {
extern void* DAT_1458d4bf0;

void FUN_1401ca040(void* object);

// Releases DAT_1458d4bf0 through FUN_1401ca040 and clears it.
void FUN_140fddfb0()
{
    if (DAT_1458d4bf0)
    {
        FUN_1401ca040(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
}
}   // namespace f4m_140fddfb0

// @f4 0x140fddfe0
namespace f4m_140fddfe0 {
extern void* DAT_1458d4bf0;
void FUN_1401ca040(void*);

void FUN_140fddfe0()
{
    if (DAT_1458d4bf0 != 0)
    {
        FUN_1401ca040(DAT_1458d4bf0);
        DAT_1458d4bf0 = 0;
    }
}
}   // namespace f4m_140fddfe0
