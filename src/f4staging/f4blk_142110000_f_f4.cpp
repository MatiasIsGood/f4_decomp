// src/f4staging/f4blk_142110000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14211f2b0
namespace f4m_14211f2b0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
namespace Scaleform {
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    struct Locker { Lock* pLock; Locker(Lock* p) : pLock(p) { pLock->DoLock(); } ~Locker() { pLock->Unlock(); } };
    uint64_t cs[5];
};
namespace HeapMH {
struct PageMH;
struct NodeMH;
struct TreeNodeAccessor;
}
template <class T, class A>
class RadixTree { public: const T* FindGrEq(size_t key) const; };
namespace HeapMH {
class RootMH {
public:
    PageMH* ResolveAddress(size_t addr) const;
    uint64_t unk00;
    Lock RootLock;                                  // 08
    uint64_t unk30, unk38, unk40;
    RadixTree<NodeMH, TreeNodeAccessor> HeapTree;   // 48
};
class AllocBitSet2MH { public: size_t GetUsableSize(const PageMH* page, const void* ptr) const; };
class AllocEngineMH {
public:
    size_t GetUsableSize(void* ptr);
    uint64_t pSysAlloc, pHeap, unk10;
    AllocBitSet2MH Allocator;   // 18
};
}}
extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;   // GlobalRootMH

// src: PC_PDB_2019 0x14211f2b0
size_t Scaleform::HeapMH::AllocEngineMH::GetUsableSize(void* ptr) {
    PageMH* page = DAT_14657c2a0->ResolveAddress(reinterpret_cast<size_t>(ptr));
    if (page)
        return Allocator.GetUsableSize(page, ptr);
    Lock::Locker lock(&DAT_14657c2a0->RootLock);
    const NodeMH* node = DAT_14657c2a0->HeapTree.FindGrEq(reinterpret_cast<size_t>(ptr));
    return reinterpret_cast<const char*>(node) - static_cast<const char*>(ptr);
}
}   // namespace f4m_14211f2b0

// @f4 0x14211f3c0
namespace f4m_14211f3c0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocEngine.cpp, AllocEngineMH::Realloc
// src: PC_PDB_2019 0x14211f3c0

extern "C" void* memcpy(void*, const void*, size_t);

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

class LockSafe
{
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        LockSafe* pLock;
        Locker(LockSafe* plock) { pLock = plock; pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T, class Accessor>
class RadixTree
{
    enum { KeyBits  = 8*sizeof(UPInt) };
public:
    static const T* GetLeftmost(const T* node)
    {
        return Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0);
    }
    const T* FindGrEq(UPInt key) const;
    T* Root;
};

namespace HeapMH {

struct NodeMH
{
    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    UPInt   Align;
};
struct TreeNodeAccessor
{
    static       UPInt    GetKey     (const NodeMH* n)          { return  UPInt(n); }
    static       NodeMH*  GetChild   (      NodeMH* n, UPInt i) { return  n->Child[i]; }
    static const NodeMH*  GetChild   (const NodeMH* n, UPInt i) { return  n->Child[i]; }
};
class PageMH;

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
    char pad0[8];
    LockSafe RootLock;
    char pad1[0x48 - 0x30];
    HeapTreeType HeapTree;

    LockSafe* GetLock() { return &RootLock; }
    PageMH* FUN_14211e9c0(UPInt addr) const; // ResolveAddress
    NodeMH* FindNodeInGlobalTree(UByte* ptr)
    {
        return (NodeMH*)HeapTree.FindGrEq(UPInt(ptr));
    }
};

}}
extern Scaleform::HeapMH::RootMH* DAT_14657c2a0; // HeapMH::GlobalRootMH
namespace Scaleform { namespace HeapMH {


}
template<>
const HeapMH::NodeMH* RadixTree<HeapMH::NodeMH, HeapMH::TreeNodeAccessor>::FindGrEq(UPInt key) const
{
    typedef HeapMH::NodeMH T;
    typedef HeapMH::TreeNodeAccessor Accessor;
    const T* best = 0;

    UPInt rkey = ~UPInt(0);
    UPInt nkey;
    UPInt diff;

    const T* node = Root;
    if (node != 0)
    {
        const T* rst = 0;
        UPInt bits = key;
        for (;;)
        {
            const T* rt;

            nkey = Accessor::GetKey(node);
            diff = nkey - key;
            if (nkey >= key && diff < rkey)
            {
                best = node;
                if ((rkey = diff) == 0)
                {
                    return best;
                }
            }
            rt   = Accessor::GetChild(node, 1);
            node = Accessor::GetChild(node, (bits >> (KeyBits-1)) & 1);
            if (rt != 0 && rt != node)
            {
                rst = rt;
            }
            if (node == 0)
            {
                node = rst;
                break;
            }
            bits <<= 1;
        }
    }

    while (node)
    {
        nkey = Accessor::GetKey(node);
        diff = nkey - key;
        if (nkey >= key && diff < rkey)
        {
            rkey = diff;
            best  = node;
        }
        node = GetLeftmost(node);
    }

    return best;
}
namespace HeapMH {

class AllocBitSet2MH
{
public:
    UPInt FUN_1422f0a30(const PageMH* page, const void* ptr) const; // GetUsableSize
    char pad[0x218];
};

class AllocEngineMH
{
public:
    char pad0[0x18];
    AllocBitSet2MH Allocator;
    char pad1[0x258 - 0x18 - sizeof(AllocBitSet2MH)];

