#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
extern void FUN_140d8a3b0(Actor *, bool abFlag, bool abWorkShopCommandMode);
extern void FUN_140e447d0(AIProcess *, bool);
extern bool FUN_140024370(const Actor *);
extern bool FUN_140e0f600(Actor *, INTERACTION_EXIT);
extern void FUN_140e0eaa0(Actor *, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern void FUN_140d72510(Actor *);

class ProcessLists {
  public:
    void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm);
};
extern ProcessLists *DAT_1458cee98;

struct PrisonGuardOwner {
    char dialogueState[0x14];
    RefHandle hRef;
};
extern PrisonGuardOwner *DAT_1458ceb30;

class PlayerCharacter : public Actor {
  public:
    char playerState[0xa28 - 0x490];
    // The previous faction is read after clearing the arrest even when the result is unused.
    TESFaction *volatile pCurrentPrisonFaction;
    unsigned iJailSentence;
    char prisonData[0xb1c - 0xa34];
    ActorHandle hActorDoingPlayerCommand;
    char commandState[0xcf8 - 0xb20];
    class Crime *pResistArrestCrime;
    char playerData[0xdfc - 0xd00];
    bool bInsideMemoryHUDMode : 1; // 0xdfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1; // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1; // 0xdfe
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1; // 0xdff
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1; // 0xe00
    bool bGoToJailQueued : 1;
    void ClearPrison();
    bool HasActorFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    // The inherited crime query dispatches through virtual slot 217.
    unsigned GetCrimeGoldValue(const TESFaction *faction) {
        struct ActorMethods {
            void *precedingMethods[217];
            unsigned (*GetCrimeGoldValue)(PlayerCharacter *, const TESFaction *);
        };
        return (*reinterpret_cast<ActorMethods **>(this))->GetCrimeGoldValue(this, faction);
    }

    virtual void GoToPrison(TESFaction *apFaction, bool abRemoveItems, bool abRealJail);
};
struct FACTION_CRIME_DATA {
    TESObjectREFR *pFactionJailMarker;
};

class TESFaction : public TESForm {
  public:
    char factionState[0x60 - sizeof(TESForm)];
    FACTION_CRIME_DATA CrimeData;
};

class DoorTeleportData {
  public:
    TESObjectCELL *pTransitionCell;
    RefHandle hLinkedDoor;
};
class BGSLocation;
class BGSStoryEventManager;
extern void FUN_140094a10(ExtraDataList *);
extern void FUN_140c6b910(MagicTarget *, bool);
extern BGSLocation *FUN_14040eff0(const TESObjectREFR *);
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *);
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned FUN_1407ed840(BGSStoryEventManager *, unsigned, const void *);
extern unsigned DAT_14374ab30, DAT_14372af08;
extern int DAT_14372af20;
extern PlayerCharacter *DAT_145aa4388;
class JailStoryEvent {
  public:
    RefHandle hGuard;
    TESFaction *faction;
    BGSLocation *location;
    unsigned bounty;
};
// The event constructor takes the resolved guard and bounty before the faction and location.
extern JailStoryEvent *FUN_1407e7ad0(JailStoryEvent *, TESObjectREFR *, unsigned, TESFaction *,
                                     BGSLocation *);
namespace Jailing {
struct Event {};
} // namespace Jailing
extern BSTEventSource<Jailing::Event> &FUN_140ec3000();
extern void FUN_140ee82f0(BSTEventSource<Jailing::Event> *, const Jailing::Event &);

struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(spSmartPointerOut->m_uiRefCount) >> 11) != index) {
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(spSmartPointerOut->m_uiRefCount) >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
}

// src: PC_PDB_2019 0x140eb4f80
void PlayerCharacter::GoToPrison(TESFaction *apFaction, bool abRemoveItems, bool abRealJail) {
    if (!apFaction)
        return;

    // Command state changes after the temporary handle reference is released.
    Actor *commanded;
    {
        NiPointer<Actor> actor;
        FUN_140023740(hActorDoingPlayerCommand, actor);
        commanded = actor;
    }
    if (commanded)
        FUN_140d8a3b0(commanded, false, false);

    bAttemptedYieldInCurrentCombat = false;
    pResistArrestCrime = 0;
    FUN_140e447d0(pCurrentProcess, false);
    (void)pCurrentPrisonFaction;
    bEscaping = false;
    if (FUN_140024370(this))
        FUN_140e0f600(this, INTERACTION_EXIT_2);
    FUN_140e0eaa0(this, true, true, true);
    DAT_1458cee98->StopCombatandAlarmonActor(DAT_145aa4388, false);

    pCurrentPrisonFaction = apFaction;
    const bool removeTrespassPackage = HasActorFlag(12);
    bShowQuestItemsInInventory = true;
    if (removeTrespassPackage)
        FUN_140094a10(spExtraList.pPtr);
    FUN_140c6b910(this, true);

    TESObjectREFR *prison = pCurrentPrisonFaction->CrimeData.pFactionJailMarker;
    BGSLocation *location = 0;
    if (prison)
        location = FUN_14040eff0(prison);
    JailStoryEvent jailevent;
    {
        NiPointer<TESObjectREFR> guard;
        RefHandle speaker = DAT_1458ceb30->hRef;
        FUN_14000ac90(speaker, guard);
        unsigned bounty = GetCrimeGoldValue(apFaction);
        TESObjectREFR *speakerRef = guard;
        FUN_1407e7ad0(&jailevent, speakerRef, bounty, pCurrentPrisonFaction, location);
    }
    FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab30, &jailevent);
    Jailing::Event event;
    FUN_140ee82f0(&FUN_140ec3000(), event);

    if (prison) {
        RefHandle destination = FUN_14047fc20(prison)->hLinkedDoor;
        NiPointer<TESObjectREFR> spinsideprison;
        FUN_14000ac90(destination, spinsideprison);
        TESObjectREFR *inside = spinsideprison;
        if (inside) {
            FUN_140d72510(this);
            const unsigned divisor = DAT_14372af08;
            const int days = static_cast<int>(GetCrimeGoldValue(apFaction) / divisor);
            const int sentence = days > DAT_14372af20 ? DAT_14372af20 : days < 1 ? 1 : days;
            iJailSentence = static_cast<unsigned>(sentence) < 1 ? 1 : sentence;
            bGoToJailQueued = true;
        }
    }

    bTransporting = false;
    if (!abRealJail)
        ClearPrison();
}
