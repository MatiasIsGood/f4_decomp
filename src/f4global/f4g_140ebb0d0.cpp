#include "f4_common.h"

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiTransform.h"

class NiNode;
class NiLight;
class TESObjectLIGH;
class PlayerCharacter;
class PipboyManager;
class PlayerCamera;
class PlayerControls;

// Constants the heading rotation is built from.  src: reasoned
extern const __m128 DAT_142c5aed0;
extern const __m128 DAT_142c5af30;

extern PlayerCamera* DAT_1458ceb28;      // src: PC_PDB_2019 PlayerCamera::pinstanceS
extern PipboyManager* DAT_1459d9dd0;     // src: PC_PDB_2019 PipboyManager::pinstanceS
extern PlayerControls* DAT_1459da218;    // src: PC_PDB_2019 PlayerControls::pinstanceS

struct XMMATRIX_Local
{
    __m128 r[4];
};

namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

static __forceinline XMMATRIX_Local XMMatrixRotationZ_Local(float fAngle)
{
    float fSin;
    float fCos;
    DirectX::XMScalarSinCos(&fSin, &fCos, fAngle);
    XMMATRIX_Local M;
    __m128 V = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
    M.r[0] = V;
    M.r[1] = _mm_mul_ps(_mm_shuffle_ps(V, V, 0xe1), DAT_142c5af30);
    M.r[2] = DAT_142c5aed0;
    M.r[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
    return M;
}

static inline void MakeZRotation(NiMatrix3& rot, float fAngle)
{
    XMMATRIX_Local M = XMMatrixRotationZ_Local(-fAngle);
    _mm_store_ps(rot.m_pEntry[0].m_pt, M.r[0]);
    _mm_store_ps(rot.m_pEntry[1].m_pt, M.r[1]);
    _mm_store_ps(rot.m_pEntry[2].m_pt, M.r[2]);
}

static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}

static inline void CopyRotation(NiMatrix3& dst, const NiMatrix3& src)
{
    for (int i = 0; i < 3; ++i)
        CopyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

class NiAVObject : public NiRefObject   // src: PC_PDB_2019
{
public:
    unsigned char pad_0010[0x18];   // 0x10
    NiNode* m_pkParent;             // 0x28
    NiTransform m_kLocal;           // 0x30
    unsigned char pad_0070[0x98];   // 0x70
    unsigned char m_uFlags;         // 0x108
};

class NiNode : public NiAVObject   // src: PC_PDB_2019
{
};

class NiLight : public NiAVObject   // src: PC_PDB_2019
{
};

// The NiAVObject virtual slots this function calls.  src: reasoned
struct NiAVObjectVTable
{
    void* pDestructor;                                                     // +0x000
    void (*DeleteThis)(NiAVObject* self) throw();                          // +0x008
    void* pUnused0010[2];                                                  // +0x010
    NiNode* (*GetAsNode)(NiAVObject* self) throw();                                // +0x020
    void* pUnused0028[0x28];                                               // +0x028
    void (*SetAppCulled)(NiAVObject* self, bool abCulled) throw();                 // +0x168
    void* pUnused0170[0xc];                                                // +0x170
    void (*AttachLight)(NiAVObject* self, NiLight* pLight, bool abAttach) throw();  // +0x1d0
    void* pUnused01d8[2];                                                  // +0x1d8
    void (*DetachChild)(NiAVObject* self, NiAVObject* pkChild) throw();            // +0x1e8
};

// The PlayerCharacter virtual slots this function calls.  src: reasoned
struct PlayerCharacterVTable
{
    void* pUnused0000[0x8b];                                          // +0x000
    NiAVObject* (*Get3D)(PlayerCharacter* self, bool abFirstPerson) throw();  // +0x458
    NiAVObject* (*GetCurrent3D)(PlayerCharacter* self) throw();               // +0x460
    void* pUnused0468[0x3a];                                          // +0x468
    float (*GetHeading)(PlayerCharacter* self) throw();                       // +0x638
    void* pUnused0640[0x62];                                          // +0x640
    void (*UpdateActor3DPosition)(PlayerCharacter* self) throw();             // +0x950
};

// Hangs a light off a node, or takes it off again.
inline void AttachLightTo(NiAVObject* apNode, NiLight* apLight, bool abAttach) throw()
{
    (*reinterpret_cast<NiAVObjectVTable**>(apNode))->AttachLight(apNode, apLight, abAttach);
}

// Gives up one reference to a scene object and deletes it with the last one.
inline void NiRelease(NiAVObject* apObject) throw()
{
    if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->m_uiRefCount)) == 0)
        (*reinterpret_cast<NiAVObjectVTable**>(apObject))->DeleteThis(apObject);
}

