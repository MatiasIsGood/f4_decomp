// src/f4staging/f4blk_140df0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140dfa1f0
namespace f4m_140dfa1f0 {
struct Iface58 {
    virtual void v00();
    virtual float Check(void* obj);
};

struct Owner {
    uint8_t pad00[0x58];
    Iface58 iface;
};

struct Target {
    uint8_t pad00[0x100];
    void* obj100;
};

struct CheckFunctor {
    bool* flag;
    Owner* owner;
};

extern "C" bool FUN_140dfa1f0(CheckFunctor* self, const Target* target) {
    void* obj = target->obj100;
    *self->flag = obj && self->owner->iface.Check(obj) <= 0.0f;
    return !*self->flag;
}
}   // namespace f4m_140dfa1f0

// @f4 0x140dfa9b0
namespace f4m_140dfa9b0 {
class Actor;
class ActorValueInfo;
class CachedActorValues;
extern "C" void FUN_140e92380(CachedActorValues*, const ActorValueInfo&);
extern "C" void FUN_140e923c0(CachedActorValues*, const ActorValueInfo&);

class ActorValueInfo {
public:
    bool CachesBaseValue() const { return flags.cacheBase; }
    bool CachesCurrentValue() const { return flags.cacheCurrent; }
    unsigned GetDependentCount() const { return dependentCount; }
    const ActorValueInfo* GetDependent(unsigned index) const
    {
        return index < dependentCount ? dependents[index] : 0;
    }

private:
    char beforeDependents[0x78];
    ActorValueInfo* dependents[30];
    char beforeFlags[4];
    struct {
        unsigned other : 4;
        unsigned cacheBase : 1;
        unsigned cacheCurrent : 1;
    } flags;
    char beforeDependentCount[4];
    unsigned dependentCount;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char beforeActorValueOwner[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};

class AIProcess {
    char beforeCachedValues[0x58];

public:
    CachedActorValues* cachedValues;
};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo&);
};

enum ACTOR_VALUE_MODIFIER { kPermanentModifier, kTemporaryModifier, kDamageModifier };

class ModActorValueFunctor {
public:
    float operator()()
    {
        const float oldValue = modifiers[modifier];
        modifiers[modifier] = newValue;
        return newValue - oldValue;
    }

private:
    float* modifiers;
    ACTOR_VALUE_MODIFIER modifier;
    float newValue;
};

namespace ActorUtils {
bool CanAlterActorValue(Actor&, const ActorValueInfo&);
}

class Actor : public TESObjectREFR {
public:
    void HandleActorValueModified(const ActorValueInfo&, float, float, Actor*);

protected:
    template <class Functor> void AlterActorValue(const ActorValueInfo&, Functor&, Actor*);

private:
    void InvalidateCachedActorValue(const ActorValueInfo& info)
    {
        if (currentProcess && currentProcess->cachedValues) {
            if (info.CachesBaseValue())
                FUN_140e92380(currentProcess->cachedValues, info);
            if (info.CachesCurrentValue())
                FUN_140e923c0(currentProcess->cachedValues, info);
        }
    }

    char beforeProcess[0x2a0];
    AIProcess* currentProcess;
    char beforeActorValueStorage[0x30];
    ActorValueStorage actorValueStorage;
};

// src: PC_PDB_2019 0x140dfa9b0
template <>
void Actor::AlterActorValue<ModActorValueFunctor>(const ActorValueInfo& info, ModActorValueFunctor& modify, Actor* source)
{
    if (ActorUtils::CanAlterActorValue(*this, info)) {
        const float previousValue = GetActorValue(info);
        const float delta = modify();
        InvalidateCachedActorValue(info);
        for (unsigned index = 0; index < info.GetDependentCount(); ++index) {
            if (const ActorValueInfo* dependent = info.GetDependent(index)) {
                InvalidateCachedActorValue(*dependent);
                actorValueStorage.RemoveBaseActorValue(*dependent);
            }
        }
        if (delta != 0.0f)
            HandleActorValueModified(info, previousValue, delta, source);
    }
}
}   // namespace f4m_140dfa9b0

// @f4 0x140dfab30
namespace f4m_140dfab30 {
// Only the members this function needs; layouts and names from the PC_PDB_2019 pack types.
// Base classes are declared so that the fields read here sit at their real offsets.

class Actor;
class ActorValueInfo;
class TESPackage;
class ActorPackageData;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class TESObjectCELL;

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESDescription : public BaseFormComponent
{
public:
    unsigned int uiFileOffset;     // +08 guess
    unsigned int uiChunkOffset;    // +0C guess
    unsigned int uiUnknown10;      // DescriptionText (BGSLocalizedStringDL), not used here
};

class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    uint64_t uiUnknown48;   // pModifiedCallback (std::function) storage, not used here
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // cFormEditorID (BSStringT) data, not used here
    uint64_t uiUnknown70;   // cFormEditorID length fields, not used here
    const ActorValueInfo* pDependentActorValues[15];  // +78 (fixed array in the pdb)
    uint64_t uiUnknownF0;   // pDerivationFunction (std::function) storage, not used here
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    const char* sEnumNames[10];               // +110 (fixed array in the pdb)
    const char* strAbbreviation;              // +160 BGSLocalizedString
    int iOldActorValue;                       // +168
    unsigned int uFlags;                      // +16C
    unsigned int eAVType;                     // +170 ActorValue::AVType
    unsigned int uiNumDependentActorValues;   // +174
    unsigned int uiEnumCount;                 // +178
    int iFullCacheIndex;                      // +17C
    int iPermanentCacheIndex;                 // +180

