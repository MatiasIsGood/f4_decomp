#include "Actor.h"
#include "NiTransform.h"

class BGSKeyword;
class NiAVObject {};
class NiNode : public NiAVObject {};

template<class T> class NiPointer;
template<> class NiPointer<Actor> {
public:
    Actor* m_pObject;
    Actor* operator->() const { return m_pObject; }
    operator Actor*() const { return m_pObject; }
};

struct LOADED_REF_DATA {
    unsigned char loadedState[32];
    unsigned short usFlags;
    bool IsHavokLoaded() const { return (usFlags & 1) != 0; }
};

static inline bool IsHavokLoaded(const Actor& actor) {
    return actor.pLoadedData ? actor.pLoadedData->IsHavokLoaded() : false;
}
// The two model getters occupy consecutive slots in the primary virtual table.
struct ActorModelVirtuals {
    void* preceding[139];
    NiAVObject* (*Get3DForView)(const Actor*, bool);
    NiAVObject* (*Get3D)(const Actor*);
};
static inline const ActorModelVirtuals& modelVirtuals(Actor* actor)
{
    return **reinterpret_cast<const ActorModelVirtuals* const*>(actor);
}

class CFilter {
public:
    unsigned int uiFilter;
    unsigned int GetSystemGroup() const { return uiFilter >> 16; }
};
// The actor receives an output object as its second argument and returns that address.
extern CFilter* FUN_140d961b0(const Actor*, CFilter*);
enum COL_LAYER { COL_LAYER_PASSENGER = 0x21 };
class TaskQueueInterface {
public:
    void QueueHavokCollisionLayerGroupChange(NiAVObject* __restrict, COL_LAYER, unsigned int);
};
extern TaskQueueInterface* DAT_145ac64f0;
extern const NiTransform DAT_145c08db0;
namespace TESObjectREFRSync {
    bool Add(TESObjectREFR*, TESObjectREFR*, NiAVObject*, const NiTransform&, bool);
}

class SyncQueueObj {
public:
    enum SYNC_STATUS { SYNC_DONE, SYNC_WAITING, SYNC_FAILED };
    virtual ~SyncQueueObj();
    unsigned int uiRefCount;
};
class RefrInteraction : public SyncQueueObj {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;
    bool bSynced;
};
class PassengerInteraction : public RefrInteraction {
public:
    static BGSKeyword* DetermineSeatKeyword(const TESObjectREFR&, const TESObjectREFR&);
    static NiNode* GetAttachNode(NiAVObject*, const BGSKeyword*);
private:
    SYNC_STATUS SyncWithMount(const NiPointer<Actor>&, const NiPointer<Actor>&);
    const BGSKeyword* pSeatKeyword;
};

// src: PC_PDB_2019 0x1409c63e0
SyncQueueObj::SYNC_STATUS PassengerInteraction::SyncWithMount(const NiPointer<Actor>& arspActor,
                                                              const NiPointer<Actor>& arspMount)
{
    SYNC_STATUS eStatus = SYNC_FAILED;
    if (arspActor && arspMount) {
        NiAVObject* mountModel = modelVirtuals(arspMount).Get3D(arspMount);
        NiAVObject* actorModel = modelVirtuals(arspActor).Get3DForView(arspActor, false);
        if (mountModel && actorModel) {
            CFilter filter;
            unsigned int group = FUN_140d961b0(arspMount, &filter)->GetSystemGroup();
            if (group && IsHavokLoaded(*arspActor))
                DAT_145ac64f0->QueueHavokCollisionLayerGroupChange(actorModel, COL_LAYER_PASSENGER, group);

            if (!pSeatKeyword) {
                BGSKeyword* seat = DetermineSeatKeyword(*arspActor, *arspMount);
                if (seat)
                    pSeatKeyword = seat;
            }
            NiAVObject* node = GetAttachNode(mountModel, pSeatKeyword);
            if (!node)
                node = mountModel;
            if (TESObjectREFRSync::Add(arspActor, arspMount, node, DAT_145c08db0, false)) {
                bSynced = true;
                eStatus = SYNC_DONE;
            }
        } else {
            eStatus = SYNC_WAITING;
        }
    }
    return eStatus;
}
