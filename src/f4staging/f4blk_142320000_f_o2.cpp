// src/f4staging/f4blk_142320000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x14232f110
namespace f4m_14232f110 {
// src: PC_PDB_2019 0x14232f110
// Scaleform::HashSetBase<PrimitiveFill*, PtrHashFunctor, PtrHashFunctor, AllocatorLH<PrimitiveFill*, 2>,
//                        HashsetCachedEntry<PrimitiveFill*, PtrHashFunctor> >::setRawCapacity

namespace Scaleform
{
    class MemoryHeap
    {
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
        virtual void Free(void* ptr);                                              // +0x60
        virtual void v13();
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const void* info); // +0x70
    };

    struct AllocInfo
    {
        unsigned int StatId;
        AllocInfo(unsigned int statId) : StatId(statId) {}
    };

    struct VertexFormat;

    struct PrimitiveFillData
    {
        int Type;
        const VertexFormat* pFormat;

        size_t GetHashValue() const;
    };

    struct RefCountImplCore
    {
        void* vtable;
        volatile int RefCount;
    };

    struct PrimitiveFill
    {
        RefCountImplCore base;
        PrimitiveFillData Data; // +0x10
    };

    struct FillEntry
    {
        intptr_t NextInChain;
        size_t HashValue;
        PrimitiveFill* Value;

        bool IsEmpty() const { return NextInChain == -2; }
        void Clear() { NextInChain = -2; }
    };

    struct FillTable
    {
        size_t EntryCount;
        size_t SizeMask;
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

unsigned char FUN_142040390(uint64_t value);
size_t FUN_14232d070(const Scaleform::PrimitiveFillData* data);
void FUN_14232c030(void* set);

struct PrimitiveFillHashSet
{
    Scaleform::FillTable* pTable;

    Scaleform::FillEntry& E(size_t index)
    {
        return reinterpret_cast<Scaleform::FillEntry*>(pTable + 1)[index];
    }

    void FUN_142329ad0(void* pheapAddr, Scaleform::PrimitiveFill* const& key, size_t hashValue);
    void FUN_14232f110(void* pheapAddr, size_t newSize);
};

void PrimitiveFillHashSet::FUN_14232f110(void* pheapAddr, size_t newSize)
{
    if (newSize == 0)
    {
        FUN_14232c030(this);
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = FUN_142040390(newSize - 1) + 1;
        newSize = size_t(1) << bits;
    }

    PrimitiveFillHashSet newHash;
    newHash.pTable = 0;
    Scaleform::AllocInfo info(2);
    newHash.pTable = static_cast<Scaleform::FillTable*>(
        DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(Scaleform::FillTable) + sizeof(Scaleform::FillEntry) * newSize,
                                     &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    size_t i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Scaleform::FillEntry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.FUN_142329ad0(pheapAddr, e->Value, FUN_14232d070(&e->Value->Data));
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}   // namespace f4m_14232f110

// @f4 0x14232f260
namespace f4m_14232f260 {
// Does nothing (an empty override or callback).
void FUN_14232f260()
{
}
}   // namespace f4m_14232f260

// @f4 0x14232f740
namespace f4m_14232f740 {
void FUN_14232f740(int64_t argument1)



{

  uint64_t *value1;

  uint32_t value2;

  

  value2 = *(uint32_t *)(argument1 + 0x48);

  if (*(uint32_t *)(argument1 + 0x58) < value2) {

    for (value1 = *(uint64_t **)(argument1 + 0x28); value1 != (uint64_t *)(argument1 + 0x28);

        value1 = (uint64_t *)*value1) {

      value2 = value2 - *(int *)(value1 + 9);

      *(uint32_t *)((int64_t)value1 + 0x4c) = value2;

      if (value2 < *(uint32_t *)(argument1 + 0x58)) break;

    }

    *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument1 + 0x48);

  }

  return;

}
}   // namespace f4m_14232f740

// @f4 0x14232f770
namespace f4m_14232f770 {
struct Object_14232f770
{
    Object_14232f770* FUN_14232f770(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object_14232f770* Object_14232f770::FUN_14232f770(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
}   // namespace f4m_14232f770

// @f4 0x14232f780
namespace f4m_14232f780 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields10And0And8(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    return fields;
}
}   // namespace f4m_14232f780

// @f4 0x14232f790
namespace f4m_14232f790 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    fields[24] = 0;
    return fields;
}
}   // namespace f4m_14232f790

// @f4 0x14232f7b0
namespace f4m_14232f7b0 {
// src: PC_PDB_2019 0x14232f7b0
struct Processor
{
    volatile uint64_t f00;    // 0x00
    volatile uint64_t f08;    // 0x08
    volatile uint64_t f10;    // 0x10
    volatile uint32_t f18;    // 0x18
    volatile uint64_t f20;    // 0x20
    volatile uint64_t f28;    // 0x28
    volatile uint32_t f30;    // 0x30
    volatile uint64_t f38;    // 0x38
    volatile uint32_t f40;    // 0x40
    volatile uint64_t f48;    // 0x48
    uint8_t pad50[0xb8];      // 0x50..0x107
    volatile uint64_t f108;   // 0x108

