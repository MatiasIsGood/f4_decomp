// src/f4staging/f4blk_142030000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14203a160
namespace f4m_14203a160 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::Realloc
// src: PC_PDB_2019 0x14203a160
namespace Scaleform { namespace HeapMH { class RootMH; } }
extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;   // HeapMH::GlobalRootMH

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

class LockSafe {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        LockSafe* pLock;
        inline Locker(LockSafe* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

template<class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
};

class MemoryHeapMH;

namespace HeapMH {

struct PageInfoMH
{
    UPInt UsableSize;
    UPInt Pad[3];
};

struct PageMH
{
    char pad[0x10];
    MemoryHeapMH* pHeap;
    UByte* Start;
};

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    UPInt   Align;

    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};

struct TreeNodeAccessor { };

class AllocEngineMH
{
public:
    void* ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* pinfo, bool globalLocked);
};

class RootMH
{
public:
    LockSafe* GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }

private:
    char pad0[8];
    LockSafe RootLock;
    char pad1[0x48 - 8 - sizeof(LockSafe)];
    RadixTree<NodeMH, TreeNodeAccessor> HeapTree;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void* Realloc(void* oldPtr, UPInt newSize);
private:
    void* reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked);
    inline void* reallocMem(HeapMH::NodeMH* node, void* oldPtr, UPInt newSize, bool globalLocked)
    {
        HeapMH::PageInfoMH newPageInfo;
        void* newPtr = pEngine->ReallocInNode(node, oldPtr, newSize, &newPageInfo, globalLocked);
        return newPtr;
    }

    char                        pad0[0x98 - 8];
    Lock                        HeapLock;
    bool                        UseLocks;
    char                        pad2[7];
    HeapMH::AllocEngineMH*      pEngine;
};

void* MemoryHeapMH::Realloc(void* oldPtr, UPInt newSize)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = DAT_14657c2a0->ResolveAddress(UPInt(oldPtr));
    void* newPtr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            newPtr = heap->reallocMem(page, oldPtr, newSize, false);
        }
        else
        {
            newPtr = heap->reallocMem(page, oldPtr, newSize, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(DAT_14657c2a0->GetLock());
            node = DAT_14657c2a0->FindNodeInGlobalTree((UByte*)oldPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(DAT_14657c2a0->GetLock());
            newPtr = heap->reallocMem(node, oldPtr, newSize, true);
        }
        else
        {
            LockSafe::Locker locker2(DAT_14657c2a0->GetLock());
            newPtr = heap->reallocMem(node, oldPtr, newSize, true);
        }
    }
    return newPtr;
}

}
}   // namespace f4m_14203a160

// @f4 0x14203a3f0
namespace f4m_14203a3f0 {
namespace Scaleform
{
    class Lock
    {
    public:
        CRITICAL_SECTION cs;

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Lock* pLock;
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }
        };
    };

    class RootMH
    {
    public:
        void* pSysAlloc;
        Lock  RootLock;

        Lock* GetLock() { return &RootLock; }
    };

    class MemoryHeap
    {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
        virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
        virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
        virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
        virtual void v1c();
        virtual void Release();          // slot 0xe8
        virtual void v1e(); virtual void v1f();
        virtual bool DumpMemoryLeaks();  // slot 0x100

        static bool ReleaseRootHeapMH();
    };
}

extern Scaleform::RootMH* DAT_14657c2a0;
extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x14203a3f0
bool Scaleform::MemoryHeap::ReleaseRootHeapMH()
{
    if (!DAT_14657c2a0)
        return true;
    {
        bool cleanShutdown;
        Lock::Locker lock(&DAT_14657c2a0->RootLock);
        if (!DAT_146577eb0)
            cleanShutdown = true;
        else
        {
            cleanShutdown = !DAT_146577eb0->DumpMemoryLeaks();
            DAT_146577eb0->Release();
            DAT_146577eb0 = 0;
        }
        return cleanShutdown;
    }
}
}   // namespace f4m_14203a3f0

// @f4 0x14203a720
namespace f4m_14203a720 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a720
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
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
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc);
private:
    void freeLocked(void* ptr, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void    Free(void* ptr, bool globalLocked);
private:
};
}}
namespace Scaleform {
void MemoryHeapMH::freeLocked(void* ptr, bool globalLocked)
{
    Lock::Locker heapLocker(&HeapLock);
    if (globalLocked)
    {
        pEngine->Free(ptr, true);
    }
    else
    {
        LockSafe::Locker rootLocker(HeapMH::DAT_14657c2a0->GetLock());
        pEngine->Free(ptr, true);
    }
}
}
}   // namespace f4m_14203a720

