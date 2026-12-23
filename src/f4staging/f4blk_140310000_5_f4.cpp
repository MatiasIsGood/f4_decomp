// src/f4staging/f4blk_140310000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x140315610
namespace f4m_140315610 {
class BGSAction;
class BGSDialogueBranch;
class BGSKeyword;
class MessageMenuManager;
class PlayerCamera;
class TESBoundObject;
class TESIdleForm;
class TESIdleManager;
class TBO_InstanceData;

// Virtual slots omitted by shared headers; PC_PDB_2019 layouts and local call-site bindings.
struct IKeywordFormBase_vtbl
{
    void *pDestructor;
    bool (*HasKeyword)(IKeywordFormBase *apThis, const BGSKeyword *apKeyword,
                       const TBO_InstanceData *apInstanceData);
};

struct IAnimationGraphManagerHolder_vtbl
{
    void *pDestructor;
    bool (*NotifyAnimationGraphImpl)(IAnimationGraphManagerHolder *apThis, const BSFixedString &arEventName);
};

struct ActorState_vtbl
{
    void *pReserved[36];
    int (*QInteractionState)(ActorState *apThis);
};

struct Actor_vtbl
{
    void *pReserved[249];
    void (*OnFurnitureLeft)(Actor *apThis);
};

struct PlayerCharacter_vtbl
{
    void *pReserved[254];
    bool (*IsInCombat)(void *apThis);
};

// Form-type values compared by this activation routine.
enum
{
    kFormTypeKeyword = 4,
    kFormTypeTerminal = 0x37,
    kFormTypeActorReference = 0x41
};

// Workbench types tested during furniture activation.
enum
{
    kWorkbenchWeapons = 2,
    kWorkbenchArmor = 7,
    kWorkbenchPowerArmor = 8
};

// Default-object slots consulted during player furniture activation.
enum
{
    kDefaultObjectActionActivate = 43,
    kDefaultObjectKeywordActivatorFurnitureNoPlayer = 224
};

class BGSDefaultObjectManager : public TESForm
{
  public:
    TESForm *pObjectArray[394];
};

class PlayerCharacter : public Actor
{
  public:
    bool CanPassTime(TESObjectREFR *, bool, bool);
    bool InitiateSitSleepPackage(TESObjectREFR *);

    unsigned char pad_0490[0xa30 - 0x490];
    unsigned int uiJailSentence; // 0xa30
    unsigned char pad_0a34[0xbc0 - 0xa34];
    float fSitHeadingDelta; // 0xbc0
    unsigned char pad_0bc4[0xdfc - 0xbc4];
    unsigned char ucPlayerFlags; // 0xdfc
};

struct WorkbenchData
{
    char cType;
};

class TESFurniture : public TESForm
{
  public:
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    bool IsWorkbench(const TESObjectREFR *) const;

