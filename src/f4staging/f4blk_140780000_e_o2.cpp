// src/f4staging/f4blk_140780000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14078e500
namespace f4m_14078e500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_14251a5e0(void* object);

// src: RTTI (NavMeshSearchSLPoint, vtable slot 0 is its scalar deleting destructor)
class NavMeshSearchSLPoint
{
public:
	virtual ~NavMeshSearchSLPoint() { FUN_14251a5e0(this); }

	void* FUN_14078e500(unsigned int flags);
};

void* NavMeshSearchSLPoint::FUN_14078e500(unsigned int flags)
{
	this->NavMeshSearchSLPoint::~NavMeshSearchSLPoint();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14078e500

// @f4 0x14078e5e0
namespace f4m_14078e5e0 {
class IValidateGoalFunctor;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : _ptr(0) {}

    T* _ptr;
};

// src: PC_PDB_2019 0x142488da0
class BSPathingLocation
{
public:
    BSPathingLocation();

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint16_t unk28;             // 28
    uint8_t unk2A_0 : 1;        // 2A
    uint8_t bPreferred : 1;
    uint8_t unk2A_2 : 6;
    uint8_t unk2B;              // 2B
    uint32_t unk2C;             // 2C
};

// src: PC_PDB_2019 0x14077b570
class PathingRequest
{
public:
    PathingRequest();
    virtual void Unk00();

    uint8_t unk08[0x7A];        // 08
    uint8_t unk82_0 : 1;        // 82
    uint8_t bClosePoint : 1;
    uint8_t unk82_2 : 6;
    uint8_t unk83[0xBD];        // 83
};

class PathingRequestClosePoint : public PathingRequest
{
public:
    PathingRequestClosePoint();
    virtual void Unk00();

    BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc;  // 140
    BSPathingLocation MinDistLoc;                           // 148
    float fMinDistance;                                     // 178
    float fMaxDistance;                                     // 17C
    bool bPreferredTrisOnly;                                // 180
    bool NonPreferredTrisOnly;                              // 181
    bool bStochastic;                                       // 182
    bool bSucceeded;                                        // 183
};

// src: PC_PDB_2019 0x14078e5e0
PathingRequestClosePoint::PathingRequestClosePoint() :
    fMinDistance(128.0f),
    fMaxDistance(2048.0f),
    bPreferredTrisOnly(false),
    NonPreferredTrisOnly(false),
    bStochastic(false),
    bSucceeded(false)
{
    BSPathingLocation* location = &MinDistLoc;
    location->bPreferred = 1;
    PathingRequest* request = this;
    request->bClosePoint = 1;
}
}   // namespace f4m_14078e5e0

// @f4 0x14078e650
namespace f4m_14078e650 {
extern "C" void FUN_14077b5c0(void* self, void* other);
extern "C" void FUN_142488de0(void* dst, void* src);
extern "C" void* DAT_142d00438;

struct RefCounted_14078e650 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_14078e650 {
    uint8_t unk00[0x140];
    void* unk140;
    uint8_t unk148[0x30];
    uint32_t unk178;
    uint32_t unk17c;
    uint8_t unk180;
    uint8_t unk181;
    uint8_t unk182;
    uint8_t unk183;
};

extern "C" Cls_14078e650* FUN_14078e650(Cls_14078e650* self, Cls_14078e650* other)
{
    FUN_14077b5c0(self, other);
    *reinterpret_cast<void**>(self) = &DAT_142d00438;
    self->unk140 = other->unk140;
    void* rax = other->unk140;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_14078e650*>(rax)->refCount);
    }
    FUN_142488de0(&self->unk148, &other->unk148);
    self->unk178 = other->unk178;
    self->unk17c = other->unk17c;
    self->unk180 = other->unk180;
    self->unk181 = other->unk181;
    self->unk182 = other->unk182;
    self->unk183 = other->unk183;
    return self;
}
}   // namespace f4m_14078e650

