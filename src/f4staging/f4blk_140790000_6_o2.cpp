// src/f4staging/f4blk_140790000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140796010
namespace f4m_140796010 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x158];
	unsigned __int64 u160;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00cd8[];
void FUN_141b0f450(void*, void*);
void FUN_140792510(Result1*);

Result1* FUN_140796010()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x168, 0, false));
	if (r1)
	{
	FUN_140792510(r1);
	r1->u160 = 0;
	r1->pVtable = DAT_142d00cd8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796010

// @f4 0x140796080
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140796080 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140796080(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140796080
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407960a0
namespace f4m_1407960a0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void FUN_140792510(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1407960a0(VtableObject* object)
{
    FUN_140792510(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960a0

// @f4 0x1407960d0
namespace f4m_1407960d0 {
extern char DAT_142d00db8;

struct VtableObject {
    void* vtable;
};

void FUN_140792570(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1407960d0(VtableObject* object)
{
    FUN_140792570(object);
    object->vtable = &DAT_142d00db8;
    return object;
}
}   // namespace f4m_1407960d0

// @f4 0x140796100
namespace f4m_140796100 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140796100(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796100

// @f4 0x140796130
namespace f4m_140796130 {
void FUN_140792620();

void FUN_140796130(void)
{
    FUN_140792620();
    return;
}
}   // namespace f4m_140796130

// @f4 0x140796140
namespace f4m_140796140 {
extern int DAT_145a075c8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796140()
{
    if (DAT_145a075c8 == 0)
    {
        FUN_141b10470(&DAT_145a075c8, "PathingRequestFlyTakeOff", 0, 0);
    }
    return DAT_145a075c8;
}
}   // namespace f4m_140796140

// @f4 0x140796180
namespace f4m_140796180 {
extern int DAT_145a075c8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796180()
{
    if (DAT_145a075c8 == 0)
    {
        FUN_141b10470(&DAT_145a075c8, "PathingRequestFlyTakeOff", 0, 0);
    }
    return DAT_145a075c8;
}
}   // namespace f4m_140796180

// @f4 0x1407961c0
namespace f4m_1407961c0 {
void FUN_140792700();

void FUN_1407961c0(void)
{
    FUN_140792700();
    return;
}
}   // namespace f4m_1407961c0

// @f4 0x1407961d0
namespace f4m_1407961d0 {
void FUN_140792820();

void FUN_1407961d0(void)
{
    FUN_140792820();
    return;
}
}   // namespace f4m_1407961d0

// @f4 0x1407961e0
namespace f4m_1407961e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407961e0

// @f4 0x140796230
namespace f4m_140796230 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140796230

// @f4 0x140796280
namespace f4m_140796280 {
struct PathRequestCreator
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    PathRequestCreator* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FactoryEntry* endOfChain;
    FactoryEntry inlineEntries[64];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t field00;
    FactoryTable table;
};

struct InsertionPolicy {};

extern const void* const DAT_142d00e20[];
extern const void* const DAT_142d00e60[];

FactoryManager* FUN_14028a410();
void FUN_141b107a0(uint32_t* hash, uint32_t typeId, uint32_t seed);
bool FUN_140288f90(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* typeId, PathRequestCreator* const* creator,
                   const InsertionPolicy* policy);
void FUN_14028a6d0(FactoryTable* table);

PathRequestCreator* FUN_140796280(PathRequestCreator* factory, uint32_t typeId)
{
    factory->dispatch = DAT_142d00e20;
    PathRequestCreator* creator = factory;
    const uint32_t requestedType = typeId;
    FactoryTable& table = FUN_14028a410()->table;

    uint32_t computedHash;
    FUN_141b107a0(&computedHash, requestedType, 0);
    const uint32_t hash = computedHash;
    InsertionPolicy policy;
    while (!FUN_140288f90(&table, table.entries, hash, &typeId, &creator, &policy))
        FUN_14028a6d0(&table);

    factory->dispatch = DAT_142d00e60;
    return factory;
}
}   // namespace f4m_140796280

// @f4 0x1407963a0
namespace f4m_1407963a0 {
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
void* FUN_1407963a0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407963a0

// @f4 0x1407963f0
namespace f4m_1407963f0 {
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
void* FUN_1407963f0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407963f0

// @f4 0x140796440
namespace f4m_140796440 {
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
void* FUN_140796440(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140796440

// @f4 0x140796490
namespace f4m_140796490 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140796490

// @f4 0x1407964e0
namespace f4m_1407964e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407964e0(void* apArg1, int apArg2)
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
}   // namespace f4m_1407964e0

// @f4 0x140796540
namespace f4m_140796540 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00db8[];
void FUN_141b0f450(void*, void*);
void FUN_140792510(Result1*);

Result1* FUN_140796540()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x160, 0, false));
	if (r1)
	{
	FUN_140792510(r1);
	r1->pVtable = DAT_142d00db8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140796540

// @f4 0x1407965b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_1407965b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_1407965b0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_1407965b0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407965d0
namespace f4m_1407965d0 {
extern const void* const DAT_142d00ea8[];

struct RequestPart_1407965d0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
};

struct HideRequestState_1407965d0
{
    const void* const* vtable;       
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
    uint16_t unk80;                  
    uint8_t flags;                   
    uint8_t unk83;                   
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
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    RequestPart_1407965d0 part;      
    uint32_t value;                  
};

void FUN_14077b570(HideRequestState_1407965d0* object);
void FUN_142488da0(RequestPart_1407965d0* part);

HideRequestState_1407965d0* FUN_1407965d0(HideRequestState_1407965d0* object)
{
    FUN_14077b570(object);
    object->vtable = DAT_142d00ea8;
    FUN_142488da0(&object->part);
    uint32_t* valueSlot = &object->value;
    *valueSlot = 0x43000000;
    object->flags |= 2;
    return object;
}
}   // namespace f4m_1407965d0

// @f4 0x140796620
namespace f4m_140796620 {
// Stand-in for the PathingRequest base copy constructor (FUN_14077b5c0).
class PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestBase_FUN_14077b5c0(const PathingRequestBase_FUN_14077b5c0& other) throw();
    virtual void Dummy0();

    char pad08[0x82 - 8];
    uint8_t flags;                  // 0x82
    char pad83[0x140 - 0x83];
};

struct PathingLocation_FUN_142488da0
{
    PathingLocation_FUN_142488da0() throw();
    char data[0x30];
};

void FUN_1424891f0(PathingLocation_FUN_142488da0* dst, const PathingLocation_FUN_142488da0& src) throw();

class PathingRequestHide : public PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestHide(const PathingRequestHide& other);
    virtual void Dummy1();

    PathingLocation_FUN_142488da0 location;     // 0x140
    uint32_t extra;                             // 0x170
};

PathingRequestHide::PathingRequestHide(const PathingRequestHide& other)
    : PathingRequestBase_FUN_14077b5c0(other)
{
    FUN_1424891f0(&location, other.location);
    uint32_t* p = &extra;
    *p = other.extra;
    flags |= 2;
}
}   // namespace f4m_140796620

// @f4 0x140796690
namespace f4m_140796690 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140796690(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796690

// @f4 0x1407966c0
namespace f4m_1407966c0 {
struct Object;
struct Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	unsigned int u170;
};

struct Member140_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x140];
	Member140_Arg1 k140;
	unsigned int u170;
};

void FUN_1424c22b0();
void FUN_1424891f0(void*, void*);

void FUN_1407966c0(Object* apThis, Arg1* apArg1)
{
	FUN_1424c22b0();
	FUN_1424891f0(&apArg1->k140, &apThis->k140);
	unsigned int v0 = apThis->u170;
	apArg1->u170 = v0;
}
}   // namespace f4m_1407966c0

// @f4 0x140796710
namespace f4m_140796710 {
extern int DAT_145a075d8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796710()
{
    if (DAT_145a075d8 == 0)
    {
        FUN_141b10470(&DAT_145a075d8, "PathingRequestHide", 0, 0);
    }
    return DAT_145a075d8;
}
}   // namespace f4m_140796710

// @f4 0x140796750
namespace f4m_140796750 {
extern int DAT_145a075d8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796750()
{
    if (DAT_145a075d8 == 0)
    {
        FUN_141b10470(&DAT_145a075d8, "PathingRequestHide", 0, 0);
    }
    return DAT_145a075d8;
}
}   // namespace f4m_140796750

// @f4 0x140796790
namespace f4m_140796790 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	float f170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

void FUN_14077b680();
void FUN_14248b260(void*, Arg1*);

void FUN_140796790(Object* apThis, Arg1* apArg1)
{
	FUN_14077b680();
	FUN_14248b260(&apThis->k140, apArg1);
	apArg1->V1(apThis->f170);
}
}   // namespace f4m_140796790

// @f4 0x1407967e0
namespace f4m_1407967e0 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member170_Object k170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

void FUN_14077b690();
void FUN_14248b130(void*, Arg1*);

void FUN_1407967e0(Object* apThis, Arg1* apArg1)
{
	FUN_14077b690();
	FUN_14248b130(&apThis->k140, apArg1);
	apArg1->V1(&apThis->k170);
}
}   // namespace f4m_1407967e0

// @f4 0x140796820
namespace f4m_140796820 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d00f10[];
extern const void* const DAT_142d00f30[];

struct FixedString140796820 {
    const char* data;
};

struct FactoryManager140796820 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140796820* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString140796820& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140796820 {
    const void* const* vftable;

    AutoRegisterCreator140796820* FUN_140796820(const FixedString140796820& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140796820* AutoRegisterCreator140796820::FUN_140796820(const FixedString140796820& name)
{
    vftable = DAT_142d00f10;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d00f30;
    return this;
}
}   // namespace f4m_140796820

// @f4 0x140796870
namespace f4m_140796870 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestHide;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140796870

// @f4 0x1407968c0
namespace f4m_1407968c0 {
extern const uint8_t DAT_142d00f10;
extern const uint8_t DAT_142d00f50;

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
Factory* FUN_1407968c0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00f10;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00f50;
    return factory;
}
}   // namespace f4m_1407968c0

// @f4 0x1407969d0
namespace f4m_1407969d0 {
// FUN_1407969d0: runs FUN_1424891c0 on its part at +0x140, then FUN_14077b5a0 on itself.
// src: reasoned (name unknown)
struct Inner_1407969d0 {
    uint64_t unk00;  // 00

    void FUN_1424891c0();
};

struct Object_1407969d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Inner_1407969d0 part;  // 140

    void FUN_14077b5a0();
    void FUN_1407969d0();
};

void Object_1407969d0::FUN_1407969d0()
{
    part.FUN_1424891c0();
    FUN_14077b5a0();
}
}   // namespace f4m_1407969d0

