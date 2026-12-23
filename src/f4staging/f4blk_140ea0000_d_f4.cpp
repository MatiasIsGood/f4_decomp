// src/f4staging/f4blk_140ea0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x140ead060
namespace f4m_140ead060 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetInteractionHandle() const;
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR> QActivatePickRef() const;
};

extern ViewCasterBase* DAT_1458e2b30; // ViewCaster::pinstanceS (the crosshair's view caster)

class PlayerCharacter : public Actor
{
public:
    void DoLoopingActivate();

    // The looping activation's reference (offset 0xa5c) is not in the shared headers yet.
    BSPointerHandle<TESObjectREFR> QLoopingActivateRef() const
    {
        return *reinterpret_cast<const BSPointerHandle<TESObjectREFR>*>(reinterpret_cast<const char*>(this) + 0xa5c);
    }
};

// src: PC_PDB_2019 0x140ead060
void PlayerCharacter::DoLoopingActivate()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(QLoopingActivateRef(), spref);
    if (!spref)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(GetInteractionHandle(), spref);
    if (!spref)
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458e2b30->QActivatePickRef(), spref);
    if (spref)
        spref->ActivateRef(this, 0, 1, false, false, true);
}
}   // namespace f4m_140ead060

// @f4 0x140ead140
namespace f4m_140ead140 {
// src: PC_PDB_2019 0x140ead140

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
__forceinline void DestructItems(T* apItems, uint32_t auiCount)
{
    if (auiCount) { uint64_t i = auiCount; do { apItems->~T(); ++apItems; } while (--i); }
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
    }
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }
    __forceinline ~BSScrapArray()
    {
        T* pItems = (T*)pBuffer;
        if (pItems)
        {
            const uint32_t n = size; for (uint32_t i = 0; i < n; ++i) { pItems->~T(); ++pItems; }


            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BSFixedString
{
public:
    ~BSFixedString();
    const char* data;
};

namespace AnimationSystemUtils
{
    class UtilsClipData
    {
    public:
        ~UtilsClipData();
        char pad00[0x20];
    };
}

namespace InteractionUtils
{
    struct InteractionData
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> Clips;
        void* pData;
        BSFixedString strName;
        uint64_t uiFlags;
    };
}

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    uint32_t uiFlags;

};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    bool IsNull() const { return uiHandle == 0; }
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
};

class TESObjectREFR;
class TESRace;
class TESBoundObject;
class BGSScene;
class BGSSoundDescriptorForm;
class HandleManager;
class Actor;

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };
enum EXTRA_FLAGS_ENUM { EXTRA_FLAG_ACTIVATING = 1, EXTRA_FLAG_BLOCKED = 2, EXTRA_FLAG_NO_INTERACTION = 8 };
enum SOUND_LEVEL { SOUND_LEVEL_QUIET = 2, SOUND_LEVEL_NORMAL = 4 };

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role { ROLE_FURNITURE = 2 };
};

namespace InteractionUtils
{
    bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFirstOnly, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiFlags, const TESObjectREFR* apActor, const TESObjectREFR& arTarget, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arData);
}

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abFlag);
}

class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeLevel, float afValue);
};

struct Cached140c8e910;
Cached140c8e910* GetCached140c8e910();
bool DispatchToRegistryObserver(void* apRef);
int GetExtraDataStackCount(const void* apList);

class ExtraDataList
{
public:
    void SetExtraFlag(EXTRA_FLAGS_ENUM aeFlag, bool abSet);
    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const;
    BSPointerHandle<TESObjectREFR> GetOpenCloseActivateRef();
};

class BGSScene
{
public:
    bool QAllowDialogueCamera() const;
};

class DoorTeleportData
{
public:
    void* pLinkedDoor;
    uint32_t hDoor;
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual BGSScene* GetCurrentScene() const;
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual TESRace* GetVisualsRace() const;

    bool IsActivationBlocked() const;
    bool IsFurniture() const;
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abDefault, bool abFromScript, bool abLooping);
    DoorTeleportData* GetTeleport() const;
    void DisableInputForPlayer(const char* apReason, unsigned int auiFlags);

    bool GetExtraFlag(EXTRA_FLAGS_ENUM aeFlag) const { return pExtraList->GetExtraFlag(aeFlag); }
    const ExtraDataList* GetExtraList() const { return pExtraList; }
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }

    char pad08[0x1a - 8];
    uint8_t formType;
    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;
    char pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;
    char pad108[0x134 - 0x108];
    uint32_t uiRefFlags;
};

