// src/f4staging/f4blk_142540000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x14254f0d0
namespace f4m_14254f0d0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_1430355f0[];
extern const void* const DAT_143035610[];

struct FixedString14254f0d0 {
    const char* data;
};

struct FactoryManager14254f0d0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager14254f0d0* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString14254f0d0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14254f0d0 {
    const void* const* vftable;

    AutoRegisterCreator14254f0d0* FUN_14254f0d0(const FixedString14254f0d0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14254f0d0* AutoRegisterCreator14254f0d0::FUN_14254f0d0(const FixedString14254f0d0& name)
{
    vftable = DAT_1430355f0;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_143035610;
    return this;
}
}   // namespace f4m_14254f0d0

// @f4 0x14254f120
namespace f4m_14254f120 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateFollowPath;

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
AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14254f120

// @f4 0x14254f170
namespace f4m_14254f170 {
// Both via the DAT address form (claim 155 rule): literal address bindings.
extern char DAT_1430355f0;      // ??_7?$AutoRegisterFactory@...MovementStateFollowPath...
extern char DAT_143035630;      // ??_7?$AutoRegisterMovementAgentCreator@VMovementStateFollowPath@@@@6B@

extern void* FUN_140282470(void*, void*);
extern void FUN_140282840(void*, void*, void*);
extern void FUN_1424e6dc0(uint8_t, void*);

// Return of call 1: inner member at +8 whose address is taken.
struct R161 {
    uint64_t unk00;         // +0x00
    uint64_t f08;           // +0x08 (address taken)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14254f170 {
public:
    void* vtbl;             // +0x00 (two phase stores)

    Cls14254f170* FUN_14254f170(void* p2, uint8_t flag);
};

Cls14254f170* Cls14254f170::FUN_14254f170(void* p2, uint8_t flag)
{
    Cls14254f170* v = this;
    vtbl = &DAT_1430355f0;
    R161* r = (R161*)FUN_140282470(this, p2);
    FUN_140282840(&r->f08, p2, &v);
    vtbl = &DAT_143035630;
    FUN_1424e6dc0(flag, p2);
    return this;
}
}   // namespace f4m_14254f170

// @f4 0x14254f240
namespace f4m_14254f240 {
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
//   AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_14254f240

// @f4 0x14254f290
namespace f4m_14254f290 {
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

