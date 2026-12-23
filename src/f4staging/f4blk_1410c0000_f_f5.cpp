// src/f4staging/f4blk_1410c0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1410cf900
namespace f4m_1410cf900 {
class NiRefObject {
  public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    unsigned int IncRefCount() {
        return _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
    }
    unsigned int DecRefCount() {
        unsigned int count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (count == 0)
            DeleteThis();
        return count;
    }
};
class BSHandleRefObject : public NiRefObject {
  public:
    unsigned int IncRefCount() {
        return _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};
template <class T> class NiPointer {
  public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }
    T *Acquire(T *object) {
        if (object)
            object->IncRefCount();
        return object;
    }
    void Release(T *object) {
        if (object)
            object->DecRefCount();
    }
    NiPointer &operator=(const NiPointer &other) {
        if (m_pObject != other.m_pObject) {
            T *old = m_pObject;
            m_pObject = Acquire(other.m_pObject);
            Release(old);
        }
        return *this;
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *old = m_pObject;
            m_pObject = Acquire(object);
            Release(old);
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};
template <int I, int J> class BSUntypedPointerHandle {
  public:
    unsigned int iBits;
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iBits(other.iBits) {}
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle() {}
    BSPointerHandle(const H &other) : H(other) {}
};
class NiPoint3 {
  public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class TESBoundObject;
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject *pObjectReference;
};
class BaseFormComponent {
  public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
  public:
    uint64_t unmodeledSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool IsDisabled() const { return ((unsigned char)(iFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((unsigned char)(iFormFlags >> 5) & 1) != 0; }
};
class TESObjectCELL;
class AIProcess;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    unsigned char unmodeledInterfaces[136];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    void *pLoadedData;
    void *pInventoryList;
    uint64_t unmodeledExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    float GetModelBoundHeight() const;
};
class Actor : public TESObjectREFR {
  public:
    unsigned char unmodeledActorBasesAndState[496];
    AIProcess *pCurrentProcess;
    unsigned char unmodeledActorTail[392];
};
extern "C" void FUN_140e3a490(AIProcess *, float);

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
    static bool GetSmartPointer(HandleType &, NiPointer<T> &);
    static bool GetSmartPointer(const HandleType &handle, NiPointer<T> &out) {
        unsigned int bits = handle.iBits;
        if (bits) {
            unsigned int index = bits & 0x1fffff;
            unsigned int age = bits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &entry =
                DAT_1438cd030[index];
            out = static_cast<T *>(entry.spPointer.m_pObject);
            if (!(entry.iHandleEntryBits & 0x4000000) ||
                (entry.iHandleEntryBits & 0x3e00000) != age ||
                (out.m_pObject->m_uiRefCount >> 11) != index)
                out = 0;
        } else {
            out = 0;
        }
        return out.m_pObject != 0;
    }
};
template <class I> class BSPointerHandleSmartPointer : public NiPointer<typename I::ObjectType> {
  public:
    BSPointerHandleSmartPointer(typename I::HandleType handle) {
        I::GetSmartPointer(static_cast<const typename I::HandleType &>(handle), *this);
    }
};
extern "C" const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
template <class T> class CombatHandlePtrProxy {
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    T *pObject;
    Handle hObject;
    CombatHandlePtrProxy(T *object, Handle handle)
        : pObject(object),
          hObject(object ? DAT_1438cce04
                         : static_cast<const BSUntypedPointerHandle<21, 5> &>(handle)) {}
};
template <class T> class CombatHandlePtr {
  public:
    NiPointer<T> spObject;
    T *pObject;
    CombatHandlePtr(const CombatHandlePtrProxy<T> &proxy) {
        if (proxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.hObject,
                                                                               spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
};

extern "C" float DAT_145ac7a08;
extern "C" float DAT_143724c38;
class AITimer {
  public:
    float fStartTime, fTargetTime;
    bool IsSet() const { return fTargetTime > -FLT_MAX; }
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
    void Start(float duration) {
        fStartTime = DAT_145ac7a08;
        fTargetTime = duration;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
class CombatObjectBase : public NiRefObject {};
class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template <class C, class M, class S, class L> class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
                                          BGSSaveGameBuffer, BGSLoadGameBuffer> {};
class CombatPathController;
class CombatPath : public CombatObject {
  public:
    // The unused pure virtual entry remains unnamed pending a shared interface.
    virtual void UnresolvedCallback2() = 0;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void Update();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
    enum STATE { kFirstActive = 1, kLastActive = 4, kFailed = 6 };
    // Reconstructed active-state predicate; enum member names are reasoned.
    bool IsRunning() const { return eState >= kFirstActive && eState <= kLastActive; }
    STATE eState;
    STATE eLastState;
    int eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
};
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class M> class BSTSmartPointer {
  public:
    T *ptr;
};
class BGSObjectInstance {
  public:
    TESForm *pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};
class CombatAcquireObject {
  public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};
class CombatBehavior {};
class CombatBehaviorAction : public CombatBehavior {};
template <class C> class CombatBehaviorContext {};
template <class C, class Base> class CombatBehaviorContextChild : public Base {
  public:
    C *GetContext() const;
};
template <class C>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<C, CombatBehaviorAction> {};
class CombatBehaviorContextAcquireObject
    : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
  public:
    CombatAcquireObject Object;
    CombatAcquireObject SecondaryObject;
    NiPointer<CombatPath> spPath;
    bool AcquireObject(const CombatAcquireObject &object);
};
class CombatInventory {
  public:
    void ForceEquipmentUpdate();
};
class CombatGroup;
class CombatState;
class CombatBlackboard;
class CombatBehaviorController;
class CombatController {
  public:
    unsigned char unmodeledEventSource[64];
    CombatGroup *pCombatGroup;
    CombatState *pCombatState;
    CombatInventory *pCombatInventory;
    CombatBlackboard *pCombatBlackboard;
    CombatBehaviorController *pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hAttacker, hTarget, hLastTarget;
    unsigned char unmodeledControllerState[260];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    unsigned char unmodeledControllerFlags[8];
};
class CombatBehaviorController {
  public:
    unsigned char unmodeledResourcesAndThreads[104];
    CombatController *pCombatController;
    unsigned int uiNextThreadID;
};
class CombatBehaviorThread {
  public:
    unsigned char unmodeledThreadStackAndState[344];
    CombatBehaviorController *pController;
    unsigned char unmodeledThreadTail[56];
    void SetFailed(bool failed);
    void Ascend();
};
extern "C" __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
class CombatBehaviorAccessors {
  public:
    static void Fail();
};
class BSFixedString {
    const char *data;
};
extern "C" BSFixedString DAT_1458d52b8;
class BGSAction;
class ActionInput {
  public:
    struct Data {
        union {
            float fData;
            int iData;
            unsigned int uiData;
        };
        Data() : fData(0.0f) {}
    };
    enum ACTIONPRIORITY {};
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction *pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
  public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm *pSequence;
    const TESIdleForm *pAnimObjIdle;
    unsigned int uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput {
  public:
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData {};
class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
namespace AnimationSystemUtils {
class UtilsClipData;
}
class CombatAnimation {
    enum STATE {};
    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;

  public:
    enum ANIM { kActivate = 13 };
    CombatAnimation(Actor *, TESObjectREFR *, ANIM, ActionInput::Data);
    ~CombatAnimation();
    bool Check();
    bool Execute();
    float GetEventTime(const BSFixedString &);
    float GetLength();
};
class CombatBehaviorAcquireItem
    : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject> {
  public:
    NiPointer<CombatPath> spPath;
    CombatAcquireObject Item;
    AITimer PickupTimer;
    AITimer WaitTimer;
    void Update();
};

// src: PC_PDB_2019 0x1410cf900
void CombatBehaviorAcquireItem::Update() {
    if (spPath) {
        spPath->Update();
        if (spPath->eState == CombatPath::kFailed) {
            CombatBehaviorThread *thread = DAT_146a8c8f0;
            thread->SetFailed(true);
            thread->Ascend();
        } else if (!spPath->IsRunning()) {
            spPath = 0;
        }
    } else if (WaitTimer.IsSet()) {
        if (PickupTimer.IsSet() && PickupTimer.IsExpired()) {
            if (GetContext()->AcquireObject(Item))
                DAT_146a8c8f0->pController->pCombatController->pCombatInventory
                    ->ForceEquipmentUpdate();
            else
                CombatBehaviorAccessors::Fail();
            PickupTimer.Clear();
            Item.fRadius = -1.0f;
        } else if (WaitTimer.IsExpired()) {
            if (Item.fRadius < 0.0f) {
                DAT_146a8c8f0->Ascend();
            } else {
                BSPointerHandleSmartPointer<
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>
                    spref(Item.hRef);
                if (spref && !spref->IsDisabled() && !spref->IsDeleted()) {
                    CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
                    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
                        controller->spCachedAttacker.m_pObject, controller->hAttacker));
                    Actor *referenceActor =
                        spref->cFormType == 65 ? static_cast<Actor *>(spref.m_pObject) : 0;
                    float height = 0.0f;
                    if (!referenceActor)
                        height = spref->GetModelBoundHeight();
                    FUN_140e3a490(spattacker->pCurrentProcess,
                                  spref->data.Location.z - spattacker->data.Location.z + height);
                    CombatAnimation activateAnim(spattacker, spref, CombatAnimation::kActivate,
                                                 ActionInput::Data());
                    if (activateAnim.Check()) {
                        float time = activateAnim.GetEventTime(DAT_1458d52b8);
                        PickupTimer.Start(time > 0.01f ? time : 0.01f);
                        time = activateAnim.GetLength();
                        WaitTimer.Start(time > 0.01f ? time : 0.01f);
                        activateAnim.Execute();
                    } else {
                        PickupTimer.Start(0.01f);
                        WaitTimer.Start(0.01f);
                    }
                } else {
                    CombatBehaviorAccessors::Fail();
                }
            }
        }
    } else {
        WaitTimer.Start(DAT_143724c38);
    }
}
static_assert(sizeof(TESForm) == 32, "form layout");
static_assert(sizeof(TESObjectREFR) == 272, "reference layout");
static_assert(sizeof(Actor) == 1168, "actor layout");
static_assert(sizeof(CombatAcquireObject) == 48, "acquire object layout");
static_assert(sizeof(CombatController) == 400, "controller layout");
static_assert(sizeof(CombatAnimation) == 136, "animation layout");
static_assert(sizeof(CombatPath) == 64, "path layout");
static_assert(sizeof(CombatHandlePtr<Actor>) == 16, "actor pointer layout");
static_assert(sizeof(CombatBehaviorAcquireItem) == 72, "action layout");

static_assert(sizeof(ActionInput) == 40, "action input layout");
static_assert(sizeof(ActionOutput) == 48, "action output layout");
static_assert(sizeof(BGSActionData) == 96, "base action data layout");
static_assert(sizeof(TESActionData) == 96, "action data layout");
static_assert(sizeof(BSScrapArrayAllocator) == 24, "scrap allocator layout");
static_assert(sizeof(BSScrapArray<AnimationSystemUtils::UtilsClipData>) == 32, "clip array layout");
}   // namespace f4m_1410cf900

// @f4 0x1410cfdf0
namespace f4m_1410cfdf0 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
};

// src: RTTI (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t QHandleIndex() const { return m_uiRefCount >> 11; }
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arPtr.pObject;
        }
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    CombatHandlePtr<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, GetAttackerHandle());
    }

    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    BSPointerHandle<Actor> hAttacker;
    uint32_t field6C;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    Actor* pAttacker;
};

