#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include <intrin.h>
class ExtraDataList;
class BGSKeyword;
class TESObjectCELL;
class TESNPC : public TESForm {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class WeaponInstanceData : public TBO_InstanceData {
public:
    char tuning[0x110 - sizeof(TBO_InstanceData)];
    unsigned flags;
};
class TESObjectWEAP : public TESBoundObject {
public:
    char settings[0x2a8 - sizeof(TESBoundObject)];
    unsigned flags;
};
inline bool TestFlag(unsigned flags, unsigned bit) {
    return ((unsigned char)(flags >> bit) & 1) != 0;
}
inline bool CanPickUpAmmo(unsigned char flags) {
    return ((unsigned char)~(flags >> 1) & 1) != 0;
}
class TESAmmo : public TESBoundObject {
public:
    char settings[0x16c - sizeof(TESBoundObject)];
    unsigned char flags;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *, TBO_InstanceData *);
    ~BGSObjectInstance() {
        TBO_InstanceData *old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};
// The reference and actor share the primary table. Only the two dispatch slots used here are named.
struct ReferenceMethods {
    void *beforeProjectile[182];
    void *(*IsProjectile)(TESObjectREFR *);
    void *beforeSound[15];
    void (*PlayPickUpSound)(Actor *, TESBoundObject *, bool, bool);
};
static inline const ReferenceMethods *Methods(const TESObjectREFR *ref) {
    return *reinterpret_cast<const ReferenceMethods *const *>(ref);
}
struct KeywordMethods {
    void *destructor;
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, const void *);
};
static inline bool HasKeyword(const IKeywordFormBase *base, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordMethods *const *>(base))->HasKeyword(base, keyword, 0);
}
class PlayerCharacter : public Actor {
public:
    virtual void PickUpObject(TESObjectREFR *, int, bool);
};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> ObjectHandle;
    explicit NiPointer(const ObjectHandle &handle);
    NiPointer &operator=(const NiPointer &other) { return *this = other.ptr; }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T, class H>
static __forceinline bool ResolveHandle(const H &handle, NiPointer<T> &out, unsigned *mutableBits) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableBits)
                *mutableBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, 0);
}
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, &handle.iBits);
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, 0);
}

template <> inline NiPointer<Actor>::NiPointer(const ActorHandle &handle) : ptr(0) {
    FUN_140023870(handle, *this);
}
template <> inline NiPointer<TESObjectREFR>::NiPointer(const Handle &handle) : ptr(0) {
    FUN_14000ac90(handle, *this);
}
typedef NiPointer<TESObjectREFR> RefPointer;
class ProcessLists;
// Each getter writes the handle to a caller-owned buffer in the second parameter.
extern Handle *FUN_140d7f750(Actor *self, Handle *out);
// The seller lookup takes its reference after the handle buffer.
extern ActorHandle *FUN_140f0d2d0(ProcessLists *self, ActorHandle *out, TESObjectREFR *ref);
// The inventory update uses the handle buffer returned by the reference getter.
extern Handle *FUN_140411410(TESObjectREFR *self, Handle *out);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
enum AQUIRE_TYPE { kSteal = 1, kPickup = 4 };
enum OBJECT_ACTION : int;
enum DIALOGUE_TYPE : int;
enum DIALOGUE_SUBTYPE : int;
enum EXTRA_FLAGS_ENUM : int;
namespace ItemSteal {
struct Event {
    int count;
};
} // namespace ItemSteal
class BGSLocation;
class BGSAddToPlayerInventoryEvent {
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR *, BGSLocation *, TESObjectREFR *, TESForm *, AQUIRE_TYPE, unsigned);
    unsigned ownerHandle, containerHandle;
    BGSLocation *location;
    TESForm *object;
    AQUIRE_TYPE acquireType;
    unsigned value;
};
class BGSEquipIndex {
public:
    unsigned index;
};
class TaskQueueInterface;
extern void FUN_140d593a0(TaskQueueInterface *, TESObjectREFR *, bool);
extern TaskQueueInterface *DAT_145ac64f0;
extern BGSEquipIndex DAT_1458e2998;
extern __declspec(thread) unsigned DAT_146a8c8d4;
extern class BGSDynamicPersistenceManager *DAT_1458d0888;
extern ProcessLists *DAT_1458cee98;
extern unsigned DAT_14374ab80;
extern BGSKeyword *DAT_1459d7430;
extern PlayerCharacter *DAT_145aa4388;
extern NiPointer<Actor> DAT_145ac7bf8;
struct ScopedPickup {
    ScopedPickup() { ++DAT_146a8c8d4; }
    ~ScopedPickup() { --DAT_146a8c8d4; }
};
extern class TBO_InstanceData *FUN_14008a430(ExtraDataList const *self);
extern class TESForm *FUN_140152c90(unsigned int aiSearchID);
extern bool FUN_14018bf80(BGSDynamicPersistenceManager *self, class TESObjectREFR *apRef, class TESForm *apOwner);
extern void FUN_1401f3b50(class TESObjectREFR &arChild);
extern void FUN_140f069f0(ProcessLists *self, unsigned int aId, class TESObjectREFR *apTarget,
                          BSScrapArray<ActorHandle> &arOutArray);
