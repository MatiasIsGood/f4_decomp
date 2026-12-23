// src/f4staging/f4blk_142410000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x14241e180
namespace f4m_14241e180 {
// Releasing a granulator segment: detach it from the used-segment tree and the
// free list, hand the payload stack back to the lite allocator, then release the
// underlying system block. A header page is released once its last segment goes.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    List()
    {
        Root.pNext = Root.pPrev = (T*)&Root;
    }

    void PushBack(T* p)
    {
        p->pPrev        = Root.pPrev;
        p->pNext        = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev        = p;
    }

    static void Remove(T* p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }

private:
    ListNode<T> Root;
};

template<class T, class Accessor>
class List2
{
public:
    List2()
    {
        Accessor::SetPrev(&Root, &Root);
        Accessor::SetNext(&Root, &Root);
    }

    void PushFront(T* p)
    {
        Accessor::SetNext(p, Accessor::GetNext(&Root));
        Accessor::SetPrev(p, &Root);
        Accessor::SetPrev(Accessor::GetNext(&Root), p);
        Accessor::SetNext(&Root, p);
    }

    static void Remove(T* p)
    {
        Accessor::SetNext(Accessor::GetPrev(p), Accessor::GetNext(p));
        Accessor::SetPrev(Accessor::GetNext(p), Accessor::GetPrev(p));
    }

private:
    T Root;
};

class SysAllocPaged
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual bool Free(void* ptr, UPInt size, UPInt alignSize);
};

template<class T, class Accessor>
class RadixTree
{
public:
    enum { KeyBits = 8 * sizeof(UPInt) };

    const T* FindEqual(UPInt key) const
    {
        const T* node = Root;
        UPInt bits = key;
        while (node && Accessor::GetKey(node) != key)
        {
            node = Accessor::GetChild(node, (bits >> (KeyBits - 1)) & 1);
            bits <<= 1;
        }
        return node;
    }

    void Remove(T* node);

    T* Root;
};

namespace HeapPT {

struct HdrPage;

struct HdrPage : ListNode<HdrPage>
{
    UPInt UseCount;
    UPInt Filler[5];
};

struct TreeSeg
{
    TreeSeg* AddrParent;
    TreeSeg* AddrChild[2];
    HdrPage* Headers;
    UByte*   Buffer;
    UPInt    Size;
    UPInt    UseCount;
    unsigned long AlignShift;
    unsigned long HeadBytes;
};

class AllocLite
{
public:
    void ReleaseSegment(TreeSeg* seg);
    UPInt GetMinSize() const { return MinSize; }

    void* unk00;
    UPInt MinSize;
};

class Granulator
{
public:
    struct SegListAccessor
    {
        static void SetPrev(TreeSeg* self, TreeSeg* what) { self->AddrChild[0] = what; }
        static void SetNext(TreeSeg* self, TreeSeg* what) { self->AddrChild[1] = what; }
        static const TreeSeg* GetPrev(const TreeSeg* self) { return self->AddrChild[0]; }
        static const TreeSeg* GetNext(const TreeSeg* self) { return self->AddrChild[1]; }
        static TreeSeg* GetPrev(TreeSeg* self) { return self->AddrChild[0]; }
        static TreeSeg* GetNext(TreeSeg* self) { return self->AddrChild[1]; }
    };

    struct SegTreeAccessor
    {
        static UPInt GetKey(const TreeSeg* n) { return UPInt(n->Buffer); }
        static TreeSeg* GetChild(TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static const TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static TreeSeg** GetChildPtr(TreeSeg* n, UPInt i) { return &n->AddrChild[i]; }

        static TreeSeg* GetParent(TreeSeg* n) { return n->AddrParent; }
        static const TreeSeg* GetParent(const TreeSeg* n) { return n->AddrParent; }

        static void SetParent(TreeSeg* n, TreeSeg* p) { n->AddrParent = p; }
        static void SetChild(TreeSeg* n, UPInt i, TreeSeg* c) { n->AddrChild[i] = c; }
        static void ClearLinks(TreeSeg* n)
        {
            n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0;
        }
    };

    bool freeSegment(TreeSeg* seg);

private:
    bool hasHeaders(const TreeSeg* seg) const
    {
        return (UByte*)seg->Headers + HdrPageSize == seg->Buffer;
    }

