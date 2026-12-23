// src/f4staging/f4blk_1412c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include <emmintrin.h>

// @f4 0x1412cb080
namespace f4m_1412cb080 {
// src: PC_PDB_2019 (GameScript::AnimCallbackMgr::AddLatent)

// src: PC_PDB_2019 (TLS memory context at .tls+0x9c0)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = auiContext;
    }
    ~AutoMemContext() {
        DAT_146a8c9c0 = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0) {
            delete apPtr;
        }
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount<T>::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        RefCount<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace GameScript {
namespace Internal {

// src: PC_PDB_2019 (GameScript::Internal::LatentAnimationCallback)
class LatentAnimationCallback {
public:
    LatentAnimationCallback(uint32_t auiWaitingCount, uint32_t auiStackID, BSScript::IVirtualMachine* apVM)
        : uiRefCount(0), uiWaitingCount(auiWaitingCount), uiStackID(auiStackID), spVM(apVM) {
        if (spVM.pPtr) BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Acquire(spVM.pPtr);
    }
    ~LatentAnimationCallback() {
        BSTSmartPointerIntrusiveRefCount<BSScript::IVirtualMachine>::Release(spVM.pPtr);
    }

    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apMemory) {
        MemoryManager::Instance().Deallocate(apMemory, false);
    }

    uint32_t uiRefCount;
    uint32_t uiWaitingCount;
    uint32_t uiStackID;
    struct VMPtr { BSScript::IVirtualMachine* pPtr; explicit VMPtr(BSScript::IVirtualMachine* p) : pPtr(p) {} } spVM;
};

// src: PC_PDB_2019 (GameScript::Internal::AnimationCallbacks)
class AnimationCallbacks : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t auiFlags);
    void AddLatent(
        const BSFixedString& arEventName,
        const BSTSmartPointer<LatentAnimationCallback, ::BSTSmartPointerIntrusiveRefCount>& arCallback);
};

} // namespace Internal
} // namespace GameScript

// Plain handle specialization for LatentAnimationCallback so the pointer stays live across AddLatent
// (in the original TU, AnimationCallbacks::AddLatent was visible to the compiler and did not modify arCallback).
template <>
struct BSTSmartPointerIntrusiveRefCount<GameScript::Internal::AnimationCallbacks> {
    static void Acquire(GameScript::Internal::AnimationCallbacks* apPtr) {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(GameScript::Internal::AnimationCallbacks*& apPtr) {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0) {
            apPtr->DeleteThis(1);
        }
    }
};

template <>
class BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, ::BSTSmartPointerIntrusiveRefCount> {
public:
    GameScript::Internal::LatentAnimationCallback* pPtr;
};

namespace GameScript {

// src: PC_PDB_2019 (GameScript::AnimCallbackMgr)
class AnimCallbackMgr {
public:
    struct AnimEvent {
        uint32_t uiHandle;
        uint32_t uiPad;
        BSFixedString sEventName;
    };

    bool AddLatent(
        const BSTArray<AnimEvent, BSTArrayHeapAllocator>& arEvents,
        BSScript::IVirtualMachine* apVM,
        uint32_t auiStackID);

private:
    bool GetOrCreateCallback(
        uint32_t auiHandle,
        BSTSmartPointer<Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount>& arCallbacks);

    uint32_t uiPad0;
    BSSpinLock kLock;
};

bool AnimCallbackMgr::AddLatent(
    const BSTArray<AnimEvent, BSTArrayHeapAllocator>& arEvents,
    BSScript::IVirtualMachine* apVM,
    uint32_t auiStackID) {
    AutoMemContext kMemContext(0x12);
    BSTSmartPointer<Internal::AnimationCallbacks, ::BSTSmartPointerIntrusiveRefCount> spCallbacks;

    struct LatentHandle {
        Internal::LatentAnimationCallback* pPtr;
        explicit LatentHandle(Internal::LatentAnimationCallback* apPtr) : pPtr(apPtr) {
            if (pPtr) {
                BSTSmartPointerIntrusiveRefCount<Internal::LatentAnimationCallback>::Acquire(pPtr);
            }
        }
        ~LatentHandle() {
            BSTSmartPointerIntrusiveRefCount<Internal::LatentAnimationCallback>::Release(pPtr);
        }
    };
    Internal::LatentAnimationCallback* pLatent =
        new Internal::LatentAnimationCallback(arEvents.size, auiStackID, apVM);
    BSTSmartPointer<Internal::LatentAnimationCallback, ::BSTSmartPointerIntrusiveRefCount> spLatent;
    spLatent.pPtr = pLatent;
    LatentHandle hLatent(pLatent);

    bool bSuccess = true;
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    for (uint32_t i = 0; i < arEvents.size && bSuccess; ++i) {
        const AnimEvent* pEvents = reinterpret_cast<const AnimEvent*>(arEvents.data);
        bSuccess = GetOrCreateCallback(pEvents[i].uiHandle, spCallbacks) && spCallbacks;
        if (bSuccess) {
            spCallbacks->AddLatent(reinterpret_cast<const AnimEvent*>(arEvents.data)[i].sEventName, spLatent);
        }
    }
    return bSuccess;
}

} // namespace GameScript
}   // namespace f4m_1412cb080

