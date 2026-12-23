// src/f4staging/f4blk_142450000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142458340
namespace f4m_142458340 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1(unsigned int);
};



void FUN_142458340(Object* apThis)
{
	apThis->V1(0x400);
}
}   // namespace f4m_142458340

// @f4 0x142458350
namespace f4m_142458350 {
namespace Scaleform {
namespace Render {
template <class T> class Matrix3x4 {
    T values[3][4];
};

template <class T> class Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4<T>& left, const Matrix3x4<T>& right);
};
}
}

extern "C" const Scaleform::Render::Matrix3x4<float> DAT_1458d0810;

struct MatrixLayout {
    unsigned char matrixOffset;
    unsigned char colorTransformOffset;
    unsigned char textureMatrixOffset;
    unsigned char userDataOffset;
    unsigned char size;
};

extern "C" const MatrixLayout DAT_143872fd4[];

namespace Scaleform {
namespace Render {
struct MatrixData {
    unsigned char header[14];
    union {
        unsigned short packedFormat;
        struct {
            unsigned char poolFlags;
            unsigned char format;
        } fields;
    };

    enum {
        OptionalDataMask = 0xF,
        Matrix3DFlag = 0x10,
        OffsetUnit = 16
    };

    const Matrix3x4<float>& GetMatrix() const
    {
        if ((static_cast<unsigned char>(packedFormat >> 8) & Matrix3DFlag) == 0)
            return DAT_1458d0810;
        const unsigned char* elements = reinterpret_cast<const unsigned char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(
            elements + DAT_143872fd4[fields.format & OptionalDataMask].matrixOffset * OffsetUnit);
    }
};

struct MatrixHandle {
    const MatrixData* data;
};

class TreeCacheText {
    unsigned char cacheNodeState[0xB0];
    const MatrixHandle* matrix;

protected:
    void getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const;
};

// src: reasoned; combines the view with the cached matrix or the identity transform.
void TreeCacheText::getMatrix4F(Matrix4x4<float>* result, const Matrix4x4<float>& view) const
{
    result->MultiplyMatrix(view, matrix->data->GetMatrix());
}
}
}
}   // namespace f4m_142458350

// @f4 0x1424584c0
namespace f4m_1424584c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424584c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    void Clear();
private:
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
typedef void* SortKeyData;
struct SortKeyInterface
{
};
class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;
};
class BundleEntry
{
    friend class Bundle;
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;
};
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};
class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix            M;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheText : public TreeCacheMeshBase
{
protected:
    virtual void propagateEdgeAA(EdgeAAMode parentEdgeAA);
    TextMeshProvider TMProvider;
};
}}
namespace Scaleform { namespace Render {
void TreeCacheText::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = parentEdgeAA;
    if (GetNode())
        edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) != (unsigned)edgeAA)
    {
        ApplyFlags(NF_EdgeAA_Mask, edgeAA);
        TMProvider.Clear();
    }
}
}}
}   // namespace f4m_1424584c0

// @f4 0x142458550
namespace f4m_142458550 {
struct FUN_142458550_Target
{
    uint8_t unk00[0x4a];
    uint16_t value;
};

extern "C" void FUN_142458550(FUN_142458550_Target* self, uint32_t edx)
{
    uint16_t val = self->value;
    uint32_t r8d = (uint32_t)val & 0xFFFFFFBF;
    r8d |= edx;

    if (r8d != (uint32_t)val)
    {
        self->value = (uint16_t)r8d;
    }
}
}   // namespace f4m_142458550

// @f4 0x142458570
namespace f4m_142458570 {
void FUN_1422f2120(void* state);

struct Object
{
    uint64_t count;
    uint64_t mask;
    uint8_t unknown010;
};

Object* FUN_142458570(Object* object, uint64_t count)
{
    object->count = count;
    object->mask = (uint64_t(1) << count) - 1;
    FUN_1422f2120(&object->unknown010);
    return object;
}
}   // namespace f4m_142458570