// src: PC_PDB_2019 (CombatBehaviorController)
class CombatBehaviorController
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    CombatController* pCombatController;
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint32_t field150;
    uint32_t field154;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern const float DAT_145ad8af8;
extern const float DAT_142d79a04;
extern const float DAT_142c9bdc0;

// src: PC_PDB_2019 PathingRequest
class PathingRequest
{
public:
    void SetGoal(float afDistance, float afAngle)
    {
        cFlags &= ~0x8;
        cFlags |= 0x4;
        if (afAngle != DAT_142c9bdc0)
        {
            fGoalDistance = afDistance;
            fGoalAngle = afAngle;
        }
        else
        {
            fGoalDistance = afDistance;
        }
    }

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    float fGoalDistance;
    uint32_t field4C;
    uint32_t field50;
    float fGoalAngle;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint8_t field80;
    uint8_t field81;
    uint8_t field82;
    uint8_t cFlags;
};

// src: PC_PDB_2019 CombatPath
class CombatPath : public NiRefObject
{
public:
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void Start();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0A();
    virtual void vfunc0B();
    virtual void vfunc0C();
    virtual void vfunc0D();
    virtual void vfunc0E();
    virtual void vfunc0F();
    virtual void vfunc10();
    virtual PathingRequest* GetPathingRequest();
};

class CombatAimController;

// src: PC_PDB_2019 CombatFlagsT<__int64>
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) { Flags[0] = aFlags; }
    T Flags[1];
};

// src: PC_PDB_2019 CombatPathUtilities
class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
};

// src: PC_PDB_2019 CombatAcquireObject
class CombatAcquireObject
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint32_t field18;
    NiPoint3 kLocation;
    float fDistance;
    uint32_t field2C;
};

// src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction
{
};

// src: PC_PDB_2019 CombatBehaviorAcquireFurniture
class CombatBehaviorAcquireFurniture : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;
};

// Starts a path to the furniture.
// src: PC_PDB_2019 0x1410cfdf0
void CombatBehaviorAcquireFurniture::Enter()
{
    CombatHandlePtrProxy<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    spPath = CombatPathUtilities::CreatePath(spattacker.GetPointer(), Furniture.kLocation, DAT_142d79a04, CombatFlagsT<__int64>(5));
    const float fDistance = Furniture.fDistance;
    const float fAngle = DAT_145ad8af8;
    spPath->GetPathingRequest()->SetGoal(fDistance, fAngle);
    spPath->Start();
}
}   // namespace f4m_1410cfdf0
