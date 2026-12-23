#define NDEBUG
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "hkbContext.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTSingletonSDM.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
class NiAVObject;
class NiNode;
class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;
class AIProcess;
class BipedAnim;
template<class TPointerTarget, template<class> class TRefManager> class BSTSmartPointer;
template<class TPointerTarget> struct BSTSmartPointerIntrusiveRefCount;
extern BSFixedString DAT_145a59030;   // WeaponForeGripTargetRootC
extern BSFixedString DAT_145a59028;       // WeaponGripTargetRootC
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& kRotation) const;
    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};
namespace BSConnectPoint {
    class Parent
    {
    public:
        static void operator delete(void* pMemory)
        {
            MemoryManager::Instance().Deallocate(pMemory, false);
        }
        long refCount;   // 0x0
        unsigned int unk04;   // 0x4
        BSFixedString unknown008;   // 0x8
        BSFixedString unknown010;   // 0x10
        NiQuaternion m_rotation;   // 0x18
        NiPoint3 m_translation;   // 0x28
        float m_scale;   // 0x34
    };
}
template<> class BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(BSTSmartPointer&& arRHS)
    {
        BSConnectPoint::Parent* pOld = pPtr;
        BSConnectPoint::Parent* pNew = arRHS.pPtr;
        if (pOld != pNew) {
            pPtr = pNew;
            arRHS.pPtr = pOld;
        }
        return *this;
    }
    BSConnectPoint::Parent* pPtr;   // 0x0
};
namespace BSConnectPoint {
    class Parents
    {
    public:
        BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const BSFixedString& arParentName, const char* apChildName) const;
        uint64_t unk00[5];   // 0x0
        unsigned int uiParentCount;   // 0x28
    };
}
class NiExtraData;
class NiNode;
class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    uint64_t unk08;   // 0x8
    BSFixedString m_kName;   // 0x10
    void* m_spControllers;   // 0x18
    void* m_ppkExtra;   // 0x20
};
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
};
template<class T> class NiTObjectArrayStandIn
{
public:
    virtual ~NiTObjectArrayStandIn();
    T* m_pBase;   // 0x8
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;   // 0x16
};
class NiNode : public NiAVObject
{
public:
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    NiTransform m_kPreviousWorld;   // 0xc0
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    NiTObjectArrayStandIn<NiAVObject*> m_kChildren;   // 0x120
};
class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTestScenegraph, bool abNoFade);
};
extern BSFixedString ConnectPointParentsExtraNameC;   // 0x146542bc0
class BGSEquipIndex
{
public:
    unsigned int uiIndex;   // 0x0
};
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount8;   // 0x8
    unsigned int unk0c;   // 0xc
};
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* pForm, TBO_InstanceData* pInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->refCount8) == 0)
            delete pData;
    }
    TESForm* pForm;   // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};