// @f4 0x1424585a0
namespace f4m_1424585a0 {
struct HeapSegment {
    void* unk00;
    void* unk08;
    size_t unk10;
    size_t unk18;
    void* unk20;
    size_t unk28;
    void* unk30;
    uint8_t* data;
    uint32_t bitSet[1];
};

struct FreeNode {
    FreeNode* prev;
    FreeNode* next;
    HeapSegment* segment;
    uint32_t shortBlocks;
    uint32_t unk1c;
    size_t blocks;

    size_t GetBlocks() const
    {
        size_t count = shortBlocks;
        if (count >= 0x41)
            count = blocks;
        return count;
    }
};

struct FreeBin {
    size_t mask;

    FreeNode* FUN_1422f29c0(size_t blocks);
    void FUN_1422f2ea0(FreeNode* node);
};

// Writes a free block's size into its header and its trailing boundary tag (long sizes keep 0x41 as a marker).
inline void SetFreeBlocks(FreeNode* node, size_t bytes, size_t blocks)
{
    uint8_t* end = reinterpret_cast<uint8_t*>(node) + bytes;
    if (blocks < 0x41) {
        *reinterpret_cast<uint32_t*>(end - 4) = static_cast<uint32_t>(blocks);
        node->shortBlocks = static_cast<uint32_t>(blocks);
    } else {
        *reinterpret_cast<uint32_t*>(end - 4) = 0x41;
        node->shortBlocks = 0x41;
        *reinterpret_cast<size_t*>(end - 0x10) = blocks;
        node->blocks = blocks;
    }
}

inline void ClearBit(uint32_t* bits, size_t index)
{
    bits[index >> 5] &= ~(1 << (index & 31));
}

inline void SetBit(uint32_t* bits, size_t index)
{
    bits[index >> 5] |= 1 << (index & 31);
}

struct BitSetAllocator {
    size_t minAlignShift;
    void* unk08;
    FreeBin bin;

    void* FUN_1424585a0(size_t size, HeapSegment** allocSegment);
};

// Takes the best-fitting free block for the request, returns an oversized tail to the free bin and marks the first
// and last block of the allocation in the segment's bit set.
void* BitSetAllocator::FUN_1424585a0(size_t size, HeapSegment** allocSegment)
{
    size_t shift = minAlignShift;
    size_t blocks = size >> shift;
    FreeNode* best = bin.FUN_1422f29c0(blocks);
    if (best) {
        HeapSegment* segment = best->segment;
        size_t tailBlocks = best->GetBlocks() - blocks;
        size_t tailBytes = tailBlocks << shift;
        if (tailBytes >= 0x20) {
            FreeNode* tail = reinterpret_cast<FreeNode*>(reinterpret_cast<uint8_t*>(best) + size);
            SetFreeBlocks(tail, tailBytes, tailBlocks);
            tail->segment = segment;
            bin.FUN_1422f2ea0(tail);
            size_t start = ((reinterpret_cast<uint8_t*>(best) - segment->data) + size) >> shift;
            ClearBit(segment->bitSet, start);
            ClearBit(segment->bitSet, start + tailBlocks - 1);
        } else {
            size += tailBytes;
        }
        ptrdiff_t first = (reinterpret_cast<uint8_t*>(best) - segment->data) >> shift;
        SetBit(segment->bitSet, first);
        SetBit(segment->bitSet, first + (size >> shift) - 1);
        *allocSegment = segment;
    }
    return best;
}
}   // namespace f4m_1424585a0

// @f4 0x142458710
namespace f4m_142458710 {
// src: PC_PDB_2019 0x142458710 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes)
namespace Scaleform
{
    class MemoryHeapPT;

    namespace Heap
    {
        // src: PDB 1.10.155 (members; the list-node base as its gap)
        struct HeapSegment
        {
            uint8_t unknown000[0x10];
            unsigned __int64 SelfSize;
            unsigned long SegType;
            unsigned long Alignment;
            unsigned __int64 UseCount;
            MemoryHeapPT* pHeap;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };
    }

    namespace HeapPT
    {
        // src: PDB 1.10.155 (members)
        struct BinLNode
        {
            BinLNode* pPrev;
            BinLNode* pNext;
            Heap::HeapSegment* pSegment;
            unsigned long ShortSize;
            unsigned long Filler;
        };

