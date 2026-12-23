// src/f4staging/f4blk_142520000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x142529020
namespace f4m_142529020 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData(item);
    }
    return index;
}
}   // namespace f4m_142529020

// @f4 0x1425290a0
namespace f4m_1425290a0 {
// BSPathBuilder::VirtualNodeSegment
struct BSPathBuilder_VirtualNodeSegment {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_VirtualNodeSegment& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::Add(const BSPathBuilder_VirtualNodeSegment& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_VirtualNodeSegment));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_VirtualNodeSegment*>(data)[index]) BSPathBuilder_VirtualNodeSegment(item);
    }
    return index;
}
}   // namespace f4m_1425290a0

// @f4 0x142529120
namespace f4m_142529120 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings(item);
    }
    return index;
}
}   // namespace f4m_142529120

// @f4 0x1425291a0
namespace f4m_1425291a0 {
class ScrapHeap;

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(bool&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BoolArrayScrap::Add(bool&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(bool));
    new (&static_cast<bool*>(data)[index]) bool(static_cast<bool&&>(item));
    return index;
}
}   // namespace f4m_1425291a0

// @f4 0x142529200
namespace f4m_142529200 {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData) */);
}
}   // namespace f4m_142529200

// @f4 0x142529240
namespace f4m_142529240 {
struct BSPathBuilder_VirtualNodeSegment;  // BSPathBuilder::VirtualNodeSegment
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSPathBuilder::VirtualNodeSegment) */);
}
}   // namespace f4m_142529240

// @f4 0x142529280
namespace f4m_142529280 {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings) */);
}
}   // namespace f4m_142529280

// @f4 0x142529340
namespace f4m_142529340 {
class Request_142529340
{
public:
    virtual ~Request_142529340();
    virtual uint32_t GetType();
    volatile long references;       // 0x08
};

struct HeapPath_142529340
{
    volatile long references;
};

extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned*) throw();
void FUN_14249c4f0(HeapPath_142529340*) throw();
uint32_t FUN_1424c2270() throw();

struct Inner_142529340
{
    char pad00[8];
};

bool FUN_142529420(Inner_142529340* inner, Request_142529340** request, HeapPath_142529340** path);

struct Factory_142529340
{
    char pad00[8];
    Inner_142529340 inner;       // 0x08

    bool FUN_142529340(Request_142529340** request, HeapPath_142529340** path);
};

bool Factory_142529340::FUN_142529340(Request_142529340** request, HeapPath_142529340** path)
{
    bool result;
    if (*request && (*request)->GetType() == FUN_1424c2270())
    {
        Request_142529340* object = *request;
        Request_142529340* temp = object;
        if (object)
            _InterlockedIncrement(&object->references);
        result = FUN_142529420(&inner, &temp, path);
        if (object && _InterlockedDecrement(&object->references) == 0)
            delete object;
    }
    else
        result = false;
    HeapPath_142529340* heap = *path;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        FUN_14249c4f0(heap);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(heap, false);
    }
    return result;
}
}   // namespace f4m_142529340

// @f4 0x142529420
namespace f4m_142529420 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned*) throw();

struct HeapPath_142529420
{
    volatile long references;
};
void FUN_14249c4f0(HeapPath_142529420*) throw();

class Request_142529420
{
public:
    virtual void* Delete(uint32_t flags) throw();
    volatile long references;       // 0x08
};

struct Location_142529420
{
    char pad[0x30];
};
void FUN_1424891c0(Location_142529420*) throw();

class BSPathBuilder
{
public:
    virtual ~BSPathBuilder() throw();
    Location_142529420 location;    // 0x08
    Request_142529420* request;     // 0x38
    HeapPath_142529420* solution;   // 0x40
};

BSPathBuilder::~BSPathBuilder() throw()
{
    HeapPath_142529420* heap = solution;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        FUN_14249c4f0(heap);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(heap, false);
    }
    Request_142529420* r = request;
    if (r && _InterlockedDecrement(&r->references) == 0)
        r->Delete(1);
    FUN_1424891c0(&location);
}