template<class TBoundObject> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* pForm = 0, TBO_InstanceData* pInstanceData = 0) : BGSObjectInstance(pForm, pInstanceData) {}
};
class Actor
{
public:
    virtual ~Actor();
    virtual void* unknownVirtual008(void*);
    virtual void* unknown010(void*);
    virtual void* unknown018(void*);
    virtual void* unknown020(void*);
    virtual void* unknown028(void*);
    virtual void* unknown030(void*);
    virtual void* unknown038(void*);
    virtual void* unknown040(void*);
    virtual void* unknown048(void*);
    virtual void* unknown050(void*);
    virtual void* unknown058(void*);
    virtual void* unknown060(void*);
    virtual void* unknown068(void*);
    virtual void* unknown070(void*);
    virtual void* unknown078(void*);
    virtual void* unknown080(void*);
    virtual void* unknown088(void*);
    virtual void* unknown090(void*);
    virtual void* unknown098(void*);
    virtual void* unknown0a0(void*);
    virtual void* unknown0a8(void*);
    virtual void* unknown0b0(void*);
    virtual void* unknown0b8(void*);
    virtual void* unknown0c0(void*);
    virtual void* unknown0c8(void*);
    virtual void* unknown0d0(void*);
    virtual void* unknown0d8(void*);
    virtual void* unknown0e0(void*);
    virtual void* unknown0e8(void*);
    virtual void* unknown0f0(void*);
    virtual void* unknown0f8(void*);
    virtual void* unknown100(void*);
    virtual void* unknown108(void*);
    virtual void* unknown110(void*);
    virtual void* unknown118(void*);
    virtual void* unknown120(void*);
    virtual void* unknown128(void*);
    virtual void* unknown130(void*);
    virtual void* unknown138(void*);
    virtual void* unknown140(void*);
    virtual void* unknown148(void*);
    virtual void* unknown150(void*);
    virtual void* unknown158(void*);
    virtual void* unknown160(void*);
    virtual void* unknown168(void*);
    virtual void* unknown170(void*);
    virtual void* unknown178(void*);
    virtual void* unknown180(void*);
    virtual void* unknown188(void*);
    virtual void* unknown190(void*);
    virtual void* unknown198(void*);
    virtual void* unknown1a0(void*);
    virtual void* unknown1a8(void*);
    virtual void* unknown1b0(void*);
    virtual void* unknown1b8(void*);
    virtual void* unknown1c0(void*);
    virtual void* unknown1c8(void*);
    virtual void* unknown1d0(void*);
    virtual void* unknown1d8(void*);
    virtual void* unknown1e0(void*);
    virtual void* unknown1e8(void*);
    virtual void* unknown1f0(void*);
    virtual void* unknown1f8(void*);
    virtual void* unknown200(void*);
    virtual void* unknown208(void*);
    virtual void* unknown210(void*);
    virtual void* unknown218(void*);
    virtual void* unknown220(void*);
    virtual void* unknown228(void*);
    virtual void* unknown230(void*);
    virtual void* unknown238(void*);
    virtual void* unknown240(void*);
    virtual void* unknown248(void*);
    virtual void* unknown250(void*);
    virtual void* unknown258(void*);
    virtual void* unknown260(void*);
    virtual void* unknown268(void*);
    virtual void* unknown270(void*);
    virtual void* unknown278(void*);
    virtual void* unknown280(void*);
    virtual void* unknown288(void*);
    virtual void* unknown290(void*);
    virtual void* unknown298(void*);
    virtual void* unknown2a0(void*);
    virtual void* unknown2a8(void*);
    virtual void* unknown2b0(void*);
    virtual void* unknown2b8(void*);
    virtual void* unknown2c0(void*);
    virtual void* unknown2c8(void*);
    virtual void* unknown2d0(void*);
    virtual void* unknown2d8(void*);
    virtual void* unknown2e0(void*);
    virtual void* unknown2e8(void*);
    virtual void* unknown2f0(void*);
    virtual void* unknown2f8(void*);
    virtual void* unknown300(void*);
    virtual void* unknown308(void*);
    virtual void* unknown310(void*);
    virtual void* unknown318(void*);
    virtual void* unknown320(void*);
    virtual void* unknown328(void*);
    virtual void* unknown330(void*);
    virtual void* unknown338(void*);
    virtual void* unknown340(void*);
    virtual void* unknown348(void*);
    virtual void* unknown350(void*);
    virtual void* unknown358(void*);
    virtual void* unknown360(void*);
    virtual void* unknown368(void*);
    virtual void* unknown370(void*);
    virtual void* unknown378(void*);
    virtual void* unknown380(void*);
    virtual void* unknown388(void*);
    virtual void* unknown390(void*);
    virtual void* unknown398(void*);
    virtual void* unknown3a0(void*);
    virtual void* unknown3a8(void*);
    virtual void* unknown3b0(void*);
    virtual void* unknown3b8(void*);
    virtual void* unknown3c0(void*);
    virtual void* unknown3c8(void*);
    virtual void* unknown3d0(void*);
    virtual void* unknown3d8(void*);
    virtual void* unknown3e0(void*);
    virtual void* unknown3e8(void*);
    virtual void* unknown3f0(void*);
    virtual void* unknown3f8(void*);
    virtual void* unknown400(void*);
    virtual void* unknown408(void*);
    virtual void* unknown410(void*);
    virtual void* unknown418(void*);
    virtual void* unknown420(void*);
    virtual void* unknown428(void*);
    virtual void* unknown430(void*);
    virtual void* unknown438(void*);
    virtual void* unknown440(void*);
    virtual void* unknown448(void*);
    virtual void* unknown450(void*);
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool bHighDetail) const;
    virtual void* unknown468(void*);
    virtual void* unknown470(void*);
    virtual void* unknown478(void*);
    virtual void* unknown480(void*);
    virtual void* unknown488(void*);
    virtual void* unknown490(void*);
    virtual void* unknown498(void*);
    virtual void* unknown4a0(void*);
    virtual void* unknown4a8(void*);
    virtual void* unknown4b0(void*);
    virtual void* unknown4b8(void*);
    virtual void* unknown4c0(void*);
    virtual void* unknown4c8(void*);
    virtual void* unknown4d0(void*);
    virtual void* unknown4d8(void*);
    virtual void* unknown4e0(void*);
    virtual void* unknown4e8(void*);
    virtual void* unknown4f0(void*);
    virtual void* unknown4f8(void*);
    virtual void* unknown500(void*);
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool bHighDetail) const;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& instance = 0) const;
    unsigned char unknown008[0x12];
    unsigned char cFormType;   // 0x1a
    unsigned char unknown01b[0x2e5];
    // Q14: Read the process through its inline accessor.
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    AIProcess* pCurrentProcess;   // 0x300
};
class AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor& actor, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& spBiped, BGSEquipIndex equipIndex);
};
class BehaviorGraphData
{
public:
    unsigned char unknown000[0x380];
    Actor* unknown380;   // 0x380
};
class hkbBehaviorGraph
{
public:
    unsigned char unknown000[0x30];
    BehaviorGraphData* unknown030;   // 0x30
};
class hkbCharacter
{
public:
    unsigned char unknown000[0x80];
    hkbBehaviorGraph* unknown080;   // 0x80
};
namespace {
// Q14: same-unit helper (`anonymous namespace'::GetWeaponGripConnectParent) defined ahead of the caller, as in the original file
void GetWeaponGripConnectParent(NiAVObject* apWeaponBone, const BSFixedString& arRootName, const char* apTargetBoneNameC, NiAVObject*& arpGripObject, BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspConnectParent)
{
    NiAVObject* proot = BSUtilities::GetObjectByName(apWeaponBone, arRootName, true, true);
    NiNode* prootNode = proot ? proot->IsNode() : 0;
    arpGripObject = (prootNode && prootNode->m_kChildren.m_usESize) ? prootNode->m_kChildren.m_pBase[0] : 0;
    if (arpGripObject) {
        const BSConnectPoint::Parents* pparents = reinterpret_cast<const BSConnectPoint::Parents*>(arpGripObject->GetExtraData(ConnectPointParentsExtraNameC));
        if (pparents && pparents->uiParentCount) {
            arspConnectParent = pparents->FindMatch(BSFixedString(apTargetBoneNameC), 0);
        }
    }
}
void MirrorTransform(const hkQsTransformf& rIn, hkQsTransformf& rOut);
}
NiTransform& HK2NINS(NiTransform& rOut, const hkQsTransformf& rIn);
hkQsTransformf& NI2HKNS(hkQsTransformf& rOut, const NiTransform& rIn);
class BSAlignBoneModifier
{
public:
    enum CONTEXT
    {
        CONTEXT_1 = 1
    };
};
class BSIAlignBoneModifierSingleton
{
public:
    virtual ~BSIAlignBoneModifierSingleton();
    virtual void GetTargetInfoImpl(const hkbContext& rContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char* pcTargetBoneName, hkBool bMirrored, const hkQsTransformf& rWeapParentMSC, hkQsTransformf& rWeapMS, const hkQsTransformf& rWeapMirrorMSC, hkBool& rHasTarget, hkQsTransformf& rTargetMS) = 0;
};
#include <stddef.h>
static_assert(offsetof(BSConnectPoint::Parent, refCount) == 0, "BSConnectPoint::Parent refCount");
static_assert(offsetof(BSConnectPoint::Parent, unknown008) == 8, "BSConnectPoint::Parent unknown008");
static_assert(offsetof(BSConnectPoint::Parent, unknown010) == 16, "BSConnectPoint::Parent unknown010");
static_assert(offsetof(BSConnectPoint::Parent, m_rotation) == 24, "BSConnectPoint::Parent m_rotation");
static_assert(offsetof(BSConnectPoint::Parent, m_translation) == 40, "BSConnectPoint::Parent m_translation");
static_assert(offsetof(BSConnectPoint::Parent, m_scale) == 52, "BSConnectPoint::Parent m_scale");
static_assert(sizeof(BSConnectPoint::Parent) == 56, "BSConnectPoint::Parent size");
static_assert(offsetof(NiAVObject, m_pkParent) == 40, "NiAVObject m_pkParent");
static_assert(offsetof(NiAVObject, m_kLocal) == 48, "NiAVObject m_kLocal");
static_assert(offsetof(NiAVObject, m_kWorld) == 112, "NiAVObject m_kWorld");
static_assert(offsetof(NiTransform, m_Rotate) == 0, "NiTransform m_Rotate");
static_assert(offsetof(NiTransform, m_Translate) == 48, "NiTransform m_Translate");
static_assert(offsetof(NiTransform, m_fScale) == 60, "NiTransform m_fScale");
static_assert(sizeof(NiTransform) == 64, "NiTransform size");
static_assert(offsetof(Actor, cFormType) == 26, "Actor cFormType");
static_assert(offsetof(Actor, pCurrentProcess) == 768, "Actor pCurrentProcess");
static_assert(offsetof(BehaviorGraphData, unknown380) == 896, "BehaviorGraphData unknown380");
static_assert(offsetof(hkbBehaviorGraph, unknown030) == 48, "hkbBehaviorGraph unknown030");
static_assert(offsetof(hkbCharacter, unknown080) == 128, "hkbCharacter unknown080");
static_assert(sizeof(hkQsTransformf) == 48, "hkQsTransformf size");

