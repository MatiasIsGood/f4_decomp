// src/f4staging/f4blk_142430000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14243c040
namespace f4m_14243c040 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142f1b310;
Obj* FUN_14243c040(Obj* self) { self->m_value = &DAT_142f1b310; return self; }
}   // namespace f4m_14243c040

// @f4 0x14243c050
namespace f4m_14243c050 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14243c050(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14243c050

// @f4 0x14243c060
namespace f4m_14243c060 {
struct S14243c060 { int value00; };
S14243c060* FUN_14243c060(S14243c060* self, int value) { self->value00 = value; return self; }
}   // namespace f4m_14243c060

// @f4 0x14243c070
namespace f4m_14243c070 {
struct Cls_14243c070 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern "C" Cls_14243c070* FUN_14243c070(Cls_14243c070* self)
{
    void* zero = nullptr;
    void** rdx = &self->unk20;
    self->unk00 = zero;
    self->unk08 = zero;
    self->unk10 = zero;
    self->unk18 = zero;
    void* rax = nullptr;
    if (rdx != nullptr) {
        rax = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rdx) - 8);
    }
    *rdx = rax;
    rdx[1] = rax;
    return self;
}
}   // namespace f4m_14243c070

// @f4 0x14243c0a0
namespace f4m_14243c0a0 {
struct SubscriptionOwner;
struct SubscriptionSource;
struct SubscriptionRegion;
struct SubscriptionListener;

extern const void* DAT_142f1b3c8;

struct Subscription
{
    const void* dispatch;
    SubscriptionSource* source;
    bool immediate;
    SubscriptionOwner* owner;
    SubscriptionRegion* region;
    SubscriptionListener* listener;
    void* listenerContext;
    uint32_t state;
    Subscription* previous;
    Subscription* next;
    void* activeRegistration;

    Subscription* FUN_14243c0a0(SubscriptionOwner* subscriptionOwner,
        SubscriptionSource* subscriptionSource, SubscriptionRegion* subscriptionRegion,
        SubscriptionListener* subscriptionListener, void* context, bool activateImmediately);
};

Subscription* Subscription::FUN_14243c0a0(SubscriptionOwner* subscriptionOwner,
    SubscriptionSource* subscriptionSource, SubscriptionRegion* subscriptionRegion,
    SubscriptionListener* subscriptionListener, void* context, bool activateImmediately)
{
    source = subscriptionSource;
    owner = subscriptionOwner;
    dispatch = &DAT_142f1b3c8;
    region = subscriptionRegion;
    immediate = activateImmediately;
    listener = subscriptionListener;
    listenerContext = context;
    uint32_t& registrationState = state;
    registrationState = 6;
    previous = 0;
    next = 0;
    activeRegistration = 0;
    return this;
}
}   // namespace f4m_14243c0a0

// @f4 0x14243c0f0
namespace f4m_14243c0f0 {
// A shared resource counted by the scopes that hold it.
struct PooledResource {
    uint8_t unknown00[0x28];
    uint64_t size;
    uint8_t unknown30[0x10];
    uint32_t holders;
};

// Strided array of resource pointers.
struct PooledResourceList {
    uint8_t* entries;
    uint32_t count;
    uint64_t stride;
};

struct PooledResourceBudget {
    uint8_t unknown00[0x78];
    uint64_t heldSize;
};

struct PooledResourceScope {
    PooledResourceBudget* budget;
    PooledResourceList* list;
    bool flag;
    bool active;
    void* context;
    bool held[1];
};

void FUN_14243d500(PooledResourceScope* scope, int mode);

// src: reasoned name (constructor: takes a hold on every non-empty resource in the list, charging the budget for
// resources nobody held before)
PooledResourceScope* FUN_14243c0f0(PooledResourceScope* scope, PooledResourceBudget* budget, PooledResourceList* list, void* context, bool flag)
{
    scope->budget = budget;
    scope->list = list;
    scope->active = true;
    scope->context = context;
    scope->flag = flag;
    uint32_t count = list->count;
    for (uint32_t i = 0; i < count; ++i) {
        PooledResource* resource = *reinterpret_cast<PooledResource**>(scope->list->entries + i * scope->list->stride);
        if (resource->size) {
            if (resource->holders == 0) {
                budget->heldSize += resource->size;
            }
            ++resource->holders;
            scope->held[i] = true;
        } else {
            scope->held[i] = false;
        }
    }
    FUN_14243d500(scope, 0);
    return scope;
}
}   // namespace f4m_14243c0f0

// @f4 0x14243c190
namespace f4m_14243c190 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14243c190
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14243c190* data;
};

