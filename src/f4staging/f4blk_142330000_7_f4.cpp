// src/f4staging/f4blk_142330000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142337c90
namespace f4m_142337c90 {
struct ID3D11Buffer;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned RowPitch, DepthPitch;
};

namespace Scaleform {
class SysAllocPaged;
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*);
    virtual void DestroyArena(size_t);
    virtual bool ArenaIsEmpty(size_t);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};
class AllocAddr {
    MemoryHeap* pNodeHeap;
    struct AllocAddrNode* SizeTreeRoot;
    struct AllocAddrNode* AddrTreeRoot;
};
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;
    void Reserve(const void*, size_t);

};
namespace Render {
namespace D3D1x {
class IndexBuffer;
struct IndexBufferVTable {
    void* (*deletingDestructor)(IndexBuffer*, unsigned);
    bool (*allocBuffer)(IndexBuffer*, ID3D11Device*);
};
}
class MeshBuffer {
public:
    enum AllocType { AT_None, AT_Reserve, AT_Chunk, AT_Direct };
    const D3D1x::IndexBufferVTable* vtable;
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
    unsigned Arena;
    AllocType Type;
    size_t Size;
    void* pData;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Arena(arena), Type(type), Size(size), pData(0) {}
};
namespace D3D1x {
class MeshBuffer : public Render::MeshBuffer {
public:
    enum BufferType { Buffer_Vertex, Buffer_Index };
    size_t Index;
    MeshBuffer* pNextLock;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Render::MeshBuffer(size, type, arena) {}
};
class MeshBufferSet {
public:
    virtual ~MeshBufferSet();
    ArrayDataBase<MeshBuffer*, AllocatorLH<MeshBuffer*, 2>, ArrayDefaultPolicy> Buffers;
    AllocAddr Allocator;
    size_t Granularity, TotalSize;
};
template<class Buffer, class Derived> class MeshBufferImpl : public MeshBuffer {
public:
    Buffer* pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
    MeshBufferImpl(size_t size, AllocType type, unsigned arena)
        : MeshBuffer(size, type, arena), pBuffer(0) {}
    static Derived* Create(size_t, AllocType, unsigned, MemoryHeap*, ID3D11Device*, MeshBufferSet&);
};
extern const IndexBufferVTable DAT_142eeb658;
class IndexBuffer : public MeshBufferImpl<ID3D11Buffer, IndexBuffer> {
public:
    IndexBuffer(size_t size, AllocType type, unsigned arena)
        : MeshBufferImpl(size, type, arena) { vtable = &DAT_142eeb658; }
    static void operator delete(void*, MemoryHeap*);
    static void* operator new(size_t bytes, MemoryHeap* heap) {
        return heap->Alloc(bytes, 0);
    }
};
}}}
extern void FUN_14243e4f0(Scaleform::AllocAddr*, size_t, size_t);

namespace Scaleform { namespace Render { namespace D3D1x {
// src: PC_PDB_2019 0x142337c90
template<> IndexBuffer* MeshBufferImpl<ID3D11Buffer, IndexBuffer>::Create(
    size_t size, AllocType type, unsigned arena, MemoryHeap* pheap,
    ID3D11Device* pdevice, MeshBufferSet& mbs)
{
    size_t index = 0;
    while (index < mbs.Buffers.Size && mbs.Buffers.Data[index])
        ++index;
    if (index == 256)
        return 0;

    size = (size + 15) & ~size_t(15);
    IndexBuffer* buffer = new (pheap) IndexBuffer(size, type, arena);
    if (!buffer)
        return 0;
    if (!buffer->vtable->allocBuffer(buffer, pdevice)) {
        buffer->vtable->deletingDestructor(buffer, 1);
        return 0;
    }
    buffer->Index = index;
    FUN_14243e4f0(&mbs.Allocator, index << 24, size >> 4);
    mbs.TotalSize += size;
    if (index == mbs.Buffers.Size) {
        auto& buffers = mbs.Buffers;
        size_t count = buffers.Size + 1;
        if (count < buffers.Size) {
            if (count < buffers.PolicyData.Capacity / 2)
                buffers.Reserve(&buffers, count);
        } else if (count > buffers.PolicyData.Capacity) {
            buffers.Reserve(&buffers, count + count / 4);
        }
        buffers.Size = count;
        new (buffers.Data + (count - 1)) MeshBuffer*(buffer);
    } else
        mbs.Buffers.Data[index] = buffer;
    return buffer;
}
}}}
}   // namespace f4m_142337c90