void FUN_1425205c0(void* self) throw();
bool FUN_142520750(void* self) throw();

bool FUN_142529420()
{
    uint64_t storage[0x60 / 8];
    FUN_1425205c0(storage);
    bool result = FUN_142520750(storage);
    ((BSPathBuilder*)storage)->BSPathBuilder::~BSPathBuilder();
    return result;
}
}   // namespace f4m_142529420

// @f4 0x1425294e0
namespace f4m_1425294e0 {
struct Element
{
    uint8_t unknown000[0x14];
    uint8_t flags;
    uint8_t unknown015[3];
};

struct Container
{
    uint8_t unknown000[0x28];
    Element* elements;
};

struct Reference
{
    Container* container;
    uint16_t index;
};

struct Filter
{
    uint8_t unknown000[0x50];
    uint32_t required;
    uint32_t forbidden;
};

struct Object
{
    uint8_t unknown000[8];
    Filter* filter;
};

bool FUN_1425294e0(Object* object, Reference* source, Reference* target)
{
    Element* targetElement = &target->container->elements[target->index];
    Element* sourceElement = &source->container->elements[source->index];
    if (sourceElement != NULL && targetElement != NULL)
    {
        Filter* filter = object->filter;
        uint8_t flags = targetElement->flags;
        if ((filter->forbidden & flags) == 0)
        {
            if ((filter->required & flags) == filter->required)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1425294e0

// @f4 0x142529530
namespace f4m_142529530 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142529530(bool enable);
};

void NiCamera::FUN_142529530(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142529530

// @f4 0x142529560
namespace f4m_142529560 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_142529560(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424891c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_142529560

// @f4 0x1425295d0
namespace f4m_1425295d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1425295d0(bool enable);
};

void NiCamera::FUN_1425295d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1425295d0

// @f4 0x142529600
namespace f4m_142529600 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142529600(bool enable);
};

void NiCamera::FUN_142529600(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142529600

// @f4 0x142529630
namespace f4m_142529630 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::NodeLocationData  // src: modding community (Buffout 4 PDB)
    void FUN_142488da0();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_142488da0();
        }
        ++item;
    }
}
}   // namespace f4m_142529630

// @f4 0x142529690
namespace f4m_142529690 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmeshInfo {
public:
    bool ContainsAdjacentMesh(uint32_t meshID) const;

private:
    uint32_t GetAdjacentMesh(uint16_t index) const
    {
        uint32_t adjacentMesh = 0;
        if (index < staticAdjacentCount) {
            if (staticAdjacentMeshes)
                adjacentMesh = staticAdjacentMeshes[index];
        } else {
            const uint16_t dynamicIndex = static_cast<uint16_t>(index - staticAdjacentCount);
            if (dynamicIndex < dynamicAdjacentMeshes.size)
                adjacentMesh = dynamicAdjacentMeshes[dynamicIndex];
        }
        return adjacentMesh;
    }

    char beforeAdjacentMeshes[0x18];
    uint32_t* staticAdjacentMeshes;
    BSTArray<uint32_t> dynamicAdjacentMeshes;
    char beforeStaticAdjacentCount[0x3a - 0x38];
    uint16_t staticAdjacentCount;
};

// src: PC_PDB_2019 0x142529690
bool BSNavmeshInfo::ContainsAdjacentMesh(uint32_t meshID) const
{
    const uint16_t count = static_cast<uint16_t>(staticAdjacentCount + dynamicAdjacentMeshes.size);
    bool adjacent = false;
    for (uint16_t index = 0; !adjacent && index < count; ++index)
        adjacent = GetAdjacentMesh(index) == meshID;
    return adjacent;
}
}   // namespace f4m_142529690

