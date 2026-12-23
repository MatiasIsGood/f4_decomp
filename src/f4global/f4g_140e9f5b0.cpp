#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"

// Thread-local engine state: a work marker at .tls + 0x9c0 and the physics
// world lock flag at .tls + 0x1539.
extern __declspec(thread) int DAT_146a8c9c0;
extern __declspec(thread) unsigned char DAT_146a8d539;

extern unsigned char DAT_1436e408c[];        // scatter-table terminator sentinel
extern const NiMatrix3 DAT_143848810;
extern unsigned __int64 DAT_1458ceb28;      // PlayerCamera singleton
extern unsigned char DAT_145ac7c00[];       // pip-boy light gobo texture handle

#define VFN(n) virtual void vf##n();

class PlayerCharacter;
class BipedAnim;
class AIProcess;
class hknpBSWorld;
class bhkCharacterController;
class TESObjectLIGH;
class NiCamera;
class BSFadeNode;
class BGSKeyword;
class BSFlattenedBoneTree;
class PlayerCamera;

enum Limb
{
    LimbTorso = 0,
    LimbHead = 1,
    LimbRoot = 0x12,
    LimbCamera = 0x15
};

enum LODMultiplier
{
    ActorLODMultiplier = 3
};

enum MEM_CONTEXT
{
    MC_GAME_PLAYER = 102
};

enum : unsigned __int64
{
    FadeNodeFlagBit = 14,
    DisableFade = 0x8000,
    ForceUpdate = 0x100000000000,
    ThirdPersonFade = 0x2000000000
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    int previousContext;
};

// ---------------------------------------------------------------------------
// NiAVObject: only the layout this function touches (local transform, flags,
// user data, fade data).
// ---------------------------------------------------------------------------
class NiAVObject : public NiRefObject
{
public:
    VFN(2) VFN(3) VFN(4) VFN(5)
    virtual BSFadeNode* IsFadeNode();        // slot 6 (+0x30)
    VFN(7) VFN(8) VFN(9) VFN(10) VFN(11) VFN(12) VFN(13) VFN(14) VFN(15)
    VFN(16) VFN(17) VFN(18) VFN(19) VFN(20) VFN(21) VFN(22) VFN(23)
    VFN(24) VFN(25) VFN(26) VFN(27) VFN(28) VFN(29) VFN(30) VFN(31)
    VFN(32) VFN(33) VFN(34) VFN(35) VFN(36) VFN(37) VFN(38) VFN(39)
    VFN(40) VFN(41) VFN(42) VFN(43) VFN(44)
    virtual void SetAppCulled(bool abCulled);    // slot 45 (+0x168)

    int unk_10[6];                  // 0x10
    NiAVObject* m_pkParent;         // 0x28
    NiTransform m_kLocal;          // 0x30
    int unk_70[38];                 // 0x70
    bool HasFadeNodeFlag() const
    {
        return static_cast<unsigned char>(m_uFlags >> FadeNodeFlagBit) & 1;
    }

    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;    // 0x110
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSFadeNode : public NiAVObject
{
public:
    int unk_120[32];                // 0x120
    float fCurrentFade;            // 0x1a0
};

class NiNode : public NiAVObject {};

// Q14: Keep the flags and fade as separate references so the updates stay in order.
inline void ResetThirdPersonFade(unsigned __int64& flags, float& fade)
{
    flags |= DisableFade;
    fade = 1.0f;
    flags |= ThirdPersonFade;
}

inline void SetRotationColumn(NiPoint4& column, float x, float y, float z, float w)
{
    column.v.x = x;
    column.v.y = y;
    column.v.z = z;
    column.v.w = w;
}

inline void CopyRotationColumn(NiPoint4& column, const NiPoint4& source)
{
    const __m128 x = _mm_load_ss(&source.v.x);
    const __m128 y = _mm_load_ss(&source.v.y);
    const __m128 z = _mm_load_ss(&source.v.z);
    const __m128 w = _mm_load_ss(&source.v.w);
    _mm_store_ss(&column.v.x, x);
    _mm_store_ss(&column.v.y, y);
    _mm_store_ss(&column.v.z, z);
    _mm_store_ss(&column.v.w, w);
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if ( m_pObject )
            m_pObject->IncRefCount();
    }
    ~NiPointer() { if ( m_pObject ) m_pObject->DecRefCount(); }
    T* m_pObject;
};

