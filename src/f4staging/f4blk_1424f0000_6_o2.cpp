// src/f4staging/f4blk_1424f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include "NiPoint3.h"

// @f4 0x1424f6000
namespace f4m_1424f6000 {
struct Target_1424f6000
{
    virtual void v0();
    virtual void SetSpeed(float f);
    virtual void v2(); virtual void v3();
    virtual void SetValue(int v);
};

struct MovementMessageFreezeDirection_FUN_1424f6000
{
    char pad[0x10];
    int value;
    float speed;
    void FUN_1424f6000(Target_1424f6000* t)
    {
        t->SetValue(value);
        t->SetSpeed(speed);
    }
};

void Use_1424f6000(MovementMessageFreezeDirection_FUN_1424f6000* m, Target_1424f6000* t) { m->FUN_1424f6000(t); }
}   // namespace f4m_1424f6000

// @f4 0x1424f6040
namespace f4m_1424f6040 {
class DispatchInterface1424f6040_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f6040_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_1424f6040(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface1424f6040_23*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value381 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    if (!(value381 != 3)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface1424f6040_43*>(arg2)->Invoke(arg1 + 0x14);
    return callResult671;
}
}   // namespace f4m_1424f6040

// @f4 0x1424f60a0
namespace f4m_1424f60a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageFreezeDirection;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_1424f60a0

// @f4 0x1424f60f0
namespace f4m_1424f60f0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageFreezeDirection;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_1424f60f0

// @f4 0x1424f6140
namespace f4m_1424f6140 {
extern const uint8_t DAT_14302f4c8;
extern const uint8_t DAT_14302f508;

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

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1424f6140(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_14302f4c8;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_14302f508;
    return factory;
}
}   // namespace f4m_1424f6140

// @f4 0x1424f6250
namespace f4m_1424f6250 {
class MovementMessage;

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
//   AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f6250

// @f4 0x1424f62a0
namespace f4m_1424f62a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424f62a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_1424f62a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f62a0

// @f4 0x1424f62f0
namespace f4m_1424f62f0 {
struct MemoryManager;
class MovementMessage;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Factory interface that creates objects of type T.  src: RTTI (struct key)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

// The registered creator for the freeze-direction movement message.
struct FreezeDirectionCreator : IBSTCreator<MovementMessage>
{
    FreezeDirectionCreator* FUN_1424f62f0(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
FreezeDirectionCreator* FreezeDirectionCreator::FUN_1424f62f0(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1424f62f0

// @f4 0x1424f6340
namespace f4m_1424f6340 {
class MovementMessage;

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
//   BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f6340

// @f4 0x1424f6390
namespace f4m_1424f6390 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1425540c0(void* object);

// src: RTTI (MovementMessageFreezeDirection, vtable slot 0 is its scalar deleting destructor)
class MovementMessageFreezeDirection
{
public:
	virtual ~MovementMessageFreezeDirection() { FUN_1425540c0(this); }

	void* FUN_1424f6390(unsigned int flags);
};

void* MovementMessageFreezeDirection::FUN_1424f6390(unsigned int flags)
{
	this->MovementMessageFreezeDirection::~MovementMessageFreezeDirection();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f6390

// @f4 0x1424f63f0
namespace f4m_1424f63f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageFreezeDirection : public MovementMessage {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageFreezeDirection() : direction(1), duration(0.0f) {}
    virtual ~MovementMessageFreezeDirection();
    int direction;
    float duration;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1424f63f0
MovementMessage* BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Create() const
{
    return new MovementMessageFreezeDirection;
}
}   // namespace f4m_1424f63f0

// @f4 0x1424f6450
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1424f6450 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1424f6450(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1424f6450
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1424f6470
namespace f4m_1424f6470 {
extern char DAT_14302f5d8[];
extern char DAT_14302f670[];
extern char DAT_14302f698[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_14253a2b0(void*);
void FUN_142536d20(void*);
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void* FUN_1424f7da0();

struct State {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    volatile int j;
};

class MovementTweenerArbiter {
public:
    MovementTweenerArbiter();
};

MovementTweenerArbiter::MovementTweenerArbiter()
{
    FUN_14253a2b0((void*)this);

    ((void**)this)[0] = (void*)DAT_14302f5d8;
    ((void**)this)[3] = (void*)DAT_14302f670;
    void* correction = (uint8_t*)this + 0x50;
    ((void**)this)[4] = (void*)DAT_14302f698;

    State* st = (State*)((uint8_t*)this + 0x28);
    st->a = DAT_145c08da0;
    st->b = DAT_145c08da4;
    st->c = DAT_145c08da8;
    st->d = DAT_145c08da0;
    st->e = DAT_145c08da4;
    st->f = DAT_145c08da8;
    st->g = DAT_145c08da0;
    st->h = DAT_145c08da4;
    st->i = DAT_145c08da8;
    st->j = 0;

    void* agents = (uint8_t*)this + 0xe8;

    FUN_142536d20(correction);
    *(unsigned int*)((uint8_t*)this + 0xe0) = 0;
    FUN_141b10fd0(agents);
    FUN_141b10d00((uint8_t*)agents + 0x10);
    *(void**)((uint8_t*)this + 0x100) = 0;
    *(void**)((uint8_t*)this + 0x108) = FUN_1424f7da0();
}
}   // namespace f4m_1424f6470

// @f4 0x1424f6580
namespace f4m_1424f6580 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_14302f568[];
extern uint8_t DAT_14302f5a8[];
extern uint8_t DAT_14302f5d8[];
extern uint8_t DAT_14302f670[];
extern uint8_t DAT_14302f698[];
extern uint8_t DAT_146594698[];
extern uint8_t DAT_146594740[];
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);
extern void FUN_1424ef0d0(uint64_t);
extern void FUN_142536d40(uint64_t);
extern void FUN_14253a2f0(uint64_t);

void FUN_1424f6580(uint64_t *argument1)
{
  int64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_14302f5d8);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f670);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f698);
  value1 = (int64_t *)argument1[0x20];
  if (value1 != (int64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(DAT_146594698));
    ((Callback2V)(*(uint64_t *)(*(int64_t *)argument1[0x20] + 0x20)))((uint64_t)((int64_t *)argument1[0x20]), (uint64_t)(DAT_146594740));
    argument1[0x20] = 0;
  }
  if (argument1[0x1d] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x1d));
    *(uint32_t *)(argument1 + 0x1f) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x1f));
  FUN_141b11250((uint64_t)(argument1 + 0x1d));
  FUN_142536d40((uint64_t)(argument1 + 10));
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f568);
  FUN_1424ef0d0((uint64_t)(argument1 + 4));
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f5a8);
  FUN_1424ef0d0((uint64_t)(argument1 + 3));
  FUN_14253a2f0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1424f6580

// @f4 0x1424f6680
namespace f4m_1424f6680 {
extern char DAT_146594748;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1424f6680() const;
};

const void* BGSProcedureRangeExecState::FUN_1424f6680() const
{
    return &DAT_146594748;
}
}   // namespace f4m_1424f6680

// @f4 0x1424f6690
namespace f4m_1424f6690 {
extern int DAT_146594760;
extern unsigned char DAT_146594758[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02630();

void* FUN_1424f6690()
{
    if ((DAT_146594760 & 1) == 0)
    {
        DAT_146594760 = DAT_146594760 | 1;
        FUN_141b41d40(DAT_146594758, "Tweener Arbiter");
        FUN_142936bcc(FUN_142c02630);
    }
    return DAT_146594758;
}
}   // namespace f4m_1424f6690

// @f4 0x1424f66f0
namespace f4m_1424f66f0 {
extern int DAT_146594760;
extern unsigned char DAT_146594758[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02630();

void* FUN_1424f66f0()
{
    if ((DAT_146594760 & 1) == 0)
    {
        DAT_146594760 = DAT_146594760 | 1;
        FUN_141b41d40(DAT_146594758, "Tweener Arbiter");
        FUN_142936bcc(FUN_142c02630);
    }
    return DAT_146594758;
}
}   // namespace f4m_1424f66f0

// @f4 0x1424f6750
namespace f4m_1424f6750 {
// MovementTweenerArbiter virtual slot 3: reports a fixed arbiter kind.
unsigned char FUN_1424f6750()
{
    return 4;
}
}   // namespace f4m_1424f6750

// @f4 0x1424f6760
namespace f4m_1424f6760 {
uint8_t FUN_1424f6760()
{
    return 4;
}
}   // namespace f4m_1424f6760

// @f4 0x1424f6770
namespace f4m_1424f6770 {
extern "C" void* DAT_146594698;
extern "C" void* DAT_146594740;

struct FUN_1424f6770_Struct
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
};

typedef void (*FUN_VTABLE_FUNC_1424f6770)(void*, void*, void*);

extern "C" void FUN_1424f6770(FUN_1424f6770_Struct* self, void* param_rdx)
{
    self->unk100 = (uint64_t)param_rdx;
    void** vtable = *(void***)param_rdx;
    FUN_VTABLE_FUNC_1424f6770 func = (FUN_VTABLE_FUNC_1424f6770)vtable[1];
    func(param_rdx, &DAT_146594698, &self->unk18);
    void* obj = (void*)self->unk100;
    void** vtable2 = *(void***)obj;
    FUN_VTABLE_FUNC_1424f6770 func2 = (FUN_VTABLE_FUNC_1424f6770)vtable2[1];
    func2(obj, &DAT_146594740, &self->unk20);
}
}   // namespace f4m_1424f6770

// @f4 0x1424f67c0
namespace f4m_1424f67c0 {
class MovementTweenerArbiter;

extern const void* DAT_146594698;  // an interface id
extern const void* DAT_146594740;  // an interface id

struct Registry_1424f67c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementTweenerArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x100 and forgets the registry.
void FUN_1424f67c0(MovementTweenerArbiter* object)
{
    Registry_1424f67c0*& registry = *reinterpret_cast<Registry_1424f67c0**>(reinterpret_cast<char*>(object) + 0x100);
    if (registry) {
        registry->Remove(&DAT_146594698);
        registry->Remove(&DAT_146594740);
        registry = 0;
    }
}
}   // namespace f4m_1424f67c0

// @f4 0x1424f6810
namespace f4m_1424f6810 {
class MovementTweenerArbiter;

struct Source_1424f6810 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0xE0.
void FUN_1424f6810(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xE0) = (*reinterpret_cast<Source_1424f6810**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424f6810

// @f4 0x1424f6840
namespace f4m_1424f6840 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_1424f6840 {
    uint8_t unk00[0x28];
    float f28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
};

extern "C" void FUN_1424f6840(Cls_1424f6840* self)
{
    self->f28 = DAT_145c08da0;
    self->f2c = DAT_145c08da4;
    self->f30 = DAT_145c08da8;
    self->f34 = DAT_145c08da0;
    self->f38 = DAT_145c08da4;
    self->f3c = DAT_145c08da8;
}
}   // namespace f4m_1424f6840

// @f4 0x1424f68a0
namespace f4m_1424f68a0 {
class MovementTweenerArbiter;

void FUN_1424f6e80(MovementTweenerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementTweenerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xF0 and +0x130) on to FUN_1424f6e80.
void FUN_1424f68a0(MovementTweenerArbiter* object, char* record)
{
    FUN_1424f6e80(object, record + 0xF0, record + 0x130);
}
}   // namespace f4m_1424f68a0

// @f4 0x1424f68c0
namespace f4m_1424f68c0 {
class MovementTweenerArbiter;

void FUN_1424f68c0(MovementTweenerArbiter*)
{
}
}   // namespace f4m_1424f68c0

// @f4 0x1424f68d0
namespace f4m_1424f68d0 {
class MovementTweenerArbiter;

void FUN_142536dc0(void* member);

// src: RTTI (slot 1 of MovementTweenerArbiter's vtable); the function's name is not known. Calls FUN_142536dc0 on the
// member at +0x38 and answers true.
bool FUN_1424f68d0(MovementTweenerArbiter* object)
{
    FUN_142536dc0(reinterpret_cast<char*>(object) + 0x38);
    return true;
}
}   // namespace f4m_1424f68d0

// @f4 0x1424f68f0
namespace f4m_1424f68f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void FUN_142537130(void*);

void FUN_1424f68f0(Object* apArg1)
{
    FUN_142537130(&apArg1->m38);
}
}   // namespace f4m_1424f68f0

// @f4 0x1424f6900
namespace f4m_1424f6900 {
// src: reasoned layout from this function: a blackboard value (slot 1 takes the computed data)
class TweenerBlackboardValue {
public:
    virtual void v00();
    virtual void v01(void* data);
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class TweenerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual TweenerBlackboardValue* v03(const void* key);
};

// src: RTTI (MovementTweenerArbiter's base); slot 2 is called at the end; fields from this function
class MovementTweenerArbiterView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();

