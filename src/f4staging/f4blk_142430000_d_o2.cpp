// src/f4staging/f4blk_142430000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14243d010
namespace f4m_14243d010 {
namespace Scaleform {
namespace Render {
enum MeshCacheListType {
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail
};

class MeshCacheItem;
class MeshCacheListSet;
template <class T>
struct ListNode {
    ListNode* pPrev;
    ListNode* pNext;
};

class MeshCacheItem : public ListNode<MeshCacheItem> {
public:
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
};

class MeshCacheListSet {
    struct ListSlot {
        typedef ListNode<MeshCacheItem> Node;
        Node Root;
        size_t Size;

        bool IsEmpty() { return Root.pNext == &Root; }

        void SetListType(MeshCacheListType type) {
            for (Node* item = Root.pNext; item != &Root; item = item->pNext)
                static_cast<MeshCacheItem*>(item)->ListType = type;
        }
    };

    void* pCache;
    ListSlot Slots[5];

    void Prepend(ListSlot& source, MeshCacheListType destinationType) {
        ListSlot::Node* first = source.Root.pNext;
        ListSlot& destination = Slots[destinationType];
        if (first == &source.Root)
            return;
        ListSlot::Node* last = source.Root.pPrev;
        source.Root.pNext = &source.Root;
        source.Root.pPrev = &source.Root;
        last->pNext = destination.Root.pNext;
        first->pPrev = &destination.Root;
        destination.Root.pNext->pPrev = last;
        destination.Root.pNext = first;
    }

public:
    void EndFrame();
    void PushListToFront(MeshCacheListType destination, MeshCacheListType source);
};

// src: PC_PDB_2019 0x14243d010
void MeshCacheListSet::EndFrame() {
    if (!Slots[MCL_InFlight].IsEmpty())
        PushListToFront(MCL_PrevFrame, MCL_InFlight);
    ListSlot& previousFrame = Slots[MCL_PrevFrame];
    previousFrame.SetListType(MCL_LRUTail);
    Prepend(previousFrame, MCL_LRUTail);
    Slots[MCL_LRUTail].Size += previousFrame.Size;
    previousFrame.Size = 0;

    ListSlot& thisFrame = Slots[MCL_ThisFrame];
    thisFrame.SetListType(MCL_PrevFrame);
    Prepend(thisFrame, MCL_PrevFrame);
    Slots[MCL_PrevFrame].Size += thisFrame.Size;
    thisFrame.Size = 0;
}
}
}
}   // namespace f4m_14243d010

// @f4 0x14243d0f0
namespace f4m_14243d0f0 {
class FUN_14243d0f0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Handle(void* value); // 0x68
};

struct FUN_14243d0f0_Source
{
    uint8_t unk00[0xb8];
    void*   value; // 0xb8
};

// Reasoned: hands the source's value (0x08 -> 0xb8) to the target at 0x10.
struct FUN_14243d0f0_Owner
{
    void FUN_14243d0f0();

    uint64_t               unk00;
    FUN_14243d0f0_Source* source; // 0x08
    FUN_14243d0f0_Target* target; // 0x10
};

void FUN_14243d0f0_Owner::FUN_14243d0f0()
{
    target->Handle(source->value);
}
}   // namespace f4m_14243d0f0

// @f4 0x14243d110
namespace f4m_14243d110 {
class FUN_14243d110_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Handle(void* value); // 0x68
};

// Reasoned: while flag 1 (0x38) is set, hands the value at 0x50 to the target at 0x08.
struct FUN_14243d110_Owner
{
    void FUN_14243d110();

    uint64_t               unk00;
    FUN_14243d110_Target* target; // 0x08
    uint8_t                unk10[0x28];
    uint8_t                flags;  // 0x38
    uint8_t                unk39[0x17];
    void*                  value;  // 0x50
};

void FUN_14243d110_Owner::FUN_14243d110()
{
    if (flags & 1)
        target->Handle(value);
}
}   // namespace f4m_14243d110

// @f4 0x14243d130
namespace f4m_14243d130 {
namespace Scaleform
{
    typedef size_t UPInt;

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* p) const { return p == (const T*)&Root; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<T> Root;
    };

    namespace Render
    {
        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            bool IsPending(FenceType waitType) const
            {
                if (!HasData || !pImpl)
                    return false;
                return pImpl->IsPending(waitType);
            }

            void WaitFence(FenceType waitType) const
            {
                if (HasData && pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            uint16_t RefCount;
            bool HasData;
        };

        class MeshBase;
        class AllocAddr;

        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            Fence* GPUFence;
        };

        class MeshCache
        {
        public:
            virtual ~MeshCache();
            virtual void v08();
            virtual void v10();
            virtual void v18();
            virtual void v20();
            virtual void v28();
            virtual void v30();
            virtual void v38();
            virtual bool Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0) = 0;
        };

        enum MeshCacheListType
        {
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                UPInt Size;
            };

            void EvictAll();

            MeshCache* pCache;
            ListSlot Slots[MCL_ItemCount];
        };
    }
}