// @f4 0x1412cb290
namespace f4m_1412cb290 {
struct BSAnimationGraphEvent;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
class Object;
}

namespace GameScript
{
namespace Internal
{
// src: PC_PDB_2019 (GameScript::Internal::AnimationCallbacks : BSTEventSink<BSAnimationGraphEvent>, BSIntrusiveRefCounted)
class AnimationCallbacks : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationCallbacks();

    void AddEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);   // 0x1412ca360
};
}

// src: PC_PDB_2019 (GameScript::AnimCallbackMgr, 64 bytes)
class AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct AnimEvent
    {
        unsigned int uiFormID;
        BSFixedString sEventName;
    };

    bool AddEvent(const AnimEvent& akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj);

private:
    // Q14: noalias models whole-program knowledge that GetOrCreateCallback does not retain the out-parameter's address
    __declspec(noalias) bool GetOrCreateCallback(unsigned int auiFormID, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& apCallbacks);   // 0x1412cbe00

public:
    BSSpinLock kWaitingObjectsLock;            // 0x04
};

// src: PC_PDB_2019 0x1412cb290
bool AnimCallbackMgr::AddEvent(const AnimEvent& akEvent, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apTargetObj)
{
    bool bResult = false;
    if (apTargetObj)
    {
        BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> kcallbacks;
        BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
        bResult = GetOrCreateCallback(akEvent.uiFormID, kcallbacks) && kcallbacks;
        if (bResult)
        {
            kcallbacks->AddEvent(akEvent.sEventName, apTargetObj);
        }
    }
    return bResult;
}
}
}   // namespace f4m_1412cb290

// @f4 0x1412cb380
namespace f4m_1412cb380 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

// The memory contexts the game files allocations under; their names are not known here.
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

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = aRhs.pPtr;
            if (pPtr)
                pPtr->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pPtr;
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHash, const typename Traits::key_type& akKey, V& aValue) const
    {
        const entry_type* pFound = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const typename Traits::key_type& akKey, typename Traits::value_type& aValue) const
    {
        return this->GetAt(pTable, this->Hash(akKey), akKey, aValue);
    }

    unsigned int size() const { return this->uiSize - this->uiFree; }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::key_type key_type;

    unsigned int size() const { return kTable.size(); }
    bool GetAt(const key_type& akKey, typename Traits::value_type& aValue) const { return kTable.GetAtImpl(akKey, aValue); }

    bool Remove(const key_type& akKey);

    unsigned long long uiUnknown00;   // meaning unknown
    typename Traits::table_type kTable;   // name is a guess
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript { class Object; }

namespace GameScript
{
    namespace Internal
    {
        class CallbackList;

        class AnimationCallbacks
        {
        public:
            virtual ~AnimationCallbacks();

            void RemoveEvent(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& aspTargetObj);

            void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
            void DecRefCount()
            {
                if (_InterlockedDecrement(&uiRefCount) == 0)
                    delete this;
            }

            volatile long uiRefCount;   // +08
            BSTHashMap<BSFixedString, BSTSmartPointer<CallbackList>, BSTDefaultScatterTable> kEventCallbacks;   // +10, name is a guess
        };
    }

    class AnimCallbackMgr
    {
    public:
        struct AnimEvent
        {
            unsigned int uiFormID;
            BSFixedString sEventName;
        };

        void RemoveEvent(const AnimEvent& aEvent, const BSTSmartPointer<BSScript::Object>& aspTargetObj);

    private:
        unsigned int uiUnknown0;   // meaning unknown
        BSSpinLock kWaitingObjectsLock;   // +04
        BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks>, BSTDefaultScatterTable> kWaitingObjects;   // +10
    };

