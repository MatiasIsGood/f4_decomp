// src/f4staging/f4blk_140370000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x14037f800
namespace f4m_14037f800 {
extern char DAT_1438cc980[];       // cbuffer
extern unsigned int DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BGSLocation;

class TESFile;
struct TESFileContainer
{
    TESFile** files;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESQuest : public TESForm
{
public:
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0;
    BGSLocation* pLocation;   // D8 (guessed name)

    void SetWantDormant(bool abWantDormant);
};

class IOTask
{
public:
    virtual ~IOTask();
    long DecRefCount()
    {
        long lRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (lRefCount == 0)
            delete this;
        return lRefCount;
    }
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
    volatile long m_uiRefCount;   // 30
};

class QueuedPromoteReferencesTask : public IOTask
{
public:
    uint64_t uiUnknown38;                             // meaning unknown
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50;   // BSTArray
    uint64_t uiUnknown58, uiUnknown60, uiUnknown68;   // BSTArray
    TESForm* pForm;   // 70 (guessed name)
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask
{
public:
    explicit QueuedPromoteLocationReferencesTask(BGSLocation* apLocation);

    BGSLocation* pLocation;   // 78 (guessed name)

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* p)
    {
        if (m_pObject != p) {
            T* pOld = m_pObject;
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

void FUN_14018b790(QueuedPromoteReferencesTask* apTask);   // queues the task on BGSDynamicPersistenceManager

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class TESDataHandler
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler* pinstanceS

struct SpecialRefData;
struct UniqueNPCData;
struct OverrideData;
struct BGSLocationRefType;
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
class TESObjectREFR;

class BGSLocation
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // TESForm
    uint64_t uiUnknown20, uiUnknown28;                             // TESFullName
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;   // BGSKeywordForm
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    uint32_t hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    uint32_t hHorseLocMarker;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90;   // SpecialRefsA
    uint64_t uiUnknown98, uiUnknownA0, uiUnknownA8;   // UniqueNPCsA
    OverrideData* pOverrideData;
    uint64_t uiUnknownB8, uiUnknownC0, uiUnknownC8;
    uint64_t uiUnknownD0, uiUnknownD8, uiUnknownE0;
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;

    void HandleLocationLoad();
};

// src: PC_PDB_2019 0x14037f800
void BGSLocation::HandleLocationLoad()
{
    spPromoteRefsTask = new QueuedPromoteLocationReferencesTask(this);
    FUN_14018b790(spPromoteRefsTask);

    BSTArray<TESForm*>& quests = DAT_1458cf080->pFormArrayA[80];
    for (BSTArray<TESForm*>::iterator it = quests.begin(), end = quests.end(); it != end; ++it) {
        TESQuest* pQuest = static_cast<TESQuest*>(*it);
        if (pQuest && pQuest->pLocation == this)
            pQuest->SetWantDormant(false);
    }
}
}   // namespace f4m_14037f800

// @f4 0x14037f900
namespace f4m_14037f900 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

enum MEM_CONTEXT { MEM_CONTEXT_LOCATION = 0x68 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext)
    {
        ePrevious = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    char pad08[0x28];
    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    void operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pPrevious = pObject;
            pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
    }
    operator T*() const { return pObject; }

    T* pObject;
};

class IOManager
{
public:
    void CancelTask(IOTask* apTask, void* apUserData);
};

extern IOManager* DAT_145fff088;

class TESObjectREFR;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual TESObjectREFR* AsReference();

    char pad08[0x18];
};

class BGSLocation;

class BGSDynamicPersistenceManager
{
public:
    void DemoteReferences(const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>* apReferences, TESForm* apOwner);
    bool DemoteReference(TESObjectREFR* apReference, TESForm* apOwner, bool abForce);
};

extern BGSDynamicPersistenceManager* DAT_1458d0888;

class TESQuest : public TESForm
{
public:
    void SetWantDormant(bool abWant);

    char pad20[0xd8 - 0x20];
    BGSLocation* pLocation;
};

class TESDataHandler
{
public:
    char pad00[0x7e8];
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QuestArray;
};

extern TESDataHandler* DAT_1458cf080;

class BGSLocation : public TESForm
{
public:
    void UnloadLocation();