// @f4 0x14203a7e0
namespace f4m_14203a7e0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a7e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
namespace Heap { class MemVisitor; class SegVisitor; }
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
class SysAllocPaged : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
class StatBag
{
public:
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
    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
    friend class MemoryHeapMH;
public:
    enum HeapFlags
    {
        Heap_ThreadUnsafe       = 0x0001,
        Heap_FastTinyBlocks     = 0x0002,
        Heap_FixedGranularity   = 0x0004,
        Heap_Root               = 0x0008,
        Heap_NoDebugInfo        = 0x0010,
        Heap_UserDebug          = 0x1000
    };
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
    struct LimitHandler
    {
    };
    struct HeapTracer
    {
    };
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
        UPInt UserDebugFootprint;
        UPInt UserDebugUsedSpace;
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
    virtual UPInt   GetUsableSize(const void* ptr) = 0;
    virtual void* AllocSysDirect(UPInt size) = 0;
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
    virtual bool GetStats(StatBag* bag) = 0;
    virtual UPInt   GetFootprint() const = 0;
    virtual UPInt   GetTotalFootprint() const = 0;
    virtual UPInt   GetUsedSpace() const = 0;
    virtual UPInt   GetTotalUsedSpace() const = 0;
    virtual void    GetRootStats(RootStats* stats) = 0;
    virtual void    VisitMem(Heap::MemVisitor* visitor, unsigned flags) = 0;
    virtual void    VisitRootSegments(Heap::SegVisitor* visitor) = 0;
    virtual void    VisitHeapSegments(Heap::SegVisitor* visitor) const = 0;
    virtual void    SetTracer(HeapTracer* tracer) = 0;
protected:
    virtual void  destroyItself() = 0;
    virtual void  ultimateCheck() = 0;
    virtual void  releaseCachedMem() = 0;
    virtual bool  dumpMemoryLeaks() = 0;
    virtual void  checkIntegrity() const = 0;
    virtual void  getUserDebugStats(RootStats* stats) const = 0;
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
private:
    virtual void  getUserDebugStats(RootStats* stats) const;
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
private:
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace HeapMH {
class AllocBitSet2MH
{
public:
private:
    ListBinMH Bin;
};
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
    typedef List<PageMH> PageListType;
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return UsedSpace; }
private:
    SysAlloc*       pSysAlloc;
    MemoryHeapMH*   pHeap;
    UPInt           MinAlignSize;
    AllocBitSet2MH  Allocator;
    PageListType    Pages;
    UPInt           Footprint;
    UPInt           UsedSpace;
};
}}
namespace Scaleform {
void MemoryHeapMH::getUserDebugStats(RootStats* stats) const
{
    Lock::Locker lock(&HeapLock);
    if (Info.Desc.Flags & MemoryHeap::Heap_UserDebug)
    {
        stats->UserDebugFootprint += pEngine->GetFootprint();
        stats->UserDebugUsedSpace += pEngine->GetUsedSpace();
    }
    const MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        heap->getUserDebugStats(stats);
        heap = heap->pNext;
    }
}
}
}   // namespace f4m_14203a7e0

// @f4 0x14203a900
namespace f4m_14203a900 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203a900
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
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
class SysAllocBase
{
protected:
};
class SysAlloc : public SysAllocBase
{
public:
protected:
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
public:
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
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
        unsigned        Flags;
        UPInt           MinAlign;
        UPInt           Granularity;
        UPInt           Reserve;
        UPInt           Threshold;
        UPInt           Limit;
        UPInt           HeapId;
        UPInt           Arena;
    };
    struct HeapInfo
    {
        HeapDesc        Desc;
        MemoryHeap*     pParent;
        char*           pName;
    };
protected:
public:
protected:
    virtual void  checkIntegrity() const = 0;
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
    bool                UseLocks;
};
}
namespace Scaleform {
namespace HeapMH
{
    class  AllocEngineMH;
    struct PageMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
private:
    void* reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct NodeMH
{
};
struct TreeNodeAccessor
{
};
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
class RootMH
{
public:
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   ReallocInPage(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
    void*   ReallocGeneral(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
private:
};
}}
namespace Scaleform {
void* MemoryHeapMH::reallocMem(HeapMH::PageMH* page, void* oldPtr, UPInt newSize, bool globalLocked)
{
    HeapMH::PageInfoMH newPageInfo;
    void* newPtr = pEngine->ReallocInPage(page, oldPtr, newSize, &newPageInfo, globalLocked);
    if (newPtr == 0)
    {
        if (globalLocked)
        {
            newPtr = pEngine->ReallocGeneral(page, oldPtr, newSize, &newPageInfo, true);
        }
        else
        {
            LockSafe::Locker locker(HeapMH::DAT_14657c2a0->GetLock());
            newPtr = pEngine->ReallocGeneral(page, oldPtr, newSize, &newPageInfo, true);
        }
    }
    return newPtr;
}
}
}   // namespace f4m_14203a900
