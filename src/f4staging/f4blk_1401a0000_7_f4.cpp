// src/f4staging/f4blk_1401a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401a78d0
namespace f4m_1401a78d0 {
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the reference count at 0)
struct BSIntrusiveRefCounted
{
    long uiRefCount;   // 0x0
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, as in the verified 0x14000d7d0 family)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)   // kept copy 0x14000d7d0 (BSPathingSolution)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(T* apRHS)
    {
        if (apRHS != pPtr)
        {
            T* pOld = pPtr;
            if (apRHS)
                RefManager<T>::Acquire(apRHS);
            pPtr = apRHS;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; hNull is the map's static null handle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}
    bool operator!=(const BSUntypedPointerHandle& arRHS) const { return iBits != arRHS.iBits; }

    static const BSUntypedPointerHandle hNull;

    unsigned int iBits;   // 0x0
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    // src: reasoned (a default handle is the null handle)
    BSPointerHandle() : Handle(Handle::hNull) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : Handle(arRHS) {}
};

// src: PC_PDB_2019 (ExtraDataList; only the member this code calls)
class ExtraDataList
{
public:
    bool IsFavorite() const;   // 0x14008a6d0
};

// src: PC_PDB_2019 (TaskQueueInterface; only the member this code calls)
class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR>& arRef, TESBoundObject* apObject);   // 0x140d60120
};

// The task queue singleton (no name in the symbol map).
extern TaskQueueInterface* DAT_145ac64f0;

// src: PC_PDB_2019 (BGSInventoryItem, 0x10 bytes)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, 0x28 bytes: vtable, BSIntrusiveRefCounted at 8)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();   // 0x1401a56d0

        BSTSmartPointer<Stack> spNextStack;           // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;       // 0x18
        unsigned int uiCount;                         // 0x20
        unsigned short usFlags;                       // 0x24
    };

    // src: PC_PDB_2019 (BGSInventoryItem::StackDataCompareFunctor)
    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& arStack) const = 0;
    };

    // src: PC_PDB_2019 (BGSInventoryItem::IsUIEquivalentStackFunctor)
    class IsUIEquivalentStackFunctor : public StackDataCompareFunctor
    {
    public:
        // src: reasoned (holds a reference to the stack it compares against)
        explicit IsUIEquivalentStackFunctor(Stack* apStack) : spStack(apStack) {}
        virtual bool operator()(const Stack& arStack) const;   // 0x1401a8060

        BSTSmartPointer<Stack> spStack;   // 0x08
    };

    // src: PC_PDB_2019 (BGSInventoryItem::StackDataWriteFunctor)
    class StackDataWriteFunctor
    {
    public:
        // src: reasoned names and defaults for the two flags (split the matching stacks; keep equipped data on the split)
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        void WriteData(TESBoundObject& arObject, Stack& arStack);   // 0x1401a80b0

    protected:
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

    public:
        bool bShouldSplitStacks;              // 0x08
        bool bTransferEquippedToSplitStack;   // 0x09
    };

    bool RemoveStack(Stack* apStackToRemove);
    void MergeStacks();   // 0x1401a7ca0
    void MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge,
                            BSPointerHandle<TESObjectREFR> ahOwner);

protected:
    void WriteStackData(BSTSmartPointer<Stack> aspStack, StackDataWriteFunctor& arWriteFunc);   // 0x1401a8630

public:
    TESBoundObject* pObject;               // 0x00
    BSTSmartPointer<Stack> spStackData;    // 0x08
};

// src: PC_PDB_2019 (MatchEquippedAndFavoriteDataFunctor)
class MatchEquippedAndFavoriteDataFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    // src: reasoned (holds a reference to the stack whose equipped and favorite data it copies)
    explicit MatchEquippedAndFavoriteDataFunctor(BGSInventoryItem::Stack* apStack) : spStack(apStack) {}

protected:
    virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);   // 0x1401aae60

public:
    BSTSmartPointer<BGSInventoryItem::Stack> spStack;   // 0x10
};

// src: PC_PDB_2019 0x1401a8580
// @f4-second-body 0x1401a8580
void BGSInventoryItem::MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc,
                                          bool abManualMerge, BSPointerHandle<TESObjectREFR> ahOwner)
{
    if (!arWriteFunc.bShouldSplitStacks)
    {
        for (Stack* pStack = spStackData.pPtr; pStack; pStack = pStack->spNextStack.pPtr)
        {
            if (arCompareFunc(*pStack))
                WriteStackData(BSTSmartPointer<Stack>(pStack), arWriteFunc);
        }
        if (!abManualMerge)
        {
            MergeStacks();
            if (ahOwner != BSUntypedPointerHandle<21, 5>::hNull)
                DAT_145ac64f0->QueueInventoryItemStackUpdated(ahOwner, pObject);
        }
    }
}

// src: PC_PDB_2019 0x1401a78d0
bool BGSInventoryItem::RemoveStack(Stack* apStackToRemove)
{
    bool bResult = false;
    if (apStackToRemove)
    {
        if ((apStackToRemove->usFlags & 7) || apStackToRemove->spExtra->IsFavorite())
        {
            IsUIEquivalentStackFunctor comparitor(apStackToRemove);
            MatchEquippedAndFavoriteDataFunctor writeControl(apStackToRemove);
            writeControl.bShouldSplitStacks = false;
            MassWriteStackData(comparitor, writeControl, true, BSPointerHandle<TESObjectREFR>());
        }
        Stack* pCurrent = spStackData.pPtr;
        if (pCurrent == apStackToRemove)
        {
            if (pCurrent->spNextStack.pPtr)
            {
                BSTSmartPointer<Stack> spNext(spStackData->spNextStack);
                spStackData->spNextStack = 0;
                spStackData = spNext;
                bResult = true;
            }
        }
        else
        {
            while (!bResult && pCurrent)
            {
                if (pCurrent->spNextStack.pPtr == apStackToRemove)
                {
                    pCurrent->spNextStack = pCurrent->spNextStack->spNextStack;
                    bResult = true;
                }
                else
                {
                    pCurrent = pCurrent->spNextStack.pPtr;
                }
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1401a78d0
