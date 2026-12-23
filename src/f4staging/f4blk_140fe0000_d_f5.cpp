// src/f4staging/f4blk_140fe0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x140fed8a0
namespace f4m_140fed8a0 {
class Actor;
class TESObjectREFR;
class Projectile;
class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;

// Shortest time a VATS camera shot stays up (0.1 in the image; a writable global).
extern float DAT_143726a38;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr);
    static void Release(T* apPtr);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class NiAVObject;
class SpellItem;

class BSIntrusiveRefCounted
{
public:
    uint32_t uiUnknown00;    // reference count (name unknown)
};

// src: PC_PDB_2019 (class VATSCommand, 304 bytes; fields up to +0x110 declared)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    uint32_t eAction;                  // +04 ActionPoints::Action
    uint32_t hTarget;                  // +08 BSPointerHandle<TESObjectREFR>
    uint32_t eLimb;                    // +0C BGSBodyPartDefs::LIMB_ENUM
    NiPointer<NiAVObject> spAimAtObj;  // +10
    uint64_t uiUnknown018;             // meaning unknown
    uint64_t uiUnknown020;             // HitData hitData occupies +20 to +100 (type not declared)
    uint64_t uiUnknown028;
    uint64_t uiUnknown030;
    uint64_t uiUnknown038;
    uint64_t uiUnknown040;
    uint64_t uiUnknown048;
    uint64_t uiUnknown050;
    uint64_t uiUnknown058;
    uint64_t uiUnknown060;
    uint64_t uiUnknown068;
    uint64_t uiUnknown070;
    uint64_t uiUnknown078;
    uint64_t uiUnknown080;
    uint64_t uiUnknown088;
    uint64_t uiUnknown090;
    uint64_t uiUnknown098;
    uint64_t uiUnknown0A0;
    uint64_t uiUnknown0A8;
    uint64_t uiUnknown0B0;
    uint64_t uiUnknown0B8;
    uint64_t uiUnknown0C0;
    uint64_t uiUnknown0C8;
    uint64_t uiUnknown0D0;
    uint64_t uiUnknown0D8;
    uint64_t uiUnknown0E0;
    uint64_t uiUnknown0E8;
    uint64_t uiUnknown0F0;
    uint64_t uiUnknown0F8;
    SpellItem* pMeleeImpactEffect;     // +100
    float fActionPointCost;            // +108
    float fMinActionTime;              // +10C
    float fActionExecuteDelay;         // +110
};

// The VATSCommand release is defined out of line in another unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class BGSCameraShot
{
public:
    enum CAM_ACTION
    {
        kActionUnknown1 = 1   // value seen here; name unknown
    };

    uint64_t uiUnknown00;    // meaning unknown (form and model data up to +0x60)
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
    uint64_t uiUnknown18;    // meaning unknown
    uint64_t uiUnknown20;    // meaning unknown
    uint64_t uiUnknown28;    // meaning unknown
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    CAM_ACTION eAction;      // +60 (name a guess)
    uint32_t uiUnknown64;    // meaning unknown
    uint32_t uiUnknown68;    // meaning unknown
    uint32_t uiUnknown6C;    // meaning unknown
    float fUnknown70;        // meaning unknown
    float fUnknown74;        // meaning unknown
    float fUnknown78;        // meaning unknown
    float fMaxTime;          // +7C (name a guess)
    float fMinTime;          // +80 (name a guess)
};

class VATSCameraContext
{
public:
    void SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                        const NiPointer<Projectile>& aspFirstProjectile,
                        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand);
    void GetDynamicCameraTimes(float* apIntroTime, float* apActionTime, float* apOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);

    BGSCameraPath* pForceCameraPath;                                                   // +00
    BGSCameraPath* pCameraPath;                                                        // +08
    BSSimpleList<BGSCameraShot*>* pCameraList;                                         // +10
    BGSCameraShot* pCamera;                                                            // +18
    ImageSpaceModifierInstanceForm* pImagespaceMod;                                    // +20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;                            // +28
    BGSCameraShot::CAM_ACTION eCameraAction;                                           // +30
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;    // +38
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;  // +40
    float fCameraTimer;                                                                // +48
    float fCameraMinTimer;                                                             // +4C
    float fDynamicCamCutTime;                                                          // +50
    float fDynamicCamShotTimer;                                                        // +54
    float fDynamicCamActionTime;                                                       // +58
    float fDynamicCamIntroTime;                                                        // +5C
    float fDynamicCamOutroTime;                                                        // +60
    float fNextHitFrameSec;                                                            // +64
    bool bAdvanceCameraShot;                                                           // +68
    bool bHasFollowCamera;                                                             // +69
    bool bHasHitCamera;                                                                // +6A
    bool bDynamicCameraTimes;                                                          // +6B
};

// src: PC_PDB_2019 0x140fed8a0
void VATSCameraContext::SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker,
                                       const NiPointer<TESObjectREFR>& aspVATSTarget,
                                       const NiPointer<Projectile>& aspFirstProjectile,
                                       BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand)
{
    if (pCamera && spCameraCommand)
    {
        fCameraTimer = pCamera->fMaxTime;
        float fMinTime = pCamera->fMinTime;
        if (fMinTime <= DAT_143726a38)
            fMinTime = DAT_143726a38;
        fCameraMinTimer = fMinTime;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;

        if (bDynamicCameraTimes)
        {
            GetDynamicCameraTimes(&fDynamicCamIntroTime, &fDynamicCamActionTime, &fDynamicCamOutroTime,
                                  aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCommand);

            // The shot after the current one (the first shot when there is no current one).
            BSSimpleList<BGSCameraShot*>* pNextNode = pCameraList;
            if (pCamera)
            {
                while (pNextNode && pNextNode->m_item != pCamera)
                    pNextNode = pNextNode->m_pkNext;
                if (pNextNode)
                    pNextNode = pNextNode->m_pkNext;
            }

            BGSCameraShot* pNextShot = pNextNode ? pNextNode->m_item : 0;
            if (pNextShot && pNextShot->fMaxTime != 0.0f && pNextShot->eAction != BGSCameraShot::kActionUnknown1)
            {
                float fCutTime = fDynamicCamIntroTime + pNextShot->fMaxTime;
                fDynamicCamCutTime = fCutTime < 0.0f ? 0.0f : fCutTime;
            }
            else
            {
                fDynamicCamCutTime = fDynamicCamIntroTime + fDynamicCamActionTime + fDynamicCamOutroTime;
            }

            if (pCameraList && pCamera == pCameraList->m_item)
                spCameraCommand->fActionExecuteDelay = fDynamicCamIntroTime;
        }
    }
}
}   // namespace f4m_140fed8a0