    // Names are guesses: flag 0x10 pairs with iFullCacheIndex, flag 0x20 with iPermanentCacheIndex.
    bool IsFullCached() const { return (uFlags & 0x10) != 0; }
    bool IsPermanentCached() const { return (uFlags & 0x20) != 0; }
};

class ModBaseActorValueFunctor
{
public:
    float operator()();

    Actor* pOwner;                // +00
    const ActorValueInfo* pInfo;  // +08
    float fDelta;                 // +10
};

class CachedValues;

// Both named CachedValues::SetPermanentActorValueDirty in the 2019 symbols; not bound in the symbol map.
void FUN_140e92380(CachedValues* pCachedValues, const ActorValueInfo& arInfo);
void FUN_140e923c0(CachedValues* pCachedValues, const ActorValueInfo& arInfo);

class ActorPackage
{
public:
    BSSpinLock PackageLock;                 // +00
    TESPackage* pPackage;                   // +08
    ActorPackageData* pData;                // +10
    unsigned int hTarget;                   // +18 BSPointerHandle<TESObjectREFR>
    int iCurrentProcedureIndex;             // +1C
    float fPackageStartTime;                // +20
    unsigned int iModifiedPackageFlag;      // +24
    unsigned short iModifiedInterruptFlag;  // +28
    unsigned char ucActorPackageFlags;      // +2A
    unsigned char ucPreferredSpeed;         // +2B
};

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;    // +00
    MiddleHighProcessData* pMiddleHigh;  // +08
    HighProcessData* pHigh;              // +10
    ActorPackage CurrentPackage;         // +18
    float fHourLastProcessed;            // +48
    float fTimeAdjustmentsMade;          // +4C
    unsigned int iDateLastProcessed;     // +50
    CachedValues* pCachedValues;         // +58
};

class ActorValueStorage
{
public:
    void RemoveBaseActorValue(const ActorValueInfo& arInfo);
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                  // +00
    void* pSinksA;                     // +08 BSTArray, not used here
    uint64_t uiUnknown10;              // meaning unknown
    uint64_t uiUnknown18;              // meaning unknown
    void* pPendingRegistersA;          // +20 BSTArray, not used here
    uint64_t uiUnknown28;              // meaning unknown
    uint64_t uiUnknown30;              // meaning unknown
    void* pPendingUnregistersA;        // +38 BSTArray, not used here
    uint64_t uiUnknown40;              // meaning unknown
    uint64_t uiUnknown48;              // meaning unknown
    unsigned char cNotifying;          // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;  // +B8
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class CombatController;
class TESFaction;

namespace ActorUtils
{
    bool CanAlterActorValue(Actor& arActor, const ActorValueInfo& arInfo);
}

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void HandleActorValueModified(const ActorValueInfo& arInfo, float afOldValue, float afDelta, Actor* apSource);

protected:
    template <class FUNCTOR>
    void AlterActorValue(const ActorValueInfo& arInfo, FUNCTOR& functor, Actor* apSource);

public:
    unsigned int m_uFlags;                        // +2D0 NiTFlags<unsigned int, Actor>
    float fUpdateTargetTimer;                     // +2D4
    NiPoint3 EditorLocCoord;                      // +2D8
    NiPoint3 EditorLocRot;                        // +2E4
    TESForm* pEditorLocForm;                      // +2F0
    BGSLocation* pEditorLocation;                 // +2F8
    AIProcess* pCurrentProcess;                   // +300
    ActorMover* pActorMover;                      // +308
    BGSKeyword* pSpeakingAnimArchType;            // +310
    MovementControllerNPC* spMovementController;  // +318 BSTSmartPointer
    TESPackage* pInitialPackage;                  // +320
    CombatController* pCombatController;          // +328
    TESFaction* pVendorFaction;                   // +330
    ActorValueStorage AVStorage;                  // +338
};

