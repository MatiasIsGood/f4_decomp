// src/f4staging/f4blk_142500000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x142504010
namespace f4m_142504010 {
struct CheckGoalReachedFunctor;

struct Visitor_142504010 {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckGoalReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void FUN_142504010(CheckGoalReachedFunctor* object, Visitor_142504010* visitor)
{
    visitor->Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace f4m_142504010

// @f4 0x142504030
namespace f4m_142504030 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1425678e0(ConstructedObject* object);

extern const char DAT_1430307d0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_142504030(ConstructedObject* object)
{
    FUN_1425678e0(object);
    object->vtable = &DAT_1430307d0;
    return object;
}
}   // namespace f4m_142504030

// @f4 0x142504080
namespace f4m_142504080 {
struct CheckStoppedMovingFunctor;

extern const float DAT_142c4b1b8;  // a float threshold

struct Mover_142504080 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetSpeed();
};

// src: RTTI (slot 1 of CheckStoppedMovingFunctor's vtable); the function's name is not known. Answers whether the speed
// the context's mover (+0x30) reports is below the threshold DAT_142c4b1b8.
bool FUN_142504080(CheckStoppedMovingFunctor* object, char* context)
{
    return !((*reinterpret_cast<Mover_142504080**>(context + 0x30))->GetSpeed() >= DAT_142c4b1b8);
}
}   // namespace f4m_142504080

// @f4 0x1425040b0
namespace f4m_1425040b0 {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void Plan() = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

class __declspec(novtable) IMovementPlayIdleResult {
public:
    virtual void FinishIdle() = 0;
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual void Tween() = 0;
};

class __declspec(novtable) PathFollowerBase_FUN_1424e6cc0
    : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
      public IMovementQueryPathFollowing, public IMovementSetPathFollowing,
      public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    PathFollowerBase_FUN_1424e6cc0() throw();
};

struct PathState_FUN_142567b20 {
    PathState_FUN_142567b20() throw();
    unsigned char storage[0x18];
};
struct PathState_FUN_142569f40 {
    PathState_FUN_142569f40() throw();
    unsigned char storage[0x28];
};
struct PathState_FUN_1425680a0 {
    PathState_FUN_1425680a0() throw();
    unsigned char storage[0x40];
};
struct PathState_FUN_142568fe0 {
    PathState_FUN_142568fe0() throw();
    unsigned char storage[0x30];
};
struct PathState_FUN_1425693a0 {
    PathState_FUN_1425693a0() throw();
    unsigned char storage[0x28];
};

class __declspec(novtable) PathCheck_FUN_1425678e0 {
public:
    PathCheck_FUN_1425678e0() throw();
    virtual bool Evaluate() = 0;
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
};

extern const float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
extern const float DAT_1438487e0, DAT_1438487e4, DAT_1438487e8;

class CheckParameterReachedFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckParameterReachedFunctor() : parameter(0) {}
    virtual bool Evaluate();
private:
    uint32_t parameter;
};

class CheckGoalReachedFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckGoalReachedFunctor() : goal(0) {}
    virtual bool Evaluate();
private:
    uint32_t goal;
};

#pragma pack(push, 4)
class CheckStoppedMovingFunctor : public PathCheck_FUN_1425678e0 {
public:
    CheckStoppedMovingFunctor() {
        position.x = DAT_145c08da0;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
    }
    virtual bool Evaluate();
private:
    Position position;
};

#pragma pack(pop)

struct BSSpinLock_FUN_141b10910 : BSSpinLock {
    BSSpinLock_FUN_141b10910() throw();
};

struct MotionMeasurement {
    float distance;
    float elapsed;
    void Reset() {
        distance = FLT_MAX;
        elapsed = 0.0f;
    }
};

struct MotionState {
    float distance;
    float elapsed;
    MotionState() : distance(FLT_MAX), elapsed(0.0f) {}
};

