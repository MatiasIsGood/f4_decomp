// src/f4staging/f4blk_1422f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1422f6410
namespace f4m_1422f6410 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocEngine.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f6410
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
};
class LockSafe
{
public:
    void DoLock()
    {
        mLock.DoLock();
    }
    void Unlock()
    {
        mLock.Unlock();
    }
    class Locker
    {
    public:
        LockSafe *pLock;
        Locker(LockSafe *lock)
        {
            pLock = lock;
            pLock->DoLock();
        }
        ~Locker()
        {
            pLock->Unlock();
        }
    };
private:
    Lock mLock;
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
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
    UPInt           DataSize;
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
};
class SysAllocPaged : public SysAllocBase
{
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
namespace Scaleform { namespace HeapPT {
template<class T, UPInt N> class HeapHeader
{
};
struct HeapHeader1
{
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
public:
    UPInt   GetTotalFreeSpace(UPInt shift) const
    {
        return FreeBlocks << shift;
    }
private:
    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt   FreeBlocks;
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet1
{
private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};
}}
namespace Scaleform { namespace HeapPT {
class Bookkeeper
{
public:
    typedef List<HeapSegment> SegmentListType;
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    SegmentListType     SegmentList;
    AllocBitSet1        Allocator;
    UPInt               Footprint;
};
}}
namespace Scaleform { namespace HeapPT {
class AllocBitSet2
{
public:
    UPInt GetTotalFreeSpace() const
    {
        return Bin.GetTotalFreeSpace(MinAlignShift);
    }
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
    UPInt   GetUsedSpace() const;
private:
    void            releaseSegmentTiny(HeapSegment* seg);
    void            freeSegmentTiny(HeapSegment* seg);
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
};
}}
namespace Scaleform { namespace HeapPT {
class SysAllocGranulator : public SysAllocPaged
{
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
    LockSafe*           GetLock()     { return &RootLock; }
private:
    SysAllocWrapper     AllocWrapper;
    Starter             AllocStarter;
    Bookkeeper          AllocBookkeeper;
    mutable LockSafe    RootLock;
};
extern HeapRoot* DAT_146591a08;
}}
namespace Scaleform { namespace HeapPT {
void AllocEngine::freeSegmentTiny(HeapSegment* seg)
{
    LockSafe::Locker rl(DAT_146591a08->GetLock());
    if (pCachedTSeg && pCachedTSeg != seg && pCachedTSeg->UseCount == 0)
    {
        releaseSegmentTiny(pCachedTSeg);
    }
    pCachedTSeg = 0;
    if (GetUsedSpace())
    {
        pCachedTSeg = seg;
    }
    else
    {
        if (Footprint >= Reserve + seg->DataSize)
        {
            releaseSegmentTiny(seg);
        }
    }
}
UPInt AllocEngine::GetUsedSpace() const
{
    return Footprint - Allocator.GetTotalFreeSpace() - TinyFreeSpace;
}
}}
}   // namespace f4m_1422f6410

// @f4 0x1422f65b0
namespace f4m_1422f65b0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocEngine.cpp, AllocEngine::reallocSysDirect
// src: PC_PDB_2019 0x1422f65b0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class MemoryHeapPT;

class SysAllocPaged
{
public:
    virtual ~SysAllocPaged() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual bool ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignment) = 0;
};

class MemoryHeap
{
public:
    class LimitHandler
    {
    public:
        virtual ~LimitHandler() {}
        virtual bool OnExceedLimit(MemoryHeap* heap, UPInt overLimit) = 0;
        int AllocCount;
    };
};

namespace Heap {
struct HeapSegment
{
    void*    pNext;
    void*    pPrev;
    UPInt    SelfSize;
    unsigned SegType;
    unsigned Alignment;
    UPInt    UseCount;
    MemoryHeapPT* pHeap;
    UPInt    DataSize;
    UByte*   pData;
};
}