    uint8_t unk08[0x30];
    uint8_t unk38[0xb0];              // 38
    TweenerBlackboard* blackboard;    // E8
};

extern bool DAT_1438a4d90;     // whether the tween data is published
extern uint8_t DAT_146594798;  // the blackboard key it is published under
bool FUN_142537140(void* tweener, void* agent, void* data);   // computes the tween data

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. When enabled, computes the
// tween data for the owner (the pointer just before this base) and publishes it on the blackboard, then calls slot 2.
void FUN_1424f6900(MovementTweenerArbiterView* arbiter)
{
    uint8_t data[0x80];
    if (DAT_1438a4d90) {
        if (FUN_142537140(arbiter->unk38, reinterpret_cast<void**>(arbiter)[-1], data) && arbiter->blackboard) {
            TweenerBlackboardValue* value = arbiter->blackboard->v03(&DAT_146594798);
            if (value) {
                value->v01(data);
            }
        }
    }
    arbiter->v02();
}
}   // namespace f4m_1424f6900

// @f4 0x1424f6970
namespace f4m_1424f6970 {
extern "C" void FUN_141b92840(void* self, float xmm1, float xmm2, float xmm3);

struct Src_1424f6970 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Dst_1424f6970 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" bool FUN_1424f6970(Src_1424f6970* src, Dst_1424f6970* dst)
{
    dst->unk30 = src->unk08;
    dst->unk34 = src->unk0c;
    dst->unk38 = src->unk10;
    float f18 = *reinterpret_cast<float*>(&src->unk18);
    float f14 = *reinterpret_cast<float*>(&src->unk14);
    float f1c = *reinterpret_cast<float*>(&src->unk1c);
    FUN_141b92840(dst, f1c, f14, f18);
    dst->unk3c = 0x3F800000;
    return true;
}
}   // namespace f4m_1424f6970

// @f4 0x1424f69c0
namespace f4m_1424f69c0 {
namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

extern const __m128 DAT_142c5aed0;
extern const __m128 DAT_142c5af30;

struct NiPoint3Local { float x, y, z; };

struct __declspec(align(16)) NiMatrix3 {
    __m128 row[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    float m_Translate_x, m_Translate_y, m_Translate_z;
    float m_fScale;
};

class MovementTweenerArbiter {
public:
    float posX, posY, posZ;
    float pad2, pad3;
    float heading;
    virtual void Slot0();
    virtual void Slot1();
    virtual bool GetCCTransform(NiTransform& arRetTransform) const;
};

// src: PC_PDB_2019 0x1424f69c0
bool MovementTweenerArbiter::GetCCTransform(NiTransform& arRetTransform) const
{
    arRetTransform.m_Translate_x = posX;
    arRetTransform.m_Translate_y = posY;
    arRetTransform.m_Translate_z = posZ;
    float cosA, sinA;
    DirectX::XMScalarSinCos(&sinA, &cosA, -heading);
    __m128 sc = _mm_unpacklo_ps(_mm_set_ss(cosA), _mm_set_ss(sinA));
    __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xe1), DAT_142c5af30);
    __m128 row2 = DAT_142c5aed0;
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[0], sc);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[1], row1);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[2], row2);
    arRetTransform.m_fScale = 1.0f;
    return true;
}
}   // namespace f4m_1424f69c0

