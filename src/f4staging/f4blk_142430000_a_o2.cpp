// src/f4staging/f4blk_142430000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14243a4c0
namespace f4m_14243a4c0 {
uint64_t FUN_1424354c0(uint64_t, uint64_t);

extern unsigned char DAT_142f1b250[];

void FUN_14243a4c0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1c95);
    if (value1 == 0) {
        return;
    }
    FUN_1424354c0(arg1, reinterpret_cast<uintptr_t>(DAT_142f1b250));
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c95) = 0;
    return;
}
}   // namespace f4m_14243a4c0

// @f4 0x14243a4f0
namespace f4m_14243a4f0 {
struct Surface;
struct FilterBuffer
{
    void* data;
    size_t capacity;
    size_t size;
};

struct FilterContext
{
    uint8_t filterState[0x1af8];
    FilterBuffer scratch;
    FilterBuffer coefficients;
};

struct FilterRegion
{
    Surface* surface;
    int32_t rowStride;
    int32_t pixelStride;
    int32_t channelCount;
    int32_t width;
    int32_t height;
};

void FUN_14242ffa0(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);
void FUN_1424306d0(const FilterRegion& region, float radius, FilterBuffer* coefficients, FilterBuffer* scratch);

void FUN_14243a4f0(FilterContext* context, Surface* surface, int32_t rowStride, int32_t pixelStride,
                  int32_t channelCount, int32_t width, int32_t height, float firstRadius, float secondRadius)
{
    {
        const FilterRegion firstRegion = {surface, rowStride, pixelStride, channelCount, width, height};
        FUN_14242ffa0(firstRegion, firstRadius, &context->coefficients, &context->scratch);

    }
    {
        const FilterRegion secondRegion = {surface, rowStride, pixelStride, channelCount, width, height};
        FUN_1424306d0(secondRegion, secondRadius, &context->coefficients, &context->scratch);
    }
}
}   // namespace f4m_14243a4f0

// @f4 0x14243a600
namespace f4m_14243a600 {
struct AllocInfo_14243a600 {
    uint32_t StatId;
};

struct MemoryHeap_14243a600 {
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
    virtual void* Alloc(uintptr_t size, const AllocInfo_14243a600* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo_14243a600* info);
};

extern MemoryHeap_14243a600* DAT_146577eb0;
extern uint8_t FUN_142040390(uintptr_t v);

struct RefBase_14243a600 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct VGS_14243a600 {
    uint8_t unk00[0x10];
    RefBase_14243a600 refBase;
    uint8_t unk18[0x20];
    uint64_t f38;
    uint16_t f40;
    uint8_t f42;
    uint8_t f43;
    uint16_t f44;
    uint16_t f46;
};
struct Val_14243a600 { VGS_14243a600* pObject; };
__forceinline uintptr_t HashVgs_14243a600(VGS_14243a600* p) {
    return p->f38 ^ (p->f38 >> 6) ^ (uintptr_t)p->f40 ^ (uintptr_t)p->f42 ^ (uintptr_t)p->f43 ^ (uintptr_t)p->f44 ^ (uintptr_t)p->f46;
}

struct Entry_14243a600 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Val_14243a600 Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        if (Value.pObject) { Value.pObject->refBase.Release(); }
        NextInChain = -2;
    }
};

struct TableType_14243a600 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_14243a600 {
    TableType_14243a600* pTable;

    __forceinline Entry_14243a600& E(uintptr_t index) {
        return *(((Entry_14243a600*)(pTable + 1)) + index);
    }
    void setRawCapacity(void* pmemAddr, uintptr_t newSize);
};