// ---------------------------------------------------------------------------
// Animation graph manager and its smart pointer.
// ---------------------------------------------------------------------------
class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();     // slot 0

    BSTArrayHeapAllocator boundChannelAllocator;
    BSTArrayBase boundChannels;
    BSTArrayHeapAllocator bumpedChannelAllocator;
    BSTArrayBase bumpedChannels;
    void* graphStorage[2];
    BSTArrayBase graphs;
    unsigned char unmodeledGraphState[0x84];
    unsigned int uiActiveGraph;
};

class AnimGraphPtr
{
public:
    AnimGraphPtr() : pPtr(0) {}
    ~AnimGraphPtr()
    {
        BSAnimationGraphManager* manager = pPtr;
        if ( manager && _InterlockedDecrement(reinterpret_cast<long*>(&manager->uiRefCount)) == 0 )
            delete manager;
    }
    BSAnimationGraphManager* pPtr;
};

class AnimGraphHolder
{
public:
    VFN(0) VFN(1) VFN(2) VFN(3)
    virtual bool GetAnimationGraphManagerImpl(AnimGraphPtr& arOut);    // slot 4 (+0x20)
};

class MagicCaster
{
public:
    VFN(0) VFN(1) VFN(2) VFN(3) VFN(4) VFN(5) VFN(6) VFN(7)
    VFN(8) VFN(9) VFN(10) VFN(11) VFN(12) VFN(13) VFN(14) VFN(15)
    virtual void ClearMagicNode();          // slot 16 (+0x80)
};

class PoseBound
{
public:
    VFN(0) VFN(1) VFN(2) VFN(3) VFN(4) VFN(5) VFN(6) VFN(7)
    VFN(8) VFN(9) VFN(10) VFN(11) VFN(12) VFN(13) VFN(14) VFN(15)
    VFN(16) VFN(17) VFN(18) VFN(19) VFN(20) VFN(21) VFN(22) VFN(23)
    VFN(24) VFN(25) VFN(26) VFN(27) VFN(28) VFN(29) VFN(30) VFN(31)
    VFN(32) VFN(33) VFN(34) VFN(35) VFN(36) VFN(37) VFN(38) VFN(39)
    VFN(40) VFN(41) VFN(42) VFN(43) VFN(44) VFN(45) VFN(46) VFN(47)
    virtual void SetCollisionFilterInfo(unsigned int filterInfo);
};

class bhkCharacterController
{
public:
    enum Priority
    {
        PlayerPriority = 2
    };

    int unk_000[225];               // 0x0
    Priority iPriority;             // 0x384
};

void FUN_141d6d890(const hknpBSWorld* world);
void FUN_141d6d8b0(const hknpBSWorld* world);
void FUN_141d6d8d0(const hknpBSWorld* world);
void FUN_141d6d8f0(const hknpBSWorld* world);

class bhkAutoWorldMark
{
public:
    enum MarkType { Read, Write, Empty };

    bhkAutoWorldMark(const hknpBSWorld* world, MarkType mark) : pWorld(world), eMark(mark)
    {
        if ( !DAT_146a8d539 )
        {
            if ( pWorld )
            {
                if ( eMark == Read )
                    FUN_141d6d8d0(pWorld);
                else
                    FUN_141d6d890(pWorld);
            }
        }
        else
        {
            pWorld = nullptr;
            eMark = Empty;
        }
    }

