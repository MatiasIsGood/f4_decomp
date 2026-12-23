// src/f4staging/f4blk_142740000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x142741940
namespace f4m_142741940 {
extern uint32_t DAT_14380e1f4;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObj) : pPtr(0)
    {
        if (apObj)
        {
            pPtr = apObj;
            apObj->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        if (arOther.pPtr)
        {
            pPtr = arOther.pPtr;
            pPtr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (pPtr->DecRef() == 0)
            {
                delete pPtr;
            }
        }
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
        , pTable(0)
    {
    }

    ScrapHeap* pScrapHeap;
    Entry* pTable;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableKernel
{
public:
    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pSentinel(&DAT_14380e1f4)
    {
    }

    uint32_t uiPadding;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
};

template <class Traits>
class BSTScatterTableBase;

namespace BSScript
{
    class Variable
    {
    public:
        uint64_t type;
        uint64_t value;
    };
}

typedef BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage>
    PropertyValueEntry;

typedef BSTScatterTableTraits<
    BSFixedString,
    BSScript::Variable,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<PropertyValueEntry>,
    8> PropertyValueTraits;

template <>
class BSTScatterTableBase<PropertyValueTraits>
    : public BSTScatterTableKernel<PropertyValueTraits>
    , public BSTScatterTableScrapAllocator<PropertyValueEntry>
{
public:
    uint32_t size() const { return uiSize - uiFree; }

protected:
    ~BSTScatterTableBase();
};

struct BSTScrapHashMapHeader
{
    uint64_t header;
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScrapHashMapHeader, public BSTScatterTableBase<PropertyValueTraits>
{
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

        long refCount;
        uint32_t flags;
        BSFixedString kName;
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class Object
    {
    public:
        uint64_t GetHandle() const;
        bool IsLockedForReset() const { return (flags18 & ~1ull) != 0; }
        BSTSmartPointer<ObjectTypeInfo> GetTypeInfo() const { return spTypeInfo; }
        void UnlockForReset();

        uint64_t header;
        BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
        uint64_t field10;
        uint64_t flags18;

    private:
        friend class Internal::VirtualMachine;
        void Reset(uint32_t auiNumProperties);
    };

    class ObjectBindPolicy
    {
    public:
        void GetInitialPropertyValues(
            uint64_t aHandle,
            const BSFixedString& arClassName,
            BSTScrapHashMap<BSFixedString, Variable>& arPropertyValues,
            uint32_t& aruiFailedCount) const;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        uint64_t vmField08;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual void vfunc00() = 0;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void vfunc30() = 0;
        virtual void vfunc38() = 0;
        virtual void vfunc40() = 0;
        virtual void vfunc48() = 0;
        virtual void SetPropertyValues(
            const BSTSmartPointer<Object>& arObject,
            BSTScrapHashMap<BSFixedString, Variable>& arPropertyValues,
            bool abClear,
            bool abReset) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            uint64_t field18;
            uint64_t field20;
            uint64_t field28;
            uint64_t field30;
            uint64_t field38;
            uint64_t field40;
            uint64_t field48;
            uint64_t field50;
            uint64_t field58;
            uint64_t field60;
            uint64_t field68;
            uint64_t field70;
            uint64_t field78;
            uint64_t field80;
            uint64_t field88;
            uint64_t field90;
            ObjectBindPolicy* pObjectBindPolicy;

        private:
            bool AttemptObjectReset(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObjToReset);
        };
    }
}

void FUN_1426ed430(BSScript::Object* apObject);

// src: PC_PDB_2019 0x142741940
bool BSScript::Internal::VirtualMachine::AttemptObjectReset(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToReset)
{
    bool bResult = false;
    if (!apObjToReset->IsLockedForReset())
    {
        uint64_t handle = apObjToReset->GetHandle();
        BSTSmartPointer<ObjectTypeInfo> spTypeInfo(apObjToReset->spTypeInfo);
        BSTScrapHashMap<BSFixedString, Variable> kpropertyValues;
        uint32_t uifailedConversionCount = 0;

        pObjectBindPolicy->GetInitialPropertyValues(
            handle, spTypeInfo->kName, kpropertyValues, uifailedConversionCount);
        apObjToReset->Reset(kpropertyValues.size());
        SetPropertyValues(apObjToReset, kpropertyValues, false, true);
        FUN_1426ed430(apObjToReset.pPtr);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_142741940

// @f4 0x142741d00
namespace f4m_142741d00 {
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* data() { return static_cast<T*>(BSTArrayHeapAllocator::data); }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (data() + index) T(arItem);
    }
};

namespace BSScript {

class Stack : public BSIntrusiveRefCounted {
public:
    ~Stack();

    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    virtual ~IFuncCallQuery();
};

struct SuspendedStack {
    SuspendedStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery) : spStack(apStack), spQuery(apQuery) {}

    BSTSmartPointer<Stack> spStack;           // 00
    BSTSmartPointer<IFuncCallQuery> spQuery;  // 08
};

template <class T, uint32_t N>
class BSTCommonStaticMessageQueue {
public:
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arMessage);
};

class VirtualMachine {
public:
    bool SuspendStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery);

    char pad0000[0xbd30];
    BSSpinLock kSuspendQueueLock;                                              // bd30
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;         // bd38
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;                         // bd40
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;        // bd48
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;                        // bd50
};

// src: PC_PDB_2019 0x142741d00
bool VirtualMachine::SuspendStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery)
{
    MemoryContextScope scope(0x12);
    BSAutoLock<BSSpinLock> locker(kSuspendQueueLock);
    bool bsuspended = pStacksToSuspend->Push(SuspendedStack(apStack, apQuery));
    if (!bsuspended) {
        pStacksToSuspendOverflow->push_back(SuspendedStack(apStack, apQuery));
        bsuspended = true;
    }
    return bsuspended;
}

}
}
}   // namespace f4m_142741d00

