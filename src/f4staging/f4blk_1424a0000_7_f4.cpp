// src/f4staging/f4blk_1424a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <cstdint>

// @f4 0x1424a7260
namespace f4m_1424a7260 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

static __forceinline bool TryLock(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&arLock.lockCount);
        return true;
    }
    bool bLocked = _InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0) == 0;
    if (bLocked) {
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
    return bLocked;
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

extern float DAT_143845850;

class PathManagerImpl;

class BSPathManager {
public:
    BSPathManager() : iStartTime(0), iTimeLimit(0), bUnk19(false) { pImpl = 0; }
    static BSPathManager* QInstance();

    void StartTimeSlice(float afTime)
    {
        iStartTime = BSPrecisionTimer::GetTimer();
        iTimeLimit = static_cast<__int64>(DAT_143845850 * afTime);
    }

    PathManagerImpl* pImpl;
    __int64 iStartTime;
    __int64 iTimeLimit;
    bool bUnk18;
    bool bUnk19;
};

extern uint32_t DAT_1458cd0c8;
extern BSPathManager DAT_1458cd0a8;
void FUN_142b51850();

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiCamera;

class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
};

class NiAVObject : public NiRefObject {
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();

    void Update(NiUpdateData& arData);
};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    virtual void InsertChildAt(uint32_t auiIndex, NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild);
    virtual void DetachChild(NiAVObject* apChild, NiPointer<NiAVObject>& arResult);
};

class BSNavmeshRender {
public:
    void* unk00;
    NiNode* spRoot;
};

extern BSNavmeshRender* DAT_146593dc8;

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

struct Unk1000 {
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk200 unk800;
    Unk200 unkA00;
    Unk200 unkC00;
    Unk200 unkE00;
};

// Q14: stand-in for BSTCommonStaticMessageQueue<NiPointer<NiAVObject>,256> (0x2d00 bytes); only its size and the
// virtual functions of its base are used here
class NodeMessageQueue : public BSTMessageQueue<NiPointer<NiAVObject> > {
public:
    void* unk0008;
    void* unk0010;
    void* unk0018;
    void* unk0020;
    void* unk0028;
    void* unk0030;
    void* unk0038;
    Unk40 unk0040;
    Unk40 unk0080;
    Unk40 unk00C0;
    Unk40 unk0100;
    Unk40 unk0140;
    Unk40 unk0180;
    Unk40 unk01C0;
    Unk200 unk0200;
    Unk200 unk0400;
    Unk200 unk0600;
    Unk200 unk0800;
    Unk200 unk0A00;
    Unk200 unk0C00;
    Unk200 unk0E00;
    Unk1000 unk1000;
    Unk200 unk2000;
    Unk200 unk2200;
    Unk200 unk2400;
    Unk200 unk2600;
    Unk200 unk2800;
    Unk200 unk2A00;
    Unk40 unk2C00;
    Unk40 unk2C40;
    Unk40 unk2C80;
    Unk40 unk2CC0;
};

namespace BSJobs {
class JobListLocal;

class JobList {
public:
    JobListLocal* pJob;
};
}

// Q14: stand-ins for the three lambdas this function passes to BSTHashMap::ForEach, and for the scatter table whose
// ForEachImpl instances they are passed to (named by address)
struct SubmitJobsFunctor {
    uint32_t* pJobsSubmitted;
    BSJobs::JobList** ppJobList;
};

struct UpdateTasksFunctor {
};

struct FinishTasksFunctor {
    PathManagerImpl* pManager;
};

class RequestScatterTable {
public:
    void FUN_1424a8e10(SubmitJobsFunctor& arFunctor);
    void FUN_1424a8cf0(UpdateTasksFunctor& arFunctor);
    void FUN_1424a8c40(FinishTasksFunctor& arFunctor);
};

class RequestHashMap {
public:
    void* unk00;
    RequestScatterTable kTable;
};

class PathManagerImpl {
public:
    enum PATH_MANAGER_STATE {
        kRunning,
        kPauseRequested,
        kPaused,
        kResumeRequested
    };