class Actor : public TESObjectREFR
{
public:
    SEX GetAnimationSex() const;
    bool IsSneaking() const;
    void SetActionSoundValue(int aiValue);

    bool IsChild() const { return (uiFlags >> 1) & 1; }

    char pad138[0x418 - 0x138];
    TESRace* pRace;
    char pad420[0x43c - 0x420];
    uint32_t uiFlags;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
};

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    TESObjectREFR* get() const { return pObject; }
    TESObjectREFR* operator->() const { return pObject; }
    TESObjectREFR* pObject;
};

class PlayerCharacter : public Actor
{
public:
    bool ActivateReference(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspActivateRef);
    Actor* GetActorDoingPlayerCommand();
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
protected:
    bool AIControlledActivate();
public:
    char pad440[0xa1c - 0x440];
    float fBusyTimer;
    char pada20[0xdfe - 0xa20];
    uint8_t cPlayerFlags;
};

struct PlayerControls
{
    char pad00[0x8a];
    bool bBlockActivate;
};

extern PlayerControls* DAT_1459da218;
extern TESObjectREFR* DAT_145ac7ba0;
extern SettingT<GameSettingCollection> sFailedActivation;
extern SettingT<GameSettingCollection> sPADisallowed;
extern SettingT<GameSettingCollection> sPARequired;
extern SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer;
extern float DAT_145ac7a08;
extern const float DAT_142c48d60;

bool PlayerCharacter::ActivateReference(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspActivateRef)
{
    bool bClearActivating = false;
    bool bActivated = false;
    if (!(uiRefFlags & 0xc0000) && aspActivateRef.get() && !aspActivateRef->IsActivationBlocked()
        && (aspActivateRef->IsFurniture() || (aspActivateRef->AsActor() && aspActivateRef->AsActor()->IsChild())))
    {
        BSScrapArray<InteractionUtils::InteractionData> entryData(9);
        EVENT_COLLECT_FILTER filter;
        TESRace* pRace = GetVisualsRace();
        if (pRace)
            InteractionUtils::CollectInteractionData(*pRace, GetAnimationSex(), DispatchToRegistryObserver(aspActivateRef.get()), BGSAnimationSubGraphDataSingleton::ROLE_FURNITURE, 0x8a, this, *aspActivateRef.get(), &filter, entryData);
        if (!(entryData.size > 0))
        {
            aspActivateRef->pExtraList->SetExtraFlag(EXTRA_FLAG_ACTIVATING, true);
            bClearActivating = true;
            if (!aspActivateRef->GetExtraList()->GetExtraFlag(EXTRA_FLAG_NO_INTERACTION))
            {
                TESRace* pOtherRace = (pRace == PowerArmor::GetPowerArmorRace()) ? this->pRace : PowerArmor::GetPowerArmorRace();
                Actor* pCommanded = GetActorDoingPlayerCommand();
                if (pOtherRace)
                    InteractionUtils::CollectInteractionData(*pOtherRace, GetAnimationSex(), DispatchToRegistryObserver(aspActivateRef.get()), BGSAnimationSubGraphDataSingleton::ROLE_FURNITURE, 0x8a, this, *aspActivateRef.get(), &filter, entryData);
                if (!(entryData.size > 0))
                    SendHUDMessage::ShowHUDMessage(sFailedActivation.uValue.str, 0, true, true);
                else if (!pCommanded)
                {
                    if (pOtherRace == PowerArmor::GetPowerArmorRace())
                        SendHUDMessage::ShowHUDMessage(sPARequired.uValue.str, 0, true, true);
                    else
                        SendHUDMessage::ShowHUDMessage(sPADisallowed.uValue.str, 0, true, true);
                }

            }
        }
    }
    if (cPlayerFlags & 2)
        AIControlledActivate();
    else if (!DAT_1459da218->bBlockActivate)
    {
        if (aspActivateRef.get() && aspActivateRef->pExtraList->GetOpenCloseActivateRef().IsNull() && !aspActivateRef->GetExtraList()->GetExtraFlag(EXTRA_FLAG_BLOCKED))
        {
            TESObjectREFR* pRef = aspActivateRef.get();
            bActivated = pRef->ActivateRef(this, 0, (short)GetExtraDataStackCount(pRef->pExtraList), false, false, false);
            if (bActivated && (!GetActorDoingPlayerCommand() || CloseEnoughForPlayerToActivate(aspActivateRef.get())))
            {
                DoorTeleportData* pTeleport = aspActivateRef->GetTeleport();
                if (pTeleport && pTeleport->hDoor && !pTeleport->pLinkedDoor)
                {
                    fBusyTimer = fTeleportDoorActivatePlayerBusyTimer.uValue.f + DAT_145ac7a08;
                    DisableInputForPlayer("BusyActivatingTeleportDoor", 0x924);
                }
            }
            BGSScene* pScene = aspActivateRef->GetCurrentScene();
            if (pScene && pScene->QAllowDialogueCamera())
                DAT_145ac7ba0 = aspActivateRef.get();
        }
        if (aspActivateRef.get() && bActivated)
        {
            if (aspActivateRef->pObjectReference->formType != 0x20 || !aspActivateRef->GetTeleport())
                SetActionSoundValue(AiFormulas::GetSoundLevelValue(IsSneaking() ? SOUND_LEVEL_QUIET : SOUND_LEVEL_NORMAL, DAT_142c48d60));
        }
        else
            UIUtils::PlayMenuSound((const BGSSoundDescriptorForm*)GetCached140c8e910(), true);
    }
    if (bClearActivating)
        aspActivateRef->pExtraList->SetExtraFlag(EXTRA_FLAG_ACTIVATING, false);
    return bActivated;
}
}   // namespace f4m_140ead140

