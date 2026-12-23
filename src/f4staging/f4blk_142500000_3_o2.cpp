// src/f4staging/f4blk_142500000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142503110
namespace f4m_142503110 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142503110 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142503110(Source142503110* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142503110

// @f4 0x142503130
namespace f4m_142503130 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142503130 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142503130(Source142503130* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142503130

// @f4 0x142503160
namespace f4m_142503160 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorState;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentActorState, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142503160

// @f4 0x1425031b0
namespace f4m_1425031b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorState;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1425031b0

// @f4 0x142503200
namespace f4m_142503200 {
// Vtables stored into the object during construction.
extern void* DAT_143030408;
extern void* DAT_143030448;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_142503200(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143030408;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143030448;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142503200

// @f4 0x142503300
namespace f4m_142503300 {
struct RefCounted_141341290 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj_141341290 {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted_141341290* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141341290)(RefCounted_141341290*, int);

extern "C" Obj_141341290* FUN_142503300(Obj_141341290* self, Obj_141341290* src)
{
    self->unk00 = src->unk00;
    RefCounted_141341290* newPtr = src->ptr;
    RefCounted_141341290* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR_141341290 dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR_141341290>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace f4m_142503300

// @f4 0x142503370
namespace f4m_142503370 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementAgentActorState_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142503370

// @f4 0x1425033c0
namespace f4m_1425033c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425033c0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425033c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425033c0

// @f4 0x142503410
namespace f4m_142503410 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142503410(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142503410(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142503410

// @f4 0x142503460
namespace f4m_142503460 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementAgentActorState, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentActorState_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142503460

// @f4 0x1425034b0
namespace f4m_1425034b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetState, vtable slot 0 is its scalar deleting destructor)
class IMovementSetState
{
public:
	virtual ~IMovementSetState() { FUN_1424ef0d0(this); }

	void* FUN_1425034b0(unsigned int flags);
};

void* IMovementSetState::FUN_1425034b0(unsigned int flags)
{
	this->IMovementSetState::~IMovementSetState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425034b0

// @f4 0x142503510
namespace f4m_142503510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142502680(void*, int);

void* FUN_142503510(void* apArg1, int apArg2)
{
    FUN_142502680(apArg1, apArg2);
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
}   // namespace f4m_142503510

// @f4 0x142503570
namespace f4m_142503570 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentActorState;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_142502540(void* memory);  // MovementAgentActorState's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentActorState, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentActorState on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentActorState, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    if (memory) {
        return FUN_142502540(memory);
    }
    return 0;
}
}   // namespace f4m_142503570

// @f4 0x1425035c0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1425035c0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_1425035c0(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_1425035c0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1425035e0
namespace f4m_1425035e0 {
float FUN_1425035e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value1 == 0)) {
        if (!(value1 == 1)) {
            if (!((value1 + 0xfffffffeu) > 1)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
                *reinterpret_cast<uint32_t*>(arg1) = value221;
                const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
                *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value271;
                const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value331;
                const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arg2);
                const uint8_t value551 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3b);
                *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (static_cast<uint8_t>((value391 == 2) ? 8 : 12) | (static_cast<uint8_t>(static_cast<uint32_t>(value551)) & 0xf3));
            }
        } else {
            *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xf7);
            *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) | 4);
            const uint32_t value781 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            *reinterpret_cast<uint32_t*>(arg1) = value781;
        }
    } else {
        *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xf3);
    }
    const float value891 = *reinterpret_cast<const float*>(arg2 + 0x18);
    const float value941 = *reinterpret_cast<const float*>(arg2 + 0x14);
    if (!(value941 >= value891)) {
        *reinterpret_cast<float*>(arg1 + 0xc) = value941;
    } else {
        *reinterpret_cast<float*>(arg1 + 0xc) = value891;
    }
    return value891;
}
}   // namespace f4m_1425035e0

// @f4 0x1425038b0
namespace f4m_1425038b0 {
// Fills a light description from a light's settings: the light kind (bits 2-3 of +0x3b) picks the output type
// (0, 1 with the first value as radius, or 2/3 with the position), and the intensity (+0xc) goes to both output
// slots. Real names unknown.

struct Vector3u1425038b0
{
    uint32_t x, y, z;
};

struct LightSource1425038b0
{
    Vector3u1425038b0 position;   // 00
    float intensity;              // 0c
    char unk10[0x3b - 0x10];
    uint8_t flags;                // 3b
};

struct LightDesc1425038b0
{
    uint32_t type;                // 00
    Vector3u1425038b0 position;   // 04
    uint32_t radius;              // 10
    float intensity0;             // 14
    float intensity1;             // 18
};

void FillLightDesc1425038b0(const LightSource1425038b0& light, LightDesc1425038b0& desc)
{
    switch (light.flags & 0xc) {
    case 0:
        desc.type = 0;
        break;
    case 4:
        desc.type = 1;
        desc.radius = light.position.x;
        break;
    case 8:
    case 0xc:
        desc.type = ((light.flags & 0xc) != 8) + 2;
        desc.position = light.position;
        break;
    }
    desc.intensity0 = desc.intensity1 = light.intensity;
}
}   // namespace f4m_1425038b0

