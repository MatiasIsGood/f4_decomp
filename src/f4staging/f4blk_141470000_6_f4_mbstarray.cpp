// src/f4staging/f4blk_141470000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1414766e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1414766e0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace GameScript
{
    namespace Internal
    {
        class StatsEventList;
    }
}

void FUN_1414797b0(GameScript::Internal::StatsEventList* apPtr);
void FUN_1414752e0(GameScript::Internal::StatsEventList* apList, const void* apArg1, unsigned int auiArg2);

// Q14: stand-in for BSIntrusiveRefCounted
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// Q14: stand-in for BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr) { FUN_1414797b0(apPtr); }
};

// Q14: stand-in for BSTSmartPointer
template <class T, template <class> class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefPolicy<T>::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        RefPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apRHS)
    {
        if (pPtr != apRHS)
        {
            T* pOld = pPtr;
            if (apRHS)
                RefPolicy<T>::Acquire(apRHS);
            pPtr = apRHS;
            RefPolicy<T>::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (arRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRHS.pPtr;
            if (pNew)
                RefPolicy<T>::Acquire(pNew);
            pPtr = pNew;
            RefPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

namespace GameScript
{
    namespace Internal
    {
        // Q14: stand-in for BSTArray<StatsEventRegistration>
        class StatsEventEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
        {
        };

        // Q14: stand-in for GameScript::Internal::StatsEventList
        class StatsEventList : public BSIntrusiveRefCounted
        {
        public:
            StatsEventList() {}

            static void* operator new(size_t auiSize)
            {
                return MemoryManager::Instance().Allocate(auiSize, 0, false);
            }

            StatsEventEntryArray kRegistrations;
        };
    }
}

typedef BSTSmartPointer<GameScript::Internal::StatsEventList> StatsEventListPtr;

// Q14: stand-in for BSTScatterTableBase::NoOpPreviousValueFunctor
struct NoOpPreviousValueFunctor
{
    void operator()(const StatsEventListPtr&) {}
};

// Q14: stand-in for BSTScatterTable<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList>>
struct StatsEventMapTable
{
    struct Entry
    {
        Entry(const BSFixedString& arKey, const StatsEventListPtr& arValue, Entry* apNext)
            : key(arKey), value(arValue), pNext(apNext) {}
        BSFixedString key;
        StatsEventListPtr value;
        Entry* pNext;
    };

    inline bool GetAt(const BSFixedString& arKey, StatsEventListPtr& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    Entry* GetFreeEntry(Entry* apEntries);

    bool FUN_141477ca0(Entry* apEntries, unsigned int auiHash, const BSFixedString& arKey,
                       const StatsEventListPtr& arValue, NoOpPreviousValueFunctor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
        {
            new (pEntry) Entry(arKey, arValue, const_cast<Entry*>(pSentinel));
            --uiFree;
            return true;
        }
        Entry* pCurrent = pEntry;
        do
        {
            if (pCurrent->key.pData == arKey.pData)
            {
                arFunctor(pCurrent->value);
                pCurrent->value = arValue;
                return true;
            }
            pCurrent = pCurrent->pNext;
        } while (pCurrent != pSentinel);

        Entry* pNew = GetFreeEntry(apEntries);
        if (!pNew)
            return false;
        unsigned int uiExistingHash;
        BSCRC32::GenerateCRC(uiExistingHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
        Entry* pHome = &apEntries[uiExistingHash & (uiCapacity - 1)];
        if (pEntry == pHome)
        {
            new (pNew) Entry(arKey, arValue, pEntry->pNext);
            pEntry->pNext = pNew;
        }
        else
        {
            Entry* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pPrev->pNext = pNew;
            new (pEntry) Entry(arKey, arValue, const_cast<Entry*>(pSentinel));
        }
        return true;
    }

    void FUN_1414796a0();

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// Q14: stand-in for BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList>>
struct StatsEventMap
{
    void* pPolicy;
    StatsEventMapTable kTable;
};

// Q14: stand-in for GameScript::Internal::StatsEventList registration closure
struct RegisterStatsFunctor
{
    const void* pReceiver;
    unsigned int uiFlags;

    void operator()(GameScript::Internal::StatsEventList& arList) const
    {
        FUN_1414752e0(&arList, pReceiver, uiFlags);
    }
};

namespace GameScript
{
    // src: PC_PDB_2019 0x1414766e0
    void AddToMapAndCall(StatsEventMap& arMap, const BSFixedString& arKeyToAdd, const RegisterStatsFunctor& aFunctor)
    {
        StatsEventMapTable& kTable = arMap.kTable;
        StatsEventListPtr spList;
        if (!kTable.GetAt(arKeyToAdd, spList) || !spList)
        {
            spList = new GameScript::Internal::StatsEventList();
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKeyToAdd), 0);
            unsigned int uiSavedHash = uiHash;
            NoOpPreviousValueFunctor kFunctor;
            while (!kTable.FUN_141477ca0(kTable.pEntries, uiSavedHash, arKeyToAdd, spList, kFunctor))
                kTable.FUN_1414796a0();
        }
        aFunctor(*spList);
    }
}
}   // namespace f4m_1414766e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