        // src: PDB 1.10.155 (layout, SetSize, MakeNode, Push, Merge)
        class FreeBin
        {
        public:
            // the size in blocks goes in the node's head and tail: short sizes in one word, longer runs flagged as
            // 65 (one past the 64 list bins) with the full count in the next word at both ends
            static __forceinline void SetSize(unsigned char* node, unsigned __int64 blocks, unsigned __int64 shift)
            {
                unsigned __int64 bytes = blocks << shift;
                BinLNode* listNode = reinterpret_cast<BinLNode*>(node);
                unsigned long* tailSize = reinterpret_cast<unsigned long*>(node + bytes) - 1;
                if (blocks < 64 + 1)
                {
                    listNode->ShortSize = *tailSize = static_cast<unsigned long>(blocks);
                }
                else
                {
                    listNode->ShortSize = *tailSize = 64 + 1;

                    unsigned __int64* headCount = reinterpret_cast<unsigned __int64*>(listNode + 1);
                    unsigned __int64* tailCount = reinterpret_cast<unsigned __int64*>(node + bytes) - 2;
                    *headCount = *tailCount = blocks;
                }
            }

            static __forceinline void MakeNode(Heap::HeapSegment* seg, unsigned char* data, unsigned __int64 blocks,
                                               unsigned __int64 shift)
            {
                SetSize(data, blocks, shift);
                reinterpret_cast<BinLNode*>(data)->pSegment = seg;
            }

            void Push(unsigned char* node);
            void Merge(unsigned char* node, unsigned __int64 shift, bool left, bool right);

            uint8_t unknown000[0x620];
        };

        // src: PDB 1.10.155 (members, GetBitSet, clrBit, markFree, isZero, Free)
        class AllocBitSet1
        {
        public:
            void Free(Heap::HeapSegment* seg, void* ptr, unsigned __int64 bytes);

            // the segment's bit set follows its header
            static unsigned long* GetBitSet(const Heap::HeapSegment* seg)
            {
                return reinterpret_cast<unsigned long*>(const_cast<Heap::HeapSegment*>(seg) + 1);
            }

            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            FreeBin Bin;

        private:
            static __forceinline void clrBit(unsigned long* bitSet, unsigned __int64 idx)
            {
                bitSet[idx >> 5] &= ~(1UL << (idx & 31));
            }

            // a free run has its first and last block bits cleared
            static __forceinline void markFree(unsigned long* bitSet, unsigned __int64 start, unsigned __int64 size)
            {
                clrBit(bitSet, start);
                clrBit(bitSet, start + size - 1);
            }

            static __forceinline bool isZero(const unsigned long* bitSet, unsigned __int64 idx)
            {
                return (bitSet[idx >> 5] & (1UL << (idx & 31))) == 0;
            }
        };

        // the run is marked free in the bit set, made a bin node and merged with free neighbours, or pushed alone
        void AllocBitSet1::Free(Heap::HeapSegment* seg, void* ptr, unsigned __int64 bytes)
        {
            bool freeBefore, freeAfter, notLast;
            unsigned __int64 count;
            unsigned char* dataStart = seg->pData;
            unsigned char* dataEnd = dataStart + seg->DataSize;
            unsigned long* bits = GetBitSet(seg);
            unsigned __int64 first = (static_cast<unsigned char*>(ptr) - dataStart) >> MinAlignShift;
            count = bytes >> MinAlignShift;
            markFree(bits, first, count);
            notLast = static_cast<unsigned char*>(ptr) + bytes < dataEnd;
            freeBefore = first && isZero(bits, first - 1);
            freeAfter = notLast && isZero(bits, first + count);
            Bin.MakeNode(seg, static_cast<unsigned char*>(ptr), count, MinAlignShift);
            if (freeBefore | freeAfter)
            {
                Bin.Merge(static_cast<unsigned char*>(ptr), MinAlignShift, freeBefore, freeAfter);
            }
            else
            {
                Bin.Push(static_cast<unsigned char*>(ptr));
            }
        }
    }
}
}   // namespace f4m_142458710