    UByte* getSegBase(TreeSeg* seg)
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        return seg->Buffer - hdrSize - seg->HeadBytes;
    }

    UPInt getSegSize(const TreeSeg* seg) const
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        UPInt  tailBytes = seg->HeadBytes ? Allocator.GetMinSize() - seg->HeadBytes : 0;
        return seg->Size + hdrSize + seg->HeadBytes + tailBytes;
    }

public:
    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    unsigned char unk31[0x07];
    List<HdrPage> HdrList;
    List2<TreeSeg, SegListAccessor> FreeSeg;
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;
};

// src: PC_PDB_2019 0x14241e180
bool Granulator::freeSegment(TreeSeg* seg)
{
    HdrPage* hdrPage = seg->Headers;

    bool ret = true;
    UPInt segSize;
    if (!hasHeaders(seg))
    {
        UsedSeg.Remove(seg);
        FreeSeg.PushFront(seg);
        --hdrPage->UseCount;

        segSize = getSegSize(seg);
        Allocator.ReleaseSegment(seg);
        Footprint -= segSize;
        ret = pSysAlloc->Free(getSegBase(seg), segSize,
                              UPInt(1) << UPInt(seg->AlignShift));
    }

    if (hdrPage->UseCount == 1)
    {
        TreeSeg* hdrSeg = (TreeSeg*)UsedSeg.FindEqual(UPInt(hdrPage) + HdrPageSize);
        if (hdrSeg->UseCount == 0)
        {
            UsedSeg.Remove(hdrSeg);
            FreeSeg.PushFront(hdrSeg);

            UByte* hptr = (UByte*)hdrPage;
            for (UPInt i = 0; i < HdrCapacity; ++i)
            {
                seg = (TreeSeg*)(hptr + sizeof(HdrPage) + i * sizeof(TreeSeg));
                FreeSeg.Remove(seg);
            }

            HdrList.Remove(hdrPage);
            segSize = getSegSize(hdrSeg);
            Allocator.ReleaseSegment(hdrSeg);
            Footprint -= segSize;
            ret = pSysAlloc->Free(getSegBase(hdrSeg), segSize,
                                  UPInt(1) << UPInt(hdrSeg->AlignShift));
        }
    }
    return ret;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241e180

// @f4 0x14241e460
namespace f4m_14241e460 {
// Scaleform HeapPT granulator segment visitor.

namespace Scaleform
{
namespace HeapPT
{

// Receives the granule ranges of every segment.
class MemVisitor
{
public:
    virtual ~MemVisitor() {}
    virtual void Visit(int type, void* pdata, size_t size, uintptr_t addr) = 0;
};

// One granulator segment; segments form a list and may carry a child list.
struct Segment
{
    uint8_t Unk00[8];    // +0x00
    Segment* pChildren;  // +0x08
    Segment* pNext;      // +0x10
    uintptr_t Offset;    // +0x18
    uintptr_t Limit;     // +0x20
    uintptr_t Address;   // +0x28
};

struct Granulator
{
    uint8_t Unk00[0x10];  // +0x00
    uintptr_t BaseAddress;

    void visitSegments(Segment* psegment, MemVisitor* pvisitor, int type);
};

// src: PDB 1.10.155
void Granulator::visitSegments(Segment* psegment, MemVisitor* pvisitor, int type)
{
    if (!psegment)
        return;

    do
    {
        visitSegments(psegment->pChildren, pvisitor, type);

        uintptr_t limit = psegment->Limit;
        uintptr_t start = psegment->Offset + BaseAddress;
        uintptr_t adjust = 0;

        if (start == limit)
            adjust = BaseAddress;

        size_t size = (limit - adjust + 0xFFF) & ~(uintptr_t)0xFFF;
        uintptr_t address = (psegment->Address + adjust) & ~(uintptr_t)0xFFF;

        pvisitor->Visit(type, 0, size, address);

        psegment = psegment->pNext;
    } while (psegment);
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241e460

// @f4 0x14241e5d0
namespace f4m_14241e5d0 {
namespace Scaleform {
namespace Heap {

struct HeapSegment {
    HeapSegment* pPrev;
    HeapSegment* pNext;
    uint64_t SelfSize;
    uint32_t SegType;
    uint32_t Alignment;
    uint64_t UseCount;
    void* pHeap;
    uint64_t DataSize;
    unsigned char* pData;
};

}  // namespace Heap

namespace HeapPT {

using Scaleform::Heap::HeapSegment;

struct AllocBitSet1 {
    uint64_t MinAlignShift;
    uint64_t MinAlignMask;

    uint64_t GetBitSetWords(uint64_t dataSize) const
    {
        uint64_t blocks = (dataSize + MinAlignMask) >> MinAlignShift;
        return (blocks + 31) >> 5;
    }
    uint64_t GetBitSetBytes(uint64_t dataSize) const
    {
        return GetBitSetWords(dataSize) * sizeof(uint32_t);
    }
    uint64_t AlignSize(uint64_t size) const
    {
        return (size + MinAlignMask) & ~MinAlignMask;
    }
    void* Alloc(uint64_t size, HeapSegment** allocSeg);
};

class Bookkeeper {
public:
    void* pSysAlloc;
    uint64_t Granularity;
    unsigned char SegmentList[0x10];
    AllocBitSet1 Allocator;
    unsigned char reserved[0x620];
    uint64_t Footprint;

    void* FUN_14241e5d0(uint64_t size);

private:
    __forceinline uint64_t getHeaderSize(uint64_t dataSize) const;
    HeapSegment* allocSegment(uint64_t size);
};

uint64_t Bookkeeper::getHeaderSize(uint64_t dataSize) const
{
    uint64_t n = (dataSize + Granularity - 1) / Granularity * Granularity;
    while (n < ((Allocator.GetBitSetBytes(n) + sizeof(HeapSegment) + 31) & ~uint64_t(31)) + dataSize)
        n += Granularity;
    return n;
}

void* Bookkeeper::FUN_14241e5d0(uint64_t size)
{
    uint64_t t = Allocator.AlignSize(size < 32 ? 32 : size);

    HeapSegment* seg;
    void* ptr = Allocator.Alloc(t, &seg);
    if (ptr)
    {
        ++seg->UseCount;
        return ptr;
    }
    {
        uint64_t n = getHeaderSize(t);
        seg = allocSegment(n);
        if (!seg)
            return nullptr;

        HeapSegment* allocSeg;
        ptr = Allocator.Alloc(t, &allocSeg);
    }
    ++seg->UseCount;
    return ptr;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241e5d0

// @f4 0x14241e6e0
namespace f4m_14241e6e0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Bookkeeper.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241e6e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
};
enum HeapConstants
{
    Heap_AllowTinyBlocks           = 0x10,
    Heap_AllowDynaSize             = 0x20,
    Heap_StarterGranularity        = 32*1024,
    Heap_StarterHeaderPageSize     = 8*1024,
    Heap_GranulatorHeaderPageSize  = 8*1024,
    Heap_BookkeeperGranularity     = 32*1024,
    Heap_Lv1_PageShift     = 12,
    Heap_Lv2_PageShift     = 20,
    Heap_Lv3_PageShift     = 28,
    Heap_Lv4_PageShift     = 40,
    Heap_Lv5_PageShift     = 52,
    Heap_Lv6_PageShift     = 64,
    Heap_Lv1_TableSize     = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize     = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize     = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize     = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize     = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),
    Heap_Root_TableSize    = Heap_Lv5_TableSize,
    Heap_Root_PageShift    = Heap_Lv5_PageShift,
    Heap_PageShift         = Heap_Lv1_PageShift,
    Heap_PageSize          = 1 << Heap_PageShift,
    Heap_PageMask          =      Heap_PageSize-1,
    Heap_SegmentTiny1      = 0,
    Heap_SegmentTiny2      = 1,
    Heap_SegmentTiny3      = 2,
    Heap_SegmentTiny4      = 3,
    Heap_SegmentTiny5      = 4,
    Heap_SegmentTiny6      = 5,
    Heap_SegmentTiny7      = 6,
    Heap_SegmentTiny8      = 7,
    Heap_SegmentBookkeeper = 8,
    Heap_SegmentSystem     = 9,
    Heap_SegmentBitSet     = 10,
    Heap_SegmentUndefined  = 16,
    Heap_MinShift          = 5,
    Heap_MinSize           = 1 << Heap_MinShift,
    Heap_MinMask           =      Heap_MinSize-1,
    Heap_TinyBinSize      = 8,
    Heap_DummyValue
};
}}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
};
}}
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
    T*      pTable;
    UPInt   RefCount;
public:
    T*      GetTable(UPInt i) const     { return &pTable[i];                }
};
struct HeapHeader1
{
    HeapSegment*    pSegment;
};
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
typedef HeapHeader<HeapHeader2, Heap_Lv2_TableSize> HeapHeader3;
typedef HeapHeader<HeapHeader3, Heap_Lv3_TableSize> HeapHeader4;
typedef HeapHeader<HeapHeader4, Heap_Lv4_TableSize> HeapHeader5;
typedef HeapHeader5 HeapHeaderRoot;
class PageTable
{
public:
    inline HeapSegment*  GetSegmentSafe(UPInt address) const
    {
        UPInt i5 = address >> Heap_Lv5_PageShift;
        UPInt i4 = (address & ((UPInt(1) << Heap_Lv5_PageShift) - 1)) >> Heap_Lv4_PageShift;
        UPInt i3 = (address & ((UPInt(1) << Heap_Lv4_PageShift) - 1)) >> Heap_Lv3_PageShift;
        UPInt i2 = (address & ((UPInt(1) << Heap_Lv3_PageShift) - 1)) >> Heap_Lv2_PageShift;
        UPInt i1 = (address & ((UPInt(1) << Heap_Lv2_PageShift) - 1)) >> Heap_Lv1_PageShift;
        const HeapHeaderRoot* table5 = RootTable + i5;
        if (table5)
        {
            const HeapHeader4* table4 = table5->GetTable(i4);
            if (table4)
            {
                const HeapHeader3* table3 = table4->GetTable(i3);
                if (table3)
                {
                    const HeapHeader2* table2 = table3->GetTable(i2);
                    if (table2)
                    {
                        const HeapHeader1* table1 = table2->GetTable(i1);
                        if (table1)
                        {
                            return table1->pSegment;
                        }
                    }
                }
            }
        }
        return 0;
    }
private:
    Starter*   pStarter;
    HeapHeaderRoot RootTable[Heap_Root_TableSize];
};
extern PageTable* DAT_1465819f0;
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
public:
    UPInt AlignSize(UPInt size) const
    {
        return (size + MinAlignMask) & ~MinAlignMask;
    }
    void  Free(HeapSegment* seg, void* ptr, UPInt size);
private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
};
}}
namespace Scaleform { namespace HeapPT {
class Bookkeeper
{
public:
    typedef List<HeapSegment> SegmentListType;
    void   Free(void* ptr, UPInt size);
private:
    void            freeSegment(HeapSegment* seg);
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    SegmentListType     SegmentList;
    AllocBitSet1        Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
void Bookkeeper::Free(void* ptr, UPInt size)
{
    HeapSegment* seg = DAT_1465819f0->GetSegmentSafe(UPInt(ptr));
    size = Allocator.AlignSize((size < Heap_MinSize) ? Heap_MinSize : size);
    Allocator.Free(seg, ptr, size);
    if (--seg->UseCount == 0)
    {
        freeSegment(seg);
    }
}
}}
}   // namespace f4m_14241e6e0