// @f4 0x142529720
namespace f4m_142529720 {
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocal;
    union { void* heap; uint64_t local[Bytes / 8]; };
    void* data() { return capacityAndLocal & 0x80000000u ? local : heap; }
};
struct FlagCost { unsigned int flag; float distance, time, cost; };
struct CostArray : BSTSmallArrayHeapAllocator<64>, BSTArrayBase {

};
struct Filters { CostArray costs; uint32_t required, excluded; };
struct Request {
    char requestData[0xdc];
    unsigned char movementFlags;
    bool FUN_1424c2ad0() const;
};
void FUN_142529720(Request* const& request, Filters& filters) {
    const unsigned char flags = request->movementFlags;
    bool noWater = !(flags & 2) && !(flags & 4) && !(flags & 8);
    bool noLand = !(flags & 1);
    if (noLand)
        filters.required |= 4;
    if (noWater)
        filters.excluded |= 4;
    if (!noLand && !noWater)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > allocator(&filters.costs);
        uint32_t index = filters.costs.AddUninitialized(allocator, filters.costs.capacityAndLocal & 0x7fffffff, sizeof(FlagCost));
        FlagCost& entry = static_cast<FlagCost*>(filters.costs.data())[index];
        entry.flag = 4;
        entry.distance = 1.0f;
        entry.time = 1.0f;
        entry.cost = 1.0f;
    }
    if (request->FUN_1424c2ad0())
        filters.excluded |= 1;
    if (!(request->movementFlags & 8))
        filters.excluded |= 0x10;
}
}   // namespace f4m_142529720

// @f4 0x142529840
namespace f4m_142529840 {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::~NodeLocationData  // src: modding community (Buffout 4 PDB)
    void FUN_1424891c0();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424891c0();
        ++item;
    }
}
}   // namespace f4m_142529840

// @f4 0x142529900
namespace f4m_142529900 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142529900(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142529900(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142529900

// @f4 0x142529a60
namespace f4m_142529a60 {
struct CollectionEntry
{
    uint64_t descriptorData[7];
};

struct EntryCollection
{
    const void* dispatch;
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;
    union
    {
        CollectionEntry* allocated;
        CollectionEntry inlineEntries[2];
    } storage;
    uint32_t count;

    uint32_t FUN_142529a60(const CollectionEntry* entry) const;
};

uint32_t EntryCollection::FUN_142529a60(const CollectionEntry* entry) const
{
    for (uint32_t index = 0; index < count; ++index)
    {
        const CollectionEntry* entries = usesInlineStorage ? storage.inlineEntries : storage.allocated;
        if (&entries[index] == entry)
            return index;
    }
    return uint32_t(-1);
}
}   // namespace f4m_142529a60

// @f4 0x142529ab0
namespace f4m_142529ab0 {
struct Object_142529ab0
{
    uint32_t FUN_142529ab0() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 1; // 0x2B
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_142529ab0::FUN_142529ab0() const
{
    return flag;
}
}   // namespace f4m_142529ab0

// @f4 0x142529ac0
namespace f4m_142529ac0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt2BBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[43]) & 0x1;
}
}   // namespace f4m_142529ac0

// @f4 0x142529ad0
namespace f4m_142529ad0 {
// Answers whether the 16-bit count at offset 0x58 is below the 16-bit limit at offset 0x3A.
bool FUN_142529ad0(const void* object)
{
    const char* bytes = static_cast<const char*>(object);
    return *reinterpret_cast<const unsigned short*>(bytes + 0x58) < *reinterpret_cast<const unsigned short*>(bytes + 0x3A);
}
}   // namespace f4m_142529ad0

// @f4 0x142529ae0
namespace f4m_142529ae0 {
extern "C" uint64_t FUN_142529ae0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_142529ae0

// @f4 0x142529b00
namespace f4m_142529b00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_142529b00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_142529b00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 12);
}
}   // namespace f4m_142529b00

// @f4 0x142529b40
namespace f4m_142529b40 {
class BSScrapArrayAllocator
{
public:
    void *data;
    uint64_t capacity;
    void *heap;
};

struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10d50(BSTArrayBase *base, BSTArrayBase::IAllocatorFunctor *allocator, uint32_t capacity, uint32_t itemSize);

void FUN_142529b40(ScrapArray *array, uint32_t capacity, uint32_t size)
{
    array->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    if (FUN_141b10d50(&array->base, &allocator, capacity > size ? capacity : size, 4) && size)
        array->base.size = size;
}
}   // namespace f4m_142529b40