    void* Alloc(UPInt size, PageInfoMH* info, bool globalLocked);
    void  FUN_14211f020(PageMH* page, void* ptr, bool globalLocked); // Free
    void* FUN_14211f3c0(void* oldPtr, UPInt newSize, bool globalLocked);
    void* ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
    void* ReallocGeneral(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
    void* reallocInNodeNoLock(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo);
};



inline void* AllocEngineMH::ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked)
{
    newSize = (newSize + sizeof(void*) - 1) & ~UPInt(sizeof(void*) - 1);

    if (!globalLocked)
    {
        LockSafe::Locker rl(f4m_14211f3c0::DAT_14657c2a0->GetLock());
        return reallocInNodeNoLock(node, oldPtr, newSize, newInfo);
    }
    return reallocInNodeNoLock(node, oldPtr, newSize, newInfo);
}

inline void* AllocEngineMH::ReallocGeneral(PageMH* page, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked)
{
    PageInfoMH oldInfo;
    void* newPtr = Alloc(newSize, newInfo, globalLocked);
    if (newPtr)
    {
        oldInfo.UsableSize = Allocator.FUN_1422f0a30(page, oldPtr);
        memcpy(newPtr, oldPtr, (oldInfo.UsableSize < newInfo->UsableSize) ?
                                oldInfo.UsableSize : newInfo->UsableSize);
        FUN_14211f020(page, oldPtr, globalLocked);
    }
    return newPtr;
}

void* AllocEngineMH::FUN_14211f3c0(void* oldPtr, UPInt newSize, bool globalLocked)
{
    PageInfoMH newInfo;
    PageMH* page = f4m_14211f3c0::DAT_14657c2a0->FUN_14211e9c0(UPInt(oldPtr));
    if (page)
    {
        return ReallocGeneral(page, oldPtr, newSize, &newInfo, globalLocked);
    }
    LockSafe::Locker rl(f4m_14211f3c0::DAT_14657c2a0->GetLock());
    NodeMH* node = f4m_14211f3c0::DAT_14657c2a0->FindNodeInGlobalTree((UByte*)oldPtr);
    return ReallocInNode(node, oldPtr, newSize, &newInfo, globalLocked);
}

}}
}   // namespace f4m_14211f3c0

// @f4 0x14211f5b0
namespace f4m_14211f5b0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocEngine.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14211f5b0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
class SysAllocBase
{
};
class SysAlloc : public SysAllocBase
{
};
}
namespace Scaleform {
template<class T, class Accessor> class RadixTree
{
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
};
class RootMH
{
public:
    LockSafe*      GetLock() { return &RootLock; }
private:
    SysAlloc*          pSysAlloc;
    mutable LockSafe   RootLock;
};
extern RootMH*      DAT_14657c2a0;
}}
namespace Scaleform { namespace HeapMH {
class AllocEngineMH
{
public:
    void*   ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked);
private:
    void*   reallocInNodeNoLock(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo);
};
}}
namespace Scaleform { namespace HeapMH {
void* AllocEngineMH::ReallocInNode(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo, bool globalLocked)
{
    newSize = (newSize + sizeof(void*) - 1) & ~UPInt(sizeof(void*) - 1);
    if (!globalLocked)
    {
        LockSafe::Locker rl(DAT_14657c2a0->GetLock());
        return reallocInNodeNoLock(node, oldPtr, newSize, newInfo);
    }
    return reallocInNodeNoLock(node, oldPtr, newSize, newInfo);
}
}}
}   // namespace f4m_14211f5b0