class MovementAgentPathFollowerStandard : public PathFollowerBase_FUN_1424e6cc0 { // src: named vtables
public:
    MovementAgentPathFollowerStandard();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();
    virtual void FinishIdle();
    virtual void Handle();
    virtual void Tween();

private:
    PathState_FUN_142567b20 path;
    PathState_FUN_142569f40 pathTiming;
    PathState_FUN_1425680a0 steering;
    PathState_FUN_142568fe0 progress;
    PathState_FUN_1425693a0 transitions;
    CheckParameterReachedFunctor parameterCheck;
    CheckGoalReachedFunctor goalCheck;
    CheckStoppedMovingFunctor stoppedCheck;
    Position previousPosition;
    uint32_t positionTag[2];
    Position desiredPosition;
    uint32_t desiredTag;
    Position direction;
    uint32_t directionTag;
    MotionState motion;
    uint64_t pathFlags;
    BSSpinLock_FUN_141b10910 lock;
    uint32_t requests;
    void* activePath;
    void* plannedPath;
    void* transition;
    void* notification;
    void* source;
    void* destination;
    uint32_t statePadding;
    MotionMeasurement previousMotion;
    int32_t pathIndex;
    void* owner;
    bool pending;
};

MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard()
    : previousPosition(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8),
      desiredPosition(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8),
      direction(DAT_1438487e0, DAT_1438487e4, DAT_1438487e8),
      motion(), pathFlags(0) {
    requests = 0;
    activePath = 0;
    plannedPath = 0;
    transition = 0;
    notification = 0;
    source = 0;
    destination = 0;
    previousMotion.Reset();
    pathIndex = -1;
    owner = 0;
    pending = false;
}
}   // namespace f4m_1425040b0

// @f4 0x142504300
namespace f4m_142504300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    unsigned char m68; // +0x68
    uint8_t pad69[0x27];
    unsigned char m90; // +0x90
    uint8_t pad91[0x3f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x27];
    unsigned char m128; // +0x128
    uint8_t pad129[0xf];
    unsigned char m138; // +0x138
    uint8_t pad139[0xf];
    unsigned char m148; // +0x148
    uint8_t pad149[0x4f];
    Object2* m198; // +0x198
    uint8_t pad1a0[0x10];
    Object7* m1b0; // +0x1b0
    Object6* m1b8; // +0x1b8
    Object5* m1c0; // +0x1c0
    Object4* m1c8; // +0x1c8
    Object3* m1d0; // +0x1d0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x16b];
    unsigned char m170; // +0x170
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    void* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};


