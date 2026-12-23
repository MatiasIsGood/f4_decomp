// src/f4staging/f4blk_140790000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1407971d0
namespace f4m_1407971d0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestLOS, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407971d0

// @f4 0x140797220
namespace f4m_140797220 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140797220

// @f4 0x140797270
namespace f4m_140797270 {
extern const uint8_t DAT_142d00ff0;
extern const uint8_t DAT_142d01030;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140797270(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00ff0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d01030;
    return factory;
}
}   // namespace f4m_140797270

// @f4 0x1407973f0
namespace f4m_1407973f0 {
// Stand-ins for the BSTArray destructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1407973f0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1407973f0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Reference-counted object (count at +0x80, virtual destructor first).
class Shared_1407973f0
{
public:
    virtual ~Shared_1407973f0();

    char pad08[0x80 - 0x8];
    uint32_t refCount;      // 0x80
};

template <class T>
class SmartPointer_1407973f0
{
public:
    ~SmartPointer_1407973f0() throw()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
            delete object;
    }

    T* pointer;
};

// Stand-in for the base class; its destructor is FUN_14077b5a0.
class Base_FUN_14077b5a0
{
public:
    ~Base_FUN_14077b5a0() throw();

    char pad000[0x140];
};

class Owner_FUN_1407973f0 : public Base_FUN_14077b5a0
{
public:
    ~Owner_FUN_1407973f0() throw();

    SmartPointer_1407973f0<Shared_1407973f0> shared;    // 0x140
    BSTArray_1407973f0<void*> items;                    // 0x148
};

Owner_FUN_1407973f0::~Owner_FUN_1407973f0() throw()
{
}
}   // namespace f4m_1407973f0

// @f4 0x140797470
namespace f4m_140797470 {
class ReferenceCountedObject
{
public:
    virtual ~ReferenceCountedObject();

    long& References()
    {
        const size_t referencesOffset = 0x80;
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referencesOffset);
    }
};

struct ObjectReference
{
    ReferenceCountedObject* object;

    ObjectReference& FUN_140797470(const ObjectReference& source);
};

ObjectReference& ObjectReference::FUN_140797470(const ObjectReference& source)
{
    ReferenceCountedObject* replacement = source.object;
    ReferenceCountedObject* previous = object;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->References());
        object = replacement;
        if (previous && _InterlockedDecrement(&previous->References()) == 0)
            delete previous;
    }
    return *this;
}
}   // namespace f4m_140797470

// @f4 0x1407974f0
namespace f4m_1407974f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407974f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_1407974f0