// @f4 0x14211f860
namespace f4m_14211f860 {
// src: PC_PDB_2019 0x14211f860 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (virtual slots)
    class SysAlloc
    {
    public:
        virtual ~SysAlloc();
        virtual bool initHeapEngine(const void* config);
        virtual bool shutdownHeapEngine();
        virtual void* Alloc(unsigned __int64 size, unsigned __int64 align) = 0;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, TmpUnlocker)
    class LockSafe
    {
    public:
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock) : pLock(lock) { pLock->Unlock(); }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (nested handler: member, virtual slots)
    class MemoryHeap
    {
    public:
        struct LimitHandler
        {
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 overLimit) = 0;

            int AllocCount;
        };
    };

    // src: PDB 1.10.155 (base class)
    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;

        // src: PDB 1.10.155 (members, GetNodeSize)
        struct NodeMH
        {
            static unsigned __int64 GetNodeSize(unsigned __int64 align)
            {
                unsigned __int64 bytes = 4 * sizeof(void*);
                return (align <= 16) ? bytes : bytes + sizeof(unsigned __int64);
            }

            NodeMH* Parent;
            NodeMH* Child[2];
            unsigned __int64 pHeap;
            unsigned __int64 Align;
        };

        // src: PDB 1.10.155 (members)
        struct PageInfoMH
        {
            PageMH* Page;
            NodeMH* Node;
            unsigned __int64 UsableSize;
        };

        // src: PDB 1.10.155 (members, GetLock, AddToGlobalTree)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            NodeMH* AddToGlobalTree(uint8_t* ptr, unsigned __int64 size, unsigned __int64 align, MemoryHeapMH* heap);

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        extern RootMH* DAT_14657c2a0;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members, allocDirect)
        class AllocEngineMH
        {
        private:
            void* allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK, PageInfoMH* info);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x220];
            unsigned __int64 Footprint;
            unsigned __int64 UsedSpace;
            unsigned __int64 Limit;
            void* pLimHandler;
            unsigned __int64 UseCount;
        };

        void* AllocEngineMH::allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK,
                                         PageInfoMH* info)
        {
            const unsigned __int64 wordMask = 7;
            size = (size + wordMask) & ~wordMask;
            unsigned __int64 headerSize = NodeMH::GetNodeSize(alignSize);

            // Over the limit: ask the handler, with the global lock released meanwhile.
            if (Limit && Footprint + size + headerSize > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(DAT_14657c2a0->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + size + headerSize - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;
            void* block = pSysAlloc->Alloc(size + headerSize, alignSize);
            if (block)
            {
                NodeMH* treeNode = DAT_14657c2a0->AddToGlobalTree(static_cast<uint8_t*>(block), size, alignSize, pHeap);
                info->UsableSize = size;
                info->Page = 0;
                info->Node = treeNode;
                ++UseCount;
                Footprint += size + headerSize;
                UsedSpace += size;
                *limHandlerOK = true;
            }
            return block;
        }
    }
}
}   // namespace f4m_14211f860

// @f4 0x14211fb50
namespace f4m_14211fb50 {
// src: PC_PDB_2019 0x14211fb50 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAlloc;

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, TmpUnlocker)
    class LockSafe
    {
    public:
        class TmpUnlocker
        {
        public:
            TmpUnlocker(LockSafe* lock) : pLock(lock) { pLock->Unlock(); }
            ~TmpUnlocker() { pLock->DoLock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (LimitHandler's slots and member)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 excess) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 size) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;
    }

    template <class> struct ListNode;

    template <>
    struct ListNode<HeapMH::PageMH>
    {
        HeapMH::PageMH* pPrev;
        HeapMH::PageMH* pNext;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (base, members)
        struct PageMH : public ListNode<PageMH>
        {
            MemoryHeapMH* pHeap;
            unsigned char* Start;
        };
    }

    template <class, class> class List;

    template <>
    class List<HeapMH::PageMH, HeapMH::PageMH>
    {
    public:
        void PushFront(HeapMH::PageMH* e)
        {
            e->pNext = Root.pNext;
            e->pPrev = static_cast<HeapMH::PageMH*>(&Root);
            Root.pNext->pPrev = e;
            Root.pNext = e;
        }

        ListNode<HeapMH::PageMH> Root;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            PageMH* AllocPage(MemoryHeapMH* heap);
            unsigned long GetPageIndex(const PageMH* page) const;

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        class AllocBitSet2MH
        {
        public:
            void InitPage(PageMH* page, unsigned long index);

            uint8_t unknown000[0x208];
        };

        extern RootMH* DAT_14657c2a0;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members)
        class AllocEngineMH
        {
        private:
            PageMH* allocPageLocked(bool* limHandlerOK);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x8];
            AllocBitSet2MH Allocator;
            List<PageMH, PageMH> Pages;
            unsigned __int64 Footprint;
            uint8_t unknown238[0x8];
            unsigned __int64 Limit;
            void* pLimHandler;
        };

        PageMH* AllocEngineMH::allocPageLocked(bool* limHandlerOK)
        {
            if (Limit && Footprint + 0x1000 > Limit && pLimHandler)
            {
                LockSafe::TmpUnlocker unlock(DAT_14657c2a0->GetLock());
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + 0x1000 - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;
            PageMH* page = DAT_14657c2a0->AllocPage(pHeap);
            if (page)
            {
                unsigned long index = DAT_14657c2a0->GetPageIndex(page);
                Allocator.InitPage(page, index);
                Footprint += 0x1000;
                Pages.PushFront(page);
                *limHandlerOK = true;
            }
            return page;
        }
    }
}
}   // namespace f4m_14211fb50

