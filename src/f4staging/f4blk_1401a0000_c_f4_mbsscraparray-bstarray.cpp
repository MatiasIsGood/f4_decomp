// src/f4staging/f4blk_1401a0000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1401ac0a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1401ac0a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes: the object and its first stack)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack: the next stack at 0x10)
    class Stack
    {
    public:
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;   // 0x10
    };

    bool RemoveStack(Stack* apStack);

    TESBoundObject* pObject;
    Stack* pStackData;   // 0x08
};

// src: PC_PDB_2019 (BGSInventoryList, 128 bytes: its event source, then the items at 0x58, the owner at 0x74, the lock at 0x78)
class BGSInventoryList
{
public:
    void RemoveItemsConditionally(bool (*aConditionFn)(const BGSInventoryItem::Stack&));

protected:
    void RemoveItem(uint32_t auiIndex);

public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;   // 0x58
    float fCachedWeight;                // 0x70
    unsigned int hOwner;                // 0x74, the owner reference's handle
    BSReadWriteLock RWLock;             // 0x78
};

// Removes the stacks the function picks; an item whose stacks are all picked is removed whole.
// src: PC_PDB_2019 0x1401ac0a0
void BGSInventoryList::RemoveItemsConditionally(bool (*aConditionFn)(const BGSInventoryItem::Stack&))
{
    BSAutoWriteLock kLock(&RWLock);
    if (aConditionFn)
    {
        for (uint32_t i = 0; i < DataA.QSize(); ++i)
        {
            BSScrapArray<BGSInventoryItem::Stack*> StacksToRemoveA;
            bool bRemoveAll = true;
            for (BGSInventoryItem::Stack* pStack = DataA[i].pStackData; pStack; pStack = pStack->pNextStack)
            {
                if (aConditionFn(*pStack))
                {
                    const uint32_t uiIndex = StacksToRemoveA.AddUninitialized();
                    if (uiIndex != 0xffffffff)
                        new (static_cast<BGSInventoryItem::Stack**>(StacksToRemoveA.data) + uiIndex) BGSInventoryItem::Stack*(pStack);
                }
                else
                    bRemoveAll = false;
            }
            if (bRemoveAll)
            {
                RemoveItem(i);
                --i;
            }
            else
            {
                for (uint32_t j = 0; j < StacksToRemoveA.QSize(); ++j)
                    DataA[i].RemoveStack(StacksToRemoveA[j]);
            }
        }
    }
}
}   // namespace f4m_1401ac0a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
