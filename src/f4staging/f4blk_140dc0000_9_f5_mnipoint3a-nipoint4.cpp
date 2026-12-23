// src/f4staging/f4blk_140dc0000_9_f5_mnipoint3a-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include <xmmintrin.h>

// @f4 0x140dc9b40
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_140dc9b40 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiNode;
class NiExtraData;
class BSFadeNode;
class NiSwitchNode;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;
class ActorValueInfo;
class BGSTextureSet;
class BGSDismembermentManager;

class NiObjectNET : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    BSFixedString m_kName;
    NiTimeController *m_spControllers;
    NiExtraDataContainer *pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode *m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    float m_kWorldBound[4];
    NiTransform m_kPreviousWorld;
    NiRefObject *m_spCollisionObject;
    struct {
        unsigned __int64 sceneFlags : 14;
        unsigned __int64 modelRoot : 1;
    } m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    bool IsModelRoot() {
        bool root = m_uFlags.modelRoot != 0;
        return root && IsFadeNode();
    }
};

template<class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    T *m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    void SetAppCulled(bool culled) {
        struct NodeTable {
            void *objectMethods[45];
            void (*SetAppCulled)(NiNode *, bool);
        };
        (*reinterpret_cast<NodeTable **>(this))->SetAppCulled(this, culled);
    }
};

class BSShaderTextureSet : public NiRefObject {};
class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;
};
class NiIntegerExtraData : public NiExtraData {
public:
    int m_iValue;
};
class bhkNPCollisionObject : public NiRefObject {
public:
    NiAVObject *m_pkSceneObject;
    NiAVObject *GetSceneObject() const { return m_pkSceneObject; }
};
struct DamageImpactData {
    NiPoint3A kLocation, kNormal, kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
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
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern unsigned DAT_1438cce04;
// The handle result has a hidden destination followed by the actor.
extern ActorHandle *FUN_1400229c0(ActorHandle *result, Actor *apPtr);
// The by-value handle travels indirectly, and the limb index uses a 32-bit argument.
extern void FUN_1402af2a0(BGSDismembermentManager *self, const ActorHandle &ahActor, NiAVObject *apObject, int aeLimb);
static __forceinline void GetHandle(ActorHandle &handle, Actor *actor) {
    if (actor && !(actor->BSHandleRefObject::m_uiRefCount & 0x3ff))
        handle.iBits = DAT_1438cce04;
    else
        FUN_1400229c0(&handle, actor);
}
static inline NiAVObject *Get3D(Actor *actor) {
    struct ActorTable {
        void *formAndReferenceMethods[140];
        NiAVObject *(*Get3D)(Actor *);
    };
    return (*reinterpret_cast<ActorTable **>(actor))->Get3D(actor);
}

extern const BSFixedString DAT_1458d5010;
extern const BSFixedString DAT_1458e2a00;
extern BGSDismembermentManager *DAT_1458d4bd0;
extern const NiTransform DAT_145c08db0;

namespace DirectX {
    struct XMVECTORF32 { __m128 v; };
    extern const XMVECTORF32 g_XMIdentityR3, g_XMOne;
}
static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    // The inverse starts with unit scale before the packed translation replaces it.
    dest.m_fScale = 1.0f;
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    // Q14: Read the translation between the two shuffles of the last row pair.
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

static __forceinline NiPoint3A TransformPoint(const NiTransform &mat, __m128 position) {
    __m128 translation = _mm_load_ps(&mat.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translation, translation, 0xff);
    __m128 rotated = TransformDirection(position, _mm_load_ps(mat.m_Rotate.m_pEntry[0].m_pt),
                                       _mm_load_ps(mat.m_Rotate.m_pEntry[1].m_pt),
                                       _mm_load_ps(mat.m_Rotate.m_pEntry[2].m_pt));
    return NiPoint3A(_mm_add_ps(_mm_mul_ps(rotated, scale), translation));
}

static __forceinline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&dest.m_Translate.x, _mm_load_ps(&src.m_Translate.x));
}
struct ReferencePoseTransform : NiTransform {
    ReferencePoseTransform() {
        m_fScale = 1.0f;
        CopyTransform(*this, DAT_145c08db0);
    }
};

