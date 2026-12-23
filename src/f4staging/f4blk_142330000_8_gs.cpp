// src/f4staging/f4blk_142330000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142338790
namespace f4m_142338790 {
// src: PC_PDB_2019 0x142338790 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout, GetFreeSize)
    class AllocAddr
    {
    public:
        unsigned __int64 GetFreeSize() const;

        uint8_t unknown000[0x18];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots)
        class CacheBase
        {
        public:
            virtual ~CacheBase();
            virtual void UnlockBuffers() = 0;
        };

        // src: PDB 1.10.155 (slot)
        class MeshCacheConfig
        {
        public:
            virtual ~MeshCacheConfig();
        };

        // src: PDB 1.10.155 (bases, StatType, Stats, slots, layout)
        class MeshCache : public CacheBase, public MeshCacheConfig
        {
        public:
            enum StatType
            {
                MeshBuffer_Common = 0,
                MeshBuffer_Vertex = 1,
                MeshBuffer_Index = 2,
                MeshBuffer_GpuMem = 4,
                MeshBuffer_StatCount = 7
            };

            struct Stats
            {
                Stats()
                {
                    for (int index = 0; index < MeshBuffer_StatCount; index++)
                    {
                        TotalSize[index] = UsedSize[index] = 0;
                    }
                }

                unsigned __int64 TotalSize[MeshBuffer_StatCount];
                unsigned __int64 UsedSize[MeshBuffer_StatCount];
            };

            virtual void unknownVirtual010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetStats(Stats* stats) = 0;

            uint8_t unknown010[0x90];
        };

        namespace D3D1x
        {
            class VertexBuffer;
            class IndexBuffer;

            // src: PDB 1.10.155 (slot, members, GetTotalSize)
            class MeshBufferSet
            {
            public:
                virtual ~MeshBufferSet();

                unsigned __int64 GetTotalSize() const { return TotalSize; }

                uint8_t unknown008[0x18];
                AllocAddr Allocator;
                uint8_t unknown038[0x8];
                unsigned __int64 TotalSize;
            };

            template <class Buffer>
            class MeshBufferSetImpl : public MeshBufferSet
            {
            };

            // src: PDB 1.10.155 (base, members, GetStats)
            class MeshCache : public Render::MeshCache
            {
            public:
                virtual void GetStats(Stats* stats);

                uint8_t unknown0a0[0xb0];
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
            };

            void MeshCache::GetStats(Stats* stats)
            {
                *stats = Stats();
                // the buffers live in driver memory; the allocators count in 16-byte units
                unsigned int memoryType = MeshBuffer_GpuMem;

                stats->TotalSize[memoryType + MeshBuffer_Vertex] = VertexBuffers.GetTotalSize();
                stats->UsedSize[memoryType + MeshBuffer_Vertex] = VertexBuffers.Allocator.GetFreeSize() << 4;

                stats->TotalSize[memoryType + MeshBuffer_Index] = IndexBuffers.GetTotalSize();
                stats->UsedSize[memoryType + MeshBuffer_Index] = IndexBuffers.Allocator.GetFreeSize() << 4;
            }
        }
    }
}
}   // namespace f4m_142338790
