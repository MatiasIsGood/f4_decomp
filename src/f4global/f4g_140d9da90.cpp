#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "ActorValue.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "BSTArray.h"

namespace BGSBodyPartDefs {
enum CAUSE_OF_DEATH : int;
}
using BGSBodyPartDefs::CAUSE_OF_DEATH;
class TESRace;
class TESForm;
class TBO_InstanceData;
class SpellItem;
class TESBoundObject;
class Explosion;
class NiAVObject;
class ActorValueInfo;
class BGSBodyPartData;
class BGSObjectInstance;
class HitData;

class BGSBodyPart {
  public:
    unsigned char partData[0x114];
    unsigned char flags;
    unsigned char type;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class HitData {
  public:
    char hitDetails[0x40];
    ActorHandle hAggressor;
    unsigned pad44;
    ObjectRefHandle hSourceRef;
    char attackDetails[0xc4 - 0x4c];
    unsigned flags;
    unsigned equipIndex;
    unsigned padCC;
    int limb;
    bool IsExplosionHit() const { return ((flags >> 5) & 1) != 0; }
    ActorHandle GetAggressor() const { return hAggressor; }
    ObjectRefHandle GetSourceRef() const { return hSourceRef; }
};

class TESRace {
  public:
    char raceData[0x1d8];
    unsigned flags;
};
struct ReferenceMethods {
    void *formMethods[126];
    bool (*IsEssentialOrProtected)(Actor *);
    void *referenceMethods[12];
    NiAVObject *(*Get3D)(Actor *, bool);
    void *modelMethods[5];
    TESRace *(*GetRace)(Actor *);
    void *raceMethods[34];
    Explosion *(*AsExplosion)(TESObjectREFR *);
};

static inline const ReferenceMethods *Methods(const TESObjectREFR *ref) {
    return *reinterpret_cast<const ReferenceMethods *const *>(ref);
}
static inline bool IsFlag18(const Actor *actor) { return ((actor->uiFlags >> 18) & 1) != 0; }

struct HandleEntry {
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        BSHandleRefObject *reference = entry.spPointer;
        spSmartPointerOut = static_cast<Actor *>(reference);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    unsigned value = aHandle.iBits;
    if (value) {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        BSHandleRefObject *reference = entry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR *>(reference);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != 0;
}

class TBO_InstanceData : public BSIntrusiveRefCounted {
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
  public:
    TESForm *object;
    TBO_InstanceData *instanceData;
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = instanceData;
        if (pData && !pData->DecRef())
            delete pData;
    }
};
struct WeaponInstance {
    TESBoundObject *object;
    TBO_InstanceData *instanceData;
    ~WeaponInstance() {
        TBO_InstanceData *pData = instanceData;
        if (pData && !pData->DecRef())
            delete pData;
    }
};

class BSTObjectArenaScrapAllocBase {
    void *scrapHeap;