    // src: PC_PDB_2019 0x1412cb380
    void AnimCallbackMgr::RemoveEvent(const AnimEvent& aEvent, const BSTSmartPointer<BSScript::Object>& aspTargetObj)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
        BSTSmartPointer<Internal::AnimationCallbacks> spCallbacks;
        if (aspTargetObj.pPtr)
        {
            BSAutoLock<BSSpinLock> kLock(kWaitingObjectsLock);
            if (kWaitingObjects.GetAt(aEvent.uiFormID, spCallbacks) && spCallbacks.pPtr)
            {
                spCallbacks.pPtr->RemoveEvent(aEvent.sEventName, aspTargetObj);
                if (spCallbacks.pPtr->kEventCallbacks.size() == 0)
                    kWaitingObjects.Remove(aEvent.uiFormID);
            }
        }
    }
}
}   // namespace f4m_1412cb380

// @f4 0x1412cb4e0
namespace f4m_1412cb4e0 {
// src: reasoned names for the data copied under the spin lock.
struct UpdateState;
struct ReferencedResource;

struct ResourceHandle {
    ReferencedResource* resource;
};

struct UpdateBuffer {
    void* allocator;
    void* inlineStorage;
    void** storage;
    void* overflow;
    __m128i bounds;
    void* entries;
    uint32_t count;
    ReferencedResource* resource;
};

struct UpdateTarget {
    void UpdateResourceState(const ResourceHandle& source);

    uint32_t flags;
    BSSpinLock lock;
    uint64_t revision;
    UpdateState* state;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0; // src: reasoned name
// src: reasoned name for the scoped change to the allocation context.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    void Restore() const
    {
        DAT_146a8c9c0 = previous;
    }

private:
    uint32_t previous;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b13830(void** allocator);
void FUN_1412cfdc0(UpdateBuffer* buffer);
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount);
void FUN_1412cd160(UpdateState** state, UpdateBuffer* buffer);
void FUN_1426ed160(ReferencedResource* resource);
int FUN_1426ed210(ReferencedResource* resource);
void FUN_1426ebfa0(ReferencedResource* resource);
void FUN_141b0f450(MemoryManager* manager, int* initializationState);

class ScopedStateLock {
public:
    explicit ScopedStateLock(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }

    ~ScopedStateLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

private:
    BSSpinLock* lock;
};

// src: reasoned name from the locked state update and reference management.
void UpdateTarget::UpdateResourceState(const ResourceHandle& source)
{
    ScopedMemoryContext memoryContext(0x12);

    UpdateBuffer buffer;
    FUN_141b13830(&buffer.allocator);
    buffer.bounds = _mm_setzero_si128();
    ReferencedResource* incomingResource = source.resource;
    buffer.inlineStorage = nullptr;
    buffer.overflow = nullptr;
    buffer.entries = nullptr;
    buffer.storage = &buffer.inlineStorage;
    buffer.count = 0;
    buffer.resource = incomingResource;
    if (buffer.resource)
        FUN_1426ed160(buffer.resource);

    {
        ScopedStateLock stateLock(&lock);
        FUN_1412cd160(&state, &buffer);
    }

    ReferencedResource* resource = buffer.resource;
    if (resource && FUN_1426ed210(resource) == 0) {
        FUN_1426ebfa0(resource);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(resource, false);
    }
    FUN_1412cfdc0(&buffer);
    memoryContext.Restore();
}
}   // namespace f4m_1412cb4e0

// @f4 0x1412cb620
namespace f4m_1412cb620 {
namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        uint64_t uiData00;
        uint64_t uiData08;
        char* pCurrent;  // +0x10
    };

    virtual ~BSStorage();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const void* apData);  // +0x28

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& arData)
    {
        BSStorageDefs::ErrorCode eCode;
        if (bStreamBuffer && pStreamBuffer) {
            eCode = PrepareStreamBuffer(sizeof(T));
            if (eCode == BSStorageDefs::kSuccess) {
                StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = arData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eCode = Write(sizeof(T), &arData);
        }
        return eCode;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiSize);

public:
    uint64_t uiData08;
    StreamBuffer* pStreamBuffer;  // +0x10
    bool bStreamBuffer;           // +0x18
};

namespace BSScript {
class IVMSaveLoadInterface;
}

namespace GameScript {
class AnimCallbackMgr {
public:
    class EventMap {
    public:
        uint32_t Size() const { return uiSize - uiFreeCount; }

        uint32_t uiData00;
        uint32_t uiSize;       // +0x04
        uint32_t uiFreeCount;  // +0x08
        uint32_t uiFreeOffset;
        void* pEndOfList;
        uint64_t uiData18;
        void* pEntries;
    };

    struct SaveFunctor {
        bool bResult;
        BSStorage* pStorage;
        const BSScript::IVMSaveLoadInterface* pInterface;
    };