// @f4 0x142337e00
namespace f4m_142337e00 {
struct ID3D11Buffer;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    unsigned RowPitch, DepthPitch;
};

namespace Scaleform {
class SysAllocPaged;
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*);
    virtual void DestroyArena(size_t);
    virtual bool ArenaIsEmpty(size_t);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};
class AllocAddr {
    MemoryHeap* pNodeHeap;
    struct AllocAddrNode* SizeTreeRoot;
    struct AllocAddrNode* AddrTreeRoot;
};
template<class T, int Stat> struct AllocatorLH;
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;
    void Reserve(const void*, size_t);

};
namespace Render {
namespace D3D1x {
class VertexBuffer;
struct VertexBufferVTable {
    void* (*deletingDestructor)(VertexBuffer*, unsigned);
    bool (*allocBuffer)(VertexBuffer*, ID3D11Device*);
};
}
class MeshBuffer {
public:
    enum AllocType { AT_None, AT_Reserve, AT_Chunk, AT_Direct };
    const D3D1x::VertexBufferVTable* vtable;
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
    unsigned Arena;
    AllocType Type;
    size_t Size;
    void* pData;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Arena(arena), Type(type), Size(size), pData(0) {}
};
namespace D3D1x {
class MeshBuffer : public Render::MeshBuffer {
public:
    enum BufferType { Buffer_Vertex, Buffer_Index };
    size_t Index;
    MeshBuffer* pNextLock;
    MeshBuffer(size_t size, AllocType type, unsigned arena)
        : Render::MeshBuffer(size, type, arena) {}
};
class MeshBufferSet {
public:
    virtual ~MeshBufferSet();
    ArrayDataBase<MeshBuffer*, AllocatorLH<MeshBuffer*, 2>, ArrayDefaultPolicy> Buffers;
    AllocAddr Allocator;
    size_t Granularity, TotalSize;
};
template<class Buffer, class Derived> class MeshBufferImpl : public MeshBuffer {
public:
    Buffer* pBuffer;
    D3D11_MAPPED_SUBRESOURCE MappedBuffer;
    MeshBufferImpl(size_t size, AllocType type, unsigned arena)
        : MeshBuffer(size, type, arena), pBuffer(0) {}
    static Derived* Create(size_t, AllocType, unsigned, MemoryHeap*, ID3D11Device*, MeshBufferSet&);
};
extern const VertexBufferVTable DAT_142eeb608;
class VertexBuffer : public MeshBufferImpl<ID3D11Buffer, VertexBuffer> {
public:
    VertexBuffer(size_t size, AllocType type, unsigned arena)
        : MeshBufferImpl(size, type, arena) { vtable = &DAT_142eeb608; }
    static void operator delete(void*, MemoryHeap*);
    static void* operator new(size_t bytes, MemoryHeap* heap) {
        return heap->Alloc(bytes, 0);
    }
};
}}}
extern void FUN_14243e4f0(Scaleform::AllocAddr*, size_t, size_t);

namespace Scaleform { namespace Render { namespace D3D1x {
// src: PC_PDB_2019 0x142337e00
template<> VertexBuffer* MeshBufferImpl<ID3D11Buffer, VertexBuffer>::Create(
    size_t size, AllocType type, unsigned arena, MemoryHeap* pheap,
    ID3D11Device* pdevice, MeshBufferSet& mbs)
{
    size_t index = 0;
    while (index < mbs.Buffers.Size && mbs.Buffers.Data[index])
        ++index;
    if (index == 256)
        return 0;

    size = (size + 15) & ~size_t(15);
    VertexBuffer* buffer = new (pheap) VertexBuffer(size, type, arena);
    if (!buffer)
        return 0;
    if (!buffer->vtable->allocBuffer(buffer, pdevice)) {
        buffer->vtable->deletingDestructor(buffer, 1);
        return 0;
    }
    buffer->Index = index;
    FUN_14243e4f0(&mbs.Allocator, index << 24, size >> 4);
    mbs.TotalSize += size;
    if (index == mbs.Buffers.Size) {
        auto& buffers = mbs.Buffers;
        size_t count = buffers.Size + 1;
        if (count < buffers.Size) {
            if (count < buffers.PolicyData.Capacity / 2)
                buffers.Reserve(&buffers, count);
        } else if (count > buffers.PolicyData.Capacity) {
            buffers.Reserve(&buffers, count + count / 4);
        }
        buffers.Size = count;
        new (buffers.Data + (count - 1)) MeshBuffer*(buffer);
    } else
        mbs.Buffers.Data[index] = buffer;
    return buffer;
}
}}}
}   // namespace f4m_142337e00
