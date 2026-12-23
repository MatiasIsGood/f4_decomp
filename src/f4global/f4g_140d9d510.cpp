#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
class TESForm;
class TBO_InstanceData;
class TESRace;
class ExtraDataList;
class BGSTextureSet;
class BGSBodyPartData;
namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}
class Actor;
class NiAVObject;
class NiNode;
class NiObject : public NiRefObject {
public:
    virtual void *GetRTTI();
    virtual void Reserved();
    virtual NiNode *AsNode();
};
class NiAVObject : public NiObject {
public:
    BSFixedString m_kName;
};
class NiNode : public NiAVObject {};
class BSShaderTextureSet : public NiObject {};
struct SceneMethods {
    void *methods[45];
    void (*setAppCulled)(NiAVObject *, bool);
};
template <class T> class NiPointer {
public:
    T *ptr;
    void operator=(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};
struct DismemberedLimb {
    struct Entries : BSTArrayHeapAllocator, BSTArrayBase {
    } ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
};
class ExtraDismemberedLimbs {
public:
    char header[0x18];
    unsigned short sLimbs, AppliedTo3D;
    bool bEaten;
    struct : BSTArrayHeapAllocator, BSTArrayBase {
    } DismemberedLimbs;
    bool GetExplodedTorso();
};
struct PART_DATA {
    char debris[0x4c];
    NiPoint3 kGoreTranslate, kGoreRotate;
    void *impactDataSets[3];
    ActorValueInfo *pActorValue;
    void *pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char chancesAndCounts[10];
    unsigned char cGeometrySegmentIndex;
};
class BGSBodyPart {
public:
    BSFixedString NodeName;
    char namesAndReactionData[0x78];
    PART_DATA Data;
    float GetCutRadius() const {
        if (Data.kGoreTranslate.z == 0)
            return 3.0f;
        return Data.kGoreTranslate.z;
    }
    float GetTessellation() const {
        if (Data.kGoreRotate.z > 0.0f)
            return Data.kGoreRotate.z;
        return 16.0f;
    }
};
extern unsigned DAT_1438cce04;
// The handle factory writes its result through a hidden first argument.
class ActorHandle : public BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> {
public:
    ActorHandle() {}
    explicit ActorHandle(unsigned bits) { iBits = bits; }
    ActorHandle(const ActorHandle &o) { iBits = o.iBits; }
};
struct ActorMethods {
    void *entries[140];
    NiAVObject *(*get3D)(const Actor *);
};
extern ActorHandle FUN_1400229c0(Actor *);
extern BGSBodyPartData *FUN_140d6fdc0(const Actor *);
// GetActorHandle receives the actor first and constructs its return value in the second argument.
extern ActorHandle &FUN_140d89690(Actor *, ActorHandle &);
static inline ActorHandle CreateHandle(Actor *actor) {
    if ((actor->m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(DAT_1438cce04);
    return FUN_1400229c0(actor);
}
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = spInstanceData;
        if (pData && !_InterlockedDecrement(reinterpret_cast<long *>(&pData->uiRefCount)))
            delete pData;
    }
};
class BSTObjectArenaScrapAllocBase {
    void *scrapHeap;

public:
    BSTObjectArenaScrapAllocBase();
};

// The queue destructor identifies this specialization of the 32-entry limb arena.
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

struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;
    ActorHandle hActor;
    NiPointer<NiNode> spModelRoot, spDismemberBone;
    NiPointer<BSShaderTextureSet> spDismemberTexSet, spMeatCollarTexSet;
    BGSObjectInstance DismemberObject;
    const ActorValueInfo *pDismemberLocation;
    float fCutOffset, fCutRadius, fTessellationFactor;
    int eLimb, eDismemberCause;
    unsigned uiSeg;
    bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode, bBloodyMess, bModelSwapDismemberment,
        bNoBodyStump, bFindFirstValidChildBone;
    DISMEMBERMENT_CREATION_DATA();
    ~DISMEMBERMENT_CREATION_DATA();
};
extern Actor *DAT_145aa4388;
class BGSDismembermentManager {
public:
    // The handle returned by the getter is passed directly by address.
    void FUN_1402adb60(const ActorHandle &, ChunkQueue_140de4380 &);
    void QueueDismemberment(const DISMEMBERMENT_CREATION_DATA &);
};
extern BGSDismembermentManager *DAT_1458d4bd0;
extern ExtraDismemberedLimbs *FUN_1400971c0(ExtraDataList *);
extern BGSBodyPart *FUN_14055f600(const BGSBodyPartData *, BGSBodyPartDefs::LIMB_ENUM);
extern NiAVObject *FUN_141c93980(NiAVObject *, const BSFixedString &, bool, bool);
extern bool FUN_140299250(Actor *, const BSFixedString &, NiTransform &);
extern void FUN_1402993d0(Actor *);
extern NiAVObject *FUN_140405e50(const TESObjectREFR *);
extern const BGSTextureSet *FUN_140603a60(const TESRace *, BGSBodyPartDefs::LIMB_ENUM);
extern const BGSTextureSet *FUN_140603ad0(const TESRace *, BGSBodyPartDefs::LIMB_ENUM);
// Each texture getter returns a const set passed unchanged to the factory.
extern BSShaderTextureSet *FUN_1404c36b0(const BGSTextureSet *);

