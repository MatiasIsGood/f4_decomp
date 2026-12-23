// src/f4staging/f4blk_141600000_8_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmallArray_SpellItem_1.h"

// @f4 0x1416086a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416086a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019
class BSFixedString
{
public:
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int reserve)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::InitialReserve(allocator, reserve, sizeof(T));
    }

    ~BSTArray()
    {
        T* item = static_cast<T*>(Allocator::QBuffer());
        if (item)
        {
            // Q14: Test the element count before widening the loop counter.
            if (size)
            {
                size_t remaining = size;
                do
                {
                    item->~T();
                    ++item;
                } while (--remaining);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

typedef BSTTuple<BSFixedString, BSFixedString> GraphEvent; // src: reasoned name

// src: PC_PDB_2019
struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->uiRefCount);
    }

    template <class T>
    static void Release(T*& object)
    {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
};

// src: PC_PDB_2019
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* object = other.pPtr;
        if (pPtr != object)
        {
            if (object)
                RefCount::Acquire(object);
            T* previous = pPtr;
            pPtr = object;
            if (previous)
                RefCount::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

private:
    T* pPtr;
};

class BSAnimationGraphManager;

// src: PC_PDB_2019
class BShkbAnimationGraph : public BSIntrusiveRefCounted
{
public:
    virtual ~BShkbAnimationGraph();

private:
    friend class BSAnimationGraphManager;
    bool ReceiveRequestImpl(const BSFixedString& event, BSScrapArray<GraphEvent>* queue);
    void BroadcastQueuedEventsImpl(const BSScrapArray<GraphEvent>& queue);
};

// src: PC_PDB_2019
template <class T, unsigned int InlineCount>
class BSTSmallArray
{
public:
    T& operator[](unsigned int index)
    {
        return (usingInlineStorage ? reinterpret_cast<T*>(&inlineStorage) : heapStorage)[index];
    }

private:
    unsigned int capacity : 31;
    unsigned int usingInlineStorage : 1;
    union
    {
        T* heapStorage;
        typename std::aligned_storage<sizeof(T) * InlineCount, __alignof(T)>::type inlineStorage;
    };

public:
    unsigned int size;
};

struct BSAnimationGraphEvent;
class BSAnimationGraphChannel;
class hkbVariableValue;
struct AnimVariableCacheInfo;

// src: PC_PDB_2019
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 layout and cache helper signatures
class BSAnimationGraphVariableCache
{
    BSTArray<AnimVariableCacheInfo> namedVariables;
    BSTArray<hkbVariableValue*> indexedVariables;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSSpinLock& lock;
};

// src: PC_PDB_2019
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    unsigned int ProcessGraphEvent(const BSFixedString& arEvt);
    bool SendEventToSubManagers(const BSFixedString& arEvt);

private:
    class DependentManagerSmartPtr;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel> > spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel> > spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    BSTArray<GraphEvent> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned int uiActiveGraph;
    unsigned int uiGenerateDepth;
};

void FUN_14160a4d0(BSScrapArray<GraphEvent>& source, BSTArray<GraphEvent>& destination);

// src: PC_PDB_2019 0x1416086a0
unsigned int BSAnimationGraphManager::ProcessGraphEvent(const BSFixedString& arEvt)
{
    unsigned int result = 0;
    BSScrapArray<GraphEvent> eventQueueA;
    eventQueueA.InitialReserve(32);
    BSTSmartPointer<BShkbAnimationGraph> spactiveGraph;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (uiActiveGraph < spGraphA.size)
        {
            const BSTSmartPointer<BShkbAnimationGraph>& activeGraph = spGraphA[uiActiveGraph];
            if (activeGraph)
            {
                spactiveGraph = activeGraph;
                if (spGraphA[uiActiveGraph]->ReceiveRequestImpl(arEvt, &eventQueueA))
                    result = 1;
            }
        }
    }

    SendEventToSubManagers(arEvt);
    if (eventQueueA.size != 0)
    {
        if (uiGenerateDepth > 0)
            FUN_14160a4d0(eventQueueA, EventQueueA);
        else if (spactiveGraph)
            spactiveGraph->BroadcastQueuedEventsImpl(eventQueueA);
    }
    return result;
}
}   // namespace f4m_1416086a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141608a90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141608a90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019, intrusive policy named in the function signature.
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* ptr)
    {
        if (ptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            delete ptr;
        }
    }
};

