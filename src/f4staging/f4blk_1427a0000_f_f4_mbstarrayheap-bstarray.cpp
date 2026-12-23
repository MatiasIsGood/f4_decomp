// src/f4staging/f4blk_1427a0000_f_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1427af130
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1427af130 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: Windows (CRITICAL_SECTION, 0x28 bytes on x64)
struct _RTL_CRITICAL_SECTION
{
    char cData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* apCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* apCriticalSection);

// src: PC_PDB_2019 (BSCriticalSection)
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    _RTL_CRITICAL_SECTION kCriticalSection;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Grows the array by one item and returns its index (-1 if it could not grow).
    uint32_t AddUninitializedItem()
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return AddUninitialized(kAllocator, Allocator::QAllocSize(), sizeof(T));
    }
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (CellVisibilityData: reference counted, the count first)
    class CellVisibilityData
    {
    public:
        ~CellVisibilityData();

        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }

        long iRefCount;   // 0x00
    };

    // the data's scalar deleting destructor (delete with flag 1)
    void* FUN_140003650(CellVisibilityData* apData, unsigned int auiFlags);
}

// Visibility data is deleted through its scalar deleting destructor.
template <>
inline void BSTSmartPointerIntrusiveRefCount::Release<BSPrecomputedVisibility::CellVisibilityData>(BSPrecomputedVisibility::CellVisibilityData* apObject)
{
    if (apObject->DecRef() == 0)
        BSPrecomputedVisibility::FUN_140003650(apObject, 1);
}

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (MultiCellVisibilityData; the cell entries are reasoned)
    class MultiCellVisibilityData
    {
    public:
        // The visibility data of one cell.
        struct CellEntry
        {
            BSTSmartPointer<CellVisibilityData> spData;   // 0x00
            unsigned int uiCellID;                        // 0x08
        };

        void AddCellVisibilityData(unsigned int auiCellID, const BSTSmartPointer<CellVisibilityData>& arspData);

        void* pVTable;                          // 0x00
        BSCriticalSection kLock;                // 0x08
        char cData30[0x70 - 0x30];
        BSTArray<CellEntry> kCells;             // 0x70
        char cData88[0x105 - 0x88];
        bool bCellsChanged;                     // 0x105
    };

    // Adds a cell's visibility data unless the cell already has some, and notes that the cells changed.
    // src: PC_PDB_2019 0x1427af130
    void MultiCellVisibilityData::AddCellVisibilityData(unsigned int auiCellID, const BSTSmartPointer<CellVisibilityData>& arspData)
    {
        BSAutoLock<BSCriticalSection> kAutoLock(kLock);
        BSTArray<CellEntry>::iterator it = kCells.begin();
        BSTArray<CellEntry>::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<CellEntry>::iterator itEnd = kCells.end(); rit != itEnd; ++rit)
        {
            if (rit->uiCellID == auiCellID)
                return;
        }
        BSTArray<CellEntry>& rCells = kCells;   // Q14: the append goes through a reference to the array, which orders the functor set-up as in the game
        const uint32_t uiIndex = rCells.AddUninitializedItem();
        if (uiIndex != uint32_t(-1))
            new (&static_cast<CellEntry*>(rCells.data)[uiIndex]) CellEntry;
        CellEntry& rEntry = static_cast<CellEntry*>(rCells.data)[uiIndex];
        rEntry.uiCellID = auiCellID;
        rEntry.spData = arspData;
        bCellsChanged = true;
    }
}
}   // namespace f4m_1427af130
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