// @f4 0x14078e700
namespace f4m_14078e700 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
struct NiPointer {
    __forceinline NiPointer& operator=(const NiPointer& rhs) {
        T* other = rhs.object;
        T* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && !_InterlockedDecrement(&old->refCount)) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct AnimState {
    void FUN_1424891f0(const AnimState& other);

    uint8_t data[0x30];
};

struct GraphBase {
    void FUN_1424c22b0(GraphBase* target);

    uint8_t unk00[0x140];
};

struct GraphData : GraphBase {
    void FUN_14078e700(GraphData* target);

    __forceinline void SetFirst(bool value) {
        first = value;
        if (value) {
            second = false;
        }
    }
    __forceinline void SetSecond(bool value) {
        second = value;
        if (value) {
            first = false;
        }
    }

    NiPointer<NiRefObject> graph;
    AnimState state;
    uint32_t value178;
    uint32_t value17c;
    bool first;
    bool second;
    bool flag182;
    bool flag183;
};

// Copies this graph's data into another.
void GraphData::FUN_14078e700(GraphData* target) {
    FUN_1424c22b0(target);
    target->graph = graph;
    target->state.FUN_1424891f0(state);
    target->value178 = value178;
    target->value17c = value17c;
    target->SetFirst(first);
    target->SetSecond(second);
    target->flag182 = flag182;
    target->flag183 = flag183;
}
}   // namespace f4m_14078e700

// @f4 0x14078e7e0
namespace f4m_14078e7e0 {
class FUN_14078e7e0_Check
{
public:
    virtual void Unk00();
    virtual bool Passes(); // 0x08
};

// Reasoned: the check at 0x140 (true without one).
struct FUN_14078e7e0_Owner
{
    bool FUN_14078e7e0();

    uint8_t               unk000[0x140];
    FUN_14078e7e0_Check* check; // 0x140
};

bool FUN_14078e7e0_Owner::FUN_14078e7e0()
{
    if (check)
        return check->Passes();
    return true;
}
}   // namespace f4m_14078e7e0

// @f4 0x14078e800
namespace f4m_14078e800 {
extern int DAT_145a074c0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14078e800()
{
    if (DAT_145a074c0 == 0)
    {
        FUN_141b10470(&DAT_145a074c0, "PathingRequestClosePoint", 0, 0);
    }
    return DAT_145a074c0;
}
}   // namespace f4m_14078e800

// @f4 0x14078e840
namespace f4m_14078e840 {
extern int DAT_145a074c0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14078e840()
{
    if (DAT_145a074c0 == 0)
    {
        FUN_141b10470(&DAT_145a074c0, "PathingRequestClosePoint", 0, 0);
    }
    return DAT_145a074c0;
}
}   // namespace f4m_14078e840

// @f4 0x14078e880
namespace f4m_14078e880 {
uint64_t FUN_14077b680();
class DispatchInterface14078e880_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface14078e880_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface14078e880_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14078e880_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_14248b260(uint64_t, uint64_t);
class DispatchInterface14078e880_73 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14078e880_8d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_14078e880(uint64_t arg1, uint64_t arg2)
{
    FUN_14077b680();
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x178);
    reinterpret_cast<DispatchInterface14078e880_23*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x17c);
    reinterpret_cast<DispatchInterface14078e880_34*>(arg2)->Invoke(value6);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x180);
    reinterpret_cast<DispatchInterface14078e880_44*>(arg2)->Invoke(static_cast<uint32_t>(value9));
    const uint8_t value12 = *reinterpret_cast<const uint8_t*>(arg1 + 0x181);
    reinterpret_cast<DispatchInterface14078e880_54*>(arg2)->Invoke(static_cast<uint32_t>(value12));
    FUN_14248b260(arg1 + 0x148, arg2);
    const uint8_t value16 = *reinterpret_cast<const uint8_t*>(arg1 + 0x182);
    reinterpret_cast<DispatchInterface14078e880_73*>(arg2)->Invoke(static_cast<uint32_t>(value16));
    const uint8_t value19 = *reinterpret_cast<const uint8_t*>(arg1 + 0x183);
    return reinterpret_cast<DispatchInterface14078e880_8d*>(arg2)->Invoke(static_cast<uint32_t>(value19));
}
}   // namespace f4m_14078e880

