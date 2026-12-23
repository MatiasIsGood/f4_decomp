// src/f4staging/f4blk_1401c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint4.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include <cstdint>

// @f4 0x1401c7c10
namespace f4m_1401c7c10 {
class NiRTTI;
class NiTimeController;
class NiExtraData;
class NiCollisionObject;
class NiNode;
class NiProperty;
class BSTextureSet;
class BSShaderData;
class TESNPC;
class NiTexture;
class BSGeometry;
class BSLightingShaderMaterialBase;
class BSLightingShaderProperty;
class HandleManager;

namespace BGSCharacterTint {
    class Entry;
}

namespace BSVisit {
    enum BSVisitControl
    {
        BS_CONTINUE = 0,
        BS_SKIP = 1,
        BS_STOP = 2
    };
}

template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arRhs)
    {
        T* pOld = m_pObject;
        T* pNew = arRhs.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias models link-time knowledge that GetSmartPointer does not retain &arSmartPointer
    static __declspec(noalias) bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointer);
};

class NiTexture : public NiRefObject
{
};

class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)
    virtual const NiNode* IsNodeConst() const;      // +0x18 (slot 3)
    virtual NiNode* IsNode();                       // +0x20 (slot 4)
    virtual void* IsSwitchNode();                   // +0x28 (slot 5)
    virtual void* IsFadeNode();                     // +0x30 (slot 6)
    virtual void* IsMultiBoundNode();               // +0x38 (slot 7)
    virtual BSGeometry* IsGeometry();               // +0x40 (slot 8)

    BSFixedString m_kName;                          // +0x10
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    NiNode* m_pkParent;                             // +0x28
    NiTransform m_kLocal;                           // +0x30
    NiTransform m_kWorld;                           // +0x70
    NiPoint4 m_kWorldBound;                         // +0xb0
    NiTransform m_kPreviousWorld;                   // +0xc0
    NiCollisionObject* m_spCollisionObject;         // +0x100
    uint64_t m_uFlags;                              // +0x108
    uint64_t uiUserData;                            // +0x110
    float fFadeAmount;                              // +0x118
    uint8_t eMultType;                              // +0x11c
    uint8_t cMeshLODFadingLevel;                    // +0x11d
    uint8_t ucCurrentMeshLODLevel;                  // +0x11e
    uint8_t ucPreviousMeshLODLevel;                 // +0x11f
};

class BSGeometry : public NiAVObject
{
public:
    NiPoint4 kModelBound;                           // +0x120
    NiProperty* spProperties[2];                    // +0x130
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class BSLightingShaderMaterialBase
{
public:
    void LoadTextureSet(const char* apTextureFile, BSTextureSet* apTextureSet, bool abUseTextureSet);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    NiPointer<NiTexture> spDiffuseTexture;          // +0x48
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    NiColorA kBodyTintColor;                        // +0xc0
};

class BSShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;          // +0x10 (slot 2)

    void SetFlag(unsigned int auiFlag, bool abSet);
    bool QFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) > 0; }

    BSFixedString m_kName;                          // +0x10
    NiTimeController* m_spControllers;              // +0x18
    NiExtraData* m_ppkExtra;                        // +0x20
    uint64_t unk28;                                 // +0x28
    uint64_t ulFlags;                               // +0x30
    uint64_t unk38, unk40, unk48, unk50;            // +0x38..+0x57
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void MakeValidForRendering(BSGeometry* apGeometry);
};

class BSShaderData
{
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty* apProperty);
};

class BGSTextureSet
{
public:
    BSTextureSet* GetAsShaderTextureSet();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    BSFixedString cMaterialName;                    // +0x78
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    BSShaderData MaterialData;                      // +0x170
};

class TESNPC
{
public:
    void CalculateBodyTintColor(
        NiColorA& arColor,
        BGSCharacterTint::Entry* apTintEntries,
        bool abTintMask,
        bool abBodyTint);
};

struct BIPOBJECT
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
    BGSTextureSet* pSkinTexture;                    // +0x28
    uint64_t unk30, unk38, unk40, unk48, unk50;
};

enum BIPED_OBJECT
{
    BO_NONE = -1
};

class DoAdjustSkinComplexion
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);

    BIPED_OBJECT eBipObj;                           // +0x0
    BIPOBJECT* pBipObj;                             // +0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;   // +0x10
};

extern "C" NiPointer<NiTexture> DAT_146542000;
extern "C" NiRTTI DAT_146721908;

TESNPC* FUN_1405b3770(TESNPC* apNPC);

// src: PC_PDB_2019 0x1401c7c10
BSVisit::BSVisitControl DoAdjustSkinComplexion::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    if (pGeometry)
    {
        NiProperty* pProp = pGeometry->spProperties[1];
        BSLightingShaderProperty* pLightingProperty =
            (pProp && reinterpret_cast<BSShaderProperty*>(pProp)->GetRTTI() == &DAT_146721908)
                ? reinterpret_cast<BSLightingShaderProperty*>(pProp)
                : 0;
        if (!pLightingProperty)
            return BSVisit::BS_CONTINUE;

        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);
        if (!spactorRef)
            return BSVisit::BS_CONTINUE;

        TESBoundObject* pBaseObject = spactorRef->data.pObjectReference;
        TESNPC* pRootFaceNPC = FUN_1405b3770(reinterpret_cast<TESNPC*>(pBaseObject));
        if (pLightingProperty->QFlag(21))
        {
            BSLightingShaderMaterialBase* pMaterial = pLightingProperty->pMaterial;
            pRootFaceNPC->CalculateBodyTintColor(pMaterial->kBodyTintColor, 0, false, false);
            if (eBipObj != BO_NONE)
            {
                BGSTextureSet* pSkinTexture = pBipObj[eBipObj].pSkinTexture;
                if (pSkinTexture)
                {
                    pMaterial->spDiffuseTexture = DAT_146542000;
                    pMaterial->LoadTextureSet(0, pSkinTexture->GetAsShaderTextureSet(), true);
                    if (pSkinTexture->cMaterialName.QLength())
                        pSkinTexture->MaterialData.ApplyWetnessMaterialData(pLightingProperty);
                    pLightingProperty->MakeValidForRendering(pGeometry);
                }
            }
        }
        else if (pLightingProperty->QFlag(10))
        {
            pLightingProperty->SetFlag(10, false);
            pLightingProperty->MakeValidForRendering(pGeometry);
        }
    }
    return BSVisit::BS_CONTINUE;
}
}   // namespace f4m_1401c7c10

// @f4 0x1401c7db0
namespace f4m_1401c7db0 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct Obj01c7db0 {
    void* ptr0;
    uint32_t cnt8;
    uint8_t b_c;
};

struct Inner18 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Arg2 {
    uint8_t unk00[0x18];
    Inner18* obj18;
    uint32_t unk20;
    uint32_t flags24;
};

extern void* FUN_140080680(void* sub, uint8_t key);

// src: PC_PDB_2019 0x1401c7db0
uint32_t fn_1401c7db0(Obj01c7db0* self, Arg2* a2) {
    if (a2->flags24 & 7) {
        uint8_t k = self->b_c;
        Inner18* o = a2->obj18;
        void* p;
        {
            ScopedReadLock guard(&o->lock20);
            p = FUN_140080680(o->sub8, k);
        }
        self->ptr0 = p;
        return 0;
    }
    self->cnt8++;
    return 1;
}
}   // namespace f4m_1401c7db0
