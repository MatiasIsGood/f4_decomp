// src/f4staging/f4blk_1412d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412d1940
namespace f4m_1412d1940 {
// src: PC_PDB_2019 0x1412d1940
// Latent animation callbacks: AddLatent appends one smart pointer to the
// list's latent-callback array while the thread's scratch heap is selected.

// The thread's current scratch-heap id (a thread-local word).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Private stand-ins until include/ has these types (Q5).
// The engine's reference-counted base (refcount at offset 0).
class BSIntrusiveRefCounted
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace GameScript
{
namespace Internal
{
    // src: PC_PDB_2019 (GameScript::Internal::LatentAnimationCallback)
    class LatentAnimationCallback : public BSIntrusiveRefCounted
    {
    };
}
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount): the pointer policy that
// keeps the pointee's own reference count.
struct BSTSmartPointerIntrusiveRefCount
{
    static void AddRef(GameScript::Internal::LatentAnimationCallback* apObject)
    {
        apObject->IncRefCount();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer): a strong pointer to a reference-counted object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            TRefCountPolicy::AddRef(arOther.pPtr);
        return *this;
    }

    T* pPtr;
};

namespace GameScript
{
namespace Internal
{
    typedef BSTSmartPointer<LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> LatentCallbackPtr;

    // The array of latent callbacks: the heap allocator, then the element count.
    struct LatentCallbackArray : BSTArrayHeapAllocator, BSTArrayBase
    {
    };

    // src: PC_PDB_2019 (GameScript::Internal::CallbackList)
    class CallbackList : public BSIntrusiveRefCounted
    {
    public:
        void AddLatent(const LatentCallbackPtr& apCallback);

    private:
        uint32_t uiSenderFormID;              // 0x04
        BSFixedString sEventName;             // 0x08
        LatentCallbackArray kLatentCallbacks; // 0x10
        // kEventCallbacks (BSTHashMap) follows at 0x28.
    };
}
}

// Selects the thread's scratch heap for the duration of a scope; the previous
// heap id is put back when the scope ends.
struct ThreadScrapHeapScope
{
    explicit ThreadScrapHeapScope(uint32_t aHeapID) : m_savedHeapID(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aHeapID;
    }
    ~ThreadScrapHeapScope() { DAT_146a8c9c0 = m_savedHeapID; }

    uint32_t m_savedHeapID;
};

void GameScript::Internal::CallbackList::AddLatent(const LatentCallbackPtr& apCallback)
{
    // The new callback is allocated out of the scratch heap.
    ThreadScrapHeapScope l_heapScope(0x12);

    LatentCallbackArray* l_pCallbacks = &kLatentCallbacks;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> l_allocator(l_pCallbacks);
    uint32_t l_index = l_pCallbacks->AddUninitialized(l_allocator,
        l_pCallbacks->capacity,
        (uint32_t)sizeof(LatentCallbackPtr));
    if (l_index != (uint32_t)-1)
    {
        LatentCallbackPtr* l_pSlot = &((LatentCallbackPtr*)l_pCallbacks->data)[l_index];
        if (l_pSlot)
            *l_pSlot = apCallback;
    }
}
}   // namespace f4m_1412d1940
