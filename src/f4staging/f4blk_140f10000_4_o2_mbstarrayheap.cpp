// src/f4staging/f4blk_140f10000_4_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"

// @f4 0x140f14ec0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f14ec0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140f14ec0 (the function's name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types)

class Actor;

template <class T, class TAllocator>
class BSTArray;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: member, protected constructor, copy constructor, destructor, operator!=, operator*, operator++)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, protected constructor, copy constructor, destructor, operator*, operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    template <class TArrayAllocator>
    BSTArrayIterator(const BSTArray<T, TArrayAllocator>& arArray, unsigned int auiIndex) : BSTArrayConstIterator<T>(0)
    {
        this->pCurrent = arArray.size == 0 ? 0 : static_cast<T*>(const_cast<void*>(arArray.QBuffer())) + auiIndex;
    }
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, RemoveAt, RemoveFast, Remove, Clear, ConditionalRemove, private GetIndex)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(*this, uiIndex);
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMove = size - auiIndex - auiCount;
        uiMove = uiMove < auiCount ? uiMove : auiCount;
        MoveItems(this->QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(*this, uiIndex);
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

private:
    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

class HandleManager;

// ours: a descriptive name for the handle table's entry (the PDB has no such type); its flags word and object pointer are read from the game's instructions and unproven
struct BSPointerHandleEntryStandIn
{
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return uiFlags & 0x3e00000; }
    unsigned int IsInUse() const { return uiFlags & 0x4000000; }

    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

// The handle table (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleEntryStandIn DAT_1438cd030[];

// src: PDB 1.10.155 (class template BSPointerHandleManagerInterface: the static IsValid, with the game's own body)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
    {
        unsigned int uiIndex = aHandle.iBits & 0x1fffff;
        unsigned int uiAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleEntryStandIn& rEntry = DAT_1438cd030[uiIndex];
        if (!rEntry.IsValid(uiAge))
            return false;

        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};


// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda itself; its parameters)
class lambda_148230801d3d009e2122a3816ada04b4
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, bool& abRemove) const
    {
        abRemove = !BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(handle);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x140f14ec0 (BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove over the lambda)
template <>
template <>
void BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::ConditionalRemove<lambda_148230801d3d009e2122a3816ada04b4>(const lambda_148230801d3d009e2122a3816ada04b4& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > iter(*this, 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, size) && eResult == BSContainer::Continue)
    {
        bool bRemove = false;

        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
            {
                unsigned int uiMoveCount = 1;
                unsigned int uiIndex = static_cast<unsigned int>(&(*iter) - static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(QBuffer()));
                unsigned int uiTail = size - uiIndex - 1;
                if (uiTail < uiMoveCount)
                    uiMoveCount = uiTail;
                MoveItems(QBuffer(), uiIndex, size - uiMoveCount, uiMoveCount, sizeof(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >));
                --size;
                iter = BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, uiIndex);
            }
            else
            {
                unsigned int uiIndex = static_cast<unsigned int>(&(*iter) - static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(QBuffer()));
                if (size == 1)
                {
                    if (QBuffer())
                        size = 0;
                }
                else
                {
                    MoveItems(QBuffer(), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >));
                    --size;
                }
                iter = BSTArrayIterator<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >(*this, uiIndex);
            }
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace f4m_140f14ec0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