void FUN_14243c190(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14243c190

// @f4 0x14243c1f0
namespace f4m_14243c1f0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14243c1f0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14243c1f0* data;
};

void FUN_14243c1f0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14243c1f0

// @f4 0x14243c250
namespace f4m_14243c250 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14243c250
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14243c250* data;
};

void FUN_14243c250(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14243c250

// @f4 0x14243c2c0
namespace f4m_14243c2c0 {
// src: PC_PDB_2019 0x14243c2c0
// Scaleform::Render::MeshCache::~MeshCache
//
// The cache owns a heap-allocated table of entries.  Destruction marks every live
// entry as removed (the same sentinel the table itself uses), releases the table
// through the global heap, then resets the staging buffer and restores the two
// base vtable pointers.

namespace Scaleform
{
namespace Render
{
    struct MeshStagingBuffer
    {
        uint8_t data[0x30];
        void Reset();
    };

    struct CacheEntry
    {
        int64_t state;
        void*   data;
        void*   owner;
    };

    struct CacheTable
    {
        void*      reserved;
        uint64_t   count;
        CacheEntry entries[1];
    };
}
}

namespace Scaleform
{
    struct MemoryHeap
    {
        virtual void*  Alloc(size_t size) = 0;
        virtual void*  Alloc(size_t size, size_t align) = 0;
        virtual void*  Alloc(size_t size, size_t align, unsigned flags) = 0;
        virtual void*  Realloc(void* ptr, size_t size) = 0;
        virtual void*  Realloc(void* ptr, size_t size, size_t align) = 0;
        virtual void   Free(void* ptr) = 0;
        virtual void   Free(void* ptr, size_t size) = 0;
        virtual size_t GetSize(void* ptr) = 0;
        virtual void   SetLimit(size_t limit) = 0;
        virtual size_t GetLimit() = 0;
        virtual size_t GetUsedSpace() = 0;
        virtual void   DumpStats() = 0;
        virtual void   Release(void* ptr) = 0;
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

extern void* DAT_142f1b330;
extern void* DAT_142f1b3a8;
extern void* DAT_142f1b310;
extern void* DAT_142f1ae90;

struct MeshCache
{
    void* vtable;
    void* secondaryVtable;
    uint8_t reserved10[0x58];
    Scaleform::Render::MeshStagingBuffer stagingBuffer;
    Scaleform::Render::CacheTable* cacheTable;
};

void FUN_14243c2c0(MeshCache* self)
{
    self->vtable = &DAT_142f1b330;
    self->secondaryVtable = &DAT_142f1b3a8;

    if (self->cacheTable != 0)
    {
        uint64_t count = self->cacheTable->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (self->cacheTable->entries[i].state != -2)
                self->cacheTable->entries[i].state = -2;
        }
        DAT_146577eb0->Release(self->cacheTable);
        self->cacheTable = 0;
    }

    self->stagingBuffer.Reset();

    self->secondaryVtable = &DAT_142f1b310;
    self->vtable = &DAT_142f1ae90;
}
}   // namespace f4m_14243c2c0

// @f4 0x14243c3a0
namespace f4m_14243c3a0 {
namespace Scaleform { namespace Render {

// src: Scaleform GFx 4 (Render_MeshCache.h; reduced to the fields used here)
struct MeshBase
{
    char            m_pad[0x28];
    size_t          StagingBufferSize;
    char            m_pad2[0x10];
    unsigned        PinCount;
};

// src: PC_PDB_2019 (Scaleform::Render::MeshCacheItem::MeshContent)
class MeshCacheItem
{
public:
    class MeshContent
    {
    public:
        MeshBase**  pMeshes;
        unsigned    Count;
        size_t      Stride;

        unsigned  GetMeshCount() const          { return Count; }
        MeshBase* operator[](unsigned i) const  { return *(MeshBase**)((char*)pMeshes + i * Stride); }
    };
};

// src: PC_PDB_2019 (Scaleform::Render::MeshCache; reduced)
class MeshCache
{
public:
    char            m_pad[0x78];
    size_t          StagingPinnedSize;

    // src: PC_PDB_2019 0x14243c3a0
    class StagingBufferPrep
    {
    public:
        ~StagingBufferPrep();

        MeshCache*                      pCache;
        MeshCacheItem::MeshContent&     MC;
        bool                            CanCopyData;
        bool                            PinMeshes;
        const void*                     pVertexFormat;
        bool                            PinnedFlagArray[256];
    };
};

// Unpins every mesh this staging pass pinned; a mesh whose pin count drops to zero no longer counts against the cache.
MeshCache::StagingBufferPrep::~StagingBufferPrep()
{
    MeshCache* cache = pCache;
    for (unsigned i = 0; i < MC.GetMeshCount(); i++)
    {
        if (MC[i]->StagingBufferSize)
        {
            MeshBase* mesh = MC[i];
            if (mesh->PinCount && --mesh->PinCount == 0)
                cache->StagingPinnedSize -= mesh->StagingBufferSize;
        }
    }
}

} }
}   // namespace f4m_14243c3a0

// @f4 0x14243c410
namespace f4m_14243c410 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142f1b2e8[];
}

void FUN_14243c410(void* self)
{
    *(void**)self = DAT_142f1b2e8;
}
}   // namespace f4m_14243c410

