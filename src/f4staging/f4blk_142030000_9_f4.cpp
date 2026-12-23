// src/f4staging/f4blk_142030000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1420392e0
namespace f4m_1420392e0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420392e0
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
struct AllocInfo
{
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
    struct PageMH;
    struct NodeMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
private:
    void* allocMem(UPInt size, UPInt align, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    UPInt   UsableSize;
};
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, UPInt alignSize, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(UPInt size, UPInt align, const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, align, &pageInfo, globalLocked);
    (info);
    return ptr;
}
void* MemoryHeapMH::Alloc(UPInt size, UPInt align, const AllocInfo* info)
{
    if (UseLocks)
    {
        Lock::Locker locker(&HeapLock);
        return allocMem(size, align, info, false);
    };
    return allocMem(size, align, info, false);
}
}
}   // namespace f4m_1420392e0

// @f4 0x142039380
namespace f4m_142039380 {
struct CRITICAL_SECTION {
    void* debugInfo;
    long lockCount, recursionCount;
    void* owningThread;
    void* semaphore;
    unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

struct Scratch_142039380 {
    char data[0x20];
};

struct Table_142039380;
void* FUN_14211ee60(Table_142039380* table, void* key, Scratch_142039380* tmp, uint64_t zero);

class Owner_142039380 {
public:
    void* FUN_142039380(void* key);

    char pad00[0x98];
    CRITICAL_SECTION lock;          // 0x98
    bool useLock;                   // 0xc0
    char padc1[7];
    Table_142039380* table;         // 0xc8
};

struct Guard_142039380 {
    explicit Guard_142039380(CRITICAL_SECTION* s) throw() : section(s) { EnterCriticalSection(section); }
    ~Guard_142039380() throw() { LeaveCriticalSection(section); }
    CRITICAL_SECTION* section;
};

void* Owner_142039380::FUN_142039380(void* key)
{
    Scratch_142039380 tmp;
    if (useLock) {
        Guard_142039380 guard(&lock);
        return FUN_14211ee60(table, key, &tmp, 0);
    }
    return FUN_14211ee60(table, key, &tmp, 0);
}
}   // namespace f4m_142039380

// @f4 0x142039410
namespace f4m_142039410 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039410
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
template<class T, class Accessor> class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    T*  Root;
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
struct AllocInfo
{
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
    struct PageInfoMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0);
private:
    void* allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr, UPInt size, UPInt align, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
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
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, UPInt alignSize, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(HeapMH::PageInfoMH* parentInfo,
                                    const void *thisPtr, UPInt size, UPInt align,
                                    const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, align, &pageInfo, globalLocked);
    (parentInfo);(thisPtr);(info);
    return ptr;
}
void* MemoryHeapMH::AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = HeapMH::DAT_14657c2a0->ResolveAddress(UPInt(thisPtr));
    void* ptr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            return heap->allocMem(0, thisPtr, size, align, info, false);
        }
        else
        {;
            return heap->allocMem(0, thisPtr, size, align, info, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(HeapMH::DAT_14657c2a0->GetLock());
            node = HeapMH::DAT_14657c2a0->FindNodeInGlobalTree((UByte*)thisPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(HeapMH::DAT_14657c2a0->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, align, info, true);
        }
        else
        {
            LockSafe::Locker locker2(HeapMH::DAT_14657c2a0->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, align, info, true);
        }
    }
    return ptr;
}
}
}   // namespace f4m_142039410

// @f4 0x1420395a0
namespace f4m_1420395a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420395a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
template<class T, class Accessor> class RadixTree
{
public:
    const T* FindGrEq(UPInt key) const;
    T*  Root;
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
struct AllocInfo
{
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
    struct PageInfoMH;
}
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0);
private:
    void* allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr, UPInt size, const AllocInfo* info, bool globalLocked);
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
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
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   Alloc(UPInt size, PageInfoMH* info, bool globalLocked);
private:
};
}}
namespace Scaleform {
inline void* MemoryHeapMH::allocMem(HeapMH::PageInfoMH* parentInfo, const void *thisPtr,
                                    UPInt size, const AllocInfo* info, bool globalLocked)
{
    HeapMH::PageInfoMH pageInfo;
    void* ptr = pEngine->Alloc(size, &pageInfo, globalLocked);
    (parentInfo);(thisPtr);(info);
    return ptr;
}
void* MemoryHeapMH::AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info)
{
    MemoryHeapMH* heap;
    HeapMH::PageMH* page = HeapMH::DAT_14657c2a0->ResolveAddress(UPInt(thisPtr));
    void* ptr = 0;
    if (page)
    {
        heap = page->pHeap;
        if (heap->UseLocks)
        {
            Lock::Locker locker(&heap->HeapLock);
            return heap->allocMem(0, thisPtr, size, info, false);
        }
        else
        {;
            return heap->allocMem(0, thisPtr, size, info, false);
        }
    }
    else
    {
        HeapMH::NodeMH* node = 0;
        {
            LockSafe::Locker locker(HeapMH::DAT_14657c2a0->GetLock());
            node = HeapMH::DAT_14657c2a0->FindNodeInGlobalTree((UByte*)thisPtr);
            heap = node->GetHeap();
        }
        if (heap->UseLocks)
        {
            Lock::Locker locker1(&heap->HeapLock);
            LockSafe::Locker locker2(HeapMH::DAT_14657c2a0->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, info, true);
        }
        else
        {
            LockSafe::Locker locker2(HeapMH::DAT_14657c2a0->GetLock());
            ptr = heap->allocMem(0, thisPtr, size, info, true);
        }
    }
    return ptr;
}
}
}   // namespace f4m_1420395a0

