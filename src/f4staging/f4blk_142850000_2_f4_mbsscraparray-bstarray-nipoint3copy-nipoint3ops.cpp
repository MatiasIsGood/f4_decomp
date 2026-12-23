// src/f4staging/f4blk_142850000_2_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "NiPoint3.h"

// @f4 0x142852590
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142852590 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (NiPlane: normal and constant)
class NiPlane
{
public:
    NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    // Guess: the assignment operator tests for self-assignment.
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    explicit BSTArray(unsigned int uiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, static_cast<unsigned short>(uiCount), sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int uiCount) : BSTArray<T, BSScrapArrayAllocator>(uiCount) {}
};

// The engine's spin for a non-reentrant lock: yield 10000 times, then sleep.
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    static void Lock(BSNonReentrantSpinLock& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

namespace BSDeferredDecal
{
    class BSDFDecal;
}

// The deferred decal manager: the decals visible this frame and their lock.  src: reasoned
class DeferredDecalManager
{
public:
    char pad000[0x1d8];
    BSTArray<BSDeferredDecal::BSDFDecal*, BSTArrayHeapAllocator> kVisibleDecals;   // 0x1d8
    BSNonReentrantSpinLock kVisibleDecalsLock;                                      // 0x1f0
};

// The shader state's view: camera direction, position and near distance.  src: reasoned
class DecalView
{
public:
    char pad000[0x70];
    NiPoint3 kViewDir;          // 0x70
    char pad07c[0x24];
    NiPoint3 kViewPosition;     // 0xa0
    char pad0ac[0xc4];
    float fNearDistance;        // 0x170
};

// The decal test lambda: its captures, in order.
struct lambda_013b46da927b473b7e31c8b1de839da0
{
    const NiPlane& nearClipPlane;
    BSScrapArray<BSDeferredDecal::BSDFDecal*>& rVisibleDecals;
    unsigned int& uiInstanceGroupCount;
};
int FUN_1428527c0(const lambda_013b46da927b473b7e31c8b1de839da0* pClosure, BSDeferredDecal::BSDFDecal* pDecal);

extern DeferredDecalManager* DAT_1467231b0;
extern DecalView* DAT_146723238;

namespace DrawWorld
{
    void DeferredDecals();
    void RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& rVisibleDecals, unsigned int uiInstanceGroupCount, bool bImmediate);
}

// src: PC_PDB_2019 0x142852590
void DrawWorld::DeferredDecals()
{
    BSScrapArray<BSDeferredDecal::BSDFDecal*> rVisibleDecals(DAT_1467231b0->kVisibleDecals.size);
    unsigned int uiInstanceGroupCount = 0;

    const DecalView* pView = DAT_146723238;
    NiPoint3 kPos = pView->kViewPosition;
    NiPoint3 kDVector = pView->kViewDir;
    NiPoint3 kPoint = kDVector;
    kPoint *= pView->fNearDistance;
    kPoint += kPos;
    NiPlane nearClipPlane(kDVector, kPoint);

    lambda_013b46da927b473b7e31c8b1de839da0 processDecal = {nearClipPlane, rVisibleDecals, uiInstanceGroupCount};
    DeferredDecalManager* pManager = DAT_1467231b0;
    {
        BSAutoLock<BSNonReentrantSpinLock> kLocker(pManager->kVisibleDecalsLock);
        BSTArrayIterator<BSDeferredDecal::BSDFDecal*> kIter(0);
        kIter = pManager->kVisibleDecals.begin();
        for (BSTArrayIterator<BSDeferredDecal::BSDFDecal*> kEnd = pManager->kVisibleDecals.end(); kIter != kEnd; ++kIter)
        {
            if (FUN_1428527c0(&processDecal, *kIter) != 1)
                break;
        }
    }
    RenderDeferredDecals(rVisibleDecals, uiInstanceGroupCount, false);
}
}   // namespace f4m_142852590
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
