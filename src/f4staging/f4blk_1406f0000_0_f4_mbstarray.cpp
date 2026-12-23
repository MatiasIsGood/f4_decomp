// src/f4staging/f4blk_1406f0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1406f0750
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1406f0750 {
#define BSTARRAY_SPECIAL_MEMBERS

class CustomActorPackageData;

// The memory context the thread allocates for (thread-local).  src: PC_PDB_2019 (enum key); the value's name is unknown
enum MEM_CONTEXT { MEM_CONTEXT_UNRESOLVED_70 = 0x70 };

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// Sets the thread's memory context for the scope and restores the previous one on exit.  src: PC_PDB_2019 (members)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abSkip, const char* apFile, int aiLine) : ePreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = ePreviousContext; }

    MEM_CONTEXT ePreviousContext;
};

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }
};

// A reference-counting pointer.  src: PC_PDB_2019 (class key)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            RefCount::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0)
            delete object;
    }
    BSTSmartPointer& operator=(T* apRhs)
    {
        T* oldObject = pObject;
        if (apRhs != oldObject) {
            if (apRhs)
                RefCount::Acquire(apRhs);
            pObject = apRhs;
            if (oldObject && oldObject->DecRef() == 0)
                delete oldObject;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) { return operator=(aRhs.pObject); }
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// The save game's read buffer.  src: PC_PDB_2019 (class key, LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);
};

// A form's read buffer: the game buffer, then the form's load data.  src: PC_PDB_2019 (class key, bases), 0x50 bytes
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The load buffer an actor package's data reads from.  src: PC_PDB_2019 (constructor), 0x10 bytes
class ActorPackageLoadFormBuffer {
public:
    ActorPackageLoadFormBuffer(BGSLoadFormBuffer* apBuffer);

    void* unresolved_00;
    void* unresolved_08;
};

// A path request, reference counted, deleted through its virtual destructor.  src: PC_PDB_2019 (class key)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// src: PC_PDB_2019 (class key)
class PathingRequest : public BSPathingRequest {
};

// A built path, reference counted.  src: PC_PDB_2019 (destructor)
class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// The allocator core of a small array: the capacity, whose high bit says the items are in the local buffer.
// src: PC_PDB_2019 (class key, Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity;
};

// A small array's allocator: a local buffer of N bytes, or the heap block.  src: PC_PDB_2019 (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { uiCapacity = 0x80000000; }

    void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    union {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

// A dynamic array.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

class BSActorPathingMessage;

// Q14: BSSpinLock.h declares no constructor; the game's inline one zeroes both fields (the out-of-line queue
// constructor 0x14000d3a0 shows it), so the queue's lock is constructed through this derived class.
class BSActorPathingMessageQueueLock : public BSSpinLock {
public:
    BSActorPathingMessageQueueLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The queue a path manager posts its build results to.  src: PC_PDB_2019 (scalar deleting destructor), 0x38 bytes
class BSActorPathingMessageQueue {
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<0x18> > messages;
    BSActorPathingMessageQueueLock lock;
};

// The path manager singleton.  src: PC_PDB_2019 (constructor, BuildPath)
class BSPathManager {
public:
    BSPathManager();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
        const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& aspQueue, bool abHighPriority);
};

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void FUN_142b51850();
extern "C" int __cdecl atexit(void(__cdecl*)(void));

// The path manager's function-local instance.
inline BSPathManager& GetPathManager()
{
    // Q14: the instance's construction guard written out, the instance and its guard bound by address
    if (!(DAT_1458cd0c8 & 1)) {
        DAT_1458cd0c8 |= 1;
        new (&DAT_1458cd0a8) BSPathManager();
        atexit(FUN_142b51850);
    }
    return DAT_1458cd0a8;
}

// A stream the pathing objects read themselves from.  src: PC_PDB_2019 (class key); the two read slots' names are reasoned
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void unresolved_30();
    virtual void unresolved_38();
    virtual void unresolved_40();
    virtual void unresolved_48();
    virtual void unresolved_50();
    virtual void unresolved_58();
    virtual void unresolved_60();
    virtual void ReadPathingRequest(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
    virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution);

    // Q14: the reads go through the base class, so the calls stay virtual as in the game (a call on the local stream
    // object would be bound directly).
    // Reads a request from any stream.
    static void Read(BSPathingStreamRead& arStream, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
    {
        arStream.ReadPathingRequest(aspRequest);
    }
    // Reads a solution from any stream.
    static void Read(BSPathingStreamRead& arStream, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution)
    {
        arStream.ReadPathingSolution(aspSolution);
    }
};

// Reads the pathing objects of a save.  src: PC_PDB_2019 (constructor, destructor)
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apBuffer);
    virtual ~PathingStreamLoadGame();

    void* unresolved_08;
};

