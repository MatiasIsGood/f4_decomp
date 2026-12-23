// src/f4staging/f4blk_140f30000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140f3dd00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f3dd00 {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
// MemoryManager::UpdateInitState (protected static in the game)
void FUN_141b0f450(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// The part of a BSTSmallArray allocator shared by every buffer size.  src: PDB (class name, Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity;   // the top bit is set while the items live in the local buffer
};

// src: PDB (class name and template argument)
template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator() { uiCapacity = 0x80000000; }
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::GetBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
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
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

class BSActorPathingMessage;

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > kMessages;   // +0x08
    InitializedSpinLock kLock;                                                    // +0x30
};

class MovementPlannerAgentWarp
{
public:
    virtual ~MovementPlannerAgentWarp();
    virtual void ResetStateToIdle();

    char cUnk08[0x70];
    BSTSmartPointer<BSActorPathingMessageQueue> spIncomingQueue;   // +0x78
    BSTSmartPointer<BSActorPathingMessageQueue> spOutgoingQueue;   // +0x80
    char cUnk88[0x8];
    unsigned int eState;                                           // +0x90
    char cUnk94[0xC];
    bool bUnkA0;
};

// src: PC_PDB_2019 0x140f3dd00
void MovementPlannerAgentWarp::ResetStateToIdle()
{
    if (eState == 2)
    {
        spIncomingQueue = new BSActorPathingMessageQueue;
        spOutgoingQueue = new BSActorPathingMessageQueue;
    }
    bUnkA0 = false;
    eState = 0;
}
}   // namespace f4m_140f3dd00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
