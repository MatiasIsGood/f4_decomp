// src/f4staging/f4blk_1424a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1424aa0b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424aa0b0 {
#define BSTARRAY_SPECIAL_MEMBERS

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

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
};

template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        RefManager::Release(pPtr);
    }

    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

class BSActorPathingMessage
{
public:
    BSActorPathingMessage(unsigned int messageType, const BSTSmartPointer<BSPathingRequest>& pathRequest,
                          const BSTSmartPointer<BSPathingSolution>& pathSolution)
        : type(messageType), request(pathRequest), solution(pathSolution) {}

    // Field names are inferred from their use.
    unsigned int type;
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
};

template<unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char localBuffer[N];  // Inline element storage.
    };
    void* GetData() { return (capacity & 0x80000000u) ? localBuffer : heapBuffer; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, this->capacity & 0x7fffffffu, sizeof(T));
        if (index != uint32_t(-1))
            new (static_cast<T*>(this->GetData()) + index) T(item);
        return index;
    }
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool Push(const BSActorPathingMessage& message)
    {
        BSAutoLock<BSSpinLock> lock(queueLock);
        messages.Add(message);
        return true;
    }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<sizeof(BSActorPathingMessage)> > messages;
    BSSpinLock queueLock;
};

class PathingTaskData : public BSIntrusiveRefCounted
{
public:
    // Member names are guessed from their use and the destructor.
    BSTSmartPointer<BSPathingRequest> request;
    BSTSmartPointer<BSPathingSolution> solution;
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    BSTArray<void*> rayCastRequests;  // guessed name
    BSTArray<void*> rayCastResults;   // guessed name
    BSTSmartPointer<BSActorPathingMessageQueue> queue;
};

namespace BSContainer
{
    enum ForEachResult { kContinue = 1 };
}

namespace
{
    class ClearDataMapFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData);
    };

    // src: PC_PDB_2019 0x1424aa0b0
    BSContainer::ForEachResult ClearDataMapFunctor::operator()(BSPathingRequest*, const BSTSmartPointer<PathingTaskData>& aspTaskData)
    {
        BSActorPathingMessage message(1, aspTaskData->request, aspTaskData->solution);
        aspTaskData->queue->Push(message);
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_1424aa0b0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
