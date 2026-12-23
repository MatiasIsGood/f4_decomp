// src/f4staging/f4blk_1422f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1422f5810
namespace f4m_1422f5810 {
// src: PC_PDB_2019 0x1422f5810 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (UpperBit)
        unsigned char UpperBit(unsigned __int64 val);
    }

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, TmpUnlocker)
    class LockSafe
    {
    public:
        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        // lets the lock go for as long as it lives
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock)
            {
                pLock = lock;
                pLock->Unlock();
            }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        Lock mLock;
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (member, PushFront)
    template <class T, class B>
    class List
    {
    public:
        void PushFront(T* p)
        {
            p->pNext = Root.pNext;
            p->pPrev = reinterpret_cast<T*>(&Root);
            Root.pNext->pPrev = p;
            Root.pNext = p;
        }

        ListNode<B> Root;
    };

    // src: PDB 1.10.155 (LimitHandler with its member and slots)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapPT : public MemoryHeap
    {
    };

    // src: PDB 1.10.155 (slots)
    class SysAllocPaged
    {
    public:
        virtual ~SysAllocPaged();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align) = 0;
        virtual bool Free(void* ptr, unsigned __int64 size, unsigned __int64 align) = 0;
    };

    namespace Heap
    {
        // src: PDB 1.10.155 (base, members)
        struct HeapSegment : public ListNode<HeapSegment>
        {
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
        // src: PDB 1.10.155 (member, GetLock)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            uint8_t unknown000[0x888];
            LockSafe RootLock;
        };

        // src: PDB 1.10.155 (Alloc, Free)
        class Bookkeeper
        {
        public:
            void* Alloc(unsigned __int64 size);
            void Free(void* p, unsigned __int64 size);
        };

        // src: PDB 1.10.155 (MapRange, SetSegmentInRange)
        class PageTable
        {
        public:
            bool MapRange(void* p, unsigned __int64 size);
            void SetSegmentInRange(unsigned __int64 address, unsigned __int64 size, Heap::HeapSegment* seg);
        };

        extern HeapRoot* DAT_146591a08;    // HeapPT::GlobalRoot (src: PDB 1.10.155)
        extern PageTable* DAT_1465819f0;   // HeapPT::GlobalPageTable (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members, allocSegment)
        class AllocEngine
        {
        public:
            MemoryHeapPT* pHeap;
            SysAllocPaged* pSysAlloc;
            Bookkeeper* pBookkeeper;
            uint8_t unknown018[0x640];
            List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
            uint8_t unknown668[0xb0];
            unsigned __int64 Footprint;
            uint8_t unknown720[0x20];
            unsigned __int64 Limit;
            void* pLimHandler;

        private:
            Heap::HeapSegment* allocSegment(unsigned int segType, unsigned __int64 dataSize, unsigned __int64 alignSize,
                                            unsigned __int64 bookkeepingSize, bool* limHandlerOK);
        };

        Heap::HeapSegment* AllocEngine::allocSegment(unsigned int segType, unsigned __int64 dataSize, unsigned __int64 alignSize,
                                                     unsigned __int64 bookkeepingSize, bool* limHandlerOK)
        {
            // the caller holds the root lock; the limit handler runs without it
            if (Limit && Footprint + dataSize > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(DAT_146591a08->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(pHeap, Footprint + dataSize - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;

            // the segment header and its bookkeeping, rounded up to 32 bytes
            unsigned __int64 segmentSize = (sizeof(Heap::HeapSegment) + bookkeepingSize + 31) & ~static_cast<unsigned __int64>(31);

            Heap::HeapSegment* segment = static_cast<Heap::HeapSegment*>(pBookkeeper->Alloc(segmentSize));
            if (segment)
            {
                segment->SelfSize = segmentSize;
                segment->SegType = segType;
                segment->Alignment = Alg::UpperBit(static_cast<unsigned long>(alignSize));
                segment->UseCount = 0;
                segment->pHeap = pHeap;
                segment->DataSize = dataSize;
                segment->pData = 0;
                if (dataSize)
                {
                    // the data is aligned to at least a page; the segment keeps the alignment asked for
                    if (alignSize < 0x1000)
                    {
                        alignSize = 0x1000;
                    }

                    segment->pData = static_cast<unsigned char*>(pSysAlloc->Alloc(dataSize, alignSize));
                    if (segment->pData == 0)
                    {
                        pBookkeeper->Free(segment, segmentSize);
                        return 0;
                    }
                    if (!DAT_1465819f0->MapRange(segment->pData, segment->DataSize))
                    {
                        pSysAlloc->Free(segment->pData, dataSize, alignSize);
                        pBookkeeper->Free(segment, segmentSize);
                        return 0;
                    }
                    DAT_1465819f0->SetSegmentInRange(reinterpret_cast<unsigned __int64>(segment->pData), segment->DataSize, segment);
                }
                SegmentList.PushFront(segment);
                Footprint += segment->DataSize;
                *limHandlerOK = true;
                return segment;
            }
            return 0;
        }
    }
}
}   // namespace f4m_1422f5810

// @f4 0x1422f5bf0
namespace f4m_1422f5bf0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocEngine.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422f5bf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
extern const UByte UpperBitTable[256];
inline UByte UpperBit(UPInt val)
{
    if (val & 0xFFFFFFFF00000000)
    {
        if (val & 0xFFFF000000000000)
        {
            return (val & 0xFF00000000000000) ?
                UpperBitTable[(val >> 56)       ] + 56:
                UpperBitTable[(val >> 48) & 0xFF] + 48;
        }
        return (val & 0xFF0000000000) ?
            UpperBitTable[(val >> 40) & 0xFF] + 40:
            UpperBitTable[(val >> 32) & 0xFF] + 32;
    }
    else
    {
        if (val & 0xFFFF0000)
        {
            return (val & 0xFF000000) ?
                UpperBitTable[(val >> 24)       ] + 24:
                UpperBitTable[(val >> 16) & 0xFF] + 16;
        }
        return (val & 0xFF00) ?
            UpperBitTable[(val >> 8) & 0xFF] + 8:
            UpperBitTable[(val     ) & 0xFF];
    }
}
}}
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
public:
    typedef T ValueType;
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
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
    UPInt           SelfSize;
    UPIntHalf       SegType;
    UPIntHalf       Alignment;
    UPInt           UseCount;
    MemoryHeapPT*   pHeap;
    UPInt           DataSize;
    UByte*          pData;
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
    };
    virtual void    GetInfo(Info* i) const = 0;
    virtual void*   Alloc(UPInt size, UPInt align) = 0;
    virtual bool    Free(void* ptr, UPInt size, UPInt align) = 0;
    virtual bool    ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
    virtual void*   AllocSysDirect(UPInt, UPInt, UPInt*, UPInt*) ;
    virtual bool    FreeSysDirect(void*, UPInt, UPInt)           ;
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
typedef HeapHeader<HeapHeader1, Heap_Lv1_TableSize> HeapHeader2;
typedef HeapHeader<HeapHeader2, Heap_Lv2_TableSize> HeapHeader3;
typedef HeapHeader<HeapHeader3, Heap_Lv3_TableSize> HeapHeader4;
class PageTable
{
public:
    bool    MapRange(void* address, UPInt size);
    void    SetSegmentInRange(UPInt address, UPInt size, HeapSegment* seg);
};
extern PageTable* DAT_1465819f0;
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
    void*  Alloc(UPInt size);
    void   Free(void* ptr, UPInt size);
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
private:
    HeapSegment*    allocSegmentNoGranulator(UPInt dataSize, UPInt alignment, bool* limHandlerOK);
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
    UPInt               Limit;
    void*               pLimHandler;
};
}}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct LimitHandler
    {
    	virtual ~LimitHandler() ;
        virtual bool OnExceedLimit(MemoryHeap* heap, UPInt overLimit) = 0;
        int AllocCount;
    };
};
}
namespace Scaleform {
class MemoryHeapPT : public MemoryHeap
{
};
}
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
HeapSegment* AllocEngine::allocSegmentNoGranulator(UPInt dataSize,
                                                   UPInt alignSize,
                                                   bool* limHandlerOK)
{
    if (Limit && Footprint + dataSize > Limit && pLimHandler)
    {
        ++((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;
        *limHandlerOK =
            ((MemoryHeap::LimitHandler*)pLimHandler)->
                OnExceedLimit(pHeap, Footprint + dataSize - Limit);
        --((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;
    }
    *limHandlerOK = false;
    LockSafe::Locker rl(DAT_146591a08->GetLock());
    UByte* segMem = (UByte*)pBookkeeper->Alloc(sizeof(HeapSegment));
    HeapSegment* seg = (HeapSegment*)segMem;
    if (seg)
    {
        seg->SelfSize   = sizeof(HeapSegment);
        seg->SegType    = UPIntHalf(Heap_SegmentSystem);
        seg->Alignment  = 0;
        seg->UseCount   = 0;
        seg->pHeap      = pHeap;
        seg->DataSize   = 0;
        seg->pData      = 0;
        if (dataSize)
        {
            UPInt actualSize, actualAlign;
            seg->pData = (UByte*)pSysAlloc->AllocSysDirect(dataSize, alignSize, &actualSize, &actualAlign);
            if (seg->pData == 0)
            {
                pBookkeeper->Free(seg, seg->SelfSize);
                return 0;
            }
            UPInt pageAlign = (alignSize > Heap_PageSize) ? alignSize : Heap_PageSize;
            UPInt headBytes = ((UPInt(seg->pData) + pageAlign-1) & ~(pageAlign-1)) - UPInt(seg->pData);
            seg->Alignment  = Alg::UpperBit(UInt32(actualAlign));
            seg->UseCount   = 0x80000000 | headBytes;
            seg->DataSize   = actualSize - headBytes;
            seg->pData     += headBytes;
            if (!DAT_1465819f0->MapRange(seg->pData, seg->DataSize))
            {
                pSysAlloc->FreeSysDirect(seg->pData    - headBytes,
                                         seg->DataSize + headBytes,
                                         UPInt(1) << seg->Alignment);
                pSysAlloc->FreeSysDirect(seg->pData, dataSize, alignSize);
                pBookkeeper->Free(seg, seg->SelfSize);
                return 0;
            }
            DAT_1465819f0->SetSegmentInRange(UPInt(seg->pData), seg->DataSize, seg);
        }
        SegmentList.PushFront(seg);
        Footprint += seg->DataSize + (seg->UseCount & 0x7FFFFFFF);
        *limHandlerOK = true;
        return seg;
    }
    return 0;
}
}}
}   // namespace f4m_1422f5bf0