// @f4 0x14243c420
namespace f4m_14243c420 {
// Reasoned: a strided array (data at 0x00, stride at 0x10); the pointer at the start of element i.
struct FUN_14243c420_Array
{
    void* FUN_14243c420(uint32_t index) const;

    uint8_t* data;   // 0x00
    uint64_t unk08;
    uint64_t stride; // 0x10
};

void* FUN_14243c420_Array::FUN_14243c420(uint32_t index) const
{
    return *reinterpret_cast<void* const*>(data + index * stride);
}
}   // namespace f4m_14243c420

// @f4 0x14243c440
namespace f4m_14243c440 {
struct Record_14243c440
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
int FUN_14243c440(const void* context, const Record_14243c440* record)
{
    return record->unk30;
}
}   // namespace f4m_14243c440

// @f4 0x14243c450
namespace f4m_14243c450 {
extern void* DAT_142f1b2e8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14243c450(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b2e8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14243c450

// @f4 0x14243c480
namespace f4m_14243c480 {
void FUN_14243c2c0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14243c480(void* apArg1, int apArg2)
{
    FUN_14243c2c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14243c480

// @f4 0x14243c4b0
namespace f4m_14243c4b0 {
extern void* DAT_142f1b310[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14243c4b0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b310;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14243c4b0

// @f4 0x14243c4e0
namespace f4m_14243c4e0 {
extern void* DAT_142f1b2e8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14243c4e0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b2e8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14243c4e0

// @f4 0x14243c510
namespace f4m_14243c510 {
extern void* DAT_142f1b2e8[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14243c510(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1b2e8;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14243c510

// @f4 0x14243c540
namespace f4m_14243c540 {
extern "C" void* FUN_14243e1c0(void* self, void* arg);

// src: reasoned name
struct Self
{
    void* m_pField00;  // 0x00
};

// src: reasoned name — stores the value into the found slot.
bool FUN_14243c540(Self* self, void** out)
{
    void* result = FUN_14243e1c0(self, self->m_pField00);
    if (result)
    {
        *(void**)result = *out;
        return true;
    }

    return false;
}
}   // namespace f4m_14243c540

// @f4 0x14243c570
namespace f4m_14243c570 {
namespace Scaleform
{
	namespace Render
	{
		class MeshCacheItem;

		template <class T, int N>
		class ArrayReserveLH_Mov
		{
		public:
			size_t GetSize() const { return Size; }
			T* GetData() { return Size > N ? Data.pData : Data.Static; }
			bool Add_NoDuplicate(const T& val);
		private:
			T* insertSpot(size_t pos);
			size_t Size;  // 00
			union
			{
				T Static[N];
				T* pData;
			} Data;       // 08
		};

		// src: PC_PDB_2019 0x14243c570
		template <>
		bool ArrayReserveLH_Mov<MeshCacheItem*, 2>::Add_NoDuplicate(MeshCacheItem* const& val)
		{
			MeshCacheItem* const* data = GetData();
			for (size_t i = 0; i < Size; i++) {
				if (data[i] == val)
					return false;
			}
			MeshCacheItem** p = insertSpot(Size);
			if (p) {
				*p = val;
				return true;
			}
			return false;
		}
	}
}
}   // namespace f4m_14243c570

// @f4 0x14243c5d0
namespace f4m_14243c5d0 {
// src: PC_PDB_2019 0x14243c5d0

extern "C" void FUN_142936d6e(void* dst, const void* src, size_t count);

namespace Scaleform {
    template <class T>
    struct ListNode {
        T* pPrev;
        T* pNext;

        void RemoveNode() {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(uintptr_t)-1;
            pNext = (T*)(uintptr_t)-1;
        }
    };

    template <class T, class B = T>
    class List {
    public:
        ListNode<B> Root;

        bool IsEmpty() const {
            return Root.pNext == (T*)&Root;
        }

        T* GetFirst() const {
            return Root.pNext;
        }

        T* GetLast() const {
            return Root.pPrev;
        }

        void PushFront(T* pNode) {
            pNode->pNext = Root.pNext;
            pNode->pPrev = (T*)&Root;
            Root.pNext->pPrev = pNode;
            Root.pNext = pNode;
        }
    };

    namespace Render {
        struct MeshStagingNode : ListNode<MeshStagingNode> {
            virtual ~MeshStagingNode() {}
            virtual void OnStagingNodeEvict() {}

            unsigned __int64 StagingBufferSize;
            unsigned __int64 StagingBufferOffset;
            unsigned __int64 StagingBufferIndexOffset;
            unsigned int PinCount;
            unsigned int VertexCount;
            unsigned int IndexCount;
        };

        class MeshStagingBuffer {
        public:
            unsigned char* pBuffer;
            unsigned __int64 BufferSize;
            unsigned __int64 TotalPinnedSize;
            unsigned __int64 PinSizeLimit;
            Scaleform::List<MeshStagingNode> MeshList;

            bool AllocateBufferSpace(unsigned __int64* poffset, unsigned __int64 size);
        };
    }
}

bool Scaleform::Render::MeshStagingBuffer::AllocateBufferSpace(unsigned __int64* poffset, unsigned __int64 size) {
    if (size > PinSizeLimit) {
        return false;
    }

    while (!MeshList.IsEmpty()) {
        MeshStagingNode* pPrev = MeshList.GetLast();
        unsigned __int64 stagingBufferOffset = pPrev->StagingBufferOffset;
        MeshStagingNode* pNext = MeshList.GetFirst();
        unsigned __int64 nextEnd = pNext->StagingBufferOffset + pNext->StagingBufferSize;

        unsigned __int64 freeSpace;
        if (nextEnd <= stagingBufferOffset) {
            freeSpace = stagingBufferOffset - nextEnd;
        } else {
            if (BufferSize - nextEnd >= size) {
                *poffset = nextEnd;
                return true;
            }
            freeSpace = stagingBufferOffset;
        }

        if (freeSpace >= size) {
            *poffset = stagingBufferOffset - freeSpace;
            return true;
        }

        pPrev->RemoveNode();

        if (pPrev->PinCount != 0) {
            if (freeSpace != 0) {
                FUN_142936d6e(&pBuffer[pPrev->StagingBufferOffset - freeSpace],
                              &pBuffer[pPrev->StagingBufferOffset],
                              pPrev->StagingBufferSize);
                pPrev->StagingBufferIndexOffset -= freeSpace;
                pPrev->StagingBufferOffset -= freeSpace;
            }
            MeshList.PushFront(pPrev);
        } else {
            pPrev->OnStagingNodeEvict();
        }
    }

    *poffset = 0;
    return true;
}
}   // namespace f4m_14243c5d0

// @f4 0x14243c710
namespace f4m_14243c710 {
extern "C" bool FUN_14243c5d0(void* self, void* out, uint64_t size);

struct Cls_14243c710 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    uint8_t unk28[0x18];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

struct Node_14243c710 {
    uint8_t unk00[8];
    Node_14243c710* prev;
    Node_14243c710* next;
};

extern "C" bool FUN_14243c710(Cls_14243c710* self, Node_14243c710* node, uint64_t count, uint64_t itemSize, uint64_t align)
{
    uint64_t rsi = count * itemSize;
    uint64_t rbp = (align * 2 + 0xf + rsi) & 0xfffffffffffffff0ULL;
    uint64_t out;
    if (!FUN_14243c5d0(self, &out, rbp)) {
        return false;
    }
    uint64_t rax = out;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(node) + 0x28) = rbp;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x44) = static_cast<uint32_t>(count);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(node) + 0x30) = rax;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x48) = static_cast<uint32_t>(align);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(node) + 0x38) = rax + rsi;
    uint64_t head = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28);
    Node_14243c710* link = reinterpret_cast<Node_14243c710*>(reinterpret_cast<uint8_t*>(node) + 0x10);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(link) + 0x10) = head;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(link) + 8) = reinterpret_cast<uint64_t>(reinterpret_cast<uint8_t*>(self) + 0x18);
    uint64_t head2 = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28);
    *reinterpret_cast<uint64_t*>(head2 + 8) = reinterpret_cast<uint64_t>(link);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x28) = reinterpret_cast<uint64_t>(link);
    return true;
}
}   // namespace f4m_14243c710