namespace HeapPT {

class PageTable
{
public:
    bool RemapRange(void* ptr, UPInt newSize, UPInt oldSize);
};

class Root
{
public:
    void* GetLock() { return &Lock; }
private:
    char pad[0x888];
    char Lock[40];
};

}
}

extern Scaleform::HeapPT::PageTable* DAT_1465819f0;
extern Scaleform::HeapPT::Root* DAT_146591a08;

namespace Scaleform { namespace HeapPT {

class LockSafeLocker
{
public:
    LockSafeLocker(void* l) : pLock(l) { EnterCriticalSection(pLock); }
    ~LockSafeLocker() { LeaveCriticalSection(pLock); }
private:
    void* pLock;
};

class AllocEngine
{
private:
    void* reallocSysDirect(Heap::HeapSegment* seg, void* oldPtr, UPInt newSize);
    void* reallocGeneral(Heap::HeapSegment* seg, void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignShift);
private:
    MemoryHeapPT* pHeap;
    SysAllocPaged* pSysAlloc;
    char pad0[1755];
    bool HasRealloc;
    char pad2[4];
    UPInt SysGranularity;
    UPInt Granularity;
    UPInt Reserve;
    UPInt Threshold;
    UPInt SysDirectThreshold;
    UPInt Footprint;
    UPInt TinyFreeSpace;
    UPInt SysDirectSpace;
    void* pCachedBSeg;
    void* pCachedTSeg;
    UPInt Limit;
    void* pLimHandler;
};

// src: PC_PDB_2019 0x1422f65b0
void* AllocEngine::reallocSysDirect(Heap::HeapSegment* seg, void* oldPtr, UPInt newSize)
{
    if (seg->UseCount & 0x80000000)
    {
        return reallocGeneral(seg, oldPtr, seg->DataSize, newSize, seg->Alignment);
    }

    UPInt alignSize = UPInt(1) << seg->Alignment;

    newSize = (newSize + (alignSize-1)) & ~(alignSize-1);
    newSize = (newSize + SysGranularity-1) / SysGranularity * SysGranularity;
    UPInt oldSize = seg->DataSize;
    if (newSize == oldSize)
    {
        return seg->pData;
    }

    if (newSize < seg->DataSize && 2*newSize < Threshold)
    {
        return reallocGeneral(seg, oldPtr, seg->DataSize, newSize, seg->Alignment);
    }

    if (newSize > oldSize)
    {
        if (Limit && Footprint + newSize - oldSize > Limit && pLimHandler)
        {
            ++((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;
            bool limHandlerOK =
                ((MemoryHeap::LimitHandler*)pLimHandler)->
                    OnExceedLimit((MemoryHeap*)pHeap, Footprint + newSize - oldSize - Limit);
            --((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;

            if (!limHandlerOK || Footprint + newSize - oldSize > Limit)
                return reallocGeneral(seg, oldPtr, oldSize, newSize, seg->Alignment);
        }
    }

    {
        LockSafeLocker rl(DAT_146591a08->GetLock());
        if (HasRealloc &&
            pSysAlloc->ReallocInPlace(seg->pData, oldSize, newSize, alignSize))
        {
            if (newSize > oldSize)
            {
                if (!DAT_1465819f0->RemapRange(seg->pData, newSize, oldSize))
                {
                    pSysAlloc->ReallocInPlace(seg->pData, newSize, oldSize, alignSize);
                    return 0;
                }
            }
            else
            {
                DAT_1465819f0->RemapRange(seg->pData, newSize, oldSize);
            }

            Footprint      -= oldSize;
            Footprint      += newSize;
            SysDirectSpace -= oldSize;
            SysDirectSpace += newSize;

            seg->DataSize = newSize;
            return seg->pData;
        }
    }

    return reallocGeneral(seg, oldPtr, oldSize, newSize, seg->Alignment);
}

}}
}   // namespace f4m_1422f65b0