// @f4 0x1424f6a50
namespace f4m_1424f6a50 {
class MovementTweenerArbiter;

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. Copies the three values at
// +0x20 into the point it is given and the value at +0x2C into *heading; answers true.
bool FUN_1424f6a50(MovementTweenerArbiter* object, uint32_t* point, uint32_t* heading)
{
    const uint32_t* fields = reinterpret_cast<const uint32_t*>(object);
    point[0] = fields[8];
    point[1] = fields[9];
    point[2] = fields[10];
    *heading = fields[11];
    return true;
}
}   // namespace f4m_1424f6a50

// @f4 0x1424f6a70
namespace f4m_1424f6a70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1424f6a70(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1424f6a70

// @f4 0x1424f6a80
namespace f4m_1424f6a80 {
class MovementTweenerArbiter;

extern const void* DAT_1465947a0;  // an interface id

struct Tweener_1424f6a80 {
    virtual void Unused0();
    virtual bool IsActive();
};

struct Registry_1424f6a80 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual Tweener_1424f6a80* Find(const void* const* id);
};

// src: RTTI (slot 5 of MovementTweenerArbiter's vtable); the function's name is not known. Answers whether the tweener
// interface DAT_1465947a0 of the registry at +0xE0 exists and reports itself active.
bool FUN_1424f6a80(MovementTweenerArbiter* object)
{
    Registry_1424f6a80* registry = *reinterpret_cast<Registry_1424f6a80**>(reinterpret_cast<char*>(object) + 0xE0);
    if (registry) {
        Tweener_1424f6a80* tweener = registry->Find(&DAT_1465947a0);
        if (tweener) {
            return tweener->IsActive();
        }
    }
    return false;
}
}   // namespace f4m_1424f6a80

