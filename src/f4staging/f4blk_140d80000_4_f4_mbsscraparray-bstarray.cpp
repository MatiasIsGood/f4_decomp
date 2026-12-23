// src/f4staging/f4blk_140d80000_4_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

// @f4 0x140d84a60
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d84a60 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class BGSObjectInstance;
class Crime;
class PlayerCharacter;
class ProcessLists;
class TESNPC;
class TESFaction;

// The caller passes a separate copy of each handle by address.
template <class T> class CrimeHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
public:
  CrimeHandle() {}
  CrimeHandle(const CrimeHandle &other) { this->iBits = other.iBits; }
};
typedef CrimeHandle<Actor> ActorHandle;
typedef CrimeHandle<TESObjectREFR> ObjectRefHandle;
// Each handle comes back in caller storage and then passes by address.
extern ActorHandle FUN_1400234e0(Actor *);
extern ObjectRefHandle FUN_14000aac0(TESObjectREFR *);

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The lookup reads a const handle and writes an owning pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
class ActorSmartPointer : public NiPointer<Actor> {
public:
  ActorSmartPointer(ActorHandle handle) { FUN_140023870(handle, *this); }
};
class RefSmartPointer : public NiPointer<TESObjectREFR> {
public:
  RefSmartPointer(ObjectRefHandle handle) { FUN_14000ac90(handle, *this); }
};

struct ActorHandleScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ~ActorHandleScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  const ActorHandle &operator[](unsigned i) const { return static_cast<const ActorHandle *>(data)[i]; }
};
struct ActorMethods {
  void *beforeIsDead[192];
  bool (*IsDead)(Actor *, bool);
  void *beforeIsInFaction[73];
  bool (*IsInFaction)(Actor *, TESFaction *);
};
static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<ActorMethods *const *>(actor);
}
static inline bool GetFormFlag(Actor *actor, unsigned bit) { return (actor->iFormFlags >> bit) & 1; }
static inline bool GetFlag(Actor *actor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, actor->m_uFlags, sizeof(flags));
  return (flags >> bit) & 1;
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xbe0 - sizeof(Actor)];
  unsigned pCrimeCounts[7];
  char playerFlags[0xdff - 0xbfc];
  bool bTarget3DDistant : 1;
  bool bPlayerInCombat : 1;
  bool bAttemptedYieldInCurrentCombat : 1;
  bool bCurrentAlchemyIsPoison : 1;
  bool bPositioning : 1;
  bool bCrimeReporting : 1;
};
struct PlayerCharacterPtr {
  operator PlayerCharacter *() const { return pPlayer; }
  PlayerCharacter *operator->() const { return pPlayer; }
  PlayerCharacter *pPlayer;
};
extern PlayerCharacterPtr DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
namespace PackageNS {
enum CRIME_TYPE { CRIME_TRESPASS = 2 };
}
class TESFaction : public TESForm {};
class TESActorBaseData {
public:
  void *vtable;
  unsigned iActorBaseFlags;
  bool GetFlag(unsigned bit) const { return (iActorBaseFlags >> bit) & 1; }
};
class TESNPC : public TESForm {
public:
  char boundObject[0x68 - 0x20];
  TESActorBaseData actorData;
  char npcData[0x2c8 - 0x78];
  TESFaction *pCrimeFaction;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
struct FormIterator : BSTArrayIteratorBase {
  TESForm **pos;
  FormIterator(TESForm **p = 0) : pos(p) {}
  FormIterator(const FormIterator &other) : pos(other.pos) {}
  TESForm *operator*() const { return *pos; }
  void operator++() { ++pos; }
  bool operator!=(const FormIterator &other) const { return pos != other.pos; }
};
class TESDataHandler {
public:
  char precedingForms[0x4a0];
  TESForm **forms;
  __forceinline FormIterator begin() { return FormIterator(!size ? 0 : forms); }
  __forceinline FormIterator end() { return FormIterator(!size ? 0 : forms + size); }
  unsigned capacity, reserved, size;
};
extern TESDataHandler *DAT_1458cf080;
extern void *FUN_1400030d0(size_t);
class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  ObjectRefHandle hCrimetarget;
  ActorHandle hCriminal;
  bool breported;
  TESBoundObject *pObjectStolen;
  unsigned iNumberstolen;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> pActorsknowofCrime;
  TESForm *pOwnership;
  int iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  AITimeStamp fCrimeTimeStamp;
  int iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  BSReadWriteLock Lock;
};
// The constructor receives storage first, then the crime type and two indirect handle copies.
extern Crime *FUN_140f4fff0(Crime *, PackageNS::CRIME_TYPE, ObjectRefHandle, ActorHandle,
                            BGSObjectInstance *, int, TESForm *);