// @f4 0x142529ba0
namespace f4m_142529ba0 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries_142529ba0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_142529ba0

// @f4 0x142529c00
namespace f4m_142529c00 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor1ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x1) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_142529c00

// @f4 0x142529c60
namespace f4m_142529c60 {
struct Elem_142529c60
{
    uint32_t a, b, c, d;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Elem_142529c60* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_142529c60 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_142529c60(ScrapArray_142529c60* array, uint32_t index, const Elem_142529c60* item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = FUN_141b10e10(&array->base, &functor, data, cap, index, sizeof(Elem_142529c60));
    if (ok) {
        new (array->data + index) Elem_142529c60(*item);
    }
    return ok;
}
}   // namespace f4m_142529c60

// @f4 0x142529cf0
namespace f4m_142529cf0 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_142529cf0(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_142529cf0

// @f4 0x142529d30
namespace f4m_142529d30 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_142529d30(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_142529d30

// @f4 0x142529d60
namespace f4m_142529d60 {
// Does nothing (an empty override or callback).
void FUN_142529d60()
{
}
}   // namespace f4m_142529d60

// @f4 0x142529d70
namespace f4m_142529d70 {
struct Obj { char m_pad[1]; };
Obj* FUN_142529d70(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_142529d70

// @f4 0x142529d80
namespace f4m_142529d80 {
// An object with packed flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    uint32_t FUN_142529d80() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::FUN_142529d80() const
{
    return (bits >> 8) & 1;
}
}   // namespace f4m_142529d80

// @f4 0x142529d90
namespace f4m_142529d90 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142529e00(void*);

void FUN_142529d90(Object* apArg1)
{
    FUN_142529e00(&apArg1->m8);
}
}   // namespace f4m_142529d90

// @f4 0x142529da0
namespace f4m_142529da0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_142529da0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_142529da0

// @f4 0x142529e00
namespace f4m_142529e00 {
struct HashEntry_142529e00
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry_142529e00* next;        // 0x10: null when the slot is empty
};

struct HashTable_142529e00
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_142529e00* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry_142529e00* entries;     // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_142529e00* Find_142529e00(HashTable_142529e00* table, HashEntry_142529e00* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_142529e00* result = 0;
    if (entries)
    {
        HashEntry_142529e00* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool FUN_142529e00(HashTable_142529e00* table, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_142529e00* entry = Find_142529e00(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace f4m_142529e00

// @f4 0x142529ed0
namespace f4m_142529ed0 {
void FUN_142529ed0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_142529ed0

// @f4 0x142529f40
namespace f4m_142529f40 {
void FUN_1424891c0(void* item);  // destroys one 0x38-byte item

struct Item_142529f40 {
    char bytes[0x38];
};

struct Array_142529f40 {
    Item_142529f40* data;
    void* unused8;
    uint32_t count;
};

// Removes the last 0x38-byte item of the array: destroys it with FUN_1424891c0, then lowers the count.
void FUN_142529f40(Array_142529f40* array)
{
    FUN_1424891c0(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace f4m_142529f40

// @f4 0x142529fe0
namespace f4m_142529fe0 {
extern "C" {
bool __fastcall FUN_141b112d0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_142529630(void*, uint32_t, uint32_t);
void __fastcall FUN_142529840(void*, uint32_t, uint32_t);
void __fastcall FUN_1424891c0(void*);
}

struct ArrElem {
    uint8_t data[0x40];
    __forceinline ~ArrElem() {
        FUN_1424891c0(this);
    }
};

struct ArrAlloc {
    void* scrapHeap;
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x142529fe0
    bool FUN_142529fe0(uint32_t newSize);
};

bool DynArray::FUN_142529fe0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b112d0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11360(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_142529630(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_142529840(this, newSize, size - newSize);
    } else {
        FUN_142529630(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_142529fe0