// The three rotation rows are followed by a packed XYZ translation and scale.
inline __m128 LoadRotationRow(const NiMatrix3& m, unsigned int i) { return _mm_load_ps(m.m_pEntry[i].m_pt); }
inline void StoreRotationRow(NiMatrix3& m, unsigned int i, const __m128& v) { _mm_store_ps(m.m_pEntry[i].m_pt, v); }
inline __m128 LoadTranslationScale(const NiTransform& t) { return _mm_load_ps(&t.m_Translate.x); }
inline void StoreTranslationScale(NiTransform& t, const __m128& v) { _mm_store_ps(&t.m_Translate.x, v); }

// Q14: the engine's inline transform inverse (transpose, reciprocal scale, rotated negated translation)
static inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    using namespace DirectX;
    __m128 r0 = LoadRotationRow(arSource.m_Rotate, 0);
    __m128 r1 = LoadRotationRow(arSource.m_Rotate, 1);
    __m128 r2 = LoadRotationRow(arSource.m_Rotate, 2);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = LoadTranslationScale(arSource);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), r0), _mm_mul_ps(XMVectorSplatY(kNeg), r1)), _mm_mul_ps(XMVectorSplatZ(kNeg), r2));
    kT = _mm_mul_ps(kT, kInvScale);
    // Replace the fourth lane with the reciprocal scale.
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    StoreRotationRow(arDest.m_Rotate, 0, r0);
    StoreRotationRow(arDest.m_Rotate, 1, r1);
    StoreRotationRow(arDest.m_Rotate, 2, r2);
    StoreTranslationScale(arDest, kT);
}

