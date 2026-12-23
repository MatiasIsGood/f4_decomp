// src/f4staging/f4blk_141420000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14142b490
namespace f4m_14142b490 {
struct RefCounted_14142b490 {
    void* unk00;
    long refCount;
};

struct WaitFunctor_14142b490 {
    void* vtable;
    long refCount;
    int unk0c;
    uint64_t unk10;
    RefCounted_14142b490* object;
    uint8_t unk20;
};

extern char DAT_142da7ba8;

void FUN_140411410(void* arg2, void* field, void* arg3);

WaitFunctor_14142b490* FUN_14142b490(WaitFunctor_14142b490* self, void* arg2, RefCounted_14142b490* arg3, int value)
{
    long* refSlot = &self->refCount;
    *refSlot = 0;
    self->unk0c = value;
    self->vtable = &DAT_142da7ba8;
    FUN_140411410(arg2, &self->unk10, arg3);
    self->object = arg3;
    if (arg3)
        _InterlockedIncrement(&arg3->refCount);
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_14142b490

// @f4 0x14142b520
namespace f4m_14142b520 {
// The vtable symbol in the executable names this functor.  src: RTTI
extern "C" {
char DAT_142da7c08[];
void FUN_140411410(void* source, void* destination);
}

struct RecalcResource {
    int field00;
    int field04;
    long refCount;
};

struct FlagHolder {
    uint32_t flag;
    FlagHolder() : flag(0) {}
};

// src: RTTI
struct WaitForResourceRecalcFunctor {
    void* vtable;
    FlagHolder holder;
    int field0C;
    uint32_t field10;
    RecalcResource* resource;
    bool field20;

    WaitForResourceRecalcFunctor(void* source, RecalcResource* resource, int value);
};

WaitForResourceRecalcFunctor::WaitForResourceRecalcFunctor(void* source, RecalcResource* resource, int value)
{
    this->field0C = value;
    this->vtable = DAT_142da7c08;
    FUN_140411410(source, &this->field10);
    this->resource = resource;
    if (resource)
        _InterlockedIncrement(&resource->refCount);
    this->field20 = false;
}
}   // namespace f4m_14142b520

// @f4 0x14142b5f0
namespace f4m_14142b5f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14142b5f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14142b5f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14142b5f0

// @f4 0x14142b620
namespace f4m_14142b620 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14142b620();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14142b620()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14142b620

// @f4 0x14142b650
namespace f4m_14142b650 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14142b650();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14142b650()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14142b650

// @f4 0x14142b680
namespace f4m_14142b680 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14142b680();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14142b680()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14142b680

// @f4 0x14142b6b0
namespace f4m_14142b6b0 {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14142b6b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_FadeStatusArray::FUN_14142b6b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14142b6b0

// @f4 0x14142b7f0
namespace f4m_14142b7f0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_14142b7f0();
};

void ObjectStub::FUN_14142b7f0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_14142b7f0

// @f4 0x14142b8c0
namespace f4m_14142b8c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14142b8c0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14142b8c0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14142b8c0

// @f4 0x14142b8e0
namespace f4m_14142b8e0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14142b8e0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14142b8e0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14142b8e0

// @f4 0x14142b900
namespace f4m_14142b900 {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da6f18[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(AddItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19> (destructor: unregisters the type, then the base destructor)
void AddItemFunctorFactory_Destruct(AddItemFunctorFactory* factory)
{
    factory->vtable = DAT_142da6f18;
    FUN_1412d4980(0x13);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b900

// @f4 0x14142b930
namespace f4m_14142b930 {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7a08[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16> (destructor: unregisters the type, then the base destructor)
void ApplyHavokImpulseFunctorFactory_Destruct(ApplyHavokImpulseFunctorFactory* factory)
{
    factory->vtable = DAT_142da7a08;
    FUN_1412d4980(0x10);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b930

// @f4 0x14142b960
namespace f4m_14142b960 {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7ca8[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27> (destructor: unregisters the type, then the base destructor)
void ClearDestructionFunctorFactory_Destruct(ClearDestructionFunctorFactory* factory)
{
    factory->vtable = DAT_142da7ca8;
    FUN_1412d4980(0x1b);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b960

// @f4 0x14142b990
namespace f4m_14142b990 {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7598[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DamageObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2> (destructor: unregisters the type, then the base destructor)
void DamageObjectFunctorFactory_Destruct(DamageObjectFunctorFactory* factory)
{
    factory->vtable = DAT_142da7598;
    FUN_1412d4980(0x2);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b990

// @f4 0x14142b9c0
namespace f4m_14142b9c0 {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da76d8[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5> (destructor: unregisters the type, then the base destructor)
void DeleteFunctorFactory_Destruct(DeleteFunctorFactory* factory)
{
    factory->vtable = DAT_142da76d8;
    FUN_1412d4980(0x5);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b9c0

// @f4 0x14142b9f0
namespace f4m_14142b9f0 {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7678[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DisableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4> (destructor: unregisters the type, then the base destructor)
void DisableFunctorFactory_Destruct(DisableFunctorFactory* factory)
{
    factory->vtable = DAT_142da7678;
    FUN_1412d4980(0x4);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142b9f0

// @f4 0x14142ba20
namespace f4m_14142ba20 {
// GameScript::ConcreteDelayFunctorFactory<DropObjectFunctor, 12>
struct DropObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7898[];  // ConcreteDelayFunctorFactory<DropObjectFunctor, 12> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DropObjectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropObjectFunctor,12> (destructor: unregisters the type, then the base destructor)
void DropObjectFunctorFactory_Destruct(DropObjectFunctorFactory* factory)
{
    factory->vtable = DAT_142da7898;
    FUN_1412d4980(0xc);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142ba20

// @f4 0x14142ba50
namespace f4m_14142ba50 {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7288[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(DropRefFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30> (destructor: unregisters the type, then the base destructor)
void DropRefFunctorFactory_Destruct(DropRefFunctorFactory* factory)
{
    factory->vtable = DAT_142da7288;
    FUN_1412d4980(0x1e);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142ba50

// @f4 0x14142ba80
namespace f4m_14142ba80 {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7618[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(EnableFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3> (destructor: unregisters the type, then the base destructor)
void EnableFunctorFactory_Destruct(EnableFunctorFactory* factory)
{
    factory->vtable = DAT_142da7618;
    FUN_1412d4980(0x3);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142ba80

// @f4 0x14142bab0
namespace f4m_14142bab0 {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7958[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15> (destructor: unregisters the type, then the base destructor)
void ForceAddRemoveRagdollFunctorFactory_Destruct(ForceAddRemoveRagdollFunctorFactory* factory)
{
    factory->vtable = DAT_142da7958;
    FUN_1412d4980(0xf);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bab0

// @f4 0x14142bae0
namespace f4m_14142bae0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7400[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0> (destructor: unregisters the type, then the base destructor)
void MoveToFunctorFactory_Destruct(MoveToFunctorFactory* factory)
{
    factory->vtable = DAT_142da7400;
    FUN_1412d4980(0x0);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bae0

// @f4 0x14142bb10
namespace f4m_14142bb10 {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7510[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26> (destructor: unregisters the type, then the base destructor)
void MoveToNearestNavmeshLocFunctorFactory_Destruct(MoveToNearestNavmeshLocFunctorFactory* factory)
{
    factory->vtable = DAT_142da7510;
    FUN_1412d4980(0x1a);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bb10

// @f4 0x14142bb40
namespace f4m_14142bb40 {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da74a0[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1> (destructor: unregisters the type, then the base destructor)
void MoveToOwnEditorLocFunctorFactory_Destruct(MoveToOwnEditorLocFunctorFactory* factory)
{
    factory->vtable = DAT_142da74a0;
    FUN_1412d4980(0x1);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bb40

// @f4 0x14142bb70
namespace f4m_14142bb70 {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7758[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9> (destructor: unregisters the type, then the base destructor)
void NonLatentDeleteFunctorFactory_Destruct(NonLatentDeleteFunctorFactory* factory)
{
    factory->vtable = DAT_142da7758;
    FUN_1412d4980(0x9);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bb70

// @f4 0x14142bba0
namespace f4m_14142bba0 {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da71a8[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29> (destructor: unregisters the type, then the base destructor)
void RemoveComponentFunctorFactory_Destruct(RemoveComponentFunctorFactory* factory)
{
    factory->vtable = DAT_142da71a8;
    FUN_1412d4980(0x1d);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bba0

// @f4 0x14142bbd0
namespace f4m_14142bbd0 {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7088[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(RemoveItemFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23> (destructor: unregisters the type, then the base destructor)
void RemoveItemFunctorFactory_Destruct(RemoveItemFunctorFactory* factory)
{
    factory->vtable = DAT_142da7088;
    FUN_1412d4980(0x17);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bbd0

// @f4 0x14142bc00
namespace f4m_14142bc00 {
// GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17>
struct ResetFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7b68[];  // ConcreteDelayFunctorFactory<ResetFunctor, 17> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ResetFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResetFunctor,17> (destructor: unregisters the type, then the base destructor)
void ResetFunctorFactory_Destruct(ResetFunctorFactory* factory)
{
    factory->vtable = DAT_142da7b68;
    FUN_1412d4980(0x11);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bc00

// @f4 0x14142bc30
namespace f4m_14142bc30 {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7830[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetAngleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7> (destructor: unregisters the type, then the base destructor)
void SetAngleFunctorFactory_Destruct(SetAngleFunctorFactory* factory)
{
    factory->vtable = DAT_142da7830;
    FUN_1412d4980(0x7);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bc30

// @f4 0x14142bc60
namespace f4m_14142bc60 {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da9590[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8> (destructor: unregisters the type, then the base destructor)
void SetMotionTypeFunctorFactory_Destruct(SetMotionTypeFunctorFactory* factory)
{
    factory->vtable = DAT_142da9590;
    FUN_1412d4980(0x8);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bc60

// @f4 0x14142bc90
namespace f4m_14142bc90 {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da77c0[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetPositionFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6> (destructor: unregisters the type, then the base destructor)
void SetPositionFunctorFactory_Destruct(SetPositionFunctorFactory* factory)
{
    factory->vtable = DAT_142da77c0;
    FUN_1412d4980(0x6);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bc90

// @f4 0x14142bcc0
namespace f4m_14142bcc0 {
// GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11>
struct SetScaleFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da93a8[];  // ConcreteDelayFunctorFactory<SetScaleFunctor, 11> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SetScaleFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SetScaleFunctor,11> (destructor: unregisters the type, then the base destructor)
void SetScaleFunctorFactory_Destruct(SetScaleFunctorFactory* factory)
{
    factory->vtable = DAT_142da93a8;
    FUN_1412d4980(0xb);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bcc0

// @f4 0x14142bcf0
namespace f4m_14142bcf0 {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7be8[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24> (destructor: unregisters the type, then the base destructor)
void WaitFor3DFunctorFactory_Destruct(WaitFor3DFunctorFactory* factory)
{
    factory->vtable = DAT_142da7be8;
    FUN_1412d4980(0x18);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bcf0

// @f4 0x14142bd20
namespace f4m_14142bd20 {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7c48[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28> (destructor: unregisters the type, then the base destructor)
void WaitForResourceRecalcFunctorFactory_Destruct(WaitForResourceRecalcFunctorFactory* factory)
{
    factory->vtable = DAT_142da7c48;
    FUN_1412d4980(0x1c);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_14142bd20