// @f4 0x14078e920
namespace f4m_14078e920 {
class Arg1;
struct Object;
class Type2_140;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(void*);
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x4];
};

struct Member17c_Object
{
	char data[0x4];
};

struct Member180_Object
{
	char data[0x1];
};

struct Member181_Object
{
	char data[0x1];
};

struct Member182_Object
{
	char data[0x1];
};

struct Member183_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Type2_140* p140;
	Member148_Object k148;
	Member178_Object k178;
	Member17c_Object k17c;
	Member180_Object k180;
	Member181_Object k181;
	Member182_Object k182;
	Member183_Object k183;
};

class Type2_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void FUN_14077b690();
void FUN_14248b130(void*, Arg1*);

void FUN_14078e920(Object* apThis, Arg1* apArg1)
{
	FUN_14077b690();
	Type2_140* v0 = apThis->p140;
	if (v0)
	{
	apThis->p140 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	apArg1->V1(&apThis->k178);
	apArg1->V1(&apThis->k17c);
	apArg1->V10(&apThis->k180);
	apArg1->V10(&apThis->k181);
	FUN_14248b130(&apThis->k148, apArg1);
	apArg1->V10(&apThis->k182);
	apArg1->V10(&apThis->k183);
}
}   // namespace f4m_14078e920

// @f4 0x14078e9e0
namespace f4m_14078e9e0 {
class PathingRequestClosePoint;
class BSPathingRequest;

template<class Goal, class Search> class CombatPathingRequestGeneric;
template<class Derived, class Base> struct BSTDerivedCreator;

struct CreatorTable {};
struct PathingFactoryManager
{
    void* dispatch;
    CreatorTable creators;
};

template<class Request, unsigned Capacity> class BSTSmartPointerPathingFactoryManager;

PathingFactoryManager* FUN_14028a410();

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual BSPathingRequest* Create();

    explicit AutoRegisterFactory(const uint32_t& type)
    {
        AutoRegisterFactory* factory = this;
        FUN_14028ab10(&FUN_14028a410()->creators, &type, &factory);
    }

private:
    friend void FUN_14028ab10(CreatorTable*, const uint32_t*, AutoRegisterFactory**);
};

template<class Request, class Manager>
struct AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager>
{
    typedef AutoRegisterFactory<BSTDerivedCreator<Request, BSPathingRequest>, Manager> Base;
public:
    virtual BSPathingRequest* Create();
    explicit AutoRegisterCreator(const uint32_t& type) : Base(type) {}
};

typedef BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64> PathingManager;
typedef AutoRegisterCreator<PathingRequestClosePoint, PathingManager> ClosePointCreator;

ClosePointCreator* FUN_14078e9e0(ClosePointCreator* creator, const uint32_t& type)
{
    creator->ClosePointCreator::AutoRegisterCreator(type);
    return creator;
}
}   // namespace f4m_14078e9e0

// @f4 0x14078ea30
namespace f4m_14078ea30 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosePoint;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_14078ea30

// @f4 0x14078ea80
namespace f4m_14078ea80 {
extern const uint8_t DAT_142d004a0;
extern const uint8_t DAT_142d004e0;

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
Factory* FUN_14078ea80(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d004a0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d004e0;
    return factory;
}
}   // namespace f4m_14078ea80

// @f4 0x14078ebd0
namespace f4m_14078ebd0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted14078ebd0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer14078ebd0 {
    RefCounted14078ebd0* object;