// The method consumes an indirect copy of the actor handle.
extern void FUN_140f50410(Crime *, ActorHandle);
class ProcessLists {
public:
  // Both overloads fill a handle in caller storage after the receiver.
  ActorHandle FUN_140f08160(TESFaction *, bool, bool);
  ActorHandle FUN_140f08030(TESNPC *, bool);
};
class TrespassPackage {
public:
  char packageData[0xd8];
  int iCrimeNumber;
};
struct FindActorsToRespondToCrimeinHighListVisitor {
  FindActorsToRespondToCrimeinHighListVisitor(ActorHandleScrapArray &actors, Crime *crime)
      : pArray(&actors), spCriminal(crime->hCriminal), spVictim(crime->hCrimetarget) {}
  ActorHandleScrapArray *pArray;
  ActorSmartPointer spCriminal;
  RefSmartPointer spVictim;
};
class BGSTrespassEvent {
public:
  BGSTrespassEvent(TESObjectREFR *, TESObjectREFR *, BGSLocation *, bool);
  char eventData[0x18];
};
extern ProcessLists *DAT_1458cee98;
extern unsigned DAT_14374ab3c;
extern void FUN_140f0a2d0(ProcessLists *self, class Crime *apCrime);
extern class TrespassPackage *FUN_14008b730(ExtraDataList *self);
extern class Crime *FUN_140f0b080(ProcessLists *self, int aeType, unsigned int aiCrime);
extern bool FUN_14014a1e0(TESActorBaseData const *self, class TESFaction const *apFaction);
extern class Actor *FUN_1405b4000(class TESNPC *apNPC);
extern unsigned int FUN_140f51020(Crime const *self);
extern unsigned short FUN_140da4150(Actor *self, int aeType, class TESFaction *apCrimeFaction,
                                    unsigned int aiValue);
extern void FUN_1405a5eb0(TESFaction *self, class TESNPC *apNPC, int aiValue);
extern void FUN_140da3dd0(Actor *self, class Crime *apCrime);
extern void FUN_140e3b8d0(AIProcess *self, class Actor *apActor, class Crime *apCrime);
// The visitor carries the two resolved references and the response array.
extern void FUN_140dda220(ProcessLists *self, FindActorsToRespondToCrimeinHighListVisitor *aVisitor);
extern void FUN_140e47a70(AIProcess *self, class Crime *apCrime);
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern class BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self, unsigned int auiIndex,
                                  void const *apEvent);

