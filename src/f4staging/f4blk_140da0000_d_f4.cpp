// src/f4staging/f4blk_140da0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140dad140
namespace f4m_140dad140 {
class TESForm {
public:
    virtual ~TESForm();

private:
    char formFields[0x18];
};

class TESObjectREFR : public TESForm {
protected:
    char referenceFields[0xc0 - 0x20];
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 position;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* data;
};

class BGSAction : public TESForm {};

class TESIdleForm : public TESForm {
public:
    char idleFields[0x50 - 0x20];
    BSFixedString eventName;
};

struct BSIntrusiveRefCounted {
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetType() const;

private:
    char pathingRequestFields[0x140 - 0xc];
};

class PathingRequest : public BSPathingRequest {};

class PathingRequestFly : public PathingRequest {
private:
    uint32_t conditionSubjectHandle;
    uint32_t flightFlags;
};

class PathingRequestFlyHover : public PathingRequestFly {
public:
    TESIdleForm* stopHoverIdle;
};

extern "C" uint32_t FUN_140796180();

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() { Policy::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 0 };

    struct Data {
        Data() : value(0.0f) {}
        union {
            float value;
            uint32_t equipIndex;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

public:
    virtual ~ActionInput();

private:
    char inputFields[0x20];
};

class ActionOutput {
public:
    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

private:
    uint32_t flags;
};

class TESActionData : public BGSActionData {
public:
    virtual ~TESActionData() {}
    TESActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(kNormal, subject, action, target, data) {}
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

enum DEFAULT_OBJECT { kActionStopHover = 0x50, kTotalDefaultObjects = 0x18a };

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* objects[kTotalDefaultObjects];
};

class ActorMediator {
public:
    bool DoAction(BGSActionData&);
};

extern ActorMediator* DAT_145aa4710;

class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>&) const;
};

class Actor : public TESObjectREFR {
public:
    ActorMover* GetCurrentActorMover() const;
    void StopHover();

protected:
    void SetupGraphTweener(const NiPoint3& targetPosition, const NiPoint3& targetRotation);
};

// src: PC_PDB_2019 0x140dad140
void Actor::StopHover()
{
    BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
    const ActionInput::Data actionInput;
    BGSAction* action = static_cast<BGSAction*>(defaults.objects[kActionStopHover]);
    TESActionData actionData(this, action, nullptr, actionInput);

    BSTSmartPointer<BSPathingRequest> request;
    GetCurrentActorMover()->GetCurrentRequest(request);
    if (request.get() && request->GetType() == FUN_140796180()) {
        PathingRequestFlyHover* hover = static_cast<PathingRequestFlyHover*>(request.get());
        if (hover && hover->stopHoverIdle)
            actionData.animEvent = hover->stopHoverIdle->eventName;
    }

    NiPoint3 targetRotation;
    targetRotation.z = angle.z;
    targetRotation.x = targetRotation.y = 0.0f;
    SetupGraphTweener(position, targetRotation);
    DAT_145aa4710->DoAction(actionData);
}
}   // namespace f4m_140dad140