// Actor has no declaration for this method in the shared layout. Its only input is the actor in the first register.
// src: PC_PDB_2019 0x140d9d510
void RestoreDismembermentData(Actor *actor) {
    ActorMethods *const *methods = reinterpret_cast<ActorMethods *const *>(actor);
    if (actor == DAT_145aa4388 || !(*methods)->get3D(actor))
        return;
    ExtraDismemberedLimbs *extra = FUN_1400971c0(actor->spExtraList.pPtr);
    BGSBodyPartData *parts = FUN_140d6fdc0(actor);
    if (!extra || !parts)
        return;
    bool explodedTorso = extra->GetExplodedTorso();
    for (unsigned i = 0; i < extra->DismemberedLimbs.size; ++i) {
        DismemberedLimb *limb = static_cast<DismemberedLimb **>(extra->DismemberedLimbs.data)[i];
        BGSBodyPartDefs::LIMB_ENUM type = static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb->cLimb);
        BGSBodyPart *part = FUN_14055f600(parts, type);
        NiAVObject *root = (*methods)->get3D(actor);
        NiAVObject *bone = FUN_141c93980(root, limb->DismemberRoot, true, true);
        if (!bone || !bone->AsNode() || (extra->AppliedTo3D & (1u << type)))
            continue;
        (*reinterpret_cast<SceneMethods **>(bone))->setAppCulled(bone, false);
        NiTransform referencePoseTransform;
        referencePoseTransform.m_fScale = 1.0f;
        FUN_140299250(actor, bone->m_kName, referencePoseTransform);
        FUN_1402993d0(actor);
        ChunkQueue_140de4380 queuedBodyParts;
        BGSDismembermentManager *manager = DAT_1458d4bd0;
        ActorHandle handle;
        manager->FUN_1402adb60(FUN_140d89690(actor, handle), queuedBodyParts);
        if (part && !queuedBodyParts.Contains(part->Data.cType)) {
            DISMEMBERMENT_CREATION_DATA data;
            data.spModelRoot = static_cast<NiNode *>(FUN_140405e50(actor));
            data.spDismemberBone = static_cast<NiNode *>(bone);

            data.fCutOffset = limb->fOffset;
            data.pDismemberLocation = part->Data.pActorValue;
            data.bNoBodyStump = explodedTorso;
            data.eLimb = type;
            for (int n = 0; n < 3; ++n) {
                const NiPoint4 &from = referencePoseTransform.m_Rotate.m_pEntry[n];
                NiPoint4 &to = data.ReferencePose.m_Rotate.m_pEntry[n];
                to.v.x = from.v.x;
                to.v.y = from.v.y;
                to.v.z = from.v.z;
                to.v.w = from.v.w;
            }
            data.ReferencePose.m_Translate = referencePoseTransform.m_Translate;
            data.ReferencePose.m_fScale = referencePoseTransform.m_fScale;
            data.bBodyBloodSpray = false;
            data.bSpawnEffects = false;
            data.bBloodyMess = false;
            data.bExplode = limb->bLimbExploded;
            data.bAlreadyDismembered = true;
            data.bModelSwapDismemberment = ((part->Data.cFlags & 0x10) != 0) || part->Data.cType == 0;
            {
                BGSObjectInstance object(0, 0);
                data.DismemberObject = object;
            }
            data.eDismemberCause = -1;
            data.hActor = CreateHandle(actor);
            data.fCutRadius = part->GetCutRadius();
            data.uiSeg = part->Data.cGeometrySegmentIndex;
            const BGSTextureSet *cap =
                FUN_140603a60(actor->pRace, static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->Data.cType));
            data.spDismemberTexSet = cap ? FUN_1404c36b0(cap) : 0;
            const BGSTextureSet *collar =
                FUN_140603ad0(actor->pRace, static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->Data.cType));
            data.spMeatCollarTexSet = collar ? FUN_1404c36b0(collar) : 0;
            data.fTessellationFactor = part->GetTessellation();
            if (data.fTessellationFactor > 32.0f)
                data.fTessellationFactor = 32.0f;
            else if (data.fTessellationFactor < 1.0f)
                data.fTessellationFactor = 1.0f;
            DAT_1458d4bd0->QueueDismemberment(data);
        }
    }
}