    char pad20[0x50 - 0x20];
    BGSLocation* pParentLocation;
    char pad58[0xb8 - 0x58];
    BSTArray<uint32_t, BSTArrayHeapAllocator> PersistentRefs;
    char padd0[0xe8 - 0xd0];
    BSTSmartPointer<IOTask> spLoadTask;
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> PromotedRefs;
    volatile int iLoadedCount;
    char pad10c[0x128 - 0x10c];
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x14037f900
void BGSLocation::UnloadLocation()
{
    AutoMemContext context(MEM_CONTEXT_LOCATION);
    BSAutoLock<BSSpinLock> lock(Lock);
    if (--iLoadedCount == 0)
    {
        if (spLoadTask)
        {
            DAT_145fff088->CancelTask(spLoadTask, 0);
            spLoadTask = 0;
        }
        if (PromotedRefs.size)
        {
            DAT_1458d0888->DemoteReferences(&PromotedRefs, this);
            if (PromotedRefs.data)
            {
                PromotedRefs.Deallocate();
                PromotedRefs.size = 0;
            }
        }
        for (uint32_t& uiFormID : PersistentRefs)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            if (pForm && pForm->AsReference())
                DAT_1458d0888->DemoteReference((TESObjectREFR*)pForm, this, false);
        }
        for (TESQuest*& pQuest : DAT_1458cf080->QuestArray)
        {
            if (pQuest && pQuest->pLocation == this)
                pQuest->SetWantDormant(true);
        }
    }
    if (pParentLocation)
        pParentLocation->UnloadLocation();
}
}   // namespace f4m_14037f900

// @f4 0x14037fb30
namespace f4m_14037fb30 {
class BGSLocation;

// Files the allocations made in a scope under one memory context and restores the previous one afterwards.
// The thread's current context is DAT_146a8c9c0 (declared with the settings).
enum MEM_CONTEXT
{
    MEM_CONTEXT_LOCATION = 0x68
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext) { ePrevious = DAT_146a8c9c0; DAT_146a8c9c0 = aeContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = ePrevious; }

private:
    uint32_t ePrevious;   // 0x0
};

// The handles of the references a location has promoted.
struct RefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// BSTArray<BSPointerHandle<TESObjectREFR> >::CopyTo
bool FUN_140384520(const RefHandleArray* apThis, RefHandleArray& arDest);

// A background task; released through its own reference count and deleted when the last reference goes.
class IOTask
{
public:
    virtual ~IOTask();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef()
    {
        unsigned int uiCount = _InterlockedDecrement(&uiRefCount);
        if (!uiCount)
            delete this;
        return uiCount;
    }

    unsigned char pad_0008[0x28];
    long uiRefCount;   // 0x30
};

class QueuedPromoteLocationReferencesTask : public IOTask
{
public:
    unsigned char pad_0038[0x20];
    RefHandleArray PromotedRefs;   // 0x58
};

// Reference-counted pointer.
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRef(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRef(); }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            if (m_pObject) m_pObject->IncRef();
            if (pOld) pOld->DecRef();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;   // 0x0
};

// The story manager's event for a location that has finished loading.
struct BGSLocationLoadedStoryEvent
{
    BGSLocation* pLocation;   // 0x0
};

// BGSLocationLoadedStoryEvent::BGSLocationLoadedStoryEvent
BGSLocationLoadedStoryEvent* FUN_1407e7e10(BGSLocationLoadedStoryEvent* apThis, BGSLocation* apLocation);

// The global event for the same thing.
struct BGSLocationLoadedEvent
{
    BGSLocation* pLocation;   // 0x0
};

// Sends a BGSLocationLoadedEvent to its global event source.
void FUN_1404355b0(const BGSLocationLoadedEvent& arEvent);

extern uint32_t DAT_14374ab54;   // the story manager's index for BGSLocationLoadedStoryEvent

template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(DAT_14374ab54, &arEvent); }

protected:
    uint32_t AddEvent(uint32_t auiEventIndex, const void* apEvent);
};

class BGSLocation
{
public:
    void FinishLoadingLocation();

    unsigned char pad_0000[0xe8];
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;   // 0xe8
    RefHandleArray PromotedRefsArray;                                   // 0xf0
};

// src: PC_PDB_2019 0x14037fb30
void BGSLocation::FinishLoadingLocation()
{
    if (spPromoteRefsTask)
    {
        AutoMemContext context(MEM_CONTEXT_LOCATION);

        // Take over the references the task promoted, then let the task go.
        FUN_140384520(&spPromoteRefsTask->PromotedRefs, PromotedRefsArray);
        spPromoteRefsTask = 0;

        BGSLocationLoadedStoryEvent loadedStoryEvent;
        FUN_1407e7e10(&loadedStoryEvent, this);
        BGSStoryEventManager::QInstance().AddEvent(loadedStoryEvent);

        BGSLocationLoadedEvent loadedEvent;
        loadedEvent.pLocation = this;
        FUN_1404355b0(loadedEvent);
    }
}
}   // namespace f4m_14037fb30
