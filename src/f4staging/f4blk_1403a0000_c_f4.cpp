// src/f4staging/f4blk_1403a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1403ac3c0
namespace f4m_1403ac3c0 {
// addr: 0x1403ac3c0
// src: public symbol, PC_PDB_2019 0x1403ac3c0

struct ScopedMemoryContext_1403ac3c0 { uint32_t uiPrevious; ScopedMemoryContext_1403ac3c0(uint32_t auiContext) throw() : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; } ~ScopedMemoryContext_1403ac3c0() throw() { DAT_146a8c9c0 = uiPrevious; } };

extern SettingT<INIPrefSettingCollection> iMaxDesiredParticles;

class JobList_1403ac3c0 {
public:
    void FUN_141b503d0(void (*apFunction)(void*), void* apData, const char* apName);

    void* pJob;
};

class ParticleOwner_1403ac3c0 {
public:
    void* pUnknown000[37];
    void** ppEntries;
    unsigned short usMaxSize;
    unsigned short usSize;
};

template <class T>
class NiPointer_1403ac3c0 {
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

extern NiPointer_1403ac3c0<ParticleOwner_1403ac3c0> DAT_14609a030;

void FUN_141bb70a0(unsigned int auiMaxDesiredParticles);
void FUN_1403c7b90(void* apData);

void FUN_1403ac3c0(JobList_1403ac3c0* apJobList) {
    ScopedMemoryContext_1403ac3c0 kContext(0x67);
    FUN_141bb70a0(iMaxDesiredParticles.uValue.u);
    const unsigned int uiCount = DAT_14609a030->usSize;
    for (unsigned int i = 0; i < uiCount; ++i) {
        if (DAT_14609a030->ppEntries[i]) {
            apJobList->FUN_141b503d0(FUN_1403c7b90, reinterpret_cast<void*>(static_cast<uintptr_t>(i)), nullptr);
        }
    }
}
}   // namespace f4m_1403ac3c0

// @f4 0x1403ac500
namespace f4m_1403ac500 {
class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle {};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

namespace BSJobs
{
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
};
}

class NiAVObject
{
public:
    uint8_t unk000[0x108];
    uint64_t m_uFlags;   // 108
    bool GetBit3() const { return ((m_uFlags >> 3) & 1) != 0; }
};

struct RunAnimationsParams
{
    float fDeltaTime;
    float fElapsedTime;
    BSJobs::JobList* pAnimJobList;
    BSJobs::JobList* pPostRenderJobList;
};

namespace CELLJobs
{
unsigned int AddJobData(float afTime, BSPointerHandle<TESObjectREFR> aRef, NiAVObject* ap3D, bool abForceTransUpdate);
void SceneGraphUpdateJob(void* apData);
void PostRenderUpdateJob(void* apData);
void Queue3D(NiAVObject* ap3D, const RunAnimationsParams& arParams, bool abForceTransUpdate);
}

// Scoped thread memory context: saves the thread's context, sets a new one, restores it on exit.
struct MemContextScope
{
    MemContextScope(uint32_t auiContext) { uiOld = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
    ~MemContextScope() { DAT_146a8c9c0 = uiOld; }
    uint32_t uiOld;
};

// src: PC_PDB_2019 0x1403ac500
void CELLJobs::Queue3D(NiAVObject* ap3D, const RunAnimationsParams& arParams, bool abForceTransUpdate)
{
    if (ap3D && ap3D->GetBit3())
    {
        MemContextScope kScope(0x67);
        unsigned int uiIndex = AddJobData(arParams.fElapsedTime, DAT_1438cce04, ap3D, abForceTransUpdate);
        arParams.pAnimJobList->AddJob(SceneGraphUpdateJob, (void*)(uintptr_t)uiIndex, 0);
        arParams.pPostRenderJobList->AddJob(PostRenderUpdateJob, (void*)(uintptr_t)uiIndex, 0);
    }
}
}   // namespace f4m_1403ac500

// @f4 0x1403ac9c0
namespace f4m_1403ac9c0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class TESObjectREFR;
class NiObjectNET;

// A scene graph object, reference counted.  src: PC_PDB_2019 (NiRefObject layout)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// Holds a reference to a NiAVObject.  src: PC_PDB_2019 (NiPointer)
class Unknown1403ac9c0Ptr {
public:
    Unknown1403ac9c0Ptr(NiAVObject* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    Unknown1403ac9c0Ptr(const Unknown1403ac9c0Ptr& other) : m_pObject(other.m_pObject)
    {
        NiAVObject* held = other.m_pObject;
        if (held) {
            held->IncRefCount();
        }
        m_pObject = held;
    }
    ~Unknown1403ac9c0Ptr()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiAVObject* m_pObject;
};

// The flags of a model's BSX extra data.  src: PC_PDB_2019 (NiExtraData, NiIntegerExtraData, BSXFlags layouts)
class BSXFlags {
public:
    virtual ~BSXFlags();

    static BSXFlags* Find(NiObjectNET* apObject);

    uint32_t m_uiRefCount;
    const char* m_kName;
    uint32_t m_iValue;
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iBits(other.iBits) {}

    uint32_t iBits;
};

// A typed handle.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

namespace CELLJobs {

// A reference whose 3D is updated by the animated-reference jobs.  src: PC_PDB_2019 (CELLJobs::AnimatedRefJobData)
struct AnimatedRefJobData {
    AnimatedRefJobData(float afTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransformUpdates)
        : sp3D(ap3D), hRef(aHandle), fTime(afTime), uiFlags(0), bAllowTransformUpdates(abAllowTransformUpdates)
    {
        if (!bAllowTransformUpdates) {
            BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(ap3D));
            bAllowTransformUpdates = pFlags && (static_cast<uint8_t>(pFlags->m_iValue >> 8) & 1);
        }
    }

    Unknown1403ac9c0Ptr sp3D;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTime;
    uint32_t uiFlags;
    bool bAllowTransformUpdates;
};

uint32_t AddJobData(float aElapsedTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransUpdate);

}

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1403ac9c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<CELLJobs::AnimatedRefJobData> on the heap allocator.
class Unknown1403ac9c0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    CELLJobs::AnimatedRefJobData& operator[](uint32_t index) { return static_cast<CELLJobs::AnimatedRefJobData*>(data)[index]; }
};

// The data of the animated-reference jobs.
extern Unknown1403ac9c0Array DAT_1459d6d28;

// Queues a reference's 3D for the animated-reference jobs; returns its index.
// src: PC_PDB_2019 0x1403ac9c0
uint32_t CELLJobs::AddJobData(float aElapsedTime, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, NiAVObject* ap3D, bool abAllowTransUpdate)
{
    AnimatedRefJobData data(aElapsedTime, aHandle, ap3D, abAllowTransUpdate);
    Unknown1403ac9c0Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &DAT_1459d6d28;
    uint32_t index = DAT_1459d6d28.BSTArrayBase::AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_1459d6d28.capacity, sizeof(AnimatedRefJobData));
    functor.vtable = DAT_142c496c8;
    new (&DAT_1459d6d28[index]) AnimatedRefJobData(data);
    return index;
}
}   // namespace f4m_1403ac9c0
