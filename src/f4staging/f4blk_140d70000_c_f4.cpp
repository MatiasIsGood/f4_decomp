// src/f4staging/f4blk_140d70000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140d7cc70
namespace f4m_140d7cc70 {
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;   // 08
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            p->DecRefCount();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool IsMotionDriven() const;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Unk01();
    virtual void Unk02();
    virtual IMovementInterface* QueryInterface(const void* apID);
};

extern const char DAT_1465946b8[];
extern const char DAT_1465947a0[];
extern bool DAT_143792a90;

class AIProcess {
public:
    void GetLastGraphMotionVariables(bool& abAnimationDriven, bool& abGraphDriven) const;
    void SetLastGraphMotionVariables(bool abAnimationDriven, bool abGraphDriven);
};

struct BSAnimationGraphEvent;
template <class T> class BSTEventSource;
enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& aEvent, BSTEventSource<T>* apSource) = 0;
};

struct BSActiveGraphIfInactiveEvent;

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arGraph) const;
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(int aiIndex, bool& abValue) const;
};

namespace AnimationSystemUtils {
    const BSAnimationGraphEvent& QMotionDrivenEvent();
    const BSAnimationGraphEvent& QAnimationDrivenEvent();
    const BSAnimationGraphEvent& QAllowRotationEvent();
}

class TESForm {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();
    virtual void Unk257();
    virtual void Unk258();
    virtual void Unk259();
    virtual void Unk260();
    virtual void Unk261();
    virtual void Unk262();
    virtual void Unk263();
    virtual void Unk264();
    virtual void Unk265();
    virtual void Unk266();
    virtual void Unk267();
    virtual void Unk268();
    virtual void Unk269();
    virtual void Unk270();
    virtual void Unk271();
    virtual void Unk272();
    virtual void Unk273();
    virtual void Unk274();
    virtual void Unk275();
    virtual void Unk276();
    virtual bool IsInScene277() const;
    virtual void Unk278();
    virtual void Unk279();
    virtual void Unk280();
    virtual void Unk281();
    virtual void Unk282();
    virtual void Unk283();
    virtual void Unk284();
    virtual void Unk285();
    virtual void Unk286();
    virtual void Unk287();
    virtual void Unk288();
    virtual void Unk289();
    virtual void Unk290();
    virtual bool IsInFurniture291() const;

    char pad08[0x38 - 8];
};

class TESObjectREFR : public TESForm, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public IAnimationGraphManagerHolder {
public:
    char pad50[0x300 - 0x50];
};

class Actor : public TESObjectREFR {
public:
    virtual void UpdateMotionDrivenState();
    bool IsGraphSetGraphDriven() const;
    void ForceUpdateCachedMovementType();

protected:
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& aEvent, BSTEventSource<BSAnimationGraphEvent>* apSource);

public:
    AIProcess* pCurrentProcess;                                     // 300
    void* pActorMover;                                              // 308
    void* pSpeakingAnimArchType;                                    // 310
    BSTSmartPointer<MovementControllerNPC> spMovementController;    // 318
};

// src: PC_PDB_2019 0x140d7cc70
void Actor::UpdateMotionDrivenState()
{
    if (!spMovementController)
        return;
    IMovementInterface* pmovement = spMovementController->QueryInterface(DAT_1465946b8);
    if (!pmovement)
        return;

    bool bwantMotionDriven = true;
    bool bisMotionDriven = pmovement->IsMotionDriven();
    bool blastAnimationDriven = false;
    bool blastGraphDriven = false;
    pCurrentProcess->GetLastGraphMotionVariables(blastAnimationDriven, blastGraphDriven);
    bool bwantAnimationSynced = false;
    bool bisGraphDriven = IsGraphSetGraphDriven() && !IsInScene277() && !IsInFurniture291() && DAT_143792a90;
    if (blastGraphDriven != bisGraphDriven)
        ForceUpdateCachedMovementType();

    BSTSmartPointer<BSAnimationGraphManager> spanimGraph;
    if (GetAnimationGraphManagerImpl(spanimGraph)) {
        bool bvar1 = false;
        bool bvar7 = false;
        if (GetGraphVariableCacheBool(1, bvar1)) {
            GetGraphVariableCacheBool(7, bvar7);
            bwantMotionDriven = !bvar1 && !bvar7;
        }
        if (GetGraphVariableCacheBool(0, bwantAnimationSynced))
            bwantMotionDriven = !bvar1 && !bvar7 && !bwantAnimationSynced;
    }
    bool bisAllowingRotation = false;
    GetGraphVariableCacheBool(8, bisAllowingRotation);
    bool bwantAllowRotation = spMovementController && spMovementController->QueryInterface(DAT_1465947a0) && bwantMotionDriven;

    if (blastGraphDriven != bisGraphDriven || bisMotionDriven != bwantMotionDriven || blastAnimationDriven != bwantAnimationSynced || bisAllowingRotation != bwantAllowRotation) {
        const BSAnimationGraphEvent& event = bwantMotionDriven ? AnimationSystemUtils::QMotionDrivenEvent()
            : bwantAnimationSynced ? AnimationSystemUtils::QAllowRotationEvent() : AnimationSystemUtils::QAnimationDrivenEvent();
        Actor::ProcessEvent(event, 0);
        pCurrentProcess->SetLastGraphMotionVariables(bwantAnimationSynced, bisGraphDriven);
    }
}
}   // namespace f4m_140d7cc70