    ~bhkAutoWorldMark()
    {
        if ( pWorld )
        {
            if ( eMark == Read )
                FUN_141d6d8f0(pWorld);
            else
                FUN_141d6d8b0(pWorld);
            pWorld = nullptr;
            eMark = Empty;
        }
    }

private:
    const hknpBSWorld* pWorld;
    MarkType eMark;
};

// ---------------------------------------------------------------------------
// Small helpers of this function.
// ---------------------------------------------------------------------------
struct BSModelDBArgs
{
    explicit BSModelDBArgs(LODMultiplier lodMultiplier)
        : eLODFadeMult(lodMultiplier), uiLoadLevel(0), bPrepareAfterLoad(true),
          bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
          bCreateFadeNode(true), bLoadTextures(true)
    {}

    LODMultiplier eLODFadeMult;     // 0x0
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
    unsigned char bFaceGenModel : 1;
    unsigned char bUseErrorMarker : 1;
    unsigned char bPerformProcess : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
};

void FUN_1400ab530(void* apMap);
struct NeutralMap
{
    int gap_00;                     // 0x0
    int gap_04;
    struct ScatterTable
    {
        unsigned char hashPolicy;
        unsigned int uiSize;
        unsigned int uiFree;
        unsigned int uiLastFree;
        void* pTerminator;
        unsigned char allocator;
        void* pTable;

        ScatterTable() : uiSize(0), uiFree(0), uiLastFree(0),
            pTerminator(DAT_1436e408c), pTable(nullptr) {}
        ~ScatterTable() { FUN_1400ab530(this); }
    } table;
};

struct NiUpdateData
{
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

struct EquippedWeaponVisitor {};

struct EquippedItemFunctor
{
    const EquippedWeaponVisitor* visitor;
};

struct LightVisitor
{
    TESObjectLIGH** plightObj;
    NiPointer<NiNode>* foundLightAddon;
};

class TESObjectLIGH : public TESForm
{
public:
    unsigned char otherLightData[0x178];
    BSFixedString goboTextureName;
};

class BGSDefaultObjectManager : public TESForm
{
public:
    enum { PipboyLight = 373 };
    TESForm* pObjectArray[PipboyLight + 1];
};

struct BoneMappingArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear()
    {
        if ( data )
        {
            Deallocate();
            size = 0;
        }
    }
};