// @f4 0x14241e870
namespace f4m_14241e870 {
// Walks the entries of a circular list and hands each one to a visitor, then hands over the
// trailing block, depending on the flag bits.

struct Link {
    uint64_t unk00;
    Link* next;       // +0x08
};

struct ListNode {
    Link link;
    uint8_t unk10[0x20];
    void* first;      // +0x30
    void* second;     // +0x38
};

class Visitor {
public:
    virtual void V00();
    virtual void VisitNode(ListNode* node, void* first, void* second, int kind);  // +0x08
};

struct Block {
    uint8_t unk[0x20];
};

void FUN_1422f31f0(Block* block, Visitor* visitor, void* arg, int kind);

struct Collection {
    uint8_t unk00[0x10];
    Link sentinel;       // +0x10
    void* extra;         // +0x20
    uint8_t unk28[8];
    Block block;         // +0x30
    void Accept(Visitor* visitor, uint32_t flags);
};

void Collection::Accept(Visitor* visitor, uint32_t flags)
{
    if (flags & 4) {
        ListNode* it = (ListNode*)sentinel.next;
        ListNode* end = (ListNode*)&sentinel;
        while (it != end) {
            visitor->VisitNode(it, it->second, it->first, 4);
            it = (ListNode*)it->link.next;
        }
        if (flags & 8)
            FUN_1422f31f0(&block, visitor, extra, 5);
    }
}
}   // namespace f4m_14241e870

