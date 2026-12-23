// src/f4staging/f4blk_142550000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x142550140
namespace f4m_142550140 {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void ReadUInt64(unsigned __int64& arValue);
    virtual void ReadInt64(__int64& arValue);
    virtual void ReadUInt32(unsigned int& arValue);
    virtual void ReadInt32(int& arValue);
    virtual void ReadUInt16(unsigned short& arValue);
    virtual void ReadInt16(short& arValue);
    virtual void ReadUInt8(unsigned char& arValue);
    virtual void ReadInt8(char& arValue);
    virtual void ReadBool(bool& arValue);
};

inline void LoadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class IMovementControllerRegisterInterface;

class MovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();

protected:
    unsigned int uiRefCount;
    void* pMovementController;
    void* pMovementAgentData;
};

class IMovementSetCorrectionData
{
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState
{
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState
{
public:
    struct StateData
    {
        NiPoint3 Location;
        NiPoint3 Rotation;
        float fTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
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
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: PC_PDB_2019 0x142550140
void MovementTweenerAgentTargetPosAndVel::LoadGame(BSPathingStreamRead& arStream)
{
    LoadPoint(arStream, GoalLocation);
    LoadPoint(arStream, EndVelocity);
    LoadPoint(arStream, GoalRotation);
    LoadPoint(arStream, EndRotSpeed);
    arStream.ReadFloat(fStartTime);
    arStream.ReadFloat(fEndTime);
    arStream.ReadFloat(fClipTime);
    arStream.ReadFloat(State.fTime);
    LoadPoint(arStream, State.Location);
    LoadPoint(arStream, State.Rotation);
    arStream.ReadBool(UpdateToFaceTarget);
    arStream.ReadFloat(fStartTimeRotate);
    arStream.ReadFloat(fEndTimeRotate);
}
}   // namespace f4m_142550140

// @f4 0x1425502d0
namespace f4m_1425502d0 {
struct Vec3_1425502d0
{
    float x, y, z;
};

struct Params_1425502d0
{
    char pad00[0x0c];
    Vec3_1425502d0 position;        // 0x0c
    char pad18[0x3c - 0x18];
    Vec3_1425502d0 velocity;        // 0x3c
    char pad48[0x54 - 0x48];
    Vec3_1425502d0 target;          // 0x54
    float values[5];                // 0x60
};

struct Agent_1425502d0
{
    char pad00[0x20];
};

void FUN_142550370(Agent_1425502d0* self, Params_1425502d0* params, Vec3_1425502d0* position,
                   Vec3_1425502d0* velocity, Vec3_1425502d0* target,
                   float a, float b, float c, float d, float e);

struct Tweener_1425502d0
{
    Agent_1425502d0* Agent() { return (Agent_1425502d0*)((char*)this - 0x20); }
    void FUN_1425502d0(Params_1425502d0* p);
};

void Tweener_1425502d0::FUN_1425502d0(Params_1425502d0* p)
{
    FUN_142550370(Agent(), p, &p->position, &p->velocity, &p->target,
                  p->values[0], p->values[1], p->values[2], p->values[3], p->values[4]);
}
}   // namespace f4m_1425502d0

// @f4 0x142550330
namespace f4m_142550330 {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 1 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Answers whether
// the time at +0x20 lies in the window [+0x58, +0x5C).
bool FUN_142550330(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float time = fields[0x20 / 4];
    return time >= fields[0x58 / 4] && !(time >= fields[0x5C / 4]);
}
}   // namespace f4m_142550330

// @f4 0x142550350
namespace f4m_142550350 {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 2 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Returns the time
// left until the end of the window (+0x5C minus +0x20), or 0 when none is left.
float FUN_142550350(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float left = fields[0x5C / 4] - fields[0x20 / 4];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace f4m_142550350

// @f4 0x142550370
namespace f4m_142550370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x18];
    unsigned char m30;
    uint8_t pad31[0xb];
    unsigned char m3c;
    uint8_t pad3d[0xf];
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    float m80;
    float m84;
    float m88;
    float m8c;
    float m90;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
};

struct Object4
{
    int m0;
    int m4;
    int m8;
};

struct Object5
{
    int m0;
    int m4;
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, Object3*, Object4*);
    virtual void vf4(void*);
};

void FUN_142550370(Object2* apArg1, Object* apArg2, Object3* apArg3, Object4* apArg4, Object5* apArg5, float apArg6, float apArg7, float apArg8, float apArg9, float apArg10)
{
    apArg1->m4c = apArg2->m0;
    apArg1->m50 = apArg2->m4;
    apArg1->m54 = apArg2->m8;
    apArg1->m64 = apArg3->m0;
    apArg1->m68 = apArg3->m4;
    apArg1->m6c = apArg3->m8;
    apArg1->m58 = apArg4->m0;
    apArg1->m5c = apArg4->m4;
    apArg1->m60 = apArg4->m8;
    apArg1->m70 = apArg5->m0;
    apArg1->m74 = apArg5->m4;
    (&apArg1->m78)[0] = apArg5->m8;
    Object6* value2 = apArg1->m10;
    apArg1->m80 = apArg6;
    apArg1->m84 = apArg7;
    apArg1->m88 = apArg8;
    apArg1->m8c = apArg9;
    apArg1->m90 = apArg10;
    value2->vf3(&apArg1->m30, apArg3, apArg4);
    apArg1->m10->vf4(&apArg1->m3c);
}
}   // namespace f4m_142550370

// @f4 0x142550440
namespace f4m_142550440 {
extern "C" {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern char  DAT_1465946a8;
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline NiPoint3A operator-(NiPoint3A a, const NiPoint3A& b)
{
    *reinterpret_cast<__m128*>(&a) =
        _mm_sub_ps(*reinterpret_cast<const __m128*>(&a),
                   *reinterpret_cast<const __m128*>(&b));
    return a;
}

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual void* vf1() = 0;
    virtual void* vf2() = 0;
    virtual void* GetController(const char* a) = 0;   // +0x18
};

class IAnimDeltaInterface {
public:
    virtual ~IAnimDeltaInterface() {}
    virtual void vf1() = 0;
    virtual void GetAnimDeltas(float time, NiPoint3A& outDelta, NiPoint3A& outRotDelta) = 0;  // +0x10
};

class IMovementQueryInterface {
public:
    virtual ~IMovementQueryInterface() {}
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void GetCurrentLocation(NiPoint3A& out) = 0;  // +0x18
    virtual void GetCurrentEuler(NiPoint3A& out) = 0;     // +0x20
};

class MovementTweenerAgent {
public:
    virtual ~MovementTweenerAgent() {}
    uint64_t field08;
    IMovementQueryInterface* pQuery;
    uint64_t field18;
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData() {}
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState() {}
};

struct StateData {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t f12;
    uint32_t f16;
    uint32_t f20;
    float f24;
};

class MovementTweenerAgentTargetPosAndVel
    : public MovementTweenerAgent
    , public IMovementSetCorrectionData
    , public IMovementQueryTweenerState
{
public:
    StateData State;                                   // +0x30
    NiPoint3 GoalLocation;                             // +0x4C
    NiPoint3 EndVelocity;                              // +0x58
    NiPoint3 GoalRotation;                             // +0x64
    NiPoint3 EndRotSpeed;                              // +0x70
    uint32_t MyID;                                     // +0x7C
    float fStartTime;                                  // +0x80
    float fEndTime;                                    // +0x84
    float fStartTimeRotate;                            // +0x88
    float fEndTimeRotate;                              // +0x8C
    float fClipTime;                                   // +0x90
    bool UpdateToFaceTarget;                           // +0x94
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98

    // src: PC_PDB_2019 0x142550440
    void GetCorrectionLocations(NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal);
};

void MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations(
    NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal)
{
    NiPoint3A remainingAnimDelta(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    NiPoint3A remainingAnimRotDelta(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);

    IMovementControllerRegisterInterface* const reg = pRegisterInterface;
    if (reg) {
        void* const controller = reg->GetController(&DAT_1465946a8);
        if (controller) {
            static_cast<IAnimDeltaInterface*>(controller)->GetAnimDeltas(
                fClipTime - State.f24, remainingAnimDelta, remainingAnimRotDelta);
        }
    }

    NiPoint3A currentLocation;
    pQuery->GetCurrentLocation(currentLocation);

    arOutDeltaToGoal.x = GoalLocation.x;
    arOutDeltaToGoal.y = GoalLocation.y;
    arOutDeltaToGoal.z = GoalLocation.z;
    arOutDeltaToGoal = arOutDeltaToGoal - currentLocation;
    arOutDeltaToGoal = arOutDeltaToGoal - remainingAnimDelta;

    NiPoint3A currentEuler;
    pQuery->GetCurrentEuler(currentEuler);

    arOutDeltaRotToGoal.x = GoalRotation.x;
    arOutDeltaRotToGoal.y = GoalRotation.y;
    arOutDeltaRotToGoal.z = GoalRotation.z;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - currentEuler;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - remainingAnimRotDelta;
}
}   // namespace f4m_142550440

// @f4 0x142550560
namespace f4m_142550560 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143035778[];
extern const void* const DAT_143035798[];

struct FixedString142550560 {
    const char* data;
};

struct FactoryManager142550560 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager142550560* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString142550560& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator142550560 {
    const void* const* vftable;