// A pointer the engine keeps a reference count for.  src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(T* apObject) throw() : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arOther) throw() : m_pObject(arOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { T* pObject = m_pObject; if (pObject) NiRelease(pObject); }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) NiRelease(pOld);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) throw()
    {
        if (m_pObject != arOther.m_pObject)
        {
            if (m_pObject) NiRelease(m_pObject);
            T* pNew = arOther.m_pObject;
            m_pObject = pNew;
            if (pNew) pNew->IncRefCount();
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};

// A sound the game plays through a handle.  src: PC_PDB_2019
class BSSoundHandle
{
public:
    int iSoundID;                  // 0x0
    bool bAssumeSuccess;           // 0x4
    unsigned char eState;          // 0x5
};

class CachedValues   // src: reasoned
{
public:
    unsigned char pad_0000[0x2c];
    unsigned int iFlags;   // 0x2c
};

// The identifier of one behavior graph subgraph.  src: PC_PDB_2019
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;   // 0x0
};

// One behavior root of the graph an actor runs.  src: PC_PDB_2019
struct BGSBehaviorRootData
{
    BSFixedString rootName;               // 0x00
    BSFixedString behaviorName;           // 0x08
    SubgraphIdentifier identifier;        // 0x10
    bool bFirstPerson;                    // 0x18
    unsigned char pad_0019[7];            // 0x19
};

namespace FirstThirdPersonSwitch
{
    enum Perspective
    {
        kFirstPerson = 0,
        kThirdPerson = 1
    };

    struct Event
    {
        Perspective eWas;   // 0x0
        Perspective eIs;    // 0x4
    };

    class EventSource;
}

// The functor AIProcess::ForEachEquippedItem runs for every equipped item.  src: reasoned
struct EquippedItemFunctor
{
    bool* pbFirstPersonItem;   // 0x0
};

// The functor BSVisit::TraverseScenegraphNodes walks the scene graph with.  src: reasoned
struct SceneGraphFunctor
{
    TESObjectLIGH** ppLight;  // 0x0
    NiNode** ppNode;          // 0x8
};