// @f4 0x140ead610
namespace f4m_140ead610 {
class TESBoundObject : public TESForm {};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
class ActorValue {
public:
  ActorValueInfo *otherValues[46];
  ActorValueInfo *pPERCEPTION;
};
class TESFullName : public BaseFormComponent {
public:
  virtual unsigned GetFullNameLength() const;
  virtual const char *GetFullName() const;
};
class TESKey {
public:
  char boundObject[0x68];
  TESFullName fullName;
};
struct REFR_LOCK {
  unsigned char cBaseLevel;
  TESKey *pKey;
};
class ExtraLock {
public:
  char extraData[0x18];
  REFR_LOCK *pLock;
};
extern void FUN_141b11be0(void *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? static_cast<void *>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { FUN_141b10d00(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count)
      : object(object), count(count), reason(0), pOtherContainer(0),
        pDropLoc(0), pRotate(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  void *pOtherContainer;
  void *pDropLoc;
  void *pRotate;
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct BGSObjectInstance {
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};

class BGSLocation;
class TESTopicInfo;
class BGSAnimationSequencer;
class TESPackage;
class BGSScene;
class DialogueResponse;
class BGSDialogueBranch;
class ActorCause;
struct ObjectRefHandle {
  unsigned handle;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle &other) : handle(other.handle) {}
};
class TESObjectREFR : public TESForm {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &a_originalLocation,
                                 NiPoint3 &a_originalAngle,
                                 TESForm *&a_locationFormOut,
                                 TESForm *a_locationForm);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *a_location);
  virtual void Update3DPosition(bool a_warp);
  virtual void UpdateSoundCallBack(bool a_endSceneAction);
  virtual bool SetDialoguewithPlayer(bool a_flag, bool a_forceGreet,
                                     TESTopicInfo *a_topicInfo);
  virtual void AddDynamicIdleCRC(unsigned a_crc);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *a_crcs,
                                          unsigned a_requestSize) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool a_val);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *a_scene);
  virtual bool UpdateInDialogue(DialogueResponse *a_response, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *a_exclusiveBranch);
  virtual void StopCurrentDialogue(bool a_force);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *a_actorCause);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &a_position);
  virtual void UpdateRefLight(float a_delta);
  virtual ObjectRefHandle RemoveItem(RemoveItemData &a_data);

  char interfaces[0x58 - 0x20];
  ActorValueOwner actorValues;
  char referenceData[0xe0 - 0x60];
  TESBoundObject *pObjectReference;
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool TryUnlockObject(TESObjectREFR *apLockedRef, bool abAutoAttempt);
};
class TESObjectWEAP;
extern bool FUN_140d90410(Actor const *self, class TESBoundObject *apObj,
                          int aeFormID, int ainumber, unsigned int aId,
                          void *aeMatchId) throw();
extern struct REFR_LOCK *FUN_14047fee0(TESObjectREFR const *self) throw();
extern class ExtraLock *FUN_140480060(TESObjectREFR *self) throw();
extern int FUN_1400b7d40(REFR_LOCK const *self,
                         class TESObjectREFR *apOwner) throw();
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...) throw();
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern bool FUN_1400b7e90(int aeLevel) throw();
extern bool FUN_1406647f0(int aeLockLevel) throw();
extern class ActorValue &FUN_14006b1f0() throw();
extern int FUN_1400b7db0(REFR_LOCK const *self,
                         class TESObjectREFR *apOwner) throw();