    Processor(void* queue, void* hal);
};

Processor::Processor(void* queue, void* hal)
{
    f00 = (uint64_t)hal;
    f18 = 0;
    f08 = 0;
    f10 = 0;
    f28 = 0;
    f30 = 0;
    f20 = (uint64_t)queue;
    f38 = 0;
    f40 = 0;
    f48 = 0;
    f108 = 0;
}
}   // namespace f4m_14232f7b0

// @f4 0x14232f7f0
namespace f4m_14232f7f0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* object);
};

struct ObjectHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern VirtualObject* DAT_146577eb0;

void FUN_14232f7f0(ObjectHolder* holder)
{
    void* object = holder->unknown008;
    if (object != NULL)
    {
        DAT_146577eb0->unknown060(object);
        holder->unknown008 = NULL;
    }
}
}   // namespace f4m_14232f7f0

// @f4 0x14232f820
namespace f4m_14232f820 {
// Does nothing (an empty override or callback).
void FUN_14232f820()
{
}
}   // namespace f4m_14232f820

// @f4 0x14232f830
namespace f4m_14232f830 {
// A 12-byte record: a pointer and a 32-bit value.
struct PointerAndValue_14232f830
{
	void* m_pointer;       // 00
	unsigned int m_value;  // 08

	void FUN_14232f830(const PointerAndValue_14232f830& a_other);
};

// Copies the pointer and the value from another record.
void PointerAndValue_14232f830::FUN_14232f830(const PointerAndValue_14232f830& a_other)
{
	m_pointer = a_other.m_pointer;
	m_value = a_other.m_value;
}
}   // namespace f4m_14232f830

// @f4 0x14232f840
namespace f4m_14232f840 {
// An object with a 32-bit value at +0x8.
struct Keyed_14232f840
{
	void* unk00;  // 00
	int m_key;    // 08

	bool FUN_14232f840(const Keyed_14232f840& a_other) const;
};

// True when the two objects carry different keys.
bool Keyed_14232f840::FUN_14232f840(const Keyed_14232f840& a_other) const
{
	return m_key != a_other.m_key;
}
}   // namespace f4m_14232f840

// @f4 0x14232f850
namespace f4m_14232f850 {
struct Container {
    uint32_t count;
};

struct Iterator {
    Container* container;
    uint32_t index;
};

void FUN_14232f850(Iterator* it)
{
    it->index++;
    if (it->index == it->container->count) {
        it->index = 0;
    }
}
}   // namespace f4m_14232f850

// @f4 0x14232f870
namespace f4m_14232f870 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct BufferList
{
    uint32_t count;
    uint8_t unknown004[4];
    Entry* entries;
    uint8_t unknown010[4];
    uint32_t index;
};

void FUN_14232f870(BufferList* object)
{
    uint32_t index = object->index;
    Entry* entry = &object->entries[index];
    entry->unknown000 = 0;
    entry->unknown008 = 0;
    if (++object->index == object->count)
        object->index = 0;
}
}   // namespace f4m_14232f870