// @f4 0x14241e910
namespace f4m_14241e910 {
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1422f32f0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14241e910(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  for (value1 = *(int64_t *)(argument1 + 0x18); value1 != argument1 + 0x10;
      value1 = *(int64_t *)(value1 + 8)) {
    ((Callback5V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(3), (uint64_t)(0), (uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x10)));
  }
  FUN_1422f32f0((uint64_t)(argument1 + 0x30), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(0x83));
  return;
}
}   // namespace f4m_14241e910

// @f4 0x14241e9a0
namespace f4m_14241e9a0 {
namespace Scaleform {
namespace Heap {
struct HeapSegment {
    struct {
        void* value;
        void assign(void* p) { value = p; }
    } pPrev;
    HeapSegment* pNext;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    void* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};
}
namespace HeapPT {
typedef struct {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Heap::HeapSegment* Alloc(unsigned __int64, unsigned int);
    virtual void Free(Heap::HeapSegment*, unsigned __int64, unsigned int);
} SysAllocPaged;
typedef struct {
    bool MapRange(void*, unsigned __int64);
    void SetSegmentInRange(unsigned __int64, unsigned __int64, Heap::HeapSegment*);
} PageTable;
typedef struct {
    unsigned __int64 shift;
    unsigned __int64 base;
    void InitSegment(Heap::HeapSegment*);
} AllocBitSet1;
typedef struct {
    Heap::HeapSegment* pNext;
    Heap::HeapSegment* pPrev;
} SegmentList;
typedef struct {
    SysAllocPaged* pSysAlloc;
    unsigned __int64 Granularity;
    SegmentList SegmentListHead;
    AllocBitSet1 Allocator;
    char padAfterAllocator[0x620];
    unsigned __int64 Footprint;
private:
    Heap::HeapSegment* allocSegment(unsigned __int64 dataSize);
} Bookkeeper;
}
}

extern "C" Scaleform::HeapPT::PageTable* DAT_1465819f0;

// src: PC_PDB_2019 0x14241e9a0
Scaleform::Heap::HeapSegment* Scaleform::HeapPT::Bookkeeper::allocSegment(unsigned __int64 dataSize)
{
    Scaleform::Heap::HeapSegment* segment = pSysAlloc->Alloc(dataSize, 0x1000);
    if (!segment)
        return 0;

    segment->SelfSize = dataSize;
    segment->SegType = 8;
    segment->Alignment = 0xc;
    segment->UseCount = 0;
    segment->pHeap = 0;
    segment->DataSize = 0;
    segment->pData = 0;

    bool mapped = DAT_1465819f0->MapRange(segment, dataSize);
    if (!mapped) {
        pSysAlloc->Free(segment, dataSize, 0x1000);
        return 0;
    }

    DAT_1465819f0->SetSegmentInRange((unsigned __int64)segment, dataSize, segment);
    SegmentList* list = &SegmentListHead;
    unsigned __int64 tableShift = Allocator.shift;
    unsigned __int64 tableBase = Allocator.base;
    unsigned __int64 tableSize = (tableBase + dataSize) >> tableShift;
    tableSize = (tableSize + 0x1f) >> 5;
    tableSize = (tableSize * 4 + 0x5f) & ~0x1full;
    segment->DataSize = dataSize - tableSize;
    segment->pData = (unsigned char*)((char*)segment + tableSize);

    segment->pNext = list->pPrev;
    segment->pPrev.assign((void*)list);
    list->pPrev->pPrev.value = segment;
    list->pPrev = segment;
    Allocator.InitSegment(segment);
    Footprint += segment->SelfSize;
    return segment;
}
}   // namespace f4m_14241e9a0