// @f4 0x140796a00
namespace f4m_140796a00 {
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
//   AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestHide_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140796a00

// @f4 0x140796a50
namespace f4m_140796a50 {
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
void* FUN_140796a50(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140796a50

// @f4 0x140796aa0
namespace f4m_140796aa0 {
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
void* FUN_140796aa0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140796aa0

// @f4 0x140796af0
namespace f4m_140796af0 {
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
void* FUN_140796af0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140796af0

// @f4 0x140796b40
namespace f4m_140796b40 {
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_140796b40(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424891c0(p + 0x140);
    FUN_14077b5a0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140796b40

// @f4 0x140796bb0
namespace f4m_140796bb0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

struct BSPathingLocation {
    float location[3];
    const void* navMesh;
    void* cell;
    void* worldSpace;
    unsigned short triangle;
    unsigned char flags, state;
    void SetUnused() { flags |= 2; }
};

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    unsigned refCount;
    BSPathingLocation origin;
    unsigned char originParameters[0x18];
    BSPathingLocation destination;
    unsigned char requestParameters[0xb8];
};

class PathingRequest;
extern void FUN_14077b570(PathingRequest*) throw();
extern void FUN_142488da0(BSPathingLocation*) throw();

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    PathingRequest() { FUN_14077b570(this); }
};

class PathingRequestHide : public PathingRequest {
    BSPathingLocation ThreatLocation;
    float fMinHideDistance;
public:
    PathingRequestHide() {
        FUN_142488da0(&ThreatLocation);
        fMinHideDistance = 128.0f;
        destination.SetUnused();
    }
    virtual ~PathingRequestHide();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x140796bb0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingRequest* BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Create() const;
}   // namespace f4m_140796bb0

// @f4 0x140796c30
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140796c30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140796c30(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140796c30
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140796c50
namespace f4m_140796c50 {
struct Obj { char m_pad[1]; };
Obj* FUN_140796c50(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140796c50

// @f4 0x140796cd0
namespace f4m_140796cd0 {
struct BSPathingLOSGridMap
{
    uint8_t reserved0[0x80];
    long refCount;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathingRequestLOS
{
    void* vftable;
    uint8_t reserved0[0x138];
    BSPathingLOSGridMap* spLOSGridMap;
    ArrayStorage IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;

    PathingRequestLOS* FUN_140796cd0(const PathingRequestLOS& aRequest);
};

extern unsigned char DAT_142d00f88[];

extern "C" {
void FUN_14077b5c0(PathingRequestLOS*, const PathingRequestLOS*);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
bool FUN_140797050(const void*, void*);
}

PathingRequestLOS* PathingRequestLOS::FUN_140796cd0(const PathingRequestLOS& aRequest)
{
    FUN_14077b5c0(this, &aRequest);
    this->vftable = DAT_142d00f88;
    this->spLOSGridMap = aRequest.spLOSGridMap;
    if (aRequest.spLOSGridMap != 0)
        _InterlockedIncrement(&aRequest.spLOSGridMap->refCount);
    FUN_141b10fd0(&this->IgnoreLocations.allocator);
    FUN_141b10d00(&this->IgnoreLocations.base);
    this->fIgnoreLocationRadius = aRequest.fIgnoreLocationRadius;
    FUN_140797050(&aRequest.IgnoreLocations, &this->IgnoreLocations);

    __m128 v0 = _mm_load_ss(&aRequest.SearchCenter.x);
    __m128 v1 = _mm_load_ss(&aRequest.SearchCenter.y);
    __m128 v2 = _mm_load_ss(&aRequest.SearchCenter.z);
    __m128 v3 = _mm_load_ss(&aRequest.fSearchCenterRadius);
    _mm_store_ss(&this->SearchCenter.x, v0);
    _mm_store_ss(&this->SearchCenter.y, v1);
    _mm_store_ss(&this->SearchCenter.z, v2);
    _mm_store_ss(&this->fSearchCenterRadius, v3);
    return this;
}
}   // namespace f4m_140796cd0

// @f4 0x140796db0
namespace f4m_140796db0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140796db0(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796db0

// @f4 0x140796de0
namespace f4m_140796de0 {
struct RefTarget_140796de0
{
    virtual void unk00(uint32_t flags) = 0;  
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
    long refCount;                              
};

struct SubObject_140796de0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
};

struct FloatGroup_140796de0
{
    float x;  
    float y;  
    float z;  
    float w;  
};

struct State_140796de0
{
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
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    uint64_t unkc0;    
    uint64_t unkc8;    
    uint64_t unkd0;    
    uint64_t unkd8;    
    uint64_t unke0;    
    uint64_t unke8;    
    uint64_t unkf0;    
    uint64_t unkf8;    
    uint64_t unk100;   
    uint64_t unk108;   
    uint64_t unk110;   
    uint64_t unk118;   
    uint64_t unk120;   
    uint64_t unk128;   
    uint64_t unk130;   
    uint64_t unk138;   
    RefTarget_140796de0* refObject;  
    SubObject_140796de0 subObject;   
    uint32_t unk160;                 
    FloatGroup_140796de0 floatGroup; 
};

void FUN_1424c22b0(State_140796de0* source, State_140796de0* destination);
void FUN_140797050(SubObject_140796de0* source, SubObject_140796de0* destination);

void FUN_140796de0(State_140796de0* source, State_140796de0* destination)
{
    FUN_1424c22b0(source, destination);

    RefTarget_140796de0* incoming = source->refObject;
    RefTarget_140796de0* previous = destination->refObject;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        destination->refObject = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    FUN_140797050(&source->subObject, &destination->subObject);

    destination->unk160 = source->unk160;

    __m128 f0 = _mm_load_ss(&source->floatGroup.x);
    __m128 f1 = _mm_load_ss(&source->floatGroup.y);
    __m128 f2 = _mm_load_ss(&source->floatGroup.z);
    __m128 f3 = _mm_load_ss(&source->floatGroup.w);
    _mm_store_ss(&destination->floatGroup.x, f0);
    _mm_store_ss(&destination->floatGroup.y, f1);
    _mm_store_ss(&destination->floatGroup.z, f2);
    _mm_store_ss(&destination->floatGroup.w, f3);
}
}   // namespace f4m_140796de0

// @f4 0x140796eb0
namespace f4m_140796eb0 {
extern int DAT_145a075e8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796eb0()
{
    if (DAT_145a075e8 == 0)
    {
        FUN_141b10470(&DAT_145a075e8, "PathingRequestLOS", 0, 0);
    }
    return DAT_145a075e8;
}
}   // namespace f4m_140796eb0

// @f4 0x140796ef0
namespace f4m_140796ef0 {
extern int DAT_145a075e8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140796ef0()
{
    if (DAT_145a075e8 == 0)
    {
        FUN_141b10470(&DAT_145a075e8, "PathingRequestLOS", 0, 0);
    }
    return DAT_145a075e8;
}
}   // namespace f4m_140796ef0

// @f4 0x140796f30
namespace f4m_140796f30 {
uint64_t FUN_14077b680();
uint64_t FUN_140797880(uint64_t, uint64_t);
class DispatchInterface140796f30_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_65 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface140796f30_80 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_140796f30(uint64_t arg1, uint64_t arg2)
{
    FUN_14077b680();
    FUN_140797880(arg2, arg1 + 0x148);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x160);
    reinterpret_cast<DispatchInterface140796f30_32*>(arg2)->Invoke(value4);
    const float value7 = *reinterpret_cast<const float*>(arg1 + 0x164);
    reinterpret_cast<DispatchInterface140796f30_43*>(arg2)->Invoke(value7);
    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x168);
    reinterpret_cast<DispatchInterface140796f30_54*>(arg2)->Invoke(value10);
    const float value13 = *reinterpret_cast<const float*>(arg1 + 0x16c);
    reinterpret_cast<DispatchInterface140796f30_65*>(arg2)->Invoke(value13);
    const float value16 = *reinterpret_cast<const float*>(arg1 + 0x170);
    return reinterpret_cast<DispatchInterface140796f30_80*>(arg2)->Invoke(value16);
}
}   // namespace f4m_140796f30

// @f4 0x140796fc0
namespace f4m_140796fc0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual bool Read(float& arValue);

    void ReadPoint(NiPoint3& arPoint) {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

class BSPathingLOSGridMap;

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

class PathingRequest {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Read(BSPathingStreamRead& arStream);

    uint8_t pad08[0x138];
};

class PathingRequestLOS : public PathingRequest {
public:
    virtual void Read(BSPathingStreamRead& arStream);

    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;
};

extern "C" void FUN_14077b690(PathingRequest* self, BSPathingStreamRead& arStream);
extern "C" bool FUN_140797750(BSPathingStreamRead& arStream, BSTArray<NiPoint3, BSTArrayHeapAllocator>& arr);

// src: PC_PDB_2019 0x140796fc0
void PathingRequestLOS::Read(BSPathingStreamRead& arStream) {
    FUN_14077b690(this, arStream);
    FUN_140797750(arStream, IgnoreLocations);
    arStream.Read(fIgnoreLocationRadius);
    arStream.ReadPoint(SearchCenter);
    arStream.Read(fSearchCenterRadius);
}
}   // namespace f4m_140796fc0
