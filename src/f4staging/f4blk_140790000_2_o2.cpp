// src/f4staging/f4blk_140790000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140792010
namespace f4m_140792010 {
extern int DAT_145a07550;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140792010()
{
    if (DAT_145a07550 == 0)
    {
        FUN_141b10470(&DAT_145a07550, "PathingRequestFlee", 0, 0);
    }
    return DAT_145a07550;
}
}   // namespace f4m_140792010

// @f4 0x140792050
namespace f4m_140792050 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

struct Object
{
	char pad00[0x140];
	float f140;
};

void FUN_14077b680();

void FUN_140792050(Object* apThis, Arg1* apArg1)
{
	FUN_14077b680();
	apArg1->V1(apThis->f140);
}
}   // namespace f4m_140792050

// @f4 0x140792090
namespace f4m_140792090 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

struct Member140_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
};

void FUN_14077b690();

void FUN_140792090(Object* apThis, Arg1* apArg1)
{
	FUN_14077b690();
	apArg1->V1(&apThis->k140);
}
}   // namespace f4m_140792090

// @f4 0x1407920c0
namespace f4m_1407920c0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d008e0[];
extern const void* const DAT_142d00900[];

struct FixedString1407920c0 {
    const char* data;
};

struct FactoryManager1407920c0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1407920c0* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString1407920c0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1407920c0 {
    const void* const* vftable;