// ---------------------------------------------------------------------------
// PlayerCharacter: the vtable slots this function calls and the fields it
// reads. The class is the target's own.
// ---------------------------------------------------------------------------
class PlayerCharacter
{
public:
    VFN(0) VFN(1) VFN(2) VFN(3) VFN(4) VFN(5) VFN(6) VFN(7)
    VFN(8) VFN(9) VFN(10) VFN(11) VFN(12) VFN(13) VFN(14) VFN(15)
    VFN(16) VFN(17) VFN(18) VFN(19) VFN(20) VFN(21) VFN(22) VFN(23)
    VFN(24) VFN(25) VFN(26) VFN(27) VFN(28) VFN(29) VFN(30) VFN(31)
    VFN(32) VFN(33) VFN(34) VFN(35) VFN(36) VFN(37) VFN(38) VFN(39)
    VFN(40) VFN(41) VFN(42) VFN(43) VFN(44) VFN(45) VFN(46) VFN(47)
    VFN(48) VFN(49) VFN(50) VFN(51) VFN(52) VFN(53) VFN(54) VFN(55)
    VFN(56) VFN(57) VFN(58) VFN(59) VFN(60) VFN(61) VFN(62) VFN(63)
    VFN(64) VFN(65) VFN(66) VFN(67) VFN(68) VFN(69) VFN(70) VFN(71)
    VFN(72) VFN(73) VFN(74) VFN(75) VFN(76) VFN(77) VFN(78) VFN(79)
    VFN(80) VFN(81) VFN(82) VFN(83) VFN(84) VFN(85) VFN(86) VFN(87)
    VFN(88) VFN(89) VFN(90) VFN(91) VFN(92) VFN(93) VFN(94) VFN(95)
    VFN(96) VFN(97) VFN(98) VFN(99) VFN(100) VFN(101) VFN(102) VFN(103)
    VFN(104) VFN(105) VFN(106) VFN(107) VFN(108) VFN(109) VFN(110) VFN(111)
    VFN(112) VFN(113) VFN(114) VFN(115) VFN(116) VFN(117) VFN(118) VFN(119)
    VFN(120) VFN(121) VFN(122) VFN(123)
    virtual MagicCaster* GetMagicCaster(int aeSource);      // slot 124 (+0x3e0)
    VFN(125) VFN(126) VFN(127) VFN(128) VFN(129) VFN(130) VFN(131) VFN(132)
    virtual void InitHavok();                              // slot 133 (+0x428)
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    VFN(135) VFN(136) VFN(137) VFN(138)
    virtual NiAVObject* Get3D(bool abFirstPerson);           // slot 139 (+0x458)
    VFN(140) VFN(141) VFN(142) VFN(143) VFN(144) VFN(145) VFN(146) VFN(147)
    VFN(148) VFN(149) VFN(150) VFN(151) VFN(152) VFN(153) VFN(154) VFN(155)
    VFN(156) VFN(157) VFN(158) VFN(159) VFN(160) VFN(161) VFN(162) VFN(163)
    VFN(164) VFN(165) VFN(166) VFN(167) VFN(168) VFN(169) VFN(170) VFN(171)
    VFN(172) VFN(173) VFN(174) VFN(175) VFN(176) VFN(177) VFN(178) VFN(179)
    VFN(180) VFN(181) VFN(182) VFN(183) VFN(184) VFN(185) VFN(186) VFN(187)
    VFN(188) VFN(189) VFN(190) VFN(191) VFN(192) VFN(193) VFN(194) VFN(195)
    VFN(196) VFN(197) VFN(198) VFN(199)
    virtual void SetAvoidanceDisabled(bool disabled);

    int unknown_008[16];                                // 0x8
    AnimGraphHolder m_animHolder;                       // 0x48
    int unknown_050[32];                                // 0x50
    NiPoint3 position;                                  // 0xd0
    int unknown_dc[137];                                // 0xdc
    AIProcess* pCurrentProcess;                         // 0x300
    int unknown_308[538];                               // 0x308
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> sp1stPersonBipedAnim;   // 0xb70
    NiPointer<NiNode> sp1stPerson3D;                     // 0xb78
    NiAVObject* p1stPersonTorso;                        // 0xb80
    NiAVObject* p1stPersonEye;                          // 0xb88
    float fEyeHeight;                                   // 0xb90
    int unknown_b94[141];                               // 0xb94
    BoneMappingArray BoneMapping1stTo3rdA;              // 0xdc8
    int unknown_de0[7];                                 // 0xde0
    short unk_dfc;                                      // 0xdfc
    unsigned char unk_dfe_0 : 4;                        // 0xdfe
    unsigned char bIs3rdPersonModelShown : 1;           // 0xdfe, bit 4
    unsigned char unk_dfe_2 : 3;                        // 0xdfe
};

