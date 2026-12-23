// src/f4staging/f4blk_141420000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141421690
namespace f4m_141421690 {
void FUN_141b41d70(void*);
void* FUN_141421690(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141421690

// @f4 0x1414216c0
namespace f4m_1414216c0 {
void FUN_1426f0960(void* variable) throw();

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kArrayStart = 10
    };

    void SetArray() { eRawType += kArrayStart; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    void ChangeType(const TypeInfo& arType) throw()
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        void* oldValue = value.p;
        value.p = 0;
        kOld.value.p = oldValue;
        FUN_1426f0960(&kOld);
    }

    TypeInfo varType;
    union
    {
        int i;
        void* volatile p;
    } value;
};

struct InitializedVariable : Variable
{
    InitializedVariable() throw()
    {
        varType.uiData = 0;
        varType.eRawType = 0;
    }
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) throw();

    InitializedVariable kWrappedVar;
};

// src: PC_PDB_2019 0x1414216c0
template <> ArrayWrapper<float>::ArrayWrapper(IVirtualMachine&) throw()
{
    TypeInfo kElementType;
    kElementType.uiData = 0;
    kWrappedVar.value.p = 0;
    kElementType.eRawType = TypeInfo::kFloat;
    TypeInfo kType = kElementType;
    kType.SetArray();
    kWrappedVar.ChangeType(kType);
}
}
}   // namespace f4m_1414216c0