// @f4 0x1424f6ac0
namespace f4m_1424f6ac0 {
// Interface id passed to the controller's interface lookup (name unknown).
extern const char DAT_1465947a0[];

// src: PC_PDB_2019 (IMovementQueryTweener, reduced)
class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void Unk_01();
    virtual float GetTweenerTimeRemaining() const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementArbiter, reduced)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();

    char unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (IMovementSetTweener, reduced)
class IMovementSetTweener
{
public:
    virtual ~IMovementSetTweener();
};

// src: PC_PDB_2019 (MovementCorrection, reduced; field names reasoned from use)
struct MovementCorrection
{
    int iCorrectionCount;           // 00
    char unk04[0x80 - 0x04];
    float fCorrectionTime;          // 80
    char unk84[0x88 - 0x84];
    float fMinimumTime;             // 88
    char unk8c[0x90 - 0x8c];
};

// src: PC_PDB_2019 (MovementTweenerArbiter, reduced)
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    virtual float GetTweenerTimeRemaining() const;

    char State[0x50 - 0x28];                                    // 28 StateData
    MovementCorrection ErrorCorrection;                         // 50
    unsigned int MyID;                                          // e0
    char pAgentsA[0x100 - 0xe8];                                // e8 BSTArray<IMovementTweenerAgent*>
    IMovementControllerRegisterInterface* pRegisterInterface;   // 100
};

