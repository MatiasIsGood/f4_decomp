// src/f4staging/f4blk_142740000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x14274ead0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14274ead0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSScript
{
    // src: PC_PDB_2019 (layout)
    class Stack
    {
    public:
        ~Stack() throw();

        long uiRefCount;             // +0x00
        unsigned char pad04[0x64];
        unsigned int eState;         // +0x68
        unsigned char pad6C[0x14];
        unsigned int uiStackID;      // +0x80
    };

    namespace Internal
    {
        class IFuncCallQuery
        {
        public:
            virtual ~IFuncCallQuery() throw();

            long uiRefCount;         // +0x08
        };
    }
}

class StackPointer
{
public:
    StackPointer(const StackPointer& arOther) throw() : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }

    ~StackPointer() throw()
    {
        BSScript::Stack* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
        {
            pOld->~Stack();
            MemoryManager::Instance().Deallocate(pOld, false);
        }
    }

    BSScript::Stack* pPtr;
};

class FuncCallQueryPointer
{
public:
    FuncCallQueryPointer(const FuncCallQueryPointer& arOther) throw() : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }

    ~FuncCallQueryPointer() throw()
    {
        BSScript::Internal::IFuncCallQuery* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    BSScript::Internal::IFuncCallQuery* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        struct SuspendedStack
        {
            __forceinline ~SuspendedStack() throw() {}
            StackPointer spStack;                    // +0x00
            FuncCallQueryPointer spFuncCallQuery;    // +0x08
        };

        struct StackIDSetNode
        {
            unsigned int Entries[8];                 // +0x00
            StackIDSetNode* pNodes[9];               // +0x20
            unsigned int uiUsedEntries;              // +0x68
        };

        // BSTScrapSet<unsigned int>
        struct StackIDSet
        {
            __forceinline bool Find(unsigned int auiID) const throw()
            {
                const StackIDSetNode* pNode = pRoot;
                while (pNode)
                {
                    unsigned int uiLow = 0;
                    const unsigned int uiUsed = pNode->uiUsedEntries;
                    unsigned int uiHigh = uiUsed;
                    while (uiLow < uiHigh)
                    {
                        unsigned int uiMid = (uiLow + uiHigh) >> 1;
                        if (auiID <= pNode->Entries[uiMid])
                            uiHigh = uiMid;
                        else
                            uiLow = uiMid + 1;
                    }
                    if (uiHigh < uiUsed && pNode->Entries[uiHigh] == auiID)
                        return true;
                    pNode = pNode->pNodes[uiHigh];
                }
                return false;
            }

            void* pScrapHeap;                        // +0x00
            unsigned int uiActiveEntry;              // +0x08
            unsigned int uiAllocatedSize;            // +0x0C
            StackIDSetNode* pRoot;                   // +0x10
            StackIDSetNode* pAvailNodes;             // +0x18
        };
    }
}

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        this->pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* buffer() { return static_cast<T*>(this->data); }
    T* QData() throw() { return static_cast<T*>(this->data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }

    __forceinline unsigned int Add(const T& arItem) throw()
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        }
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(unsigned index, unsigned count);
    __forceinline iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    __forceinline iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void ConditionalRemove(Predicate&, bool);
};

namespace BSScript
{
    namespace Internal
    {
        struct DeadlockedStacksCollectionFunctor
        {
            __forceinline BSContainer::ForEachResult operator()(SuspendedStack& arStack, bool& abRemove) throw()
            {
                Stack* pStack = arStack.spStack.pPtr;
                if (pStack && pPotentiallyDeadlockedStacks->Find(pStack->uiStackID) && pStack->eState != 0)
                {
                    kDeadlockedStacks.Add(arStack);
                    abRemove = true;
                }
                return BSContainer::Continue;
            }

            const StackIDSet* pPotentiallyDeadlockedStacks;                     // +0x00
            BSTArray<SuspendedStack, BSScrapArrayAllocator> kDeadlockedStacks;  // +0x08
        };
    }
}

typedef BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator> SuspendedStackArray;

// src: PC_PDB_2019 0x14274ead0
template<> template<>
void SuspendedStackArray::ConditionalRemove(BSScript::Internal::DeadlockedStacksCollectionFunctor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_14274ead0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