// @f4 0x14232f8a0
namespace f4m_14232f8a0 {
struct Object_14232f8a0
{
    bool FUN_14232f8a0() const;

    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Compares the field with zero.
bool Object_14232f8a0::FUN_14232f8a0() const
{
    return value != 0;
}
}   // namespace f4m_14232f8a0

// @f4 0x14232f8b0
namespace f4m_14232f8b0 {
struct Inner_14232f8b0 {
    virtual void v0();
    virtual void v1();
    virtual int GetValue();
};

struct Owner_14232f8b0 {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual Inner_14232f8b0* GetInner();
};

struct Source_14232f8b0 {
    char pad0[0x14];
    uint32_t value;
};

struct Self_14232f8b0 {
    Owner_14232f8b0* owner;     // 0x00
    char pad08[0x20 - 0x8];
    Source_14232f8b0* source;   // 0x20
    uint32_t count;             // 0x28
    char pad2c[0x38 - 0x2c];
    Source_14232f8b0* cached;   // 0x38
    uint32_t cachedValue;       // 0x40
};

void FUN_14243df60(Inner_14232f8b0* inner, void* target);

void FUN_14232f8b0(Self_14232f8b0* self)
{
    Inner_14232f8b0* inner = self->owner->GetInner();
    self->count = inner->GetValue();
    FUN_14243df60(inner, &self->pad08);
    Source_14232f8b0* s = self->source;
    uint32_t v = s->value;
    self->cached = s;
    self->cachedValue = v;
}
}   // namespace f4m_14232f8b0

// @f4 0x14232f950
namespace f4m_14232f950 {
struct Object;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0xb8];
	unsigned __int64 u108;
};

void FUN_14232fa60(Object*, unsigned int);

void FUN_14232f950(Object* apThis)
{
	FUN_14232fa60(apThis, 2);
	apThis->u48 = 0;
	apThis->u108 = 0;
}
}   // namespace f4m_14232f950

// @f4 0x14232f9c0
namespace f4m_14232f9c0 {
extern void* DAT_146577eb0;

namespace Scaleform {
namespace Render {

struct RenderQueueItem {
    uint64_t unk00;
    uint64_t unk08;
};

class RenderQueue {
public:
    uint32_t QueueSize;
    uint32_t pad04;
    RenderQueueItem* pQueue;
    uint32_t QueueHead;
    uint32_t QueueTail;
    bool HeadReserved;

    bool Initialize(uint64_t itemCount);
};

}
}

// src: PC_PDB_2019 0x14232f9c0
bool Scaleform::Render::RenderQueue::Initialize(uint64_t itemCount)
{
    if (itemCount < 2)
        return false;

    void* allocator = DAT_146577eb0;
    uint64_t bytes = itemCount << 4;
    void** vtable = *(void***)allocator;
    void* queue = ((void* (*)(void*, void*, uint64_t, uint32_t))vtable[0x70 / 8])(allocator, this, bytes, 0);

    QueueSize = static_cast<uint32_t>(itemCount);
    pQueue = static_cast<RenderQueueItem*>(queue);

    if (!queue)
        return false;

    uint32_t index = 0;
    while (index < QueueSize) {
        RenderQueueItem* item = pQueue + index;
        ++index;
        item->unk00 = 0;
        item->unk08 = 0;
    }

    return true;
}
}   // namespace f4m_14232f9c0

// @f4 0x14232fa60
namespace f4m_14232fa60 {
// src: PC_PDB_2019 0x14232fa60 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, enums, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        class HAL;
        class CacheBase;
        class RenderQueueProcessor;

        // src: PDB 1.10.155 (enum)
        struct MeshCache
        {
            enum QueueMode
            {
                QM_WaitForFences = 0,
                QM_ExtendLocks = 1
            };
        };

        // src: PDB 1.10.155 (members, AreCachesLocked, UnlockCaches)
        class RQCacheInterface
        {
        public:
            bool AreCachesLocked() const { return LockFlags != 0; }
            void UnlockCaches();

            CacheBase* pCaches[2];
            unsigned int LockFlags;
        };

        // src: PDB 1.10.155 (members, enum, Prepare, virtual slots)
        class RenderQueueItem
        {
        public:
            enum QIPrepareResult
            {
                QIP_Done = 0,
                QIP_NeedCache = 1
            };

            class Interface
            {
            public:
                virtual ~Interface();
                virtual QIPrepareResult Prepare(RenderQueueItem& item, RenderQueueProcessor& processor, bool wait);
                virtual void EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& processor);
            };

            QIPrepareResult Prepare(RenderQueueProcessor& processor, bool wait)
            {
                return pImpl->Prepare(*this, processor, wait);
            }