// @f4 0x140d7ceb0
namespace f4m_140d7ceb0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    bool IsOk() const;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO.

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& other) : NiPoint3(other) {}
    NiPoint3A& operator=(const NiPoint3& other)
    {
        NiPoint3::operator=(other);
        return *this;
    }
    NiPoint3A& operator=(const NiPoint3A& other)
    {
        _mm_store_ps(&x, _mm_load_ps(&other.x));
        return *this;
    }

    NiPoint3A operator*(float scale) const
    {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_mul_ps(_mm_set1_ps(scale), _mm_load_ps(&x)));
        return result;
    }
};

struct MovementHandlerOutputDataSmallDelta {
    MovementHandlerOutputDataSmallDelta()
        : movementAngles(DAT_145c08da0), rotationSpeed(DAT_145c08da0), speed(0.0f), acceleration(0.0f)
    {}

    NiPoint3A movementAngles;
    NiPoint3A rotationSpeed;
    float speed;
    __declspec(align(16)) float acceleration;
};

struct MovementTweenerOutputData {
    MovementTweenerOutputData() : additiveVelocity(DAT_145c08da0), additiveRotation(DAT_145c08da0) {}

    NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

struct ActorMovementData {
    ActorMovementData()
        : movementAngles(DAT_145c08da0), rotationSpeed(DAT_145c08da0), speed(0.0f), additiveVelocity(DAT_145c08da0),
          additiveRotation(DAT_145c08da0)
    {}

    NiPoint3A movementAngles;
    NiPoint3A rotationSpeed;
    float speed;
    __declspec(align(16)) NiPoint3 additiveVelocity;
    NiPoint3 additiveRotation;
};

class BSFixedString;
extern const BSFixedString DAT_1458d51d0;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void*);
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* value)
    {
        if (value && value->DecRef() == 0)
            delete value;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(ptr); }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class IAnimationGraphManagerHolder {
public:
    enum GraphVariable { kUseGraphSpeed = 9 };

    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);
    virtual void UpdateAnimationGraphManager();
    virtual void ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>&) const;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>&);
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void BuildAnimationGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ResetAnimationGraph();
    virtual void SetGraphVariable();
    virtual void GetGraphVariableFloat();
    virtual bool GetGraphVariableBool(GraphVariable, bool&) const;
    virtual bool GetGraphVariableBoolByName(const BSFixedString&, bool&) const;
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;
};

struct IMovementInterface;
class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual void UnregisterInterface(const BSFixedString&);
    virtual void Update();
    virtual void UpdateController();
    virtual void UpdateSmallDelta(float, MovementHandlerOutputDataSmallDelta&, MovementTweenerOutputData&);
};

class MovementControllerNPC : public MovementControllerAI {};

class AIProcess {
public:
    void SetDesiredSpeed(float);
    void SetDirection(float);
    void SetPitch(float);
    void SetPitchRotationSpeed(float);
    void SetRoll(float);
    void SetRollRotationSpeed(float);
    void SetHeadingRotationSpeed(float);
    void SetAnimationSpeed(float);
    void SetMovementOutputData(const ActorMovementData&);
};

enum SIT_SLEEP_STATE { kSitting = 3 };
enum FLY_STATE : unsigned { kNotFlying = 0, kPerched = 5 };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return methods->DoGetSitSleepState(this); }
    bool IsFlying() const { return flyState != kNotFlying && flyState != kPerched; }

private:
    struct VTable {
        void (*otherMethods[0x120 / sizeof(void*)])();
        SIT_SLEEP_STATE (*DoGetSitSleepState)(const ActorState*);
    };

    const VTable* methods;
    unsigned : 14;
    FLY_STATE flyState : 3;
    unsigned : 15;
    uint32_t actionState;
};

class TESObjectREFR {
public:
    float GetScale() const;

protected:
    unsigned char beforeGraphHolder[0x48];
    IAnimationGraphManagerHolder graphHolder;
    unsigned char referenceData[0x110 - 0x50];
};

class Actor : public TESObjectREFR {
public:
    void UpdateMovement_Primary(float deltaTime);
    bool GetTransformFromGraph() const;
    bool GetKnockedDownMovementDelta(NiPoint3&);
    bool IsOnMount() const;
    bool IsBeingRidden() const;

protected:
    void AdjustSpeedToSyncToFurnitureEntry(float&);

private:
    struct VTable {
        void (*beforeApply[0x568 / sizeof(void*)])();
        void (*ApplyMovementData)(Actor*, float, const NiPoint3A&, const NiPoint3&);
        void (*beforeModify[(0x928 - 0x570) / sizeof(void*)])();
        void (*ModifyMovementData)(Actor*, float, NiPoint3&, NiPoint3&);
    };