extern "C"
{
    bool FUN_140d8a160(Actor* self);                                                                  // Actor::ShouldBeRagdolled
    void FUN_140ec5bd0(NiAVObject* apFollowTo, NiAVObject* apFollowFrom);                             // SwapPlayerFollowObjects
    BSSoundHandle* FUN_140e3cb10(AIProcess* self, int aiIndex);                                       // AIProcess::GetSoundHandle
    bool FUN_141ac81f0(BSSoundHandle* self);                                                          // BSSoundHandle::IsValid
    void FUN_140d6e790(Actor* self, BSSoundHandle* pVoice, bool abFirstPerson);                       // ActorSounds::ApplyVoiceEffects
    void FUN_140ecfb60(AIProcess* self, unsigned char aeItemType, EquippedItemFunctor* pFunctor);      // AIProcess::ForEachEquippedItem
    void FUN_140c53d50(ActorMagicCaster* pCaster);                                                    // ActorMagicCaster::SwitchCastingNode
    bool FUN_140e71aa0(AIProcess* self, bool abOnlyActiveRoots, void* pRootArray, bool abAllowReleased);   // AIProcess::GetSubGraphRootData
    void FUN_140e724a0(AIProcess* self, const Actor* pActor, const SubgraphIdentifier* pIdentifier);   // AIProcess::SetupSubgraphData
    void FUN_141b41e60(BSFixedString* apString);                                                      // BSFixedString::~BSFixedString
    void FUN_140eb0f60(PlayerCharacter* self);                                                        // PlayerCharacter::EnableTorchLight
    void FUN_140d70870(Actor* self, NiAVObject* p3D);                                                 // Actor::InitLightingPropertyPtr
    void FUN_1403f6440(NiNode* pNode);                                                                // TESObjectREFR::RemoveMasterParticleAddonNodes
    void FUN_1403f62f0(NiNode* pNode, bool abAdd);                                                    // TESObjectREFR::AddMasterParticleAddonNodes
    FirstThirdPersonSwitch::EventSource* FUN_140ec3b40();                                             // FirstThirdPersonSwitch::QEventSource
    void FUN_140ee67f0(FirstThirdPersonSwitch::EventSource* self, FirstThirdPersonSwitch::Event* pEvent);   // BSTEventSource<FirstThirdPersonSwitch::Event>::Notify
    void FUN_140ebb890(PlayerCharacter* self);                                                        // PlayerCharacter::SwitchBehaviorGraph
    void FUN_140e78340(AIProcess* self);                                                              // AIProcess::ClearMuzzleFlashes
    void FUN_140f42fe0(PlayerControls* self, int aeAction, int aeTry);                                // PlayerControls::DoAction
    void FUN_140ed5140(NiAVObject* pNode, SceneGraphFunctor* pFunctor);                               // BSVisit::TraverseScenegraphNodes
    NiAVObject* FUN_140321510(NiAVObject* self);                                                      // TESObjectLIGH::GetLightAttachNode
    bool FUN_14124e7f0(PlayerCamera* self, int aiCameraID);                                           // PlayerCamera::QCameraEquals
    void FUN_1427b02e0(bool abEnable);                                                                // BSPrecomputedVisibility::EnableCameraBufferZone
    void FUN_1427b02f0(bool abEnable);                                                                // BSPrecomputedVisibility::EnableCameraZShift
    void FUN_140401640(PlayerCharacter* self);                                                        // TESObjectREFR::RegisterWithPrecomputedVisibility
    void FUN_140401810(PlayerCharacter* self);                                                        // TESObjectREFR::UnregisterFromPrecomputedVisibility
    bool FUN_1409cc980(Actor* self);                                                                  // PowerArmor::QActorInPowerArmor
    void FUN_140ea7410(PlayerCharacter* self);                                                        // PlayerCharacter::EnablePowerArmorInteriorSounds
    void FUN_140ea7490(PlayerCharacter* self);                                                        // PlayerCharacter::DisablePowerArmorInteriorSounds
    void FUN_140c20040(PipboyManager* self);                                                          // PipboyManager::PlayItemAnimOnClose
}