// src: PC_PDB_2019 0x14243d130
void Scaleform::Render::MeshCacheListSet::EvictAll()
{
    for (unsigned i = 0; i < MCL_ItemCount; i++)
    {
        if (i == MCL_PendingFree)
            continue;
        while (!Slots[i].IsEmpty())
            pCache->Evict(Slots[i].GetFirst());
    }

    // Evict items which are pending free, waiting for the GPU to release each one first.
    while (!Slots[MCL_PendingFree].IsEmpty())
    {
        MeshCacheItem* pitem = Slots[MCL_PendingFree].GetFirst();
        while (!Slots[MCL_PendingFree].IsNull(pitem))
        {
            if (pitem->GPUFence && pitem->GPUFence->IsPending(FenceType_Vertex))
                pitem->GPUFence->WaitFence(FenceType_Vertex);
            pCache->Evict(pitem);
            pitem = Slots[MCL_PendingFree].GetFirst();
        }
    }
}
}   // namespace f4m_14243d130

// @f4 0x14243d220
namespace f4m_14243d220 {
// Drains a circular queue: while the queue (sentinel node) is not empty, the handler processes its first node
// (virtual slot 8; it unlinks what it handles) and the loop stops with true once the handler's result reaches the
// limit. Returns false when the queue empties first. Real names unknown.

struct QueueNode14243d220
{
    QueueNode14243d220* next;   // 00
    QueueNode14243d220* prev;   // 08
};

class Handler14243d220
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual size_t Process(QueueNode14243d220* node, void* context, void* extra);   // slot 8
};

struct Drainer14243d220
{
    bool Drain(QueueNode14243d220* queue, void* context, size_t limit);

    Handler14243d220* handler;   // 00
};

bool Drainer14243d220::Drain(QueueNode14243d220* queue, void* context, size_t limit)
{
    while (queue->next != queue) {
        if (handler->Process(queue->next, context, 0) >= limit)
            return true;
    }
    return false;
}
}   // namespace f4m_14243d220

// @f4 0x14243d290
namespace f4m_14243d290 {
namespace Scaleform
{
class AllocAddr;

namespace Render
{
class MeshBase;
class MeshCacheItem;

class MeshCache
{
public:
    virtual ~MeshCache();
    virtual void ClearCache();
    virtual void EndFrame();
    virtual void BeginFrame();
    virtual void LockBuffers();
    virtual void UnlockBuffers();
    virtual void GetStats();
    virtual bool SetParams();
    virtual size_t Evict(MeshCacheItem* item, AllocAddr* allocator = 0, MeshBase* skipMesh = 0);
};

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        MeshCacheItem* first;
        MeshCacheItem* last;
        size_t Size;

        MeshCacheItem* GetFirst() const { return first; }
        bool IsNull(const MeshCacheItem* item) const { return item == reinterpret_cast<const MeshCacheItem*>(this); }
    };

    bool EvictLRUTillLimit(ListSlot& slot, AllocAddr& allocator, size_t size, size_t limit);

    MeshCache* pCache;
};

// src: PC_PDB_2019 0x14243d290
bool MeshCacheListSet::EvictLRUTillLimit(ListSlot& slot, AllocAddr& allocator, size_t size, size_t limit)
{
    MeshCacheItem* item = slot.GetFirst();
    while (!slot.IsNull(item) && (slot.Size > limit))
    {
        if (pCache->Evict(item, &allocator) >= size)
            return true;
        item = slot.GetFirst();
    }
    return false;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14243d290

// @f4 0x14243d310
namespace f4m_14243d310 {
namespace Scaleform { namespace Render {

enum FenceType { Fence_Vertex };

class FenceImpl {
public:
    bool IsPending(FenceType type) const;
    void WaitFence(FenceType type) const;
};

struct FenceHolder {
    FenceImpl* impl;
    char pad[2];
    bool valid;
};

struct ListNode {
    void* pad0;
    ListNode* next;
    char pad1[0x40];
    FenceHolder* fence;
};

struct Processor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Process(ListNode* node, void* arg, int flags);
};

struct Owner_14243d310 {
    Processor* processor;
    char pad[0x78];
    void* listRootPrev;
    ListNode* first;
};

}}

using namespace Scaleform::Render;

bool FUN_14243d310(Owner_14243d310* self, void* arg, bool waitForFence)
{
    ListNode* root = (ListNode*)&self->listRootPrev;
    ListNode* node = root->next;
    while (node != root) {
        ListNode* next = node->next;
        if (waitForFence && node->fence && node->fence->valid && node->fence->impl
            && node->fence->impl->IsPending(Fence_Vertex)) {
            if (node->fence->valid && node->fence->impl)
                node->fence->impl->WaitFence(Fence_Vertex);
        }
        self->processor->Process(node, arg, 0);
        node = next;
    }
    return false;
}
}   // namespace f4m_14243d310

// @f4 0x14243d3c0
namespace f4m_14243d3c0 {
namespace Scaleform { namespace Render {
class MeshCacheItem;
class MeshBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    unsigned VertexCount;   // 44
    unsigned IndexCount;    // 48
};
template <class T, int N>
class ArrayReserveLH_Mov {
public:
    unsigned __int64 GetSize() const { return Size; }
    T* GetData() { return Size > N ? pHeapData : StaticData; }
    unsigned __int64 Size;   // 00
    union {
        T* pHeapData;
        T StaticData[N];
    };
};
class Mesh : public MeshBase {
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    ArrayReserveLH_Mov<MeshCacheItem*, 2> CacheItems;   // a0
};
class MeshCacheItem {
public:
    static MeshCacheItem* FindMeshSourceBatch(Mesh* pmesh, unsigned* pprevVertexCount, unsigned* pprevIndexCount, MeshCacheItem* pskipBatch);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    unsigned MeshCount;      // 34
    MeshBase** pMeshes;      // 38
};
}}

using namespace Scaleform::Render;

// src: PC_PDB_2019 0x14243d3c0
MeshCacheItem* MeshCacheItem::FindMeshSourceBatch(Mesh* pmesh, unsigned* pprevVertexCount, unsigned* pprevIndexCount, MeshCacheItem* pskipBatch) {
    MeshCacheItem* pbatch = 0;
    MeshCacheItem** items = pmesh->CacheItems.GetData();
    for (unsigned i = 0; i < pmesh->CacheItems.GetSize(); i++) {
        if (items[i] && items[i] != pskipBatch) {
            pbatch = items[i];
            break;
        }
    }
    *pprevVertexCount = 0;
    *pprevIndexCount = 0;
    for (unsigned j = 0; j < pbatch->MeshCount; j++) {
        MeshBase* pm = pbatch->pMeshes[j];
        if (pmesh == pm)
            break;
        *pprevVertexCount += pm->VertexCount;
        *pprevIndexCount += pm->IndexCount;
    }
    return pbatch;
}
}   // namespace f4m_14243d3c0