    bool SaveGame(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const;

    uint32_t uiData00;
    mutable BSSpinLock kWaitingObjectsLock;  // +0x04
    uint32_t uiData0C;
    uint64_t uiData10;
    EventMap kEvents;  // +0x18
};
}

void FUN_1412cdfc0(const GameScript::AnimCallbackMgr::EventMap* apMap, GameScript::AnimCallbackMgr::SaveFunctor& arFunctor);

// src: PC_PDB_2019 0x1412cb620
bool GameScript::AnimCallbackMgr::SaveGame(const BSScript::IVMSaveLoadInterface& akSaveLoadInterface, BSStorage& arkStorage) const
{
    BSAutoLock<BSSpinLock> kAutoLock(kWaitingObjectsLock);
    uint32_t uiCount = kEvents.Size();
    bool bResult = arkStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveFunctor kfunctor;
        kfunctor.bResult = true;
        kfunctor.pStorage = &arkStorage;
        kfunctor.pInterface = &akSaveLoadInterface;
        FUN_1412cdfc0(&kEvents, kfunctor);
        bResult = kfunctor.bResult;
    }
    return bResult;
}
}   // namespace f4m_1412cb620

// @f4 0x1412cba80
namespace f4m_1412cba80 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    uint64_t unk00;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : unk08(0), unk10(&unk08), unk18(0), unk20(_mm_setzero_si128()), unk30(0), unk38(0) {}
    ~BSTObjectArena();

    uint64_t unk08;
    uint64_t* unk10;
    uint64_t unk18;
    __m128i unk20;   // Q14: a 16-byte field the game zeroes in one SSE store; its real type is not known
    uint64_t unk30;
    uint32_t unk38;
};

namespace GameScript {
namespace Internal {

class AnimationCallbacks {
public:
    virtual ~AnimationCallbacks();
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

}
}

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> CallbacksPointer;

struct CallbacksEntry {
    unsigned int first;
    CallbacksPointer second;
    CallbacksEntry* next;

    ~CallbacksEntry() { next = 0; }
};

extern "C" void FUN_1412d2cd0(const unsigned int& key, CallbacksPointer& value);

struct CallbacksTable {
    __forceinline void Clear()
    {
        CallbacksEntry* entry = entries;
        if (entry) {
            uint32_t count = size;
            while (count) {
                --count;
                if (entry->next) {
                    FUN_1412d2cd0(entry->first, entry->second);
                    entry->~CallbacksEntry();
                }
                ++entry;
            }
        } else {
            size = 0;
        }
        freeCount = size;
        lastFree = size;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    CallbacksEntry* sentinel;
    uint64_t unk18;
    CallbacksEntry* entries;
};

namespace GameScript {

struct DropAllRunningDataFunctor {
    BSTObjectArena<CallbacksPointer, BSTObjectArenaScrapAlloc, 32>& objsToDestruct;
};

}

extern "C" void FUN_1412cddd0(const CallbacksTable* table, const GameScript::DropAllRunningDataFunctor& functor);

namespace GameScript {

class AnimCallbackMgr {
public:
    void DropAllRunningData();

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    uint64_t unk10;
    CallbacksTable kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cba80
void AnimCallbackMgr::DropAllRunningData()
{
    AutoMemContext context(0x12);
    BSTObjectArena<CallbacksPointer, BSTObjectArenaScrapAlloc, 32> objsToDestruct;
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    DropAllRunningDataFunctor functor = { objsToDestruct };
    FUN_1412cddd0(&kWaitingObjects, functor);
    kWaitingObjects.Clear();
}

}
}   // namespace f4m_1412cba80

// @f4 0x1412cbd10
namespace f4m_1412cbd10 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript {
namespace Internal {

class AnimationCallbacks {
public:
    void ReceivedEvent(const BSFixedString& aEvent);
    unsigned int GetHandle() const { return uiHandle; }
    bool IsComplete() const { return uiReceived == uiExpected; }
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiHandle;
    uint64_t unk10;
    uint32_t unk18;
    volatile uint32_t uiReceived;   // Q14: volatile, so it is read before uiExpected
    uint32_t uiExpected;
};

}

class AnimCallbackMgr {
public:
    void ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent);

    uint32_t unk00;
    BSSpinLock kWaitingObjectsLock;
    BSTHashMap<unsigned int, BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingObjects;
};

// src: PC_PDB_2019 0x1412cbd10
void AnimCallbackMgr::ProcessAnimationEvent(const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>& aspSender, const BSFixedString& aEvent)
{
    BSAutoLock<BSSpinLock> lock(kWaitingObjectsLock);
    aspSender->ReceivedEvent(aEvent);
    if (aspSender->uiReceived == aspSender->uiExpected) {
        AutoMemContext context(0x12);
        unsigned int handle = aspSender->uiHandle;
        kWaitingObjects.RemoveAt(handle);
    }
}

}
}   // namespace f4m_1412cbd10