// The behavior roots of the graph the actor runs, on the scrap heap. Its destructor frees the
// interned names of every element before the block goes back to the scrap heap.  src: PC_PDB_2019
struct BehaviorRootArray : BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
{
    BehaviorRootArray() throw() {}
    ~BehaviorRootArray() throw()
    {
        if (QBuffer() != nullptr)
        {
            unsigned int n = size;
            if (n != 0)
            {
                BGSBehaviorRootData* pRoot = static_cast<BGSBehaviorRootData*>(QBuffer());
                for (unsigned __int64 i = n; i != 0; --i, ++pRoot)
                {
                    FUN_141b41e60(&pRoot->behaviorName);
                    FUN_141b41e60(&pRoot->rootName);
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct AddonLightResult
{
    NiNode* pParent;
    TESObjectLIGH* pLight;
};

// Finds the node of a model that an add-on light hangs off, and the light form it belongs to.
inline void GetAddonLightHelper(NiAVObject* ap3D, NiPointer<NiNode>& arspNode, TESObjectLIGH** appLight) throw()
{
    AddonLightResult kFound;
    kFound.pLight = nullptr;
    NiPointer<NiNode> spNode;
    SceneGraphFunctor kFunctor;
    kFunctor.ppLight = &kFound.pLight;
    kFunctor.ppNode = &spNode.m_pObject;
    FUN_140ed5140(ap3D, &kFunctor);
    if (appLight != nullptr && kFound.pLight != nullptr && spNode.m_pObject != nullptr)
        *appLight = kFound.pLight;
    arspNode = spNode;
}

struct ItemFlag { bool bFound; };
struct ItemResult { ItemFlag kFlag; ItemResult() : kFlag() {} };
class PlayerCharacter : public Actor   // src: PC_PDB_2019
{
public:
    unsigned char pad_0490[0x7b0];        // 0x490
    NiPointer<NiLight> spNiPipboyLight;   // 0xc40
    unsigned char pad_0c48[0x1b6];        // 0xc48
    unsigned char bAiControlledFromPos : 1;              // 0xdfe
    unsigned char bAiControlledPackage : 1;
    unsigned char bReturnToLastKnownGoodPosition : 1;
    unsigned char bBeingChased : 1;
    unsigned char bIs3rdPersonModelShown : 1;
    unsigned char bHideFirstPersonGeometry : 1;
    unsigned char bInsufficientChargeMessageShownL : 1;
    unsigned char bInsufficientChargeMessageShownR : 1;
    unsigned char pad_0dff[3];            // 0xdff
    unsigned char bIdleChatter : 1;       // 0xe02
    unsigned char bSwitchingPerspectives : 1;
    unsigned char bOnElevator : 1;
    unsigned char bSayCommandResponse : 1;
    unsigned char bInLooksMenu : 1;
    unsigned char bPlayingTimeFrozen : 1;
    unsigned char bEverModded : 1;

protected:
    void DoShow1stPerson(bool abFirstPerson);
};

// Swaps the first-person model and the third-person model around and brings the effects
// that hang off both of them in line with the new perspective.
// src: PC_PDB_2019 0x140ebb0d0
void PlayerCharacter::DoShow1stPerson(bool abFirstPerson)
{
    NiAVObject* pFirstPerson3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->Get3D(this, true);
    NiAVObject* pThirdPerson3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->Get3D(this, false);

    if (pFirstPerson3D == nullptr || pThirdPerson3D == nullptr)
        return;

    if (abFirstPerson && FUN_140d8a160(this))
        return;

    bool bSwitching = bIs3rdPersonModelShown == abFirstPerson;
    bIs3rdPersonModelShown = !abFirstPerson;

    bool bFirstPersonCulled = (pFirstPerson3D->m_uFlags & 1) != 0;
    bool bThirdPersonCulled = (pThirdPerson3D->m_uFlags & 1) != 0;
    if (bThirdPersonCulled != bFirstPersonCulled)
    {
        if (!abFirstPerson)
        {
            if (!bThirdPersonCulled)
                return;
        }
        else if (!bFirstPersonCulled)
        {
            return;
        }
    }

    bSwitchingPerspectives = true;
    (*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->SetAppCulled(pThirdPerson3D, abFirstPerson);
    (*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->SetAppCulled(pFirstPerson3D, !abFirstPerson);

    NiMatrix3 rot;
    MakeZRotation(rot, (*reinterpret_cast<PlayerCharacterVTable**>(this))->GetHeading(this));

    CopyRotation(pFirstPerson3D->m_kLocal.m_Rotate, rot);
    pThirdPerson3D->m_kLocal.m_Translate = data.Location;
    CopyRotation(pThirdPerson3D->m_kLocal.m_Rotate, rot);

    NiAVObject* pFollowTo = abFirstPerson ? pThirdPerson3D : pFirstPerson3D;
    NiAVObject* pFollowFrom = abFirstPerson ? pFirstPerson3D : pThirdPerson3D;
    FUN_140ec5bd0(pFollowTo, pFollowFrom);

    // src: reasoned. The voice and both directional events belong to one switch.
    struct PerspectiveChange
    {
        BSSoundHandle voice;
        FirstThirdPersonSwitch::Event toFirst;
        FirstThirdPersonSwitch::Event toThird;
    } change;
    change.voice = *FUN_140e3cb10(pCurrentProcess, 0);
    if (FUN_141ac81f0(&change.voice))
        FUN_140d6e790(this, &change.voice, abFirstPerson);

    ItemResult kResult;
    EquippedItemFunctor kItemFunctor;
    kItemFunctor.pbFirstPersonItem = &kResult.kFlag.bFound;
    FUN_140ecfb60(pCurrentProcess, 0x2b, &kItemFunctor);

    CachedValues* pCachedValues = pCurrentProcess->pCachedValues;
    if (pCachedValues != nullptr)
        pCachedValues->iFlags &= ~0x200u;

    for (unsigned int i = 0; i < 4; ++i)
    {
        if (pMagicCastersA[i] != nullptr)
            FUN_140c53d50(pMagicCastersA[i]);
    }

    NiAVObject* pCurrent3D = (*reinterpret_cast<PlayerCharacterVTable**>(this))->GetCurrent3D(this);
    NiNode* pAddonNode;
    if (abFirstPerson)
    {
        FUN_1403f6440((*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->GetAsNode(pThirdPerson3D));
        pAddonNode = (*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->GetAsNode(pFirstPerson3D);
    }
    else
    {
        FUN_1403f6440((*reinterpret_cast<NiAVObjectVTable**>(pFirstPerson3D))->GetAsNode(pFirstPerson3D));
        pAddonNode = (*reinterpret_cast<NiAVObjectVTable**>(pThirdPerson3D))->GetAsNode(pThirdPerson3D);
    }
    FUN_1403f62f0(pAddonNode, false);

    FUN_140eb0f60(this);
    FUN_140d70870(this, pCurrent3D);

    if (bSwitching)
    {
        if (abFirstPerson)
        {
            change.toFirst.eWas = FirstThirdPersonSwitch::kThirdPerson;
            change.toFirst.eIs = FirstThirdPersonSwitch::kFirstPerson;
            FUN_140ee67f0(FUN_140ec3b40(), &change.toFirst);
        }
        else
        {
            change.toThird.eWas = FirstThirdPersonSwitch::kFirstPerson;
            change.toThird.eIs = FirstThirdPersonSwitch::kThirdPerson;
            FUN_140ee67f0(FUN_140ec3b40(), &change.toThird);
        }

        bool bReloading = nGunState == 4;   // src: reasoned (nGunState 4 = reloading)
        (*reinterpret_cast<PlayerCharacterVTable**>(this))->UpdateActor3DPosition(this);
        FUN_140ebb890(this);
        FUN_140e78340(pCurrentProcess);
        if (bReloading)
            FUN_140f42fe0(DAT_1459da218, 0x6c, 2);

        BehaviorRootArray subgraphArray;
        if (FUN_140e71aa0(pCurrentProcess, true, &subgraphArray, false) && subgraphArray.size == 2)
        {
            BGSBehaviorRootData* pRoot = static_cast<BGSBehaviorRootData*>(subgraphArray.QBuffer());
            unsigned int iFound = 0xFFFFFFFF;
            for (unsigned int i = 0; i < 2 && iFound == 0xFFFFFFFF; ++i, ++pRoot)
            {
                if (pRoot->bFirstPerson == abFirstPerson)
                    iFound = i;
            }

            unsigned int iSubgraph = 1;
            if (iFound < 1)
                iSubgraph = iFound;
            BGSBehaviorRootData* pRoots = static_cast<BGSBehaviorRootData*>(subgraphArray.QBuffer());
            FUN_140e724a0(pCurrentProcess, this, &pRoots[iSubgraph].identifier);
        }
    }

    if (spNiPipboyLight.m_pObject != nullptr)
    {
        if (abFirstPerson)
        {
            NiNode* pParent = spNiPipboyLight.m_pObject->m_pkParent;
            if (pParent != nullptr)
                (*reinterpret_cast<NiAVObjectVTable**>(pParent))->DetachChild(pParent, spNiPipboyLight.m_pObject);
        }
        else
        {
            TESObjectLIGH* pLightForm;
            NiPointer<NiNode> spAttachNode;
            GetAddonLightHelper(pThirdPerson3D, spAttachNode, &pLightForm);
            if (spAttachNode.m_pObject == nullptr)
                spAttachNode = static_cast<NiNode*>(FUN_140321510(pThirdPerson3D));
            if (spAttachNode.m_pObject != nullptr)
                AttachLightTo(spAttachNode.m_pObject, spNiPipboyLight.m_pObject, true);
        }
    }

    FUN_1427b02e0(!abFirstPerson && !FUN_14124e7f0(DAT_1458ceb28, 12));

    if (abFirstPerson)
        FUN_140401810(this);
    else
        FUN_140401640(this);

    if (FUN_1409cc980(this))
    {
        if (abFirstPerson)
        {
            FUN_1427b02f0(true);
            FUN_140ea7410(this);
        }
        else
        {
            FUN_1427b02f0(false);
            FUN_140ea7490(this);
        }
    }

    bSwitchingPerspectives = false;
    if (bSwitching && !abFirstPerson)
        FUN_140c20040(DAT_1459d9dd0);
}