    void Update(BSJobs::JobList* apPhysicsPathingJobList);

private:
    void ProcessTaskletMessages();

public:
    Unk40 Server;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    BSSpinLock TaskletsCompleteQueueLock;
    void* TaskletsCompleteQueue;
    void* unk88;
    void* unk90;
    PATH_MANAGER_STATE eState;
    uint32_t iPauseRetryCount;
    BSSpinLock TaskCountLock;
    uint32_t iCurrentTaskCount;
    bool bCancelPaths;
    BSSpinLock UpdateSpinLock;
    uint32_t uiRequestPauseCount;
    Unk40 unkC0;
    NodeMessageQueue PathsToDraw;
    NodeMessageQueue PathsToRemove;
    BSReadWriteLock RequestDataMapLock;
    RequestHashMap RequestToTaskletDataMap;
};

// src: PC_PDB_2019 0x1424a7260
void PathManagerImpl::Update(BSJobs::JobList* apPhysicsPathingJobList)
{
    BSAutoLock<BSSpinLock> lock(UpdateSpinLock);
    switch (eState) {
    case kPauseRequested:
        if (TryLock(TaskCountLock)) {
            if (iCurrentTaskCount == 0)
                eState = kPaused;
            else
                ++iPauseRetryCount;
            TaskCountLock.Unlock();
        } else {
            ++iPauseRetryCount;
        }
    case kRunning:
        if (eState != kPaused) {
            BSAutoReadLock readLock(RequestDataMapLock);
            if (apPhysicsPathingJobList) {
                uint32_t jobsSubmitted = 0;
                SubmitJobsFunctor submit = {&jobsSubmitted, &apPhysicsPathingJobList};
                RequestToTaskletDataMap.kTable.FUN_1424a8e10(submit);
            } else {
                BSPathManager::QInstance()->StartTimeSlice(5.0f);
                UpdateTasksFunctor update;
                RequestToTaskletDataMap.kTable.FUN_1424a8cf0(update);
                BSPathManager::QInstance()->iTimeLimit = 0;
            }
            FinishTasksFunctor finish = {this};
            RequestToTaskletDataMap.kTable.FUN_1424a8c40(finish);
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(DAT_1458cd0c8 & 1)) {
                DAT_1458cd0c8 |= 1;
                new (&DAT_1458cd0a8) BSPathManager;
                atexit(FUN_142b51850);
            }
            DAT_1458cd0a8.iTimeLimit = 0;
        }
        break;
    case kResumeRequested:
        eState = kRunning;
        iPauseRetryCount = 0;
        break;
    }
    ProcessTaskletMessages();
    bool bChanged = false;
    NiPointer<NiAVObject> spnode;
    BSTMessageQueue<NiPointer<NiAVObject> >& rRemove = PathsToRemove;
    while (rRemove.TryPop(spnode)) {
        bChanged = true;
        DAT_146593dc8->spRoot->DetachChild(spnode);
    }
    BSTMessageQueue<NiPointer<NiAVObject> >& rDraw = PathsToDraw;
    while (rDraw.TryPop(spnode)) {
        bChanged = true;
        DAT_146593dc8->spRoot->AttachChild(spnode, true);
    }
    if (bChanged) {
        NiUpdateData updateData;
        DAT_146593dc8->spRoot->Update(updateData);
    }
}
}   // namespace f4m_1424a7260

// @f4 0x1424a75f0
namespace f4m_1424a75f0 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPath(const BSPathingLocation& start, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& request,
        const BSPathingLocation& start, const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a75f0
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPath(const BSTSmartPointer<BSPathingRequest>& request,
    const BSPathingLocation& start, const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(request.get(), task))
            result = task->GetRayCastPath(start, goal, path);
    }
    return result;
}
}   // namespace f4m_1424a75f0

// @f4 0x1424a7730
namespace f4m_1424a7730 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct BSNavmeshEdgeLocation;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
template <class T> class BSScrapArray;

enum RAYCASTPATH_RESULT { kRayCastPathFailed = 2 };