extern float FUN_1406647a0(float afPlayerPerception, int aiLockLevel) throw();
extern bool FUN_140560d00(int arg0, class Actor *arg1, ...) throw();
extern float FUN_141b12ec0() throw();
extern class TESForm *FUN_14047ed20(TESObjectREFR const *self) throw();
extern void FUN_140d84a60(Actor *self, class TESObjectREFR *apRef,
                          class TESForm *apOwnership, int aiCrime) throw();
extern void FUN_1400b7e10(REFR_LOCK *self, bool abLocked) throw();
extern void FUN_1403edba0(TESObjectREFR *self) throw();
extern float FUN_140664940(int aeLockLevel) throw();
extern void FUN_140db90f0(Actor *self, float afAmount, bool abDirect,
                          class TESObjectREFR *apActionTarget,
                          class TESObjectWEAP *apKillWeapon) throw();
extern void FUN_14129cb70(class TESObjectREFR *apLockedRef) throw();

extern Actor *DAT_145aa4388;
extern TESBoundObject *DAT_1459d6f60;
extern const char *DAT_1437319d8, *DAT_1437319f0, *DAT_143731a38,
    *DAT_143731a50;
extern const char *DAT_143731990, *DAT_1437319a8, *DAT_143731a20,
    *DAT_143731a08, *DAT_1437319c0;

// src: PC_PDB_2019 0x140ead610
bool PlayerCharacter::TryUnlockObject(TESObjectREFR *apLockedRef,
                                      bool abAutoAttempt) {
  bool unlocked = false;
  if (apLockedRef) {
    int eUseItem;
    bool hasPick = FUN_140d90410(this, DAT_1459d6f60, 0, 1, 0, &eUseItem);
    REFR_LOCK *lock = FUN_14047fee0(apLockedRef);
    ExtraLock *extraLock = FUN_140480060(apLockedRef);
    if (lock && extraLock) {
      int level = FUN_1400b7d40(lock, 0);
      if (level == 4) {
        if (lock->pKey) {
          char message[260];
          const char *format = DAT_1437319d8;
          FUN_1400431d0(message, sizeof(message), format,
                        lock->pKey->fullName.GetFullName());
          FUN_140ae1e90(message, 0, true, true);
        } else {
          FUN_140ae1e90(DAT_1437319f0, 0, true, true);
        }
      } else if (FUN_1400b7e90(level)) {
        FUN_140ae1e90(DAT_143731a38, 0, true, true);
      } else if (level == 6) {
        FUN_140ae1e90(DAT_143731a50, 0, true, true);
      } else if (!hasPick) {
        FUN_140ae1e90(DAT_143731990, 0, true, true);
      } else if (!FUN_1406647f0(level)) {
        FUN_140ae1e90(DAT_1437319a8, 0, true, true);
      } else if (abAutoAttempt) {
        ActorValueInfo *perception = FUN_14006b1f0().pPERCEPTION;
        float fchance = FUN_1406647a0(actorValues.GetActorValue(*perception),
                                      FUN_1400b7db0(lock, 0));
        BGSObjectInstance objectInstance(apLockedRef, 0);
        FUN_140560d00(91, DAT_145aa4388, &objectInstance, &fchance);
        float chance = fchance;
        if (!(FUN_141b12ec0() > chance)) {
          switch (apLockedRef->pObjectReference->cFormType) {
          case 31:
            FUN_140ae1e90(DAT_143731a20, 0, true, true);
            break;
          case 32:
            FUN_140ae1e90(DAT_143731a08, 0, true, true);
            break;
          }
          if (FUN_14047ed20(apLockedRef))
            FUN_140d84a60(this, apLockedRef, FUN_14047ed20(apLockedRef), -1);
          FUN_1400b7e10(extraLock->pLock, false);
          FUN_1403edba0(apLockedRef);
          FUN_140db90f0(this, FUN_140664940(level), false, 0, 0);
          unlocked = true;
        } else {
          FUN_140ae1e90(DAT_1437319c0, 0, true, true);
          RemoveItemData data(DAT_1459d6f60, 1);
          RemoveItem(data);
        }
      } else {
        FUN_14129cb70(apLockedRef);
      }
    }
  }
  return unlocked;
}
}   // namespace f4m_140ead610
