// src/f4staging/f4blk_141ad0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include <windows.h>
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x141ad2080
namespace f4m_141ad2080 {
enum SOUND_MSG
{
    SOUND_MSG_NONE = 0
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList;

class SoundMessageStack
{
public:
    BSSoundMessage* Pop();
};

class BSAudioManager
{
protected:
    BSSoundMessage* AcquireMessage(
        SOUND_MSG aMsg,
        unsigned int aID,
        __int64 aIntData,
        void* apPointerData,
        NiAVObject* apAVObjData,
        const NiPoint3& arVector);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
};

extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

struct AutoMemContext
{
    unsigned int uiPrev;

    explicit AutoMemContext(unsigned int auiContext) : uiPrev(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = uiPrev;
    }
};

// src: PC_PDB_2019 0x141ad2080
BSSoundMessage* BSAudioManager::AcquireMessage(
    SOUND_MSG aMsg,
    unsigned int aID,
    __int64 aIntData,
    void* apPointerData,
    NiAVObject* apAVObjData,
    const NiPoint3& arVector)
{
    BSSoundMessage* pMsg;
    {
        AutoMemContext ctx(0x2e);
        BSAutoLock<BSSpinLock> lock(DAT_145b0d300);
        pMsg = pFreeMessages->Pop();
    }

    if (pMsg)
    {
        pMsg->iData = aIntData;
        pMsg->pData = apPointerData;
        pMsg->spData.m_pObject = apAVObjData;
        if (apAVObjData)
        {
            apAVObjData->IncRefCount();
        }
        pMsg->pNext = 0;
        pMsg->pPrev = 0;
        pMsg->uiID = aID;
        pMsg->uiMessage = static_cast<unsigned int>(aMsg);
        pMsg->bitForwarded = 0;
        pMsg->vector3[0] = arVector.x;
        pMsg->vector3[1] = arVector.y;
        pMsg->vector3[2] = arVector.z;
    }

    return pMsg;
}
}   // namespace f4m_141ad2080

// @f4 0x141ad2230
namespace f4m_141ad2230 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;
extern BSSpinLock DAT_145b0d300;
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned int previous;
};

class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer();

private:
    T* object;
};

enum SOUND_MSG { kStopAudioThread = 2 };

class BSSoundMessage {
public:
    BSSoundMessage(SOUND_MSG type, const NiPoint3& position)
        : iData(0), pData(nullptr), spData(), pNext(nullptr), pPrev(nullptr), uiID(0), uiMessage(type), bitForwarded(0)
    {
        vector3 = position;
    }

private:
    NiPoint3 vector3;
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    void Close();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

class BSAudioManagerThread : public BSThread {
public:
    void Signal()
    {
        if (hasSemaphore)
            ReleaseSemaphore(semaphore, 1, nullptr);
    }

    HANDLE semaphore;
    HANDLE handle;
    bool threadStateFlag;
    bool hasSemaphore;
};

class BSAudioManager {
protected:
    void StopAudioThread();

    int writeQueue;
    SoundMessageList* messages[2];
    SoundMessageStack* freeMessages;
    unsigned char managerState[0x180];
    BSAudioManagerThread* audioThread;
};

// src: PC_PDB_2019 0x141ad2230
void BSAudioManager::StopAudioThread()
{
    if (!audioThread)
        return;

    audioThread->Signal();
    {
        BSAutoLock<BSSpinLock> queueLock(DAT_145b0d300);
        BSSoundMessage* message;
        {
            MemoryContext memoryContext(0x2e);
            BSAutoLock<BSSpinLock> messageLock(DAT_145b0d300);
            message = freeMessages->Pop();
        }
        if (message)
            new (message) BSSoundMessage(kStopAudioThread, DAT_145c08da0);
        messages[writeQueue]->AddTail(message);
    }
    WaitForSingleObject(audioThread->handle, INFINITE);
    audioThread->Close();
}
}   // namespace f4m_141ad2230

// @f4 0x141ad2d50
namespace f4m_141ad2d50 {
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* pBlock, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class BSGameSound;
class BSMultisound;
class BSSoundInfo;
class BSISoundOutputModel;
class NiAVObject;
class NiPoint3;
template <class T> class NiPointer;
class SoundMessageList;
class SoundMessageStack;
namespace BSResource { struct ID; }

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual BSGameSound* UnknownVirtual18(const BSResource::ID& arID) = 0;
    virtual void UnknownVirtual20(BSGameSound* apSound) = 0;
};

extern BSAudio* DAT_145b0d210;  // _tPlatformInstanceS
extern BSSpinLock DAT_145b0d380;  // CacheSpinLock

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef H hash_policy_type;
    typedef A allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> >,8> > {};
template <class K, class V, class T> struct BSTHashMapTraits {};
template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<K,V,Table<K,V> >, public Table<K,V> {};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {};
template <class T, unsigned int N> class BSTSmallArray;

template <class T>
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    T value;
};

template <class T>
struct BSTListIterator
{
    explicit BSTListIterator(BSTListNode<T>* apNode) : pNode(apNode) {}
    BSTListIterator(const BSTListIterator& arOther) : pNode(arOther.pNode) {}
    BSTListIterator& operator=(const BSTListIterator& arOther)
    {
        if (this != &arOther)
            pNode = arOther.pNode;
        return *this;
    }
    bool operator!=(BSTListIterator arOther) const { return pNode != arOther.pNode; }
    T& operator*() const { return pNode->value; }
    BSTListNode<T>* pNode;
};

class BSTListHeapAllocator
{
};

template <class T, class A>
class BSTList : public A
{
public:
    typedef BSTListIterator<T> iterator;
    iterator begin() const { return iterator(pSentinel ? pSentinel->pNext : 0); }
    iterator end() const { return iterator(pSentinel); }
    BSTListNode<T>* pSentinel;
};

class BSAudioManager
{
protected:
    void ClearCache();
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*> OutputOverrideMap;
    BSTHashMap<const BSISoundOutputModel*, float> OPMFrequencyOverrideMap;
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;
    BSTHashMap<const NiAVObject*, NiPoint3> LocationOverrideMap;
    class SyncedPlaybackManager
    {
        BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> families;
    } SyncManager;
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
};

// src: PC_PDB_2019 0x141ad2d50
void BSAudioManager::ClearCache()
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    BSAutoLock<BSSpinLock> lock(DAT_145b0d380);
    BSTListIterator<BSGameSound*> iter = CachedSoundList.begin();
    while (iter != CachedSoundList.end()) {
        BSGameSound* sound = *iter;
        BSTListNode<BSGameSound*>* node = iter.pNode;
        BSTListNode<BSGameSound*>* next = node->pNext;
        node->pPrev->pNext = next;
        node->pNext->pPrev = node->pPrev;
        node->pPrev = 0;
        node->pNext = 0;
        MemoryManager::GetSingleton().Deallocate(node, false);
        iter = BSTListIterator<BSGameSound*>(next);
        DAT_145b0d210->UnknownVirtual20(sound);
    }
    uiCurrentCacheSize = 0;
}
}   // namespace f4m_141ad2d50