// @f4 0x14243d470
namespace f4m_14243d470 {
// src: PC_PDB_2019 0x14243d470 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142f1b3c8[];

uint8_t* FUN_14243d470(uint8_t* self, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4, uint8_t* a5, bool a6)
{
    uint64_t l68[12];
    uint64_t t0;
    uint32_t t1;
    *(uint64_t*)((uint8_t*)l68 + 0x8) = (uint64_t)self;
    t0 = *(uint64_t*)(a2 + 0x58);
    *(uint64_t*)((uint8_t*)l68) = (uint64_t)DAT_142f1b3c8;
    *(uint8_t*)((uint8_t*)l68 + 0x10) = (uint8_t)(uint8_t)a6;
    *(uint64_t*)((uint8_t*)l68 + 0x18) = (uint64_t)a2;
    *(uint64_t*)((uint8_t*)l68 + 0x28) = (uint64_t)a4;
    *(uint64_t*)((uint8_t*)l68 + 0x20) = (uint64_t)a3;
    t1 = *(uint32_t*)(a2 + 0x98);
    *(uint64_t*)((uint8_t*)l68 + 0x30) = (uint64_t)a5;
    *(uint32_t*)((uint8_t*)l68 + 0x38) = 6;
    *(__m128i*)((uint8_t*)l68 + 0x40) = _mm_setzero_si128();
    *(uint64_t*)((uint8_t*)l68 + 0x50) = (uint64_t)0;
    ((void (*)(uint64_t, uint8_t*, uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x18))(t0, a2, ((uint8_t*)l68), t1);
    *(uint32_t*)(a1) = *(uint32_t*)((uint8_t*)l68 + 0x38);
    return a1;
}
}   // namespace f4m_14243d470

// @f4 0x14243d500
namespace f4m_14243d500 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.cpp, MeshCache::StagingBufferPrep::GenerateMeshes
// src: PC_PDB_2019 0x14243d500

extern const void* const DAT_142f1b3c8[];

namespace Scaleform { namespace Render {

typedef size_t UPInt;
class MeshCacheItem;
struct VertexFormat;
class Mesh;

class MeshStagingBuffer
{
public:
    bool IsCached(Mesh* pmesh);
    void PinMesh(Mesh* pmesh);
    char pad[8];
    UPInt TotalPinnedSize;
};

class MeshCache
{
public:
    char pad[0x70];
    MeshStagingBuffer StagingBuffer;
};

struct MeshResult
{
    enum ResultType { Fail_General = 0x6 };
    MeshResult(ResultType val) : Value(val) { }
    ResultType Value;
};

struct MeshVertexOutput
{
    const void* const* vtable;
    MeshCache* pCache;
    bool WaitForCache;
    Mesh* pMesh;
    const VertexFormat* pSourceFormat;
    const VertexFormat* pSingleFormat;
    const VertexFormat* pBatchFormat;
    MeshResult Result;
    unsigned char* pVertexDataStart;
    unsigned short* pIndexDataStart;
    MeshCacheItem* BatchData;