// src: PC_PDB_2019 0x140dfab30
template <class FUNCTOR>
void Actor::AlterActorValue(const ActorValueInfo& arInfo, FUNCTOR& functor, Actor* apSource)
{
    if (!ActorUtils::CanAlterActorValue(*this, arInfo))
        return;

    float fOldValue = GetActorValue(arInfo);
    float fDelta = functor();

    if (pCurrentProcess && pCurrentProcess->pCachedValues)
    {
        if (arInfo.IsFullCached())
            FUN_140e92380(pCurrentProcess->pCachedValues, arInfo);
        if (arInfo.IsPermanentCached())
            FUN_140e923c0(pCurrentProcess->pCachedValues, arInfo);
    }

    for (unsigned int i = 0; i < arInfo.uiNumDependentActorValues; ++i)
    {
        const ActorValueInfo* pDependent = i < arInfo.uiNumDependentActorValues ? arInfo.pDependentActorValues[i] : 0;
        if (pDependent)
        {
            if (pCurrentProcess && pCurrentProcess->pCachedValues)
            {
                if (pDependent->IsFullCached())
                    FUN_140e92380(pCurrentProcess->pCachedValues, *pDependent);
                if (pDependent->IsPermanentCached())
                    FUN_140e923c0(pCurrentProcess->pCachedValues, *pDependent);
            }
            AVStorage.RemoveBaseActorValue(*pDependent);
        }
    }

    if (fDelta != 0.0f)
        HandleActorValueModified(arInfo, fOldValue, fDelta, apSource);
}

template void Actor::AlterActorValue<ModBaseActorValueFunctor>(const ActorValueInfo& arInfo,
                                                                ModBaseActorValueFunctor& functor, Actor* apSource);
}   // namespace f4m_140dfab30

// @f4 0x140dfaca0
namespace f4m_140dfaca0 {
class Actor;
class ActorValueInfo {
public:
  char pad0[0x78];
  ActorValueInfo *pDependentActorValues[15];
  char padF0[0x16c - 0xf0];
  unsigned uiFlags;
  unsigned uiPad170;
  unsigned uiNumDependentActorValues;

  bool GetPermanentDirtyA() const throw() { return (uiFlags >> 4) & 1; }
  bool GetPermanentDirtyB() const throw() { return (uiFlags >> 5) & 1; }
  ActorValueInfo *GetDependentActorValue(unsigned i) const throw() {
    return i < uiNumDependentActorValues ? pDependentActorValues[i] : 0;
  }
};
class ActorValueStorage {
public:
  bool GetBaseValueAt(const ActorValueInfo &arInfo, float &arResult) const throw();
  void SetBaseActorValue(const ActorValueInfo &arInfo, float afValue) throw();
  void RemoveBaseActorValue(const ActorValueInfo &arInfo) throw();
};
class CachedValues;
extern void FUN_140e92380(CachedValues *self, const ActorValueInfo &arInfo) throw();
extern void FUN_140e923c0(CachedValues *self, const ActorValueInfo &arInfo) throw();
class AIProcess {
public:
  char pad0[0x58];
  CachedValues *pCachedValues;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo);
};
class TESObjectREFRBase {
public:
  virtual ~TESObjectREFRBase();
  char pad8[0x50];
};
namespace ActorUtils {
bool CanAlterActorValue(Actor &arActor, const ActorValueInfo &arInfo) throw();
}
class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
  char pad60[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char pad308[0x338 - 0x308];
  ActorValueStorage AVStorage;

  void HandleActorValueModified(const ActorValueInfo &arInfo,
                                float afOriginalValue, float afDelta,
                                Actor *apSource) throw();
  void SetPermanentActorValueDirty(const ActorValueInfo &arInfo) throw() {
    if (pCurrentProcess && pCurrentProcess->pCachedValues) {
      if (arInfo.GetPermanentDirtyA())
        FUN_140e92380(pCurrentProcess->pCachedValues, arInfo);
      if (arInfo.GetPermanentDirtyB())
        FUN_140e923c0(pCurrentProcess->pCachedValues, arInfo);
    }
  }

protected:
  template <class T>
  void AlterActorValue(const ActorValueInfo &arInfo, T &functor,
                       Actor *apSource);
};
class SetBaseActorValueFunctor {
public:
  Actor *pActor;
  const ActorValueInfo *pInfo;
  float fValue;

  float operator()() const throw() {
    float fOldValue = 0.0f;
    pActor->AVStorage.GetBaseValueAt(*pInfo, fOldValue);
    pActor->AVStorage.SetBaseActorValue(*pInfo, fValue);
    return fValue - fOldValue;
  }
};

// src: PC_PDB_2019 0x140dfaca0
template <class T>
void Actor::AlterActorValue(const ActorValueInfo &arInfo, T &functor,
                            Actor *apSource) {
  if (!ActorUtils::CanAlterActorValue(*this, arInfo))
    return;
  float fOriginalValue = GetActorValue(arInfo);
  float fDelta = functor();
  SetPermanentActorValueDirty(arInfo);
  for (unsigned i = 0; i < arInfo.uiNumDependentActorValues; ++i) {
    ActorValueInfo *pDependent = arInfo.GetDependentActorValue(i);
    if (pDependent) {
      SetPermanentActorValueDirty(*pDependent);
      AVStorage.RemoveBaseActorValue(*pDependent);
    }
  }
  if (fDelta != 0.0f)
    HandleActorValueModified(arInfo, fOriginalValue, fDelta, apSource);
}
template void Actor::AlterActorValue<SetBaseActorValueFunctor>(
    const ActorValueInfo &, SetBaseActorValueFunctor &, Actor *);
}   // namespace f4m_140dfaca0