// ---------------------------------------------------------------------------
// Callees.
// ---------------------------------------------------------------------------
bool FUN_140ea6650(PlayerCharacter* apThis, BSFixedString* apName);
int FUN_141c8e0c0(const char* name, NiPointer<NiNode>& model, const BSModelDBArgs& args);
float FUN_1403f8540(PlayerCharacter* apThis);
void FUN_140dae080(PlayerCharacter* apThis, NiAVObject* apNode, NeutralMap* apMap);
void FUN_141ba0ad0(NiAVObject* apNode);
void FUN_141ba3be0(NiAVObject* apNode, NiUpdateData* apData);
NiAVObject* FUN_140ca5b30(const PlayerCharacter& player, NiAVObject& node, const Limb& limb, bool searchParents);
NiAVObject* FUN_140ca5ac0(const PlayerCharacter& player, const Limb& limb, bool firstPerson, bool searchParents);
void FUN_14124a2c0(void* apCamera, NiAVObject* apNode, NiAVObject* apEye);
void FUN_14124a600(void* apCamera, NiAVObject* apNode);
BipedAnim* FUN_1401bda60(BipedAnim* storage, PlayerCharacter* owner, bool firstPerson);
void FUN_1400d42c0(BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount>* apPointer, BipedAnim* apObject);
NiAVObject* FUN_140d6f7c0(PlayerCharacter* apThis, bool abBackgroundLoading);
void FUN_140ebb890(PlayerCharacter* apThis);
void FUN_140ecf710(AIProcess* apProcess, unsigned char aucType, EquippedItemFunctor* apFunctor);
void FUN_140e13090(PlayerCharacter* apThis);
void FUN_140e74960(AIProcess* apProcess);
void FUN_140d70870(PlayerCharacter* apThis, NiAVObject* apNode);
bhkCharacterController* FUN_140d73a00(PlayerCharacter* apThis);
const hknpBSWorld* FUN_141d7f860(bhkCharacterController* apController);
void FUN_141d98e10(bhkCharacterController* apController, int aeGroup);
void* FUN_140e78eb0(AIProcess* apProcess);
void FUN_141d8da50(NiAVObject* apObject, int aeLayer, int aeGroup);
NiAVObject* FUN_140405e50(PlayerCharacter* apThis);
void FUN_140ec58c0(NiAVObject* firstPerson, NiAVObject* thirdPerson, const NiPoint3& position);
void FUN_140ed5140(NiAVObject* apRoot, LightVisitor* apVisitor);
BGSKeyword* FUN_1401e29f0();
bool FUN_140400050(const PlayerCharacter* player, BGSKeyword* keyword);
TESObjectLIGH* FUN_1401e2c30();
BGSDefaultObjectManager* FUN_14006b2a0();
int FUN_141c96040(const char* apName, void* apHandle, bool abA, bool abB, unsigned int auiC,
                  unsigned int auiD, bool abE, bool abF, bool abG);
BSFlattenedBoneTree* FUN_141ba1f70(NiAVObject* node, int depth);
void FUN_140e9fd60(PlayerCharacter* player, NiAVObject* thirdPerson, BSFlattenedBoneTree* firstPersonBones,
                   BSFlattenedBoneTree* thirdPersonBones, NiAVObject* bodyPart);

static inline NiPointer<NiNode> GetAddonLightHelper(NiAVObject* root, TESObjectLIGH** light)
{
    TESObjectLIGH* addonLight = nullptr;
    NiPointer<NiNode> foundLightAddon;
    LightVisitor visitor = { &addonLight, &foundLightAddon };
    FUN_140ed5140(root, &visitor);
    if ( light && addonLight )
        *light = foundLightAddon.m_pObject ? addonLight : *light;
    return foundLightAddon;
}