    SmartPointer14078ebd0* FUN_14078ebd0(const SmartPointer14078ebd0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer14078ebd0* SmartPointer14078ebd0::FUN_14078ebd0(const SmartPointer14078ebd0& other)
{
    RefCounted14078ebd0* newObject = other.object;
    RefCounted14078ebd0* oldObject = object;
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
}   // namespace f4m_14078ebd0

// @f4 0x14078ec10
namespace f4m_14078ec10 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_14078ec10(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_14078ec10(RefObject* other)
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
}   // namespace f4m_14078ec10

// @f4 0x14078ec90
namespace f4m_14078ec90 {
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
void* FUN_14078ec90(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14078ec90

// @f4 0x14078ece0
namespace f4m_14078ece0 {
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
void* FUN_14078ece0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14078ece0

// @f4 0x14078ed30
namespace f4m_14078ed30 {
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
void* FUN_14078ed30(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_14078ed30

// @f4 0x14078ed80
namespace f4m_14078ed80 {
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
//   BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosePoint_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_14078ed80

// @f4 0x14078edd0
namespace f4m_14078edd0 {
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14078edd0_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* FUN_14078edd0(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424891c0(p + 0x148);

    FUN_14078edd0_Ref* ref = *reinterpret_cast<FUN_14078edd0_Ref**>(p + 0x140);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(FUN_14078edd0_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    FUN_14077b5a0(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_14078edd0

// @f4 0x14078ee70
namespace f4m_14078ee70 {
class MemoryManager;
class PathingRequestClosePoint;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestClosePoint* FUN_14078e5e0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestClosePoint* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestClosePoint* BSTDerivedCreator<PathingRequestClosePoint, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x188;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14078e5e0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14078ee70

// @f4 0x14078eec0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14078eec0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14078eec0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14078eec0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14078eee0
namespace f4m_14078eee0 {
struct RefCounted_14078eee0 {
    void* vtable;
    long refCount;
};

extern "C" void FUN_14078eee0(uint8_t* self, RefCounted_14078eee0** src)
{
    RefCounted_14078eee0* incoming = *src;
    RefCounted_14078eee0* current = *reinterpret_cast<RefCounted_14078eee0**>(self + 0x140);
    if (incoming == current) {
        return;
    }
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *reinterpret_cast<RefCounted_14078eee0**>(self + 0x140) = incoming;
    if (current != nullptr) {
        if (_InterlockedDecrement(&current->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(current);
            typedef void (*ReleaseFunc)(RefCounted_14078eee0*, int);
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtbl[0]);
            release(current, 1);
        }
    }
}
}   // namespace f4m_14078eee0

// @f4 0x14078ef20
namespace f4m_14078ef20 {
class BSPathingLocation;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingDebugInterface;

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
    virtual void DebugDraw(BSPathingDebugInterface& debug) const;
    virtual void DebugInfo(BSPathingDebugInterface& debug) const;
    virtual bool UpdateRequest();

private:
    unsigned char requestState[0x138];
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
};

// The shared array declarations do not yet expose these constructors.
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    PathingRequestClosestGoal();
    virtual ~PathingRequestClosestGoal();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> goals;
    unsigned int closestGoalIndex;
};

// src: PC_PDB_2019 0x14078ef20
PathingRequestClosestGoal::PathingRequestClosestGoal() : closestGoalIndex(-1) {}
}   // namespace f4m_14078ef20

// @f4 0x14078efa0
namespace f4m_14078efa0 {
extern "C" void FUN_1424c22b0(void* self, void* other);
extern "C" void FUN_14078f940(void* self, void* other);

extern "C" void FUN_14078efa0(void* self, void* other)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self);
    uint8_t* rdi = reinterpret_cast<uint8_t*>(other);
    FUN_1424c22b0(rbx, rdi);
    FUN_14078f940(rbx + 0x140, rdi + 0x140);
    *reinterpret_cast<uint32_t*>(rdi + 0x158) = *reinterpret_cast<uint32_t*>(rbx + 0x158);
}
}   // namespace f4m_14078efa0

// @f4 0x14078eff0
namespace f4m_14078eff0 {
extern int DAT_145a074f0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14078eff0()
{
    if (DAT_145a074f0 == 0)
    {
        FUN_141b10470(&DAT_145a074f0, "PathingRequestClosestGoal", 0, 0);
    }
    return DAT_145a074f0;
}
}   // namespace f4m_14078eff0