// @f4 0x141421720
namespace f4m_141421720 {
void FUN_1426f0fb0(void*);

void* FUN_141421720(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_141421720

// @f4 0x141421750
namespace f4m_141421750 {
class BGSLocationRefType;

namespace BSScript {

class IVirtualMachine;

// The script type descriptor (8 bytes; non-trivially copyable, so it is
// returned through a hidden pointer).  src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo {
public:
    uint64_t m_uValue;

    TypeInfo(const TypeInfo& aRhs) : m_uValue(aRhs.m_uValue) {}
};

// The script variable: an 8-byte value/type union plus an object pointer.
// src: PC_PDB_2019 (BSScript::Variable)
class Variable {
public:
    Variable() {}

    Variable& operator=(TypeInfo aType);

    union {
        uint64_t m_uValue;   // +0x00
        uint32_t m_eType;    // +0x00 (low dword)
    };
    void* m_pObject;         // +0x08

private:
    void Cleanup();
};

// Installs a new type, releasing whatever value the variable held.  The old
// value is lifted out field by field, interleaved with the new one, so the
// two 8-byte halves are copied in order.
inline Variable& Variable::operator=(TypeInfo aType)
{
    Variable old;
    old.m_uValue = m_uValue;
    m_uValue = aType.m_uValue;
    old.m_pObject = m_pObject;
    m_pObject = 0;
    old.Cleanup();
    return *this;
}

// src: PC_PDB_2019 0x141421750 (BSScript::ArrayWrapper<BGSLocationRefType*>)
template <class T>
class ArrayWrapper : public Variable {
public:
    ArrayWrapper(IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}

// The array type for this element type, and the release of the old value.
// src: PC_PDB_2019 (their decorated names bind to 0x1413ae9a0 / 0x1426f0960)

template <class T>
BSScript::ArrayWrapper<T>::ArrayWrapper(BSScript::IVirtualMachine& arVM)
{
    m_uValue = 0;
    m_eType = 0;
    m_pObject = 0;

    Variable::operator=(QTypeInfo(arVM));
}

template BSScript::ArrayWrapper<BGSLocationRefType*>::ArrayWrapper(BSScript::IVirtualMachine& arVM);
}   // namespace f4m_141421750

// @f4 0x1414217b0
namespace f4m_1414217b0 {
void FUN_1426f0fb0(void*);

void* FUN_1414217b0(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_1414217b0

// @f4 0x1414217e0
namespace f4m_1414217e0 {
// src: PC_PDB_2019 0x1414217e0
class TESObjectREFR;
namespace BSScript {
class IVirtualMachine;
class TypeInfo { public: union { uint64_t raw; struct { uint32_t type; uint32_t pad; }; }; TypeInfo() { raw = 0; type = 0; } };
class Variable {
public:
    TypeInfo varType;
    uint64_t value;
private:
    void Cleanup();
public:
    void Reset(TypeInfo t) {
        Variable old;
        old.varType = varType;
        varType = t;
        old.value = value;
        value = 0;
        old.Cleanup();
    }
};
template <class T> class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& vm);
};
}

BSScript::Variable* FUN_1414217e0(BSScript::Variable* self, BSScript::IVirtualMachine& arVM) {
    self->varType.raw = 0;
    self->varType.type = 0;
    self->value = 0;
    self->Reset(BSScript::ArrayWrapper<TESObjectREFR*>::QTypeInfo(arVM));
    return self;
}
}   // namespace f4m_1414217e0

// @f4 0x141421840
namespace f4m_141421840 {
void FUN_1426f0fb0(void*);

void* FUN_141421840(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_141421840

// @f4 0x141421870
namespace f4m_141421870 {
class BGSLocationRefType;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSLocationRefType*>: a BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>.
class BGSLocationRefTypePtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationRefTypePtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationRefTypePtrScrapArray* BGSLocationRefTypePtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BGSLocationRefType*));
    return this;
}
}   // namespace f4m_141421870

// @f4 0x1414218e0
namespace f4m_1414218e0 {
struct InitializedOwner1414218e0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner1414218e0* FUN_1414218e0(InitializedOwner1414218e0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_1414218e0

// @f4 0x141421910
namespace f4m_141421910 {
class BGSLocationRefType;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>
class BGSLocationRefTypePtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationRefTypePtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationRefTypePtrScrapBSTArray* BGSLocationRefTypePtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BGSLocationRefType*));
    return this;
}
}   // namespace f4m_141421910

// @f4 0x141421980
namespace f4m_141421980 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141421980(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141421980

// @f4 0x1414219b0
namespace f4m_1414219b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1414219b0: construct the array allocator and base, then return it.
void* FUN_1414219b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1414219b0

// @f4 0x141421c40
namespace f4m_141421c40 {
extern char DAT_142db0e08;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141421c40(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db0e08;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141421c40

// @f4 0x141421c80
namespace f4m_141421c80 {
extern char DAT_142db0e50;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141421c80(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db0e50;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141421c80

// @f4 0x141421cc0
namespace f4m_141421cc0 {
// GameScript::ConcreteDelayFunctorFactory<AddItemFunctor, 19>
struct AddItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da6f18[];  // ConcreteDelayFunctorFactory<AddItemFunctor, 19> vftable

void FUN_1412d4920(uint32_t functorType, AddItemFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<AddItemFunctor,19> (constructor: vtable store, then registers the factory)
AddItemFunctorFactory* AddItemFunctorFactory_Construct(AddItemFunctorFactory* factory)
{
    factory->vtable = DAT_142da6f18;
    FUN_1412d4920(0x13, factory);
    return factory;
}
}   // namespace f4m_141421cc0

// @f4 0x141421cf0
namespace f4m_141421cf0 {
// GameScript::ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>
struct ApplyHavokImpulseFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7a08[];  // ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16> vftable

void FUN_1412d4920(uint32_t functorType, ApplyHavokImpulseFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor,16> (constructor: vtable store, then registers the factory)
ApplyHavokImpulseFunctorFactory* ApplyHavokImpulseFunctorFactory_Construct(ApplyHavokImpulseFunctorFactory* factory)
{
    factory->vtable = DAT_142da7a08;
    FUN_1412d4920(0x10, factory);
    return factory;
}
}   // namespace f4m_141421cf0

// @f4 0x141421d20
namespace f4m_141421d20 {
// GameScript::ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27>
struct ClearDestructionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7ca8[];  // ConcreteDelayFunctorFactory<ClearDestructionFunctor, 27> vftable

void FUN_1412d4920(uint32_t functorType, ClearDestructionFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ClearDestructionFunctor,27> (constructor: vtable store, then registers the factory)
ClearDestructionFunctorFactory* ClearDestructionFunctorFactory_Construct(ClearDestructionFunctorFactory* factory)
{
    factory->vtable = DAT_142da7ca8;
    FUN_1412d4920(0x1b, factory);
    return factory;
}
}   // namespace f4m_141421d20

// @f4 0x141421d50
namespace f4m_141421d50 {
// GameScript::ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>
struct DamageObjectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7598[];  // ConcreteDelayFunctorFactory<DamageObjectFunctor, 2> vftable

void FUN_1412d4920(uint32_t functorType, DamageObjectFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DamageObjectFunctor,2> (constructor: vtable store, then registers the factory)
DamageObjectFunctorFactory* DamageObjectFunctorFactory_Construct(DamageObjectFunctorFactory* factory)
{
    factory->vtable = DAT_142da7598;
    FUN_1412d4920(0x2, factory);
    return factory;
}
}   // namespace f4m_141421d50

// @f4 0x141421d80
namespace f4m_141421d80 {
// GameScript::ConcreteDelayFunctorFactory<DeleteFunctor, 5>
struct DeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da76d8[];  // ConcreteDelayFunctorFactory<DeleteFunctor, 5> vftable

void FUN_1412d4920(uint32_t functorType, DeleteFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DeleteFunctor,5> (constructor: vtable store, then registers the factory)
DeleteFunctorFactory* DeleteFunctorFactory_Construct(DeleteFunctorFactory* factory)
{
    factory->vtable = DAT_142da76d8;
    FUN_1412d4920(0x5, factory);
    return factory;
}
}   // namespace f4m_141421d80

// @f4 0x141421db0
namespace f4m_141421db0 {
// GameScript::ConcreteDelayFunctorFactory<DisableFunctor, 4>
struct DisableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7678[];  // ConcreteDelayFunctorFactory<DisableFunctor, 4> vftable

void FUN_1412d4920(uint32_t functorType, DisableFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DisableFunctor,4> (constructor: vtable store, then registers the factory)
DisableFunctorFactory* DisableFunctorFactory_Construct(DisableFunctorFactory* factory)
{
    factory->vtable = DAT_142da7678;
    FUN_1412d4920(0x4, factory);
    return factory;
}
}   // namespace f4m_141421db0

// @f4 0x141421de0
namespace f4m_141421de0 {
extern const void* const DAT_142da7898[];

struct DelayFunctorFactory
{
    const void* const* dispatch;
};

void FUN_1412d4920(uint32_t type, DelayFunctorFactory* factory);

DelayFunctorFactory* FUN_141421de0(DelayFunctorFactory* factory)
{
    factory->dispatch = DAT_142da7898;
    FUN_1412d4920(12, factory);
    return factory;
}
}   // namespace f4m_141421de0

// @f4 0x141421e10
namespace f4m_141421e10 {
// GameScript::ConcreteDelayFunctorFactory<DropRefFunctor, 30>
struct DropRefFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7288[];  // ConcreteDelayFunctorFactory<DropRefFunctor, 30> vftable

void FUN_1412d4920(uint32_t functorType, DropRefFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<DropRefFunctor,30> (constructor: vtable store, then registers the factory)
DropRefFunctorFactory* DropRefFunctorFactory_Construct(DropRefFunctorFactory* factory)
{
    factory->vtable = DAT_142da7288;
    FUN_1412d4920(0x1e, factory);
    return factory;
}
}   // namespace f4m_141421e10

// @f4 0x141421e40
namespace f4m_141421e40 {
// GameScript::ConcreteDelayFunctorFactory<EnableFunctor, 3>
struct EnableFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7618[];  // ConcreteDelayFunctorFactory<EnableFunctor, 3> vftable

void FUN_1412d4920(uint32_t functorType, EnableFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<EnableFunctor,3> (constructor: vtable store, then registers the factory)
EnableFunctorFactory* EnableFunctorFactory_Construct(EnableFunctorFactory* factory)
{
    factory->vtable = DAT_142da7618;
    FUN_1412d4920(0x3, factory);
    return factory;
}
}   // namespace f4m_141421e40

// @f4 0x141421e70
namespace f4m_141421e70 {
// GameScript::ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>
struct ForceAddRemoveRagdollFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7958[];  // ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15> vftable

void FUN_1412d4920(uint32_t functorType, ForceAddRemoveRagdollFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor,15> (constructor: vtable store, then registers the factory)
ForceAddRemoveRagdollFunctorFactory* ForceAddRemoveRagdollFunctorFactory_Construct(ForceAddRemoveRagdollFunctorFactory* factory)
{
    factory->vtable = DAT_142da7958;
    FUN_1412d4920(0xf, factory);
    return factory;
}
}   // namespace f4m_141421e70

// @f4 0x141421ea0
namespace f4m_141421ea0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToFunctor, 0>
struct MoveToFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7400[];  // ConcreteDelayFunctorFactory<MoveToFunctor, 0> vftable

void FUN_1412d4920(uint32_t functorType, MoveToFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToFunctor,0> (constructor: vtable store, then registers the factory)
MoveToFunctorFactory* MoveToFunctorFactory_Construct(MoveToFunctorFactory* factory)
{
    factory->vtable = DAT_142da7400;
    FUN_1412d4920(0x0, factory);
    return factory;
}
}   // namespace f4m_141421ea0

// @f4 0x141421ed0
namespace f4m_141421ed0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26>
struct MoveToNearestNavmeshLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7510[];  // ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, 26> vftable

void FUN_1412d4920(uint32_t functorType, MoveToNearestNavmeshLocFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor,26> (constructor: vtable store, then registers the factory)
MoveToNearestNavmeshLocFunctorFactory* MoveToNearestNavmeshLocFunctorFactory_Construct(MoveToNearestNavmeshLocFunctorFactory* factory)
{
    factory->vtable = DAT_142da7510;
    FUN_1412d4920(0x1a, factory);
    return factory;
}
}   // namespace f4m_141421ed0

// @f4 0x141421f00
namespace f4m_141421f00 {
// GameScript::ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1>
struct MoveToOwnEditorLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da74a0[];  // ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, 1> vftable

void FUN_1412d4920(uint32_t functorType, MoveToOwnEditorLocFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor,1> (constructor: vtable store, then registers the factory)
MoveToOwnEditorLocFunctorFactory* MoveToOwnEditorLocFunctorFactory_Construct(MoveToOwnEditorLocFunctorFactory* factory)
{
    factory->vtable = DAT_142da74a0;
    FUN_1412d4920(0x1, factory);
    return factory;
}
}   // namespace f4m_141421f00

// @f4 0x141421f30
namespace f4m_141421f30 {
// GameScript::ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9>
struct NonLatentDeleteFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7758[];  // ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, 9> vftable

void FUN_1412d4920(uint32_t functorType, NonLatentDeleteFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<NonLatentDeleteFunctor,9> (constructor: vtable store, then registers the factory)
NonLatentDeleteFunctorFactory* NonLatentDeleteFunctorFactory_Construct(NonLatentDeleteFunctorFactory* factory)
{
    factory->vtable = DAT_142da7758;
    FUN_1412d4920(0x9, factory);
    return factory;
}
}   // namespace f4m_141421f30

// @f4 0x141421f60
namespace f4m_141421f60 {
// GameScript::ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>
struct RemoveComponentFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da71a8[];  // ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29> vftable

void FUN_1412d4920(uint32_t functorType, RemoveComponentFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<RemoveComponentFunctor,29> (constructor: vtable store, then registers the factory)
RemoveComponentFunctorFactory* RemoveComponentFunctorFactory_Construct(RemoveComponentFunctorFactory* factory)
{
    factory->vtable = DAT_142da71a8;
    FUN_1412d4920(0x1d, factory);
    return factory;
}
}   // namespace f4m_141421f60

// @f4 0x141421f90
namespace f4m_141421f90 {
// GameScript::ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>
struct RemoveItemFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7088[];  // ConcreteDelayFunctorFactory<RemoveItemFunctor, 23> vftable

void FUN_1412d4920(uint32_t functorType, RemoveItemFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<RemoveItemFunctor,23> (constructor: vtable store, then registers the factory)
RemoveItemFunctorFactory* RemoveItemFunctorFactory_Construct(RemoveItemFunctorFactory* factory)
{
    factory->vtable = DAT_142da7088;
    FUN_1412d4920(0x17, factory);
    return factory;
}
}   // namespace f4m_141421f90

// @f4 0x141421fc0
namespace f4m_141421fc0 {
// GameScript::ConcreteDelayFunctorFactory<ResetFunctor, 17>
struct ResetFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7b68[];  // ConcreteDelayFunctorFactory<ResetFunctor, 17> vftable

void FUN_1412d4920(uint32_t functorType, ResetFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<ResetFunctor,17> (constructor: vtable store, then registers the factory)
ResetFunctorFactory* ResetFunctorFactory_Construct(ResetFunctorFactory* factory)
{
    factory->vtable = DAT_142da7b68;
    FUN_1412d4920(0x11, factory);
    return factory;
}
}   // namespace f4m_141421fc0

// @f4 0x141421ff0
namespace f4m_141421ff0 {
// GameScript::ConcreteDelayFunctorFactory<SetAngleFunctor, 7>
struct SetAngleFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7830[];  // ConcreteDelayFunctorFactory<SetAngleFunctor, 7> vftable

void FUN_1412d4920(uint32_t functorType, SetAngleFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetAngleFunctor,7> (constructor: vtable store, then registers the factory)
SetAngleFunctorFactory* SetAngleFunctorFactory_Construct(SetAngleFunctorFactory* factory)
{
    factory->vtable = DAT_142da7830;
    FUN_1412d4920(0x7, factory);
    return factory;
}
}   // namespace f4m_141421ff0