    AutoRegisterCreator142550560* FUN_142550560(const FixedString142550560& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator142550560* AutoRegisterCreator142550560::FUN_142550560(const FixedString142550560& name)
{
    vftable = DAT_143035778;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_143035798;
    return this;
}
}   // namespace f4m_142550560

// @f4 0x1425505b0
namespace f4m_1425505b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentTargetPosAndVel;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1425505b0

// @f4 0x142550600
namespace f4m_142550600 {
// src: RTTI - vtables of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>,
// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> and AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>
extern void* DAT_143035778;
extern void* DAT_1430357b8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering movement-agent creator: only the vtable pointer is touched here.
struct AutoRegisterMovementAgentCreator {
    void* vtable;
};

FactoryBase* FUN_140282470(AutoRegisterMovementAgentCreator* object);
void FUN_140282840(void* subobject, void* manager, AutoRegisterMovementAgentCreator** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator for MovementTweenerAgentTargetPosAndVel: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
AutoRegisterMovementAgentCreator* FUN_142550600(AutoRegisterMovementAgentCreator* object, void* manager, bool flag)
{
    object->vtable = &DAT_143035778;
    AutoRegisterMovementAgentCreator* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430357b8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142550600

// @f4 0x142550740
namespace f4m_142550740 {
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
//   AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142550740

// @f4 0x142550790
namespace f4m_142550790 {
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

	void* FUN_142550790(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142550790(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142550790

// @f4 0x1425507e0
namespace f4m_1425507e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct MovementAgentCreatorDispatch;
extern const MovementAgentCreatorDispatch DAT_142c69048;

struct MovementAgentCreator {
    const MovementAgentCreatorDispatch* dispatch;
};

MovementAgentCreator* FUN_1425507e0(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->dispatch = &DAT_142c69048;
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1425507e0

// @f4 0x142550830
namespace f4m_142550830 {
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
//   BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142550830

// @f4 0x142550880
namespace f4m_142550880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14254f5e0(void*, int);

void* FUN_142550880(void* apArg1, int apArg2)
{
    FUN_14254f5e0(apArg1, apArg2);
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
}   // namespace f4m_142550880

// @f4 0x1425508e0
namespace f4m_1425508e0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentTargetPosAndVel;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_14254f480(void* memory);  // MovementTweenerAgentTargetPosAndVel's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentTargetPosAndVel on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return FUN_14254f480(memory);
    }
    return 0;
}
}   // namespace f4m_1425508e0

// @f4 0x142550930
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142550930 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142550930(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142550930
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142550950
namespace f4m_142550950 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	unsigned int u18;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_142550950(Object* apThis)
{
	apThis->u18 = 0;
	apThis->f0 = DAT_145c08da0;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->fc = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apThis->f10 = v0;
	apThis->f14 = DAT_145c08da8;
}
}   // namespace f4m_142550950

// @f4 0x1425509b0
namespace f4m_1425509b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    uint8_t pad3c[0x4];
    int m40; // +0x40
    uint8_t pad44[0xc];
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_143035838[];
extern unsigned char DAT_1430358b0[];
extern unsigned char DAT_1430358d8[];
void FUN_1424e8480(void*);

void* FUN_1425509b0(Object* apArg1)
{
    FUN_1424e8480(apArg1);
    apArg1->m0 = DAT_143035838;
    apArg1->m18 = DAT_1430358b0;
    apArg1->m20 = DAT_1430358d8;
    apArg1->m30 = DAT_145c08da0;
    apArg1->m34 = DAT_145c08da4;
    apArg1->m38 = DAT_145c08da8;
    (&apArg1->m40)[0] = 0;
    apArg1->m50 = DAT_145c08da0;
    apArg1->m54 = DAT_145c08da4;
    (&apArg1->m58)[0] = DAT_145c08da8;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace f4m_1425509b0

// @f4 0x142550a50
namespace f4m_142550a50 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_146594f68;
extern FixedString DAT_146594f60;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142c03cd0();

// The "Store Planner Output" name, built on first use and released at exit.
const FixedString* FUN_142550a50()
{
    if (!(DAT_146594f68 & 1))
    {
        DAT_146594f68 |= 1;
        FUN_141b41d40(&DAT_146594f60, "Store Planner Output");
        FUN_142936bcc(DAT_142c03cd0);
    }
    return &DAT_146594f60;
}
}   // namespace f4m_142550a50

// @f4 0x142550ac0
namespace f4m_142550ac0 {
extern int DAT_146594f68;
extern unsigned char DAT_146594f60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03cd0();

void* FUN_142550ac0()
{
    if ((DAT_146594f68 & 1) == 0)
    {
        DAT_146594f68 = DAT_146594f68 | 1;
        FUN_141b41d40(DAT_146594f60, "Store Planner Output");
        FUN_142936bcc(FUN_142c03cd0);
    }
    return DAT_146594f60;
}
}   // namespace f4m_142550ac0

// @f4 0x142550b20
namespace f4m_142550b20 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142550b20() { return 21; }
}   // namespace f4m_142550b20

// @f4 0x142550b30
namespace f4m_142550b30 {
class MovementHandlerAgentStorePlannerOutput;

extern const void* DAT_1465946b0;  // an interface id

struct Registry_142550b30 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface DAT_1465946b0, stored at +0x20.
void FUN_142550b30(MovementHandlerAgentStorePlannerOutput* object, Registry_142550b30* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142550b30**>(bytes + 0x60) = registry;
    registry->Find(&DAT_1465946b0, bytes + 0x20);
}
}   // namespace f4m_142550b30

// @f4 0x142550b60
namespace f4m_142550b60 {
class MovementHandlerAgentStorePlannerOutput;

extern const void* DAT_1465946b0;

struct Registry_142550b60 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Withdraws the interface DAT_1465946b0 from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void FUN_142550b60(MovementHandlerAgentStorePlannerOutput* object)
{
    Registry_142550b60*& registry = *reinterpret_cast<Registry_142550b60**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&DAT_1465946b0);
        registry = 0;
    }
}
}   // namespace f4m_142550b60

// @f4 0x142550ba0
namespace f4m_142550ba0 {
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta  // src: PC_PDB_2019 0x142550ba0


// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, the conversion to __m128, operator-, operator=)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QEulerAngles, QSpeed, SetEulerAnglesAndSpeed and its parameters)
class MovementVector
{
public:
    const NiPoint3A& QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAnglesAndSpeed(const NiPoint3& arEulerAngles, float afSpeed)
    {
        EulerAngles = arEulerAngles;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

class BSPathingLocation;

// src: PDB 1.10.155 (virtual slots 0-4, GetEulerAngles and its parameter)
struct IMovementState
{
    void GetEulerAngles(NiPoint3& arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, member, destructor)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (destructor)
struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

class BSFixedString;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

// src: PDB 1.10.155 (members)
struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

struct MovementHandlerAgentUpdateDataLargeDelta;

// src: PDB 1.10.155 (base, virtual slots 1-3)
struct IMovementHandlerAgent : public IPipelineStageInterface
{
    virtual const BSFixedString& GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta&) = 0;
};

// src: PDB 1.10.155 (bases)
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
};

// src: PDB 1.10.155 (destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base)
class IMovementQueryDesiredDeltas : public IMovementInterface
{
};

// src: PDB 1.10.155 (members; the two arenas before Translation are one gap)
struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t unknown000[0x80];
    MovementVector Translation;
    NiPoint3 Angle;
};

class IMovementControllerRegisterInterface;

// src: PDB 1.10.155 (bases, members, UpdateSmallDelta's access)
class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData
    {
        MovementVector Translation;
        NiPoint3 Angle;
    };

private:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

public:
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPoint3 eulerAngles;
    pMovementState->GetEulerAngles(eulerAngles);
    State.Angle = arUpdateData.rUpdateData.Angle - eulerAngles;
    State.Translation.SetEulerAnglesAndSpeed(arUpdateData.rUpdateData.Translation.QEulerAngles() - eulerAngles,
                                             arUpdateData.rUpdateData.Translation.QSpeed());
}
}   // namespace f4m_142550ba0

// @f4 0x142550c60
namespace f4m_142550c60 {
class MovementHandlerAgentStorePlannerOutput;

void FUN_142550c60(MovementHandlerAgentStorePlannerOutput*)
{
}
}   // namespace f4m_142550c60

// @f4 0x142550c70
namespace f4m_142550c70 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float FUN_142550c70(Obj* self) { return self->m_value; }
}   // namespace f4m_142550c70

// @f4 0x142550c80
namespace f4m_142550c80 {
struct FUN_142550c80_Sub {
    void* vtable;
};

struct FUN_142550c80_Out {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void FUN_142550c80(void* self, FUN_142550c80_Out* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    FUN_142550c80_Sub* sub = *reinterpret_cast<FUN_142550c80_Sub**>(base - 0x10);
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(FUN_142550c80_Sub*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[4]);
    uint8_t local[8];
    func(sub, local);
    out->unk00 = *reinterpret_cast<uint32_t*>(base + 0x10);
    out->unk04 = *reinterpret_cast<uint32_t*>(base + 0x14);
    out->unk08 = *reinterpret_cast<float*>(base + 0x18) - *reinterpret_cast<float*>(local + 8);
}
}   // namespace f4m_142550c80

// @f4 0x142550cd0
namespace f4m_142550cd0 {
struct Vec3_142550cd0 {
    float x;
    float y;
    float z;
};

struct Cls_142550cd0 {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
};

extern "C" void FUN_142550cd0(Cls_142550cd0* self, Vec3_142550cd0* out)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 0x10);
    void** vtable = *reinterpret_cast<void***>(obj);
    Vec3_142550cd0 tmp;
    reinterpret_cast<void(__fastcall*)(void*, Vec3_142550cd0*)>(vtable[4])(obj, &tmp);
    out->x = self->f30;
    out->y = self->f34;
    out->z = self->f38;
    out->x -= tmp.x;
    out->y -= tmp.y;
    out->z -= tmp.z;
}
}   // namespace f4m_142550cd0

// @f4 0x142550d40
namespace f4m_142550d40 {
class Writer_142550d40 {
public:
    virtual void Entry00();
    virtual void WriteFloat(float value);
};

struct Settings_142550d40 {
    uint8_t unk00[0x30];
    float value30;
    float value34;
    float value38;
    uint32_t unk3c;
    float value40;
    uint8_t unk44[0xc];
    float value50;
    float value54;
    float value58;
};

void FUN_142550d40(Settings_142550d40* self, Writer_142550d40* writer)
{
    writer->WriteFloat(self->value30);
    writer->WriteFloat(self->value34);
    writer->WriteFloat(self->value38);
    writer->WriteFloat(self->value40);
    writer->WriteFloat(self->value50);
    writer->WriteFloat(self->value54);
    writer->WriteFloat(self->value58);
}
}   // namespace f4m_142550d40

// @f4 0x142550dd0
namespace f4m_142550dd0 {
class Stream_142550dd0
{
public:
    virtual void v00();
    virtual void Value(void* value);
};

struct Output_142550dd0
{
    char pad00[0x30];
    float a;            // 0x30
    float b;            // 0x34
    float c;            // 0x38
    char pad3c[4];
    float d;            // 0x40
    char pad44[0x50 - 0x44];
    uint32_t e;         // 0x50
    uint32_t f;         // 0x54
    uint32_t g;         // 0x58