    MeshVertexOutput(Mesh* mesh, MeshCache* cache, const VertexFormat* sourceFormat,
                     const VertexFormat* singleFormat, const VertexFormat* batchFormat,
                     bool waitForCache)
        : vtable(DAT_142f1b3c8), pCache(cache), WaitForCache(waitForCache), pMesh(mesh),
          pSourceFormat(sourceFormat), pSingleFormat(singleFormat), pBatchFormat(batchFormat),
          Result(MeshResult::Fail_General), pVertexDataStart(0), pIndexDataStart(0), BatchData(0)
    {
    }
    const MeshResult& GetResult() const { return Result; }
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void v01();
    virtual void v02();
    virtual void GetData(Mesh* mesh, MeshVertexOutput* out, unsigned flags);
};

class Mesh
{
public:
    char pad0[0x28];
    UPInt StagingBufferSize;
    char pad1[0x40 - 0x30];
    unsigned PinCount;
    char pad2[0x58 - 0x44];
    MeshProvider* pProvider;
    char pad3[0x98 - 0x60];
    unsigned MeshGenFlags;
    unsigned pad4;
    struct
    {
        UPInt Size;
        MeshCacheItem* Items[1];
        UPInt GetSize() const { return Size; }
        MeshCacheItem* operator[](UPInt i) const { return Items[i]; }
    } CacheItems;
    MeshProvider* GetProvider() const { return pProvider; }
    unsigned GetMeshGenFlags() const { return MeshGenFlags; }
};

struct MeshContent
{
    Mesh** pMeshes;
    UPInt Size;
    UPInt Stride;
    unsigned HashKey;
    unsigned GetMeshCount() const { return (unsigned)Size; }
    Mesh* operator[](unsigned i) const { return *(Mesh**)((char*)pMeshes + Stride * i); }
};

inline bool MeshStagingBuffer::IsCached(Mesh* pmesh) { return pmesh->StagingBufferSize != 0; }
inline void MeshStagingBuffer::PinMesh(Mesh* pmesh)
{
    if (!pmesh->PinCount)
        TotalPinnedSize += pmesh->StagingBufferSize;
    pmesh->PinCount++;
}

class StagingBufferPrep
{
public:
    void GenerateMeshes(MeshCacheItem* skipBatch);

    MeshCache* pCache;
    MeshContent& MC;
    bool CanCopyData;
    bool PinMeshes;
    const VertexFormat* pVertexFormat;
    bool PinnedFlagArray[256];

    MeshResult GenerateMesh(Mesh* mesh)
    {
        MeshVertexOutput out(mesh, pCache, pVertexFormat, 0, 0, false);
        mesh->GetProvider()->GetData(mesh, &out, mesh->GetMeshGenFlags());
        return out.GetResult();
    }
};

void StagingBufferPrep::GenerateMeshes(MeshCacheItem* skipBatch)
{
    unsigned imesh;
    const unsigned meshCount = MC.GetMeshCount();
    MeshStagingBuffer& sbuffer = pCache->StagingBuffer;

    if (CanCopyData)
    {
        for (imesh = 0; imesh < meshCount; imesh++)
        {
            Mesh* pmesh = MC[imesh];

            if (!PinnedFlagArray[imesh] && (pmesh->CacheItems.GetSize() == 0 ||
                (pmesh->CacheItems.GetSize() == 1 && pmesh->CacheItems[0] == skipBatch)))
            {
                if (!sbuffer.IsCached(pmesh))
                {
                    MeshResult mr = GenerateMesh(pmesh);
                }
                if (PinMeshes || pmesh->PinCount == 0)
                    sbuffer.PinMesh(pmesh);
            }
        }
    }
    else
    {
        for (imesh = 0; imesh < meshCount; imesh++)
        {
            if (!PinnedFlagArray[imesh])
            {
                Mesh* pmesh = MC[imesh];
                if (!sbuffer.IsCached(pmesh))
                {
                    MeshResult mr = GenerateMesh(pmesh);
                }
                if (PinMeshes || pmesh->PinCount == 0)
                    sbuffer.PinMesh(pmesh);
            }
        }
    }

    PinMeshes = false;
}

}}
}   // namespace f4m_14243d500

// @f4 0x14243d780
namespace f4m_14243d780 {
struct Data
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

uint32_t FUN_14243d780(void* object, const Data* data)
{
    switch (data->unknown018)
    {
    case 1:
        return 4;
    case 2:
        return 3;
    case 3:
        return 2;
    case 4:
        return 1;
    }
    return 0;
}
}   // namespace f4m_14243d780

