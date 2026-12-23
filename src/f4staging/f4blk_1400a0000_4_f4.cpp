// src/f4staging/f4blk_1400a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400a43c0
namespace f4m_1400a43c0 {
struct Elem_1400a43c0 { uint32_t id; uint32_t pad; };
struct Inner_1400a43c0 { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx_1400a43c0 {
    Inner_1400a43c0* inner;
    int operator()(const Elem_1400a43c0& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array_1400a43c0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_1400a43c0* Data() const { return static_cast<Elem_1400a43c0*>(data); }

    struct Iter {
        Elem_1400a43c0* ptr;
        Iter(Elem_1400a43c0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1400a43c0& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x1400a43c0
void Array_1400a43c0::ForEachRemovable(Ctx_1400a43c0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_1400a43c0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_1400a43c0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1400a43c0

// @f4 0x1400a4510
namespace f4m_1400a4510 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class Actor;
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();
    volatile long uiRefCount;
};

class RefrInteraction : public SyncQueueObj
{
public:
    BSPointerHandle<Actor> hActor; // Inferred from the actor handle stored by the constructor.
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& rhs) : pEntry(rhs.pEntry) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

typedef BSTSmartPointer<RefrInteraction> InteractionPtr;
struct lambda_d55fd5cec22e87b015e1b64071368245
{
    const BSPointerHandle<Actor>& hActor;

    BSContainer::ForEachResult operator()(const InteractionPtr& interaction, bool& remove) const
    {
        remove = interaction->hActor.handle.uiHandle == hActor.handle.uiHandle;
        return remove ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1400a4510
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(*curr, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<InteractionPtr, BSTArrayHeapAllocator>::ConditionalRemove(const lambda_d55fd5cec22e87b015e1b64071368245& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400a4510

// @f4 0x1400a46d0
namespace f4m_1400a46d0 {
struct Elem_1400a46d0 { void* ptr; uint64_t pad; };
struct Ctx_1400a46d0 {
    int operator()(const Elem_1400a46d0& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array_1400a46d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_1400a46d0* Data() const { return static_cast<Elem_1400a46d0*>(data); }

    struct Iter {
        Elem_1400a46d0* ptr;
        Iter(Elem_1400a46d0* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx_1400a46d0& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1400a46d0
void Array_1400a46d0::ForEachRemovable(Ctx_1400a46d0& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem_1400a46d0));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_1400a46d0));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace f4m_1400a46d0
