// src/f4staging/f4blk_142330000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>

// @f4 0x142338010
namespace f4m_142338010 {
extern "C" void FUN_142337c90(void* self, uint32_t a, uint32_t b, void* c, void* d, void* e);

extern "C" void FUN_142338010(void* self, void* rdx, uint32_t r8d, uint32_t r9d, void* stack60, void* stack68)
{
    FUN_142337c90(rdx, r8d, r9d, stack60, stack68, self);
}
}   // namespace f4m_142338010

// @f4 0x142338050
namespace f4m_142338050 {
extern "C" void FUN_142337e00(void* self, uint32_t a, uint32_t b, void* c, void* d, void* e);

extern "C" void FUN_142338050(void* self, void* rdx, uint32_t r8d, uint32_t r9d, void* stack60, void* stack68)
{
    FUN_142337e00(rdx, r8d, r9d, stack60, stack68, self);
}
}   // namespace f4m_142338050

// @f4 0x142338090
namespace f4m_142338090 {
uint64_t FUN_14243efa0(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface142338090_5e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void FUN_142338090(uint64_t arg1, uint64_t arg2, uint8_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    FUN_14243efa0((arg1 + 0x20), (value2 << 0x18), ((value1 + 15) >> 4), arg4);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x40) - value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(value7 + (value6 * 8)) = 0;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(arg3)) == 0)) {
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface142338090_5e*>(arg2)->Invoke(1);
        return;
    }
    return;
}
}   // namespace f4m_142338090

// @f4 0x142338100
namespace f4m_142338100 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name)
class AllocAddr {
public:
    void RemoveSegment(UPInt addr, UPInt size);

    char pad00[0x18];
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// src: Scaleform SDK (class shape): a local-heap array.  Reasoned layout.
template <class T, int SID, class SizePolicy>
class ArrayLH {
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

namespace Render {

    class MeshBuffer {
    public:
        enum AllocType { AT_None, AT_Reserve, AT_Chunk };
        // Buffers are addressed in 16-byte units; each buffer's index is the high part of its address.
        enum { AddressShift = 24, GranularityShift = 4 };

        virtual ~MeshBuffer();

        AllocType GetType() const { return Type; }
        UPInt GetSize() const { return Size; }
        UPInt GetIndex() const { return Index; }

        char pad08[0x1c - 0x08];
        AllocType Type;  // 1C
        UPInt Size;      // 20
        char pad28[0x30 - 0x28];
        UPInt Index;     // 30
    };

    namespace D3D1x {

        class MeshBuffer : public Render::MeshBuffer {
        public:
            virtual ~MeshBuffer();
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class MeshBufferSet {
        public:
            virtual ~MeshBufferSet();

            void DestroyBuffers(Render::MeshBuffer::AllocType type);

            void DestroyBuffer(MeshBuffer* pbuffer)
            {
                Allocator.RemoveSegment(pbuffer->GetIndex() << Render::MeshBuffer::AddressShift,
                                        (pbuffer->GetSize() + 15) >> Render::MeshBuffer::GranularityShift);
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
                delete pbuffer;
            }

            ArrayLH<MeshBuffer*, 2, ArrayDefaultPolicy> Buffers;  // 08
            AllocAddr Allocator;                                  // 20
            UPInt Granularity;                                    // 38
            UPInt TotalSize;                                      // 40
        };

        // src: PC_PDB_2019 0x142338100
        void MeshBufferSet::DestroyBuffers(Render::MeshBuffer::AllocType type)
        {
            for (UPInt i = 0; i < Buffers.GetSize(); i++) {
                if (Buffers[i] && ((type == Render::MeshBuffer::AT_None) || (Buffers[i]->GetType() == type)))
                    DestroyBuffer(Buffers[i]);
            }
        }

    }  // namespace D3D1x
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142338100

// @f4 0x1423381d0
namespace f4m_1423381d0 {
class Arg1;
struct Object;

class Arg1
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
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned int V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x10];
	unsigned __int64 u40;
	Member48_Object k48;
};



unsigned char FUN_1423381d0(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V14(apThis->u40, 0, 5, 0, &apThis->k48);
	if ((int)((unsigned int)r0) >= 0)
	{
	unsigned __int64 v0 = *(unsigned __int64*)&apThis->k48;
	apThis->u28 = v0;
	return 1;
	}
	return 0;
}
}   // namespace f4m_1423381d0

// @f4 0x142338230
namespace f4m_142338230 {
class Arg1;
struct Object;

class Arg1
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
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned int V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x10];
	unsigned __int64 u40;
	Member48_Object k48;
};



unsigned char FUN_142338230(Object* apThis, Arg1* apArg1)
{
	unsigned int r0 = apArg1->V14(apThis->u40, 0, 5, 0, &apThis->k48);
	if ((int)((unsigned int)r0) >= 0)
	{
	unsigned __int64 v0 = *(unsigned __int64*)&apThis->k48;
	apThis->u28 = v0;
	return 1;
	}
	return 0;
}
}   // namespace f4m_142338230