extern int DAT_1438cce00;
extern unsigned char DAT_143030658[];
extern unsigned char DAT_143030748[];
extern unsigned char DAT_143030780[];
extern unsigned char DAT_1430307a8[];
extern unsigned char DAT_1430307d0[];
extern unsigned char DAT_1430307f8[];
extern unsigned char DAT_143030870[];
extern unsigned char DAT_143030898[];
extern unsigned char DAT_1430308d8[];
extern unsigned char DAT_1430309c8[];
extern unsigned char DAT_1430309e0[];
extern unsigned char DAT_143030a08[];
extern unsigned char DAT_143030a30[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1465948d8[];
extern unsigned char DAT_1465948e0[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_14249c4f0(void*);
void FUN_1424e6d00(void*);
void* FUN_1424ef0d0(void*);
void* FUN_1424ef0f0(void*);
void* FUN_1424f3b40(void*);
void* FUN_142536d40(void*);
void* FUN_142567900(void*);
void* FUN_142567b50(void*);
void* FUN_142568110(void*);
void* FUN_142569040(void*);
void* FUN_1425693f0(void*);
void* FUN_142569fb0(void*);

void FUN_142504300(Object* apArg1)
{
    apArg1->m0 = DAT_1430307f8;
    apArg1->m18 = DAT_143030870;
    apArg1->m20 = DAT_143030898;
    apArg1->m28 = DAT_1430308d8;
    apArg1->m30 = DAT_1430309c8;
    apArg1->m38 = DAT_1430309e0;
    apArg1->m40 = DAT_143030a08;
    apArg1->m48 = DAT_143030a30;
    if (apArg1->m198 != 0)
    {
        apArg1->m198->vf4(DAT_1465948e0);
        apArg1->m198->vf4(DAT_1465948d8);
        apArg1->m198 = 0;
    }
    if (apArg1->m1d0 != 0)
    {
        Object3* value3 = apArg1->m1d0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m1d0->m8);
        if (count0 == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m1c8 != 0)
    {
        Object4* value5 = apArg1->m1c8;
        if (_InterlockedDecrement((long*)&apArg1->m1c8->m8) == 0)
        {
            value5->vf1();
        }
    }
    void* value12 = apArg1->m1c0;
    if (apArg1->m1c0 != 0)
    {
        Object5* value7 = apArg1->m1c0;
        if (_InterlockedDecrement((long*)&apArg1->m1c0->m0) == 0)
        {
            FUN_141b41e60(&value7->m170);
            FUN_142536d40(&value7->m4);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value7, 0);
        }
        value12 = value7;
    }
    void* value17 = apArg1->m1b8;
    if (apArg1->m1b8 != 0)
    {
        void* value13 = apArg1->m1b8;
        if (_InterlockedDecrement((long*)&apArg1->m1b8->m0) == 0)
        {
            FUN_14249c4f0(value13);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value13, 0);
        }
        value17 = value13;
    }
    if (apArg1->m1b0 != 0)
    {
        Object7* value18 = apArg1->m1b0;
        if (_InterlockedDecrement((long*)&apArg1->m1b0->m8) == 0)
        {
            value18->vf0(1);
        }
    }
    Object8* sub = (Object8*)&apArg1->m148;
    sub->m0 = DAT_1430307d0;
    FUN_142567900(sub);
    Object9* sub2 = (Object9*)&apArg1->m138;
    sub2->m0 = DAT_1430307a8;
    FUN_142567900(sub2);
    Object10* sub3 = (Object10*)&apArg1->m128;
    sub3->m0 = DAT_143030780;
    FUN_142567900(sub3);
    FUN_1425693f0(&apArg1->m100);
    FUN_142569040(&apArg1->md0);
    FUN_142568110(&apArg1->m90);
    FUN_142569fb0(&apArg1->m68);
    FUN_142567b50(&apArg1->m50);
    FUN_1424ef0f0(&apArg1->m48);
    FUN_1424ef0f0(&apArg1->m40);
    FUN_1424f3b40(&apArg1->m38);
    apArg1->m30 = DAT_143030748;
    FUN_1424ef0d0(&apArg1->m30);
    apArg1->m28 = DAT_143030658;
    FUN_1424ef0d0(&apArg1->m28);
    FUN_1424ef0f0(&apArg1->m20);
    FUN_1424ef0f0(&apArg1->m18);
    FUN_1424e6d00(apArg1);
}
}   // namespace f4m_142504300

// @f4 0x142504590
namespace f4m_142504590 {
extern uint64_t DAT_146594840;
extern uint64_t DAT_146594c50;
extern uint64_t DAT_146594628;
extern uint64_t DAT_146594748;

struct Object_142504590
{
    uint8_t unk00[0x18];
    uint8_t field18[8];   
    uint8_t field20[0x20]; 
    uint8_t field40[8];   
    uint8_t field48[8];   
};

void* FUN_142504590(Object_142504590* object, uint64_t* type)
{
    uint64_t key = *type;
    void* result = 0;

    if (key == DAT_146594840)
    {
        if (object != 0)
            result = &object->field20;
    }
    else if (key == DAT_146594c50)
    {
        if (object != 0)
            result = &object->field18;
    }
    else if (key == DAT_146594628)
    {
        if (object != 0)
            result = &object->field40;
    }
    else if (key == DAT_146594748)
    {
        if (object != 0)
            result = &object->field48;
    }
    return result;
}
}   // namespace f4m_142504590

// @f4 0x1425045f0
namespace f4m_1425045f0 {
extern const NiPoint3 DAT_145c08da0;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {
        x = DAT_145c08da0.x;
        y = DAT_145c08da0.y;
        z = DAT_145c08da0.z;
    }
};