// @f4 0x142039720
namespace f4m_142039720 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039720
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
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAlloc : public SysAllocBase
{
public:
    virtual void* Alloc(UPInt size, UPInt align) = 0;
protected:
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
protected:
public:
protected:
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual void*   AllocSysDirect(UPInt size);
private:
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    SysAlloc* GetSysAlloc() { return pSysAlloc; }
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform {
void* MemoryHeapMH::AllocSysDirect(UPInt size)
{
    LockSafe::Locker locker(HeapMH::DAT_14657c2a0->GetLock());
    return HeapMH::DAT_14657c2a0->GetSysAlloc()->Alloc(size, sizeof(void*));
}
}
}   // namespace f4m_142039720

// @f4 0x1420397d0
namespace f4m_1420397d0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1420397d0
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
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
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
    virtual void  FreeSysDirect(void* ptr, UPInt size) = 0;
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc);
private:
};
}
namespace Scaleform { namespace HeapMH {
class RootMH
{
public:
    MemoryHeapMH*  CreateHeap(const char*  name,
                              MemoryHeapMH* parent,
                              const MemoryHeap::HeapDesc& desc);
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform {
MemoryHeap* MemoryHeapMH::CreateHeap(const char* name,
                                     const HeapDesc& desc)
{
    MemoryHeap* heap = 0;
    {
        LockSafe::Locker lock(HeapMH::DAT_14657c2a0->GetLock());
        heap = HeapMH::DAT_14657c2a0->CreateHeap(name, this, desc);
        if (heap)
        {
            RefCount++;
        }
    }
    if (heap)
    {
        Lock::Locker lock(&HeapLock);
        ChildHeaps.PushBack(heap);
    }
    return heap;
}
}
}   // namespace f4m_1420397d0

// @f4 0x142039c60
namespace f4m_142039c60 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039c60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
    const T* FindGrEq(UPInt key) const;
    T*  Root;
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
    struct RootStats
    {
    };
protected:
public:
protected:
    virtual void  getUserDebugStats(RootStats* stats) const = 0;
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
private:
public:
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr);
private:
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    MemoryHeapMH   *pHeap;
};
struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    MemoryHeapMH* GetHeap() const
    {
        return (MemoryHeapMH*)(pHeap & ~UPInt(3));
    }
};
struct TreeNodeAccessor
{
};
class RootMH
{
    typedef RadixTree<NodeMH, TreeNodeAccessor> HeapTreeType;
public:
    LockSafe*      GetLock() { return &RootLock; }
    PageMH* ResolveAddress(UPInt addr) const;
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
    List<PageMH>       FreePages;
    unsigned           TableCount;
    HeapTreeType       HeapTree;
public:
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform {
MemoryHeap* MemoryHeapMH::GetAllocHeap(const void *thisPtr)
{
    HeapMH::PageMH* page = HeapMH::DAT_14657c2a0->ResolveAddress(UPInt(thisPtr));
    if (page) return page->pHeap;
    LockSafe::Locker locker(HeapMH::DAT_14657c2a0->GetLock());
    HeapMH::NodeMH* node = HeapMH::DAT_14657c2a0->FindNodeInGlobalTree((UByte*)thisPtr);
    return node->GetHeap();
}
}
}   // namespace f4m_142039c60