class PathingTaskData {
public:
    ~PathingTaskData();
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSScrapArray<BSNavmeshEdgeLocation>& edges,
        const BSPathingLocation& goal, BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    RAYCASTPATH_RESULT GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& request,
        const BSScrapArray<BSNavmeshEdgeLocation>& edges, const BSPathingLocation& goal,
        BSScrapArray<BSPathingNode>& path, bool allowPartialPath);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7730
RAYCASTPATH_RESULT PathManagerImpl::GetRayCastPathToNavmesh(const BSTSmartPointer<BSPathingRequest>& request,
    const BSScrapArray<BSNavmeshEdgeLocation>& edges, const BSPathingLocation& goal,
    BSScrapArray<BSPathingNode>& path, bool allowPartialPath)
{
    BSTSmartPointer<PathingTaskData> task;
    RAYCASTPATH_RESULT result = kRayCastPathFailed;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
        if (activeTasks.GetAt(request.get(), task))
            result = task->GetRayCastPathToNavmesh(edges, goal, path, allowPartialPath);
    }
    return result;
}
}   // namespace f4m_1424a7730

// @f4 0x1424a7880
namespace f4m_1424a7880 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* allocation, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSPathingRequest;

class PathingTaskData {
public:
    ~PathingTaskData();

    static void operator delete(void* allocation)
    {
        MemoryManager::GetSingleton().Deallocate(allocation, false);
    }

    long refCount;

    unsigned char taskState[0x65];
    bool havokPathQueued;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (_InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.ptr;
        if (replacement != ptr) {
            T* previous = ptr;
            ptr = replacement;
            if (ptr)
                Policy::Acquire(ptr);
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        if (ptr)
            Policy::Release(ptr);
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindInBucket(entries, hash, key);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindInBucket(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    unsigned char allocator[8];
    const Entry* entries;
};

class PathManagerImpl {
public:
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& request);

private:
    unsigned char taskManagerState[0x5b00];
    BSReadWriteLock taskLock;
    BSTHashMap<BSPathingRequest*, BSTSmartPointer<PathingTaskData>, BSTDefaultScatterTable> activeTasks;
};

// src: PC_PDB_2019 0x1424a7880
bool PathManagerImpl::QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest>& request)
{
    BSTSmartPointer<PathingTaskData> task;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(taskLock);
    if (activeTasks.GetAt(request.get(), task))
        task->havokPathQueued = true;
    return task.get() != nullptr;
}
}   // namespace f4m_1424a7880

// @f4 0x1424a7ec0
namespace f4m_1424a7ec0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);

struct Cls_1424a7ec0 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
    uint64_t m_o38;
    uint64_t m_o40;
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    void* m_o60;
    void* m_o68;
    uint32_t m_o70;
    uint8_t m_o74;
    uint8_t m_o75;
    uint16_t m_o76;
    uint64_t m_o78;
    uint64_t m_o80;
    uint64_t m_o88;
    uint64_t m_o90;
    uint32_t m_o98;
    uint32_t m_o9c;
    uint64_t m_oa0;
    uint64_t m_oa8;
    BSSpinLock m_ob0;
};

void FUN_1424ac560(Cls_1424a7ec0*, uint8_t);
void FUN_1424a8280(Cls_1424a7ec0*);

struct LockGuard_1424a7ec0 {
    BSSpinLock* target;
    LockGuard_1424a7ec0(BSSpinLock* lock) : target(lock) {
        target->Lock(0);
    }
    ~LockGuard_1424a7ec0() {
        if (target) {
            target->Unlock();
        }
    }
};

void FUN_1424a7ec0(Cls_1424a7ec0* pThis) {
    LockGuard_1424a7ec0 guard(&pThis->m_ob0);
    if (pThis->m_o98 == 0) {
        pThis->m_o74 = 0;
        SetEvent(pThis->m_o60);
        FUN_1424ac560(pThis, 1);
        FUN_1424a8280(pThis);
        if (pThis->m_o74 == 0) {
            ResetEvent(pThis->m_o68);
            pThis->m_o74 = 1;
        }
    }
}
}   // namespace f4m_1424a7ec0