// @f4 0x14241eab0
namespace f4m_14241eab0 {
uint64_t FUN_142458920(uint64_t);
uint64_t FUN_1422f1e30(uint64_t, uint64_t, uint64_t);
class DispatchInterface14241eab0_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t) = 0;
};

extern uint64_t DAT_1465819f0;

uint64_t FUN_14241eab0(uint64_t arg1, uint64_t arg2)
{
    FUN_142458920((arg1 + 0x20));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(value5) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value9 = DAT_1465819f0;
    FUN_1422f1e30(value9, arg2, value8);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x650) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x650) - value11);
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    return reinterpret_cast<DispatchInterface14241eab0_69*>(value12)->Invoke(arg2, value15, 0x1000);
}
}   // namespace f4m_14241eab0

// @f4 0x14241eb50
namespace f4m_14241eb50 {
void FUN_1422f2120(void* state);

struct Object
{
    uint64_t count;
    uint64_t mask;
    uint8_t unknown010;
};

Object* FUN_14241eb50(Object* object, uint64_t count)
{
    object->count = count;
    object->mask = (uint64_t(1) << count) - 1;
    FUN_1422f2120(&object->unknown010);
    return object;
}
}   // namespace f4m_14241eb50

// @f4 0x14241eb80
namespace f4m_14241eb80 {
// src: PDB 1.10.155
namespace Scaleform {
namespace Heap {
class MemoryHeapPT;

struct HeapSegment
{
    void* pPrev;
    void* pNext;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    MemoryHeapPT* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};
}

namespace HeapPT {
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    Scaleform::Heap::HeapSegment* pSegment;
    unsigned int ShortSize;
    unsigned int Filler;
};

struct BinTNode : BinLNode
{
    unsigned __int64 Size;
};

struct FreeBin
{
    unsigned char Opaque[1568];
};

class AllocBitSet2
{
public:
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    FreeBin Bin;

