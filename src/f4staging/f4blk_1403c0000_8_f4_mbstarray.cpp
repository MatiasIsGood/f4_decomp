// src/f4staging/f4blk_1403c0000_8_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>

// @f4 0x1403c8140
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403c8140 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectLIGH;
class NiLight;
class BSLight;

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the base object at 0xe0)
class TESObjectREFR
{
public:
    bool GetLight(struct REFR_LIGHT& arLight) const;
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xe0 - 0x30];
    TESObjectLIGH* pObjectReference;      // 0xe0: data.objectReference
};

// src: PC_PDB_2019 (NiLight, BSLight: reference counted Gamebryo objects)
class NiLight : public NiRefObject
{
};

class BSLight : public NiRefObject
{
};

// src: PC_PDB_2019 (REFR_LIGHT: the reference's light, its renderer light and a fade; field names assumed)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;     // 0x00
    NiPointer<BSLight> spBSLight;   // 0x08
    float fFade;                    // 0x10
};

// src: PC_PDB_2019 (TESObjectLIGH::Update)
class TESObjectLIGH
{
public:
    void Update(const REFR_LIGHT& arLight, TESObjectREFR* apRef, float afDelta);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace CELLJobs
{
    // A flickering light to update (24 bytes; field names assumed).
    struct FlickeringLightData
    {
        void* pLight;
        BSPointerHandle<TESObjectREFR> hLight;   // 0x08
        float fPhase;                            // 0x0c
        float fIntensity;                        // 0x10
        bool bAffectsShadows;                    // 0x14
    };

    void FlickerngLightJob(void* apData);
}

extern BSTArray<CELLJobs::FlickeringLightData> DAT_1459d6d28;   // the flickering lights to update this frame
extern float DAT_145b5b6d0;                                      // this frame's time step

namespace CELLJobs
{
    // Updates one queued flickering light (the job's data is the light's index).
    // src: PC_PDB_2019 0x1403c8140
    void FlickerngLightJob(void* apData)
    {
        FlickeringLightData& kData = static_cast<FlickeringLightData*>(DAT_1459d6d28.data)[static_cast<uint32_t>(reinterpret_cast<uint64_t>(apData))];
        NiPointer<TESObjectREFR> spLight;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(kData.hLight, spLight);
        if (spLight)
        {
            TESObjectLIGH* pBase = spLight->pObjectReference;
            REFR_LIGHT kLight;
            if (pBase && spLight->GetLight(kLight))
                pBase->Update(kLight, spLight, DAT_145b5b6d0);
        }
    }
}
}   // namespace f4m_1403c8140
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403c8230
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403c8230 {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR;
class NiObjectNET;

// src: PC_PDB_2019 (BSXFlags: the flags at 0x18)
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);
    bool IsSet(unsigned int auiFlag) const { return (uiFlags >> auiFlag) & 1; }

    char cExtraData[0x18];
    unsigned int uiFlags;   // 0x18
};

namespace BSJobs
{
    // src: PC_PDB_2019 (BSJobs::JobList::AddJob)
    class JobList
    {
    public:
        void AddJob(void (*apJob)(void*), void* apData, const char* apName);
    };
}

// src: PC_PDB_2019 (RunAnimationsParams, 24 bytes)
struct RunAnimationsParams
{
    float fDeltaTime;                     // 0x00
    float fElapsedTime;                   // 0x04
    BSJobs::JobList* pAnimJobList;        // 0x08
    BSJobs::JobList* pPostRenderJobList;  // 0x10
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

namespace CELLJobs
{
    // A flickering light to update (24 bytes; field names assumed).
    struct FlickeringLightData
    {
        FlickeringLightData(BSPointerHandle<TESObjectREFR> ahLight, bool abAffectsShadows)
            : pLight(0), hLight(ahLight), fPhase(0.0f), fIntensity(0.0f), bAffectsShadows(abAffectsShadows) {}

        void* pLight;
        BSPointerHandle<TESObjectREFR> hLight;   // 0x08
        float fPhase;                            // 0x0c
        float fIntensity;                        // 0x10
        bool bAffectsShadows;                    // 0x14
    };

    void FlickerngLightJob(void* apData);
    void QueueFlickeringLight(BSPointerHandle<TESObjectREFR> aHandle, const RunAnimationsParams& arParams);
}

extern BSTArray<CELLJobs::FlickeringLightData> DAT_1459d6d28;   // the flickering lights to update this frame

namespace CELLJobs
{
    // Adds a light to this frame's flickering lights and queues its post-render job (the job gets the light's index).
    // src: PC_PDB_2019 0x1403c8230
    void QueueFlickeringLight(BSPointerHandle<TESObjectREFR> aHandle, const RunAnimationsParams& arParams)
    {
        ScopedMemoryContext kContext(0x67);
        const BSPointerHandle<TESObjectREFR> hLight = aHandle;
        BSXFlags* pFlags = BSXFlags::Find(0);
        const bool bAffectsShadows = pFlags && pFlags->IsSet(8);
        const uint32_t uiIndex = DAT_1459d6d28.AddUninitialized();
        new (&static_cast<FlickeringLightData*>(DAT_1459d6d28.data)[uiIndex]) FlickeringLightData(hLight, bAffectsShadows);
        arParams.pPostRenderJobList->AddJob(FlickerngLightJob, reinterpret_cast<void*>(static_cast<uint64_t>(uiIndex)), 0);
    }
}
}   // namespace f4m_1403c8230
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