// @f4 0x142338290
namespace f4m_142338290 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap;

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pNext = pPrev = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        const T* GetListRoot() const { return static_cast<const T*>(&Root); }
        T* GetListRoot() { return static_cast<T*>(&Root); }
        T* GetLast() { return Root.pPrev; }
        bool IsEmpty() const { return Root.pNext == GetListRoot(); }
        void PushBack(T* pnew)
        {
            pnew->pPrev = Root.pPrev;
            pnew->pNext = (T*)((char*)&Root - 8);
            Root.pPrev->pNext = pnew;
            Root.pPrev = pnew;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum BufferType
            {
                Buffer_Vertex,
                Buffer_Index
            };

            virtual ~MeshBuffer();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual BufferType GetBufferType() const;

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            int Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        enum MeshCacheListType
        {
            MCL_Uncached,
            MCL_InFlight,
            MCL_PrevFrame,
            MCL_ThisFrame,
            MCL_LRUTail,
            MCL_PendingFree,
            MCL_ItemCount
        };

        class MeshCacheListSet
        {
        public:
            struct ListSlot
            {
                List<void> Items;
                UPInt Size;
            };

            void EndFrame();
            bool EvictPendingFree(AllocAddr& allocator, bool all = false);
            UPInt GetSlotSize(MeshCacheListType type) const { return Slots[type].Size; }
            ListSlot* GetSlots() { return Slots; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        class MeshBufferSet
        {
        public:
            virtual ~MeshBufferSet();

            AllocAddr& GetAllocator() { return Allocator; }
            UPInt GetTotalSize() const { return TotalSize; }

            void Free(MeshBuffer* pbuffer)
            {
                Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
            }

            ArrayLH<MeshBuffer*> Buffers;
            AllocAddr Allocator;
            UPInt TotalSize;
        };

        namespace D3D1x
        {
            class MeshBuffer : public Render::MeshBuffer
            {
            };

            template <class Buffer>
            class MeshBufferSetImpl : public MeshBufferSet
            {
            };

            class VertexBuffer : public D3D1x::MeshBuffer
            {
            };

            class IndexBuffer : public D3D1x::MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void EndFrame();

                UPInt getTotalSize() const { return VertexBuffers.GetTotalSize() + IndexBuffers.GetTotalSize(); }

            private:
                void destroyPendingBuffers();
                bool evictMeshesInBuffer(MeshCacheListSet::ListSlot* plist, UPInt slotCount, D3D1x::MeshBuffer* pbuffer);

            public:
                MemoryHeap* pHeap;
                char pad10[0x30 - 0x10];
                UPInt MemGranularity;
                UPInt LRUTailSize;
                char pad40[0xb8 - 0x40];
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<Render::MeshBuffer> ChunkBuffers;
                List<Render::MeshBuffer> PendingDestructionBuffers;
            };

            // src: PC_PDB_2019 0x142338290
            void MeshCache::EndFrame()
            {
                CacheList.EndFrame();
                CacheList.EvictPendingFree(IndexBuffers.GetAllocator());
                CacheList.EvictPendingFree(VertexBuffers.GetAllocator());
                destroyPendingBuffers();

                UPInt totalFrameSize = CacheList.GetSlotSize(MCL_ThisFrame);
                UPInt lruTailSize = CacheList.GetSlotSize(MCL_LRUTail);
                UPInt expectedSize = totalFrameSize + Alg::Min(lruTailSize, LRUTailSize);
                expectedSize += expectedSize / 4;

                SPInt extraSpace = (SPInt)getTotalSize() - (SPInt)expectedSize;
                if (extraSpace > (SPInt)MemGranularity)
                {
                    while (!ChunkBuffers.IsEmpty() && (extraSpace > (SPInt)MemGranularity))
                    {
                        D3D1x::MeshBuffer* p = static_cast<D3D1x::MeshBuffer*>(ChunkBuffers.GetLast());
                        p->RemoveNode();
                        extraSpace -= (SPInt)p->GetSize();
                        MeshBufferSet& mbs = (p->GetBufferType() == Render::MeshBuffer::Buffer_Vertex) ? (MeshBufferSet&)VertexBuffers : (MeshBufferSet&)IndexBuffers;
                        bool freeNow = evictMeshesInBuffer(CacheList.GetSlots(), MCL_ItemCount, p);
                        mbs.Free(p);
                        if (freeNow)
                            delete p;
                        else
                            PendingDestructionBuffers.PushBack(p);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142338290

// @f4 0x142338460
namespace f4m_142338460 {
struct Member;

struct GroupHandle
{
    void*   object;  // 00
    uint8_t unk08;   // 08
    uint8_t unk09;   // 09
    uint8_t active;  // 0A
};

struct GroupResource
{
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t id;     // 30
};

class Group
{
public:
    void Release(Member* member, bool freeMemory);

    Group*         next;        // 00
    Group*         prev;        // 08
    uint64_t       unk10;       // 10
    uint32_t       state;       // 18
    uint32_t       unk1C;       // 1C
    uint64_t       unk20;       // 20
    uint64_t       unk28;       // 28
    uint64_t       unk30;       // 30
    uint64_t       unk38;       // 38
    uint64_t       size;        // 40
    uint64_t       unk48;       // 48
    GroupHandle*   handle;      // 50
    GroupResource* primary;     // 58
    GroupResource* secondary;   // 60
    uint64_t       primaryOffset;     // 68
    uint64_t       primarySize;       // 70
    uint64_t       secondaryOffset;   // 78
    uint64_t       secondarySize;     // 80
};

struct GroupList
{
    Group* next;  // 00
    Group* prev;  // 08
};

struct GroupPool
{
    uint64_t unk00;  // 00
};

bool     FUN_1423270f0(void* object, bool wait);
uint64_t FUN_14243e950(GroupPool* pool, uint64_t key, uint64_t blocks);

struct GroupManager
{
    uint64_t  unk000;  // 000
    uint64_t  unk008;  // 008
    uint64_t  unk010;  // 010
    uint64_t  unk018;  // 018
    uint64_t  unk020;  // 020
    uint64_t  unk028;  // 028
    uint64_t  unk030;  // 030
    uint64_t  unk038;  // 038
    uint64_t  unk040;  // 040
    uint64_t  unk048;  // 048
    uint64_t  unk050;  // 050
    uint64_t  unk058;  // 058
    uint64_t  unk060;  // 060
    uint64_t  unk068;  // 068
    uint64_t  unk070;  // 070
    uint64_t  unk078;  // 078
    uint64_t  unk080;  // 080
    uint64_t  unk088;  // 088
    uint64_t  unk090;  // 090
    uint64_t  unk098;  // 098
    uint64_t  unk0A0;  // 0A0
    uint64_t  unk0A8;  // 0A8
    uint64_t  unk0B0;  // 0B0
    uint64_t  unk0B8;  // 0B8
    uint64_t  unk0C0;  // 0C0
    uint64_t  unk0C8;  // 0C8
    uint64_t  unk0D0;  // 0D0
    uint64_t  unk0D8;  // 0D8
    uint64_t  unk0E0;  // 0E0
    uint64_t  unk0E8;  // 0E8
    uint64_t  unk0F0;  // 0F0
    uint64_t  unk0F8;  // 0F8
    uint64_t  unk100;  // 100
    uint64_t  unk108;  // 108
    uint64_t  unk110;  // 110
    uint64_t  unk118;  // 118
    uint64_t  unk120;  // 120
    uint64_t  unk128;  // 128
    uint64_t  unk130;  // 130
    GroupList pending;      // 138
    uint64_t  pendingSize;  // 148
    uint64_t  unk150;       // 150
    uint64_t  unk158;       // 158
    uint64_t  unk160;       // 160
    uint64_t  unk168;       // 168
    GroupPool primaryPool;  // 170
    uint64_t  unk178;  // 178
    uint64_t  unk180;  // 180
    uint64_t  unk188;  // 188
    uint64_t  unk190;  // 190
    uint64_t  unk198;  // 198
    uint64_t  unk1A0;  // 1A0
    uint64_t  unk1A8;  // 1A8
    uint64_t  unk1B0;  // 1B0
    GroupPool secondaryPool;  // 1B8
    uint64_t  unk1C0;  // 1C0
    uint64_t  unk1C8;  // 1C8
    uint64_t  unk1D0;  // 1D0
    uint64_t  unk1D8;  // 1D8
    uint64_t  unk1E0;  // 1E0
    uint64_t  releasedSize;   // 1E8
};

inline uint64_t FreeBlocks(GroupPool* pool, GroupResource* resource, uint64_t offset, uint64_t size)
{
    return FUN_14243e950(pool, (resource->id << 24) | (offset >> 4), (size + 15) >> 4) << 4;
}

uint64_t FUN_142338460(GroupManager* manager, Group* group, GroupPool* pool, Member* member)
{
    GroupHandle* handle = group->handle;
    if (handle && handle->active && handle->object && FUN_1423270f0(handle->object, false)) {
        group->Release(member, false);
        group->state = 5;
        GroupList* list = &manager->pending;
        Group* tail = list->prev;
        group->next = reinterpret_cast<Group*>(list);
        group->prev = tail;
        list->prev->next = group;
        list->prev = group;
        manager->pendingSize += group->size;
        return 0;
    }

    uint64_t primaryFreed = group->primary ? FreeBlocks(&manager->primaryPool, group->primary, group->primaryOffset, group->primarySize) : 0;
    uint64_t secondaryFreed = group->secondary ? FreeBlocks(&manager->secondaryPool, group->secondary, group->secondaryOffset, group->secondarySize) : 0;

    uint64_t freed;
    if (pool) {
        freed = (&manager->primaryPool == pool) ? primaryFreed : secondaryFreed;
    } else {
        freed = primaryFreed + secondaryFreed;
    }
    manager->releasedSize += static_cast<uint32_t>(group->primarySize);
    group->Release(member, true);
    return freed;
}
}   // namespace f4m_142338460

// @f4 0x142338600
namespace f4m_142338600 {
// The descriptor read at +0x30 of the third argument.  src: reasoned name
struct Descriptor {
    uint8_t  pad00[0x30];
    uint64_t field30;   // +0x30
};

// The allocation/lookup helper.  src: reasoned name
extern "C" uint64_t FUN_14243e950(void* owner, uint64_t key, uint64_t count,
                                  uint64_t shift);

// Builds the key and returns the helper's 16-byte-scaled result.
// src: reasoned name
uint64_t FUN_142338600(void* self, uint64_t size, Descriptor* desc, uint64_t flags)
{
    uint64_t hash = desc->field30;
    uint64_t blocks = (size + 15) >> 4;
    uint64_t hi = flags >> 4;
    return FUN_14243e950((uint8_t*)self + 0x20, (hash << 24) | hi, blocks, hi) << 4;
}
}   // namespace f4m_142338600

// @f4 0x142338650
namespace f4m_142338650 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_142338650()
{
    return 0x1;
}
}   // namespace f4m_142338650

// @f4 0x142338660
namespace f4m_142338660 {
// Returns zero.
int FUN_142338660() { return 0; }
}   // namespace f4m_142338660

// @f4 0x142338670
namespace f4m_142338670 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeB
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
};

void* FUN_142338670(LinkedNodeB* node)
{
    return node->unk10;
}
}   // namespace f4m_142338670

// @f4 0x142338680
namespace f4m_142338680 {
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeD
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
};

// Returns the second link of the node.
void* FUN_142338680(LinkedNodeD* node)
{
    return node->unk08;
}
}   // namespace f4m_142338680

// @f4 0x142338690
namespace f4m_142338690 {
struct DataPair142338690 {
    uintptr_t first;
    uintptr_t second;
};

uintptr_t FUN_142338690(const DataPair142338690* pair)
{
    return pair->second;
}
}   // namespace f4m_142338690

// @f4 0x1423386a0
namespace f4m_1423386a0 {
struct Getter1423386a0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* value38;
};

void* FUN_1423386a0(Getter1423386a0* self) {
    return self->value38;
}
}   // namespace f4m_1423386a0

// @f4 0x1423386b0
namespace f4m_1423386b0 {
struct Getter1423386b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* value30;
};

void* FUN_1423386b0(Getter1423386b0* self) {
    return self->value30;
}
}   // namespace f4m_1423386b0