extern void FUN_1424339b0(HashSetBase_14243a600* self);
extern void FUN_142431120(HashSetBase_14243a600* self, void* pmemAddr, const Val_14243a600& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x14243a600
void HashSetBase_14243a600::setRawCapacity(void* pmemAddr, uintptr_t newSize) {
    if (newSize == 0) {
        FUN_1424339b0(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (FUN_142040390(newSize - 1) + 1);
    }

    HashSetBase_14243a600 newHash;
    newHash.pTable = 0;
    AllocInfo_14243a600 info;
    info.StatId = 2u;
    newHash.pTable = (TableType_14243a600*)DAT_146577eb0->AllocAutoHeap(pmemAddr, sizeof(TableType_14243a600) + sizeof(Entry_14243a600) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry_14243a600* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = HashVgs_14243a600(e->Value.pObject);
                FUN_142431120(&newHash, pmemAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_14243a600

// @f4 0x14243a790
namespace f4m_14243a790 {
// src: PC_PDB_2019 0x14243a790
namespace Scaleform { namespace Render {
class GlyphCache {
public:
    void strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                       unsigned int w, unsigned int h, float ratio, int bias);
};

void GlyphCache::strengthenImage(unsigned char* img, unsigned int pitch, unsigned int sx, unsigned int sy,
                               unsigned int w, unsigned int h, float ratio, int bias)
{
    if (ratio == 1.0f)
        return;
    for (unsigned int y = 0; y < h; y++) {
        unsigned char* p = img + (sy + y) * pitch + sx;
        for (unsigned int x = 0; x < w; x++, p++) {
            int v = (int)((float)(*p - bias) * ratio + 0.5f) + bias;
            if (v < 0) v = 0;
            else if (v > 255) v = 255;
            *p = (unsigned char)v;
        }
    }
}
}}
}   // namespace f4m_14243a790

// @f4 0x14243ac40
namespace f4m_14243ac40 {
struct Object;
struct Arg1;
struct Type2_0;
struct Arg2;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

struct Type2_0
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned __int64 a20[1];
};

struct Arg2
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_14243acc0(Object*, Arg1*, unsigned __int64);

unsigned char FUN_14243ac40(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	Type2_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 r0 = FUN_14243acc0(apThis, apArg1, (unsigned __int64)apArg1->u18 & v0->u8);
	if ((__int64)r0 >= 0)
	{
	if (apArg2)
	{
	unsigned __int64 v1 = r0 * 3;
	apArg2->u0 = v0->a20[v1];
	}
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14243ac40

// @f4 0x14243acc0
namespace f4m_14243acc0 {
// Strided view of a list of pointers used as the lookup key.
struct KeyList_14243acc0
{
    void* const* At(uint32_t i) const { return (void* const*)((const char*)data + i * stride); }

    void* const* data;      // 0x00
    uint32_t count;         // 0x08
    uint64_t stride;        // 0x10: bytes between elements
};

struct Object_14243acc0
{
    char pad00[0x34];
    uint32_t count;         // 0x34
    void** items;           // 0x38
};

inline bool operator==(Object_14243acc0* const& value, const KeyList_14243acc0& key)
{
    if (value->count != key.count)
        return false;
    for (uint32_t i = 0; i < value->count; ++i)
    {
        if (value->items[i] != *key.At(i))
            return false;
    }
    return true;
}

struct Entry_14243acc0
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    Object_14243acc0* value;        // 0x10
};

struct TableType_14243acc0
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_14243acc0 entries[1];     // 0x10
};

// Scaleform HashSetBase::findIndexCore keyed by a pointer list.
struct HashSet_14243acc0
{
    const Entry_14243acc0& E(uint64_t index) const { return pTable->entries[index]; }

    int64_t FUN_14243acc0(const KeyList_14243acc0& key, uint64_t hashValue) const;

    TableType_14243acc0* pTable;
};

int64_t HashSet_14243acc0::FUN_14243acc0(const KeyList_14243acc0& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const Entry_14243acc0* e = &E(index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->value == key)
            return index;
        index = e->nextInChain;
        if (index == (uint64_t)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}   // namespace f4m_14243acc0

// @f4 0x14243ae20
namespace f4m_14243ae20 {
struct Block_14243ae20
{
    char pad00[0x40];
    char* data;                 // 0x40
};

struct Source_14243ae20
{
    char pad00[0x48];
    uint32_t used;              // 0x48
    char pad4c[0x58 - 0x4c];
    uint32_t limit;             // 0x58
};

void FUN_14232f740(Source_14243ae20* source);

struct Range_14243ae20
{
    char* begin;                // 0x00
    uint64_t count;             // 0x08
    uint64_t stride;            // 0x10
    uint32_t hash;              // 0x18
};

struct Entry_14243ae20
{
    char pad00[0x28];
    int kind;                   // 0x28
    char pad2c[0x40 - 0x2c];
    Block_14243ae20* block;     // 0x40
    uint32_t count;             // 0x48
    uint32_t first;             // 0x4c
};

Range_14243ae20 FUN_14243ae20(Entry_14243ae20* self)
{
    Source_14243ae20* source = (Source_14243ae20*)self->block;
    if (source->limit < source->used)
        FUN_14232f740(source);
    uint32_t n = 1;
    if (self->kind != 2)
        n = self->count;
    Range_14243ae20 range;
    char* p = self->block->data + (uint64_t)self->first * 16 + 8;
    uint64_t h = 0;
    range.stride = 0x10;
    range.count = n;
    range.begin = p;
    if (n != 0)
    {
        uint64_t remaining = n;
        do
        {
            h ^= *(uint64_t*)p >> 5;
            p += 16;
        } while (--remaining != 0);
    }
    range.hash = (uint32_t)h;
    return range;
}
}   // namespace f4m_14243ae20

// @f4 0x14243af60
namespace f4m_14243af60 {
extern "C" {
void* FUN_14243bb10(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5);
}

// Node whose tail holds the linked record and whose head carries a vtable.
// src: layout inferred from this function's field offsets
struct RecordNode {
    void* vtable;          // +0x00
    char reserved04[0x28]; // +0x04
    uint32_t flag;         // +0x30
    char reserved34[0xD4]; // +0x34
};

// FUN_14243af60: forwards to the record visitor when the node is still live.
extern "C" void* FUN_14243af60(void* owner, void* context, RecordNode* node)
{
    if (node->flag != 0)
        return node;
    return FUN_14243bb10((char*)owner - 0x10, context, (char*)node + 0x48,
                         (char*)node + 0x108, node->vtable);
}
}   // namespace f4m_14243af60

// @f4 0x14243afe0
namespace f4m_14243afe0 {
namespace Scaleform {
class MemoryHeap;
template<class T, int Stat> struct AllocatorLH;
template<class T, class H> class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;
    size_t GetCachedHash(size_t) const { return HashValue; }
};
template<class T, class HashF, class AltHashF, class Alloc, class Entry> class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;
    template<class K> ptrdiff_t findIndexCore(const K& key, size_t hash) const {
        ptrdiff_t index = hash;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain == -2 || entry->GetCachedHash(pTable->SizeMask) != hash)
            return -1;
        for (;;) {
            if (entry->GetCachedHash(pTable->SizeMask) == hash && key == entry->Value)
                return index;
            index = entry->NextInChain;
            if (index == -1)
                return -1;
            entry = &pTable->Entries[index];
        }
    }
    template<class K> ptrdiff_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        size_t hash = AltHashF()(key);
        return findIndexCore(key, hash & pTable->SizeMask);
    }
public:
    template<class K> bool GetAlt(const K& key, T* result) const {
        ptrdiff_t index = findIndexAlt(key);
        if (index >= 0) {
            if (result)
                *result = pTable->Entries[index].Value;
            return true;
        }
        return false;
    }
};
template<class T> struct ListNode { T* pPrev; T* pNext; };
template<class T, class Node = T> class List { ListNode<Node> Root; };

namespace Render {
class Mesh;
class MeshStagingNode;
class RQCacheInterface;
template<class T> class StrideArray {
    T* Data;
    size_t Size, Stride;
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t index) const {
        return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(Data) + index * Stride);
    }
};
class MeshCacheListSet;
class MeshCacheItemUseNode;
class MeshBase;
class MeshCacheItem : public ListNode<MeshCacheItem> {
    MeshCacheListSet* pCacheList;
    unsigned ListType, MeshType;
    List<MeshCacheItemUseNode> UseNodes;
    unsigned HashKey, MeshCount;
    MeshBase** pMeshes;
public:
    struct MeshContent {
        StrideArray<MeshBase*> Meshes;
        unsigned HashKey;
        bool operator==(const MeshCacheItem* item) const;
    };
    class HashFunctor {
    public:
        size_t operator()(const MeshContent& content) const { return content.HashKey; }
    };
};
inline bool MeshCacheItem::MeshContent::operator==(const MeshCacheItem* item) const
{
    if (item->MeshCount != unsigned(Meshes.GetSize()))
        return false;
    for (unsigned i = 0; i < item->MeshCount; ++i)
        if (item->pMeshes[i] != Meshes[i])
            return false;
    return true;
}
class MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode> {
    MeshCacheItem* pMeshItem;
public:
    void SetMeshItem(MeshCacheItem* item);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch> {
public:
    MeshCacheItemUseNode CacheItem;
};

// The primary base exposes cache unlocking to the render queue; its spelling is inferred.
class CacheBase {
public:
    virtual ~CacheBase();
    virtual void UnlockBuffers() = 0;
};
class MeshCacheConfig {
public:
    virtual ~MeshCacheConfig();
};
struct MeshCacheParams {
    size_t MemReserve, MemLimit, MemGranularity, LRUTailSize;
    size_t StagingBufferSize, VBLockEvictSizeLimit;
    unsigned MaxBatchInstances, InstancingThreshold, NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch, MaxIndicesInBatch;
};
class MeshStagingBuffer {
    unsigned char* pBuffer;
    size_t BufferSize, TotalPinnedSize, PinSizeLimit;
    List<MeshStagingNode> StagingNodes;
};
class MeshCache : public CacheBase, public MeshCacheConfig {
    MemoryHeap* pHeap;
    RQCacheInterface* pRQCache;
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
    typedef MeshCacheItem::HashFunctor HashFunctor;
    HashSetBase<MeshCacheItem*, HashFunctor, HashFunctor, AllocatorLH<MeshCacheItem*, 2>,
                HashsetCachedEntry<MeshCacheItem*, HashFunctor> > MeshSet;
public:
    bool GetHashPrimitive(PrimitiveBatch* batch, MeshCacheItem::MeshContent& content);
};

// src: PC_PDB_2019 0x14243afe0
bool MeshCache::GetHashPrimitive(PrimitiveBatch* batch, MeshCacheItem::MeshContent& content)
{
    MeshCacheItem* item;
    if (!MeshSet.GetAlt(content, &item))
        return false;
    batch->CacheItem.SetMeshItem(item);
    return true;
}
}}
}   // namespace f4m_14243afe0