    void* Alloc(unsigned __int64 bytes, unsigned __int64 alignSize, Scaleform::Heap::HeapSegment** allocSeg);
};
}
}

extern "C" {
void* FUN_1422f2840(void* pbin, unsigned __int64 size, unsigned __int64 minAlignShift, unsigned __int64 alignMask);
unsigned char* FUN_1422f2540(void* pnode, unsigned __int64 alignMask);
void FUN_1422f2ea0(void* pbin, void* pnode);
unsigned char FUN_142040390(unsigned __int64 size);
void FUN_14241f290(unsigned int* pbits, unsigned __int64 start, unsigned __int64 count, unsigned __int64 alignShift);
}

// src: PC_PDB_2019 0x14241eb80
void* Scaleform::HeapPT::AllocBitSet2::Alloc(unsigned __int64 bytes, unsigned __int64 alignSize, Scaleform::Heap::HeapSegment** allocSeg)
{
    unsigned __int64 minAlignShift = MinAlignShift;
    Scaleform::HeapPT::BinTNode* node = (Scaleform::HeapPT::BinTNode*)FUN_1422f2840(&Bin, bytes >> minAlignShift, minAlignShift, alignSize - 1);
    if (node != nullptr)
    {
        Scaleform::Heap::HeapSegment* pSegment = node->pSegment;
        char* pData = (char*)pSegment->pData;
        unsigned char* aligned = (unsigned char*)FUN_1422f2540(node, alignSize - 1);
        unsigned __int64 shortSize = node->ShortSize;
        unsigned __int64 headBytes = (unsigned __int64)((char*)aligned - (char*)node);
        if (shortSize >= 0x41)
            shortSize = node->Size;
        unsigned __int64 remainder = (unsigned __int64)node + (shortSize << minAlignShift) - (unsigned __int64)aligned - bytes;

        unsigned int* pbits = (unsigned int*)(pSegment + 1);
        if (headBytes != 0)
        {
            unsigned __int64 headUnits = headBytes >> minAlignShift;
            unsigned __int64 headSize = headUnits << minAlignShift;
            if (headUnits < 0x41)
            {
                *(unsigned int*)((char*)node + headSize - 4) = (unsigned int)headUnits;
                node->ShortSize = (unsigned int)headUnits;
            }
            else
            {
                *(unsigned int*)((char*)node + headSize - 4) = 0x41;
                node->ShortSize = 0x41;
                *(unsigned __int64*)((char*)node + headSize - 0x10) = headUnits;
                node->Size = headUnits;
            }
            node->pSegment = pSegment;
            FUN_1422f2ea0(&Bin, node);

            unsigned __int64 nodeIndex = ((char*)node - pData) >> minAlignShift;
            pbits[nodeIndex >> 4] &= ~(3 << ((2 * nodeIndex) & 0x1E));
            nodeIndex += headUnits - 1;
            pbits[nodeIndex >> 4] &= ~(3 << ((2 * nodeIndex) & 0x1E));
        }
        else
        {
        }

        if (remainder >= 0x20)
        {
            unsigned __int64 tailUnits = remainder >> minAlignShift;
            unsigned __int64 tailSize = tailUnits << minAlignShift;
            Scaleform::HeapPT::BinTNode* newNode = (Scaleform::HeapPT::BinTNode*)(aligned + bytes);
            if (tailUnits < 0x41)
            {
                *(unsigned int*)((char*)newNode + tailSize - 4) = (unsigned int)tailUnits;
                newNode->ShortSize = (unsigned int)tailUnits;
            }
            else
            {
                *(unsigned int*)((char*)newNode + tailSize - 4) = 0x41;
                newNode->ShortSize = 0x41;
                *(unsigned __int64*)((char*)newNode + tailSize - 0x10) = tailUnits;
                newNode->Size = tailUnits;
            }
            newNode->pSegment = pSegment;
            FUN_1422f2ea0(&Bin, newNode);

            unsigned __int64 newIndex = ((char*)aligned + bytes - pData) >> minAlignShift;
            pbits[newIndex >> 4] &= ~(3 << ((2 * newIndex) & 0x1E));
            newIndex += tailUnits - 1;
            pbits[newIndex >> 4] &= ~(3 << ((2 * newIndex) & 0x1E));
        }
        else
        {
            bytes += remainder;
        }

        unsigned char upperBit = FUN_142040390(alignSize);
        FUN_14241f290(pbits, ((char*)aligned - pData) >> minAlignShift, bytes >> minAlignShift, upperBit - minAlignShift);
        *allocSeg = pSegment;
        return aligned;
    }
    return node;
}
}   // namespace f4m_14241eb80