// @f4 0x142039e20
namespace f4m_142039e20 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142039e20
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
class SysAllocBase
{
protected:
};
class SysAllocPaged : public SysAllocBase
{
public:
protected:
};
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
class Stat
{
public:
};
class CounterStat : public Stat
{
public:
    CounterStat(UPInt) { }
};
class StatBag
{
public:
    inline bool AddStat(unsigned, const Stat&)      { return false;                     }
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
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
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
enum StatHeap
{
    StatHeap_Summary = StatHeap_Start,
        StatHeap_TotalFootprint,
        StatHeap_LocalFootprint,
        StatHeap_ChildFootprint,
        StatHeap_ChildHeaps,
        StatHeap_LocalUsedSpace,
        StatHeap_SysDirectSpace,
        StatHeap_Bookkeeping,
        StatHeap_DebugInfo,
        StatHeap_Segments,
        StatHeap_Granularity,
        StatHeap_DynamicGranularity,
        StatHeap_Reserve
};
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
protected:
    typedef List<MemoryHeap> ChildListType;
    UPInt               SelfSize;
    unsigned   RefCount;
    UPInt               OwnerThreadId;
    void*               pAutoRelease;
    HeapInfo            Info;
    ChildListType       ChildHeaps;
    mutable Lock        HeapLock;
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
    virtual bool    GetStats(StatBag* bag);
private:
    HeapMH::AllocEngineMH*  pEngine;
};
}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    UPInt   GetFootprint() const { return Footprint; }
    UPInt   GetUsedSpace() const { return UsedSpace; }
private:
    UPInt           Footprint;
    UPInt           UsedSpace;
};
}}
namespace Scaleform {
bool MemoryHeapMH::GetStats(StatBag* bag)
{
    Lock::Locker locker(&HeapLock);
    UPInt footprint = pEngine->GetFootprint();
    bag->AddStat(StatHeap_LocalFootprint,   CounterStat(footprint));
    bag->AddStat(StatHeap_LocalUsedSpace,   CounterStat(pEngine->GetUsedSpace()));
    bag->AddStat(StatHeap_Granularity,      CounterStat(0));
    bag->AddStat(StatHeap_Reserve,          CounterStat(0));
    bag->AddStat(StatHeap_Bookkeeping,         CounterStat(0));
    bag->AddStat(StatHeap_Segments,            CounterStat(0));
    bag->AddStat(StatHeap_DynamicGranularity,  CounterStat(0));
    bag->AddStat(StatHeap_SysDirectSpace,      CounterStat(0));
    UPInt childHeapCount = 0;
    UPInt childFootprint = 0;
    MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        if (!(heap->Info.Desc.Flags & MemoryHeap::Heap_UserDebug))
        {
            childHeapCount++;
            childFootprint += heap->GetTotalFootprint();
        }
        heap = heap->pNext;
    }
    if (childHeapCount)
    {
        bag->AddStat(StatHeap_ChildHeaps,    CounterStat(childHeapCount));
        bag->AddStat(StatHeap_ChildFootprint,CounterStat(childFootprint));
    }
    bag->AddStat(StatHeap_TotalFootprint,   CounterStat(childFootprint + footprint));
    return true;
}
}
}   // namespace f4m_142039e20

// @f4 0x142039eb0
namespace f4m_142039eb0 {
// src: PC_PDB_2019 0x142039eb0
// Scaleform::MemoryHeapMH::GetTotalFootprint
// ?GetTotalFootprint@MemoryHeapMH@Scaleform@@UEBA_KXZ
namespace Scaleform {
struct AllocEngineMH { char m_pad[0x230]; unsigned __int64 m_debugFootprint; };
template<class T> struct ListNode { T* pPrev; T* pNext; };
class MemoryHeap : public ListNode<MemoryHeap> {
public:
    virtual ~MemoryHeap() {}
    virtual void vf02()=0; virtual void vf03()=0; virtual void vf04()=0;
    virtual void vf05()=0; virtual void vf06()=0; virtual void vf07()=0;
    virtual void vf08()=0; virtual void vf09()=0; virtual void vf10()=0;
    virtual void vf11()=0; virtual void vf12()=0; virtual void vf13()=0;
    virtual void vf14()=0; virtual void vf15()=0; virtual void vf16()=0;
    virtual void vf17()=0; virtual void vf18()=0; virtual void vf19()=0;
    virtual void vf20()=0; virtual void vf21()=0;
    virtual unsigned __int64 GetFootprint() const =0;
    virtual unsigned __int64 GetTotalFootprint() const =0;
    char m_pad0[0x20];
    unsigned int m_flags;
    char m_pad1[0x48];
    ListNode<MemoryHeap> m_root;
    mutable CRITICAL_SECTION m_lock;
    char m_pad2[8];
};
class MemoryHeapMH : public MemoryHeap {
public:
    AllocEngineMH* m_pEngine;
    virtual unsigned __int64 GetTotalFootprint() const;
};

struct LockGuard {
    CRITICAL_SECTION* p;
    LockGuard(CRITICAL_SECTION* q) : p(q) { EnterCriticalSection(p); }
    ~LockGuard() { LeaveCriticalSection(p); }
};
unsigned __int64 MemoryHeapMH::GetTotalFootprint() const {
    LockGuard guard(&m_lock);
    unsigned __int64 total = 0;
    if (!(m_flags & 0x1000)) total = m_pEngine->m_debugFootprint;
    MemoryHeap* child = m_root.pNext;
    ListNode<MemoryHeap>* rp = (ListNode<MemoryHeap>*)&m_root;
    while (child != (MemoryHeap*)rp) { total += child->GetFootprint(); child = child->pNext; }
    return total;
}
} // namespace Scaleform
}   // namespace f4m_142039eb0

