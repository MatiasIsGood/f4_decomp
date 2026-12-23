#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"

class NiAVObject;
class NiNode;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSArtObject;
class BGSArtObjectCloneTask;
class HandleManager;
class ReferenceEffectController;
class TESBoundObject;

// src: PC_PDB_2019 class layouts and virtual calls through the primary bases.

#include "BSHandleRefObject.h"

class TESForm
{
  public:
    virtual ~TESForm();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    uint64_t unk08;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char unk1b;
    unsigned int unk1c;
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
  public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool ab3D) const;
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    uint64_t unkf8;
    uint64_t unk100;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    unsigned int unk10c;
};

class Actor : public TESObjectREFR
{
  public:
    bool IsKnockedOut() const;
};

class NiBound
{
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiRefObject
{
  public:
    virtual ~NiAVObject();
    virtual void unknown010();
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>
{
  public:
    class Entry
    {
      public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

template <class TObject, class THandleManager> class BSPointerHandleManagerInterface
{
  public:
    typedef TObject ObjectType;
    // Clear the input handle if the table entry is stale.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5>>& arHandle,
                                NiPointer<TObject>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<TObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
  public:
    BSPointerHandleSmartPointer(
        BSPointerHandle<typename TManagerInterface::ObjectType, BSUntypedPointerHandle<21, 5>>& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
};

template <class TElement> class NiTArray
{
  public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    TElement& operator[](unsigned int auiIndex) { return m_pBase[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return m_pBase[auiIndex]; }
    TElement* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
  public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_kChildren[auiIndex]; }
    NiAVObject* GetAtChecked(unsigned int auiIndex) const
    {
        return GetArrayCount() <= auiIndex ? 0 : GetAt(auiIndex);
    }
    NiTArray<NiPointer<NiAVObject>> m_kChildren;
};

class ReferenceEffectController
{
  public:
    virtual ~ReferenceEffectController();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual const NiPoint3& GetSourcePosition() const;
    virtual bool GetUseSourcePosition() const;
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual bool EffectAttachesToCamera() const;
    virtual bool EffectRotatesWithCamera() const;
};

class RefAttachTechniqueInput
{
  public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class BGSLoadGameSubBuffer
{
  public:
    uint64_t unk00;
};

class BSUtilities
{
  public:
    static void GetRotationZToVectorTranspose(const NiPoint3A& kVector, NiMatrix3& kRotation);
};

namespace BSVisit
{
enum BSVisitControl
{
    kVisitContinue
};
BSVisitControl FUN_140c76a10(NiAVObject* pkObject, void* kFunctor);
} // namespace BSVisit

namespace
{
struct SetAlwaysDrawFunctor
{
};
} // namespace

class ReferenceEffect
{
  public:
    virtual ~ReferenceEffect();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void UpdateParentCell(NiAVObject* pkObject);
    virtual void UpdatePosition();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    static void GetAimVectorEndpoint(TESObjectREFR* pkReference, NiPoint3& kPoint);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ReferenceEffectController* pController;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hAimAtTarget;
    uint64_t unk40;
};

class ModelReferenceEffect : public ReferenceEffect
{
  public:
    virtual void UpdateParentCell(NiAVObject* pkObject);
    virtual void UpdatePosition();
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;

  protected:
    // Q14: inline reads of the flag bits
    bool QDisabled() const { return (uiFlags & 1) != 0; }
    bool QThirdPerson() const { return (uiFlags >> 1) & 1; }
    void SwitchFirstThirdPerson();
};

// TESObjectREFR::pPlayerRefr (static)
extern TESObjectREFR* DAT_1459d6fd0;
extern NiPointer<NiNode> DAT_145aa4358;
extern float DAT_142d30a60;
namespace DirectX
{
struct XMVECTORF32
{
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMIdentityR3;
} // namespace DirectX

// Read and write the four aligned lanes of a rotation column.
static __m128 LoadRow(const NiPoint4& kRow)
{
    return *reinterpret_cast<const __m128*>(&kRow);
}

static void StoreRow(__m128 kRow, NiPoint4& kDest)
{
    *reinterpret_cast<__m128*>(&kDest) = kRow;
}

// src: PC_PDB_2019 0x140c74e90
void ModelReferenceEffect::UpdatePosition()
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> ptargethandle(hTarget);
    NiPoint3 ptfrom;
    NiMatrix3 rot;
    NiPoint3 ptto;
    NiMatrix3 inv;
    if (ptargethandle)
    {
        if (ptargethandle == DAT_1459d6fd0)
        {
            bool bThirdPersonVisible = ptargethandle->Is3rdPersonVisible();
            if (bThirdPersonVisible != QThirdPerson())
                SwitchFirstThirdPerson();
            if (bThirdPersonVisible)
                uiFlags |= 2;
            else
                uiFlags &= ~2;
        }
        if (!QDisabled())
        {
            NiAVObject* pkTarget3D = ptargethandle->Get3D(!QThirdPerson());
            Actor* pkTargetActor = ptargethandle->cFormType == 0x41
                                       ? static_cast<Actor*>(static_cast<TESObjectREFR*>(ptargethandle))
                                       : 0;
            UpdateParentCell(spArtObject3D);
            if (pkTarget3D)
            {
                NiPoint3 kSourcePoint; // Q14: keep the source point separate from the two aim endpoints.
                bool bUseAimLocation = false;
                if (pkTargetActor && (ptargethandle->IsDead(false) || pkTargetActor->IsKnockedOut()))
                {
                    bUseAimLocation = true;
                    NiNode* pkNode = pkTarget3D->IsNode();
                    if (pkNode && pkNode->GetArrayCount() > 0)
                    {
                        NiAVObject* pkChild = pkNode->GetAt(0);
                        if (pkChild)
                        {
                            pkNode = pkChild->IsNode();
                            if (pkNode && pkNode->GetArrayCount() > 0)
                            {
                                pkChild = pkNode->GetAt(0);
                                if (pkChild)
                                {
                                    pkNode = pkChild->IsNode();
                                    if (pkNode && NiPoint3::ZERO != pkNode->m_kLocal.m_Translate)
                                        bUseAimLocation = false;
                                }
                            }
                        }
                    }
                    kSourcePoint = pkTarget3D->m_kWorld.m_Translate;
                    if (bUseAimLocation)
                        kSourcePoint.z += DAT_142d30a60;
                }
                else
                {
                    if (pController && pController->GetUseSourcePosition())
                    {
                        kSourcePoint = pController->GetSourcePosition();
                    }
                    else
                    {
                        if (ptargethandle->data.pObjectReference &&
                            ptargethandle->data.pObjectReference->cFormType == 0x20)
                        {
                            kSourcePoint.x = pkTarget3D->m_kWorldBound.m_kCenter.x;
                            kSourcePoint.y = pkTarget3D->m_kWorldBound.m_kCenter.y;
                        }
                        else
                        {
                            kSourcePoint.x = pkTarget3D->m_kWorld.m_Translate.x;
                            kSourcePoint.y = pkTarget3D->m_kWorld.m_Translate.y;
                        }
                        kSourcePoint.z = pkTarget3D->m_kWorld.m_Translate.z;
                    }
                }
                if (spArtObject3D)
                {
                    spArtObject3D->m_kLocal.m_Translate = kSourcePoint;
                    spArtObject3D->m_kLocal.m_Rotate = pkTarget3D->m_kLocal.m_Rotate;
                }
            }
        }
    }
    if (spArtObject3D && spArtObject3D->m_pkParent)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>> spaimAtTarget(
            hAimAtTarget);
        if (spaimAtTarget)
        {
            ReferenceEffect::GetAimVectorEndpoint(ptargethandle, ptfrom);
            ReferenceEffect::GetAimVectorEndpoint(spaimAtTarget, ptto);
            BSUtilities::GetRotationZToVectorTranspose(ptto - ptfrom, rot);
            if (!spArtObject3D->m_pkParent->m_kWorld.m_Rotate.Inverse(inv))
            {
                __m128 kZero = _mm_setzero_ps();
                StoreRow(kZero, inv.m_pEntry[0]);
                StoreRow(kZero, inv.m_pEntry[1]);
                StoreRow(kZero, inv.m_pEntry[2]);
            }
            {
                // Q14: expand the product by columns and keep the Y terms separate.
                __m128 m0 = _mm_load_ps(rot.m_pEntry[0].m_pt);
                __m128 r0 = LoadRow(inv.m_pEntry[0]);
                __m128 r2 = *reinterpret_cast<const __m128*>(&inv.m_pEntry[2]);
                __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
                __m128 m1 = _mm_load_ps(rot.m_pEntry[1].m_pt);
                y0 = _mm_mul_ps(y0, _mm_load_ps(inv.m_pEntry[1].m_pt));
                NiMatrix3 kResult;
                _mm_store_ps(kResult.m_pEntry[0].m_pt,
                             _mm_add_ps(_mm_add_ps(y0, _mm_mul_ps(_mm_shuffle_ps(m0, m0, 0x00), r0)),
                                        _mm_mul_ps(_mm_shuffle_ps(m0, m0, 0xaa), r2)));
                __m128 m2 = _mm_load_ps(rot.m_pEntry[2].m_pt);
                __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x00), r0);
                __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x55), _mm_load_ps(inv.m_pEntry[1].m_pt));
                _mm_store_ps(kResult.m_pEntry[1].m_pt,
                             _mm_add_ps(_mm_add_ps(y1, x1), _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0xaa), r2)));
                __m128 y2 = _mm_shuffle_ps(m2, m2, 0x55);
                y2 = _mm_mul_ps(y2, _mm_load_ps(inv.m_pEntry[1].m_pt));
                _mm_store_ps(kResult.m_pEntry[2].m_pt,
                             _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(m2, m2, 0x00), r0), y2),
                                        _mm_mul_ps(_mm_shuffle_ps(m2, m2, 0xaa), r2)));
                spArtObject3D->m_kLocal.m_Rotate = kResult;
            }
        }
        else if (pController && pController->EffectAttachesToCamera())
        {
            NiAVObject* pkParent = spArtObject3D->m_pkParent;
            NiMatrix3 inv;
            // Q14: transpose the parent rotation in two shuffle stages.
            const NiMatrix3& parentRotation = pkParent->m_kWorld.m_Rotate;
            __m128 kRow0 = LoadRow(parentRotation.m_pEntry[0]);
            __m128 kRow1 = LoadRow(parentRotation.m_pEntry[1]);
            __m128 kRow2 = LoadRow(parentRotation.m_pEntry[2]);
            __m128 kTemp1 = _mm_shuffle_ps(kRow0, kRow1, 0x44);
            __m128 kTemp3 = _mm_shuffle_ps(kRow0, kRow1, 0xEE);
            __m128 kTemp2 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, 0x44);
            __m128 kTemp4 = _mm_shuffle_ps(kRow2, DirectX::g_XMIdentityR3, 0xEE);
            StoreRow(_mm_shuffle_ps(kTemp1, kTemp2, 0x88), inv.m_pEntry[0]);
            StoreRow(_mm_shuffle_ps(kTemp1, kTemp2, 0xDD), inv.m_pEntry[1]);
            StoreRow(_mm_shuffle_ps(kTemp3, kTemp4, 0x88), inv.m_pEntry[2]);
            spArtObject3D->m_kLocal.m_Translate =
                inv * (DAT_145aa4358->GetAtChecked(0)->m_kWorld.m_Translate - pkParent->m_kWorld.m_Translate);
            if (pController->EffectRotatesWithCamera())
            {
                // Q14: read the last camera column by reference and keep the X and Z products separate.
                const NiMatrix3& cameraRotation = DAT_145aa4358->GetAtChecked(0)->m_kWorld.m_Rotate;
                __m128 m0 = LoadRow(cameraRotation.m_pEntry[0]);
                __m128 r0 = _mm_load_ps(inv.m_pEntry[0].m_pt);
                __m128 r2 = *reinterpret_cast<const __m128*>(&inv.m_pEntry[2]);
                __m128 x0 = _mm_shuffle_ps(m0, m0, 0x00);
                __m128 y0 = _mm_shuffle_ps(m0, m0, 0x55);
                __m128 z0 = _mm_shuffle_ps(m0, m0, 0xaa);
                __m128 m1 = _mm_load_ps(cameraRotation.m_pEntry[1].m_pt);
                x0 = _mm_mul_ps(x0, r0);
                y0 = _mm_mul_ps(y0, LoadRow(inv.m_pEntry[1]));
                z0 = _mm_mul_ps(z0, r2);
                NiMatrix3 kResult;
                _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(y0, x0), z0));
                __m128 z1 = _mm_shuffle_ps(m1, m1, 0xaa);
                const __m128& m2 = *reinterpret_cast<const __m128*>(&cameraRotation.m_pEntry[2]);
                __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x00), r0);
                z1 = _mm_mul_ps(z1, r2);
                _mm_store_ps(
                    kResult.m_pEntry[1].m_pt,
                    _mm_add_ps(_mm_add_ps(x1, _mm_mul_ps(_mm_shuffle_ps(m1, m1, 0x55), LoadRow(inv.m_pEntry[1]))),
                               z1));
                __m128 y2 = _mm_shuffle_ps(m2, m2, 0x55);
                __m128 z2 = _mm_shuffle_ps(m2, m2, 0xaa);
                __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(m2, m2, 0x00), r0);
                y2 = _mm_mul_ps(y2, LoadRow(inv.m_pEntry[1]));
                z2 = _mm_mul_ps(z2, r2);
                _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y2, x2), z2));
                inv = kResult;
            }
            spArtObject3D->m_kLocal.m_Rotate = inv;
            SetAlwaysDrawFunctor functor;
            BSVisit::FUN_140c76a10(spArtObject3D, &functor);
        }
    }
}