// The data a package keeps per actor.  src: PC_PDB_2019 (class key); the load slot's name is reasoned
class ActorPackageData {
public:
    virtual ~ActorPackageData();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void LoadGame(ActorPackageLoadFormBuffer* apBuffer);
};

// The patrol package's data.  src: PC_PDB_2019 (constructor), 0x40 bytes
class PatrolActorPackageData : public ActorPackageData {
public:
    PatrolActorPackageData();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* unresolved_08;
    void* unresolved_10;
    void* unresolved_18;
    void* unresolved_20;
    void* unresolved_28;
    void* unresolved_30;
    void* unresolved_38;
};

// The base of the procedure tree's execution states.  src: PC_PDB_2019 (class key, LoadGame)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void unresolved_08();
    virtual void unresolved_10();
    virtual void unresolved_18();
    virtual void unresolved_20();
    virtual void unresolved_28();
    virtual void unresolved_30();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

// Makes an execution state by name.  src: PC_PDB_2019 (class key); the slot's name is reasoned
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual T* CreateImpl() const;
};

// The CRC of a key, as the scatter tables hash it.  src: PC_PDB_2019 (GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& aiCRC, uint64_t auiData, uint32_t auiSeed);
}

// One entry of a scatter table: the key, the value, the next entry of the chain.  src: PC_PDB_2019 (class key)
template <class Key, class T>
struct BSTScatterTableEntry {
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

// The hash of a scatter table's key.  src: PC_PDB_2019 (class key)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& aKey) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return hash;
    }
};

template <class T>
class BSTSingletonImplicit;

// The factories of a product type, by name: a scatter table with a fixed buffer of N entries.
// src: PC_PDB_2019 (class key, QInstance); 0x1828 bytes for N = 256; field names are reasoned
template <class Key, class Creator, uint32_t N, template <class> class Singleton>
class BSTFactoryManager {
public:
    typedef BSTScatterTableEntry<Key, Creator*> Entry;

    const Entry* Find(const Key& aKey) const
    {
        uint32_t hash = BSTScatterTableDefaultHashPolicy<Key>()(aKey);
        const Entry* found = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key.pData == aKey.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                    if (!entry)
                        break;
                } while (entry != pSentinel);
            }
        }
        return found;
    }

    bool GetAt(const Key& aKey, Creator*& arValue) const
    {
        const Entry* entry = Find(aKey);
        bool found = entry != nullptr;
        if (found)
            arValue = entry->value;
        return found;
    }

    void* unresolved_00;
    uint32_t unresolved_08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    Entry EntryBuffer[N];
    Entry* pEntries;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> >::QInstance
ProcedureTreeExecStateFactory& FUN_1406bf130();

// Makes the execution state registered under a name, or returns null.
inline IProcedureTreeExecState* CreateExecState(const BSFixedString& aName)
{
    IProcedureTreeExecState* result = nullptr;
    IBSTCreator<IProcedureTreeExecState>* creator;
    if (FUN_1406bf130().GetAt(aName, creator) && creator)
        result = creator->CreateImpl();
    return result;
}

// The factory names of the two child execution states.
extern BSFixedString DAT_145a03200;   // BGSProcedureUseIdleMarkerExecState's
extern BSFixedString DAT_145a031f8;   // BGSProcedureSitSleepExecState's