// @f4 0x1423386c0
namespace f4m_1423386c0 {
__int64 FUN_1423386c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423386c0

// @f4 0x1423386d0
namespace f4m_1423386d0 {
struct Record_1423386d0
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_1423386d0(const Record_1423386d0* record)
{
    return record->unk08;
}
}   // namespace f4m_1423386d0

// @f4 0x1423386e0
namespace f4m_1423386e0 {
struct Getter1423386e0 {
    void* f00;
    void* value08;
};

void* FUN_1423386e0(Getter1423386e0* self) {
    return self->value08;
}
}   // namespace f4m_1423386e0

// @f4 0x1423386f0
namespace f4m_1423386f0 {
struct Self1423386f0 {
    void* f00;
    void* f08;
    void* f10;
    char value18;
};

void* FUN_1423386f0(Self1423386f0* self) {
    return &self->value18;
}
}   // namespace f4m_1423386f0

// @f4 0x142338700
namespace f4m_142338700 {
struct Getter142338700 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* value40;
};

void* FUN_142338700(Getter142338700* self) {
    return self->value40;
}
}   // namespace f4m_142338700

// @f4 0x142338710
namespace f4m_142338710 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_142338710()
{
    return 0x1;
}
}   // namespace f4m_142338710

// @f4 0x142338720
namespace f4m_142338720 {
void* FUN_142338720(void* value)
{
    return value;
}
}   // namespace f4m_142338720