// @f4 0x142503970
namespace f4m_142503970 {
uint64_t FUN_14248b260(uint64_t);
class DispatchInterface142503970_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_142503970(uint64_t arg1, uint64_t arg2)
{
    FUN_14248b260((arg1 + 16));
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface142503970_24*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface142503970_32*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface142503970_3f*>(arg2)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface142503970_4d*>(arg2)->Invoke(value12);
    const float value15 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface142503970_5b*>(arg2)->Invoke(value15);
    const float value18 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface142503970_69*>(arg2)->Invoke(value18);
    const float value21 = *reinterpret_cast<const float*>(arg1 + 0x48);
    return reinterpret_cast<DispatchInterface142503970_81*>(arg2)->Invoke(value21);
}
}   // namespace f4m_142503970

// @f4 0x142503a00
namespace f4m_142503a00 {
class Stream_142503a00 {
public:
    virtual void Unk00();
    virtual void Serialize(void* value);
};

struct Obj_142503a00 {
    float f00;
    float f04;
    float f08;
    float f0c;
    char sub[0x30];
    float f40;
    float f44;
    float f48;
};

void FUN_14248b130(void* sub);

void FUN_142503a00(Obj_142503a00* self, Stream_142503a00* s) {
    FUN_14248b130(self->sub);
    s->Serialize(&self->f44);
    s->Serialize(&self->f40);
    s->Serialize(&self->f00);
    s->Serialize(&self->f04);
    s->Serialize(&self->f08);
    s->Serialize(&self->f0c);
    s->Serialize(&self->f48);
}
}   // namespace f4m_142503a00

// @f4 0x142503a80
namespace f4m_142503a80 {
struct DispatchObject142503a80 { const void* dispatch; };
extern const char DAT_142d47678[];
void FUN_1424ef0d0(DispatchObject142503a80* self);

void FUN_142503a80(DispatchObject142503a80* self)
{
    self->dispatch = DAT_142d47678;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_142503a80

// @f4 0x142503aa0
namespace f4m_142503aa0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430305e8[];
}

void FUN_142503aa0(void* self)
{
    *(void**)self = DAT_1430305e8;
}
}   // namespace f4m_142503aa0

// @f4 0x142503ac0
namespace f4m_142503ac0 {
class IPathFollowerAction;

bool FUN_142503ac0(const IPathFollowerAction*)
{
    return false;
}
}   // namespace f4m_142503ac0