class BSAlignBoneModifierInterface : public BSIAlignBoneModifierSingleton, public BSTSingletonSDM<BSAlignBoneModifierInterface, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSAlignBoneModifierInterface();
private:
    virtual void GetTargetInfoImpl(const hkbContext& arContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char* apTargetBoneNameC, hkBool abMirrored, const hkQsTransformf& arWeapParentMSC, hkQsTransformf& arWeapMS, const hkQsTransformf& arWeapMirrorMSC, hkBool& arHasTarget, hkQsTransformf& arTargetMS);
};
static __forceinline void SetMulEqAligned(hkQsTransformf& a, const hkQsTransformf& b)
{
    // Q14: Rotate the offset by the current orientation before accumulating the translation.
    const hkQuaternionf& quat = a.m_rotation;
    const hkVector4f& direction = b.m_translation;
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f rotated;
    rotated.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = direction.dot<3>(quat.getImag());
    rotated.addMul(quat.getImag(), imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    rotated.addMul(imagCrossDir, qreal);
    rotated.add(rotated);
    a.m_translation.add(rotated);
    a.m_rotation.mul(b.m_rotation);
    a.m_scale.mul(b.m_scale);
}
// src: PC_PDB_2019 0x1408333b0
void BSAlignBoneModifierInterface::GetTargetInfoImpl(const hkbContext& arContext, BSAlignBoneModifier::CONTEXT aModifierContext, const char* apTargetBoneNameC, hkBool abMirrored, const hkQsTransformf& arWeapParentMSC, hkQsTransformf& arWeapMS, const hkQsTransformf& arWeapMirrorMSC, hkBool& arHasTarget, hkQsTransformf& arTargetMS)
{
    arHasTarget = false;
    hkbBehaviorGraph* pBehavior = arContext.m_rootBehavior;
    if (!pBehavior)
        pBehavior = arContext.m_character->unknown080;
    if (!pBehavior)
        return;
    BehaviorGraphData* pData = pBehavior->unknown030;
    if (!pData)
        return;
    Actor* pActor = pData->unknown380;
    if (!pActor || pActor->cFormType != 0x41)
        return;
    // Q14: Switch on the context. Only the weapon-grip context supplies a connect point.
    switch (aModifierContext) {
    case BSAlignBoneModifier::CONTEXT_1:
        break;
    default:
        return;
    }
    if (!apTargetBoneNameC)
        return;
    NiNode* pWeaponBone = (pActor->Get3D(false) && pActor->GetCurrentProcess())
        ? pActor->GetCurrentProcess()->GetWeaponBone(*pActor, pActor->GetBiped(false), pActor->GetWeaponEquipIndex())
        : 0;
    if (!pWeaponBone)
        return;
    NiAVObject* pgripObject = 0;
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spconnectParentC;
    GetWeaponGripConnectParent(pWeaponBone, DAT_145a59030, apTargetBoneNameC, pgripObject, spconnectParentC);
    if (!spconnectParentC.pPtr)
        GetWeaponGripConnectParent(pWeaponBone, DAT_145a59028, apTargetBoneNameC, pgripObject, spconnectParentC);
    if (spconnectParentC.pPtr) {
        NiTransform weaponWSInv;
        NiTransform poseWeapMS;
        poseWeapMS.m_fScale = 1.0f;
        HK2NINS(poseWeapMS, arWeapMS);
        NiTransform connectLS;
        connectLS.m_fScale = 1.0f;
        spconnectParentC.pPtr->m_rotation.ToRotation(connectLS.m_Rotate);
        // Q14: The connect point is independent of the local transforms.
        const BSConnectPoint::Parent* __restrict parent = spconnectParentC.pPtr;
        connectLS.m_Translate = parent->m_translation;
        connectLS.m_fScale = parent->m_scale;
        weaponWSInv.m_fScale = 1.0f;
        Invert(pWeaponBone->m_kWorld, weaponWSInv);
        NiTransform gripObjectWeapSpace = weaponWSInv * pgripObject->m_kWorld;
        if (abMirrored) {
            NiTransform connectMirrorLS;
            connectMirrorLS.m_fScale = 1.0f;
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[0].m_pt));
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[1].m_pt));
            _mm_store_ps(connectMirrorLS.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(connectLS.m_Rotate.m_pEntry[2].m_pt));
            _mm_store_ps(&connectMirrorLS.m_Translate.x, _mm_load_ps(&connectLS.m_Translate.x));
            connectMirrorLS.m_Translate.x = -connectLS.m_Translate.x;
            NiTransform mirroredLocal = gripObjectWeapSpace * connectMirrorLS;
            NiTransform connectMS = poseWeapMS * mirroredLocal;
            hkVector4f connectPosMS;
            connectPosMS(0) = connectMS.m_Translate.x;
            connectPosMS(1) = connectMS.m_Translate.y;
            connectPosMS(2) = connectMS.m_Translate.z;
            connectPosMS(3) = 0.0f;
            hkQsTransformf mirroredOffset;
            mirroredOffset.setIdentity();
            mirroredOffset.m_translation.setSub(arWeapParentMSC.m_translation, connectPosMS);
            SetMulEqAligned(arWeapMS, mirroredOffset);
        }
        NiTransform connectWeapSpace = gripObjectWeapSpace * connectLS;
        NiTransform connectMS;
        connectMS.m_fScale = 1.0f;
        if (abMirrored) {
            hkQsTransformf hkconnectWeapSpace;
            NI2HKNS(hkconnectWeapSpace, connectWeapSpace);
            hkQsTransformf connectWeapSpaceMirror;
            MirrorTransform(hkconnectWeapSpace, connectWeapSpaceMirror);
            // Q14: Compute the projection and cross product before accumulating the rotated translation.
            const hkQuaternionf& quat = arWeapMirrorMSC.m_rotation;
            const hkVector4f& direction = connectWeapSpaceMirror.m_translation;
            hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
            hkSimdFloat32 factor = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 projection = direction.dot<3>(quat.getImag());
            hkVector4f perpendicular;
            perpendicular.setCross(quat.getImag(), direction);
            hkVector4f rotated;
            rotated.setMul(direction, factor);
            rotated.addMul(quat.getImag(), projection);
            rotated.addMul(perpendicular, qreal);
            rotated.setAdd(rotated, rotated);
            arTargetMS.m_translation.setAdd(arWeapMirrorMSC.m_translation, rotated);
            arTargetMS.m_rotation.setMul(arWeapMirrorMSC.m_rotation, connectWeapSpaceMirror.m_rotation);
            arTargetMS.m_scale.setMul(arWeapMirrorMSC.m_scale, connectWeapSpaceMirror.m_scale);
        } else {
            connectMS = poseWeapMS * connectWeapSpace;
            NI2HKNS(arTargetMS, connectMS);
        }
        arHasTarget = true;
    }
}