// src: PC_PDB_2019 0x1424f6ac0
float MovementTweenerArbiter::GetTweenerTimeRemaining() const
{
    if (pRegisterInterface)
    {
        IMovementQueryTweener* pTweener = (IMovementQueryTweener*)pRegisterInterface->QueryInterface(DAT_1465947a0);
        if (pTweener)
            return pTweener->GetTweenerTimeRemaining();
    }
    if (ErrorCorrection.iCorrectionCount != 0)
    {
        float fResult = ErrorCorrection.fMinimumTime;
        if (ErrorCorrection.fCorrectionTime > fResult)
            fResult = ErrorCorrection.fCorrectionTime;
        return fResult;
    }
    return 0.0f;
}
}   // namespace f4m_1424f6ac0

// @f4 0x1424f6b30
namespace f4m_1424f6b30 {
// src: PC_PDB_2019 0x1424f6b30
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

struct IMovementTweenerAgent;

// src: RTTI for MovementAgent. The interface lookup uses the arbiter type as its key.
class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual const BSFixedString& GetAgentSaveType() const;
    virtual IMovementTweenerAgent* GetAgentInterface(const BSFixedString& arbiterType);
};

// src: PC_PDB_2019 0x1424f6b30
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;

private:
    std::aligned_storage<16, 8>::type arbiterData;
};