    const VTable& GetMovementVirtuals() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char magicTarget[0x18];
    ActorState actorState;
    unsigned char beforeProcess[0x300 - 0x138];
    AIProcess* pCurrentProcess;
    unsigned char beforeMovementController[0x318 - 0x308];
    BSTSmartPointer<MovementControllerNPC> spMovementController;
};

namespace MovementUtils {
void ComputeDirectionFromEulerAngles(const NiPoint3&, NiPoint3&);
}

extern "C" void FUN_140dc6c20(Actor*, float, const NiPoint3&, const NiPoint3&);
extern __declspec(thread) unsigned int DAT_146a8c9c0;

enum MemoryContext { kMovementMemory = 0x4c };

class AutoMemContext {
public:
    explicit AutoMemContext(MemoryContext context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

// src: PC_PDB_2019 0x140d7ceb0
void Actor::UpdateMovement_Primary(float deltaTime)
{
    NiPoint3 translation(DAT_145c08da0);
    NiPoint3 rotation(DAT_145c08da0);
    const bool transformFromGraph = GetTransformFromGraph();
    MovementHandlerOutputDataSmallDelta movement;
    MovementTweenerOutputData tweener;
    const bool isKnockedDown = GetKnockedDownMovementDelta(translation);

    if (!isKnockedDown && (!IsOnMount() || actorState.GetSitSleepState() != kSitting)) {
        BSTSmartPointer<BSAnimationGraphManager> graphManager;
        if (graphHolder.GetAnimationGraphManagerImpl(graphManager)) {
            bool useGraphSpeed = false;
            graphHolder.GetGraphVariableBool(IAnimationGraphManagerHolder::kUseGraphSpeed, useGraphSpeed);
            if (useGraphSpeed) {
                float speed = 0.0f;
                graphHolder.GetGraphVariableImpl(DAT_1458d51d0, speed);
                speed *= GetScale();
                pCurrentProcess->SetDesiredSpeed(speed);
            }

            {
                AutoMemContext memoryContext(kMovementMemory);
                spMovementController->UpdateSmallDelta(deltaTime, movement, tweener);
                if (!movement.movementAngles.IsOk())
                    movement.movementAngles = DAT_145c08da0;
                if (!movement.rotationSpeed.IsOk())
                    movement.rotationSpeed = DAT_145c08da0;
            }

            pCurrentProcess->SetDesiredSpeed(movement.speed);
            pCurrentProcess->SetDirection(movement.movementAngles.z);
            if (IsBeingRidden() || actorState.IsFlying()) {
                pCurrentProcess->SetPitch(movement.movementAngles.x);
                pCurrentProcess->SetPitchRotationSpeed(movement.rotationSpeed.x);
                if (actorState.IsFlying()) {
                    pCurrentProcess->SetRoll(movement.movementAngles.y);
                    pCurrentProcess->SetRollRotationSpeed(movement.rotationSpeed.y);
                }
            }
            pCurrentProcess->SetRoll(movement.movementAngles.y);
            pCurrentProcess->SetHeadingRotationSpeed(movement.rotationSpeed.z);
        }

        MovementUtils::ComputeDirectionFromEulerAngles(movement.movementAngles, translation);
        if (!transformFromGraph)
            AdjustSpeedToSyncToFurnitureEntry(movement.speed);

        const float distance = movement.speed >= 5.0f ? movement.speed * deltaTime : 0.0f;
        translation *= distance;
        rotation = movement.rotationSpeed * deltaTime;

        if (!transformFromGraph) {
            if (pCurrentProcess)
                pCurrentProcess->SetAnimationSpeed(movement.speed);
            GetMovementVirtuals().ModifyMovementData(this, deltaTime, translation, rotation);
            translation += tweener.additiveVelocity * deltaTime;
            rotation += tweener.additiveRotation * deltaTime;
        } else {
            ActorMovementData output;
            output.movementAngles = movement.movementAngles;
            output.rotationSpeed = movement.rotationSpeed;
            output.speed = movement.speed;
            output.additiveVelocity = tweener.additiveVelocity;
            output.additiveRotation = tweener.additiveRotation;
            pCurrentProcess->SetMovementOutputData(output);
        }
    } else if (isKnockedDown) {
        pCurrentProcess->SetMovementOutputData(ActorMovementData());
    }

    if (!transformFromGraph)
        GetMovementVirtuals().ApplyMovementData(this, deltaTime, NiPoint3A(translation), rotation);
    else if (isKnockedDown)
        FUN_140dc6c20(this, deltaTime, translation, rotation);
}
}   // namespace f4m_140d7ceb0
