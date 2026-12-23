// src/f4staging/f4blk_142460000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14246c5a0
namespace f4m_14246c5a0 {
// src: PC_PDB_2019 0x14246c5a0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class FenceImpl
        {
        public:
            bool operator>(const FenceImpl& other) const;
        };

        // src: PDB 1.10.155 (members, AddRef, Release, operator>)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            // a fence without data counts as already passed
            bool operator>(const Fence& other)
            {
                if (!Data)
                {
                    return false;
                }
                if (!other.Data)
                {
                    return true;
                }
                return *Data > *other.Data;
            }

            union
            {
                FenceImpl* Data;
                uint8_t unknown000[0x8];
            };
            unsigned short RefCount;
            unsigned char HasData;
        };

        class Mesh;
    }

    template <class Elem> class Ptr;

    // src: PDB 1.10.155 (member, operator=, conversion, dereference, destructor)
    template <>
    class Ptr<Render::Fence>
    {
    public:
        Ptr(Render::Fence* p) : pObject(p) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = src.pObject;
            return *this;
        }

        operator Render::Fence*() const { return pObject; }
        Render::Fence& operator*() const { return *pObject; }
        Render::Fence* operator->() const { return pObject; }

        Render::Fence* pObject;
    };

    // src: PDB 1.10.155 (member, conversion)
    template <>
    class Ptr<Render::Mesh>
    {
    public:
        operator Render::Mesh*() const { return pObject; }

        Render::Mesh* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Elem& operator[](unsigned __int64 index) const { return Data[index]; }

        Elem* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, AllocData, GetSize, operator[])
        template <class Elem, int Count>
        class ArrayReserveLH_Mov
        {
        public:
            struct AllocData
            {
                Elem* pData;
                unsigned __int64 Reserve;
            };

            unsigned __int64 GetSize() const { return Size; }
            const Elem& operator[](unsigned __int64 index) const
            {
                // up to Count elements live in the object itself
                return ((Size > Count) ? AD.pData : reinterpret_cast<const Elem*>(Raw))[index];
            }

            unsigned __int64 Size;
            union
            {
                AllocData AD;
                unsigned char Raw[Count * sizeof(Elem)];
                uint8_t unknown008[0x10];
            };
        };

        // src: PDB 1.10.155 (member)
        class MeshCacheItem
        {
        public:
            uint8_t unknown000[0x50];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (member)
        class Mesh
        {
        public:
            uint8_t unknown000[0xa0];
            ArrayReserveLH_Mov<MeshCacheItem*, 2> CacheItems;
        };

        // src: PDB 1.10.155 (members)
        struct TextMeshLayer
        {
            uint8_t unknown000[0x10];
            Ptr<Mesh> pMesh;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (members, GetLatestFence)
        class TextMeshProvider
        {
        public:
            Fence* GetLatestFence() const;

            uint8_t unknown000[0x68];
            ArrayDH<TextMeshLayer> Layers;
        };

        Fence* TextMeshProvider::GetLatestFence() const
        {
            Ptr<Fence> latest = 0;
            for (unsigned __int64 i = 0; i < Layers.GetSize(); ++i)
            {
                Mesh* mesh = Layers[i].pMesh;
                if (!mesh)
                {
                    continue;
                }
                for (unsigned __int64 j = 0; j < mesh->CacheItems.GetSize(); ++j)
                {
                    if (!mesh->CacheItems[j]->GPUFence)
                    {
                        continue;
                    }
                    if (!latest || *mesh->CacheItems[j]->GPUFence > *latest)
                    {
                        latest = mesh->CacheItems[j]->GPUFence;
                    }
                }
            }
            return latest;
        }
    }
}
}   // namespace f4m_14246c5a0