// @f4 0x142338730
namespace f4m_142338730 {
struct Getter142338730 {
    void* f00;
    void* value08;
};

void* FUN_142338730(Getter142338730* self) {
    return self->value08;
}
}   // namespace f4m_142338730

// @f4 0x142338740
namespace f4m_142338740 {
// Object layout used by this accessor; only the field it reads is known.
struct UnkObj_142338740 {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* FUN_142338740(UnkObj_142338740* obj) {
    return obj->unk08;
}
}   // namespace f4m_142338740

// @f4 0x142338750
namespace f4m_142338750 {
struct Getter142338750 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
};

void* FUN_142338750(Getter142338750* self) {
    return self->value20;
}
}   // namespace f4m_142338750

// @f4 0x142338760
namespace f4m_142338760 {
// A 24-byte record whose first member is a pointer.
struct Record24_142338770
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
};

// The address of the second member of the record at the index.
void** FUN_142338760(Record24_142338770* a_records, int a_index)
{
	return &a_records[a_index].m_unk08;
}
}   // namespace f4m_142338760

// @f4 0x142338770
namespace f4m_142338770 {
// A 24-byte record whose first member is a pointer.
struct Record24_142338770
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
};

// The object of the record after the one at the index.
void* FUN_142338770(Record24_142338770* a_records, int a_index)
{
	return a_records[a_index + 1].m_object;
}
}   // namespace f4m_142338770

