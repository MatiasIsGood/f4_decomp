// src/f4staging/f4blk_140c70000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <new>
#include <stdlib.h>

// @f4 0x140c75f20
namespace f4m_140c75f20 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


class NiAVObject;
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual008(); virtual void UnknownVirtual010(); virtual void UnknownVirtual018(); virtual void UnknownVirtual020();
    virtual void UnknownVirtual028(); virtual void UnknownVirtual030(); virtual void UnknownVirtual038(); virtual void UnknownVirtual040();
    virtual void UnknownVirtual048(); virtual void UnknownVirtual050(); virtual void UnknownVirtual058(); virtual void UnknownVirtual060();
    virtual void UnknownVirtual068(); virtual void UnknownVirtual070(); virtual void UnknownVirtual078(); virtual void UnknownVirtual080();
    virtual void UnknownVirtual088(); virtual void UnknownVirtual090(); virtual void UnknownVirtual098(); virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8(); virtual void UnknownVirtual0B0(); virtual void UnknownVirtual0B8(); virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(); virtual void UnknownVirtual0D0(); virtual void UnknownVirtual0D8(); virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8(); virtual void UnknownVirtual0F0(); virtual void UnknownVirtual0F8(); virtual void UnknownVirtual100();
    virtual void UnknownVirtual108(); virtual void UnknownVirtual110(); virtual void UnknownVirtual118(); virtual void UnknownVirtual120();
    virtual void UnknownVirtual128(); virtual void UnknownVirtual130(); virtual void UnknownVirtual138(); virtual void UnknownVirtual140();
    virtual void UnknownVirtual148(); virtual void UnknownVirtual150(); virtual void UnknownVirtual158(); virtual void UnknownVirtual160();
    virtual void UnknownVirtual168(); virtual void UnknownVirtual170(); virtual void UnknownVirtual178(); virtual void UnknownVirtual180();
    virtual void UnknownVirtual188(); virtual void UnknownVirtual190(); virtual void UnknownVirtual198(); virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8(); virtual void UnknownVirtual1B0(); virtual void UnknownVirtual1B8(); virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8(); virtual void UnknownVirtual1D0(); virtual void UnknownVirtual1D8(); virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(); virtual void UnknownVirtual1F0(); virtual void UnknownVirtual1F8(); virtual void UnknownVirtual200();
    virtual void UnknownVirtual208(); virtual void UnknownVirtual210(); virtual void UnknownVirtual218(); virtual void UnknownVirtual220();
    virtual void UnknownVirtual228(); virtual void UnknownVirtual230(); virtual void UnknownVirtual238(); virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    // Unused placeholder slots: they only keep the later slots at their real offsets.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420();
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);   // guess: parameter name
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);   // guess: parameter names
    virtual bool ShouldBackgroundClone() const;
    virtual void UnknownVirtual450();   // unused placeholder
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // guess: parameter name

};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};

class NiUpdateData
{
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiRefObject
{
public:
    void Update(NiUpdateData& arData);

    unsigned char ucUnknown10[0x5c];   // meaning unknown
    float fScale;                      // 0x6c  src: reasoned (local scale)
};

namespace BSUtilities
{
    void ProcessSelectiveUpdate(NiAVObject* apObject);
}
void FUN_141c93ad0(NiAVObject* apObject);   // BSUtilities::ProcessSelectiveUpdate
namespace BSUtilities
{
}

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class NiControllerSequence
{
public:
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                  NiControllerSequence* pkTimeSyncSeq, bool bTransition);   // guess: parameter names
    void SetPhase(float fPhase, bool bEaseIn);   // guess: parameter names
};

class NiObjectNET;

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
    void DeactivateAll(float fEaseOutTime);

    unsigned char ucUnknown00[0x10];   // meaning unknown
    unsigned short usFlags;            // 0x10  src: reasoned
};

class BGSArtObjectCloneTask
{
public:
    virtual ~BGSArtObjectCloneTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&iRefCount);
        if (lCount == 0)
            delete this;
        return lCount;
    }
    bool PollAvailableState() const;

    unsigned char ucUnknown08[0x28];   // meaning unknown
    long iRefCount;                    // 0x30  src: reasoned
    unsigned char ucUnknown34[0x8c];   // meaning unknown
    NiPointer<NiAVObject> spClone;     // 0xc0  src: reasoned
};

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual float GetScale() const;   // guess: name
    virtual void UnknownVirtual20(); virtual void UnknownVirtual28(); virtual void UnknownVirtual30(); virtual void UnknownVirtual38();
    virtual void UnknownVirtual40(); virtual void UnknownVirtual48(); virtual void UnknownVirtual50(); virtual void UnknownVirtual58();
    virtual void UnknownVirtual60(); virtual void UnknownVirtual68(); virtual void UnknownVirtual70(); virtual void UnknownVirtual78();
    virtual void UnknownVirtual80(); virtual void UnknownVirtual88(); virtual void UnknownVirtual90(); virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0(); virtual void UnknownVirtualA8(); virtual void UnknownVirtualB0(); virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0(); virtual void UnknownVirtualC8(); virtual void UnknownVirtualD0(); virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual bool IsReadyForAttach() const;   // guess: name
};