// @f4 0x14211fc60
namespace f4m_14211fc60 {
// src: PC_PDB_2019 0x14211fc60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class SysAlloc;

    // src: PDB 1.10.155 (member, Unlock, DoLock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, Unlock, DoLock, Locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            LockSafe* pLock;
        };

        void DoLock() { mLock.DoLock(); }
        void Unlock() { mLock.Unlock(); }

        Lock mLock;
    };

    // src: PDB 1.10.155 (LimitHandler's slots and member)
    class MemoryHeap
    {
    public:
        class LimitHandler
        {
        public:
            virtual ~LimitHandler();
            virtual bool OnExceedLimit(MemoryHeap* heap, unsigned __int64 excess) = 0;
            virtual void OnFreeSegment(MemoryHeap* heap, unsigned __int64 size) = 0;

            int AllocCount;
        };
    };

    class MemoryHeapMH : public MemoryHeap
    {
    };

    namespace HeapMH
    {
        struct PageMH;
    }

    template <class> struct ListNode;

    template <>
    struct ListNode<HeapMH::PageMH>
    {
        HeapMH::PageMH* pPrev;
        HeapMH::PageMH* pNext;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (base, members)
        struct PageMH : public ListNode<PageMH>
        {
            MemoryHeapMH* pHeap;
            unsigned char* Start;
        };
    }

    template <class, class> class List;

    template <>
    class List<HeapMH::PageMH, HeapMH::PageMH>
    {
    public:
        void PushFront(HeapMH::PageMH* e)
        {
            e->pNext = Root.pNext;
            e->pPrev = static_cast<HeapMH::PageMH*>(&Root);
            Root.pNext->pPrev = e;
            Root.pNext = e;
        }

        ListNode<HeapMH::PageMH> Root;
    };

    namespace HeapMH
    {
        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }
            PageMH* AllocPage(MemoryHeapMH* heap);
            unsigned long GetPageIndex(const PageMH* page) const;

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        class AllocBitSet2MH
        {
        public:
            void InitPage(PageMH* page, unsigned long index);

            uint8_t unknown000[0x208];
        };

        extern RootMH* DAT_14657c2a0;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (members)
        class AllocEngineMH
        {
        private:
            PageMH* allocPageUnlocked(bool* limHandlerOK);

            SysAlloc* pSysAlloc;
            MemoryHeapMH* pHeap;
            uint8_t unknown010[0x8];
            AllocBitSet2MH Allocator;
            List<PageMH, PageMH> Pages;
            unsigned __int64 Footprint;
            uint8_t unknown238[0x8];
            unsigned __int64 Limit;
            void* pLimHandler;
        };

        PageMH* AllocEngineMH::allocPageUnlocked(bool* limHandlerOK)
        {
            if (Limit && Footprint + 0x1000 > Limit && pLimHandler)
            {
                ++static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
                *limHandlerOK = static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->OnExceedLimit(
                    pHeap, Footprint + 0x1000 - Limit);
                --static_cast<MemoryHeap::LimitHandler*>(pLimHandler)->AllocCount;
            }

            *limHandlerOK = false;

            LockSafe::Locker locker(DAT_14657c2a0->GetLock());
            PageMH* page = DAT_14657c2a0->AllocPage(pHeap);
            if (page)
            {
                unsigned long index = DAT_14657c2a0->GetPageIndex(page);
                Allocator.InitPage(page, index);
                Footprint += 0x1000;
                Pages.PushFront(page);
                *limHandlerOK = true;
            }
            return page;
        }
    }
}
}   // namespace f4m_14211fc60