    AutoRegisterCreator1407920c0* FUN_1407920c0(const FixedString1407920c0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1407920c0* AutoRegisterCreator1407920c0::FUN_1407920c0(const FixedString1407920c0& name)
{
    vftable = DAT_142d008e0;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d00900;
    return this;
}
}   // namespace f4m_1407920c0

// @f4 0x140792110
namespace f4m_140792110 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlee;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140792110

// @f4 0x140792160
namespace f4m_140792160 {
extern const uint8_t DAT_142d008e0;
extern const uint8_t DAT_142d00920;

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
Factory* FUN_140792160(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d008e0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00920;
    return factory;
}
}   // namespace f4m_140792160

// @f4 0x140792280
namespace f4m_140792280 {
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
void* FUN_140792280(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140792280

// @f4 0x1407922d0
namespace f4m_1407922d0 {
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
void* FUN_1407922d0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1407922d0

// @f4 0x140792320
namespace f4m_140792320 {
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
void* FUN_140792320(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140792320

// @f4 0x140792370
namespace f4m_140792370 {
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
//   BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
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
}   // namespace f4m_140792370

// @f4 0x1407923c0
namespace f4m_1407923c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407923c0(void* apArg1, int apArg2)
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
}   // namespace f4m_1407923c0

// @f4 0x140792420
namespace f4m_140792420 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00878[];
void FUN_141b0f450(void*, void*);
void FUN_14077b570(Result1*);

Result1* FUN_140792420()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x148, 0, false));
	if (r1)
	{
	FUN_14077b570(r1);
	r1->u140 = 0x43000000;
	r1->pVtable = DAT_142d00878;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140792420

// @f4 0x140792490
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140792490 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140792490(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140792490
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407924b0
namespace f4m_1407924b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1407924b0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407924b0

// @f4 0x1407924d0
namespace f4m_1407924d0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1407924d0(void **item);
};

bool HolderStub::FUN_1407924d0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407924d0

// @f4 0x140792510
namespace f4m_140792510 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short uba;
	char padbc[0x84];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
	unsigned char u15c;
};

extern void* DAT_142d00958[];
void FUN_14077b570();

Object* FUN_140792510(Object* apThis)
{
	FUN_14077b570();
	apThis->pVtable = DAT_142d00958;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u150 = 0;
	apThis->u158 = 0;
	apThis->u15c = 0;
	apThis->uba = apThis->uba | 0x240;
	return apThis;
}
}   // namespace f4m_140792510

// @f4 0x140792570
namespace f4m_140792570 {
// Base pathing request: vtable pointer followed by reserved storage through 0x140.
struct PathingRequest {
    const unsigned char* vftable;  // 0x000
    char reserved[0x138];          // 0x008
};

// Fly request fields appended by the derived class.
struct PathingRequestFly : PathingRequest {
    unsigned int hRef;              // 0x140
    const void* pIdle;              // 0x148
    float fIdleTargetSpeed;         // 0x150
    float fHeightOffsetMin;         // 0x154
    float fHeightOffsetMax;         // 0x158
    bool bUseHeightOffset;          // 0x15c
};

extern const unsigned char DAT_142d00958[];
extern void FUN_14077b5c0(PathingRequestFly* dest, const PathingRequestFly* source);

// PathingRequestFly copy constructor  // src: PDB 1.10.155
PathingRequestFly* FUN_140792570(PathingRequestFly* dest, const PathingRequestFly* source)
{
    FUN_14077b5c0(dest, source);
    dest->vftable = DAT_142d00958;
    dest->hRef = source->hRef;
    dest->pIdle = source->pIdle;
    dest->fIdleTargetSpeed = source->fIdleTargetSpeed;
    dest->fHeightOffsetMin = source->fHeightOffsetMin;
    dest->fHeightOffsetMax = source->fHeightOffsetMax;
    dest->bUseHeightOffset = source->bUseHeightOffset;
    return dest;
}
}   // namespace f4m_140792570

// @f4 0x1407925f0
namespace f4m_1407925f0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_1407925f0(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_1407925f0

// @f4 0x140792620
namespace f4m_140792620 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned int u150;
	unsigned int u154;
	unsigned int u158;
	unsigned char u15c;
};

void FUN_1424c22b0();

void FUN_140792620(Object* apThis, Arg1* apArg1)
{
	apArg1->u140 = apThis->u140;
	apArg1->u148 = apThis->u148;
	apArg1->u150 = apThis->u150;
	apArg1->u15c = (unsigned char)apThis->u15c;
	apArg1->u154 = apThis->u154;
	apArg1->u158 = apThis->u158;
	FUN_1424c22b0();
}
}   // namespace f4m_140792620

// @f4 0x140792680
namespace f4m_140792680 {
extern int DAT_145a07568;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140792680()
{
    if (DAT_145a07568 == 0)
    {
        FUN_141b10470(&DAT_145a07568, "PathingRequestFly", 0, 0);
    }
    return DAT_145a07568;
}
}   // namespace f4m_140792680

// @f4 0x1407926c0
namespace f4m_1407926c0 {
extern int DAT_145a07568;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1407926c0()
{
    if (DAT_145a07568 == 0)
    {
        FUN_141b10470(&DAT_145a07568, "PathingRequestFly", 0, 0);
    }
    return DAT_145a07568;
}
}   // namespace f4m_1407926c0

// @f4 0x140792820
namespace f4m_140792820 {
class TESForm;
class TESObjectREFR;
class PathingRequestFly;

// A save-game stream as read here: slot 1 reads four bytes, slot 10 a bool, slot 12 a form id.
class PathingFlyStream {
public:
    virtual void Unk00();
    virtual void Read4(void* value);          // 1
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void ReadBool(bool* value);       // 10
    virtual void Unk11();
    virtual void ReadFormID(uint32_t* id);    // 12
};

extern uint32_t DAT_1438cce04;  // the invalid handle

void FUN_14077b690(PathingRequestFly* request, PathingFlyStream* stream);  // loads the base request
TESForm* FUN_140152c90(uint32_t formID);                                  // looks a form up by id
uint32_t* FUN_14000a8a0(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// The form as an actor (form type 0x41), or NULL.
inline TESObjectREFR* PathingFlyAsActor(TESForm* form)
{
    return reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x41 ? reinterpret_cast<TESObjectREFR*>(form) : NULL;
}

// src: RTTI .?AVPathingRequestFly@@, virtual function slot 4; the real name is not known yet.
// Loads the fly request: the base request, the actor to fly (kept as a handle), the furniture form (type 0x51) and
// four more values.
void FUN_140792820(PathingRequestFly* request, PathingFlyStream* stream)
{
    FUN_14077b690(request, stream);
    char* self = reinterpret_cast<char*>(request);
    bool hasActor = false;
    stream->ReadBool(&hasActor);
    if (hasActor) {
        uint32_t formID;
        stream->ReadFormID(&formID);
        TESForm* form = FUN_140152c90(formID);
        TESObjectREFR* actor = NULL;
        if (form) {
            actor = PathingFlyAsActor(form);
        }
        uint32_t handle;
        if (actor && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(actor) + 0x28) & 0x3FF) == 0) {
            handle = DAT_1438cce04;
        } else {
            uint32_t made;
            FUN_14000a8a0(&made, actor);
            handle = made;
        }
        *reinterpret_cast<uint32_t*>(self + 0x140) = handle;
    }
    bool hasFurniture = false;
    stream->ReadBool(&hasFurniture);
    if (hasFurniture) {
        uint32_t formID;
        stream->ReadFormID(&formID);
        TESForm* form = FUN_140152c90(formID);
        TESForm* furniture = NULL;
        if (form && reinterpret_cast<const uint8_t*>(form)[0x1A] == 0x51) {
            furniture = form;
        }
        *reinterpret_cast<TESForm**>(self + 0x148) = furniture;
    }
    stream->Read4(self + 0x150);
    stream->ReadBool(reinterpret_cast<bool*>(self + 0x15C));
    stream->Read4(self + 0x154);
    stream->Read4(self + 0x158);
}
}   // namespace f4m_140792820