struct ActorHandleDefault : ActorHandle {
    ActorHandleDefault() { iBits = 0; }
    void operator=(const ActorHandle &handle) { iBits = handle.iBits; }
};
struct DISMEMBERMENT_CREATION_DATA {
    ReferencePoseTransform ReferencePose;
    ActorHandleDefault hActor;
    NiPointer<NiNode> spModelRoot, spDismemberBone;
    NiPointer<BSShaderTextureSet> spDismemberTexSet, spMeatCollarTexSet;
    BGSObjectInstance DismemberObject;
    const ActorValueInfo *pDismemberLocation;
    float fCutOffset, fCutRadius, fTessellationFactor;
    int eLimb, eDismemberCause;
    unsigned uiSeg;
    bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode;
    bool bBloodyMess, bModelSwapDismemberment, bNoBodyStump, bFindFirstValidChildBone;
    DISMEMBERMENT_CREATION_DATA() : hActor(), DismemberObject(0, 0),
        pDismemberLocation(0), fCutOffset(0), fCutRadius(3), fTessellationFactor(16),
        eLimb(-1), eDismemberCause(-1), uiSeg(0), bAlreadyDismembered(false),
        bBodyBloodSpray(true), bSpawnEffects(true), bExplode(false), bBloodyMess(false),
        bModelSwapDismemberment(false), bNoBodyStump(false), bFindFirstValidChildBone(false) {}
    ~DISMEMBERMENT_CREATION_DATA();
};
extern class NiAVObject * FUN_141c93980(class NiAVObject * apScene, class BSFixedString const & aName, bool bTestScenegraph, bool abDefer); // BSUtilities::GetObjectByName
extern class NiExtraData * FUN_141b97a10(NiObjectNET const *self, class BSFixedString const & kKey); // NiObjectNET::GetExtraData
// The node and both texture lookups take the limb enum as a 32-bit argument.
extern class NiNode * FUN_140e78500(AIProcess const *self, int aeIndex); // AIProcess::GetDamageNode
extern bool FUN_140299250(class Actor * apActor, class BSFixedString const & arBoneName, class NiTransform & arReferencePose); // BSDismember::GetReferencePoseForBone
extern void FUN_1402993d0(class Actor * apActor); // BSDismember::CalculateBoneOriginOffset
extern class BGSTextureSet const * FUN_140603a60(TESRace const *self, int aeLimb); // TESRace::GetMeatCapTextureSet
extern class BSShaderTextureSet * FUN_1404c36b0(BGSTextureSet *self); // BGSTextureSet::CreateShaderTextureSet
extern class BGSTextureSet const * FUN_140603ad0(TESRace const *self, int aeLimb); // TESRace::GetMeatCollarTextureSet
extern void FUN_1402adb30(BGSDismembermentManager *self, struct DISMEMBERMENT_CREATION_DATA const & arInput); // BGSDismembermentManager::QueueDismemberment

// The closure carries the root by reference and the actor by pointer.
struct lambda_7773402c7f93eb5397003fdf64fd34f3 {
    NiPointer<NiNode> *root;
    Actor *actor;
    const DamageImpactData *impact;
    const bool *useCurrentPose;
    const BGSObjectInstance *object;
    const int *cause;

    TESRace *GetRace() const { return actor->pRace; }
    void operator()(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode, bool abNoBodyStump, bool abBloodyMess) const;
};