// @f4 0x142458880
namespace f4m_142458880 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocBitSet1.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142458880
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeapPT;
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
    UPInt           DataSize;
    UByte*          pData;
};
}}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct BinLNode
{
    BinLNode*       pPrev;
    BinLNode*       pNext;
    HeapSegment*    pSegment;
    UPIntHalf       ShortSize;
};
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
};
class FreeBin
{
public:
    enum { BinSize = ListBin::BinSize };
    inline static
    void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize+1)
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(blocks);
        }
        else
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(BinSize+1);
            *(UPInt*)(node + sizeof(BinLNode)) =
            *(UPInt*)(node + bytes - 2*sizeof(UPInt)) = blocks;
        }
    }
    inline static void
    MakeNode(HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }
              void Push(UByte* node);
    inline void Push(HeapSegment* seg, UByte* node,
                        UPInt blocks, UPInt shift)
    {
        MakeNode(seg, node, blocks, shift);
        Push(node);
    }
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
public:
    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }
    void  InitSegment(HeapSegment* seg);
private:
    inline static void clrBit(UInt32* bitSet, UPInt idx)
    {
        bitSet[idx >> 5] &= ~(UInt32(1) << (idx & 31));
    }
    inline static void markFree(UInt32* bitSet, UPInt start, UPInt size)
    {
        clrBit(bitSet, start);
        clrBit(bitSet, start+size-1);
    }
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};
}}
namespace Scaleform { namespace HeapPT {
void AllocBitSet1::InitSegment(HeapSegment* seg)
{
    UPInt blocks = seg->DataSize >> MinAlignShift;
    markFree(GetBitSet(seg), 0, blocks);
    Bin.Push(seg, seg->pData, blocks, MinAlignShift);
}
}}
}   // namespace f4m_142458880

// @f4 0x142458920
namespace f4m_142458920 {
// One allocated block descriptor.  src: reasoned name
struct Block
{
    uint8_t m_auGap00[0x38];
    void* m_pMemory;   // 0x38
};

// The allocator embedded in the owner at +0x10.  src: reasoned name
struct Allocator
{
    uint8_t m_auData[8];
};

// The object whose allocator returns the block.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x10];
    Allocator m_kAllocator;   // 0x10
};

// Returns the block's memory to the allocator.  src: reasoned name
extern "C" void FUN_1422f2770(Allocator* allocator, void* memory);

// src: reasoned name — frees the block through the owner's allocator.
void FUN_142458920(Owner* self, Block* block)
{
    FUN_1422f2770(&self->m_kAllocator, block->m_pMemory);
}
}   // namespace f4m_142458920

// @f4 0x142458930
namespace f4m_142458930 {
// name: solver name, address-suffixed

// src: reasoned name (clears one bit of a bit array indexed by a bit number)
void ClearBit_142458930(uint32_t* bits, uint64_t bit)
{
    bits[bit >> 5] &= ~(1u << (bit & 0x1f));
}
}   // namespace f4m_142458930

// @f4 0x142458950
namespace f4m_142458950 {
bool FUN_142458950(uint32_t* __restrict bits, uint64_t index)
{
    uint8_t low = (unsigned int)index;
    uint64_t bit = 0x1f & low;
    return ((bits[index >> 5]) & (1u << bit)) == 0;
}
}   // namespace f4m_142458950

// @f4 0x142458970
namespace f4m_142458970 {
// Scaleform::HeapPT::AllocBitSet1::markBusy  // src: PDB 1.10.155
// Marks bits [start, start + size) busy in the allocation bit set.
void FUN_142458970(unsigned int* bitSet, unsigned __int64 start, unsigned __int64 size)
{
    bitSet[start >> 5] |= 1u << (start & 0x1F);
    unsigned __int64 last = size - 1 + start;
    bitSet[last >> 5] |= 1u << (last & 0x1F);
}
}   // namespace f4m_142458970