// @f4 0x140792950
namespace f4m_140792950 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140792950(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140792950

// @f4 0x1407929d0
namespace f4m_1407929d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407929d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407929d0

// @f4 0x140792a60
namespace f4m_140792a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140792a60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140792a60

// @f4 0x140792ab0
namespace f4m_140792ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140792ab0(ManagedObject* const& object)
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
}   // namespace f4m_140792ab0

// @f4 0x140792b30
namespace f4m_140792b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140792b30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140792b30

// @f4 0x140792b50
namespace f4m_140792b50 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140792b50(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140792b50

// @f4 0x140792b80
namespace f4m_140792b80 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFly;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFly, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFly, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFly, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_140792b80

// @f4 0x140792bd0
namespace f4m_140792bd0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d009c0[];

struct Key140792bd0 {
    const void* data;
};

struct FactoryManager140792bd0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager140792bd0* FUN_14028a410();
// Register a creator under a key.
void FUN_14028ab10(void* factories, const Key140792bd0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory140792bd0 {
    const void* const* vftable;

    AutoRegisterFactory140792bd0* FUN_140792bd0(const Key140792bd0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory140792bd0* AutoRegisterFactory140792bd0::FUN_140792bd0(const Key140792bd0& key)
{
    vftable = DAT_142d009c0;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, key, self);
    return this;
}
}   // namespace f4m_140792bd0

// @f4 0x140792c20
namespace f4m_140792c20 {
extern const uint8_t DAT_142d009c0;
extern const uint8_t DAT_142d00a00;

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
Factory* FUN_140792c20(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d009c0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00a00;
    return factory;
}
}   // namespace f4m_140792c20

// @f4 0x140792d40
namespace f4m_140792d40 {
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
void* FUN_140792d40(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140792d40

// @f4 0x140792d90
namespace f4m_140792d90 {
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
void* FUN_140792d90(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140792d90

// @f4 0x140792de0
namespace f4m_140792de0 {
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
void* FUN_140792de0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140792de0

// @f4 0x140792e30
namespace f4m_140792e30 {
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
//   BSTDerivedCreator<PathingRequestFly, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFly_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140792e30

// @f4 0x140792e80
namespace f4m_140792e80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140792e80(void* apArg1, int apArg2)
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
}   // namespace f4m_140792e80

// @f4 0x140792ee0
namespace f4m_140792ee0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0xb2];
	unsigned short uba;
	char padbc[0x84];
	unsigned int u140;
	char pad144[0x4];
	unsigned __int64 u148;
	unsigned __int64 u150;
	unsigned int u158;
	unsigned char u15c;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d00958[];
void FUN_141b0f450(void*, void*);
void FUN_14077b570(Result1*);

Result1* FUN_140792ee0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x160, 0, false));
	if (r1)
	{
	FUN_14077b570(r1);
	r1->pVtable = DAT_142d00958;
	r1->u140 = 0;
	r1->u148 = 0;
	r1->u150 = 0;
	r1->u158 = 0;
	r1->u15c = 0;
	r1->uba = r1->uba | 0x240;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140792ee0

// @f4 0x140792f70
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140792f70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140792f70(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140792f70
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140792f90
namespace f4m_140792f90 {
struct Obj {
    char m_pad_0x0[0x148];
    void* m_value;
};

void* FUN_140792f90(Obj* self) { return self->m_value; }
}   // namespace f4m_140792f90

// @f4 0x140792fa0
namespace f4m_140792fa0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140792fa0(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140792fa0

// @f4 0x140792fb0
namespace f4m_140792fb0 {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    void FUN_140792fb0(bool on);
};

// Turns flag 0x40 on or off.
void Flags::FUN_140792fb0(bool on)
{
    if (on)
        bits |= 0x40;
    else
        bits &= ~0x40;
}
}   // namespace f4m_140792fb0

// @f4 0x140792fd0
namespace f4m_140792fd0 {
// FUN_140792fd0: sets or clears flag 0x200 of the 16-bit flags at +0xBA.
// src: reasoned (name unknown)
struct Object_140792fd0 {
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
    uint16_t unkB8;  // B8
    uint16_t flags;  // BA

    void FUN_140792fd0(bool a_set);
};

void Object_140792fd0::FUN_140792fd0(bool a_set)
{
    if (a_set) {
        flags |= 0x200;
    } else {
        flags &= ~0x200;
    }
}
}   // namespace f4m_140792fd0

// @f4 0x140792ff0
namespace f4m_140792ff0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140792ff0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140792ff0