// ---------------------------------------------------------------------------
// src: PC_PDB_2019 0x140e9f5b0
// ---------------------------------------------------------------------------
NiAVObject* PlayerCharacter::Load3D(bool abBackgroundLoading)
{
    AutoMemContext memoryContext(MC_GAME_PLAYER);
    BSFixedString firstPersonSkeletonName;

    if ( FUN_140ea6650(this, &firstPersonSkeletonName) )
    {
        FUN_141c8e0c0(firstPersonSkeletonName.QString(), sp1stPerson3D, BSModelDBArgs(ActorLODMultiplier));
        NiPointer<NiNode>& skeleton = sp1stPerson3D;

        NiAVObject* model = skeleton.m_pObject;
        model->m_kLocal.m_fScale = fabsf(FUN_1403f8540(this));

        NeutralMap neutralMap;
        FUN_140dae080(this, skeleton.m_pObject, &neutralMap);

        skeleton.m_pObject->m_uFlags |= ForceUpdate;
        skeleton.m_pObject->m_uFlags |= DisableFade;
        skeleton.m_pObject->SetAppCulled(bIs3rdPersonModelShown);

        if ( skeleton.m_pObject->HasFadeNodeFlag() )
        {
            BSFadeNode* pFadeNode = skeleton.m_pObject->IsFadeNode();
            if ( pFadeNode )
            {
                pFadeNode->fCurrentFade = 1.0f;
                pFadeNode->uiUserData = (unsigned __int64)this;
            }
        }

        NiAVObject* pBodyPart = FUN_140ca5b30(*this, *skeleton.m_pObject, LimbRoot, false);
        if ( pBodyPart && pBodyPart != skeleton.m_pObject )
            FUN_141ba0ad0(pBodyPart);

        NiUpdateData updateData;
        float eyeHeight = 0.0f;
        FUN_141ba3be0(skeleton.m_pObject, &updateData);

        NiMatrix3& rotation = skeleton.m_pObject->m_kLocal.m_Rotate;
        const NiMatrix3& identity = DAT_143848810;
        const NiPoint4& first = identity.m_pEntry[0];
        SetRotationColumn(rotation.m_pEntry[0], first.v.x, first.v.y, first.v.z, first.v.w);

        // Q14: Keep the middle column's x transfer separate from its other scalar components.
        const NiPoint4& middle = identity.m_pEntry[1];
        const __m128 basisYx = _mm_load_ss(&middle.v.x);
        const float basisYw = middle.v.w;
        const float basisYy = middle.v.y;
        const float basisYz = middle.v.z;
        _mm_store_ss(&rotation.m_pEntry[1].v.x, basisYx);
        rotation.m_pEntry[1].v.y = basisYy;
        rotation.m_pEntry[1].v.z = basisYz;
        rotation.m_pEntry[1].v.w = basisYw;

        CopyRotationColumn(rotation.m_pEntry[2], identity.m_pEntry[2]);
        NiAVObject* torso = FUN_140ca5b30(*this, *skeleton.m_pObject, LimbTorso, true);
        NiNode* eyeModel = skeleton.m_pObject;
        this->p1stPersonTorso = torso;
        NiAVObject* pEye = FUN_140ca5b30(*this, *eyeModel, LimbCamera, true);
        this->p1stPersonEye = pEye;

        if ( pEye )
            eyeHeight = pEye->m_kLocal.m_Translate.z;
        NiNode* cameraModel = skeleton.m_pObject;
        this->fEyeHeight = eyeHeight;
        FUN_14124a2c0((void*)DAT_1458ceb28, cameraModel, pEye);

    }

    BipedAnim* bipedStorage = static_cast<BipedAnim*>(MemoryManager::Instance().Allocate(0x1e58, 0, false));
    BipedAnim* firstPersonBiped = bipedStorage ? FUN_1401bda60(bipedStorage, this, true) : nullptr;
    FUN_1400d42c0(&sp1stPersonBipedAnim, firstPersonBiped);

    bool bWasThirdPerson = this->bIs3rdPersonModelShown;
    this->bIs3rdPersonModelShown = true;
    NiAVObject* pThirdPerson3D = FUN_140d6f7c0(this, abBackgroundLoading);
    this->bIs3rdPersonModelShown = false;
    this->bIs3rdPersonModelShown |= bWasThirdPerson;

    MagicCaster* pMagicCaster = this->GetMagicCaster(3);
    pMagicCaster->ClearMagicNode();

    AnimGraphPtr spgraphManager;
    if ( m_animHolder.GetAnimationGraphManagerImpl(spgraphManager) &&
         spgraphManager.pPtr->graphs.size == 2 &&
         !bIs3rdPersonModelShown != spgraphManager.pPtr->uiActiveGraph )
        FUN_140ebb890(this);

    if ( !bWasThirdPerson )
    {
        const EquippedWeaponVisitor visitor = {};
        EquippedItemFunctor functor = { &visitor };
        FUN_140ecf710(this->pCurrentProcess, 0x2b, &functor);
    }

    if ( pThirdPerson3D )
    {
        if ( !this->bIs3rdPersonModelShown )
            pThirdPerson3D->SetAppCulled(true);
        FUN_14124a600((void*)DAT_1458ceb28, pThirdPerson3D);
    }

    FUN_140e13090(this);
    FUN_140e74960(this->pCurrentProcess);
    FUN_140d70870(this, this->sp1stPerson3D.m_pObject);
    this->InitHavok();

    bhkCharacterController* pController = FUN_140d73a00(this);
    if ( pController )
    {
        bhkAutoWorldMark worldLock(FUN_141d7f860(pController), bhkAutoWorldMark::Write);
        pController->iPriority = bhkCharacterController::PlayerPriority;
        SetAvoidanceDisabled(true);
        FUN_141d98e10(pController, 8);
        PoseBound* pPoseBound = (PoseBound*)FUN_140e78eb0(this->pCurrentProcess);
        if ( pPoseBound )
        {
            pPoseBound = (PoseBound*)FUN_140e78eb0(this->pCurrentProcess);
            pPoseBound->SetCollisionFilterInfo(0x80008);
        }
        FUN_141d8da50(FUN_140405e50(this), 0, 8);
    }

    NiAVObject* pThird3D = FUN_140405e50(this);
    if ( pThird3D )
    {
        if ( pThird3D->HasFadeNodeFlag() )
        {
            BSFadeNode* pFadeNode = pThird3D->IsFadeNode();
            if ( pFadeNode )
                ResetThirdPersonFade(pFadeNode->m_uFlags, pFadeNode->fCurrentFade);
        }
    }

    NiAVObject* firstPerson3D = sp1stPerson3D.m_pObject;
    FUN_140ec58c0(firstPerson3D, FUN_140405e50(this), position);

    NiAVObject* wornModel = Get3D(false);
    TESObjectLIGH* plightObj = nullptr;
    if ( wornModel )
        GetAddonLightHelper(wornModel, &plightObj);
    if ( !plightObj )
    {
        BGSKeyword* pKeyword = FUN_1401e29f0();
        if ( FUN_140400050(this, pKeyword) )
        {
            plightObj = FUN_1401e2c30();
        }
        else
        {
            TESForm* lightForm = FUN_14006b2a0()->pObjectArray[BGSDefaultObjectManager::PipboyLight];
            const unsigned char lightFormType = 0x22;
            if ( lightForm && lightForm->cFormType == lightFormType )
                plightObj = static_cast<TESObjectLIGH*>(lightForm);
        }
    }

    if ( plightObj )
    {
        if ( plightObj->goboTextureName.QLength() )
        {
            const char* pName = plightObj->goboTextureName.QString();
            FUN_141c96040(pName, &DAT_145ac7c00, true, false, 0xff, 0, false, false, true);
        }
    }

    BSFlattenedBoneTree* pFound1st = FUN_141ba1f70(this->sp1stPerson3D.m_pObject, 1);
    BSFlattenedBoneTree* pFound3rd = FUN_141ba1f70(pThirdPerson3D, 1);

    NiAVObject* pBodyPart = FUN_140ca5ac0(*this, LimbHead, false, false);
    BoneMapping1stTo3rdA.Clear();
    if ( pFound1st && pFound3rd && pBodyPart )
        FUN_140e9fd60(this, pThirdPerson3D, pFound1st, pFound3rd, pBodyPart);

    return pThirdPerson3D;
}
