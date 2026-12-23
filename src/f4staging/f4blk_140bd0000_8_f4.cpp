// src/f4staging/f4blk_140bd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTArray.h"
#include "Scaleform_GFx_Value.h"

// @f4 0x140bd8680
namespace f4m_140bd8680 {
class NiAVObject;
class TaskQueueInterface;
class VatsEffectTarget;

// src: PC_PDB_2019 NiPointer<T>
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pOld = m_pObject;
        T* pNew = arPtr.m_pObject;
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 TESObjectREFR (TESForm at +0x0, BSHandleRefObject at +0x20; slot 140 at +0x460 is Get3D)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460); src: PC_PDB_2019 0x140405e50
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 TaskQueueInterface
class TaskQueueInterface
{
public:
    void QueueVATSEffectDisable();   // 0x140d5e2c0
    void QueueVATSEffectHighlight(const BSTSmartPointer<VatsEffectTarget>& aspTarget, const NiPointer<NiAVObject>& asp3D);   // 0x140d5e100
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface::pInstance

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);   // 0x1412be320
}

// Scaleform::GFx::Value::ObjectInterface::ObjectRelease (0x1420b9c80); ObjectInterface is forward-declared in Scaleform_GFx_Value.h
extern void FUN_1420b9c80(Scaleform::GFx::Value::ObjectInterface* apThis, Scaleform::GFx::Value* apVal, void* apObj);

// src: PC_PDB_2019 BSGFxObject
class BSGFxObject : public Scaleform::GFx::Value
{
public:
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);   // 0x1420f0a60
};

// src: PC_PDB_2019 BSTArray<T, BSTArrayHeapAllocator> and BSTSmallArray<T, N>
namespace VATSMenuContainers
{
    template <class T>
    class HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    public:
        T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    };

    template <class T, unsigned int N>
    class SmallArray
    {
    public:
        T* QBuffer() { return (uiCapacity & 0x80000000) ? reinterpret_cast<T*>(&pHeapBuffer) : pHeapBuffer; }
        T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }

        unsigned int uiCapacity;    // 0x00
        union
        {
            T* pHeapBuffer;         // 0x08
            char cLocalBuffer[N * sizeof(T)];
        };
        unsigned int size;          // 0x08 + N * sizeof(T)
    };
}

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 VATSMenuPrivate::TargetHeading
    struct TargetHeading
    {
        unsigned int uiTargetIndex;   // 0x00
        float fHeading;               // 0x04
    };

    // src: PC_PDB_2019 VATSMenuPrivate::PartInfo (0x38 bytes)
    struct PartInfo
    {
        void* pPart;                                          // 0x00
        NiPointer<NiAVObject> spPartObj;                      // 0x08
        BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget; // 0x10
        unsigned int OcclusionResults[2];                     // 0x18
        void* hPartRaycast;                                   // 0x20
        float fPercentVisible;                                // 0x28
        float fChanceToHit;                                   // 0x2c
        float fChanceToHitMod;                                // 0x30
        bool bChanceUIDirty;                                  // 0x34
    };

    // src: PC_PDB_2019 VATSMenuPrivate::VatsMenuObj (fields read by SelectPart and GetCurrentTarget)
    class VatsMenuObj
    {
    public:
        // src: PC_PDB_2019 VATSMenuPrivate::VatsMenuObj::FXPartInfo
        class FXPartInfo
        {
        public:
            void SetSelected(bool abSelected);   // 0x140be87a0
        };

        virtual ~VatsMenuObj();

        void SelectPart(unsigned int auiPartIndex);

    private:
        bool GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget);   // 0x140bdb7a0
        void RefreshActions(bool abUpdate);                            // 0x140bdd3e0

    public:
        BSGFxObject kRootObject;                                             // 0x008 (BSGFxShaderFXTarget subobject)
        unsigned char kBaseAndCameraStorage[0x220 - 0x28];                   // 0x028..0x220
        VATSMenuContainers::HeapArray<NiPointer<TESObjectREFR> > TargetsA;   // 0x220
        VATSMenuContainers::HeapArray<TargetHeading> TargetsByHeadingA;      // 0x238
        unsigned char kBodyPartTargetableA[0x280 - 0x250];                   // 0x250..0x280
        VATSMenuContainers::SmallArray<FXPartInfo*, 16> FXPartsA;            // 0x280 (size at 0x308)
        VATSMenuContainers::SmallArray<PartInfo, 16> TargetBodyPartsA;       // 0x310 (size at 0x698)
        unsigned char kQueuedActions[0x1230 - 0x6a0];                        // 0x6a0..0x1230
        unsigned int uiHeadingTargetIndex;                                   // 0x1230
        unsigned int uiSelectedPartIndex;                                    // 0x1234
        unsigned char kStateAndTimers[0x15ce - 0x1238];                      // 0x1238..0x15ce
        bool bCameraFocusedOnPart;                                           // 0x15ce
    };

    static inline bool IsManagedGFxValue(const Scaleform::GFx::Value& arVal)
    {
        return (arVal.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
    }

    // src: PC_PDB_2019 0x140bd8680
    void VatsMenuObj::SelectPart(unsigned int auiPartIndex)
    {
        NiPointer<TESObjectREFR> spcurrentTarget;
        NiPointer<NiAVObject> sptarget3D;
        if (GetCurrentTarget(spcurrentTarget))
            sptarget3D = spcurrentTarget->Get3D();

        bCameraFocusedOnPart = false;
        if (auiPartIndex < TargetBodyPartsA.size && uiSelectedPartIndex != auiPartIndex)
        {
            DAT_145ac64f0->QueueVATSEffectDisable();
            if (uiSelectedPartIndex < FXPartsA.size)
                FXPartsA[uiSelectedPartIndex]->SetSelected(false);
            uiSelectedPartIndex = auiPartIndex;
            if (auiPartIndex < FXPartsA.size)
                FXPartsA[auiPartIndex]->SetSelected(true);
            DAT_145ac64f0->QueueVATSEffectHighlight(TargetBodyPartsA[uiSelectedPartIndex].spVatsEffectTarget, sptarget3D);
            UIUtils::PlayMenuSound("UIVATSSelectPart");
            RefreshActions(true);

            Scaleform::GFx::Value selectedPartIndex;
            selectedPartIndex.pObjectInterface = 0;
            selectedPartIndex.Type = Scaleform::GFx::Value::VT_UInt;
            selectedPartIndex.mValue.UIValue = uiSelectedPartIndex;
            kRootObject.Invoke("SetSelectedPart", 0, &selectedPartIndex, 1);
            if (IsManagedGFxValue(selectedPartIndex))
            {
                FUN_1420b9c80(selectedPartIndex.pObjectInterface, &selectedPartIndex, selectedPartIndex.mValue.pData);
                selectedPartIndex.pObjectInterface = 0;
            }
            selectedPartIndex.Type = Scaleform::GFx::Value::VT_Undefined;
        }
    }

    // src: PC_PDB_2019 0x140bdb7a0
    // @f4-second-body 0x140bdb7a0
    bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget)
    {
        if (uiHeadingTargetIndex < TargetsByHeadingA.size)
            arspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
        else
            arspTarget = 0;
        return arspTarget != 0;
    }
}
}   // namespace f4m_140bd8680