// @f4 0x142503ad0
namespace f4m_142503ad0 {
struct DispatchObject142503ad0 { const void* dispatch; };
extern const char DAT_143030658[];
void FUN_1424ef0d0(DispatchObject142503ad0* self);

void FUN_142503ad0(DispatchObject142503ad0* self)
{
    self->dispatch = DAT_143030658;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_142503ad0

// @f4 0x142503af0
namespace f4m_142503af0 {
class IMovementQueryPathFollowing;

bool FUN_142503af0(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503af0

// @f4 0x142503b00
namespace f4m_142503b00 {
class IMovementQueryPathFollowing;

bool FUN_142503b00(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b00

// @f4 0x142503b10
namespace f4m_142503b10 {
class IMovementQueryPathFollowing;

bool FUN_142503b10(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b10

// @f4 0x142503b20
namespace f4m_142503b20 {
class IMovementQueryPathFollowing;

bool FUN_142503b20(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b20

// @f4 0x142503b30
namespace f4m_142503b30 {
class IMovementQueryPathFollowing;

bool FUN_142503b30(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b30

// @f4 0x142503b40
namespace f4m_142503b40 {
class IMovementQueryPathFollowing;

bool FUN_142503b40(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b40

// @f4 0x142503b50
namespace f4m_142503b50 {
class IMovementQueryPathFollowing;

bool FUN_142503b50(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b50

// @f4 0x142503b60
namespace f4m_142503b60 {
class IMovementQueryPathFollowing;

bool FUN_142503b60(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b60

// @f4 0x142503b70
namespace f4m_142503b70 {
class IMovementQueryPathFollowing;

bool FUN_142503b70(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b70

// @f4 0x142503b80
namespace f4m_142503b80 {
class IMovementQueryPathFollowing;

bool FUN_142503b80(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b80

// @f4 0x142503b90
namespace f4m_142503b90 {
class IMovementQueryPathFollowing;

bool FUN_142503b90(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503b90

// @f4 0x142503ba0
namespace f4m_142503ba0 {
int FUN_142503ba0()
{
    return -1;
}
}   // namespace f4m_142503ba0

// @f4 0x142503bb0
namespace f4m_142503bb0 {
class IMovementQueryPathFollowing;

int FUN_142503bb0(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bb0

// @f4 0x142503bc0
namespace f4m_142503bc0 {
class IMovementQueryPathFollowing;

int FUN_142503bc0(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bc0

// @f4 0x142503bd0
namespace f4m_142503bd0 {
class IMovementQueryPathFollowing;

int FUN_142503bd0(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503bd0

// @f4 0x142503be0
namespace f4m_142503be0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030638[];
}

void FUN_142503be0(void* self)
{
    *(void**)self = DAT_143030638;
}
}   // namespace f4m_142503be0

// @f4 0x142503c00
namespace f4m_142503c00 {
class IMovementQueryPathFollowing;

bool FUN_142503c00(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503c00

// @f4 0x142503c10
namespace f4m_142503c10 {
class IMovementQueryPathFollowing;

bool FUN_142503c10(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace f4m_142503c10

// @f4 0x142503c20
namespace f4m_142503c20 {
class IMovementQueryPathFollowing;

int FUN_142503c20(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace f4m_142503c20

// @f4 0x142503c30
namespace f4m_142503c30 {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* DAT_143030780[];
void FUN_1425678e0(Object* apThis);

Object* FUN_142503c30(Object* apThis)
{
	FUN_1425678e0(apThis);
	apThis->pVtable = DAT_143030780;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142503c30

// @f4 0x142503c90
namespace f4m_142503c90 {
// src: PC_PDB_2019 0x142503c90

extern float DAT_142c4b1b8;
extern float DAT_142c5442c;
extern float DAT_142c48d60;

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;
};

struct PathFollowerStateUpdateData;
class BSPathingSolution;

struct IMovementState {
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual float GetCurrentParameter() const;
    bool CanMoveVertical() const;
};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    void* spRequest;
    BSPathingSolution* spPath;
    IMovementState* rMovementState;
    void* pRegisterInterface;
    NiPoint3A const* rCurrentPointOnPath;
    float fCurrentParameter;
    float fDistanceToGoal;
    float fTimeDelta;
};

struct ICheckEndReachedFunctor {
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const = 0;
};

struct CheckParameterReachedFunctor : ICheckEndReachedFunctor {
    float fParameter;
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const;
};

bool CheckParameterReachedFunctor::IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const
{
    bool bReached = !(fParameter > arUpdateData.fCurrentParameter);
    if (!bReached) {
        if (!(arUpdateData.rMovementState->GetCurrentParameter() >= DAT_142c4b1b8)) {
            bool bClose = !((fParameter - DAT_142c5442c) > arUpdateData.fCurrentParameter);
            if (bClose)
                return bClose;

            NiPoint3A parameterLocation;
            _mm_store_ps((float*)&parameterLocation, _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            arUpdateData.spPath->ComputeLocationFromParameter(fParameter, parameterLocation);

            if (!arUpdateData.rMovementState->CanMoveVertical()) {
                __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                       _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
                __m128 vX = _mm_mul_ss(vD, vD);
                vD = _mm_shuffle_ps(vD, vD, 0x55);
                vD = _mm_mul_ss(vD, vD);
                __m128 vSum = _mm_add_ss(vX, vD);
                float fDist = _mm_cvtss_f32(vSum);
                if (fDist >= DAT_142c48d60) return false; return true;
            }

            __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                   _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            __m128 vSqr = _mm_mul_ps(vD, vD);
            __m128 vShuf = _mm_shuffle_ps(vSqr, vSqr, 0x99);
            vSqr = _mm_add_ss(vSqr, vShuf);
            vShuf = _mm_shuffle_ps(vShuf, vShuf, 0x55);
            vSqr = _mm_add_ss(vSqr, vShuf);
            float fDist3 = _mm_cvtss_f32(vSqr);
            if (fDist3 >= DAT_142c48d60) return false; return true;
        }
    }
    return bReached;
}
}   // namespace f4m_142503c90

// @f4 0x142503da0
namespace f4m_142503da0 {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder_142503da0
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void FUN_142503da0(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder_142503da0::FUN_142503da0(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace f4m_142503da0

// @f4 0x142503dc0
namespace f4m_142503dc0 {
struct CheckParameterReachedFunctor;

struct Visitor_142503dc0 {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckParameterReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void FUN_142503dc0(CheckParameterReachedFunctor* object, Visitor_142503dc0* visitor)
{
    visitor->Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace f4m_142503dc0

// @f4 0x142503de0
namespace f4m_142503de0 {
struct Object
{
	void** pVtable;
	unsigned int uiValue;
};
extern void* DAT_1430307a8[];
void FUN_1425678e0(Object* apThis);

Object* FUN_142503de0(Object* apThis)
{
	FUN_1425678e0(apThis);
	apThis->pVtable = DAT_1430307a8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142503de0

// @f4 0x142503ff0
namespace f4m_142503ff0 {
// An object that takes a float through its second virtual slot.
struct FloatSink
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct FloatHolder_142503ff0
{
	void* m_unk00;  // 00
	float m_value;  // 08

	void FUN_142503ff0(FloatSink* a_sink) const;
};

// Hands the float to the sink.
void FloatHolder_142503ff0::FUN_142503ff0(FloatSink* a_sink) const
{
	a_sink->SetValue(m_value);
}
}   // namespace f4m_142503ff0