// @f4 0x140dadc00
namespace f4m_140dadc00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_140dadc00
{
    explicit ScopedMemoryContext_140dadc00(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140dadc00() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

class Actor;

class RefreshableObject {
public:
    virtual ~RefreshableObject() throw();
    void RefreshState() throw();

    volatile long refCount;
};

struct ProcedureExecState : public RefreshableObject {
};

void StartProcedure(ProcedureExecState* state) throw();

class StateListener_140dadc00 {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Start() throw();
};

class ActorProcedureState_FUN_140f27500 : public ProcedureExecState {
public:
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
    }

    ActorProcedureState_FUN_140f27500(Actor* actor) throw();

    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Initialize() throw();

    char pad10[0x128 - 0x10];
    StateListener_140dadc00 listener;           // 0x128
    char pad130[0x1a8 - 0x130];
};


struct ProcessData_140dadc00 {
    char pad00[0xdf];
    uint8_t processLevel;                           // 0xdf
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (p != old) {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

class Actor {   // src: RTTI (owner of virtual slot 276)
public:
    void FUN_140dadc00();
    uint32_t GetProcessLevel() const { return process ? process->processLevel : 3; }

    char pad000[0x300];
    ProcessData_140dadc00* process;             // 0x300
    char pad308[0x318 - 0x308];
    BSTSmartPointer<ActorProcedureState_FUN_140f27500> procedureState;  // 0x318
};

void Actor::FUN_140dadc00() {
    if (procedureState)
        return;
    ScopedMemoryContext_140dadc00 context(0x4c);
    procedureState = new ActorProcedureState_FUN_140f27500(this);
    procedureState->Initialize();
    if (GetProcessLevel() == 0)
        StartProcedure(procedureState);
    else
        procedureState->RefreshState();
    procedureState->listener.Start();
}
}   // namespace f4m_140dadc00

// @f4 0x140dadd90
namespace f4m_140dadd90 {
template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
extern const unsigned DAT_1438cce04;
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  BSPointerHandle() { kHandle.uiHandle = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &arOther) : kHandle(arOther.kHandle) {}
  BSPointerHandle &operator=(const BSPointerHandle &arOther) {
    kHandle = arOther.kHandle;
    return *this;
  }
  Untyped kHandle;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class TESForm {
public:
  virtual void Unk00();
  char pad08[0x12];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};
struct SmallAllocator16 {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
};
class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {};
class AIProcess {
public:
  void RemoveQueuedItem(TESBoundObject *apObject, unsigned int auiStackIndex);
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
enum COMBAT_WEAPON_TYPE { COMBAT_WEAPON_TYPE_7 = 7 };
enum WEAPON_TYPE { WEAPON_TYPE_NONE = -1 };
class Actor;
class BGSEquipSlot;
class ActorEquipManager {
public:
  bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject,
                   unsigned int auiStackID, unsigned int auiNumber,
                   const BGSEquipSlot *apSlot, bool abQueueEquip,
                   bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                   bool abLocked);
};
extern ActorEquipManager *DAT_1459d75c8;
struct QueueSettings {
  char pad[0x1e0];
  unsigned uiCount;
  bool IsActive() const { return uiCount > 0; }
};
extern QueueSettings *DAT_1458d0898;
class TESObjectREFR : public TESForm {
public:
  struct RemoveItemData {
    SmallUIntArray StackData;
    TESBoundObject *pObject;
  };
  virtual void v001();
  virtual void v002();
  virtual void v003();
  virtual void v004();
  virtual void v005();
  virtual void v006();
  virtual void v007();
  virtual void v008();
  virtual void v009();
  virtual void v00A();
  virtual void v00B();
  virtual void v00C();
  virtual void v00D();
  virtual void v00E();
  virtual void v00F();
  virtual void v010();
  virtual void v011();
  virtual void v012();
  virtual void v013();
  virtual void v014();
  virtual void v015();
  virtual void v016();
  virtual void v017();
  virtual void v018();
  virtual void v019();
  virtual void v01A();
  virtual void v01B();
  virtual void v01C();
  virtual void v01D();
  virtual void v01E();
  virtual void v01F();
  virtual void v020();
  virtual void v021();
  virtual void v022();
  virtual void v023();
  virtual void v024();
  virtual void v025();
  virtual void v026();
  virtual void v027();
  virtual void v028();
  virtual void v029();
  virtual void v02A();
  virtual void v02B();
  virtual void v02C();
  virtual void v02D();
  virtual void v02E();
  virtual void v02F();
  virtual void v030();
  virtual void v031();
  virtual void v032();
  virtual void v033();
  virtual void v034();
  virtual void v035();
  virtual void v036();
  virtual void v037();
  virtual void v038();
  virtual void v039();
  virtual void v03A();
  virtual void v03B();
  virtual void v03C();
  virtual void v03D();
  virtual void v03E();
  virtual void v03F();
  virtual void v040();
  virtual void v041();
  virtual void v042();
  virtual void v043();
  virtual void v044();
  virtual void v045();
  virtual void v046();
  virtual void v047();
  virtual void v048();
  virtual void v049();
  virtual void v04A();
  virtual void v04B();
  virtual void v04C();
  virtual void v04D();
  virtual void v04E();
  virtual void v04F();
  virtual void v050();
  virtual void v051();
  virtual void v052();
  virtual void v053();
  virtual void v054();
  virtual void v055();
  virtual void v056();
  virtual void v057();
  virtual void v058();
  virtual void v059();
  virtual void v05A();
  virtual void v05B();
  virtual void v05C();
  virtual void v05D();
  virtual void v05E();
  virtual void v05F();
  virtual void v060();
  virtual void v061();
  virtual void v062();
  virtual void v063();
  virtual void v064();
  virtual void v065();
  virtual void v066();
  virtual void v067();
  virtual void v068();
  virtual void v069();
  virtual void v06A();
  virtual void v06B();
  virtual void v06C();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void v06E();
  virtual void v06F();
  virtual void v070();
  virtual void v071();
  virtual void v072();
  virtual void v073();
  virtual void v074();
  virtual void v075();
  virtual void v076();
  virtual void v077();
  virtual void v078();
  virtual void v079();
  virtual void v07A();
  virtual void v07B();
  virtual void v07C();
  virtual void v07D();
  virtual void v07E();
  virtual void v07F();
  virtual void v080();
  virtual void v081();
  virtual void v082();
  virtual void v083();
  virtual void v084();
  virtual void v085();
  virtual void v086();
  virtual void v087();
  virtual void v088();
  virtual void v089();
  virtual void v08A();
  virtual void v08B();
  virtual void v08C();
  virtual void v08D();
  virtual void v08E();
  virtual void v08F();
  virtual void v090();
  virtual void v091();
  virtual void v092();
  virtual void v093();
  virtual void v094();
  virtual void v095();
  virtual void v096();
  virtual void v097();
  virtual void v098();
  virtual void v099();
  virtual void v09A();
  virtual void v09B();
  virtual void v09C();
  virtual void v09D();
  virtual void v09E();
  virtual void v09F();
  virtual void v0A0();
  virtual void v0A1();
  virtual void v0A2();
  virtual void v0A3();
  virtual void v0A4();
  virtual void v0A5();
  virtual void v0A6();
  virtual void v0A7();
  virtual void v0A8();
  virtual void v0A9();
  virtual void v0AA();
  virtual void v0AB();
  virtual void v0AC();
  virtual void v0AD();
  virtual void v0AE();
  virtual void v0AF();
  virtual void v0B0();
  virtual void v0B1();
  virtual void v0B2();
  virtual void v0B3();
  virtual void v0B4();
  virtual void v0B5();
  virtual void v0B6();
  virtual void v0B7();
  virtual void v0B8();
  virtual void v0B9();
  virtual void v0BA();
  virtual void v0BB();
  virtual void v0BC();
  virtual void v0BD();
  virtual void v0BE();
  virtual void v0BF();
  virtual bool IsDead(bool abNotEssential) const;
  BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType, bool abUseCanNotWear, float *apfScore) const;
  bool WearingObject(TESBoundObject *apObject, unsigned int *apuiStackIndex) const;
  unsigned int GetInventoryItemStack(const BGSObjectInstance &arObject) const;
  char padRefr[0x300 - 0x20];
};
typedef TESObjectREFR::RemoveItemData RemoveItemData;
struct RemoveStackFunctor {
  Actor *pActor;
  RemoveItemData *pData;
};
extern void FUN_140dd22f0(SmallUIntArray *self, RemoveStackFunctor &arFunctor);
class Actor : public TESObjectREFR {
public:
  virtual void v0C1();
  virtual void v0C2();
  virtual void v0C3();
  virtual void v0C4();
  virtual void v0C5();
  virtual void v0C6();
  virtual void v0C7();
  virtual void v0C8();
  virtual void v0C9();
  virtual void v0CA();
  virtual void v0CB();
  virtual void v0CC();
  virtual void v0CD();
  virtual void v0CE();
  virtual void v0CF();
  virtual void v0D0();
  virtual void v0D1();
  virtual void v0D2();
  virtual void v0D3();
  virtual void v0D4();
  virtual void v0D5();
  virtual void v0D6();
  virtual void v0D7();
  virtual void v0D8();
  virtual void v0D9();
  virtual void v0DA();
  virtual void v0DB();
  virtual void v0DC();
  virtual void v0DD();
  virtual void v0DE();
  virtual void v0DF();
  virtual void v0E0();
  virtual void v0E1();
  virtual void v0E2();
  virtual void v0E3();
  virtual void v0E4();
  virtual void v0E5();
  virtual void v0E6();
  virtual void v0E7();
  virtual void v0E8();
  virtual void v0E9();
  virtual void v0EA();
  virtual void v0EB();
  virtual void v0EC();
  virtual void v0ED();
  virtual void v0EE();
  virtual void v0EF();
  virtual void v0F0();
  virtual void v0F1();
  virtual void v0F2();
  virtual void v0F3();
  virtual void v0F4();
  virtual void v0F5();
  virtual void v0F6();
  virtual void v0F7();
  virtual void v0F8();
  virtual void v0F9();
  virtual void v0FA();
  virtual void v0FB();
  virtual void v0FC();
  virtual void v0FD();
  virtual bool IsInCombat() const;
  AIProcess *currentProcess;
  ObjectRefHandle RemoveItem(RemoveItemData &arData);
};
extern Actor *DAT_1459d6fd0;
// src: PC_PDB_2019 0x140dadd90
ObjectRefHandle Actor::RemoveItem(RemoveItemData &arData) {
  ObjectRefHandle result;
  result = TESObjectREFR::RemoveItem(arData);
  if (currentProcess && !IsDead(false) && this != DAT_1459d6fd0 && arData.pObject) {
    if (!arData.StackData.size)
      currentProcess->RemoveQueuedItem(arData.pObject, 0);
    else {
      RemoveStackFunctor functor = {this, &arData};
      FUN_140dd22f0(&arData.StackData, functor);
    }
    if (arData.pObject->formType == 0x2b && !IsInCombat()) {
      BGSObjectInstanceT<TESObjectWEAP> bestWeapon =
          GetBestWeapon(COMBAT_WEAPON_TYPE_7, WEAPON_TYPE_NONE, false, 0);
      if (bestWeapon.pObject && !WearingObject(static_cast<TESBoundObject *>(bestWeapon.pObject), 0)) {
        ActorEquipManager *pequipManager = DAT_1459d75c8;
        pequipManager->EquipObject(this, bestWeapon, GetInventoryItemStack(bestWeapon), 1, 0,
                                   !DAT_1458d0898->IsActive(), false, true, false, false);
      }
    }
  }
  return result;
}
}   // namespace f4m_140dadd90

// @f4 0x140dadfb0
namespace f4m_140dadfb0 {
class Actor;
class ActorMover;
class TESFileArray;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* get() const { return ptr; }

private:
    T* ptr;
};

struct BSIntrusiveRefCounted {
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { Policy::Release(ptr); }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }

private:
    T* ptr;
};

class RefrInteraction : public BSIntrusiveRefCounted {
public:
    enum INTERACT_METHOD { kMount, kPassenger };
    bool GetTargetAsActor(NiPointer<Actor>& target) const;
    virtual ~RefrInteraction();
    virtual void BeginInteractionImpl();
    virtual void EndInteractionImpl();
    virtual INTERACT_METHOD GetInteractionMethod() const;
    static void operator delete(void* object);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetInteraction(BSTSmartPointer<RefrInteraction>& interaction) const;
};

class Actor : public TESObjectREFR {
public:
    ActorMover* GetCurrentActorMover() const;

private:
    unsigned char beforeMover[0x308 - sizeof(TESObjectREFR)];
    ActorMover* pActorMover;
};

// src: PC_PDB_2019 0x140dadfb0
ActorMover* Actor::GetCurrentActorMover() const
{
    NiPointer<Actor> target;
    BSTSmartPointer<RefrInteraction> interaction;
    if (GetInteraction(interaction) && interaction && interaction->GetInteractionMethod() != RefrInteraction::kPassenger)
        interaction->GetTargetAsActor(target);
    if (target.get() && target.get() != this)
        return target.get()->GetCurrentActorMover();
    return pActorMover;
}
}   // namespace f4m_140dadfb0