    unsigned char pad_0020[0xd8 - 0x20];
    IKeywordFormBase keywordForm; // 0xd8
    unsigned char pad_00e0[0x178 - 0xe0];
    WorkbenchData wbData; // 0x178
    unsigned char pad_0179[3];
    unsigned int uiFurnFlags; // 0x17c
};

// src: PC_PDB_2019 NiPointer<TESObjectREFR>, Mathisto layout facts.
template <class T> class NiPointer
{
  public:
    explicit NiPointer(T *object = nullptr) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->BSHandleRefObject::IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    operator T *() const
    {
        return m_pObject;
    }
    T *m_pObject;
};

// src: PC_PDB_2019 ActionInput/ActionOutput/BGSActionData, Mathisto layout facts.
extern "C" void FUN_141b41ca0(BSFixedString *);
extern "C" void FUN_141b41e60(BSFixedString *);
class ActionInput
{
  public:
    enum ACTIONPRIORITY
    {
        kPriorityImperative,
        kPriorityQueue,
        kPriorityTry
    };
    struct Data
    {
        Data() {}
        Data(float f) : fData(f) {}
        union {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
    virtual ~ActionInput();
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction *pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data);
};
class ActionOutput
{
  public:
    ActionOutput()
    {
        FUN_141b41ca0(&AnimEvent);
        FUN_141b41ca0(&TargetAnimEvent);
        iResult = 0;
        pSequence = nullptr;
        pAnimObjIdle = nullptr;
        uiSequenceIndex = 0;
    }
    ~ActionOutput()
    {
        FUN_141b41e60(&TargetAnimEvent);
        FUN_141b41e60(&AnimEvent);
    }
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm *pSequence;
    const TESIdleForm *pAnimObjIdle;
    unsigned int uiSequenceIndex;
};
class BGSActionData : public ActionInput, public ActionOutput
{
  public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *target, BGSAction *action, TESObjectREFR *ref,
                  Data data)
        : ActionInput(priority, target, action, ref, data), ActionOutput(), uiFlags(0)
    {
    }
    virtual ~BGSActionData()
    {
    }
    unsigned int uiFlags;
};

// Jail callback ABI: IMessageBoxCallback layout and the local construction site.
struct ServeJailTimeCallback
{
    ServeJailTimeCallback();
    const void *const *__vftable;
    unsigned int uiRefCount;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class ObjectRefHandleVal : public ObjectRefHandle
{
  public:
    ObjectRefHandleVal()
    {
        iBits = 0;
    }
    ObjectRefHandleVal(const ObjectRefHandleVal &arOther)
    {
        iBits = arOther.iBits;
    }
    ObjectRefHandleVal &operator=(const ObjectRefHandleVal &arOther)
    {
        iBits = arOther.iBits;
        return *this;
    }
};

struct TESObjectREFR_HandleAccessor : TESObjectREFR
{
    ObjectRefHandleVal FUN_140411410();
};

struct AIProcess_HandleAccessor : AIProcess
{
    ObjectRefHandleVal FUN_140e753a0() const;
};

// Native named services whose owning shared headers are not shipped yet.
template <class T> class BSTSingletonImplicit
{
  public:
    static T &QInstance();
};
class TESIdleManager
{
  public:
    TESIdleForm *GetIdleToPlay(BGSActionData *);
};
class PlayerCamera
{
  public:
    void StartFurnitureMode(const TESObjectREFR *);
};
class IMessageBoxCallback;
enum WARNING_TYPES
{
    kWarningServeJailTime = 0x1a
};
class MessageMenuManager
{
  public:
    void CreateYesNoMessage(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES, bool, bool);
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &, NiPointer<T> &);
};

extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern TESForm *DAT_1458e3608;
extern PlayerCamera *DAT_1458ceb28;
extern TESIdleManager *DAT_1458d0aa0;
extern MessageMenuManager *DAT_1458d0ae8;
extern const unsigned int DAT_1438cce04;
extern const char *DAT_143731d68;
extern const char *DAT_143732c50;
extern const char *DAT_143732c38;
extern const char *DAT_143732c68;
extern const char *DAT_1437317e0;
extern const char DAT_142c4bb83[];
extern const void *const DAT_142c77440[];

extern "C" BGSKeyword *FUN_1401e29d0();

extern "C" ObjectRefHandle *FUN_140411410(TESObjectREFR *apThis, ObjectRefHandle *apOut);
namespace TESObjectREFR_Events
{
void SendOnPlayerUseWorkBench(const NiPointer<TESObjectREFR> &);
}
extern "C" bool FUN_14047c800(const TESObjectREFR *apRef, Actor *apActor, bool abCheckPlayer);
extern "C" bool FUN_14047c9a0(const TESObjectREFR *apRef);

namespace SendHUDMessage
{
void ShowHUDMessage(const char *, const char *, bool, bool);
}
extern "C" bool FUN_140e3a4d0(AIProcess *apThis, Actor *apActor, int aeTopicType, int aeTopicSubtype,
                              TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abUnk1, bool abUnk2,
                              bool abUnk3, bool abUnk4);
extern "C" ObjectRefHandle *FUN_140e753a0(const AIProcess *apThis, ObjectRefHandle *apOut);

inline ObjectRefHandleVal CallProcessOccupied(const AIProcess *apProcess)
{
    ObjectRefHandleVal h;
    return *static_cast<ObjectRefHandleVal *>(FUN_140e753a0(apProcess, &h));
}
inline ObjectRefHandleVal CallGetOccupiedFurniture(const AIProcess *apProcess)
{
    return CallProcessOccupied(apProcess);
}


class SitWaitMenu
{
  public:
    static void OnExitFurniture();
};
// Native by-value handle arguments are indirect; the current shared handle omits that copy ABI.
void FUN_1412b1510(ObjectRefHandleVal aHandle, bool abSleeping);
namespace UIUtils
{
bool HasRequiredInventoryForCraftingMenu(TESObjectREFR *);
}
extern "C" unsigned int FUN_141b42170(const BSFixedString *apThis);

void *operator new(size_t);
inline ServeJailTimeCallback::ServeJailTimeCallback() : __vftable(DAT_142c77440), uiRefCount(0)
{
}

namespace
{
typedef bool (*HasKeywordFunction)(IKeywordFormBase *, const BGSKeyword *, const TBO_InstanceData *);
// The real keyword virtual slot, until the shared interface declares its signature.
inline HasKeywordFunction &KeywordFunctionSlot(IKeywordFormBase *form)
{
    return (*reinterpret_cast<IKeywordFormBase_vtbl **>(form))->HasKeyword;
}

inline bool HasKeyword(const IKeywordFormBase &arForm, const BGSKeyword *apKeyword)
{
    IKeywordFormBase_vtbl *pVtable = *reinterpret_cast<IKeywordFormBase_vtbl *const *>(&arForm);
    return pVtable->HasKeyword(const_cast<IKeywordFormBase *>(&arForm), apKeyword, nullptr);
}

inline bool NotifyAnimationGraph(IAnimationGraphManagerHolder *apHolder, const BSFixedString &arEventName)
{
    IAnimationGraphManagerHolder_vtbl *pVtable =
        *reinterpret_cast<IAnimationGraphManagerHolder_vtbl *const *>(apHolder);
    return pVtable->NotifyAnimationGraphImpl(apHolder, arEventName);
}

inline int QInteractionState(Actor *apActor)
{
    ActorState *pState = static_cast<ActorState *>(apActor);
    ActorState_vtbl *pVtable = *reinterpret_cast<ActorState_vtbl *const *>(pState);
    return pVtable->QInteractionState(pState);
}

inline void NotifyFurnitureLeft(Actor *apActor)
{
    Actor_vtbl *pVtable = *reinterpret_cast<Actor_vtbl *const *>(apActor);
    pVtable->OnFurnitureLeft(apActor);
}

inline bool IsPlayerInCombat(PlayerCharacter *apPlayer)
{
    PlayerCharacter_vtbl *pVtable = *reinterpret_cast<PlayerCharacter_vtbl *const *>(apPlayer);
    return pVtable->IsInCombat(apPlayer);
}

// The keyword a form holds for the combat check, or null when it is not a keyword.
inline const BGSKeyword *GetKeywordOf(TESForm *apForm)
{
    return apForm != nullptr && apForm->cFormType == kFormTypeKeyword
               ? reinterpret_cast<const BGSKeyword *>(apForm)
               : nullptr;
}

// The furniture a reference points at.
inline TESFurniture *GetFurnitureOf(const TESObjectREFR *apRef)
{
    return reinterpret_cast<TESFurniture *>(apRef->data.pObjectReference);
}
} // namespace

// src: PC_PDB_2019 0x140315610
bool TESFurniture::Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *,
                            int aiActionData)
{
    if (apActionRef != nullptr)
    {
        Actor *pActor =
            apActionRef->cFormType == kFormTypeActorReference ? static_cast<Actor *>(apActionRef) : nullptr;
        if (pActor != nullptr)
        {

            TESObjectREFR *apTarget = apItemActivated;
            bool bBlockedByCombat = false;
            bool bResult = false;
            bool bStartCamera;

            if (pActor == DAT_145aa4388 && QInteractionState(pActor) == 0)
            {
                if (IsWorkbench(apTarget))
                {
                    if (IsPlayerInCombat(DAT_145aa4388))
                    {
                        if (!HasKeyword(*reinterpret_cast<const IKeywordFormBase *>(
                                            reinterpret_cast<const char *>(apTarget) + 0x50),
                                        GetKeywordOf(DAT_1458e3608)))
                        {
                            SendHUDMessage::ShowHUDMessage(DAT_143731d68, nullptr, true, true);
                            goto done;
                        }
                    }

                    if (!UIUtils::HasRequiredInventoryForCraftingMenu(apTarget) && FUN_14047c9a0(apTarget))
                    {
                        switch (GetFurnitureOf(apTarget)->wbData.cType)
                        {
                        case kWorkbenchPowerArmor:
                            SendHUDMessage::ShowHUDMessage(DAT_143732c68, nullptr, true, true);
                            break;
                        case kWorkbenchArmor:
                            SendHUDMessage::ShowHUDMessage(DAT_143732c38, nullptr, true, true);
                            break;
                        case kWorkbenchWeapons:
                            SendHUDMessage::ShowHUDMessage(DAT_143732c50, nullptr, true, true);
                            break;
                        default:
                            break;
                        }
                        goto done;
                    }
                }
                else if (KeywordFunctionSlot(&keywordForm)(&keywordForm, FUN_1401e29d0(), nullptr) &&
                         FUN_14047c800(apTarget, pActor, false))
                {
                    goto done;
                }
            }

            if (pActor == DAT_1459d6fd0)
                FUN_140e3a4d0(pActor->pCurrentProcess, pActor, 7, 0x79, apTarget, nullptr, false, false,
                              false, false);

            bStartCamera = false;
            if (QInteractionState(pActor) == 0 && pActor == DAT_1459d6fd0)
            {
                if ((uiFurnFlags & 0x80000000u) > 0)
                {
                    if (DAT_145aa4388->uiJailSentence > 0 && (DAT_145aa4388->ucPlayerFlags & 0x80u) == 0)
                    {
                        ServeJailTimeCallback *pCallback = new ServeJailTimeCallback;
                        DAT_1458d0ae8->CreateYesNoMessage(DAT_142c4bb83, DAT_1437317e0,
                                                          reinterpret_cast<IMessageBoxCallback *>(pCallback),
                                                          kWarningServeJailTime, false, false);
                    }
                    else if (DAT_145aa4388->CanPassTime(apTarget, true, false))
                    {
                        FUN_1412b1510(static_cast<TESObjectREFR_HandleAccessor *>(apTarget)->FUN_140411410(), true);
                    }
                }
                else
                {
                    DAT_145aa4388->fSitHeadingDelta = 0.0f;

                    if (!HasKeyword(
                            keywordForm,
                            reinterpret_cast<const BGSKeyword *>(
                                BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance()
                                    .pObjectArray[kDefaultObjectKeywordActivatorFurnitureNoPlayer])))
                    {
                        if (IsPlayerInCombat(DAT_145aa4388) &&
                            !KeywordFunctionSlot(&keywordForm)(&keywordForm, FUN_1401e29d0(), nullptr) &&
                            !HasKeyword(*reinterpret_cast<const IKeywordFormBase *>(
                                            reinterpret_cast<const char *>(apTarget) + 0x50),
                                        GetKeywordOf(DAT_1458e3608)) &&
                            cFormType != kFormTypeTerminal)
                        {
                            bBlockedByCombat = true;
                        }
                        else
                        {
                            bStartCamera = DAT_145aa4388->InitiateSitSleepPackage(apTarget);
                        }
                    }
                    else
                    {
                        if (apTarget != nullptr)
                        {
                            BGSAction *pAction = reinterpret_cast<BGSAction *>(
                                BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance()
                                    .pObjectArray[kDefaultObjectActionActivate]);

                            BGSActionData actionInput(ActionInput::kPriorityTry, apTarget, pAction, nullptr,
                                                      0.0f);

                            DAT_1458d0aa0->GetIdleToPlay(&actionInput);
                            if (FUN_141b42170(&actionInput.AnimEvent) != 0)
                                NotifyAnimationGraph(&static_cast<IAnimationGraphManagerHolder &>(*apTarget),
                                                     actionInput.AnimEvent);
                        }
                    }
                }
            }
            else if ((pActor->nInteractingState & 3) != 0)
            {
                if (pActor == DAT_1459d6fd0)
                {
                    bStartCamera = true;
                    DAT_145aa4388->fSitHeadingDelta = 0.0f;
                    SitWaitMenu::OnExitFurniture();

                    AIProcess *pProcess = DAT_145aa4388->pCurrentProcess;
                    ObjectRefHandleVal ahFurniture(pProcess != nullptr ? ObjectRefHandleVal(static_cast<const AIProcess_HandleAccessor *>(pProcess)->FUN_140e753a0()) : ObjectRefHandleVal(*reinterpret_cast<const ObjectRefHandleVal *>(&DAT_1438cce04)));

                    NiPointer<TESObjectREFR> spoccupiedFurniture;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                        ahFurniture, spoccupiedFurniture);
                    if (spoccupiedFurniture != nullptr)
                        apTarget = spoccupiedFurniture;
                }

                NotifyFurnitureLeft(pActor);
            }

            if (bStartCamera)
            {
                if (IsWorkbench(apTarget))
                {
                    TESObjectREFR_Events::SendOnPlayerUseWorkBench(NiPointer<TESObjectREFR>(apTarget));
                }
                DAT_1458ceb28->StartFurnitureMode(apTarget);
            }

            bResult = true;
            if (bBlockedByCombat)
            {
                SendHUDMessage::ShowHUDMessage(DAT_143731d68, nullptr, true, true);
                bResult = false;
            }
        done:
            return bResult;
        }
    }
    return false;
}
}   // namespace f4m_140315610