	void* FUN_14254f290(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254f290(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254f290

// @f4 0x14254f2e0
namespace f4m_14254f2e0 {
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

	void* FUN_14254f2e0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254f2e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254f2e0

// @f4 0x14254f330
namespace f4m_14254f330 {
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
//   BSTDerivedCreator<MovementStateFollowPath, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_14254f330

// @f4 0x14254f380
namespace f4m_14254f380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14254e700(void*, int);

void* FUN_14254f380(void* apArg1, int apArg2)
{
    FUN_14254e700(apArg1, apArg2);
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
}   // namespace f4m_14254f380

// @f4 0x14254f3e0
namespace f4m_14254f3e0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateFollowPath@@6B@
extern const void* const DAT_143035438[];
// src: RTTI vtable ??_7MovementStateFollowPath@@6BMovementStateTransformOverride@@@
extern const void* const DAT_1430354b8[];

// MovementStateFollowPath (src: RTTI), 0x28 bytes
struct MovementStateFollowPath {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void FUN_1424e6cc0(MovementStateFollowPath* object);

// src: RTTI (allocates and constructs a MovementStateFollowPath)
MovementStateFollowPath* CreateMovementStateFollowPath()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementStateFollowPath* object = static_cast<MovementStateFollowPath*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementStateFollowPath), 0, false));
    if (object) {
        FUN_1424e6cc0(object);
        object->field20 = 0;
        object->vtable = DAT_143035438;
        object->vtableMovementStateTransformOverride = DAT_1430354b8;
        return object;
    }
    return 0;
}
}   // namespace f4m_14254f3e0

// @f4 0x14254f460
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14254f460 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14254f460(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14254f460
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14254f480
namespace f4m_14254f480 {
// src: PC_PDB_2019 0x14254f480
extern "C" {
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char unk08[0x10];
};

class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    MovementTweenerAgent();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent {
public:
    NiPoint3 p30;
    NiPoint3 p3c;
    unsigned int u48;
    NiPoint3 p4c;
    NiPoint3 p58;
    NiPoint3 p64;
    NiPoint3 p70;
    unsigned int u7c;
    unsigned int u80;
    unsigned int u84;
    char unk88[8];
    unsigned int u90;
    unsigned char b94;
    char unk95[3];
    unsigned long long q98;

    MovementTweenerAgentTargetPosAndVel();
};

// src: PC_PDB_2019 0x14254f480
MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel()
    : u48(0), u7c(0), u80(0), u84(0), u90(0), b94(0), q98(0) {}
}   // namespace f4m_14254f480

// @f4 0x14254f5e0
namespace f4m_14254f5e0 {
uint64_t FUN_1424f7ee0(uint64_t);
uint64_t FUN_1424f7ec0(uint64_t);
uint64_t FUN_1424f7370(uint64_t);
class DispatchInterface14254f5e0_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14254f5e0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_143035688[];
extern unsigned char DAT_143035700[];
extern unsigned char DAT_143035720[];
extern unsigned char DAT_143035738[];
extern unsigned char DAT_146594798[];
extern unsigned char DAT_1465947a0[];

uint64_t FUN_14254f5e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143035688);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_143035700);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_143035720);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_143035738);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (value5 == 0) {
        const uint64_t callResult1 = FUN_1424f7ee0(arg1 + 0x28);
        const uint64_t callResult2 = FUN_1424f7ec0(arg1 + 0x20);
        return FUN_1424f7370(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14254f5e0_53*>(value5)->Invoke(reinterpret_cast<uintptr_t>(DAT_146594798));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14254f5e0_67*>(value8)->Invoke(reinterpret_cast<uintptr_t>(DAT_1465947a0));
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0;
    FUN_1424f7ee0(arg1 + 0x28);
    FUN_1424f7ec0(arg1 + 0x20);
    return FUN_1424f7370(arg1);
}
}   // namespace f4m_14254f5e0

// @f4 0x14254f690
namespace f4m_14254f690 {
class MovementTweenerAgentTargetPosAndVel;

struct Source_14254f690 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x7C.
void FUN_14254f690(MovementTweenerAgentTargetPosAndVel* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = (*reinterpret_cast<Source_14254f690**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14254f690

// @f4 0x14254f6c0
namespace f4m_14254f6c0 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// src: PDB 1.10.155
struct NiPoint3
{
	float x;
	float y;
	float z;

	void SetToZero()
	{
		x = DAT_145c08da0;
		y = DAT_145c08da4;
		z = DAT_145c08da8;
	}
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVelStateData
{
	NiPoint3 PreviousLocation;
	NiPoint3 PreviousEuler;
	float fCurrentTime;
};

// The read stream dispatches through its vtable; the read routine lives at +0x50.
// src: PDB 1.10.155
struct BSPathingStreamRead
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void DoRead_11(bool* value) = 0;
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVel
{
	unsigned char baseClasses[0x30];
	MovementTweenerAgentTargetPosAndVelStateData State;
	NiPoint3 GoalLocation;
	NiPoint3 EndVelocity;
	NiPoint3 GoalRotation;
	NiPoint3 EndRotSpeed;
	unsigned int MyID;
	float fStartTime;
	float fEndTime;
	float fStartTimeRotate;
	float fEndTimeRotate;
	float fClipTime;
	bool UpdateToFaceTarget;

	void FUN_14254f6c0(BSPathingStreamRead* arInitStream);
};

// MovementTweenerAgentTargetPosAndVel::Init
void MovementTweenerAgentTargetPosAndVel::FUN_14254f6c0(BSPathingStreamRead* arInitStream)
{
	State.fCurrentTime = 0.0f;
	State.PreviousLocation.SetToZero();
	State.PreviousEuler.SetToZero();
	GoalLocation.SetToZero();
	GoalRotation.SetToZero();
	EndVelocity.SetToZero();
	EndRotSpeed.SetToZero();
	fStartTime = 0.0f;
	fEndTime = 0.0f;
	fStartTimeRotate = 0.0f;
	fEndTimeRotate = 0.0f;
	fClipTime = 0.0f;
	arInitStream->DoRead_11(&UpdateToFaceTarget);
}
}   // namespace f4m_14254f6c0

// @f4 0x14254f7e0
namespace f4m_14254f7e0 {
class MovementTweenerAgentTargetPosAndVel;

extern const void* DAT_146594798;  // an interface id
extern const void* DAT_1465947a0;  // an interface id

struct Registry_14254f7e0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Keeps the registry at +0x98 and asks it
// for its two interfaces, stored at +0x20 and +0x28.
void FUN_14254f7e0(MovementTweenerAgentTargetPosAndVel* object, Registry_14254f7e0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14254f7e0**>(bytes + 0x98) = registry;
    registry->Find(&DAT_146594798, bytes + 0x20);
    (*reinterpret_cast<Registry_14254f7e0**>(bytes + 0x98))->Find(&DAT_1465947a0, bytes + 0x28);
}
}   // namespace f4m_14254f7e0

// @f4 0x14254f830
namespace f4m_14254f830 {
// FUN_14254f830: MovementTweenerAgentTargetPosAndVel, virtual function slot 10: removes the
// agent's two interfaces from the movement controller and detaches from it.

struct InterfaceID
{
    unsigned char data[0x8];
};

extern InterfaceID DAT_146594798;
extern InterfaceID DAT_1465947a0;

class MovementControllerHost
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void UnregisterInterface(InterfaceID* a_id);
};

class MovementTweenerAgentTargetPosAndVel
{
public:
    void FUN_14254f830();

    unsigned char pad00[0x98];
    MovementControllerHost* controller;
};

void MovementTweenerAgentTargetPosAndVel::FUN_14254f830()
{
    if (controller) {
        controller->UnregisterInterface(&DAT_146594798);
        controller->UnregisterInterface(&DAT_1465947a0);
        controller = 0;
    }
}
}   // namespace f4m_14254f830

// @f4 0x14254f880
namespace f4m_14254f880 {
extern uint32_t DAT_146594f38;  // initialization guard bits
extern BSFixedString DAT_146594f30;

void FUN_141b41d40(BSFixedString* str, const char* text);
void DAT_142c03cb0();
int FUN_142936bcc(void (*function)());

// src: STRING "Target Pos and Vel" (returns the shared name string, interning it on first use)
BSFixedString* GetTargetPosAndVelName()
{
    if (!(DAT_146594f38 & 1)) {
        DAT_146594f38 |= 1;
        FUN_141b41d40(&DAT_146594f30, "Target Pos and Vel");
        FUN_142936bcc(DAT_142c03cb0);
    }
    return &DAT_146594f30;
}
}   // namespace f4m_14254f880

// @f4 0x14254f8e0
namespace f4m_14254f8e0 {
extern int DAT_146594f38;
extern unsigned char DAT_146594f30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03cb0();

void* FUN_14254f8e0()
{
    if ((DAT_146594f38 & 1) == 0)
    {
        DAT_146594f38 = DAT_146594f38 | 1;
        FUN_141b41d40(DAT_146594f30, "Target Pos and Vel");
        FUN_142936bcc(FUN_142c03cb0);
    }
    return DAT_146594f30;
}
}   // namespace f4m_14254f8e0

// @f4 0x14254f940
namespace f4m_14254f940 {
// Returns a fixed byte-sized constant.
unsigned char FUN_14254f940() { return 20; }
}   // namespace f4m_14254f940

// @f4 0x14254f950
namespace f4m_14254f950 {
// Returns a fixed byte-sized constant.
unsigned char FUN_14254f950() { return 20; }
}   // namespace f4m_14254f950

// @f4 0x14254ffb0
namespace f4m_14254ffb0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	float f34;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	float f70;
	float f74;
	float f78;
	char pad7c[0x4];
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
	unsigned char u94;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
};



void FUN_14254ffb0(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V1(apThis->f5c);
	apArg1->V1(apThis->f60);
	apArg1->V1(apThis->f64);
	apArg1->V1(apThis->f68);
	apArg1->V1(apThis->f6c);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V10(apThis->u94);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}
}   // namespace f4m_14254ffb0