// @f4 0x14241edd0
namespace f4m_14241edd0 {
// src: PC_PDB_2019 0x14241edd0

struct HeapSegment {
    uint64_t unk00[6]; // +0x00..+0x2f
    size_t dataSize;   // +0x30
    uint8_t* pData;    // +0x38
    uint32_t bitset[1];// +0x40
};

struct TreeNode {
    uint64_t unk00[2]; // +0x00..+0x0f
    HeapSegment* seg;  // +0x10
    uint32_t shortSize;// +0x18
    uint32_t unk1c;    // +0x1c
    size_t longSize;   // +0x20
};

struct AllocBin {
    uint64_t unk00[4];
};

struct AllocBitSet2 {
    size_t minAlignShift; // +0x00
    uint64_t unk08;       // +0x08
    AllocBin bin;         // +0x10
};

extern "C" {
    TreeNode* FUN_1422f29c0(AllocBin* bin, size_t blocks);
    void FUN_1422f2ea0(AllocBin* bin, TreeNode* node);
    void FUN_14241f290(uint32_t* bitset, ptrdiff_t idx, size_t blocks, int val);
}

uint8_t* FUN_14241edd0(AllocBitSet2* self, size_t size, HeapSegment** outSeg) {
    TreeNode* node = FUN_1422f29c0(&self->bin, size >> self->minAlignShift);
    if (node) {
        size_t shift = self->minAlignShift;
        HeapSegment* seg = node->seg;
        uint8_t* pData = seg->pData;
        size_t blocks = size >> shift;
        uint32_t* bitset = seg->bitset;
        size_t nodeBlocks = node->shortSize;
        if (nodeBlocks >= 0x41) {
            nodeBlocks = node->longSize;
        }
        size_t remBlocks = nodeBlocks - blocks;
        size_t remBytes = remBlocks << shift;
        if (remBytes >= 0x20) {
            uint8_t* remPtr = (uint8_t*)node + size;
            TreeNode* remNode = (TreeNode*)remPtr;
            if (remBlocks < 0x41) {
                *(uint32_t*)(remPtr + remBytes - 4) = (uint32_t)remBlocks;
                remNode->shortSize = (uint32_t)remBlocks;
            } else {
                *(uint32_t*)(remPtr + remBytes - 4) = 0x41;
                remNode->shortSize = 0x41;
                *(size_t*)(remPtr + remBytes - 0x10) = remBlocks;
                remNode->longSize = remBlocks;
            }
            remNode->seg = seg;
            FUN_1422f2ea0(&self->bin, remNode);
            ptrdiff_t idx = ((uint8_t*)node - pData + (ptrdiff_t)size) >> shift;
            bitset[(size_t)idx >> 4] &= ~(3U << ((idx * 2) & 0x1e));
            size_t endIdx = (size_t)idx - 1 + remBlocks;
            bitset[endIdx >> 4] &= ~(3U << ((endIdx * 2) & 0x1e));
        } else {
            size += remBytes;
        }
        FUN_14241f290(bitset, ((uint8_t*)node - pData) >> shift, size >> shift, 0);
        *outSeg = seg;
    }
    return (uint8_t*)node;
}
}   // namespace f4m_14241edd0