struct IMovementSetTweener {
    virtual ~IMovementSetTweener();
};

struct IMovementQueryTweener {
    virtual ~IMovementQueryTweener();
};

class MovementCorrection {
    std::aligned_storage<144, 8>::type correctionData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX) {
            ::new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

struct IMovementControllerRegisterInterface;
struct MovementTweenerAgentOutputData;
template <class Agent, class Output> class IMovementAgentDataTracker;

// src: PC_PDB_2019 0x1424f6b30
class MovementTweenerArbiter : public MovementArbiter,
                              public IMovementSetTweener,
                              public IMovementQueryTweener {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

private:
    struct StateData {
        std::aligned_storage<40, 8>::type stateData;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// src: PC_PDB_2019 0x1424f6b30
bool MovementTweenerArbiter::AddAgent(
    const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool added = false;
    if (aspAgent) {
        IMovementTweenerAgent* tweener = aspAgent->GetAgentInterface(GetArbiterType());
        added = tweener != nullptr;
        if (added) {
            pAgentsA.PushBack(tweener);
        }
    }
    return added;
}
}   // namespace f4m_1424f6b30

// @f4 0x1424f6bf0
namespace f4m_1424f6bf0 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiMove = size - auiIndex - auiCount < auiCount ? size - auiIndex - auiCount : auiCount;
        MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class IMovementTweenerAgent;

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void* QInterface(void* apType);   // 18
    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void* QInterfaceType();   // 08
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t unk08;
    uint64_t unk10;
};

class MovementTweenerArbiter : public MovementArbiter
{
public:
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t pIMovementSetTweener;     // 18
    uint64_t pIMovementQueryTweener;   // 20
    uint64_t State0, State8, State10, State18, State20;   // 28
    uint64_t ErrorCorrection0, ErrorCorrection8, ErrorCorrection10, ErrorCorrection18, ErrorCorrection20, ErrorCorrection28, ErrorCorrection30, ErrorCorrection38, ErrorCorrection40, ErrorCorrection48, ErrorCorrection50, ErrorCorrection58, ErrorCorrection60, ErrorCorrection68, ErrorCorrection70, ErrorCorrection78, ErrorCorrection80, ErrorCorrection88;   // 50
    unsigned int MyID;   // e0
    BSTArray<IMovementTweenerAgent*> pAgentsA;   // e8
};

// src: PC_PDB_2019 0x1424f6bf0
bool MovementTweenerArbiter::RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    if (aspAgent)
    {
        IMovementTweenerAgent* pAgent = (IMovementTweenerAgent*)aspAgent->QInterface(QInterfaceType());
        bool bResult = pAgent != 0;
        if (bResult)
            pAgentsA.RemoveFast(pAgentsA.GetIndex(pAgent));
        return bResult;
    }
    return false;
}
}   // namespace f4m_1424f6bf0