// src: PC_PDB_2019, pointer layout and policy from the function signature.
template <class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        RefCount<T>::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        RefCount<T>::Release(pPtr);
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019, channel type from the function signature.
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
};

// src: PC_PDB_2019, graph list element and event sink type.
class BShkbAnimationGraph;
struct BSAnimationGraphEvent;

// src: PC_PDB_2019, the event queue stores pairs of fixed strings.
template <class First, class Second>
struct BSTTuple;

// src: PC_PDB_2019, single-element graph array layout.
template <class T>
class BSTSmallArray<T, 1> : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)> > {
};

class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPtr;
typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> ChannelArray;
typedef BSTArray<ChannelPtr, BSScrapArrayAllocator> ScrapChannelArray;

bool FUN_141609cd0(const ChannelArray* source, ScrapChannelArray& destination);

// src: PC_PDB_2019, animation variable cache layout.
struct AnimVariableCacheInfo;
struct hkbVariableValue;
class BSAnimationGraphVariableCache {
public:
    BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCacheA;
    BSTArray<hkbVariableValue*, BSTArrayHeapAllocator> VariableQuickLookupA;
    BSSpinLock& rLock;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> spGraphToCacheFor;
};

// src: PC_PDB_2019, manager layout.
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019, dependent pointer type. Its low bit stores a flag.
    class DependentManagerSmartPtr {
    public:
        BSAnimationGraphManager* get() const
        {
            return reinterpret_cast<BSAnimationGraphManager*>(taggedPtr & ~uintptr_t(1));
        }

    private:
        uintptr_t taggedPtr;
    };

    bool AddDependentManager(const ManagerPtr& aspGraphManager,
                             const ChannelArray& arAdditionalChannelsToLink);

private:
    template <class Allocator>
    bool RegisterChannelsHelper(const BSTArray<ChannelPtr, Allocator>& channels,
                                ChannelArray* bumpedChannels);

    ChannelArray spBoundChannelA;
    ChannelArray spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

typedef BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> DependentManagerArray;
uint32_t FUN_141609910(DependentManagerArray* managers, ManagerPtr manager, bool bindChannels);


// src: PC_PDB_2019 0x141608a90
bool BSAnimationGraphManager::AddDependentManager(const ManagerPtr& aspGraphManager,
                                                 const ChannelArray& arAdditionalChannelsToLink)
{
    const uint32_t additionalCount = arAdditionalChannelsToLink.size;
    const uint32_t boundCount = spBoundChannelA.size;
    ScrapChannelArray channelsToBind;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&channelsToBind);
        channelsToBind.InitialReserve(functor, boundCount + additionalCount, sizeof(ChannelPtr));
    }
    FUN_141609cd0(&spBoundChannelA, channelsToBind);
    FUN_141609cd0(&arAdditionalChannelsToLink, channelsToBind);

    bool result;
    {
        BSAutoLock<BSSpinLock> lock(slDependentManagerLock);
        DependentManagerArray& managers = spSubManagersA;  // Q14: Share the array reference across lookup and insertion.
        const uint32_t noIndex = UINT32_MAX;
        uint32_t index = noIndex;
        for (uint32_t i = 0; i < managers.size && index == noIndex; ++i) {
            if (aspGraphManager.get() == static_cast<DependentManagerSmartPtr*>(managers.data)[i].get()) {
                index = i;
            }
        }

        result = index != noIndex;
        if (aspGraphManager.get() && !result) {
            FUN_141609910(&managers, aspGraphManager, true);
            {
                BSAutoLock<BSSpinLock> updateLock(aspGraphManager->slUpdateLock);
                aspGraphManager->RegisterChannelsHelper(channelsToBind, &aspGraphManager->spBumpedChannelA);
            }
            result = true;
        }
    }
    ChannelPtr* items = static_cast<ChannelPtr*>(channelsToBind.data);
    if (items) {
        const uint32_t count = channelsToBind.size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~ChannelPtr();
        }
        channelsToBind.Deallocate();
        channelsToBind.size = 0;
    }
    return result;
}
}   // namespace f4m_141608a90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