// src: PC_PDB_2019 0x140dc9b40
void lambda_7773402c7f93eb5397003fdf64fd34f3::operator()(BGSBodyPart *apBodyPart, bool abDismember, bool abExplode,
                                                        bool abNoBodyStump, bool abBloodyMess) const {
    if (!abDismember && !abExplode)
        return;
    NiAVObject *stump = FUN_141c93980(*root, DAT_1458d5010, true, true);
    NiNode *parent = stump ? stump->IsNode() : 0;
    unsigned count = parent ? parent->m_kChildren.m_usSize : 0;
    bool alreadyCut = false;
    for (unsigned i = 0; i < count && !alreadyCut; ++i) {
        NiPointer<NiAVObject> child(parent->m_kChildren.m_usSize > i
            ? static_cast<NiAVObject *>(parent->m_kChildren.m_pBase[i]) : 0);
        if (child) {
            NiIntegerExtraData *limb = static_cast<NiIntegerExtraData *>(FUN_141b97a10(child, DAT_1458e2a00));
            if (limb && limb->m_iValue == apBodyPart->Data.cType)
                alreadyCut = true;
        }
    }
    if ((alreadyCut && !apBodyPart->Data.cType) || abNoBodyStump) {
        ActorHandle handle;
        GetHandle(handle, actor);
        BGSDismembermentManager *manager = DAT_1458d4bd0;
        FUN_1402af2a0(manager, handle, Get3D(actor), -1);
    }

    NiAVObject *hit = impact->spColObj ? impact->spColObj->GetSceneObject() : 0;
    NiPointer<NiNode> bone(hit ? hit->IsNode() : 0);
    if (abExplode || abBloodyMess || (apBodyPart->Data.cFlags & 0x10) || !bone) {
        NiNode *damageNode = FUN_140e78500(actor->pCurrentProcess, apBodyPart->Data.cType);
        if ((!bone || bone->IsModelRoot()) && damageNode)
            bone = damageNode;
        if (actor->pCurrentProcess->ucProcessLevel == 3 && (!bone || bone->IsModelRoot())) {
            NiAVObject *part = FUN_141c93980(*root, apBodyPart->NodeName, true, true);
            bone = part ? part->IsNode() : 0;
            if (alreadyCut)
                bone->SetAppCulled(false);
        }
        if (hit) {
            NiAVObject *ancestor = hit;
            while (ancestor && ancestor != bone && ancestor != *root)
                ancestor = ancestor->m_pkParent;
            if (bone == ancestor)
                bone = hit->IsNode();
        }
    }
    if (!bone || bone->IsModelRoot())
        return;

    float offset = 0;
    if (hit) {
        NiTransform invTrans;
        InvertTransform(hit->m_kWorld, invTrans);
        __m128 location;
        _mm_store_ps(location.m128_f32, _mm_load_ps(&impact->kLocation.x));
        __m128 local;
        _mm_store_ps(local.m128_f32, TransformPoint(invTrans, location));
        offset = local.m128_f32[0];
    }
    if (apBodyPart->Data.kGoreTranslate.y != 0) {
        float minOffset = apBodyPart->Data.kGoreTranslate.x;
        if (offset > apBodyPart->Data.kGoreTranslate.y)
            offset = apBodyPart->Data.kGoreTranslate.y;
        else if (offset < minOffset)
            offset = minOffset;
    }

    NiTransform referencePoseTransform;
    referencePoseTransform.m_fScale = 1.0f;
    CopyTransform(referencePoseTransform, DAT_145c08db0);
    if (!*useCurrentPose)
        FUN_140299250(actor, bone->m_kName, referencePoseTransform);
    FUN_1402993d0(actor);
    DISMEMBERMENT_CREATION_DATA data;
    data.spModelRoot = *root;
    data.spDismemberBone = bone;
    for (int row = 0; row < 3; ++row)
        data.ReferencePose.m_Rotate.m_pEntry[row] = referencePoseTransform.m_Rotate.m_pEntry[row];
    _mm_store_ps(&data.ReferencePose.m_Translate.x, _mm_load_ps(&referencePoseTransform.m_Translate.x));
    data.pDismemberLocation = apBodyPart->Data.pActorValue;
    data.fCutOffset = offset;
    data.eLimb = apBodyPart->Data.cType;
    data.bModelSwapDismemberment = (apBodyPart->Data.cFlags & 0x10) || !apBodyPart->Data.cType;
    data.DismemberObject = *object;
    data.eDismemberCause = *cause;
    data.bSpawnEffects = true;
    data.bNoBodyStump = abNoBodyStump;
    data.bBodyBloodSpray = !abNoBodyStump;
    data.bExplode = abExplode;
    data.bFindFirstValidChildBone = abBloodyMess;
    ActorHandle current;
    GetHandle(current, actor);
    data.hActor = current;
    float radius = 3.0f;
    if (apBodyPart->Data.kGoreTranslate.z != 0)
        radius = apBodyPart->Data.kGoreTranslate.z;
    data.fCutRadius = radius;
    data.uiSeg = apBodyPart->Data.cGeometrySegmentIndex;
    const BGSTextureSet *cap = FUN_140603a60(GetRace(), apBodyPart->Data.cType);
    data.spDismemberTexSet = cap ? FUN_1404c36b0(const_cast<BGSTextureSet *>(cap)) : 0;
    const BGSTextureSet *collar = FUN_140603ad0(GetRace(), apBodyPart->Data.cType);
    data.spMeatCollarTexSet = collar ? FUN_1404c36b0(const_cast<BGSTextureSet *>(collar)) : 0;
    float tessellation = apBodyPart->Data.kGoreRotate.z > 0 ? apBodyPart->Data.kGoreRotate.z : 16.0f;
    data.fTessellationFactor = tessellation;
    if (data.fTessellationFactor > 32.0f)
        data.fTessellationFactor = 32;
    else if (data.fTessellationFactor < 1)
        data.fTessellationFactor = 1;
    FUN_1402adb30(DAT_1458d4bd0, data);
}
}   // namespace f4m_140dc9b40
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
