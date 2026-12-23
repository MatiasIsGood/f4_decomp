// src/f4staging/f4blk_1406d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1406d1010
namespace f4m_1406d1010 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr1406d1010 : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_1406d1010(const Arr1406d1010* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_1406d1010

// @f4 0x1406d1060
namespace f4m_1406d1060 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_1406d1060

// @f4 0x1406d10c0
namespace f4m_1406d10c0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_1406d10c0(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_1406d10c0

// @f4 0x1406d1120
namespace f4m_1406d1120 {
class BGSProcedureEscort;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool FUN_140012820(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140012080();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureEscort, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        FUN_140012080()->creators.FUN_140012820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace f4m_1406d1120

// @f4 0x1406d1170
namespace f4m_1406d1170 {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* DAT_142cf3820;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* FUN_140012080(AutoRegisterFactory* object);
void FUN_140012820(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* FUN_1406d1170(AutoRegisterFactory* object, void* manager) {
    object->vtable = &DAT_142cf3820;
    AutoRegisterFactory* self = object;
    FactoryBase* base = FUN_140012080(object);
    FUN_140012820(&base->field_08, manager, &self);
    return object;
}
}   // namespace f4m_1406d1170

// @f4 0x1406d11c0
namespace f4m_1406d11c0 {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray_1406d11c0 {
    ParamArray_1406d11c0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~ParamArray_1406d11c0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList_1406d11c0 {
    ParamList_1406d11c0() { flag = false; }

    ParamArray_1406d11c0 array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList_1406d11c0  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::BGSProcedureTyped();
}   // namespace f4m_1406d11c0

// @f4 0x1406d1280
namespace f4m_1406d1280 {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureEscort)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureEscort : public BGSProcedureBase
{
public:
    BGSProcedureEscort();
};

BGSProcedureEscort::BGSProcedureEscort()
{
}
}   // namespace f4m_1406d1280

// @f4 0x1406d1360
namespace f4m_1406d1360 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1406d1360 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1406d1360 {
    RefCounted1406d1360* object;

    SmartPointer1406d1360* FUN_1406d1360(const SmartPointer1406d1360& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1406d1360* SmartPointer1406d1360::FUN_1406d1360(const SmartPointer1406d1360& other)
{
    RefCounted1406d1360* newObject = other.object;
    RefCounted1406d1360* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1406d1360

// @f4 0x1406d13a0
namespace f4m_1406d13a0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1406d13a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1406d13a0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1406d13a0

// @f4 0x1406d1450
namespace f4m_1406d1450 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d1450(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d1450

// @f4 0x1406d14a0
namespace f4m_1406d14a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d14a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d14a0

// @f4 0x1406d14f0
namespace f4m_1406d14f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406d14f0(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406d14f0

// @f4 0x1406d1550
namespace f4m_1406d1550 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406d1550(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406d1550

// @f4 0x1406d15a0
namespace f4m_1406d15a0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureEscort, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureEscort_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406d15a0

// @f4 0x1406d15f0
namespace f4m_1406d15f0 {
extern const unsigned char DAT_142cf34f8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_140010cf0(void* object);
extern "C" void FUN_141b0f450(unsigned char* buffer, unsigned* initState);
extern "C" void FUN_141b0f2e0(unsigned char* manager, void* object, bool release);

struct BGSProcedureEscort {
    const void* __vftable;
};

// src: PDB 1.10.155 BGSProcedureEscort::`scalar deleting destructor'
BGSProcedureEscort* FUN_1406d15f0(BGSProcedureEscort* object, int flags) {
    object->__vftable = DAT_142cf34f8;
    FUN_140010cf0(object);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1406d15f0

// @f4 0x1406d1650
namespace f4m_1406d1650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406d0190(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406d1650(void* apArg1, int apArg2)
{
    FUN_1406d0190(apArg1, apArg2);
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
}   // namespace f4m_1406d1650

// @f4 0x1406d16c0
namespace f4m_1406d16c0 {
// BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleActorBSUntypedPointerHandle215 {
    BSPointerHandleActorBSUntypedPointerHandle215(const BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPointerHandleActorBSUntypedPointerHandle215&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSPointerHandleActorBSUntypedPointerHandle215Array::Add(BSPointerHandleActorBSUntypedPointerHandle215&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleActorBSUntypedPointerHandle215));
    new (&static_cast<BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleActorBSUntypedPointerHandle215(static_cast<BSPointerHandleActorBSUntypedPointerHandle215&&>(item));
    return index;
}
}   // namespace f4m_1406d16c0

// @f4 0x1406d17e0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406d17e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406d17e0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406d17e0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406d1800
namespace f4m_1406d1800 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373cb80[];

uint8_t FUN_1406d1800(const void*, uint32_t index)
{
    return DAT_14373cb80[index].type;
}
}   // namespace f4m_1406d1800

// @f4 0x1406d1820
namespace f4m_1406d1820 {
// An object that hands out the pointer it keeps at offset 0.  src: reasoned from the field read
struct Holder
{
    void* value;   // 00
};

void* FUN_1406d1820(Holder* holder)
{
    return holder->value;
}
}   // namespace f4m_1406d1820

// @f4 0x1406d1830
namespace f4m_1406d1830 {
struct Inner_1406d1830
{
    uint8_t unk00[0x18];
    void* value; // 0x18
};

struct Object_1406d1830
{
    void* FUN_1406d1830() const;

    Inner_1406d1830* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1406d1830::FUN_1406d1830() const
{
    return inner->value;
}
}   // namespace f4m_1406d1830

// @f4 0x1406d1840
namespace f4m_1406d1840 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1406d1840(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406d1840

// @f4 0x1406d1850
namespace f4m_1406d1850 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373cb80[];

const char* FUN_1406d1850(const void*, uint32_t index)
{
    return DAT_14373cb80[index].name;
}
}   // namespace f4m_1406d1850

// @f4 0x1406d1870
namespace f4m_1406d1870 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_14373cb88[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_1406d1870(const void* object, uint32_t index)
{
    return DAT_14373cb88[index].name;
}
}   // namespace f4m_1406d1870

// @f4 0x1406d1890
namespace f4m_1406d1890 {
// FUN_1406d1890: calls virtual function 1 of the object in entry a_index of the table DAT_14373cb88.
// src: reasoned (name unknown)
class Inner_1406d1890 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406d1890 {
    Inner_1406d1890* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406d1890 DAT_14373cb88[];

struct Object_1406d1890 {
    uint64_t unk00;  // 00

    void FUN_1406d1890(uint32_t a_index);
};

void Object_1406d1890::FUN_1406d1890(uint32_t a_index)
{
    DAT_14373cb88[a_index].object->Unk01();
}
}   // namespace f4m_1406d1890

// @f4 0x1406d18b0
namespace f4m_1406d18b0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    float unk48;
};

float FUN_1406d18b0(C* self)
{
    return self->unk48;
}
}   // namespace f4m_1406d18b0

// @f4 0x1406d18c0
namespace f4m_1406d18c0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x90.
float FUN_1406d18c0(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x90);
}
}   // namespace f4m_1406d18c0

// @f4 0x1406d18d0
namespace f4m_1406d18d0 {
class BSFixedString;
extern BSFixedString DAT_145a030f0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes> {
public:
    virtual const BSFixedString& FUN_1406d18d0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::FUN_1406d18d0() const
{
    return DAT_145a030f0;
}
}   // namespace f4m_1406d18d0

// @f4 0x1406d18e0
namespace f4m_1406d18e0 {
class BSFixedString;
extern BSFixedString DAT_145a030f8;

class BGSProcedureEscortExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406d18e0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>::FUN_1406d18e0() const
{
    return DAT_145a030f8;
}
}   // namespace f4m_1406d18e0

// @f4 0x1406d18f0
namespace f4m_1406d18f0 {
// src: reasoned name

extern unsigned char DAT_145a030f0[];

void* FUN_1406d18f0()
{
    return DAT_145a030f0;
}
}   // namespace f4m_1406d18f0

// @f4 0x1406d1900
namespace f4m_1406d1900 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

void FUN_1406d1900(RefCounted* object)
{
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace f4m_1406d1900

// @f4 0x1406d1920
namespace f4m_1406d1920 {
void FUN_1406d1920(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xc0) = value;
}
}   // namespace f4m_1406d1920

// @f4 0x1406d1930
namespace f4m_1406d1930 {
// Sets the flags the object keeps at offset 0x18; no other part of the type is visible here.
void FUN_1406d1930(uint32_t* object, uint32_t flags)
{
    object[6] |= flags;
}
}   // namespace f4m_1406d1930

// @f4 0x1406d1960
namespace f4m_1406d1960 {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    void FUN_1406d1960(bool on);
};

// Turns flag 0x4 on or off.
void Flags::FUN_1406d1960(bool on)
{
    if (on)
        bits |= 0x4;
    else
        bits &= ~0x4;
}
}   // namespace f4m_1406d1960

// @f4 0x1406d1980
namespace f4m_1406d1980 {
void FUN_1406d1980(void *object, bool value) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xdc);
  if (value) {
    *flag |= 0x10;
  } else {
    *flag &= 0xef;
  }
}
}   // namespace f4m_1406d1980

// @f4 0x1406d19a0
namespace f4m_1406d19a0 {
// Stores a float through the pointer the caller passes in.
void FUN_1406d19a0(float* target, float value)
{
    *target = value;
}
}   // namespace f4m_1406d19a0

// @f4 0x1406d19e0
namespace f4m_1406d19e0 {
// Adds the bits the object keeps at offset 0x1c; no other part of the type is visible here.
void FUN_1406d19e0(uint8_t* object, uint8_t bits)
{
    object[0x1c] |= bits;
}
}   // namespace f4m_1406d19e0

// @f4 0x1406d19f0
namespace f4m_1406d19f0 {
// Stores the byte the object keeps at offset 0x1c; no other part of the type is visible here.
void FUN_1406d19f0(uint8_t* object, uint8_t value)
{
    object[0x1c] = value;
}
}   // namespace f4m_1406d19f0

// @f4 0x1406d1a00
namespace f4m_1406d1a00 {
struct Obj {
    char m_pad[0xdc];
    unsigned char m_value;
};

void FUN_1406d1a00(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1406d1a00

// @f4 0x1406d1a10
namespace f4m_1406d1a10 {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    void FUN_1406d1a10(bool on);
};

// Turns flag 0x8 on or off.
void Flags::FUN_1406d1a10(bool on)
{
    if (on)
        bits |= 0x8;
    else
        bits &= ~0x8;
}
}   // namespace f4m_1406d1a10

// @f4 0x1406d1a30
namespace f4m_1406d1a30 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask80(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x80;
    } else {
        fields[54] &= ~0x80;
    }
}
}   // namespace f4m_1406d1a30

// @f4 0x1406d1a50
namespace f4m_1406d1a50 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406d1a50(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406d1a50

// @f4 0x1406d1a70
namespace f4m_1406d1a70 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406d1a70(void **item);
};

bool HolderStub::FUN_1406d1a70(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406d1a70

// @f4 0x1406d1ab0
namespace f4m_1406d1ab0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406d1ab0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406d1ab0

// @f4 0x1406d1ac0
namespace f4m_1406d1ac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406d1ac0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406d1ac0

// @f4 0x1406d1b10
namespace f4m_1406d1b10 {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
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
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool FUN_1406d1b10(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406d1b10

// @f4 0x1406d1b60
namespace f4m_1406d1b60 {
// src: RTTI .?AVBGSProcedureFind@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFind {
public:
    virtual uint32_t FUN_1406d1b60();  // vtable slot 17
    virtual bool FUN_1406d3ac0();  // vtable slot 32
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFind::FUN_1406d1b60()
{
    return 6;
}
}   // namespace f4m_1406d1b60

// @f4 0x1406d1b70
namespace f4m_1406d1b70 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_1406c0780(unsigned __int64, Arg1*, unsigned int, unsigned __int64);

void FUN_1406d1b70(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1406c0780(auiArg0, apArg1, 0, apArg1->u8 + 8);
}
}   // namespace f4m_1406d1b70

// @f4 0x1406d1b90
namespace f4m_1406d1b90 {
struct Settings_1406d1b90
{
    char pad000[0x1e0];
    uint32_t count;
};

struct Source_1406d1b90
{
    char pad00[0x30];
    uint8_t blocked;
};

struct Result_1406d1b90
{
    char pad00[8];
    void* target;
    char pad10[4];
    uint8_t found;
};

struct Context_1406d1b90
{
    Source_1406d1b90* source;
    Result_1406d1b90* result;
};

extern Settings_1406d1b90* DAT_1458d0898;

class BGSProcedureBase_1406d1b90
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09(Context_1406d1b90* ctx);
    virtual void FUN_1406d1b90(Context_1406d1b90* ctx);
    virtual void Slot11();
    virtual void Slot12(Context_1406d1b90* ctx);
};

// src: RTTI (class name)
class BGSProcedureFind : public BGSProcedureBase_1406d1b90
{
public:
    virtual void FUN_1406d1b90(Context_1406d1b90* ctx);
};

void BGSProcedureFind::FUN_1406d1b90(Context_1406d1b90* ctx)
{
    Result_1406d1b90* result = ctx->result;
    bool empty = result->target == 0;
    Slot09(ctx);
    if (empty && DAT_1458d0898->count > 0 && !ctx->source->blocked)
    {
        result->found = 1;
        Slot12(ctx);
    }
}
}   // namespace f4m_1406d1b90

// @f4 0x1406d1c10
namespace f4m_1406d1c10 {
struct Cls_1406d1c10 {
    void* vtable;
};

extern "C" void FUN_1406d1c10(Cls_1406d1c10* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 8);
    void (*fn48)(Cls_1406d1c10*, void*) = reinterpret_cast<void (*)(Cls_1406d1c10*, void*)>(vtbl[9]);
    fn48(self, arg);
    void** argVtbl = *reinterpret_cast<void***>(arg);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(argVtbl) + 0x30) == 0) {
        *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x14) = 1;
        void** vtbl2 = *reinterpret_cast<void***>(self);
        void (*fn60)(Cls_1406d1c10*, void*) = reinterpret_cast<void (*)(Cls_1406d1c10*, void*)>(vtbl2[12]);
        fn60(self, arg);
    }
}
}   // namespace f4m_1406d1c10
