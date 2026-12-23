// src/f4staging/f4blk_142110000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14211ed40
namespace f4m_14211ed40 {
// src: PC_PDB_2019 0x14211ed40 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, helpers)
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

    namespace HeapMH
    {
        struct PageInfoMH;

        // src: PDB 1.10.155 (members, GetLock)
        class RootMH
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            SysAlloc* pSysAlloc;
            LockSafe RootLock;
        };

        extern RootMH* DAT_14657c2a0;   // GlobalRootMH (src: PDB 1.10.155)

        // src: PDB 1.10.155 (Alloc, allocFromPage, allocDirect)
        class AllocEngineMH
        {
        public:
            void* Alloc(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info, bool globalLocked);

        private:
            void* allocFromPage(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info, bool globalLocked);
            void* allocDirect(unsigned __int64 size, unsigned __int64 alignSize, bool* limHandlerOK, PageInfoMH* info);
        };

        void* AllocEngineMH::Alloc(unsigned __int64 size, unsigned __int64 alignSize, PageInfoMH* info,
                                   bool globalLocked)
        {
            // Small blocks come from pages in 16-byte units.
            if (size <= 0x200)
            {
                if (alignSize < 0x10)
                {
                    alignSize = 0x10;
                }
                size = (size + 0xf) & ~unsigned __int64(0xf);
                return allocFromPage(size, alignSize, info, globalLocked);
            }

            void* ptr = 0;
            {
                if (alignSize < sizeof(void*))
                {
                    alignSize = sizeof(void*);
                }
                if (size < alignSize)
                {
                    size = alignSize;
                }
                size = (size + sizeof(void*) - 1) & ~unsigned __int64(sizeof(void*) - 1);

                void* block = 0;
                {
                    if (globalLocked)
                    {
                        bool limHandlerOK = false;
                        do
                        {
                            block = allocDirect(size, alignSize, &limHandlerOK, info);
                            if (block)
                            {
                                return block;
                            }
                        } while (limHandlerOK);
                    }
                    else
                    {
                        LockSafe::Locker locker(DAT_14657c2a0->GetLock());
                        bool limHandlerOK = false;
                        do
                        {
                            block = allocDirect(size, alignSize, &limHandlerOK, info);
                            if (block)
                            {
                                return block;
                            }
                        } while (limHandlerOK);
                    }
                }
            }
            return ptr;
        }
    }
}
}   // namespace f4m_14211ed40

// @f4 0x14211ee60
namespace f4m_14211ee60 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_AllocEngine.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14211ee60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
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
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class MemoryHeapMH : public MemoryHeap
{
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize/UnitSize/4,
        MaxBytes    = 512
    };
};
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
    void*   Alloc(UPInt size, PageInfoMH* info, bool globalLocked);
    void*   Alloc(UPInt size, UPInt alignSize, PageInfoMH* info, bool globalLocked);
private:
    void*   allocDirect(UPInt size, UPInt alignSize, bool* limHandlerOK, PageInfoMH* info);
    void*   allocFromPage(UPInt size, PageInfoMH* info, bool globalLocked);
    SysAlloc*       pSysAlloc;
    MemoryHeapMH*   pHeap;
    UPInt           MinAlignSize;
};
}}
namespace Scaleform { namespace HeapMH {
void* AllocEngineMH::Alloc(UPInt size, PageInfoMH* info, bool globalLocked)
{
    if (MinAlignSize > PageMH::UnitSize)
        return Alloc(size, MinAlignSize, info, globalLocked);
    if (size <= PageMH::MaxBytes)
    {
        size = (size + PageMH::UnitMask) & ~UPInt(PageMH::UnitMask);
        return allocFromPage(size, info, globalLocked);
    }
    void* ptr = 0;
    {
        if (globalLocked)
        {
            bool limHandlerOK = false;
            do
            {
                ptr = allocDirect(size, MinAlignSize, &limHandlerOK, info);
                if (ptr)
                    return ptr;
            }
            while(limHandlerOK);
        }
        else
        {
            LockSafe::Locker rl(DAT_14657c2a0->GetLock());
            bool limHandlerOK = false;
            do
            {
                ptr = allocDirect(size, MinAlignSize, &limHandlerOK, info);
                if (ptr)
                    return ptr;
            }
            while(limHandlerOK);
        }
    }
    return ptr;
}
}}
}   // namespace f4m_14211ee60
