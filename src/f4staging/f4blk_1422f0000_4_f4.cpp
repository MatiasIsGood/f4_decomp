// src/f4staging/f4blk_1422f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1422f4110
namespace f4m_1422f4110 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

namespace Scaleform {
struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct SysAlloc_1422f4110 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align); // +0x28
};

struct AllocEngine_1422f4110 {
    char pad00[0x140];
    SysAlloc_1422f4110* pSysAlloc; // +0x140
    unsigned __int64 pad148;
    unsigned __int64 Granularity;  // +0x150
    unsigned __int64 Alignment;    // +0x158
    unsigned __int64 Footprint;    // +0x160
    char pad168[0x720];
    char CritSec[0x28];            // +0x888

    void FreeSysDirect_1422f4110(void* ptr, unsigned __int64 size);
};

void AllocEngine_1422f4110::FreeSysDirect_1422f4110(void* ptr, unsigned __int64 size) {
    LockLocker lock(CritSec);
    unsigned __int64 aligned = ((size + Granularity - 1) / Granularity) * Granularity;
    Footprint -= aligned;
    pSysAlloc->Free(ptr, aligned, Alignment);
}
}
}   // namespace f4m_1422f4110

// @f4 0x1422f4310
namespace f4m_1422f4310 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f4310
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
    };
    virtual void    GetInfo(Info* i) const = 0;
    virtual void*   Alloc(UPInt size, UPInt align) = 0;
    virtual bool    Free(void* ptr, UPInt size, UPInt align) = 0;
    virtual bool    ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
    virtual void*   AllocSysDirect(UPInt, UPInt, UPInt*, UPInt*) ;
    virtual bool    FreeSysDirect(void*, UPInt, UPInt)           ;
    virtual UPInt   GetBase() const ;
    virtual UPInt   GetSize() const ;
    virtual UPInt   GetFootprint() const ;
    virtual UPInt   GetUsedSpace() const ;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct RootStats
    {
        UPInt SysMemFootprint;
        UPInt SysMemUsedSpace;
        UPInt PageMapFootprint;
        UPInt PageMapUsedSpace;
        UPInt BookkeepingFootprint;
        UPInt BookkeepingUsedSpace;
        UPInt DebugInfoFootprint;
        UPInt DebugInfoUsedSpace;
    };
};
}
namespace Scaleform {
namespace Heap {
typedef UInt32 UPIntHalf;
struct HeapSegment : ListNode<HeapSegment>
{
};
}}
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
public:
    UPInt GetFreeBytes() const { return FreeBlocks << MinShift; }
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
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return Footprint - Allocator.GetFreeBytes(); }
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
public:
    UPInt   GetFootprint() const { return Allocator.GetFootprint(); }
    UPInt   GetUsedSpace() const { return Allocator.GetUsedSpace(); }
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
class Bookkeeper
{
public:
    typedef List<HeapSegment> SegmentListType;
    UPInt  GetFootprint() const { return Footprint; }
    UPInt  GetUsedSpace() const { return Footprint - Allocator.GetTotalFreeSpace(); }
private:
    SysAllocPaged*      pSysAlloc;
    UPInt               Granularity;
    SegmentListType     SegmentList;
    AllocBitSet1        Allocator;
    UPInt               Footprint;
};
}}
namespace Scaleform { namespace HeapPT {
class SysAllocGranulator : public SysAllocPaged
{
public:
    virtual void    GetInfo(Info* i) const;
    virtual void*   Alloc(UPInt size, UPInt alignment);
    virtual bool    Free(void* ptr, UPInt size, UPInt alignment);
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
    virtual void*   Alloc(UPInt size, UPInt align);
    virtual bool    Free(void* ptr, UPInt size, UPInt align);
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
    void                GetStats(MemoryHeap::RootStats* stats) const;
private:
    SysAllocWrapper     AllocWrapper;
    Starter             AllocStarter;
    Bookkeeper          AllocBookkeeper;
    mutable LockSafe    RootLock;
};
}}
namespace Scaleform { namespace HeapPT {
void HeapRoot::GetStats(MemoryHeap::RootStats* stats) const
{
    LockSafe::Locker lock(&RootLock);
    stats->SysMemFootprint      = AllocWrapper.GetFootprint();
    stats->SysMemUsedSpace      = AllocWrapper.GetUsedSpace();
    stats->PageMapFootprint     = AllocStarter.GetFootprint();
    stats->PageMapUsedSpace     = AllocStarter.GetUsedSpace();
    stats->BookkeepingFootprint = AllocBookkeeper.GetFootprint();
    stats->BookkeepingUsedSpace = AllocBookkeeper.GetUsedSpace();
    stats->DebugInfoFootprint   = 0;
    stats->DebugInfoUsedSpace   = 0;
}
}}
}   // namespace f4m_1422f4310

// @f4 0x1422f4650
namespace f4m_1422f4650 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace Heap {
class SegVisitor {
public:
    virtual ~SegVisitor() {}
};
} // namespace Heap

namespace HeapPT {

// SysAllocWrapper: the first member of HeapRoot. Its virtual dispatch table holds
// VisitSegments at slot 14 (byte offset 0x70).
class SysAllocWrapper {
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void VisitSegments(Heap::SegVisitor* visitor, unsigned __int64 a, unsigned __int64 b) const {}
};

class Starter {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
};

void FUN_14241d580(const Starter* self, Heap::SegVisitor* visitor);

class Bookkeeper {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
};

class ScopedLock {
public:
    explicit ScopedLock(void* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~ScopedLock() { LeaveCriticalSection(pLock); }
    void* pLock;
};

class HeapRoot {
public:
    void VisitSegments(Heap::SegVisitor* visitor) const;
private:
    SysAllocWrapper AllocWrapper;                 // +0x000
    char pad0[360 - sizeof(SysAllocWrapper)];
    Starter AllocStarter;                         // +0x168
    char pad1[560 - 360 - sizeof(Starter)];
    Bookkeeper AllocBookkeeper;                   // +0x230
    char pad2[2184 - 560 - sizeof(Bookkeeper)];
    char RootLock[40];                            // +0x888
    char pad3[2240 - 2184 - 40];
};

// src: PC_PDB_2019 0x1422f4650
void HeapRoot::VisitSegments(Heap::SegVisitor* visitor) const
{
    ScopedLock guard(const_cast<char*>(RootLock));
    AllocWrapper.VisitSegments(visitor, 1, 0x81);
    FUN_14241d580(&AllocStarter, visitor);
    AllocBookkeeper.VisitSegments(visitor);
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f4650
