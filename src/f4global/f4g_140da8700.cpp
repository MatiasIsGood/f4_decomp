// Source: disassembly of 0x140da8700 + shared headers (Actor.h and TESObjectREFR.h includes); layouts of TESObjectREFR and
// Actor copied from TESObjectREFR.h and Actor.h (flag-only, Q5 debt); AIProcess, ActorPackage, AITimer, BGSLocation,
// TESFullName, BGSLocalizedString, BSFixedStringCS, BGSKeywordForm, BGSEncounterZone and ENCOUNTER_ZONE_DATA from the
// PC_PDB_2019 class layouts (library pdb_class); callees by their map names.
#include "f4_common.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "Modifiers.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSUntypedPointerHandle_21_5.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BSStringPool {
    class Entry;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
class AIProcess;
struct ActorCPMEvent;
class ActorMagicCaster;
class ActorMover;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocation;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class BGSEncounterZone;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ActorPackageData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;
class BGSMusicType;
class OverrideData;
class QueuedPromoteLocationReferencesTask;
class BGSLocationRefType;
struct SpecialRefData;
struct UniqueNPCData;
template<class T0, class T1> struct BSTTuple;

// src: PC_PDB_2019 ActorPackage (0x30)
class ActorPackage {
public:
    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b
};

// src: PC_PDB_2019 AITimer (0x8)
class AITimer {
public:
    float fStartTime;   // 0x0
    float fTargetTime;   // 0x4
};

// src: PC_PDB_2019 AIProcess (fields up to the last one used)
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire *> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR *> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
};

// src: PC_PDB_2019 BSFixedStringCS (0x8)
class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 BGSLocalizedString (0x8)
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;   // 0x0
};

// src: PC_PDB_2019 TESFullName (0x10)
class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;   // 0x8
};

// src: PC_PDB_2019 BGSKeywordForm (0x20)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;   // 0x10
    unsigned int uiNumKeywords;   // 0x18
};

// src: PC_PDB_2019 NiPointer<T> (0x8)
template <class T>
class NiPointer {
public:
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 BGSLocation (fields up to the last one used)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    struct KEYWORD_DATA {   // src: PC_PDB_2019 BGSLocation::KEYWORD_DATA
        BGSKeyword* pKeyword;   // 0x0
        float fData;   // 0x8
    };
    BGSLocation* pParentLoc;   // 0x50
    TESFaction* pUnreportedCrimeFaction;   // 0x58
    BGSMusicType* pMusicType;   // 0x60
    BGSEncounterZone* pZone;   // 0x68
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hWorldLocMarker;   // 0x70
    float fWorldLocRadius;   // 0x74
    float fActorFadeMult;   // 0x78
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hHorseLocMarker;   // 0x7c
    BSTArray<SpecialRefData,BSTArrayHeapAllocator> SpecialRefsA;   // 0x80
    BSTArray<UniqueNPCData,BSTArrayHeapAllocator> UniqueNPCsA;   // 0x98
    OverrideData* pOverrideData;   // 0xb0
    BSTArray<unsigned int,BSTArrayHeapAllocator> NewUnloadedRefsA;   // 0xb8
    BSTArray<BSTTuple<BGSLocationRefType *,unsigned int>,BSTArrayHeapAllocator> NewSpecialRefsA;   // 0xd0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;   // 0xe8
    BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> PromotedRefsArray;   // 0xf0
    volatile int iLoadedCount;   // 0x108  src: PC_PDB_2019 BGSLocation::iLoadedCount volatile
    unsigned int uiFileOffset;   // 0x10c
    BSTArray<BGSLocation::KEYWORD_DATA,BSTArrayHeapAllocator> KeywordDataA;   // 0x110
    BSSpinLock LocLoadedLock;   // 0x128
    unsigned int uiLastChecked;   // 0x130
    bool bCleared;   // 0x134
};