// @f4 0x14243c7c0
namespace f4m_14243c7c0 {
// Always false (a trivial override).
bool FUN_14243c7c0()
{
    return false;
}
}   // namespace f4m_14243c7c0

// @f4 0x14243c7d0
namespace f4m_14243c7d0 {
// Does nothing (an empty override or callback).
void FUN_14243c7d0()
{
}
}   // namespace f4m_14243c7d0

// @f4 0x14243c7e0
namespace f4m_14243c7e0 {
namespace Scaleform {
namespace Render {

class ComplexMesh;
class HAL;
class MeshCacheItem;
class MeshProvider;
class PrimitiveBatch;
class PrimitiveFillManager;
class Renderer2DImpl;
struct VertexFormat;

template <class T> class __declspec(align(16)) Matrix2x4 {
    T rows[2][4];
};

class VertexOutput {
public:
    struct Fill;
    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned int fillCount, const Matrix2x4<float>& vertexMatrix) = 0;
};

class RefCountImplCore {
protected:
    virtual ~RefCountImplCore();

private:
    int refCount;
};

class MeshStagingNode {
protected:
    virtual ~MeshStagingNode();

private:
    MeshStagingNode* previous;
    MeshStagingNode* next;
    size_t stagingSize;
    size_t stagingOffset;
    size_t vertexOffset;
    size_t indexOffset;
    unsigned int pinCount;
};

class MeshBase : public RefCountImplCore, public MeshStagingNode {
    Renderer2DImpl* renderer;
    MeshProvider* provider;
    MeshCacheItem* stagingItem;
    unsigned int stagingFlags;
    Matrix2x4<float> viewMatrix;
    float morphRatio;
    unsigned int layer;
    unsigned int meshGenFlags;
};

class ComplexMesh : public MeshBase {
public:
    bool InitFillRecords(const VertexOutput::Fill* fills, unsigned int fillCount,
                         const Matrix2x4<float>& vertexMatrix, HAL* hal, size_t* vertexBytes,
                         unsigned int* vertexCount, unsigned int* indexCount);
    void SetAllocationFailed() { allocationFailed = true; }

private:
    struct UpdateNode {
        UpdateNode* previous;
        UpdateNode* next;
    } updateNode;
    PrimitiveFillManager* fillManager;
    MeshCacheItem* cacheItem;
    bool allocationFailed;
};

struct MeshBaseContent {
    ComplexMesh* const* meshes;
    size_t meshCount;
    size_t meshStride;
    unsigned int hashKey;
};

class MeshCache {
public:
    enum MeshType { RegularMesh, ComplexMeshAllocation };
    enum AllocResult { AllocTooBig = 1, AllocSuccess = 3 };
    struct MeshContent;
    enum CacheItemStatus : int;