// @f4 0x14243d7b0
namespace f4m_14243d7b0 {
__int64 FUN_14243d7b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14243d7b0

// @f4 0x14243d7c0
namespace f4m_14243d7c0 {
struct Object_14243d7c0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14243d7c0(const Object_14243d7c0* object)
{
    return object->value;
}
}   // namespace f4m_14243d7c0

// @f4 0x14243d7d0
namespace f4m_14243d7d0 {
struct Record_14243d7d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int FUN_14243d7d0(const Record_14243d7d0* record)
{
    return record->unk18;
}
}   // namespace f4m_14243d7d0

// @f4 0x14243d7e0
namespace f4m_14243d7e0 {
// Reports that no special handling is requested.
int FUN_14243d7e0()
{
    return 0;
}
}   // namespace f4m_14243d7e0

// @f4 0x14243d7f0
namespace f4m_14243d7f0 {
struct Record_14243d7f0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_14243d7f0(const Record_14243d7f0* record)
{
    return record->unk30;
}
}   // namespace f4m_14243d7f0

// @f4 0x14243d800
namespace f4m_14243d800 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_14243d800(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_14243d800

// @f4 0x14243d810
namespace f4m_14243d810 {
// Does nothing (an empty override or callback).
void FUN_14243d810()
{
}
}   // namespace f4m_14243d810

// @f4 0x14243d820
namespace f4m_14243d820 {
struct Object;
struct Type1_10;
class Type2_0;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7(Object*);
};



void FUN_14243d820(Object* apThis)
{
	apThis->p10->p0->V7(apThis);
}
}   // namespace f4m_14243d820

// @f4 0x14243d840
namespace f4m_14243d840 {
// Scaleform::Render::MeshStagingBuffer::Initialize  // src: PDB 1.10.155
// FUN_14243dd10 is MeshStagingBuffer::Reset.  // src: PDB 1.10.155

extern "C" void FUN_14243dd10(void* self);

struct MemoryHeapVtable
{
    void* slots[10];
    unsigned char* (*Alloc_2)(void* self, unsigned __int64 size, int flags);
};

struct MemoryHeap
{
    MemoryHeapVtable* vtable;
};

struct MeshStagingBuffer
{
    unsigned char* pBuffer;            // 0x00
    unsigned __int64 BufferSize;       // 0x08
    unsigned __int64 TotalPinnedSize;  // 0x10
    unsigned __int64 PinSizeLimit;     // 0x18
};

bool FUN_14243d840(MeshStagingBuffer* self, MemoryHeap* pheap, unsigned __int64 size)
{
    if (self->pBuffer != nullptr && size != self->BufferSize)
        FUN_14243dd10(self);

    unsigned char* buffer = pheap->vtable->Alloc_2(pheap, size, 0);
    self->pBuffer = buffer;
    if (buffer == nullptr)
        return false;

    self->BufferSize = size;
    self->PinSizeLimit = size >> 1;
    self->TotalPinnedSize = 0;
    return true;
}
}   // namespace f4m_14243d840

// @f4 0x14243d940
namespace f4m_14243d940 {
// Always false (a trivial override).
bool FUN_14243d940()
{
    return false;
}
}   // namespace f4m_14243d940

// @f4 0x14243d950
namespace f4m_14243d950 {
struct Object;
struct Type1_10;
class Type2_0;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
};

struct Type1_10
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(Object*, unsigned int, unsigned __int64);
};



void FUN_14243d950(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->p10->p0->V8(apThis, 0, auiArg1);
}
}   // namespace f4m_14243d950

// @f4 0x14243d970
namespace f4m_14243d970 {
struct Obj {
    void* m_value;
};

void FUN_14243d970(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14243d970

// @f4 0x14243d980
namespace f4m_14243d980 {
struct FUN_14243d980_Item
{
    uint8_t  unk00[0x28];
    uint64_t size;  // 0x28
    uint8_t  unk30[0x10];
    uint32_t count; // 0x40
};

// Reasoned: counts an item, adding its size to the total the first time.
struct FUN_14243d980_Total
{
    void FUN_14243d980(FUN_14243d980_Item* item);

    uint8_t  unk00[0x10];
    uint64_t total; // 0x10
};

void FUN_14243d980_Total::FUN_14243d980(FUN_14243d980_Item* item)
{
    if (item->count == 0)
        total += item->size;
    ++item->count;
}
}   // namespace f4m_14243d980

// @f4 0x14243d9a0
namespace f4m_14243d9a0 {
// src: PC_PDB_2019 0x14243d9a0
// Scaleform::Render::MeshCache::PrepareComplexMesh

extern const void* DAT_142f1b3f0;  // ComplexMeshVertexOutput vtable

struct MeshCacheItem;
struct ComplexMesh;

struct MeshCache;

struct VertexOutput
{
    const void* const* vtable;
    ComplexMesh*       mesh;
    MeshCache*         cache;
    void*              fillData;
    bool               waitForCache;
    void*              reserved;
    int32_t            status;
    void*              resultMesh;
    void*              resultBatch;

    VertexOutput(MeshCache* ownerCache, ComplexMesh* sourceMesh, void* sourceFill, bool wait)
        : mesh(sourceMesh), cache(ownerCache), fillData(sourceFill), waitForCache(wait)
    {
        vtable = &DAT_142f1b3f0;
        status = 4;
    }
};

struct MeshProvider
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void GetData(ComplexMesh* mesh, VertexOutput* output, uint32_t meshGenFlags);
};

struct FillDataHolder
{
    void* reserved0;
    void* reserved1;
    void* fillData;
};

struct ComplexMesh
{
    uint8_t         header[0x58];
    MeshProvider*   provider;
    uint8_t         pad60[0x98 - 0x60];
    uint32_t        meshGenFlags;
    uint8_t         pad9c[0xb0 - 0x9c];
    FillDataHolder* fillDataHolder;
    MeshCacheItem*  cacheItem;
    bool            hasFailed;
};

struct MeshCache
{
    void FUN_14243b0d0(int listType, MeshCacheItem* item);
    bool FUN_14243d9a0(ComplexMesh* mesh, bool waitForCache);
};

bool MeshCache::FUN_14243d9a0(ComplexMesh* mesh, bool waitForCache)
{
    if (mesh && !mesh->hasFailed)
    {
        if (!mesh->cacheItem)
        {
            VertexOutput output(this, mesh, mesh->fillDataHolder->fillData, waitForCache);
            mesh->provider->GetData(mesh, &output, mesh->meshGenFlags);
            if (output.status == 0)
                return false;
            if (output.status != 3)
                return true;
        }
        if (mesh->cacheItem)
            FUN_14243b0d0(1, mesh->cacheItem);
    }
    return true;
}
}   // namespace f4m_14243d9a0

// @f4 0x14243dad0
namespace f4m_14243dad0 {
// src: PC_PDB_2019 0x14243dad0
namespace Scaleform {
namespace Render {

enum MeshCacheListType {
    MCL_Free = 0
};

struct MeshCache;

struct MeshCacheItem {
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    unsigned long long unk10;
    int ListType;
};

class MeshCacheListSet {
public:
    struct ListSlot {
        MeshCacheItem* pPrev;
        MeshCacheItem* pNext;
        unsigned long long Size;
    };