// @f4 0x142741f50
namespace f4m_142741f50 {
// The thread's memory context (see Setting.h).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under a memory context for the lifetime of the object.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& back() { return ((T*)data)[size - 1]; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveLast();
    void Clear(bool abFreeMemory);
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

template <class T, unsigned int SIZE>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
};

namespace BSScript
{
    namespace Internal
    {
        struct SuspendedStack
        {
            SuspendedStack& operator=(const SuspendedStack& arOther);

            void* pStack;
            void* pFuncCallQuery;
        };

        class VirtualMachine
        {
        public:
            bool PopNextStackToResume(SuspendedStack& arkSuspendedStack);

            unsigned char pad0000[0x82bc];
            bool bOverstressed;
            bool bInitialized;
            unsigned char pad82be[0xbd38 - 0x82be];
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToResumeOverflow;
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;
        };
    }
}

// Takes the next suspended stack to resume: from the queue, else from the overflow array
// (oldest first while overstressed, newest first otherwise).
// src: PC_PDB_2019 0x142741f50
bool BSScript::Internal::VirtualMachine::PopNextStackToResume(SuspendedStack& arkSuspendedStack)
{
    ScopedMemoryContext kContext(0x12);
    bool bResult = pStacksToResume->TryPop(arkSuspendedStack);
    if (!bResult && pStacksToResumeOverflow->size > 0)
    {
        if (bOverstressed)
        {
            arkSuspendedStack = (*pStacksToResumeOverflow)[0];
            pStacksToResumeOverflow->Remove(0, 1);
        }
        else
        {
            arkSuspendedStack = pStacksToResumeOverflow->back();
            pStacksToResumeOverflow->RemoveLast();
        }
        bResult = true;
        if (pStacksToResumeOverflow->size == 0)
            pStacksToResumeOverflow->Clear(true);
    }
    return bResult;
}
}   // namespace f4m_142741f50