class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution* self) throw();
class BSPathingSolution {
public:
    long refCount;
    ~BSPathingSolution() { FUN_14249c4f0(this); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() { T* old = ptr; if (old && !_InterlockedDecrement(&old->refCount)) delete old; }
};
struct IMovementState {
    virtual void unresolved_vfunc_0();
    virtual unsigned DoGetNumericID() const;
    virtual void unresolved_vfunc_2();
    virtual void GetPosition(NiPoint3A&) const;
};
class IMovementControllerRegisterInterface;
struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentRotation;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    char movementParameters[0x28];
    PathFollowerStateUpdateData(const BSTSmartPointer<BSPathingRequest>&, const BSTSmartPointer<BSPathingSolution>&,
        const IMovementState&, IMovementControllerRegisterInterface*, const NiPoint3A&, float, float, float);
};
class IMovementQueryPathFollowing {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual bool FindClosestPointOnPath(const NiPoint3A&, float&, NiPoint3A&, NiPoint3A&) const;
    virtual void unresolved_vfunc_17();
    virtual bool GetDistanceToStoppingPoint(float&) const;
};
class MovementAgent {
public:
    virtual void Activate();
    char movementAgentState[8];
    IMovementState* pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class PathFollowerStateKeepLastDirection {
public:
    void Init(const NiPoint3A&);
    char keepDirectionState[0x30];
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
                                         public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    void Activate();
private:
    void ResetLastMovementEuler();
    void StartMovingOnPathAfterRotation();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData&) throw();
    char beforeKeepDirection[0xa0];
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    char beforeLastMovement[0x70];
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    char Lock[8];
    int eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};
// src: PC_PDB_2019 0x1425045f0
void MovementAgentPathFollowerStandard::Activate() {
    MyID = pMovementState->DoGetNumericID();
    ResetLastMovementEuler();
    switch (eState) {
    case 3: {
        NiPoint3A currentPosition_WS;
        NiPoint3A unused;
        pMovementState->GetPosition(currentPosition_WS);
        FindClosestPointOnPath(currentPosition_WS, fLastParameter, LastPointOnPath, unused);
        float distanceToStoppingPoint = FLT_MAX;
        GetDistanceToStoppingPoint(distanceToStoppingPoint);
        PathFollowerStateUpdateData stateUpdateData(spRequest, spPath, *pMovementState, pRegisterInterface,
            LastPointOnPath, fLastParameter, distanceToStoppingPoint, 0.0f);
        StartMovingTowardsHalfwayPoint(stateUpdateData);
        break;
    }
    case 8: case 9: case 10: case 11: case 12:
        KeepLastDirectionState.Init(LastMovementEuler);
        break;
    case 16: case 17:
        StartMovingOnPathAfterRotation();
        break;
    }
}
}   // namespace f4m_1425045f0

// @f4 0x142504810
namespace f4m_142504810 {
// src: reasoned layout from this function: the load stream's virtual readers (slot 4 a 32-bit value)
class FollowerLoadStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
};

// src: reasoned layout from this function: a blackboard value (slot 5 refreshes it)
class FollowerBlackboardValue {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05();
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class FollowerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual FollowerBlackboardValue* v03(const void* key);
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
struct MovementAgentPathFollowerStandardView {
    uint8_t unk000[0x198];
    FollowerBlackboard* blackboard;   // 198
    uint8_t unk1A0[8];
    int32_t state;                    // 1A8
    uint8_t unk1AC[0x14];
    void* pending;                    // 1C0
    uint8_t unk1C8[0x2c];
    uint32_t unk1F4;                  // 1F4
};

extern uint8_t DAT_146594690;            // the key refreshed after loading
void FUN_14250c270(void* pending);       // releases the pending request

// src: RTTI (slot 7 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Reads +0x1F4;
// in states 2 and 6 refreshes the blackboard value for DAT_146594690 and drops the pending request at +0x1C0.
void FUN_142504810(MovementAgentPathFollowerStandardView* agent, FollowerLoadStream* stream)
{
    {
        uint32_t value;
        stream->ReadUInt32(&value);
        agent->unk1F4 = value;
    }
    int32_t state = agent->state;
    if (state == 2 || state == 6) {
        if (agent->blackboard) {
            FollowerBlackboardValue* entry = agent->blackboard->v03(&DAT_146594690);
            if (entry) {
                entry->v05();
            }
        }
        void* pending = agent->pending;
        if (pending) {
            agent->pending = 0;
            FUN_14250c270(pending);
        }
    }
}
}   // namespace f4m_142504810