// @f4 0x142338780
namespace f4m_142338780 {
struct Self142338780 {
    void* f00;
    char value08;
};

void* FUN_142338780(Self142338780* self) {
    return &self->value08;
}
}   // namespace f4m_142338780

// @f4 0x142338910
namespace f4m_142338910 {
// src: PC_PDB_2019 0x142338910
namespace Scaleform {
class MemoryHeap;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr& operator=(T* p) {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

namespace Render {

struct MeshCacheParams {
    unsigned __int64 StagingBufferSize;
    unsigned __int64 StagingBufferPrepSize;
    unsigned int MaxDrawCalls;
    unsigned int InstancingThreshold;
    unsigned int f58;
    unsigned int MaxVerticesSizeInBatch;
    unsigned int MaxIndicesSizeInBatch;
};

class MeshStagingBuffer {
public:
    bool Initialize(MemoryHeap*, unsigned __int64);
    char pad[0x38];
};

class MeshBuffer {
public:
    enum AllocType { AllocDefault = 0 };
};

class MeshCache {
public:
    char pad00[0x10];
    MemoryHeap* pHeap;
    char pad18[8];
    unsigned __int64 p20;
    char pad28[0x18];
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
};

namespace D3D1x {
class ShaderManager {
public:
    bool HasInstancingSupport() const;
};

class MeshCache : public Render::MeshCache {
    Ptr<ID3D11Device> pDevice;
    Ptr<ID3D11DeviceContext> pDeviceContext;
    ShaderManager* pShaderManager;
public:
    void Reset();
private:
    bool createMaskEraseBatchVertexBuffer(ID3D11Device*);
    bool allocCacheBuffers(unsigned __int64, MeshBuffer::AllocType, unsigned int);
public:
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, ShaderManager*);
    static void fixParams(MeshCacheParams* p);
};


inline void MeshCache::fixParams(MeshCacheParams* p) {
    p->StagingBufferPrepSize = 0x40000;
    p->MaxDrawCalls = (p->MaxDrawCalls < 0x18) ? p->MaxDrawCalls : 0x18;
    if (p->MaxDrawCalls < 1)
        p->MaxDrawCalls = 1;

    unsigned __int64 bytes = ((unsigned __int64)p->MaxVerticesSizeInBatch + (unsigned __int64)p->MaxIndicesSizeInBatch * 2) * 2;
    if (bytes > p->StagingBufferSize)
        p->StagingBufferSize = bytes;
}

bool MeshCache::Initialize(ID3D11Device* pdevice,
                           ID3D11DeviceContext* pcontext,
                           ShaderManager* psm)
{
    pDevice = pdevice;
    pDeviceContext = pcontext;
    pShaderManager = psm;
    fixParams(&Params);

    if (!pShaderManager->HasInstancingSupport())
        Params.InstancingThreshold = 0;

    bool ok = true;
    if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
        ok = false;
    else if (!createMaskEraseBatchVertexBuffer(pdevice)) {
        Reset();
        ok = false;
    } else if (p20 && !allocCacheBuffers(p20, static_cast<MeshBuffer::AllocType>(ok), 0)) {
        Reset();
        ok = false;
    }
    return ok;
}
} } }
}   // namespace f4m_142338910

