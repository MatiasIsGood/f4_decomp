// src/f4staging/f4blk_142200000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142201f60
namespace f4m_142201f60 {
// src: PC_PDB_2019 0x142201f60 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member and Store_Release; volatile as the PDB declares it)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        // a volatile store is a release store under MSVC
        void Store_Release(T newValue) { Value = newValue; }

        volatile T Value;
    };

    // src: PDB 1.10.155 (base, constructor, conversion)
    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }

        operator T*() const { return this->Value; }
    };

    // the library declares this helper forced-inline
    template <class T>
    __forceinline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            ResourceId(const ResourceId& other) : Id(other.Id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (members, HandleType, GetBindIndex)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ~ResourceHandle();

            unsigned int GetBindIndex() const { return BindIndex; }

            HandleType HType;
            uint8_t unknown004[0x4];
            union
            {
                unsigned int BindIndex;
                uint64_t unknown008[0x1];
            };
        };

        // src: PDB 1.10.155 (members, constructors, assignment, interface slots)
        class ResourceData
        {
        public:
            class DataInterface
            {
            public:
                virtual ~DataInterface();
                virtual void AddRef(void* handle);
                virtual void Release(void* handle);
            };

            ResourceData()
            {
                pInterface = 0;
                hData = 0;
            }

            ResourceData& operator=(const ResourceData& other)
            {
                if (other.pInterface)
                {
                    other.pInterface->AddRef(other.hData);
                }
                if (pInterface)
                {
                    pInterface->Release(hData);
                }
                pInterface = other.pInterface;
                hData = other.hData;
                return *this;
            }

            DataInterface* pInterface;
            void* hData;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceDataNode
        {
            ResourceData Data;
            unsigned int BindIndex;
            AtomicPtr<ResourceDataNode> pNext;
        };

        // src: PDB 1.10.155 (members, OverflowAlloc)
        class DataAllocator
        {
        public:
            // rounds the request up to pointer size and takes it from the current block when it fits
            void* Alloc(size_t size)
            {
                size = (size + (sizeof(void*) - 1)) & ~(sizeof(void*) - 1);
                if (size <= BytesLeft)
                {
                    void* block = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return block;
                }
                return OverflowAlloc(size);
            }

            uint8_t* pCurrent;
            size_t BytesLeft;
            uint8_t unknown010[0x10];

        private:
            void* OverflowAlloc(size_t size);
        };

        class MovieDataDef
        {
        public:
            // src: PDB 1.10.155 (members)
            struct DefBindingData
            {
                uint8_t unknown000[0x30];
                AtomicPtr<ResourceDataNode> pResourceNodes;
                ResourceDataNode* pResourceNodesLast;
            };

            // src: PDB 1.10.155 (members, AddNewResourceHandle, AllocMovieDefClass)
            class LoadTaskData
            {
            public:
                ResourceHandle AddNewResourceHandle(ResourceId rid);

                template <class T>
                T* AllocMovieDefClass()
                {
                    return Construct<T>(TagMemAllocator.Alloc(sizeof(T)));
                }

                uint8_t unknown000[0x10];
                DataAllocator TagMemAllocator;
                uint8_t unknown030[0xd0];
                DefBindingData BindData;
            };
        };

        // src: PDB 1.10.155 (members, AddDataResource)
        class LoadProcess
        {
        public:
            ResourceHandle AddDataResource(ResourceId rid, const ResourceData& resData);

            uint8_t unknown000[0x38];
            MovieDataDef::LoadTaskData* pLoadData;
            uint8_t unknown040[0x33c];
            unsigned int ResourceDataCount;
            uint8_t unknown380[0x18];
            ResourceDataNode* pResourceData;
        };

        // src: PC_PDB_2019 0x142201f60
        ResourceHandle LoadProcess::AddDataResource(ResourceId rid, const ResourceData& resData)
        {
            ResourceHandle handle = pLoadData->AddNewResourceHandle(rid);
            MovieDataDef::DefBindingData& binding = pLoadData->BindData;

            ResourceDataNode* node = pLoadData->AllocMovieDefClass<ResourceDataNode>();
            if (node)
            {
                node->Data = resData;
                node->BindIndex = handle.GetBindIndex();

                // the first node of this load starts the local list
                if (!pResourceData)
                {
                    pResourceData = node;
                }

                // append to the end of the shared list
                if (!binding.pResourceNodes)
                {
                    binding.pResourceNodes.Store_Release(node);
                }
                else
                {
                    binding.pResourceNodesLast->pNext.Store_Release(node);
                }
                binding.pResourceNodesLast = node;

                ResourceDataCount++;
            }
            return handle;
        }
    }
}
}   // namespace f4m_142201f60