// @f4 0x1424589b0
namespace f4m_1424589b0 {
struct BitSet_1424589b0 {
    uint32_t* bits;
    void Clear(uint64_t i) { bits[i >> 5] &= ~(1u << (i & 31)); }
};

void FUN_1424589b0(uint32_t* bits, uint64_t start, uint64_t count) {
    BitSet_1424589b0 set = { bits };
    set.Clear(start);
    set.Clear(start + count - 1);
}
}   // namespace f4m_1424589b0

// @f4 0x142458a20
namespace f4m_142458a20 {
void FUN_14245fc40(void*, const char*);

void FUN_142458a20(void* aThis, int aByteCount)
{
    if (aThis != 0)
    {
        if (aByteCount > 8)
        {
            FUN_14245fc40(aThis, "Too many bytes for PNG signature");
            __assume(0);
        }
        uint8_t value = (uint8_t)aByteCount;
        if (aByteCount < 0)
            value = 0;
        *(uint8_t*)((uint8_t*)aThis + 0x275) = value;
    }
}
}   // namespace f4m_142458a20

// @f4 0x142458af0
namespace f4m_142458af0 {
extern "C" void FUN_14245f8e0(void* self, const char* msg);
extern "C" void* FUN_142479690(void* self, uint64_t size);
extern "C" const char DAT_143029fb0[];

struct Cls_142458af0 {
    uint8_t unk00[0x158];
    uint32_t unk158;
};

extern "C" void* FUN_142458af0(Cls_142458af0* self, uint32_t count, uint32_t itemSize)
{
    uint32_t saved = self->unk158;
    uint32_t maxCount = 0xFFFFFFFFU / itemSize;
    if (count > maxCount) {
        FUN_14245f8e0(self, DAT_143029fb0);
        return nullptr;
    }
    self->unk158 = saved | 0x100000U;
    void* result = FUN_142479690(self, (uint64_t)count * itemSize);
    self->unk158 = saved;
    return result;
}
}   // namespace f4m_142458af0

// @f4 0x142458b60
namespace f4m_142458b60 {
void FUN_1424796f0();

void FUN_142458b60(void)
{
    FUN_1424796f0();
    return;
}
}   // namespace f4m_142458b60

// @f4 0x142458b70
namespace f4m_142458b70 {
struct Obj { uint8_t unknown0[0x254]; uint32_t f254; };
int FUN_141b68310(int a, int b, int c);
// Stores the queried default into the field.
void FUN_142458b70(Obj* self)
{
    self->f254 = FUN_141b68310(0, 0, 0);
}
}   // namespace f4m_142458b70

// @f4 0x142458c50
namespace f4m_142458c50 {
// rewrite: tag (insights R1870)

struct Tag {};

// src: PC_PDB_2019 0x142458c50 (declaration types; members are read and written at byte offsets)

uint64_t FUN_142479650(uint32_t);
void FUN_142479660(uint64_t);
void FUN_142936d38(uint64_t, uint32_t, uint32_t);

void FUN_142458c50(uint8_t* a0, uint64_t a1, Tag)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    t0 = *(uint64_t*)(a0);
    if ((t0 != (uint64_t)0)) {
        if ((a1 < (uint64_t)0x138)) {
            FUN_142479660(t0);
            r1 = FUN_142479650(2);
            *(uint64_t*)(a0) = r1;
            v0 = r1;
        } else {
            v0 = t0;
        }
        FUN_142936d38(v0, 0, 0x138);
    }
}
}   // namespace f4m_142458c50

// @f4 0x142458ca0
namespace f4m_142458ca0 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
};

void FUN_14245f8e0(void*, const char*, int, int);

void FUN_142458ca0(void* apArg1, Object* apArg2, int apArg3, int apArg4, Tag)
{
    if (apArg1 != 0 && apArg2 != 0)
    {
        if (apArg3 == 1)
        {
            apArg2->me4 |= apArg4;
            return;
        }
        if (apArg3 == 2)
        {
            apArg2->me4 &= ~apArg4;
            return;
        }
        FUN_14245f8e0(apArg1, "Unknown freer parameter in png_data_freer", apArg3, apArg4);
    }
}
}   // namespace f4m_142458ca0