  public:
    BSTObjectArenaScrapAllocBase();
};
class ChunkQueue_140de4380 : private BSTObjectArenaScrapAllocBase {
  public:
    struct Page {
        int entries[32];
        Page *next;
    };
    Page *head;
    Page **next;
    Page *tail;
    Page *freePages;
    int *endPos;
    int *beginPos;
    unsigned size;
    ChunkQueue_140de4380() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~ChunkQueue_140de4380();
    struct Iterator {
        int *value;
        Page *page;
        Iterator(int *apValue, Page *apPage) : value(apValue), page(apPage) {}
        void advance() {
            if (++value >= page->entries + 32) {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    Iterator end() const {
        int *current = endPos;
        if (tail && current >= tail->entries + 32 && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
    __forceinline bool Contains(int aeLimb) const {
        Iterator it = begin();
        Iterator last = end();
        for (; it.value != last.value; it.advance())
            if (*it.value == aeLimb)
                return true;
        return false;
    }
};

struct ExplodedLimb {
    int limb;
    char limbData[0x14];
};
struct ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        const ExplodedLimb *current;
        Iterator(const ExplodedLimb *value) : current(value) {}
        bool operator!=(const Iterator &rhs) const { return current != rhs.current; }
        Iterator &operator++() {
            ++current;
            return *this;
        }
        const ExplodedLimb &operator*() const { return *current; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<const ExplodedLimb *>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<const ExplodedLimb *>(data) + size; }
};

// GetActorHandle writes the handle through the second register and returns its address.
struct ActorAccess {
    ActorHandle *FUN_140d89690(ActorHandle &result);
};
class BGSDismembermentManager {
  public:
    // The manager receives the address returned by GetActorHandle.
    void FUN_1402adb60(const ActorHandle &ahActor, ChunkQueue_140de4380 &arQueuedBodyParts);
};

struct DismemberBodyPart {
    NiAVObject *&pactorRoot;
    Actor *pthis;
    const HitData &arData;
    bool &bsubsegdmg;
    const BGSObjectInstance &arDeathObject;
    CAUSE_OF_DEATH &aeCause;
    DismemberBodyPart(NiAVObject *&root, Actor *actor, const HitData &hit, bool &subsegmentDamage,
                      const BGSObjectInstance &deathObject, CAUSE_OF_DEATH &cause)
        : pactorRoot(root), pthis(actor), arData(hit), bsubsegdmg(subsegmentDamage),
          arDeathObject(deathObject), aeCause(cause) {}
    void FUN_140dc9b40(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode, bool abTorso,
                       bool abBloodyMess) const;
};
struct ExplodeLimbs {
    ChunkQueue_140de4380 &queuedBodyParts;
    bool &bsubsegdmg;
    bool &bexplode;
    bool &bdismember;
    bool &bexplodetorso;
    Actor *pthis;
    const HitData &arData;
    const BGSObjectInstance &arDeathObject;
    bool &bbloodymess;
    DismemberBodyPart &dismemberBodyPart;
    ExplodeLimbs(ChunkQueue_140de4380 &queue, bool &subsegmentDamage, bool &explode, bool &dismember,
                 bool &explodeTorso, Actor *actor, const HitData &hit, const BGSObjectInstance &deathObject,
                 bool &bloodyMess, DismemberBodyPart &applyPart)
        : queuedBodyParts(queue), bsubsegdmg(subsegmentDamage), bexplode(explode), bdismember(dismember),
          bexplodetorso(explodeTorso), pthis(actor), arData(hit), arDeathObject(deathObject),
          bbloodymess(bloodyMess), dismemberBodyPart(applyPart) {}
};

extern Actor *DAT_1459d6fd0;
extern BGSBodyPartData *DAT_1459da308;
extern BGSBodyPartData *DAT_1459da300;
extern bool DAT_1437928c8;
extern BGSDismembermentManager *DAT_1458d4bd0;
static inline BGSDismembermentManager &GetDismembermentManager() { return *DAT_1458d4bd0; }

extern BGSBodyPartData *FUN_140602970(const TESRace *self);
extern ActorValue &FUN_14006b1f0();
static inline const ActorValueInfo &GetBloodyMessValue() {
    ActorValue &rActorValue = FUN_14006b1f0();
    return *rActorValue.pBLOODY_MESS;
}
// Both limb queries take the same 32-bit ID from the hit record.
extern bool FUN_140409a60(TESObjectREFR *self, int aeLimb);
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *self, int aType);
extern void FUN_140dc9790(Actor *apActor, const BGSBodyPart *apBodyPart, const HitData &arData,
                          const BGSObjectInstance &arDismemberObject, bool abBloodyMess, bool &arbDismember,
                          bool &arbExplode);
// The entry point ID occupies the first 32-bit argument.
extern bool FUN_140560d00(int aeEntryPoint, Actor *apActor, ...);
extern void FUN_140e13ba0(Actor *self, SpellItem *apSpell, Actor *apCaster, TESBoundObject *apSource);
// The returned array holds 24-byte records and a count after the heap allocator.
extern const ExplodedLimbArray *FUN_140fafed0(Explosion *self, TESObjectREFR *apTarget);
// The traversal takes the address of the captured state as its second argument.
extern void FUN_140dd9b00(BGSBodyPartData *self, const ExplodeLimbs &arFunctor);
// The member call passes the result buffer before the four-byte equip index.
struct WeaponSource {
    WeaponInstance FUN_140dffd00(unsigned aEquipIndex) const;
};

// The actor arrives first. The shared Actor declaration omits this member.
// src: PC_PDB_2019 0x140d9da90
void DismemberLimbs(Actor *self, const HitData &arData, const BGSObjectInstance &arDeathObject,
                    CAUSE_OF_DEATH aeCause, bool abForceBloodyMess, bool abForceDismember,
                    bool abForceExplode) {
    if (self == DAT_1459d6fd0 && !self->nLifeState)
        return;
    NiAVObject *pactorRoot = Methods(self)->Get3D(self, false);
    BGSBodyPartData *pbodyPartData = 0;
    if (DAT_1459da308 && self == DAT_1459d6fd0)
        pbodyPartData = DAT_1459da308;
    TESRace *prace = Methods(self)->GetRace(self);
    if (!pbodyPartData) {
        if (prace)
            pbodyPartData = FUN_140602970(prace);
        if (!pbodyPartData)
            pbodyPartData = DAT_1459da300;
    }
    bool bsubsegdmg = ((self->pRace->flags >> 12) & 1) != 0;
    DismemberBodyPart dismemberBodyPart(pactorRoot, self, arData, bsubsegdmg, arDeathObject, aeCause);
    if (!pactorRoot || !pbodyPartData || DAT_1437928c8 || IsFlag18(self) ||
        Methods(self)->IsEssentialOrProtected(self))
        return;

    NiPointer<Actor> spaggressor;
    FUN_140023870(arData.GetAggressor(), spaggressor);
    NiPointer<TESObjectREFR> spsourceRef;
    FUN_14000ac90(arData.GetSourceRef(), spsourceRef);
    Explosion *pexplosion = spsourceRef ? Methods(spsourceRef)->AsExplosion(spsourceRef) : 0;
    bool bbloodymess =
        abForceBloodyMess || (spaggressor && spaggressor->GetActorValue(GetBloodyMessValue()) > 0.0f);
    bool bexplosionhit = arData.IsExplosionHit();
    ChunkQueue_140de4380 queuedBodyParts;
    ActorHandle handle;
    GetDismembermentManager().FUN_1402adb60(*reinterpret_cast<ActorAccess *>(self)->FUN_140d89690(handle),
                                            queuedBodyParts);
    bool bapplied = FUN_140409a60(self, arData.limb);
    bool bexplode;
    bool bdismember;
    if (bexplosionhit && bbloodymess && !bapplied && arData.limb == 0) {
        bool bqueued = queuedBodyParts.Contains(0);
        BGSBodyPart *ptorso = FUN_14055f600(pbodyPartData, 0);
        bool bexplodetorso = abForceExplode;
        bool dismember = false;
        if (!bqueued)
            FUN_140dc9790(self, ptorso, arData, arDeathObject, bbloodymess, dismember, bexplodetorso);
        const bool bdismembertorso = dismember;
        if (bexplodetorso) {
            FUN_140dd9b00(pbodyPartData,
                          ExplodeLimbs(queuedBodyParts, bsubsegdmg, bexplode, bdismember, bexplodetorso, self,
                                       arData, arDeathObject, bbloodymess, dismemberBodyPart));
            bool bvalid = !bsubsegdmg || (ptorso->flags & 0x10);
            if (!bqueued && bvalid)
                dismemberBodyPart.FUN_140dc9b40(ptorso, bdismembertorso, bexplodetorso, bexplodetorso,
                                                bbloodymess);
            if (spaggressor) {
                SpellItem *pspell = 0;
                BGSObjectInstance thisInstance(self, 0);
                WeaponInstance weapon = reinterpret_cast<WeaponSource *>(spaggressor.operator->())
                                            ->FUN_140dffd00(arData.equipIndex);
                FUN_140560d00(0x88, spaggressor.operator->(), &weapon, &thisInstance, &pspell);
                if (pspell)
                    FUN_140e13ba0(self, pspell, spaggressor, weapon.object);
            }
        }
    } else if (pexplosion) {
        const ExplodedLimbArray *plimbs = FUN_140fafed0(pexplosion, self);
        for (const ExplodedLimb &affected : *plimbs) {
            BGSBodyPart *ppart = FUN_14055f600(pbodyPartData, affected.limb);
            if (ppart) {
                bool bqueued = queuedBodyParts.Contains(ppart->type);
                bool bvalid = !bsubsegdmg || (ppart->flags & 0x10);
                if (ppart->type && !bqueued && bvalid) {
                    bexplode = abForceExplode;
                    bdismember = bexplosionhit;
                    FUN_140dc9790(self, ppart, arData, arDeathObject, bbloodymess, bdismember, bexplode);
                    dismemberBodyPart.FUN_140dc9b40(ppart, bdismember, bexplode, false, bbloodymess);
                }
            }
        }
    } else {
        BGSBodyPart *ppart = FUN_14055f600(pbodyPartData, arData.limb);
        if (ppart) {
            bool bqueued = queuedBodyParts.Contains(ppart->type);
            bool bvalid = !bsubsegdmg || (ppart->flags & 0x10);
            bexplode = abForceExplode;
            bdismember = abForceDismember;
            FUN_140dc9790(self, ppart, arData, arDeathObject, bbloodymess, bdismember, bexplode);
            if ((ppart->type || (bexplode && (ppart->flags & 0x40)) || (bdismember && bvalid)) && !bqueued)
                dismemberBodyPart.FUN_140dc9b40(ppart, bdismember, bexplode, false, bbloodymess);
        }
    }
}