// @f4 0x1425048a0
namespace f4m_1425048a0 {
class MovementAgentPathFollowerStandard;

extern const void* DAT_1465948e0;  // an interface id
extern const void* DAT_1465948d8;  // an interface id

struct Registry_1425048a0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Keeps the
// registry at +0x198 and asks it for its two interfaces, stored at +0x28 and +0x30.
void FUN_1425048a0(MovementAgentPathFollowerStandard* object, Registry_1425048a0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_1425048a0**>(bytes + 0x198) = registry;
    registry->Find(&DAT_1465948e0, bytes + 0x28);
    (*reinterpret_cast<Registry_1425048a0**>(bytes + 0x198))->Find(&DAT_1465948d8, bytes + 0x30);
}
}   // namespace f4m_1425048a0

// @f4 0x1425048f0
namespace f4m_1425048f0 {
class MovementAgentPathFollowerStandard;

extern const void* DAT_1465948e0;  // an interface id
extern const void* DAT_1465948d8;  // an interface id

struct Registry_1425048f0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x198 and forgets the registry.
void FUN_1425048f0(MovementAgentPathFollowerStandard* object)
{
    Registry_1425048f0*& registry = *reinterpret_cast<Registry_1425048f0**>(reinterpret_cast<char*>(object) + 0x198);
    if (registry) {
        registry->Remove(&DAT_1465948e0);
        registry->Remove(&DAT_1465948d8);
        registry = 0;
    }
}
}   // namespace f4m_1425048f0

// @f4 0x142504940
namespace f4m_142504940 {
extern int DAT_1465948f8;
extern unsigned char DAT_1465948f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02a50();

void* FUN_142504940()
{
    if ((DAT_1465948f8 & 1) == 0)
    {
        DAT_1465948f8 = DAT_1465948f8 | 1;
        FUN_141b41d40(DAT_1465948f0, "Path Follower");
        FUN_142936bcc(FUN_142c02a50);
    }
    return DAT_1465948f0;
}
}   // namespace f4m_142504940

// @f4 0x1425049a0
namespace f4m_1425049a0 {
extern int DAT_1465948f8;
extern unsigned char DAT_1465948f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c02a50();

void* FUN_1425049a0()
{
    if ((DAT_1465948f8 & 1) == 0)
    {
        DAT_1465948f8 = DAT_1465948f8 | 1;
        FUN_141b41d40(DAT_1465948f0, "Path Follower");
        FUN_142936bcc(FUN_142c02a50);
    }
    return DAT_1465948f0;
}
}   // namespace f4m_1425049a0

// @f4 0x142504a00
namespace f4m_142504a00 {
unsigned char FUN_142504a00()
{
    return 13;
}
}   // namespace f4m_142504a00

// @f4 0x142504a10
namespace f4m_142504a10 {
// Returns a small constant tag.
unsigned char FUN_142504a10()
{
    return 0x0D;
}
}   // namespace f4m_142504a10

// @f4 0x142504a20
namespace f4m_142504a20 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_142504a20(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_142504a20

// @f4 0x142504a40
namespace f4m_142504a40 {
struct BSTArray_142504a40
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void FUN_142504a40(BSTArray_142504a40* self)
{
    BSTArray_142504a40* other = (BSTArray_142504a40*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142504a40*))other->vftable)[1](other);
}
}   // namespace f4m_142504a40
