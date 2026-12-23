// src/f4staging/f4blk_1412e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1412e8980
namespace f4m_1412e8980 {
class BSTArrayHeapAllocator;
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool a_freeMemory);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace GameScript { namespace Internal {
class BroadcastEventManager {
public:
    void DropAllRunningData();

    BSSpinLock lock;
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> objects;   // +0x08
};
} }

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1412e8980 {
    explicit MemoryContextScope_1412e8980(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412e8980() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1412e8980
// Clears the running-data list under its lock, with the thread's memory context set to 0x12 meanwhile.
void GameScript::Internal::BroadcastEventManager::DropAllRunningData()
{
    MemoryContextScope_1412e8980 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    objects.Clear(true);
}
}   // namespace f4m_1412e8980

// @f4 0x1412e8d80
namespace f4m_1412e8d80 {
// src: PC_PDB_2019 0x1412e8d80
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
    uint32_t previous;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    bool operator==(const BSTSmartPointer& rhs) const { return pPtr == rhs.pPtr; }
    T* pPtr;
};

template <class T> class ObjectArray_1412e8d80
{
public:
    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    unsigned int FUN_1412e9e90(const T& arItem); // Add, BSTArray<BSTSmartPointer<BSScript::Object>,BSTArrayHeapAllocator>::Add
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

namespace GameScript { namespace Internal {

class BroadcastEventManager
{
public:
    void Register(const BSTSmartPointer<BSScript::Object>& apObject);
    BSSpinLock kLock;                                              // +0x00
    ObjectArray_1412e8d80<BSTSmartPointer<BSScript::Object> > kObjects; // +0x08
};

void BroadcastEventManager::Register(const BSTSmartPointer<BSScript::Object>& apObject)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLocker(kLock);
    if (kObjects.Find(apObject) == 0xFFFFFFFF)
        kObjects.FUN_1412e9e90(apObject);
}

} }
}   // namespace f4m_1412e8d80

// @f4 0x1412e8e60
namespace f4m_1412e8e60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Saves the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

void FUN_1412ea230(void* array, uint32_t index, uint32_t count);

namespace GameScript {
namespace Internal {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class BroadcastEventManager
{
public:
    void Unregister(const ObjectPtr& apObject);

    BSSpinLock EventLock;                                   // 0x00
    BSTArray<ObjectPtr, BSTArrayHeapAllocator> WantsEvents; // 0x08
};

// src: PC_PDB_2019 0x1412e8e60
void BroadcastEventManager::Unregister(const ObjectPtr& apObject)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(EventLock);

    uint32_t i = 0;
    BSTArray<ObjectPtr, BSTArrayHeapAllocator>* pWantsEvents = &WantsEvents;
    uint32_t index = (uint32_t)-1;
    unsigned __int64 byteOffset;
    const uint32_t count = pWantsEvents->GetSize();
    if (count != 0)
    {
        byteOffset = 0;
        for (; i < count && index == (uint32_t)-1; ++i)
        {
            BSScript::Object* candidate = *(BSScript::Object**)((char*)pWantsEvents->data + byteOffset);
            if (candidate == apObject.pPtr)
                index = i;
            byteOffset += sizeof(ObjectPtr);
        }
        if (index != (uint32_t)-1)
            FUN_1412ea230(pWantsEvents, index, 1);
    }
    (void)guard;
}

} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1412e8e60

// @f4 0x1412e8f40
namespace f4m_1412e8f40 {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T** appPtr) { _InterlockedIncrement(&(*appPtr)->uiRefCount); }
    template <class T>
    static void Release(T** appPtr)
    {
        if (_InterlockedDecrement(&(*appPtr)->uiRefCount) == 0)
            delete *appPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(&pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(&pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class F>
class BSTThreadScrapFunction;

namespace BSScript {
class Variable;
class IVirtualMachine;

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();  // +0x18
    virtual void EndMultiDispatch();    // +0x20

    volatile long uiRefCount;  // +0x08
};
}

namespace GameScript {
namespace Internal {
class BroadcastEventManager {
public:
    struct BroadcastFunctor {
        BSScript::IVirtualMachine* pVM;
        const BSFixedString* pEventName;
        const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>* pArgs;
        const BSTSmartPointer<BSScript::IStackCallbackFunctor>* pCallback;
    };

    void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                   const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                   const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const;

    mutable BSSpinLock EventLock;  // +0x00
    uint64_t WantsEvents;
};
}
}

void FUN_1412e9710(const uint64_t* apMap, GameScript::Internal::BroadcastEventManager::BroadcastFunctor& arFunctor);

// src: PC_PDB_2019 0x1412e8f40
void GameScript::Internal::BroadcastEventManager::Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                                                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                            const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> autoCallback(aspCallback);
    if (autoCallback)
        autoCallback->StartMultiDispatch();
    {
        BSAutoLock<BSSpinLock> kAutoLock(EventLock);
        BroadcastFunctor kFunctor = { &arVM, &aEventName, &aArguments, &aspCallback };
        FUN_1412e9710(&WantsEvents, kFunctor);
    }
    if (autoCallback)
        autoCallback->EndMultiDispatch();
}
}   // namespace f4m_1412e8f40