    void FUN_142550dd0(Stream_142550dd0* stream);
};

void Output_142550dd0::FUN_142550dd0(Stream_142550dd0* stream)
{
    struct V3 { float x, y, z; } v; float w;
    stream->Value(&v.x);
    stream->Value(&v.y);
    stream->Value(&v.z);
    stream->Value(&w);
    a = v.x; b = v.y; c = v.z; d = w;
    stream->Value(&e);
    stream->Value(&f);
    stream->Value(&g);
}
}   // namespace f4m_142550dd0

// @f4 0x142550e80
namespace f4m_142550e80 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142550e80

// @f4 0x142550ed0
namespace f4m_142550ed0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void FUN_140282840(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* FUN_140282470();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::FUN_140282470()->factories.FUN_140282840(key, factory);
    }

    AutoRegisterFactory* FUN_142550ed0(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > StorePlannerOutputFactory;

template <>
StorePlannerOutputFactory* StorePlannerOutputFactory::FUN_142550ed0(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_142550ed0

// @f4 0x142550f20
namespace f4m_142550f20 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* FUN_142550f20(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char DAT_143035920[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_143035960[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* FUN_140282470();                                   // src: PDB 1.10.155 — QInstance
extern "C" void FUN_140282840(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void FUN_1424e6dc0(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::FUN_142550f20(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &DAT_143035920;

    FactoryManager* instance = FUN_140282470();
    FUN_140282840(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &DAT_143035960;
    FUN_1424e6dc0(aucSaveType, arIdentifier);
    return this;
}
}   // namespace f4m_142550f20
