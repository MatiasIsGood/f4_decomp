// src/f4staging/f4blk_1422f0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f4500
namespace f4m_1422f4500 {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void Fn2();
    virtual void GetGranularity(void* info);
};

namespace HeapPT {

struct Granulator {
    SysAllocPaged* alloc;
};

extern "C" Granulator* FUN_14241d5c0(void* place, SysAllocPaged* sysAlloc,
                                      unsigned __int64 a, unsigned __int64 b, unsigned __int64 c);

struct K2Info {
    unsigned __int64 minAlign;
    unsigned __int64 maxAlign;
    unsigned __int64 unused1;
    unsigned __int64 sysDirect;
    unsigned __int64 maxGran;
    unsigned __int64 unused2;
};

class SysAllocGranulator {
public:
    SysAllocPaged base;
    Granulator* pGranulator;
    unsigned __int64 SysDirectThreshold;
    unsigned __int64 MaxHeapGranularity;
    unsigned __int64 MinAlign;
    unsigned __int64 MaxAlign;
    unsigned __int64 SysDirectFootprint;
    unsigned char PrivateData[0x100];

    void Init(SysAllocPaged* sysAlloc);
};

// src: PC_PDB_2019 0x1422f4500
void SysAllocGranulator::Init(SysAllocPaged* sysAlloc)
{
    Granulator* g;
    if (PrivateData)
        g = FUN_14241d5c0(PrivateData, sysAlloc, 0x1000, 0x1000, 0x2000);
    else
        g = 0;
    pGranulator = g;
    K2Info info;
    memset(&info, 0, sizeof(info));
    g->alloc->GetGranularity(&info);
    SysDirectThreshold = info.sysDirect;
    MaxAlign = info.maxAlign;
    MaxHeapGranularity = info.maxGran;
    MinAlign = info.minAlign;
    if (!MinAlign)
        MinAlign = 1;
    if (!MaxAlign)
        MaxAlign = 0x8000000000000000ULL;
}

}}
}   // namespace f4m_1422f4500