    virtual ~MeshCache();
    virtual void UnlockBuffers();
    virtual unsigned int GetMaxBatchBuffers() const;
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual bool LockBuffers();
    virtual bool AreBuffersLocked() const;
    virtual CacheItemStatus GetCacheItemStatus(const MeshCacheItem* item) const;
    virtual bool SetLargeMeshVertices(MeshCacheItem* item, const VertexFormat* sourceFormat,
                                      unsigned int vertexCount);
    virtual bool PreparePrimitive(PrimitiveBatch* batch, MeshContent& content, bool waitForCache);
    virtual bool SetVertexData(MeshCacheItem* item, const VertexFormat* format, size_t vertexOffset,
                               const void* vertices, unsigned int vertexCount, const VertexFormat* destFormat,
                               unsigned char* destination);
    virtual bool SetIndexData(MeshCacheItem* item, size_t indexOffset, size_t indexCount,
                              const unsigned short* indices, unsigned short* destination);
    virtual AllocResult AllocCacheItem(MeshCacheItem** item, unsigned char** vertexData, unsigned short** indexData,
                                      MeshType type, MeshBaseContent& content, size_t vertexBytes,
                                      unsigned int vertexCount, unsigned int indexCount, bool waitForCache,
                                      const VertexFormat* format);
};

class ComplexMeshVertexOutput : public VertexOutput {
public:
    bool BeginOutput(const Fill* fills, unsigned int fillCount, const Matrix2x4<float>& vertexMatrix) override;

private:
    ComplexMesh* mesh;
    MeshCache* cache;
    HAL* hal;
    bool waitForCache;
    const Fill* outputFills;
    MeshCache::AllocResult result;
    unsigned char* vertices;
    unsigned short* indices;
};

static_assert(sizeof(MeshBase) == 0xa0, "Mesh base layout");

// src: PC_PDB_2019 0x14243c7e0
bool ComplexMeshVertexOutput::BeginOutput(const Fill* fills, unsigned int fillCount,
                                         const Matrix2x4<float>& vertexMatrix)
{
    size_t vertexBytes;
    unsigned int vertexCount;
    unsigned int indexCount;
    if (!mesh->InitFillRecords(fills, fillCount, vertexMatrix, hal, &vertexBytes, &vertexCount, &indexCount)) {
        mesh->SetAllocationFailed();
        return false;
    }

    MeshBaseContent content = { &mesh, 1, sizeof(mesh), static_cast<unsigned int>(reinterpret_cast<uintptr_t>(mesh) >> 5) };
    MeshCacheItem* item;
    result = cache->AllocCacheItem(&item, &vertices, &indices, MeshCache::ComplexMeshAllocation, content, vertexBytes,
                                   vertexCount, indexCount, waitForCache, nullptr);
    outputFills = fills;
    if (result == MeshCache::AllocTooBig)
        mesh->SetAllocationFailed();
    return result == MeshCache::AllocSuccess;
}

}
}
}   // namespace f4m_14243c7e0

