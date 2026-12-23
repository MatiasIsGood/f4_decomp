// src/f4staging/f4blk_1424b0000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include <atomic>
#include <new>

// @f4 0x1424b4240
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424b4240 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b4240

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    unsigned int QSize() const { return size; }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

struct BSNavmeshVertex
{
    float x, y, z;
};

struct BSNavmeshTriangle
{
    bool EdgeHasExtraInfo(int aiEdgeIndex) const { return (TriangleFlags & (1 << aiEdgeIndex)) != 0; }
    unsigned short GetEdgeExtraInfo(int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetEdgeExtraInfo(int aiEdgeIndex, unsigned short ausExtraInfoIndex)
    {
        TriangleFlags |= 1 << aiEdgeIndex;
        Triangles[aiEdgeIndex] = ausExtraInfoIndex;
    }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aMemContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    uint32_t iOldMemContext;
};

struct BSNavmeshTriangleEdgePortal
{
    void SetInvalid()
    {
        OtherMeshID = 0;
        sTriangle = 0xffff;
        EdgeIndex = 3;
    }

    unsigned int OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};

struct BSNavmeshEdgeExtraInfo
{
    BSNavmeshEdgeExtraInfo()
    {
        eType = EIT_INVALID;
        Portal.SetInvalid();
    }

    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSNavmeshEdgeExtraInfo* GetEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
    {
        BSNavmeshEdgeExtraInfo* pExtraInfo = 0;
        if (aEdgeIndex >= 0 && aEdgeIndex < 3 && Triangles[aTriangle].EdgeHasExtraInfo(aEdgeIndex))
        {
            const unsigned int uiIndex = Triangles[aTriangle].GetEdgeExtraInfo(aEdgeIndex);
            if (uiIndex < ExtraEdgeInfo.QSize())
                pExtraInfo = &ExtraEdgeInfo[uiIndex];
        }
        return pExtraInfo;
    }

    // Q14: the add is its own inlined step that ends in a release barrier (no code of its own); the barrier is what
    // keeps the allocator functor's destructor after BSTArrayBase::AddUninitialized, as in the game's code.
    __forceinline unsigned int AddEmptyEdgeExtraInfo()
    {
        AutoMemContext memContext(MC_NM_DATA);
        const unsigned int uiIndex = ExtraEdgeInfo.AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&ExtraEdgeInfo[uiIndex]) BSNavmeshEdgeExtraInfo();
        std::atomic_thread_fence(std::memory_order_release);
        return uiIndex;
    }

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424b4240
BSNavmeshEdgeExtraInfo* BSNavmesh::SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);

    BSNavmeshEdgeExtraInfo* pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    if (!pExtraInfo)
    {
        const unsigned int uiNewIndex = AddEmptyEdgeExtraInfo();
        Triangles[aTriangle].SetEdgeExtraInfo(aEdgeIndex, static_cast<unsigned short>(uiNewIndex));
        pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    }

    pExtraInfo->Portal.SetInvalid();
    return pExtraInfo;
}
}   // namespace f4m_1424b4240
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