// @f4 0x142338ac0
namespace f4m_142338ac0 {
struct ChainHandler_142338ac0 {
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10(void* ctx);
};

struct ChainNode_142338ac0 {
    char unk00[0x28];
    void* target;
    char unk30[0x08];
    ChainNode_142338ac0* next;
};

struct ChainHead_142338ac0 {
    ChainNode_142338ac0* head;
};

void* FUN_142338ac0(ChainNode_142338ac0* owner, ChainHead_142338ac0* list, void* ctx)
{
    if (owner->target == 0) {
        ChainHandler_142338ac0* handler = (ChainHandler_142338ac0*)owner;
        if (!handler->unk10(ctx)) {
            return 0;
        }
        owner->next = list->head;
        list->head = owner;
    }
    return owner->target;
}
}   // namespace f4m_142338ac0

// @f4 0x142338b10
namespace f4m_142338b10 {
uint8_t FUN_142338b10(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1e0) = 1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = 0;
    if (value1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) | 1);
    return 1;
}
}   // namespace f4m_142338b10

// @f4 0x142338b40
namespace f4m_142338b40 {
// Does nothing (an empty override or callback).
void FUN_142338b40()
{
}
}   // namespace f4m_142338b40

// @f4 0x142338dd0
namespace f4m_142338dd0 {
void FUN_142338f10(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            FUN_142338f10(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        FUN_142338f10(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void FUN_142338dd0(GrowableArray* array, void** value)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *value;
    }
}
}   // namespace f4m_142338dd0

// @f4 0x142338f10
namespace f4m_142338f10 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
namespace D3D1x {
class MeshBuffer;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142338f10
template <>
void ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer*, AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Realloc(Data, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        } else {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142338f10

// @f4 0x142338fb0
namespace f4m_142338fb0 {
// Scaleform::Render::D3D1x::MeshCache::Reset
// Frees every cached vertex and index buffer, drops the chunk list and releases the
// D3D objects the cache created.

extern "C" void FUN_14243d130(void* cacheList);                                  // MeshCacheListSet::EvictAll
extern "C" void FUN_14243efa0(void* allocator, uint64_t address, uint64_t size); // AllocAddr::RemoveSegment
extern "C" void FUN_14243dd10(void* stagingBuffer);                              // MeshStagingBuffer::Reset

// Minimal COM interface of the objects the cache keeps; only Release (third slot) is used here.
struct D3D11Unknown {
    virtual int32_t QueryInterface(const void* iid, void** object) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
};

// Owning pointer to a COM object; dropping the pointer releases it.  src: PDB 1.10.155 (Scaleform::Ptr)
template <class T>
struct Ptr {
    T* pObject;

    void SetNull()
    {
        if (pObject != nullptr)
            pObject->Release();
        pObject = nullptr;
    }
};

struct MeshBuffer;

// Doubly linked list node.  src: PDB 1.10.155
struct ListNode {
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

// A cached D3D buffer; the node it is linked by sits eight bytes into the object.  src: PDB 1.10.155
struct MeshBuffer : ListNode {
    virtual ~MeshBuffer();

    uint32_t Arena;          // +0x18
    uint32_t Type;           // +0x1c
    uint64_t Size;           // +0x20
    void* pData;             // +0x28
    uint64_t Index;          // +0x30
    MeshBuffer* pNextLock;   // +0x38
};

// Intrusive list of buffers; the root's links point at the root node's owner.  src: PDB 1.10.155
struct MeshBufferList {
    ListNode Root;
};

// Element store of a buffer set.  src: PDB 1.10.155
struct MeshBufferArrayData {
    MeshBuffer** Data;       // +0x00
    uint64_t Size;           // +0x08
    uint64_t Capacity;       // +0x10
};

// Address allocator of a buffer set.  src: PDB 1.10.155
struct AllocAddr {
    uint64_t fields[3];
};

// One buffer set: the live buffers, their allocator and the bytes reserved.  src: PDB 1.10.155
struct MeshBufferSet {
    void* __vftable;             // +0x00
    MeshBufferArrayData Buffers; // +0x08
    AllocAddr Allocator;         // +0x20
    uint64_t Granularity;        // +0x38
    uint64_t TotalSize;          // +0x40
};

// Staging buffer the cache copies batch data through.  src: PDB 1.10.155
struct MeshStagingBuffer {
    unsigned char* pBuffer;   // +0x00
    uint64_t BufferSize;      // +0x08
    uint64_t TotalPinnedSize; // +0x10
    uint64_t PinSizeLimit;    // +0x18
    char MeshList[0x10];      // +0x20 staging node list root
};

// List set of the cache items.  src: PDB 1.10.155
struct MeshCacheListSet {
    char data[0x98];
};

struct MeshCache {
    void Reset();

    char Base[0x68];                            // +0x000 Render::MeshCache up to the staging buffer
    MeshStagingBuffer StagingBuffer;            // +0x068
    char pad98[8];                              // +0x098
    Ptr<D3D11Unknown> pDevice;                  // +0x0a0
    Ptr<D3D11Unknown> pDeviceContext;           // +0x0a8
    char padB0[8];                              // +0x0b0 pShaderManager
    MeshCacheListSet CacheList;                 // +0x0b8
    MeshBufferSet VertexBuffers;                // +0x150
    MeshBufferSet IndexBuffers;                 // +0x198
    bool Locked;                                // +0x1e0
    char pad1e1[7];                             // +0x1e1
    uint64_t VBSizeEvictedInLock;               // +0x1e8
    MeshBuffer* pLockedBufferFirst;             // +0x1f0
    MeshBufferList ChunkBuffers;                // +0x1f8
    MeshBufferList PendingDestructionBuffers;   // +0x208
    Ptr<D3D11Unknown> pMaskEraseBatchVertexBuffer; // +0x218
};

// The owner of a list node: the object holding it starts eight bytes before the node.
inline MeshBuffer* ListNodeOwner(ListNode* pNode)
{
    return pNode != nullptr ? (MeshBuffer*)((char*)pNode - 8) : nullptr;
}

void MeshCache::Reset()
{
    if (this->pDevice.pObject != nullptr)
    {
        FUN_14243d130(&this->CacheList);

        for (uint64_t i = 0; i < this->VertexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->VertexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                FUN_14243efa0(&this->VertexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->VertexBuffers.TotalSize -= pBuffer->Size;
                this->VertexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }
        for (uint64_t i = 0; i < this->IndexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->IndexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                FUN_14243efa0(&this->IndexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->IndexBuffers.TotalSize -= pBuffer->Size;
                this->IndexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }

        ListNode* pRoot = &this->ChunkBuffers.Root;
        MeshBuffer* pChunkOwner = ListNodeOwner(pRoot);
        pRoot->pPrev = pChunkOwner;
        pRoot->pNext = pChunkOwner;
    }

    this->pMaskEraseBatchVertexBuffer.SetNull();
    this->pDevice.SetNull();
    this->pDeviceContext.SetNull();

    return FUN_14243dd10(&this->StagingBuffer);
}
}   // namespace f4m_142338fb0