// @f4 0x14241ef30
namespace f4m_14241ef30 {
namespace Scaleform {
namespace Heap {

struct HeapSegment {
    char reserved[0x30];
    unsigned __int64 DataSize;
    unsigned char* pData;
    unsigned int Bits[0x100];
};

} // namespace Heap

namespace HeapPT {

struct BinTNode {
    char reserved[0x10];
    Scaleform::Heap::HeapSegment* pSegment;
    unsigned int ShortSize;
    unsigned int padding;
    unsigned __int64 Size;
};

struct FreeBin {
    void Merge(unsigned char* node, unsigned __int64 alignShift, bool left, bool right);
    void Push(unsigned char* node);
};

class AllocBitSet2 {
public:
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    FreeBin Bin;

    void Free(Scaleform::Heap::HeapSegment* seg, void* ptr);
};

} // namespace HeapPT
} // namespace Scaleform

extern "C" {
unsigned __int64 FUN_1422f08e0(const unsigned int* bits, unsigned __int64 index);
void FUN_1422f2670(void* bin, unsigned char* node, unsigned __int64 alignShift, bool left, bool right);
void FUN_1422f2ea0(void* bin, unsigned char* node);
}

void Scaleform::HeapPT::AllocBitSet2::Free(Scaleform::Heap::HeapSegment* seg, void* ptr) // src: PC_PDB_2019 0x14241ef30
{
    unsigned __int64 shift = MinAlignShift;
    unsigned __int64 end = seg->DataSize + (unsigned __int64)seg->pData;
    unsigned int* bits = seg->Bits;
    unsigned char* node = (unsigned char*)ptr;
    unsigned __int64 index = (unsigned __int64)(((__int64)ptr - (__int64)seg->pData) >> shift);
    unsigned __int64 blockSize = FUN_1422f08e0(bits, index);

    bits[index >> 4] &= ~(3u << ((2 * index) & 0x1E));
    bits[(blockSize + index - 1) >> 4] &= ~(3u << ((2 * (blockSize + index - 1)) & 0x1E));

    bool canMergeRight = (unsigned __int64)node + (blockSize << shift) < end;
    bool canMergeLeft = index != 0 && ((bits[(index - 1) >> 4] >> ((2 * (index - 1)) & 0x1E)) & 3) == 0;
    bool right = canMergeRight && ((bits[(blockSize + index) >> 4] >> ((2 * (blockSize + index)) & 0x1E)) & 3) == 0;

    unsigned __int64 byteSize = blockSize << shift;
    if (blockSize < 0x41) {
        *(unsigned int*)((unsigned __int64)node + byteSize - 4) = (unsigned int)blockSize;
        ((BinTNode*)node)->ShortSize = (unsigned int)blockSize;
    } else {
        *(unsigned int*)((unsigned __int64)node + byteSize - 4) = 0x41;
        ((BinTNode*)node)->ShortSize = 0x41;
        *(unsigned __int64*)((unsigned __int64)node + byteSize - 0x10) = blockSize;
        ((BinTNode*)node)->Size = blockSize;
    }
    ((BinTNode*)node)->pSegment = seg;

    if ((canMergeLeft | right) != 0)
        FUN_1422f2670(&Bin, node, shift, canMergeLeft, right);
    else
        FUN_1422f2ea0(&Bin, node);
}
}   // namespace f4m_14241ef30