// @f4 0x14211fe40
namespace f4m_14211fe40 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocEngine.cpp, AllocEngineMH::reallocInNodeNoLock
// src: PC_PDB_2019 0x14211fe40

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

class LockSafe
{
public:
    CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class TmpUnlocker
    {
    public:
        LockSafe* pLock;
        TmpUnlocker(LockSafe* lock)
        {
            pLock = lock;
            pLock->Unlock();
        }
        ~TmpUnlocker()
        {
            pLock->DoLock();
        }
    };
};

class MemoryHeap
{
public:
    struct LimitHandler
    {
        virtual ~LimitHandler();
        virtual bool OnExceedLimit(MemoryHeap* heap, UPInt overLimit) = 0;
        virtual void OnFreeSegment(MemoryHeap* heap, UPInt freeingSize) = 0;
        int AllocCount;
    };
};

class MemoryHeapMH;

class SysAlloc
{
public:
    virtual ~SysAlloc();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* Realloc(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align) = 0;
};

template<class T, class Accessor>
class RadixTree
{
public:
    void Remove(T* node);
};

namespace HeapMH {

struct NodeMH
{
    enum { Align4 = 0, Align8 = 1, Align16 = 2, MoreInfo = 3 };

    NodeMH* Parent;
    NodeMH* Child[2];
    UPInt   pHeap;
    UPInt   Align;

    static UPInt GetNodeSize(UPInt align)
    {
        UPInt size = 4*sizeof(void*);
        return (align <= 16) ? size : size + sizeof(UPInt);
    }

    UPInt GetAlign() const
    {
        return ((pHeap & 3) < 3) ? (UPInt(1) << ((pHeap & 3) + 2)) : Align;
    }
};

struct TreeNodeAccessor;
class PageMH;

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
    char pad0[8];
    LockSafe RootLock;
    char pad1[0x48 - 0x30];
    HeapTreeType HeapTree;

    LockSafe* GetLock() { return &RootLock; }

    NodeMH* AddToGlobalTree(UByte* start, UPInt size, UPInt align, MemoryHeapMH* heap);

    void RemoveFromGlobalTree(NodeMH* node)
    {
        HeapTree.Remove(node);
    }
};

}

}

extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;

namespace Scaleform { namespace HeapMH {

class AllocEngineMH
{
public:
    void* reallocInNodeNoLock(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo);

    SysAlloc*      pSysAlloc;
    MemoryHeapMH*  pHeap;
    char pad0[0x230 - 0x10];
    UPInt Footprint;
    UPInt UsedSpace;
    UPInt Limit;
    void* pLimHandler;
};

void* AllocEngineMH::reallocInNodeNoLock(NodeMH* node, void* oldPtr, UPInt newSize, PageInfoMH* newInfo)
{
    void* newPtr = 0;
    UPInt oldAlign = node->GetAlign();
    UPInt nodeSize = NodeMH::GetNodeSize(oldAlign);
    UPInt oldSize  = (UByte*)node - (UByte*)oldPtr + nodeSize;
    newSize = (newSize + sizeof(void*)-1) & ~UPInt(sizeof(void*)-1);
    newSize += nodeSize;
    if (newSize > oldSize)
    {
        if (Limit && Footprint + newSize - oldSize > Limit && pLimHandler)
        {
            LockSafe::TmpUnlocker unlocker(DAT_14657c2a0->GetLock());
            ++((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;
            ((MemoryHeap::LimitHandler*)pLimHandler)->
                OnExceedLimit((MemoryHeap*)pHeap, Footprint + newSize - oldSize - Limit);
            --((MemoryHeap::LimitHandler*)pLimHandler)->AllocCount;
        }
    }
    DAT_14657c2a0->RemoveFromGlobalTree(node);
    newPtr = pSysAlloc->Realloc(oldPtr, oldSize, newSize, oldAlign);
    if (newPtr)
    {
        NodeMH* node = 
            DAT_14657c2a0->AddToGlobalTree((UByte*)newPtr, newSize-nodeSize, oldAlign, pHeap);
        newInfo->UsableSize = newSize-nodeSize;
        newInfo->Page = 0;
        newInfo->Node = node;

        Footprint -= oldSize;
        Footprint += newSize;
        UsedSpace -= oldSize-nodeSize;
        UsedSpace += newSize-nodeSize;
    }
    else
    {
        DAT_14657c2a0->AddToGlobalTree((UByte*)oldPtr, oldSize-nodeSize, oldAlign, pHeap);
    }
    return newPtr;
}

}}
}   // namespace f4m_14211fe40