// src: PC_PDB_2019 ENCOUNTER_ZONE_DATA (fields up to the last one used)
struct ENCOUNTER_ZONE_DATA {
    TESForm* pZoneOwner;   // 0x0
    BGSLocation* pLocation;   // 0x8
    char iOwnerRank;   // 0x10
    unsigned char cMinLevel;   // 0x11
    char cFlags;   // 0x12
};

// src: PC_PDB_2019 BGSEncounterZone (fields up to the last one used)
class BGSEncounterZone : public TESForm {
public:
    ENCOUNTER_ZONE_DATA Data;   // 0x20
};

// src: PC_PDB_2019 TESObjectCELL (map name)
class TESObjectCELL {
public:
    static bool CheckShouldReset(unsigned int auiLastSeen, unsigned int auiCurrent, bool abCleared);   // src: reasoned parameter names
};

// shared/tesforms/world/tesobjectrefr.h:367 (flag-only copy of TESObjectREFR.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool HasNonStartsEnabledAlias() const;   // src: PC_PDB_2019 (map)
    BGSEncounterZone* GetEncounterZone() const;   // src: PC_PDB_2019 (map)

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
};

// src: PC_PDB_2019 NiTFlags<unsigned int,Actor> (0x4)
template <class T, class Owner>
class NiTFlags {
public:
    T Flags;   // 0x0
};

// game/ai/actor.h:552 (flag-only copy of Actor.h, fields up to the last one used)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const;   // src: reasoned parameter names
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }   // src: reasoned (inlined level read, -1 without a process; disasm 0x140da8700)

    NiTFlags<unsigned int, Actor> m_uFlags;   // 0x2d0
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    ActorMover* pActorMover;   // 0x308
    BGSKeyword* pSpeakingAnimArchType;   // 0x310
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    TESPackage* pInitialPackage;   // 0x320
    CombatController* pCombatController;   // 0x328
    TESFaction* pVendorFaction;   // 0x330
    ActorValueStorage AVStorage;   // 0x338
    BGSDialogueBranch* pExclusiveBranch;   // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 0x378
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;   // 0x37c
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;   // 0x380
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;   // 0x384
    float fCheckMyDeadBodyTimer;   // 0x388
    float fVoiceTimer;   // 0x38c
    float fVoiceLengthTotal;   // 0x390
    float fUnderWaterTimer;   // 0x394
    int iThiefCrimeStamp;   // 0x398
    int iActionValue;   // 0x39c
    float fTimeronAction;   // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;   // 0x3a4
    unsigned int iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;   // 0x3ac
    BSTSmallArray<SpellItem *,1> AddedSpellsA;   // 0x3b0
    ActorMagicCaster* pMagicCastersA[4];   // 0x3c8
    MagicItem* pSelectedSpell[4];   // 0x3e8
    CastPowerItem* pCastPowerItems;   // 0x408
    TESForm* pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    Perks* pPerks;   // 0x420
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;   // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;   // 0x430
    BSReadWriteLock PerkArrayLock;   // 0x434
    unsigned int uiFlags;   // 0x43c
    unsigned int uiMoreFlags;   // 0x440
    Modifiers HealthModifiers;   // 0x444
    Modifiers ActionPointsModifiers;   // 0x450
    Modifiers StaminaModifiers;   // 0x45c
    Modifiers RadsModifiers;   // 0x468
    float fLastUpdate;   // 0x474
    unsigned int iLastSeenTime;   // 0x478
};

// src: PC_PDB_2019 0x140da8700
bool Actor::ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const {
    bool bResult = false;
    if (abIgnoreProcess || GetProcessLevel() > 1) {
        if (!((unsigned char)(sInGameFormFlags >> 7) & 1) && !HasNonStartsEnabledAlias() && !((unsigned char)(uiMoreFlags >> 12) & 1)) {   // Q14: byte-truncated shifts, as the disassembly reads them
            BGSEncounterZone* pZone = GetEncounterZone();
            if (!pZone || !(pZone->Data.cFlags & 1))
                bResult = TESObjectCELL::CheckShouldReset(auiCurrent, iLastSeenTime, pEditorLocation ? pEditorLocation->bCleared : false);
        }
    }
    return bResult;
}
