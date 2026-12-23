// src/f4staging/f4blk_142540000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142543040
namespace f4m_142543040 {
class MovementAgentPathFollowerVirtual;

struct Stream_142543040 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 11 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Writes the 32-bit
// value at +0x40 and the members at +0x48 and +0x50 to the stream.
void FUN_142543040(MovementAgentPathFollowerVirtual* object, Stream_142543040* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x40));
    stream->WriteFirst(bytes + 0x48);
    stream->WriteSecond(bytes + 0x50);
}
}   // namespace f4m_142543040

// @f4 0x142543090
namespace f4m_142543090 {
class DispatchInterface142543090_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142543090_34 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface142543090_41 {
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
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_14249ca00(uint64_t);
typedef uint64_t (*MemberCallback142543090_5e)(uint64_t);

uint64_t FUN_142543090(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142543090_20*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value351 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value351;
    reinterpret_cast<DispatchInterface142543090_34*>(arg2)->Invoke(arg1 + 0x48);
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface142543090_41*>(arg2)->Invoke(arg1 + 0x50);
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value681 == 0) {
        return callResult651;
    } else {
        const uint64_t callResult771 = FUN_14249ca00(value681);
        if (static_cast<uint8_t>(callResult771) != 0) {
            return callResult771;
        } else {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            const uint64_t callResult941 = (*reinterpret_cast<const MemberCallback142543090_5e*>(value861 + 0x30))(arg1 + 0x20);
            return callResult941;
        }
    }
}
}   // namespace f4m_142543090

// @f4 0x142543760
namespace f4m_142543760 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142543760 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142543760(Source142543760* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142543760

// @f4 0x142543790
namespace f4m_142543790 {
extern const unsigned char DAT_1430341d0[];
extern const unsigned char DAT_1430341f0[];

extern "C" void* FUN_140282470();
extern "C" void FUN_140282840(void* table, const void* key, void** value);

// src: PDB 1.10.155
struct AutoRegisterCreator {
    const void* vftable;
};

// src: PDB 1.10.155
struct FactoryManager {
    char reserved[8];
    void* factories;
};

// AutoRegisterCreator<MovementAgentPathFollowerVirtual,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> > constructor // src: PDB 1.10.155
AutoRegisterCreator* FUN_142543790(AutoRegisterCreator* thisPtr, const void* arIdentifier)
{
    thisPtr->vftable = DAT_1430341d0;
    AutoRegisterCreator* thisa = thisPtr;
    FactoryManager* manager = (FactoryManager*)FUN_140282470();
    FUN_140282840(&manager->factories, arIdentifier, (void**)&thisa);
    thisPtr->vftable = DAT_1430341f0;
    return thisPtr;
}
}   // namespace f4m_142543790

// @f4 0x1425437e0
namespace f4m_1425437e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerVirtual;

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
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1425437e0

// @f4 0x142543830
namespace f4m_142543830 {
// Vtables stored into the object during construction.
extern void* DAT_1430341d0;
extern void* DAT_143034210;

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
CreatorObject* FUN_142543830(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430341d0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034210;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142543830

// @f4 0x142543920
namespace f4m_142543920 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementAgentPathFollowerVirtual, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementAgentPathFollowerVirtual_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142543920

// @f4 0x142543970
namespace f4m_142543970 {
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

	void* FUN_142543970(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142543970(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142543970

// @f4 0x1425439c0
namespace f4m_1425439c0 {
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

	void* FUN_1425439c0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425439c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425439c0

// @f4 0x142543a10
namespace f4m_142543a10 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerVirtual_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142543a10

// @f4 0x142543a60
namespace f4m_142543a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142542720(void*, int);

void* FUN_142543a60(void* apArg1, int apArg2)
{
    FUN_142542720(apArg1, apArg2);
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
}   // namespace f4m_142543a60

// @f4 0x142543ac0
namespace f4m_142543ac0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerVirtual;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_1425426b0(void* memory);  // MovementAgentPathFollowerVirtual's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerVirtual on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerVirtual, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
    if (memory) {
        return FUN_1425426b0(memory);
    }
    return 0;
}
}   // namespace f4m_142543ac0

// @f4 0x142543b10
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142543b10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142543b10(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142543b10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142543b30
namespace f4m_142543b30 {
struct Obj {
    char m_pad_0x0[0xd8];
    unsigned m_value;
};

unsigned FUN_142543b30(Obj* self) { return (self->m_value >> 7) & 1; }
}   // namespace f4m_142543b30

// @f4 0x142543b40
namespace f4m_142543b40 {
struct Record_142543b40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
};
bool FUN_142543b40(const Record_142543b40* record, unsigned int mask)
{
    return (record->unk18 & mask) != 0;
}
}   // namespace f4m_142543b40

// @f4 0x142543b50
namespace f4m_142543b50 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_143034260;
extern "C" void FUN_1424ef0d0(Obj*);
void FUN_142543b50(Obj* self) { self->m_value = &DAT_143034260; FUN_1424ef0d0(self); }
}   // namespace f4m_142543b50

// @f4 0x142543d00
namespace f4m_142543d00 {
class MovementAgentActorAvoider;

extern void* DAT_146594840;  // an interface id
extern void* DAT_146594c50;  // an interface id

// src: RTTI (slot 3 of MovementAgentActorAvoider's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for DAT_146594840, +0x18 for DAT_146594c50, otherwise null.
void* FUN_142543d00(MovementAgentActorAvoider* object, void* const* id)
{
    void* key = *id;
    if (key == DAT_146594840) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == DAT_146594c50) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace f4m_142543d00

// @f4 0x142543d40
namespace f4m_142543d40 {
class MovementAgentActorAvoider;

extern const void* DAT_146594d48;  // an interface id

struct Registry_142543d40 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorAvoider's vtable); the function's name is not known. Keeps the registry it is given at +0x38 and
// asks it (its second virtual function) for the interface DAT_146594d48, stored at +0x28.
void FUN_142543d40(MovementAgentActorAvoider* object, Registry_142543d40* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142543d40**>(bytes + 0x38) = registry;
    registry->Find(&DAT_146594d48, bytes + 0x28);
}
}   // namespace f4m_142543d40

// @f4 0x142543d70
namespace f4m_142543d70 {
// The name of the empty avoidance state.  src: reasoned name
extern "C" char DAT_146594d48[];

// An avoidance object with a virtual release entry.  src: reasoned name
// (0x142543d70 is MovementAgentActorAvoider, virtual function slot 10)
struct AvoidanceObject
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void SetName(const char* name);
};

// Actor avoidance state: a reference to an avoidance object at +0x38.
// src: RTTI (MovementAgentActorAvoider)
struct MovementAgentActorAvoider
{
    uint8_t unknown000[0x38];   // 0x00
    AvoidanceObject* target;    // 0x38

    void Reset();
};

// src: RTTI (MovementAgentActorAvoider, virtual function slot 10)
void MovementAgentActorAvoider::Reset()
{
    if (this->target != NULL) {
        this->target->SetName(DAT_146594d48);
        this->target = NULL;
    }
}
}   // namespace f4m_142543d70

// @f4 0x142543db0
namespace f4m_142543db0 {
class MovementAgentActorAvoider;

struct Source_142543db0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void FUN_142543db0(MovementAgentActorAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source_142543db0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_142543db0

// @f4 0x142543de0
namespace f4m_142543de0 {
class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(uint32_t& handle) const;
};

// MovementAgent base first; the avoided actor's handle is kept at +0x68.
class MovementAgentActorAvoider
{
public:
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
    uint32_t actorHandle;

    void FUN_142543de0(const IMovementParameters& source);
};

// Copies the actor handle reported by the source into this avoider.
void MovementAgentActorAvoider::FUN_142543de0(const IMovementParameters& source)
{
    uint32_t handle;
    source.Unk04(handle);
    actorHandle = handle;
}
}   // namespace f4m_142543de0

// @f4 0x142543e10
namespace f4m_142543e10 {
extern int DAT_146594d58;
extern unsigned char DAT_146594d50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03660();

void* FUN_142543e10()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        FUN_141b41d40(DAT_146594d50, "Actor Avoider");
        FUN_142936bcc(FUN_142c03660);
    }
    return DAT_146594d50;
}
}   // namespace f4m_142543e10

// @f4 0x142543e70
namespace f4m_142543e70 {
extern int DAT_146594d58;
extern unsigned char DAT_146594d50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03660();

void* FUN_142543e70()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        FUN_141b41d40(DAT_146594d50, "Actor Avoider");
        FUN_142936bcc(FUN_142c03660);
    }
    return DAT_146594d50;
}
}   // namespace f4m_142543e70

// @f4 0x142543ed0
namespace f4m_142543ed0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142543ed0() { return 11; }
}   // namespace f4m_142543ed0

