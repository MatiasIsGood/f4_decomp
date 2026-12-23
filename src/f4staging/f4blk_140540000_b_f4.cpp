// src/f4staging/f4blk_140540000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x14054baf0
namespace f4m_14054baf0 {
class BSReadWriteLock {
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0
};

class ReadGuard {
    BSReadWriteLock* lock;
public:
    explicit ReadGuard(BSReadWriteLock* value) : lock(value) { lock->LockForRead(); }
    ~ReadGuard() { if (lock) lock->UnlockRead(); }
};
class ActorKnowledge {
public:
    void ClearDetectionState();   // src: PC_PDB_2019 0x140f5d870
};

struct KnowledgeEntry {
    uint64_t key;                 // 0x0
    ActorKnowledge* knowledge;    // 0x8
};

struct KnowledgeIterator {
    KnowledgeEntry* current;
    KnowledgeIterator() : current(0) {}
    KnowledgeIterator(KnowledgeEntry* entry) : current(entry) {}
    KnowledgeIterator(const KnowledgeIterator& other) : current(other.current) {}
    KnowledgeIterator& operator++() { ++current; return *this; }
};

struct KnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {

    KnowledgeIterator begin() {
        KnowledgeEntry* first = 0;
        if (size)
            first = static_cast<KnowledgeEntry*>(data);
        return KnowledgeIterator(first);
    }
    KnowledgeIterator end() {
        KnowledgeEntry* last = 0;
        if (size)
            last = static_cast<KnowledgeEntry*>(data) + size;
        return KnowledgeIterator(last);
    }
};

class AIProcess {
public:
    void* middleLowProcessData;
    void* middleHighProcessData;
    void* highProcessData;        // 0x10
    BSReadWriteLock* FUN_140e4ba40();   // src: PC_PDB_2019 0x140e4ba40
    KnowledgeArray* FUN_140e4ba60();   // src: PC_PDB_2019 0x140e4ba60
};


class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long iRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    char referenceAndActorState[0x2a0];
    unsigned actorFlags;
    float updateTargetTimer;
    float editorLocation[3];
    float editorRotation[3];
    TESForm* editorLocationForm;
    void* editorLocationRecord;
    AIProcess* process;
};


template <typename T>
class NiPointer
{
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
        {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
};

template <int Bits, int Shift>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <typename T, typename Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{ public: BSPointerHandle(const BSPointerHandle& other) { this->uiHandle = other.uiHandle; } };

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.uiHandle;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.pObject->iRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.uiHandle = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

struct ClearDetectionStatesFunctor {
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
};

// src: PC_PDB_2019 0x14054baf0
bool ClearDetectionStatesFunctor::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    Actor* actor = spactor.pObject;
    if (actor) {
        AIProcess* process = actor->process;
        if (process && process->highProcessData) {
            ReadGuard guard(process->FUN_140e4ba40());

            KnowledgeArray* arr = process->FUN_140e4ba60();
            KnowledgeIterator it = arr->begin();
            KnowledgeIterator end = arr->end();
            for (KnowledgeIterator* cursor = &it; cursor->current != end.current; ++*cursor)
                cursor->current->knowledge->ClearDetectionState();

        }
    }
    return true;
}
}   // namespace f4m_14054baf0