// @f4 0x14243c900
namespace f4m_14243c900 {
// src: PC_PDB_2019 0x14243c900 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enum and member names of the stand-in types; layouts, vtable slot order)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            void* pSysFormat;
        };

        // src: PDB 1.10.155 (struct, two rows of four floats)
        struct Matrix2x4
        {
            float M[2][4];

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                for (int row = 0; row < 2; row++)
                {
                    for (int col = 0; col < 4; col++)
                    {
                        M[row][col] = src.M[row][col];
                    }
                }
                return *this;
            }
        };

        // src: PDB 1.10.155 (the mesh node base of the staging buffer is laid out in the gaps)
        class MeshBase
        {
        public:
            virtual ~MeshBase();

            unsigned char unknown008[0x44 - 0x8];
            unsigned VertexCount;
            unsigned IndexCount;
            unsigned char unknown04c[0xa0 - 0x4c];
        };

        // src: PDB 1.10.155 (class)
        class Mesh : public MeshBase
        {
        public:
            unsigned char unknown0a0[0xc0 - 0xa0];
            Matrix2x4 VertexMatrix;
            bool LargeMesh;
            unsigned char unknown0e1[0xf0 - 0xe1];
        };

        // src: PDB 1.10.155 (class; the batch of cache items stays in the library)
        class MeshCacheItem
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum MeshType
            {
                Mesh_Regular = 0,
                Mesh_Complex = 1,
                Mesh_Destroyed = 2
            };

            // src: PDB 1.10.155 (struct: the meshes of one cache item and their hash)
            struct MeshBaseContent
            {
                MeshBase** pData;
                unsigned __int64 Size;
                unsigned __int64 StrideSize;
                unsigned HashKey;

                MeshBaseContent(MeshBase** pmeshes, unsigned meshCount)
                    : pData(pmeshes), Size(meshCount), StrideSize(sizeof(MeshBase*)),
                      HashKey((unsigned)CalcHashKey(pmeshes, meshCount))
                {
                }

                static unsigned __int64 CalcHashKey(MeshBase** pmeshes, unsigned meshCount)
                {
                    unsigned __int64 i, key = 0;
                    for (i = 0; i < meshCount; i++)
                    {
                        key ^= ((unsigned __int64)pmeshes[i]) >> 5;
                    }
                    return key;
                }
            };
        };

        // src: PDB 1.10.155 (enum)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (struct; only the vertex size threshold is used here)
        struct MeshCacheParams
        {
            unsigned __int64 MemReserve;
            unsigned __int64 MemLimit;
            unsigned __int64 MemGranularity;
            unsigned __int64 LRUTailSize;
            unsigned __int64 StagingBufferSize;
            unsigned __int64 VBLockEvictSizeLimit;
            unsigned MaxBatchInstances;
            unsigned InstancingThreshold;
            unsigned NoBatchVerticesSizeThreshold;
            unsigned MaxVerticesSizeInBatch;
            unsigned MaxIndicesInBatch;
        };

        // src: PDB 1.10.155 (class; the allocation of staging space stays in the library)
        class MeshStagingBuffer
        {
        public:
            bool AllocateMesh(Mesh* pmesh, unsigned __int64 vertexCount, unsigned __int64 vertexSize,
                              unsigned __int64 indexCount);

            unsigned char unknown000[0x30];
        };

        // src: PDB 1.10.155 (class; the virtual slots before AllocCacheItem are named by offset)
        class MeshCache
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocResult
            {
                Alloc_Fail = 0,
                Alloc_Fail_TooBig = 1,
                Alloc_Fail_ThisFrame = 2,
                Alloc_Success = 3,
                Alloc_StateError = 4
            };

            virtual ~MeshCache();
            virtual void unknown008();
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
            virtual AllocResult AllocCacheItem(MeshCacheItem** pitem, unsigned char** pvertices, unsigned short** pindices,
                                               MeshCacheItem::MeshType type, MeshCacheItem::MeshBaseContent& content,
                                               unsigned __int64 allocSize, unsigned vertexCount, unsigned indexCount,
                                               bool waitForCache, const VertexFormat* pformat);

            void MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* pitem);

            void* unknownField008;
            unsigned char unknown010[0x20 - 0x10];
            MeshCacheParams Params;
            MeshStagingBuffer StagingBuffer;
        };

        // src: PDB 1.10.155 (class)
        class VertexOutput
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct Fill
            {
                unsigned VertexCount;
                unsigned IndexCount;
                const VertexFormat* pFormat;
                unsigned FillIndex0;
                unsigned FillIndex1;
                unsigned MergeFlags;
                unsigned MeshIndex;
            };

            virtual ~VertexOutput();
            virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix) = 0;
            virtual void EndOutput() = 0;
            virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset, void* vertices, unsigned vertexCount) = 0;
            virtual void SetIndices(unsigned fillIndex, unsigned indexOffset, unsigned short* indices, unsigned indexCount) = 0;
        };

        // src: PDB 1.10.155 (class)
        class MeshVertexOutput : public VertexOutput
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct MeshResult
            {
                // src: PDB 1.10.155 (enum)
                enum ResultType
                {
                    Success_Staging = 0,
                    Success_LargeMesh = 1,
                    Fail_Staging_NoBuffer = 2,
                    Fail_LargeMesh_NeedCache = 3,
                    Fail_LargeMesh_TooBig = 5,
                    Fail_General = 6,
                    Fail_LargeMesh_ThisFrame = 7
                };

                MeshResult(ResultType value) : Value(value) {}
                bool Succeded() const { return Value <= Success_LargeMesh; }

                ResultType Value;
            };

            virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix);
            virtual void EndOutput();
            virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset, void* vertices, unsigned vertexCount);
            virtual void SetIndices(unsigned fillIndex, unsigned indexOffset, unsigned short* indices, unsigned indexCount);

        private:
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
        };

        bool MeshVertexOutput::BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4& vertexMatrix)
        {
            if (pMesh->LargeMesh || (!pBatchFormat && pSingleFormat)
                || (pBatchFormat && fills->VertexCount * pBatchFormat->Size > pCache->Params.NoBatchVerticesSizeThreshold))
            {
                MeshCacheItem::MeshBaseContent mc((MeshBase**)&pMesh, 1);
                unsigned __int64 vertexBufferSize = fills->VertexCount * pSingleFormat->Size;

                pMesh->VertexCount = fills->VertexCount;
                pMesh->IndexCount = fills->IndexCount;
                pMesh->LargeMesh = true;

                MeshCache::AllocResult allocState =
                    pCache->AllocCacheItem(&BatchData, &pVertexDataStart, &pIndexDataStart, MeshCacheItem::Mesh_Regular, mc,
                                           vertexBufferSize, fills->VertexCount, fills->IndexCount, WaitForCache, pSingleFormat);

                if (allocState == MeshCache::Alloc_Success)
                {
                    Result = MeshResult::Success_LargeMesh;
                    pCache->MoveToCacheListFront(MCL_ThisFrame, BatchData);
                }
                else if (allocState == MeshCache::Alloc_Fail)
                {
                    Result = MeshResult::Fail_LargeMesh_NeedCache;
                }
                else if (allocState == MeshCache::Alloc_Fail_TooBig)
                {
                    Result = MeshResult::Fail_LargeMesh_TooBig;
                }
                else if (allocState == MeshCache::Alloc_Fail_ThisFrame)
                {
                    Result = MeshResult::Fail_LargeMesh_ThisFrame;
                }
            }
            else
            {
                if (pCache->StagingBuffer.AllocateMesh(pMesh, fills->VertexCount, pSourceFormat->Size, fills->IndexCount))
                {
                    Result = MeshResult::Success_Staging;
                }
                else
                {
                    Result = MeshResult::Fail_Staging_NoBuffer;
                }
            }

            pMesh->VertexMatrix = vertexMatrix;
            return Result.Succeded();
        }
    }
}
}   // namespace f4m_14243c900