            Interface* pImpl;
            void* Data;
        };

        // src: PDB 1.10.155 (members, Iterator, GetHead)
        class RenderQueue
        {
        public:
            class Iterator
            {
            public:
                Iterator(RenderQueue* queue, unsigned int position) : pQueue(queue), QueuePos(position) {}

                bool operator!=(const Iterator& other) const { return QueuePos != other.QueuePos; }

                void operator++()
                {
                    QueuePos++;
                    if (QueuePos == pQueue->QueueSize)
                    {
                        QueuePos = 0;
                    }
                }

                RenderQueueItem* GetItem() const { return pQueue->pQueue + QueuePos; }

                RenderQueue* pQueue;
                unsigned int QueuePos;
            };

            Iterator GetHead() { return Iterator(this, QueueHead); }

            unsigned int QueueSize;
            RenderQueueItem* pQueue;
            unsigned int QueueHead;
            unsigned int QueueTail;
            bool HeadReserved;
        };

        // src: PDB 1.10.155 (members, enums, ProcessQueue, drawProcessedPrimitives)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessMode
            {
                QPM_Any = 0,
                QPM_One = 1,
                QPM_All = 2
            };

            enum QueueProcessFilter
            {
                QPF_All = 0,
                QPF_CacheableOnly = 1
            };

            void ProcessQueue(QueueProcessMode mode);

        private:
            void drawProcessedPrimitives();

        public:
            HAL* pHAL;
            RQCacheInterface Caches;
            RenderQueue& Queue;
            MeshCache::QueueMode QueueMode;
            QueueProcessFilter QueuePrepareFilter;
            QueueProcessFilter QueueEmitFilter;
            RenderQueue::Iterator CurrentItem;
            unsigned char PrepareItemBufferBytes[192];
            unsigned char EmitItemBufferBytes[64];
        };

        void RenderQueueProcessor::ProcessQueue(QueueProcessMode mode)
        {
            bool wait = false;

            // with fences the items wait for the cache; with extended locks any held lock is let go first
            if (mode != QPM_Any)
            {
                if (QueueMode == MeshCache::QM_WaitForFences)
                {
                    wait = true;
                }
                else if (Caches.AreCachesLocked())
                {
                    Caches.UnlockCaches();
                }
            }

            while (CurrentItem != Queue.GetHead())
            {
                RenderQueueItem* item = CurrentItem.GetItem();
                RenderQueueItem::QIPrepareResult prepared;

                // draw what is ready until the item reports it is done
                while ((prepared = item->Prepare(*this, wait)) != RenderQueueItem::QIP_Done)
                {
                    if (prepared == RenderQueueItem::QIP_NeedCache)
                    {
                        wait = true;
                    }
                    drawProcessedPrimitives();
                }

                if (mode == QPM_One)
                {
                    wait = false;
                }
                ++CurrentItem;
            }

            if (QueueMode != MeshCache::QM_ExtendLocks || !Caches.AreCachesLocked())
            {
                drawProcessedPrimitives();
            }
        }
    }
}
}   // namespace f4m_14232fa60

// @f4 0x14232fb80
namespace f4m_14232fb80 {
struct FUN_14232fb80_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" void* FUN_14232fb80(FUN_14232fb80_Struct* self)
{
    uint32_t r9d = self->unk10;
    uint32_t edx = self->unk14;
    if (r9d <= edx) {
        if (edx - r9d == 1) {
            return nullptr;
        }
    } else {
        if (self->unk00 + edx == r9d + 1) {
            return nullptr;
        }
    }
    self->unk18 = 1;
    return reinterpret_cast<uint8_t*>(self->unk08) + (static_cast<uint64_t>(r9d) << 4);
}
}   // namespace f4m_14232fb80

// @f4 0x14232fbc0
namespace f4m_14232fbc0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* object);
};

struct ObjectHolder
{
    uint8_t unknown000[8];
    void* unknown008;
};

extern VirtualObject* DAT_146577eb0;

void FUN_14232fbc0(ObjectHolder* holder)
{
    void* object = holder->unknown008;
    if (object != NULL)
    {
        DAT_146577eb0->unknown060(object);
        holder->unknown008 = NULL;
    }
}
}   // namespace f4m_14232fbc0

// @f4 0x14232fbf0
namespace f4m_14232fbf0 {
struct Cls_14232fbf0 {
    void* ptr00;
    void* ptr08;
    uint32_t flags10;
    uint32_t unk14;
};

extern "C" void FUN_14232fbf0(Cls_14232fbf0* self)
{
    uint32_t bit = 1;
    Cls_14232fbf0* p = self;
    uint32_t* flags = &self->flags10;
    uint64_t count = 2;
    do {
        if ((*flags & bit) != 0) {
            void* obj = p->ptr00;
            if (obj != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(obj);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
            }
        }
        bit = (bit << 1) | (bit >> 31);
        p = reinterpret_cast<Cls_14232fbf0*>(reinterpret_cast<uint8_t*>(p) + 8);
        --count;
    } while (count != 0);
}
}   // namespace f4m_14232fbf0