static __forceinline Actor *FindWitness(TESFaction *faction) {
  Actor *found = 0;
  TESNPC *ownerNPC = 0;
  for (TESForm *form : *DAT_1458cf080) {
    if (!form)
      continue;
    TESNPC *npc = form->cFormType == 45 ? static_cast<TESNPC *>(form) : 0;
    if (!npc || !npc->actorData.GetFlag(5))
      continue;
    if (!ownerNPC && FUN_14014a1e0(&npc->actorData, faction))
      ownerNPC = npc;
    found = FUN_1405b4000(npc);
    if (found && Methods(found).IsInFaction(found, faction))
      break;
    found = 0;
  }
  return found;
}
// The shared Actor declaration lacks TrespassAlarm. Its receiver precedes the three explicit arguments.
// src: PC_PDB_2019 0x140d84a60
void TrespassAlarm(Actor *self, TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) {
  Actor *trespasser = self;
  if (GetFlag(self, 26)) {
    TrespassAlarm(DAT_145aa4388, apRef, apOwnership, aiCrime);
  } else {
    if (trespasser != DAT_1459d6fd0 || !DAT_145aa4388->bCrimeReporting)
      return;
    if (!trespasser->pCurrentProcess)
      return;
    Crime *crime;
    if (aiCrime == -1) {
      Crime *storage = static_cast<Crime *>(FUN_1400030d0(sizeof(Crime)));
      crime = storage ? FUN_140f4fff0(storage, PackageNS::CRIME_TRESPASS, FUN_14000aac0(apRef),
                                      FUN_1400234e0(trespasser), 0, 0, 0)
                      : 0;
      FUN_140f0a2d0(DAT_1458cee98, crime);
      TrespassPackage *package = FUN_14008b730(trespasser->spExtraList.pPtr);
      if (package)
        package->iCrimeNumber = crime->iCrimeNumber;
    } else {
      crime = FUN_140f0b080(DAT_1458cee98, PackageNS::CRIME_TRESPASS, aiCrime);
    }
    if (!crime)
      return;
    if (trespasser == DAT_145aa4388)
      ++DAT_145aa4388->pCrimeCounts[PackageNS::CRIME_TRESPASS];
    if (apOwnership) {
      Actor *witness = 0;

      if (apOwnership->cFormType == 14) {
        TESFaction *faction = static_cast<TESFaction *>(apOwnership);
        witness = ActorSmartPointer(DAT_1458cee98->FUN_140f08160(faction, false, true));
        if (!witness) {
          witness = FindWitness(faction);
        }
      } else {
        TESNPC *npc = static_cast<TESNPC *>(apOwnership);
        // A resolved owner goes straight to the report after releasing the temporary.
        if ((witness = ActorSmartPointer(DAT_1458cee98->FUN_140f08030(npc, false))))
          goto report;
        TESFaction *faction = npc->pCrimeFaction;
        if (faction) {
          int crimeType = crime->ecrime;
          unsigned value = FUN_140f51020(crime);
          int amount = FUN_140da4150(trespasser, crimeType, faction, value);
          crime->iCrimeGoldAdded = amount;
          crime->pCrimeFaction = faction;
          FUN_1405a5eb0(faction, npc, amount);
        }
      }
      if (witness) {
      report:
        FUN_140da3dd0(witness, crime);
        if (crime->pCrimeFaction)
          FUN_140e3b8d0(trespasser->pCurrentProcess, trespasser, crime);
      }
    }
    Actor *criminal;
    if (crime->pCrimeFaction && !((criminal = ActorSmartPointer(crime->hCriminal)) &&
                                  (GetFormFlag(criminal, 11) || GetFormFlag(criminal, 5) ||
                                   Methods(criminal).IsDead(criminal, true)))) {
      ActorHandleScrapArray actorarray;
      FindActorsToRespondToCrimeinHighListVisitor CrimeVisitor(actorarray, crime);
      FUN_140dda220(DAT_1458cee98, &CrimeVisitor);
      for (unsigned i = 0; i < actorarray.size; ++i) {
        NiPointer<Actor> spactor;
        FUN_140023870(actorarray[i], spactor);
        if (spactor) {
          FUN_140f50410(crime, actorarray[i]);
          FUN_140e47a70(spactor->pCurrentProcess, crime);
        }
      }
    }
    bool guardRespond = crime->bguardrespond;
    BGSLocation *location = FUN_14040eff0(trespasser);
    BGSTrespassEvent trespassActorEvent(apRef, trespasser, location, guardRespond);
    FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab3c, &trespassActorEvent);
    crime->bProcessed = true;
  }
}
}   // namespace f4m_140d84a60
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