// @f4 0x14243cb50
namespace f4m_14243cb50 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_14243cb50
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14243cb50* data;
};

void FUN_14243cb50(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_14243cb50

// @f4 0x14243cda0
namespace f4m_14243cda0 {
// The memory manager the pieces are given back to.  src: reasoned
class MemoryManager {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Deallocate(void* memory);  // src: reasoned
};

extern MemoryManager* DAT_146577eb0;

struct Group;

// A link in an intrusive list; parent is the group the link belongs to.  src: reasoned
struct GroupLink {
    GroupLink* prev;
    GroupLink* next;
    void* parent;
};

// Told when a member has no more groups.  src: reasoned
class MemberListener {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void OnReleased(struct Member* member);  // src: reasoned
};

// A list of groups that keeps up to two entries in place.  src: reasoned
struct SmallGroupList {
    uint64_t size;
    union {
        Group** heap;
        Group* local[2];
    } storage;
};

// Something that can be in several groups.  src: reasoned
struct Member {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    void* owner;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    MemberListener* listener;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    SmallGroupList groups;
    Group* activeGroup;
};

struct GroupWorld {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    void* groupSet;
};

struct GroupBucket {
    int64_t usedSize;
    uint64_t unknown08;
    uint64_t unknown10;
};

struct GroupOwner {
    GroupWorld* world;
    uint64_t unknown08;
    uint64_t unknown10;
    GroupBucket buckets[1];
};

struct GroupListHead {
    GroupLink* prev;
    GroupLink* next;
};

// src: reasoned
struct Group {
    GroupLink* prev;
    GroupLink* next;
    GroupOwner* owner;
    int32_t bucketIndex;
    uint32_t state;
    GroupListHead links;
    uint32_t capacity;
    uint32_t memberCount;
    Member** members;
    int64_t size;
    uint64_t unknown48;
    void* data;

    // Takes the group out of its owner, lets go of its members and, when asked, frees it.  src: reasoned
    void Release(Member* keep, bool release);
};

void FUN_14243bc70(void** groupSet, Group** group);
void FUN_14210ebf0(Member* member);
void FUN_14210ec90(Member* member);
void FUN_1423271e0(void* data);
// memmove, reached through its import thunk.
void* FUN_142936d6e(void* destination, const void* source, size_t size);

void Group::Release(Member* keep, bool release)
{
    Group* group = this;
    GroupOwner* owner = group->owner;
    group->prev->next = group->next;
    group->next->prev = group->prev;
    group->prev = (GroupLink*)-1;
    group->next = (GroupLink*)-1;
    owner->buckets[group->bucketIndex].usedSize -= group->size;

    if (group->state <= 1) {
        GroupLink* head = (GroupLink*)&group->links;
        for (GroupLink* link = group->links.next; link != head; link = link->next)
            link->parent = 0;
        head->prev = head;
        head->next = head;
    }

    if (group->state == 0) {
        void** groupSet = &group->owner->world->groupSet;
        Group* self = this;
        FUN_14243bc70(groupSet, &self);
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != keep)
                FUN_14210ebf0(member);
        }
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != keep) {
                SmallGroupList& groups = member->groups;
                Group** data = groups.size > 2 ? groups.storage.heap : groups.storage.local;
                for (uint64_t index = 0; index < groups.size; ++index) {
                    if (data[index] == this) {
                        data = groups.size > 2 ? groups.storage.heap : groups.storage.local;
                        FUN_142936d6e(&data[index], &data[index + 1], (groups.size - index - 1) * sizeof(Group*));
                        --groups.size;
                        if (groups.size == 2) {
                            Group** heap = groups.storage.heap;
                            Group** local = groups.storage.local;
                            local[0] = heap[0];
                            local[1] = heap[1];
                            DAT_146577eb0->Deallocate(heap);
                        }
                        break;
                    }
                }
                if (member->groups.size == 0 && member->owner == 0 && member->listener)
                    member->listener->OnReleased(member);
            }
        }
        for (uint32_t i = 0; i < group->memberCount; ++i) {
            Member* member = group->members[i];
            if (member != keep)
                FUN_14210ec90(member);
        }
    } else if (group->state == 1) {
        Member* member = group->members[0];
        if (member != keep) {
            member->activeGroup = 0;
            if (member->listener)
                member->listener->OnReleased(member);
        }
    }

    group->state = 2;
    if (release) {
        if (group->data)
            FUN_1423271e0(group->data);
        group->data = 0;
        DAT_146577eb0->Deallocate(group);
    }
}
}   // namespace f4m_14243cda0