// The child execution states a patrol runs at an idle marker or a bed.  src: PC_PDB_2019 (field types)
class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState {
};
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
};

// Ties an item type to its interface.  src: PC_PDB_2019 (base class)
template <class T, class Base>
class BGSTypedItem : public Base {
};

// A package data reference (32 bytes; members not modelled).  src: PC_PDB_2019 (field type)
class BGSPackageDataRef {
public:
    void* unresolved_00;
    void* unresolved_08;
    void* unresolved_10;
    void* unresolved_18;
};

// The patrol procedure's execution state.  src: PC_PDB_2019 (class layout), 0x80 bytes
class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    float fStandardPatrolPointRadius;
    PatrolActorPackageData* pPatrolData;
    BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    BGSPackageDataRef FurnTarget;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spNextPathRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spNextPath;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spToOneAheadMarkerPathRequest;
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spOneToTwoAheadMarkerPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spBuildingNextPathQueue;
    bool bPathThroughMarker;
    bool bCompleted;
    bool bInitInFlight;
};

// src: PC_PDB_2019 0x1406f0750
void BGSProcedurePatrolExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    AutoMemContext memContext(MEM_CONTEXT_UNRESOLVED_70, false, nullptr, 0);
    unresolved_10();

    apLoadGameBuffer->LoadDataEndian(&fStandardPatrolPointRadius, 4, 4);
    pPatrolData = new PatrolActorPackageData;
    ActorPackageLoadFormBuffer ploadBuffer(apLoadGameBuffer);
    pPatrolData->LoadGame(&ploadBuffer);

    bool buseIdleMarkerState;
    apLoadGameBuffer->LoadDataEndian(&buseIdleMarkerState, 1, 1);
    if (buseIdleMarkerState) {
        pUseIdleMarkerExecState = static_cast<BGSProcedureUseIdleMarkerExecState*>(CreateExecState(DAT_145a03200));
        pUseIdleMarkerExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    bool bsitSleepExecState;
    apLoadGameBuffer->LoadDataEndian(&bsitSleepExecState, 1, 1);
    if (bsitSleepExecState) {
        pSitSleepExecState = static_cast<BGSProcedureSitSleepExecState*>(CreateExecState(DAT_145a031f8));
        pSitSleepExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }

    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    BSPathingStreamRead::Read(stream, sprequest);
    spPathRequest = sprequest;

    apLoadGameBuffer->LoadDataEndian(&bPathThroughMarker, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bCompleted, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&bInitInFlight, 1, 1);

    spNextPathRequest = nullptr;
    spNextPath = nullptr;
    spToOneAheadMarkerPathRequest = nullptr;
    spOneToTwoAheadMarkerPathRequest = nullptr;
    spBuildingNextPathQueue = nullptr;

    BSPathingStreamRead::Read(stream, sprequest);
    spNextPathRequest = sprequest;
    BSPathingStreamRead::Read(stream, spNextPath);
    BSPathingStreamRead::Read(stream, sprequest);
    spToOneAheadMarkerPathRequest = sprequest;
    BSPathingStreamRead::Read(stream, sprequest);
    spOneToTwoAheadMarkerPathRequest = sprequest;

    if (!spNextPath.get() && (spNextPathRequest.get() || spToOneAheadMarkerPathRequest.get() || spOneToTwoAheadMarkerPathRequest.get())) {
        spBuildingNextPathQueue = new BSActorPathingMessageQueue;
        if (spNextPathRequest.get())
            GetPathManager().BuildPath(spNextPathRequest, spBuildingNextPathQueue, true);
        if (spToOneAheadMarkerPathRequest.get())
            GetPathManager().BuildPath(spToOneAheadMarkerPathRequest, spBuildingNextPathQueue, true);
        if (spOneToTwoAheadMarkerPathRequest.get())
            GetPathManager().BuildPath(spOneToTwoAheadMarkerPathRequest, spBuildingNextPathQueue, true);
    }
}
}   // namespace f4m_1406f0750
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
