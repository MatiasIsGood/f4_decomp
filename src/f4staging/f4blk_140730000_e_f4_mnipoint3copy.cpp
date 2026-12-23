// src/f4staging/f4blk_140730000_e_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <new>

// @f4 0x14073e620
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14073e620 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSAutoLockReadLockPolicy<BSReadWriteLock>: static Lock/Unlock, the read side of the lock)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static null-testing Acquire/Release; the copy constructor acquires through its argument)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    bool GetBounds(NiPoint3& arMin, NiPoint3& arMax) const;
};

class NavMesh;
class TESObjectCELL;
extern BSReadWriteLock DAT_145a05fd0;   // the lock NavMeshArray::GetNavMeshByIndex takes

class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>
{
public:
    // src: PC_PDB_2019 0x1403db070
    BSTSmartPointer<NavMesh> GetNavMeshByIndex(unsigned int auiIndex)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(DAT_145a05fd0);
        if (auiIndex >= size)
            return BSTSmartPointer<NavMesh>();
        return static_cast<BSTSmartPointer<NavMesh>*>(data)[auiIndex];
    }
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    uint64_t uiUnknown00;  // meaning unknown
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T uiUnknown00[N];  // meaning unknown
        Page* uiUnknown100;  // meaning unknown
    };

    struct Iterator
    {
        Iterator(T* apEntry, Page* apPage) : uiUnknown00(apEntry), uiUnknown08(apPage) {}

        T& operator*() const { return *uiUnknown00; }
        bool operator!=(const Iterator& arOther) const { return uiUnknown00 != arOther.uiUnknown00; }
        Iterator& operator++()
        {
            ++uiUnknown00;
            if (uiUnknown00 >= uiUnknown08->uiUnknown00 + N) {
                uiUnknown08 = uiUnknown08->uiUnknown100;
                if (uiUnknown08)
                    uiUnknown00 = uiUnknown08->uiUnknown00;
            }
            return *this;
        }

        T* uiUnknown00;  // meaning unknown
        Page* uiUnknown08;  // meaning unknown
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    // src: PC_PDB_2019 0x141db8310
    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }
    // src: PC_PDB_2019 0x1400ee520
    Iterator End() const
    {
        T* pEntry = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pEntry >= pCurr->uiUnknown00 + N && pCurr->uiUnknown100)
            pEntry = pCurr->uiUnknown100->uiUnknown00;
        return Iterator(pEntry, 0);
    }

    // src: PC_PDB_2019 0x1417197c0
    unsigned int Add(const T& arItem)
    {
        void* pItem = Reserve();
        if (pItem)
            new (pItem) T(arItem);
        return Size - 1;
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class TESObjectCELL
{
public:
    static void GetOverlappedCells(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                  BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>& arOUTCellsA);
    NavMeshArray* GetNavMeshArray();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    static void GetOverlappedNavmeshes(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                       BSTObjectArena<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arOUTOverlappingNavmeshesA);
};

// src: PC_PDB_2019 0x14073e620
void NavMesh::GetOverlappedNavmeshes(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                                     BSTObjectArena<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arOUTOverlappingNavmeshesA)
{
    BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32> overlappingCellsA;
    TESObjectCELL::GetOverlappedCells(arBoundsMin, arBoundsMax, overlappingCellsA);

    NiPoint3 objAABB[2];
    objAABB[0] = arBoundsMin;
    objAABB[1] = arBoundsMax;

    for (auto it = overlappingCellsA.Begin(), itEnd = overlappingCellsA.End(); it != itEnd; ++it) {
        NavMeshArray* pNavMeshArray = (*it)->GetNavMeshArray();
        if (pNavMeshArray) {
            unsigned int uiCount = pNavMeshArray->size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                BSTSmartPointer<NavMesh> spNavmesh = pNavMeshArray->GetNavMeshByIndex(i);
                bool bDisabled = (spNavmesh->iFormFlags & 0x800) != 0;
                bool bDeleted = (spNavmesh->iFormFlags & 0x20) != 0;
                if (!bDisabled && !bDeleted) {
                    NiPoint3 navmeshMin;
                    NiPoint3 navmeshMax;
                    if (spNavmesh->GetBounds(navmeshMin, navmeshMax)
                        && !(objAABB[0].x > navmeshMax.x) && objAABB[1].x >= navmeshMin.x
                        && !(objAABB[0].y > navmeshMax.y) && objAABB[1].y >= navmeshMin.y
                        && !(objAABB[0].z > navmeshMax.z) && objAABB[1].z >= navmeshMin.z)
                        arOUTOverlappingNavmeshesA.Add(spNavmesh);
                }
            }
        }
    }
}
}   // namespace f4m_14073e620
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