// @f4 0x140797540
namespace f4m_140797540 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140797540(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140797540

// @f4 0x140797590
namespace f4m_140797590 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140797590(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140797590

// @f4 0x1407975e0
namespace f4m_1407975e0 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestLOS_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1407975e0

// @f4 0x140797630
namespace f4m_140797630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407973f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140797630(void* apArg1, int apArg2)
{
    FUN_1407973f0(apArg1, apArg2);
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
}   // namespace f4m_140797630

// @f4 0x1407976b0
namespace f4m_1407976b0 {
class MemoryManager;
class PathingRequestLOS;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestLOS* FUN_140796c60(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestLOS, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestLOS* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestLOS* BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x178;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140796c60(storage);
    }
    return nullptr;
}
}   // namespace f4m_1407976b0

// @f4 0x140797710
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140797710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140797710(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140797710
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140797730
namespace f4m_140797730 {
// src: unknown; atomically increments a reference count kept at +0x80.
struct RefCountedAt80
{
    uint8_t data[0x80];
    long    refCount;   // +0x80
};

void FUN_140797730(RefCountedAt80* object)
{
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_140797730

// @f4 0x140797740
namespace f4m_140797740 {
// An object with a 32-bit field at 0x08; the words below it are not read here.
struct Word08Holder
{
    uint64_t unk00;
    uint32_t word08;   // 0x08
};

// Reads the object's 32-bit field at 0x08.
uint32_t FUN_140797740(Word08Holder* target)
{
    return target->word08;
}
}   // namespace f4m_140797740

// @f4 0x140797750
namespace f4m_140797750 {
// The visitor whose virtual slots are called for each field.  src: reasoned name
struct Visitor;

// The visitor's virtual table: slot 1 visits one field, slot 4 reports the
// element count.  src: reasoned name
struct VisitorVtable {
    void (*slot0)(Visitor*);                    // 0x00
    void (*visit)(Visitor*, int32_t*);          // 0x08
    void (*slot2)(Visitor*);                    // 0x10
    void (*slot3)(Visitor*);                    // 0x18
    void (*getCount)(Visitor*, int32_t*);       // 0x20
};

// The visitor object.  src: reasoned name
struct Visitor {
    VisitorVtable* vtable;  // 0x00
};

// One entry of the array: three 32-bit fields.  src: reasoned name
struct Entry {
    int32_t field0;  // 0x00
    int32_t field4;  // 0x04
    int32_t field8;  // 0x08
};

// The container whose first word points at the entry array.  src: reasoned name
struct Container {
    Entry* entries;  // 0x00
};

// Prepares the container for the reported number of entries.  src: traced callee
extern "C" void FUN_1402709b0(Container* container, uint32_t count);

// Visits all three fields of every entry.
// src: reasoned name
bool Visitor_VisitEntries(Visitor* visitor, Container* container)
{
    int32_t count;
    visitor->vtable->getCount(visitor, &count);
    FUN_1402709b0(container, (uint32_t)count);

    for (uint32_t i = 0; i < (uint32_t)count; ++i) {
        Entry* entry = &container->entries[i];
        visitor->vtable->visit(visitor, &entry->field0);
        visitor->vtable->visit(visitor, &entry->field4);
        visitor->vtable->visit(visitor, &entry->field8);
    }

    return true;
}
}   // namespace f4m_140797750

// @f4 0x140797810
namespace f4m_140797810 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140797810(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140797810(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140797810

// @f4 0x140797880
namespace f4m_140797880 {
// An element of the source data: three consecutive floats.
struct Vector3Data {
    float x;
    float y;
    float z;
};

// Stand-in for the source array: data pointer at 0x00, element count at 0x10.
struct SourceArray {
    const Vector3Data* data;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t count;
};

// Stand-in sink: virtual add(float) lives in vtable slot 1 (+0x08),
// reserve(uint32_t) lives in vtable slot 4 (+0x20).
class FloatSink {
public:
    virtual void slot00() = 0;
    virtual void add(float value) = 0;
    virtual void slot10() = 0;
    virtual void slot18() = 0;
    virtual void reserve(uint32_t count) = 0;
};

bool FUN_140797880(FloatSink* sink, const SourceArray* src) {
    uint32_t count = src->count;
    sink->reserve(count);
    if (count == 0)
        return true;
    for (uint32_t i = 0; i < count; ++i) {
        const Vector3Data& v = src->data[i];
        sink->add(v.x);
        sink->add(v.y);
        sink->add(v.z);
    }
    return true;
}
}   // namespace f4m_140797880

// @f4 0x140797970
namespace f4m_140797970 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};
extern void* DAT_142d01068[];
void FUN_14077b570(Object* apThis);

Object* FUN_140797970(Object* apThis)
{
	FUN_14077b570(apThis);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = 0x43000000;
	apThis->u144 = 0x45000000;
	apThis->u148 = 0x43000000;
	apThis->u14c = 0x45000000;
	return apThis;
}
}   // namespace f4m_140797970

// @f4 0x1407979c0
namespace f4m_1407979c0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void FUN_14077b5c0(Object* apThis, Source* apOther);
extern void* DAT_142d01068[];

Object* FUN_1407979c0(Object* apThis, Source* apOther)
{
	FUN_14077b5c0(apThis, apOther);
	apThis->pVtable = DAT_142d01068;
	apThis->u140 = apOther->u140;
	apThis->u144 = apOther->u144;
	apThis->u148 = apOther->u148;
	apThis->u14c = apOther->u14c;
	return apThis;
}
}   // namespace f4m_1407979c0

// @f4 0x140797a30
namespace f4m_140797a30 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140797a30(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140797a30

// @f4 0x140797a60
namespace f4m_140797a60 {
// The base of every pathing request (0x140 bytes; its fields are not known here).
struct PathingRequest
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	void* unk120;
	void* unk128;
	void* unk130;
	void* unk138;

	void FUN_1424c22b0(PathingRequest* a_target);
};

// A request for the best location near a target.
struct PathingRequestOptimalLocation : PathingRequest
{
	uint32_t unk140;  // 140
	uint32_t unk144;  // 144
	uint32_t unk148;  // 148
	uint32_t unk14C;  // 14C

	void FUN_140797a60(PathingRequestOptimalLocation* a_target);
};

// Copies the request into a_target (virtual slot 2): the base part through the base's copy, then this class's fields.
void PathingRequestOptimalLocation::FUN_140797a60(PathingRequestOptimalLocation* a_target)
{
	PathingRequest::FUN_1424c22b0(a_target);
	a_target->unk140 = unk140;
	a_target->unk144 = unk144;
	a_target->unk148 = unk148;
	a_target->unk14C = unk14C;
}
}   // namespace f4m_140797a60

// @f4 0x140797ac0
namespace f4m_140797ac0 {
extern int DAT_145a075f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140797ac0()
{
    if (DAT_145a075f8 == 0)
    {
        FUN_141b10470(&DAT_145a075f8, "PathingRequestOptimalLocation", 0, 0);
    }
    return DAT_145a075f8;
}
}   // namespace f4m_140797ac0

// @f4 0x140797b00
namespace f4m_140797b00 {
extern int DAT_145a075f8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140797b00()
{
    if (DAT_145a075f8 == 0)
    {
        FUN_141b10470(&DAT_145a075f8, "PathingRequestOptimalLocation", 0, 0);
    }
    return DAT_145a075f8;
}
}   // namespace f4m_140797b00

// @f4 0x140797b40
namespace f4m_140797b40 {
uint64_t FUN_14077b680();
class DispatchInterface140797b40_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_45 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140797b40_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_140797b40(uint64_t arg1, uint64_t arg2)
{
    FUN_14077b680();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797b40_23*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797b40_34*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x148);
    reinterpret_cast<DispatchInterface140797b40_45*>(arg2)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(arg1 + 0x14c);
    return reinterpret_cast<DispatchInterface140797b40_60*>(arg2)->Invoke(value12);
}
}   // namespace f4m_140797b40

// @f4 0x140797bb0
namespace f4m_140797bb0 {
uint64_t FUN_14077b690();
class DispatchInterface140797bb0_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140797bb0_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_140797bb0(uint64_t arg1, uint64_t arg2)
{
    FUN_14077b690();
    reinterpret_cast<DispatchInterface140797bb0_22*>(arg2)->Invoke(arg1 + 0x140);
    reinterpret_cast<DispatchInterface140797bb0_32*>(arg2)->Invoke(arg1 + 0x144);
    reinterpret_cast<DispatchInterface140797bb0_42*>(arg2)->Invoke(arg1 + 0x148);
    return reinterpret_cast<DispatchInterface140797bb0_5c*>(arg2)->Invoke(arg1 + 0x14c);
}
}   // namespace f4m_140797bb0

// @f4 0x140797c10
namespace f4m_140797c10 {
struct PathingFactoryDispatch;
struct PathingFactoryTable;
struct OptimalLocationFactory;

struct PathingFactoryManager {
    void* dispatch;

    PathingFactoryTable& GetTable() {
        return *reinterpret_cast<PathingFactoryTable*>(this + 1);
    }
};

extern const PathingFactoryDispatch DAT_142d010d0;
extern const PathingFactoryDispatch DAT_142d010f0;
extern PathingFactoryManager* FUN_14028a410();
extern void FUN_14028ab10(PathingFactoryTable* table, const uint32_t& key,
                        OptimalLocationFactory* const& factory);

struct OptimalLocationFactory {
    const PathingFactoryDispatch* dispatch;

    OptimalLocationFactory* FUN_140797c10(const uint32_t& key);
};

OptimalLocationFactory* OptimalLocationFactory::FUN_140797c10(const uint32_t& key) {
    dispatch = &DAT_142d010d0;
    OptimalLocationFactory* registeredFactory = this;
    FUN_14028ab10(&FUN_14028a410()->GetTable(), key, registeredFactory);
    dispatch = &DAT_142d010f0;
    return this;
}
}   // namespace f4m_140797c10

// @f4 0x140797c60
namespace f4m_140797c60 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestOptimalLocation;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140797c60

// @f4 0x140797cb0
namespace f4m_140797cb0 {
extern const uint8_t DAT_142d010d0;
extern const uint8_t DAT_142d01110;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140797cb0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d010d0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d01110;
    return factory;
}
}   // namespace f4m_140797cb0

// @f4 0x140797dc0
namespace f4m_140797dc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140797dc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140797dc0

// @f4 0x140797e10
namespace f4m_140797e10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140797e10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140797e10

// @f4 0x140797e60
namespace f4m_140797e60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140797e60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140797e60

// @f4 0x140797eb0
namespace f4m_140797eb0 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestOptimalLocation, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestOptimalLocation_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140797eb0

// @f4 0x140797f00
namespace f4m_140797f00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140797f00(void* apArg1, int apArg2)
{
    FUN_14077b5a0(apArg1, apArg2);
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
}   // namespace f4m_140797f00

// @f4 0x140797f60
namespace f4m_140797f60 {
extern uint8_t DAT_142d01068[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_14077b570(uint64_t);

uint64_t * FUN_140797f60(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x150),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_14077b570((uint64_t)(destination1));
    *(uint32_t *)(destination1 + 0x28) = 0x43000000;
    *destination1 = (uint64_t)DAT_142d01068;
    *(uint32_t *)((int64_t)destination1 + 0x144) = 0x45000000;
    *(uint32_t *)(destination1 + 0x29) = 0x43000000;
    *(uint32_t *)((int64_t)destination1 + 0x14c) = 0x45000000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_140797f60

// @f4 0x140797ff0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140797ff0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140797ff0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140797ff0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
