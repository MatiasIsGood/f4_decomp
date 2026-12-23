// src/f4staging/f4blk_1421e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x1421ed020
namespace f4m_1421ed020 {
// src: PC_PDB_2019 0x1421ed020 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocInHeap, Free)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* heap, unsigned __int64 size) { return heap->Alloc(size, 0); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member, default constructor, destructor, copy assignment)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        const Ptr& operator=(const Ptr& other)
        {
            if (other.pObject)
            {
                other.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = other.pObject;
            return *this;
        }

        T* pObject;
    };

    // a placement construction of each element in turn
    template <class T>
    inline void ConstructArray(void* memory, unsigned __int64 count)
    {
        T* item = static_cast<T*>(memory);
        for (unsigned __int64 i = 0; i < count; ++i, ++item)
        {
            ::new (item) T();
        }
    }

    // the destructor of each element in turn
    template <class T>
    inline void DestructArray(T* items, unsigned __int64 count)
    {
        for (unsigned __int64 i = 0; i < count; ++i, ++items)
        {
            items->~T();
        }
    }

    namespace GFx
    {
        class ResourceBinding;

        // src: PDB 1.10.155 (class; AddRef and Release from the shared symbol map)
        class Resource
        {
        public:
            void AddRef();
            void Release();
        };

        // src: PDB 1.10.155 (members, constructors, assignment)
        struct ResourceBindData
        {
            ResourceBindData() { pBinding = 0; }
            ResourceBindData(const ResourceBindData& other)
            {
                pResource = other.pResource;
                pBinding = other.pBinding;
            }
            ResourceBindData& operator=(const ResourceBindData& other)
            {
                pResource = other.pResource;
                pBinding = other.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (members, volatile where the PDB declares them so)
        class ResourceBinding
        {
        public:
            void SetBindData(unsigned int index, const ResourceBindData& bd);

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            uint8_t unknown048[0x8];
        };

        void ResourceBinding::SetBindData(unsigned int index, const ResourceBindData& bd)
        {
            Lock::Locker lock(&ResourceLock);

            // grow in steps of 16 entries
            unsigned int size = (index + 1 + 15) & ~15u;

            if (size > ResourceCount)
            {
                if (!pResources)
                {
                    pResources = static_cast<ResourceBindData*>(
                        Memory::AllocInHeap(pHeap, size * sizeof(ResourceBindData)));
                    ConstructArray<ResourceBindData>(pResources, size);
                    ResourceCount = size;
                }
                else
                {
                    ResourceBindData* grown = static_cast<ResourceBindData*>(
                        Memory::AllocInHeap(pHeap, size * sizeof(ResourceBindData)));
                    ConstructArray<ResourceBindData>(grown, size);

                    for (unsigned int i = 0; i < ResourceCount; i++)
                    {
                        grown[i] = pResources[i];
                    }

                    DestructArray<ResourceBindData>(pResources, ResourceCount);
                    Memory::Free(pResources);
                    pResources = grown;
                    ResourceCount = size;
                }
            }

            pResources[index] = bd;
        }
    }
}
}   // namespace f4m_1421ed020