// @f4 0x14232fc50
namespace f4m_14232fc50 {
namespace Scaleform {
namespace Render {

class HAL;
class RenderQueueItem;
class RenderQueueProcessor;

// src: PC_PDB_2019, cache base type
class CacheBase
{
public:
    virtual ~CacheBase();
    virtual void UnlockBuffers(); // src: PC_PDB_2019, mesh and glyph cache overrides
};

// src: PC_PDB_2019, UnlockCaches
class RQCacheInterface
{
public:
    enum { CacheCount = 2 }; // src: Reasoned name for the number of registered caches.
    CacheBase* pCaches[CacheCount]; // src: Reasoned name for the registered caches.
    unsigned LockFlags; // src: Reasoned name for the per-cache lock mask.

    // src: Reasoned name for releasing the caches selected by the lock mask.
    void UnlockLockedCaches()
    {
        CacheBase** cache = pCaches;
        for (size_t cacheIndex = 0; cacheIndex < CacheCount; ++cacheIndex, ++cache) {
            if ((LockFlags & (1u << cacheIndex)) != 0 && *cache)
                (*cache)->UnlockBuffers();
        }
    }
};

// src: PC_PDB_2019, ReserveHead and primitive bundle overrides
class RenderQueueItem
{
public:
    enum QIPrepareResult : int;

    class Interface
    {
    public:
        virtual ~Interface();
        virtual QIPrepareResult Prepare(RenderQueueItem& item,
                                        RenderQueueProcessor& processor, bool waitForCache);
        virtual void EmitToHAL(RenderQueueItem& item, RenderQueueProcessor& processor);
    };

    Interface* pInterface; // src: Reasoned name for the item's operations.
    void* pData; // src: Reasoned name for the item's payload.
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class RenderQueue
{
public:
    class Iterator
    {
    public:
        RenderQueue* pQueue; // src: Reasoned name for the iterated queue.
        unsigned Index; // src: Reasoned name for the cursor's position.
    };

    // src: Reasoned names for a ring buffer's capacity, storage and cursors.
    unsigned QueueSize;
    RenderQueueItem* pQueue;
    unsigned Head;
    unsigned Tail;
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class MeshCache
{
public:
    enum QueueMode : int;
};

class RQPrepareBuffer
{
public:
    void* pItem; // src: Reasoned name for the item being prepared.
};

class RQEmitBuffer
{
public:
    void* pItem; // src: Reasoned name for the item being emitted.
};

// src: PC_PDB_2019, RenderQueueProcessor layout
class RenderQueueProcessor
{
    enum QueueProcessFilter : int;

    HAL* pHAL;
    RQCacheInterface Caches;
    RenderQueue& Queue;
    MeshCache::QueueMode QueueMode;
    QueueProcessFilter QueuePrepareFilter;
    QueueProcessFilter QueueEmitFilter;
    RenderQueue::Iterator CurrentItem;
    union
    {
        RQPrepareBuffer PrepareItemBuffer;
        std::aligned_storage<192, 8>::type PrepareItemBufferBytes;
    };
    union
    {
        RQEmitBuffer EmitItemBuffer;
        std::aligned_storage<64, 8>::type EmitItemBufferBytes;
    };

    void drawProcessedPrimitives();
};

// src: PC_PDB_2019 0x14232fc50
void RenderQueueProcessor::drawProcessedPrimitives()
{
    RenderQueue& queue = Queue;
    if (Caches.LockFlags != 0)
        Caches.UnlockLockedCaches();

    while (queue.Tail != CurrentItem.Index) {
        RenderQueueItem& item = queue.pQueue[queue.Tail];
        item.pInterface->EmitToHAL(item, *this);
        RenderQueueItem& released = queue.pQueue[queue.Tail];
        released.pInterface = nullptr;
        released.pData = nullptr;
        ++queue.Tail;
        if (queue.Tail == queue.QueueSize)
            queue.Tail = 0;
    }

    if (CurrentItem.Index != queue.Head) {
        RenderQueueItem& item = queue.pQueue[queue.Tail];
        item.pInterface->EmitToHAL(item, *this);
    }

    PrepareItemBuffer.pItem = nullptr;
    EmitItemBuffer.pItem = nullptr;
}

}
}
}   // namespace f4m_14232fc50

// @f4 0x14232fd40
namespace f4m_14232fd40 {
void FUN_1423259f0(void* apThis);

void* FUN_14232fd40(void* apThis)
{
	FUN_1423259f0(apThis);
	return apThis;
}
}   // namespace f4m_14232fd40
