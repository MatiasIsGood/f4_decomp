// src/f4staging/f4blk_1424a0000_0_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <math.h>
#include <new>
#include <atomic>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1424a0280
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424a0280 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The aligned point of the path finding code: 16 bytes, the three coordinates and a pad. The shared NiPoint3A has
// no alignment and no SqrLength, so this unit keeps its own until the shared one carries them (src: PC_PDB_2019 layout).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
    }

    // The square length through SSE: the square of all four lanes, then the horizontal sum of the first three.
    float SqrLength() const
    {
        __m128 kVector = _mm_load_ps((const float*)this);
        kVector = _mm_mul_ps(kVector, kVector);
        __m128 kShuffle = _mm_shuffle_ps(kVector, kVector, _MM_SHUFFLE(2, 1, 2, 1));
        kVector = _mm_add_ss(kVector, kShuffle);
        kShuffle = _mm_shuffle_ps(kShuffle, kShuffle, _MM_SHUFFLE(1, 1, 1, 1));
        return _mm_cvtss_f32(_mm_add_ss(kVector, kShuffle));
    }

    unsigned char pad000c[0x4];
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingCell;
class MovementMessage;
class BSNavmeshInfo;

// The intrusive smart pointer, as the path finding code uses it (src: PC_PDB_2019 layout: the pointer, 0x8)
template <class TTarget, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    TTarget* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    TTarget* pPtr;
};

// The dynamic array over an allocator, with the members SpliceStart needs (src: PC_PDB_2019 layout: the allocator
// block, then the element count at 0x10)
template <class TItem, class TArrayAllocator>
class BSTArray : protected TArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            TArrayAllocator::Deallocate();
            size = 0;
        }
    }

    // Q14: forced inline, as the game's code has it at the call site; the release barrier (no code of its own) is
    // what keeps the allocator functor's destructor after BSTArrayBase::InsertUninitialized, as in the game's code.
    __forceinline bool InsertUninitialized(unsigned int auiIndex)
    {
        bool bResult;
        {
            BSTArrayAllocatorFunctor<TArrayAllocator> kFunctor(this);
            bResult = BSTArrayBase::InsertUninitialized(kFunctor, this->QBuffer(), this->QAllocSize(), auiIndex, sizeof(TItem));
        }
        std::atomic_thread_fence(std::memory_order_release);
        return bResult;
    }

    inline bool Insert(unsigned int auiIndex, const TItem& arItem)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
        {
            TItem* pDestination = &(*this)[auiIndex];
            if (pDestination)
                new (pDestination) TItem(arItem);
        }

        return bInserted;
    }

    unsigned int QSize() const { return size; }

    TItem& operator[](unsigned int auiIndex) { return static_cast<TItem*>(this->QBuffer())[auiIndex]; }
    const TItem& operator[](unsigned int auiIndex) const { return static_cast<const TItem*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 layout: the small array, 0x80 (its block is the shared BSTSmallArrayHeapAllocator<112>)
template <class TItem, unsigned int uiElementCount>
class BSTSmallArray : public BSTArray<TItem, BSTSmallArrayHeapAllocator<uiElementCount * sizeof(TItem)> >
{
};

// src: PC_PDB_2019 layout: the scrap heap array
template <class TItem>
class BSScrapArray : public BSTArray<TItem, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 layout (0x30): the location, the mesh it lies on and the cell it belongs to
class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arHintLoc);
    ~BSPathingLocation();
    bool GetIsValid() const;

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<BSNavmeshInfo const*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PC_PDB_2019 layout (0x38): a node of the virtual path and the action to run there
class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

// src: PC_PDB_2019 layout (0x48): a node of the path
class BSPathingNode
{
public:
    BSPathingNode(const BSPathingLocation& arLocation, const NiPoint3& arTangent);
    BSPathingNode(const BSPathingNode& arOther);
    ~BSPathingNode();

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 layout (0xb0): a path
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    bool ComputeLocationFromParameter(float afCurrentSplineParameter, NiPoint3A& arOutLoc) const;
    bool FindTangentOnPath(float afCurrentParameter, NiPoint3& arReturnTangent) const;
    void SpliceStart(const float afSplicePoint, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPreviousSolution, const bool aLockGoalTangent);

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unknown0ae[0x2];
};

// src: PC_PDB_2019: the path finding singleton's interface SpliceStart needs
class BSPathing
{
public:
    bool ComputePathTangents(BSPathingSolution& arPath, const bool abLockStartTangent, const bool abLockGoalTangent) const;
};

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern BSPathing* DAT_1458ceb18;
extern "C" const float DAT_142c5bf78; // 0x142c5bf78

// Q14: the difference of a point and an aligned point, through a copy of the first one; the statement order
// (x, y, then z after the first two differences) is the one the game's code compiles from.
inline NiPoint3A PathingPointDifference(const NiPoint3& arA, const NiPoint3A& arB)
{
    NiPoint3A copy;
    NiPoint3A result;
    copy.x = arA.x;
    copy.y = arA.y;
    result.x = copy.x - arB.x;
    result.y = copy.y - arB.y;
    copy.z = arA.z;
    result.z = copy.z - arB.z;
    return result;
}

// src: PC_PDB_2019 0x1424a0280
void BSPathingSolution::SpliceStart(const float afSplicePoint, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspPreviousSolution, const bool aLockGoalTangent)
{
    unsigned int uiInsertIndex = (unsigned int)floorf(afSplicePoint);
    if (arspPreviousSolution && uiInsertIndex < arspPreviousSolution->CurrentPathingNodes.QSize())
    {
        NiPoint3A newNodePos;
        if (arspPreviousSolution->ComputeLocationFromParameter(afSplicePoint, newNodePos))
        {
            BSScrapArray<BSPathingNode*> insertNodes;
            const BSPathingNode* pPreviousNode = &arspPreviousSolution->CurrentPathingNodes[uiInsertIndex];
            if (pPreviousNode && pPreviousNode->Location.GetIsValid())
            {
                bool bInsertPreviousNode = true; // Q14: whether the previous node is inserted (the PDB lists no such local)
                if (PathingPointDifference(pPreviousNode->Location.Location, newNodePos).SqrLength() >= DAT_142c5bf78)
                {
                    BSPathingLocation newNodeLocation(newNodePos, pPreviousNode->Location);
                    if (newNodeLocation.GetIsValid())
                    {
                        NiPoint3A tangent;
                        arspPreviousSolution->FindTangentOnPath(afSplicePoint, tangent);
                        BSPathingNode newNode(newNodeLocation, tangent);
                        if (CurrentPathingNodes.InsertUninitialized(0))
                        {
                            BSPathingNode* pDestination = &CurrentPathingNodes[0];
                            if (pDestination)
                                new (pDestination) BSPathingNode(newNode);
                        }
                    }
                    else
                    {
                        bInsertPreviousNode = false;
                    }
                }

                if (bInsertPreviousNode)
                {
                    CurrentPathingNodes.Insert(0, *pPreviousNode);
                    DAT_1458ceb18->ComputePathTangents(*this, true, aLockGoalTangent);
                }
            }
        }
    }
}
}   // namespace f4m_1424a0280
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