// @f4 0x1424f6cd0
namespace f4m_1424f6cd0 {
class MovementTweenerArbiter;

// src: RTTI (slot 17 of MovementTweenerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0xF8 when the pointer at +0xE8 is set.
void FUN_1424f6cd0(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0xE8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0xF8) = 0;
    }
}
}   // namespace f4m_1424f6cd0

// @f4 0x1424f6cf0
namespace f4m_1424f6cf0 {
class Stream_1424f6cf0
{
public:
    virtual void Unknown00();
    virtual void WriteFloat(float value);   // slot 1
};

void FUN_142537170(void* self, Stream_1424f6cf0* stream);

class MovementTweenerArbiter
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void FUN_1424f6cf0(Stream_1424f6cf0* stream);   // slot 13

    uint8_t pad08[0x20];
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
    uint8_t pad50[0x10];
};

void MovementTweenerArbiter::FUN_1424f6cf0(Stream_1424f6cf0* stream)
{
    FUN_142537170(pad50, stream);
    stream->WriteFloat(v0);
    stream->WriteFloat(v1);
    stream->WriteFloat(v2);
    stream->WriteFloat(v3);
    stream->WriteFloat(v4);
    stream->WriteFloat(v5);
    stream->WriteFloat(v6);
    stream->WriteFloat(v7);
    stream->WriteFloat(v8);
    stream->WriteFloat(v9);
}
}   // namespace f4m_1424f6cf0

// @f4 0x1424f6db0
namespace f4m_1424f6db0 {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;

// A part of a movement controller that decides on the movement.  src: PC_PDB_2019 MovementArbiter
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~MovementArbiter();
    virtual void LoadGame(BSPathingStreamRead& arStream);

    const IMovementState* pMovementState;
};

// The interface that sets the tweener.  src: RTTI (IMovementSetTweener)
class IMovementSetTweener {
public:
    virtual ~IMovementSetTweener();
};

// The interface that queries the tweener.  src: RTTI (IMovementQueryTweener)
class IMovementQueryTweener {
public:
    virtual ~IMovementQueryTweener();
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A correction applied to a movement over time.  src: PC_PDB_2019 MovementCorrection
class MovementCorrection {
public:
    enum CORRECTION_TYPE {
    };

    void Read(BSPathingStreamRead& arStream);

    CORRECTION_TYPE eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

class IMovementTweenerAgent;
class IMovementControllerRegisterInterface;
class MovementTweenerAgentOutputData;

// The data tracker of the tweener agents.  src: PC_PDB_2019 IMovementAgentDataTracker
template <class Agent, class Data>
class IMovementAgentDataTracker;

// A BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray layout
struct Unknown1424f6db0AgentArray {
    IMovementTweenerAgent** data;
    uint32_t capacity;
    uint32_t size;
    uint64_t pad10;
};

// The arbiter that blends the movement of the tweener agents.  src: PC_PDB_2019 MovementTweenerArbiter
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener {
public:
    // src: PC_PDB_2019 MovementTweenerArbiter::StateData
    struct StateData {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    MovementCorrection ErrorCorrection;
    uint32_t MyID;
    Unknown1424f6db0AgentArray pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// Reads the error correction and the accumulated movement state.  src: PC_PDB_2019 0x1424f6db0
void MovementTweenerArbiter::LoadGame(BSPathingStreamRead& arStream)
{
    ErrorCorrection.Read(arStream);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumTranslation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumRotation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.LastFrameSpeedVector);
    BSPathingStream::Trait<float>::Read(arStream, State.fLastFrameRotationSpeed);
}
}   // namespace f4m_1424f6db0