    void PushListToFront(MeshCacheListType to, MeshCacheListType from);

    MeshCache* pCache;
    ListSlot Slots[6];
};

void MeshCacheListSet::PushListToFront(MeshCacheListType to, MeshCacheListType from)
{
    ListSlot* src = &Slots[from];
    MeshCacheItem* root = reinterpret_cast<MeshCacheItem*>(src);
    for (MeshCacheItem* p = src->pNext; p != root; p = p->pNext)
        p->ListType = to;
    ListSlot* dst = &Slots[to];
    MeshCacheItem* first = src->pNext;
    if (first != root) {
        MeshCacheItem* last = src->pPrev;
        src->pNext = root;
        src->pPrev = root;
        last->pNext = dst->pNext;
        first->pPrev = reinterpret_cast<MeshCacheItem*>(dst);
        dst->pNext->pPrev = last;
        dst->pNext = first;
    }
    Slots[to].Size += src->Size;
    src->Size = 0;
}

}
}
}   // namespace f4m_14243dad0

// @f4 0x14243db50
namespace f4m_14243db50 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t count);

namespace Scaleform {
namespace Render {

class MeshCacheItem;

class SysHeapLike {
public:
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
    virtual void Free(void* p);
};

extern SysHeapLike* DAT_146577eb0;

template <class T, uint32_t N>
class ArrayReserveLH_Mov {
public:
    void Remove(T const& val);

    uint64_t Size;
    union {
        T Data[N];
        T* pData;
    };
};

}
}

// src: PC_PDB_2019 0x14243db50
void Scaleform::Render::ArrayReserveLH_Mov<Scaleform::Render::MeshCacheItem*, 2>::Remove(Scaleform::Render::MeshCacheItem* const& val)
{
    uint64_t count = this->Size;
    Scaleform::Render::MeshCacheItem** data = count > 2 ? this->pData : this->Data;
    uint64_t index = 0;
    if (count != 0) {
        Scaleform::Render::MeshCacheItem* const value = val;
        do {
            if (data[index] == value) {
                Scaleform::Render::MeshCacheItem** current = count > 2 ? this->pData : this->Data;
                FUN_142936d6e(current + index, current + index + 1, (count - index) * sizeof(Scaleform::Render::MeshCacheItem*) - sizeof(Scaleform::Render::MeshCacheItem*));
                --this->Size;
                if (this->Size == 2) {
                    Scaleform::Render::MeshCacheItem** oldData = this->pData;
                    Scaleform::Render::MeshCacheItem** dst = this->Data;
                    dst[0] = oldData[0];
                    dst[1] = oldData[1];
                    DAT_146577eb0->Free(oldData);
                }
                return;
            }
            ++index;
        } while (index < count);
    }
}
}   // namespace f4m_14243db50

// @f4 0x14243dc00
namespace f4m_14243dc00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    unsigned __int64 m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object5* __restrict DAT_146577eb0;
void FUN_142936d6e(Object3*, void*, unsigned __int64);

void FUN_14243dc00(Object* apArg1, unsigned __int64 apArg2)
{
    void* value2;
    Object2* value3;
    if ((unsigned __int64)((unsigned __int64)apArg1->m0) > 2) {
        Object2* sub = (Object2*)&apArg1->m8;
        value2 = sub->m0;
        value3 = sub;
    } else {
        value2 = &apArg1->m8;
    }
    value3 = (Object2*)&apArg1->m8;
    Object3* sub2 = (Object3*)((uint8_t*)value2 + apArg2 * 8);
    FUN_142936d6e(sub2, &sub2->m8, (apArg1->m0 - apArg2) * 8 - 8);
    --(*(__int64*)&apArg1->m0);
    if ((unsigned __int64)(*(void**)&apArg1->m0) == 2)
    {
        Object4* value5 = value3->m0;
        value3->m0 = (Object4*)value3->m0->m0;
        value3->m8 = value5->m8;
        DAT_146577eb0->vf12(value5);
        return;
    }
}
}   // namespace f4m_14243dc00