class ReferenceEffect : public NiRefObject
{
public:
    unsigned char ucUnknown10[0x10];   // meaning unknown
    float fAge;                        // 0x20  src: reasoned
    unsigned char ucUnknown24[0x0c];   // meaning unknown
    ReferenceEffectController* pController;   // 0x30  src: reasoned
    BSPointerHandle<TESObjectREFR> hTarget;   // 0x38  src: reasoned
    unsigned char ucUnknown3C[0x0c];   // meaning unknown
};

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_CRITICAL = 0 };   // guess: enumerator name

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    bool HasAnimationLoadingTask() const;
    bool IsAnimationLoadingComplete() const;
    bool CreateBackgroundSimpleManager(NiAVObject& arObject, IO_TASK_PRIORITY aePriority);
    bool FUN_14081dbb0(NiAVObject& arObject, bool abUnknown);   // SetAnimationGraphTargets   // IAnimationGraphManagerHolder member; guess: parameter name

    unsigned char ucUnknown08[0x10];   // meaning unknown
};

struct RefAttachTechniqueInput { unsigned char ucUnknown00[0x48]; };   // meaning unknown
struct BGSLoadGameSubBuffer { void* pBuffer; };   // guess: name
class BGSArtObject;

extern unsigned __int64 DAT_145b5b6d8;   // a millisecond timer, meaning unknown

// src: PC_PDB_2019 0x140c75f20
class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent>
{
protected:
    bool CheckArtReady();
private:
    void FinishArtReady();

    RefAttachTechniqueInput HitEffectArtData;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;
};

template <> NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject* apObject);

// src: PC_PDB_2019 0x140c75f20
// Function-level static name of the hit-effect sequence: guard word, object and its exit-time destructor.
extern unsigned int DAT_145a6aae8;
extern BSFixedString DAT_145a6aae0;
void FUN_142bd5890();

bool ModelReferenceEffect::CheckArtReady()
{
    bool bArtReady = (uiFlags >> 4) & 1;
    if (bArtReady)
        return true;

    bool bReady = !spCloneTask && spArtObject3D;
    if (spCloneTask && spCloneTask->PollAvailableState())
    {
        if (!HasAnimationLoadingTask())
        {
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            spArtObject3D = spCloneTask->spClone.m_pObject;
            if (spArtObject3D && sptarget && sptarget->Get3D())
            {
                if (pController)
                {
                    float fScale = pController->GetScale();
                    if (fScale != 1.0f)
                        spArtObject3D->fScale = fabsf(fScale);
                }
                if (!CreateBackgroundSimpleManager(*spArtObject3D, IO_TASK_PRIORITY_CRITICAL))
                {
                    FUN_141c93ad0(spArtObject3D);
                    NiUpdateData UpdateData = { DAT_145b5b6d8 * 0.001f, 0, 1, 0, 0 };
                    spArtObject3D->Update(UpdateData);
                    NiControllerManager* pManager =
                        NiControllerManager::GetNiControllerManager((NiObjectNET*)(NiAVObject*)spArtObject3D);
                    if (pManager)
                    {
                        if (!(DAT_145a6aae8 & 1))
                        {
                            DAT_145a6aae8 |= 1;
                            new (&DAT_145a6aae0) BSFixedString("SpecialIdle_HitEffect");
                            atexit(FUN_142bd5890);
                        }
                        NiControllerSequence* pSequence = pManager->GetSequenceByName(DAT_145a6aae0);
                        if (pSequence)
                        {
                            pManager->DeactivateAll(0.0f);
                            pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
                            pManager->usFlags |= 8;
                            if (fAge > 0.0f)
                                pSequence->SetPhase(fAge, false);
                        }
                    }
                    spCloneTask = 0;
                    bReady = true;
                }
            }
        }
        else if (IsAnimationLoadingComplete())
        {
            if (spArtObject3D)
            {
                FUN_14081dbb0(*spArtObject3D, true);
                bReady = true;
            }
            spCloneTask = 0;
        }
    }

    if (bReady && (!pController || pController->IsReadyForAttach()))
        FinishArtReady();
    else
        bReady = false;
    return bReady;
}
}   // namespace f4m_140c75f20