// @f4 0x142039f50
namespace f4m_142039f50 {
struct CRITICAL_SECTION {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owningThread;
  void *semaphore;
  unsigned __int64 spinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);

struct Guard_142039f50 {
  CRITICAL_SECTION *section;
  explicit Guard_142039f50(CRITICAL_SECTION &s) throw() : section(&s) {
    EnterCriticalSection(section);
  }
  ~Guard_142039f50() throw() { LeaveCriticalSection(section); }
};

struct Owner_142039f50 {
  char pad[0x238];
  unsigned __int64 baseSize;
};

struct Child_142039f50 {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual unsigned __int64 GetSize();
};

struct Node_142039f50 : Child_142039f50 {
  void *link;
  Node_142039f50 *next;
};

struct Link_142039f50 {
  void *pad;
  Node_142039f50 *first;
};

struct Container_142039f50 {
  char pad00[0x38];
  unsigned flags;
  char pad3c[0x88 - 0x3c];
  Link_142039f50 list;
  CRITICAL_SECTION lock;
  char pad_c8[0xc8 - 0x98 - sizeof(CRITICAL_SECTION)];
  Owner_142039f50 *owner;

  unsigned __int64 FUN_142039f50();
};

unsigned __int64 Container_142039f50::FUN_142039f50() {
  Guard_142039f50 guard(lock);
  unsigned __int64 total = 0;
  if (!(flags & 0x1000))
    total = owner->baseSize;
  Node_142039f50 *it = list.first;
  Link_142039f50 *l = &list;
  while (it != (l ? (Node_142039f50 *)((char *)l - 8) : 0)) {
    total += it->GetSize();
    it = it->next;
  }
  return total;
}
}   // namespace f4m_142039f50

// @f4 0x142039ff0
namespace f4m_142039ff0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class MemoryHeapMH;

namespace HeapMH {

struct PageInfoMH
{
    uint64_t Start;
    uint64_t Pad;
    uint64_t UsableSize;
    uint64_t Pad2;
};

struct PageMH
{
    char pad00[0x10];
    MemoryHeapMH* pHeap;            // 0x10
};

struct NodeMH
{
    char pad00[0x18];
    uint64_t ParentAndFlags;        // 0x18
};

class AllocEngineMH
{
public:
    void GetPageInfoWithSize(PageMH* page, const void* ptr, PageInfoMH* info) const;
    void GetPageInfoWithSize(NodeMH* node, const void* ptr, PageInfoMH* info) const;
};

struct TreeNodeAccessor;

}

template <class T, class A>
class RadixTree
{
public:
    const T* FindGrEq(uint64_t key) const;
};

namespace HeapMH {

class RootMH
{
public:
    PageMH* ResolveAddress(uint64_t addr) const;

    char pad00[8];
    char Lock[0x28];                                // 0x08 CRITICAL_SECTION
    char pad30[0x48 - 0x30];
    RadixTree<NodeMH, TreeNodeAccessor> NodeTree;   // 0x48
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    char pad08[0xc8 - 8];
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual uint64_t GetUsableSize(const void* ptr);
    HeapMH::AllocEngineMH* pEngine;     // 0xc8
};

}

extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;

struct LockerMH
{
    LockerMH(Scaleform::HeapMH::RootMH* r) throw() : pLock(r->Lock) { EnterCriticalSection(pLock); }
    ~LockerMH() throw() { LeaveCriticalSection(pLock); }
    char* pLock;
};

// src: PC_PDB_2019 0x142039ff0
uint64_t Scaleform::MemoryHeapMH::GetUsableSize(const void* ptr)
{
    using namespace Scaleform::HeapMH;
    PageInfoMH pageInfo;
    RootMH* root = DAT_14657c2a0;
    PageMH* page = root->ResolveAddress((uint64_t)ptr);
    if (page)
    {
        page->pHeap->pEngine->GetPageInfoWithSize(page, ptr, &pageInfo);
        return pageInfo.UsableSize;
    }
    LockerMH locker(DAT_14657c2a0);
    NodeMH* node = (NodeMH*)DAT_14657c2a0->NodeTree.FindGrEq((uint64_t)ptr);
    ((MemoryHeapMH*)(node->ParentAndFlags & ~(uint64_t)3))->pEngine->GetPageInfoWithSize(node, ptr, &pageInfo);
    return pageInfo.UsableSize;
}
}   // namespace f4m_142039ff0