extern void FUN_140d7f6f0(Actor *self, class TESObjectREFR *apRef);
extern class TESFile *FUN_140153690(TESForm const *self, int aiIndex);
extern class TESForm *FUN_14047ed20(TESObjectREFR const *self);
extern class TESForm *FUN_1403b3220(TESObjectCELL const *self);
extern bool FUN_14047f770(TESObjectREFR const *self, class Actor const *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern bool FUN_14008b100(ExtraDataList const *self);
extern bool FUN_1403f9170(TESObjectREFR const *self, OBJECT_ACTION type);
extern void FUN_140d828f0(Actor *self, class TESObjectREFR *apRef, class BGSObjectInstance *apObj, int ainumb,
                          int aiTotal, class TESForm *apowner, bool abAllowWarning);
extern void FUN_140086740(ExtraDataList *self, class TESForm *apOwner, bool abNoCrime);
extern void FUN_140e9f220(PlayerCharacter *self, class TESObject *pObject, class TESForm *apOwner,
                          class TESObjectREFR *apContainer, AQUIRE_TYPE aeType);
extern BSTEventSource<ItemSteal::Event> &FUN_140ec2ec0();
extern void FUN_140ee7cf0(BSTEventSource<ItemSteal::Event> *self, const ItemSteal::Event &arEvent);
extern void FUN_140094860(ExtraDataList *self);
extern int FUN_140169b10(class TESForm const *apForm, class TBO_InstanceData const *apData);
extern class BGSLocation *FUN_14040eff0(TESObjectREFR const *self);
extern class BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self, unsigned int auiIndex, void const *apEvent);
extern bool FUN_140098530(ExtraDataList const *self, EXTRA_FLAGS_ENUM aeFlag);
extern class TESNPC *FUN_140da4320(Actor const *self);
extern bool FUN_140e3a4d0(AIProcess *self, class Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                          class TESObjectREFR *apTarget, class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern bool FUN_1403f4da0(TESObjectREFR const *self);
extern void FUN_1403f9380(TESObjectREFR *self, class TESObjectREFR *apObject, int aiNumber);
extern bool FUN_140dfdf90(Actor *self, class BGSEquipIndex aEquipIndex);
extern void FUN_1412b9820(const Handle &ahInventoryRef, class TESBoundObject const *apUpdateObj);
// src: PC_PDB_2019 0x140ea6bb0
void PlayerCharacter::PickUpObject(TESObjectREFR *apObjREFR, int aiCount, bool abPlayPickUpSounds) {
    ScopedPickup scope;
    if (apObjREFR) {
        TESBoundObject *object = apObjREFR->data.pObjectReference;
        BGSObjectInstance objInstance(object, FUN_14008a430(apObjREFR->spExtraList.pPtr));
        switch (object->cFormType) {
            case 43: {
                WeaponInstanceData *data =
                    static_cast<WeaponInstanceData *>(FUN_14008a430(apObjREFR->spExtraList.pPtr));
                bool blocked =
                    data ? TestFlag(data->flags, 20) : TestFlag(static_cast<TESObjectWEAP *>(object)->flags, 20);
                if (blocked)
                    return;
                break;
            }
            case 44:
                if (!CanPickUpAmmo(static_cast<TESAmmo *>(object)->flags))
                    return;
                break;
        }
        if (TestFlag(apObjREFR->sInGameFormFlags, 3))
            FUN_14018bf80(DAT_1458d0888, apObjREFR, FUN_140152c90(0x28b));
        if (abPlayPickUpSounds)
            Methods(this)->PlayPickUpSound(this, object, true, false);
        FUN_1401f3b50(*apObjREFR);
        BSScrapArray<ActorHandle> targetingObjectA;
        FUN_140f069f0(DAT_1458cee98, apObjREFR->iFormID, this, targetingObjectA);
        for (unsigned i = 0, count = targetingObjectA.size; i < count; ++i) {
            NiPointer<Actor> spactor;
            FUN_140023740(static_cast<ActorHandle *>(targetingObjectA.data)[i], spactor);
            if (spactor.ptr) {
                Handle packageTarget;
                bool target = RefPointer(*FUN_140d7f750(spactor.ptr, &packageTarget)).ptr == apObjREFR;
                if (target) {
                    FUN_140d7f6f0(spactor.ptr, this);
                } else {
                    FUN_140d7f6f0(spactor.ptr, 0);
                }
            }
        }
        TESFile *file = FUN_140153690(apObjREFR, -1);
        TESForm *owner = FUN_14047ed20(apObjREFR);
        if (!owner && apObjREFR->pParentCell)
            owner = FUN_1403b3220(apObjREFR->pParentCell);
        if (owner && !FUN_14047f770(apObjREFR, this, true, false) && !FUN_14008b100(apObjREFR->spExtraList.pPtr)) {
            {
                ActorHandle seller;
                DAT_145ac7bf8 = NiPointer<Actor>(*FUN_140f0d2d0(DAT_1458cee98, &seller, apObjREFR));
            }
            if ((apObjREFR->iFormFlags & 1) || file || FUN_1403f9170(apObjREFR, static_cast<OBJECT_ACTION>(2)))
                FUN_140d828f0(this, apObjREFR, &objInstance, aiCount, 0, owner, true);
            else if (DAT_145ac7bf8.ptr)
                FUN_140d828f0(this, DAT_145ac7bf8.ptr, &objInstance, aiCount, 0, owner, true);
            FUN_140086740(apObjREFR->spExtraList.pPtr, owner, false);
            FUN_140e9f220(this, object, owner, 0, kSteal);
            ItemSteal::Event event = {aiCount};
            FUN_140ee7cf0(&FUN_140ec2ec0(), event);
        } else {
            FUN_140094860(apObjREFR->spExtraList.pPtr);
            unsigned value = FUN_140169b10(object, 0);
            BGSAddToPlayerInventoryEvent event(0, FUN_14040eff0(this), 0, object, kPickup, value);
            FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab80, &event);
        }
        bool hasKeyword = HasKeyword(apObjREFR, DAT_1459d7430);
        bool flagged =
            hasKeyword && FUN_140098530(apObjREFR->spExtraList.pPtr, static_cast<EXTRA_FLAGS_ENUM>(0x20));
        if (hasKeyword && !flagged && FUN_14047ed20(apObjREFR) != FUN_140da4320(DAT_145aa4388)) {
            FUN_140e3a4d0(pCurrentProcess, DAT_145aa4388, static_cast<DIALOGUE_TYPE>(7),
                          static_cast<DIALOGUE_SUBTYPE>(0x7c), apObjREFR, 0, false, false, false, false);
            ExtraDataList *extra = apObjREFR->spExtraList.pPtr;
            FUN_140086740(extra, FUN_140da4320(DAT_145aa4388), false);
        }
        bool remove = false;
        if (!(apObjREFR->iFormFlags & 1) && !file && !FUN_1403f4da0(apObjREFR) &&
            !FUN_1403f9170(apObjREFR, static_cast<OBJECT_ACTION>(2)) &&
            !Methods(apObjREFR)->IsProjectile(apObjREFR)) {
            FUN_1403f9380(this, apObjREFR, aiCount);
            remove = true;
        } else {
            FUN_1403f9380(this, apObjREFR, aiCount);
        }
        if (apObjREFR->data.pObjectReference->cFormType == 44)
            FUN_140dfdf90(this, DAT_1458e2998);
        apObjREFR->SetDelete(true);
        FUN_140d593a0(DAT_145ac64f0, apObjREFR, remove);
        Handle inventory;
        FUN_1412b9820(*FUN_140411410(this, &inventory), object);
    }
}