// @f4 0x14243dcb0
namespace f4m_14243dcb0 {
struct Subscription;
struct SubscriptionSource;

struct SubscriptionList
{
    size_t count;
    union
    {
        Subscription* inlineEntries[2];
        Subscription** heapEntries;
    };
};

struct SubscriptionOwner
{
    virtual ~SubscriptionOwner();
    virtual void OnSubscribe(SubscriptionSource* source);
    virtual void OnActivate(SubscriptionSource* source);
    virtual void OnDeactivate(SubscriptionSource* source);
    virtual void OnEmpty(SubscriptionSource* source);
};

void FUN_14243db50(SubscriptionList* list, Subscription* const& subscription);

struct SubscriptionSource
{
    uint8_t sourceHeader[0x28];
    SubscriptionList activeSubscriptions;
    uint8_t ownerData[0x18];
    SubscriptionOwner* owner;
    uint8_t sourceData[0x40];
    SubscriptionList pendingSubscriptions;

    void FUN_14243dcb0(Subscription* subscription);
};

void SubscriptionSource::FUN_14243dcb0(Subscription* subscription)
{
    FUN_14243db50(&pendingSubscriptions, subscription);
    if (!pendingSubscriptions.count && !activeSubscriptions.count && owner)
        owner->OnEmpty(this);
}
}   // namespace f4m_14243dcb0

// @f4 0x14243dd10
namespace f4m_14243dd10 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.cpp, MeshStagingBuffer::Reset
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_List.h (ListNode, List), Src/Kernel/SF_Memory.h (SF_FREE)
// src: PC_PDB_2019 0x14243dd10

namespace Scaleform {

typedef uint8_t UByte;
typedef uint64_t UPInt;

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

    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return (const ValueType*)Root.pNext; }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }

    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }

private:
    ListNode<B> Root;
};

class MeshStagingNode : public ListNode<MeshStagingNode>
{
public:
    virtual ~MeshStagingNode();
    virtual void OnStagingNodeEvict();
    UPInt Pad18;
    UPInt StagingBufferOffset;
    UPInt StagingBufferIndexOffset;
};

class GlobalHeapStub
{
public:
    virtual ~GlobalHeapStub();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* p);
};

extern GlobalHeapStub* DAT_146577eb0;

class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode> MeshList;
public:
    void    Reset();
};

void MeshStagingBuffer::Reset()
{
    if (!pBuffer)
        return;

    while (!MeshList.IsEmpty())
    {
        MeshStagingNode *p = MeshList.GetFirst();
        p->StagingBufferOffset      = 0;
        p->StagingBufferIndexOffset = 0;
        p->RemoveNode();
        p->OnStagingNodeEvict();
    }

    DAT_146577eb0->Free(pBuffer);
    pBuffer    = 0;
    BufferSize = 0;
    TotalPinnedSize = 0;
}

} // Scaleform
}   // namespace f4m_14243dd10

// @f4 0x14243ddd0
namespace f4m_14243ddd0 {
struct MeshGroup {
    uint8_t unk00[0x18];
    uint32_t firstIndex;
    uint8_t unk1c[0x1c];
};

struct MeshData {
    uint8_t unk00[0xf0];
    MeshGroup* groups;
};

struct DynamicMesh {
    void FUN_14243ddd0(uint32_t group, uint32_t offset, const uint16_t* indices, uint32_t count);

    uint64_t unk00;
    MeshData* data;
    uint8_t unk10[0x20];
    uint32_t mode;
    uint32_t unk34;
    uint64_t unk38;
    uint16_t* indices;
};

// Copies indices into the group's slice of the index buffer.
void DynamicMesh::FUN_14243ddd0(uint32_t group, uint32_t offset, const uint16_t* source, uint32_t count) {
    if (mode == 3) {
        uint16_t* target = indices + (static_cast<size_t>(data->groups[group].firstIndex) + offset);
        memcpy(target, source, static_cast<size_t>(count) * sizeof(uint16_t));
    }
}
}   // namespace f4m_14243ddd0

// @f4 0x14243de10
namespace f4m_14243de10 {
class DispatchInterface14243de10_75 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t, uint64_t, uint64_t) = 0;
};
uint64_t FUN_142936d44(uint64_t, uint64_t, uint64_t, uint32_t);

void FUN_14243de10(uint64_t arg1, uint32_t arg2, uint32_t arg3, uint64_t arg4, uint32_t arg5)
{
    if (!(arg2 != 0)) {
        const uint32_t value91 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        if (!(static_cast<int32_t>(value91) > static_cast<int32_t>(1))) {
            const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
            if (!((value241 & 1) != 0)) {
                const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value301 + 0x68);
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value341 + 0x38);
                FUN_142936d44((value431 + value501) + (static_cast<uint64_t>(arg3) * 2), arg4, (static_cast<uint64_t>(arg5) + static_cast<uint64_t>(arg5)), arg3);
            } else {
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value751);
                const uint64_t value861 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
                const uint64_t value951 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                reinterpret_cast<DispatchInterface14243de10_75*>(value751)->Invoke(value861, value791, arg3, arg4, arg5, value951, value711);
            }
        }
    }
}
}   // namespace f4m_14243de10

