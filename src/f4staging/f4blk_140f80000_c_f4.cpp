// src/f4staging/f4blk_140f80000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140f8c8f0
namespace f4m_140f8c8f0 {
class TESObjectANIO;
class HandleManager;
class NiLight;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lRefCount == 0)
            DeleteThis();
        return lRefCount;
    }

    unsigned int m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class NiAVObject : public NiRefObject
{
};

class ShadowSceneNode
{
public:
    void RemoveLight(NiLight* apLight);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +08 in a class with a vtable
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement((long*)&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess

    BSTSmartPointer() : pPtr(0) {}
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();

    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& arspManager);
};

class BSAnimationGraphEvent;
class BSTAnimationGraphDataChannel;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot08();  // placeholder: not used here
    virtual void VirtualSlot10();  // placeholder: not used here
    virtual void VirtualSlot18();  // placeholder: not used here
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;  // +08 guess
    unsigned __int64 uiUnknown10;                                       // +10 meaning unknown
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

// Only the bases up to the animation graph holder are needed here.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class QueuedAnimationObject
{
public:
    virtual ~QueuedAnimationObject();

    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    unsigned __int64 uiUnknown08;  // +08 meaning unknown
    unsigned __int64 uiUnknown10;  // +10 meaning unknown
    unsigned __int64 uiUnknown18;  // +18 meaning unknown
    unsigned __int64 uiUnknown20;  // +20 meaning unknown
    unsigned __int64 uiUnknown28;  // +28 meaning unknown
    unsigned int uiRefCount;       // +30
};

class TaskQueueInterface
{
public:
    void QueueNodeDetach(NiAVObject* __restrict apNode);
};

extern ShadowSceneNode* DAT_146721b70;     // the main shadow scene node (guess)
extern TaskQueueInterface* DAT_145ac64f0;  // TaskQueueInterface singleton

// Stands in for the source's lambda (it captures the shadow scene node by reference): it removes every light
// in the scene graph from the shadow scene node.
struct RemoveSceneLights
{
    ShadowSceneNode*& rpShadowSceneNode;

    RemoveSceneLights(ShadowSceneNode*& arpShadowSceneNode) : rpShadowSceneNode(arpShadowSceneNode) {}
};

// BSVisit::TraverseScenegraphAVObjects instantiated for that lambda.
int FUN_140f8f000(NiAVObject* apObject, const RemoveSceneLights& arFunctor);

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;           // +1C
    TESObjectANIO* pTESAnimObject;                 // +20
    NiPointer<NiAVObject> spLoaded3D;              // +28
    NiPointer<QueuedAnimationObject> spQueuedAnimObj;  // +30
    unsigned __int64 BackupCheckOnRelease;         // +38
    bool bAttachVisible;                           // +40
    bool bLoadOnFinishLoadSave;                    // +41
};

// src: PC_PDB_2019 0x140f8c8f0
AnimationObject::~AnimationObject()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);

    if (spLoaded3D)
    {
        ShadowSceneNode* pssn = DAT_146721b70;
        if (pssn)
        {
            FUN_140f8f000(spLoaded3D, RemoveSceneLights(pssn));
        }
        DAT_145ac64f0->QueueNodeDetach(spLoaded3D);
    }

    BSTSmartPointer<BSAnimationGraphManager> spobjectAnimGraph;
    if (spref && GetAnimationGraphManager(spobjectAnimGraph))
    {
        BSTSmartPointer<BSAnimationGraphManager> spactorAnimGraph;
        if (spref->GetAnimationGraphManager(spactorAnimGraph))
            spactorAnimGraph->RemoveDependentManager(spobjectAnimGraph);
    }

    spLoaded3D = 0;
}
}   // namespace f4m_140f8c8f0

// @f4 0x140f8cce0
namespace f4m_140f8cce0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the object.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// A lock that a thread may take only once.
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&iLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

template <class T>
class BSAutoLock
{
public:
    explicit BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSAutoLock()
    {
        if (pLock)
        {
            pLock->Unlock();
        }
    }

    T* pLock;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// Reference count whose low ten bits count the strong references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class TESModel
{
public:
    virtual ~TESModel();
};

class TESObjectANIO : public TESForm, public TESModel
{
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    bool operator==(const BSUntypedPointerHandle& arHandle) const { return iBits == arHandle.iBits; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The player's handle.
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
        pObject = arPointer.pObject;
    }
    ~BSTSmartPointer()
    {
        if (pObject)
        {
            pObject->DecRef();
        }
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRef();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRef();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
        }
    }
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH
};

class QueuedFile
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~QueuedFile();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            delete this;
        }
    }
    void QueueMe();

    uint8_t pad08[0x28];
    volatile long iRefCount;
};

class QueuedAnimationObject : public QueuedFile
{
public:
    QueuedAnimationObject(TESModel* apModel, IO_TASK_PRIORITY aePriority);

    uint8_t pad38[0xA8];
};

class SimpleAnimationGraphManagerHolder
{
protected:
    SimpleAnimationGraphManagerHolder();

public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint8_t pad08[0x10];
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;
};

class AnimationObject : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    AnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO, const BSTSmartPointer<QueuedAnimationObject>& arspQueued)
        : hRef(ahRef), pANIO(apANIO), p3D(nullptr), spQueued(arspQueued), usFlags(0)
    {
    }
    virtual ~AnimationObject();

    BSPointerHandle<TESObjectREFR> hRef;
    TESObjectANIO* pANIO;
    void* p3D;
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    void* pUnknown38;
    uint16_t usFlags;
};

class AnimationObjects
{
public:
    void QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO);

    void* pUnknown00;
    BSTArray<BSTSmartPointer<AnimationObject> > Objects;
    uint8_t pad20[0xC];
    BSNonReentrantSpinLock Lock;
};

// src: PC_PDB_2019 0x140f8cce0
void AnimationObjects::QueueAnimationObject(BSPointerHandle<TESObjectREFR> ahRef, TESObjectANIO* apANIO)
{
    MemoryContextScope context(0x65);
    BSTSmartPointer<QueuedAnimationObject> spQueued;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (spRef)
    {
        {
            BSAutoLock<BSNonReentrantSpinLock> locker(Lock);
            for (uint32_t i = 0; i < Objects.size; ++i)
            {
                AnimationObject* pObject = Objects[i];
                if (pObject && pObject->hRef == ahRef && pObject->pANIO == apANIO)
                {
                    return;
                }
            }
            spQueued = new QueuedAnimationObject(apANIO, (ahRef == DAT_145aa4390) ? IO_TASK_PRIORITY_CRITICAL : IO_TASK_PRIORITY_HIGH);
            AnimationObject* pObject = new AnimationObject(ahRef, apANIO, spQueued);
            Objects.Add(pObject);
        }
        if (spQueued)
        {
            spQueued->QueueMe();
        }
    }
}
}   // namespace f4m_140f8cce0