// @f4 0x142543ee0
namespace f4m_142543ee0 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142543ee0() { return 11; }
}   // namespace f4m_142543ee0

// @f4 0x142543ef0
namespace f4m_142543ef0 {
extern int DAT_146594d58;
extern unsigned char DAT_146594d50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03660();

void* FUN_142543ef0()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        FUN_141b41d40(DAT_146594d50, "Actor Avoider");
        FUN_142936bcc(FUN_142c03660);
    }
    return DAT_146594d50;
}
}   // namespace f4m_142543ef0

// @f4 0x142543f50
namespace f4m_142543f50 {
extern int DAT_146594d58;
extern unsigned char DAT_146594d50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03660();

void* FUN_142543f50()
{
    if ((DAT_146594d58 & 1) == 0)
    {
        DAT_146594d58 = DAT_146594d58 | 1;
        FUN_141b41d40(DAT_146594d50, "Actor Avoider");
        FUN_142936bcc(FUN_142c03660);
    }
    return DAT_146594d50;
}
}   // namespace f4m_142543f50

// @f4 0x142543fb0
namespace f4m_142543fb0 {
struct Owner_142543fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual bool IsActive();
};

struct Avoider_142543fb0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Update(void* actor);
};

// src: RTTI (slot 2 of MovementAgentActorAvoider's vtable); the function's name is not known. While the owner (the
// pointer just before this base) is active, updates the avoider at +0x10 with the context's actor (+0x50).
void FUN_142543fb0(char* base, void* unused, char* context)
{
    Owner_142543fb0* owner = *reinterpret_cast<Owner_142543fb0**>(base - 8);
    if (owner->IsActive()) {
        reinterpret_cast<Avoider_142543fb0*>(base + 0x10)->Update(*reinterpret_cast<void**>(context + 0x50));
    }
}
}   // namespace f4m_142543fb0