// @f4 0x1422f4710
namespace f4m_1422f4710 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocEngine.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f4710
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
inline UByte UpperBit(UPInt val);
}}
namespace Scaleform {
class Lock
{
};
class LockSafe
{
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
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeapPT;
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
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
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAllocPaged : public SysAllocBase
{
public:
    struct Info
    {
        UPInt   MinAlign;
        UPInt   MaxAlign;
        UPInt   Granularity;
        UPInt   SysDirectThreshold;
        UPInt   MaxHeapGranularity;
        bool    HasRealloc;
    };
    virtual void    GetInfo(Info* i) const = 0;
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
    T*  Root;
};
template<class T, class Accessor> class RadixTreeMulti
{
};
}
namespace Scaleform {
namespace HeapPT {
using namespace Heap;
struct HdrPage;
struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    HdrPage*    Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    UPIntHalf   AlignShift;
};
struct DualTNode : ListNode<DualTNode>
{
};
class AllocLite
{
    typedef DualTNode FreeNode;
public:
    struct SizeAccessor
    {
    };
    struct AddrAccessor
    {
    };
private:
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;
    UPInt           MinShift;
    UPInt           MinSize;
    UPInt           MinMask;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
    UPInt           FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
class Granulator
{
    typedef TreeSeg Segment;
public:
    struct SegListAccessor
    {
    };
    struct SegTreeAccessor
    {
    };
    typedef List<HdrPage>                           HdrListType;
    typedef List2<Segment, SegListAccessor>         SegListType;
    typedef RadixTree<Segment, SegTreeAccessor>     SegTreeType;
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    UPInt               HdrPageSize;
    UPInt               HdrCapacity;
    UPInt               MinAlign;
    UPInt               MaxAlign;
    bool                HasRealloc;
    HdrListType         HdrList;
    SegListType         FreeSeg;
    SegTreeType         UsedSeg;
    UPInt               Footprint;
    AllocLite           Allocator;
};
}}
namespace Scaleform { namespace HeapPT {
class Starter
{
private:
    Granulator Allocator;
};
}}
namespace Scaleform {
namespace HeapPT {
struct BinLNode
{
};
struct BinTNode : BinLNode
{
};
struct ListBin
{
    enum { BinSize = 8*sizeof(UPInt) };
    UPInt       Mask;
    BinLNode*   Roots[BinSize];
};
struct TreeBin
{
    enum
    {
        BinSize   = ListBin::BinSize,
        SizeShift = (sizeof(void*) > 4) ? 6 : 5,
        SizeLimit = (sizeof(void*) > 4) ? 0xFFFFFFFFU : 0xFFFFU
    };
    UPInt       Mask;
    BinTNode*   Roots[BinSize];
};
class FreeBin
{
private:
    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt   FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
class Bookkeeper
{
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet2
{
public:
    AllocBitSet2(UPInt minAlignShift);
private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};
}}
namespace Scaleform { namespace HeapPT {
class AllocEngine
{
public:
    struct TinyBlock : ListNode<TinyBlock>
    {
    };
private:
    typedef List<HeapSegment> SegmentListType;
    typedef List<TinyBlock>   TinyListType;
public:
    AllocEngine(SysAllocPaged* sysAlloc,
                MemoryHeapPT*  heap,
                unsigned       allocFlags,
                UPInt          minAlignSize=16,
                UPInt          granularity=8*1024,
                UPInt          reserve=8*1024,
                UPInt          internalThreshold=128*1024,
                UPInt          limit=0);
private:
    HeapSegment*    allocSegmentBitSet(UPInt size, UPInt alignSize,
                                       UPInt granularity,
                                       bool* limHandlerOK);
private:
    MemoryHeapPT*       pHeap;
    SysAllocPaged*      pSysAlloc;
    Bookkeeper*         pBookkeeper;
    UPInt               MinAlignShift;
    UPInt               MinAlignMask;
    AllocBitSet2        Allocator;
    SegmentListType     SegmentList;
    TinyListType        TinyBlocks[Heap_TinyBinSize];
    bool                AllowTinyBlocks;
    bool                AllowDynaSize;
    bool                Valid;
    bool                HasRealloc;
    UPInt               SysGranularity;
    UPInt               Granularity;
    UPInt               Reserve;
    UPInt               Threshold;
    UPInt               SysDirectThreshold;
    UPInt               Footprint;
    UPInt               TinyFreeSpace;
    UPInt               SysDirectSpace;
    HeapSegment*        pCachedBSeg;
    HeapSegment*        pCachedTSeg;
    UPInt               Limit;
    void*               pLimHandler;
};
}}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform { namespace HeapPT {
class SysAllocGranulator : public SysAllocPaged
{
public:
    virtual void    GetInfo(Info* i) const;
private:
    Granulator* pGranulator;
    UPInt       SysDirectThreshold;
    UPInt       MaxHeapGranularity;
    UPInt       MinAlign;
    UPInt       MaxAlign;
    UPInt       SysDirectFootprint;
    UPInt       PrivateData[32];
};
class SysAllocWrapper : public SysAllocPaged
{
public:
    virtual void    GetInfo(Info* i) const;
private:
    SysAllocGranulator  Allocator;
    SysAllocPaged*      pSrcAlloc;
    SysAllocPaged*      pSysAlloc;
    UPInt               SysGranularity;
    UPInt               MinAlign;
    UPInt               UsedSpace;
};
class HeapRoot
{
public:
    Bookkeeper*         GetBookkeeper() { return &AllocBookkeeper;  }
private:
    SysAllocWrapper     AllocWrapper;
    Starter             AllocStarter;
    Bookkeeper          AllocBookkeeper;
};
extern HeapRoot* DAT_146591a08;
}}
namespace Scaleform { namespace HeapPT {
AllocEngine::AllocEngine(SysAllocPaged* sysAlloc,
                         MemoryHeapPT*  heap,
                         unsigned       allocFlags,
                         UPInt          minAlignSize,
                         UPInt          granularity,
                         UPInt          reserve,
                         UPInt          threshold,
                         UPInt       limit) :
    pHeap(heap),
    pSysAlloc(sysAlloc),
    pBookkeeper(DAT_146591a08->GetBookkeeper()),
    MinAlignShift(Alg::UpperBit(minAlignSize)),
    MinAlignMask((UPInt(1) << MinAlignShift) - 1),
    Allocator(MinAlignShift),
    AllowTinyBlocks((allocFlags & Heap_AllowTinyBlocks) != 0),
    AllowDynaSize((allocFlags & Heap_AllowDynaSize) != 0),
    Valid(false),
    HasRealloc(false),
    SysGranularity(Heap_PageSize),
    Granularity((granularity + Heap_PageMask) & ~UPInt(Heap_PageMask)),
    Reserve((reserve + Granularity-1) / Granularity * Granularity),
    Threshold(threshold),
    SysDirectThreshold(0),
    Footprint(0),
    TinyFreeSpace(0),
    SysDirectSpace(0),
    pCachedBSeg(0),
    pCachedTSeg(0),
    Limit(limit),
    pLimHandler(0)
{
    SysAllocPaged::Info i;
    memset(&i, 0, sizeof(SysAllocPaged::Info));
    pSysAlloc->GetInfo(&i);
    HasRealloc = i.HasRealloc;
    if (i.Granularity < Heap_PageSize)
        i.Granularity = Heap_PageSize;
    SysGranularity     = i.Granularity;
    SysDirectThreshold = i.SysDirectThreshold;
    Granularity = (Granularity + i.Granularity-1) / i.Granularity * i.Granularity;
    if (i.MaxHeapGranularity)
    {
        i.MaxHeapGranularity = (i.MaxHeapGranularity + Heap_PageMask) & ~Heap_PageMask;
        if (Granularity > i.MaxHeapGranularity)
        {
            Granularity     = i.MaxHeapGranularity;
            AllowTinyBlocks = false;
            AllowDynaSize   = false;
        }
    }
    if (Threshold < 32*SysGranularity && Threshold)
        Threshold = 32*SysGranularity;
    if (SysDirectThreshold)
    {
        if (Threshold > SysDirectThreshold)
            Threshold = SysDirectThreshold;
        if (Threshold < Heap_PageSize && Threshold)
            Threshold = Heap_PageSize;
        if (Granularity > SysDirectThreshold)
        {
            Granularity = SysDirectThreshold;
            Granularity = (Granularity + Heap_PageMask) & ~Heap_PageMask;
        }
        if (SysGranularity > SysDirectThreshold)
        {
            SysGranularity = SysDirectThreshold;
            SysGranularity = (SysGranularity + Heap_PageMask) & ~Heap_PageMask;
        }
        if (Reserve > SysDirectThreshold)
            Reserve = SysDirectThreshold;
        AllowDynaSize = false;
    }
    bool t;
    Valid = Reserve ? allocSegmentBitSet(Reserve, minAlignSize, Granularity, &t) != 0 : true;
}
}}
}   // namespace f4m_1422f4710
