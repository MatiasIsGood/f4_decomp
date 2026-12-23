// src/f4staging/f4blk_140080000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1400881a0
namespace f4m_1400881a0 {
// the per-thread memory context id
extern __declspec(thread) int DAT_146a8c9c0;

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned char ucType;
};

class Crime;

class ExtraPlayerCrimeList : public BSExtraData
{
public:
    ExtraPlayerCrimeList(Crime* pCrime);

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    BSSimpleList<Crime*>* pList;
};

struct MemoryContextGuard
{
    MemoryContextGuard(int iContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = iContext; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = iOld; }

    int iOld;
};

class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char ucType);
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    void AddToPlayerCrimeList(Crime* pCrime, float fUnused);
};

template <class T>
struct SimpleListNode : public BSSimpleList<T>
{
    SimpleListNode(T item)
    {
        this->m_item = item;
        this->m_pkNext = 0;
    }

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }
};

template <class T>
__forceinline bool ListFind(const BSSimpleList<T>* pList, T item)
{
    for (const BSSimpleList<T>* pNode = pList; pNode; pNode = pNode->m_pkNext)
    {
        if (pNode->m_item == item)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* pList, T item)
{
    if (pList->m_item)
    {
        BSSimpleList<T>* pNode = new SimpleListNode<T>(pList->m_item);
        pNode->m_pkNext = pList->m_pkNext;
        pList->m_pkNext = pNode;
    }
    pList->m_item = item;
}

// src: PC_PDB_2019 0x1400881a0
void ExtraDataList::AddToPlayerCrimeList(Crime* pCrime, float fUnused)
{
    MemoryContextGuard kGuard(0x5e);
    ExtraPlayerCrimeList* pExtra = static_cast<ExtraPlayerCrimeList*>(GetExtraData(0x34));
    if (!pExtra)
    {
        AddExtra(new ExtraPlayerCrimeList(pCrime));
    }
    else if (!ListFind(pExtra->pList, pCrime) && pCrime)
    {
        ListAddHead(pExtra->pList, pCrime);
    }
}
}   // namespace f4m_1400881a0

// @f4 0x1400886f0
namespace f4m_1400886f0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_RagDollData = 0x14
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class RagDollData {
public:
    RagDollData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    bool UpdateDataFromReference(TESObjectREFR* apRef);

    char pad00[0x20];
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraRagDollData : public BSExtraData {
public:
    ExtraRagDollData();
    virtual ~ExtraRagDollData();

    RagDollData* pData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRagDollData(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1400886f0
void ExtraDataList::SetRagDollData(TESObjectREFR* apRef)
{
    ScopedMemoryContext context(94);
    if (apRef) {
        ExtraRagDollData* pExtra = static_cast<ExtraRagDollData*>(FUN_1400436a0(this, kExtraData_RagDollData));
        if (!pExtra) {
            pExtra = new ExtraRagDollData();
            pExtra->pData = new RagDollData();
            AddExtra(pExtra);
        }
        pExtra->pData->UpdateDataFromReference(apRef);
    } else {
        RemoveExtra(kExtraData_RagDollData);
    }
}
}   // namespace f4m_1400886f0

// @f4 0x140088c80
namespace f4m_140088c80 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_LastFinishedSequence = 0x40
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraLastFinishedSequence : public BSExtraData {
public:
    explicit ExtraLastFinishedSequence(const char* apSequenceName);
    virtual ~ExtraLastFinishedSequence();

    void ReplaceSequenceName(const char* apSequenceName);

    char* pSequenceName;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetLastFinishedSequence(const char* apSequenceName);
};

// src: PC_PDB_2019 0x140088c80
void ExtraDataList::SetLastFinishedSequence(const char* apSequenceName)
{
    ScopedMemoryContext context(94);
    if (apSequenceName) {
        ExtraLastFinishedSequence* pExtra =
            static_cast<ExtraLastFinishedSequence*>(FUN_1400436a0(this, kExtraData_LastFinishedSequence));
        if (!pExtra) {
            AddExtra(new ExtraLastFinishedSequence(apSequenceName));
        } else {
            pExtra->ReplaceSequenceName(apSequenceName);
        }
    } else {
        RemoveExtra(kExtraData_LastFinishedSequence);
    }
}
}   // namespace f4m_140088c80

// @f4 0x140088fe0
namespace f4m_140088fe0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_Follower = 0x1d
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apBase);                // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 (class name).  Its constructors are not in BSTArray.h yet.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }

    Allocator alloc;    // 00
    BSTArrayBase base;  // 10
};

// src: PC_PDB_2019 (class name)
class ExtraFollower : public BSExtraData {
public:
    struct FollowerInfo;

    ExtraFollower() : BSExtraData(kExtraData_Follower) {}
    virtual ~ExtraFollower();

    BSTArray<FollowerInfo, BSTArrayHeapAllocator> kFollowers;  // 18
};

typedef BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator> FollowerArray;

// BSTArray<ExtraFollower::FollowerInfo>::CopyTo / AppendTo
bool FUN_1400a4b90(const FollowerArray* apSource, FollowerArray& arDest);
bool FUN_1400a3d70(const FollowerArray* apSource, FollowerArray& arDest);

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddFollowersUnchecked(ExtraFollower* apFollowerExtra);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140088fe0
void ExtraDataList::AddFollowersUnchecked(ExtraFollower* apFollowerExtra)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    const FollowerArray& kSource = apFollowerExtra->kFollowers;
    ExtraFollower* pExtra = static_cast<ExtraFollower*>(FUN_1400436a0(this, kExtraData_Follower));
    if (!pExtra) {
        pExtra = new ExtraFollower();
        AddExtra(pExtra);
        FUN_1400a4b90(&kSource, pExtra->kFollowers);
    } else {
        FUN_1400a3d70(&kSource, pExtra->kFollowers);
    }
}
}   // namespace f4m_140088fe0