// @f4 0x14243de90
namespace f4m_14243de90 {
uint64_t FUN_142936d44(uint64_t, uint64_t, uint64_t);

uint8_t FUN_14243de90(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    FUN_142936d44(arg8 + (arg4 * 2), arg5, (static_cast<uint64_t>(static_cast<uint32_t>(arg6)) + static_cast<uint64_t>(static_cast<uint32_t>(arg6))));
    return 1;
}
}   // namespace f4m_14243de90

// @f4 0x14243dec0
namespace f4m_14243dec0 {
uint64_t FUN_14233eb00(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint8_t FUN_14243dec0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg7);
    FUN_14233eb00(arg3, arg5, arg7, ((arg4 * static_cast<uint64_t>(value1)) + arg8), static_cast<uint32_t>(arg6), 0);
    return 1;
}
}   // namespace f4m_14243dec0

// @f4 0x14243df00
namespace f4m_14243df00 {
struct Node_14243df00 {
    Node_14243df00* next;
    Node_14243df00* prev;
};

struct List_14243df00 {
    Node_14243df00* head;
    Node_14243df00* tail;
    Node_14243df00* unk10;
};

extern "C" void FUN_14243df00(List_14243df00* self, Node_14243df00* node)
{
    if (self->unk10 != nullptr) {
        Node_14243df00* head = self->head;
        Node_14243df00* tail = self->tail;
        head->prev = tail;
        Node_14243df00* tail2 = self->tail;
        Node_14243df00* head2 = self->head;
        tail2->next = head2;
        self->head = reinterpret_cast<Node_14243df00*>(0xFFFFFFFFFFFFFFFFULL);
        self->tail = reinterpret_cast<Node_14243df00*>(0xFFFFFFFFFFFFFFFFULL);
    }
    self->unk10 = node;
    if (node != nullptr) {
        Node_14243df00* link = reinterpret_cast<Node_14243df00*>(reinterpret_cast<uint8_t*>(node) + 0x20);
        self->tail = link->prev;
        self->head = link;
        link->prev->next = reinterpret_cast<Node_14243df00*>(self);
        link->prev = reinterpret_cast<Node_14243df00*>(self);
    }
}
}   // namespace f4m_14243df00

// @f4 0x14243df60
namespace f4m_14243df60 {
class DispatchInterface14243df60_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14243df60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value1 == arg2) {
        return;
    }
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
        if (arg2 == 0) {
            return;
        }
        *reinterpret_cast<uint64_t*>(arg2) = arg1;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface14243df60_35*>(arg1)->Invoke();
        if (static_cast<uint8_t>(callResult1) == 0) {
            return;
        }
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint32_t*>(value6 + 0x10) = (*reinterpret_cast<const uint32_t*>(value6 + 0x10) | 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xfffffffeu);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value3) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14243df60_35*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(value9 + 0x10) = (*reinterpret_cast<const uint32_t*>(value9 + 0x10) | 1);
    return;
}
}   // namespace f4m_14243df60

// @f4 0x14243dfb0
namespace f4m_14243dfb0 {
struct Value_14243dfb0 {
    uint32_t factor;                    
};

struct Object_14243dfb0 {
    char unk00[0x08];                   
    Value_14243dfb0* value;             
    char unk10[0x10];                   
    uint64_t addend;                    
    char unk28[0x10];                   
};

struct Item_14243dfb0 {
    char unk00[0x08];                   
    void* target;                       
    char unk10[0x10];                   
};

struct Outer_14243dfb0 {
    char unk00[0xf0];                   
    Object_14243dfb0* entries;           
};

struct Context_14243dfb0 {
    char unk00[0x08];                   
    Outer_14243dfb0* outer;             
    char unk10[0x18];                   
    Item_14243dfb0* items;              
    uint32_t mode;                      
    char unk34[0x04];                   
    uint64_t baseOffset;                
};

void FUN_14233eb00(void* target, void* tag, Value_14243dfb0* value, uint64_t computed, uint32_t flag, uint64_t extra);

void FUN_14243dfb0(Context_14243dfb0* context, uint32_t index, uint32_t multiplier, void* tag, uint32_t flag)
{
    if (context->mode != 3)
        return;

    Item_14243dfb0* item = &context->items[index];
    Outer_14243dfb0* outer = context->outer;
    Object_14243dfb0* entry = &outer->entries[index];
    Value_14243dfb0* value = entry->value;

    uint64_t computed = (uint64_t)(multiplier * value->factor) + entry->addend + context->baseOffset;

    FUN_14233eb00(item->target, tag, value, computed, flag, 0);
}
}   // namespace f4m_14243dfb0
