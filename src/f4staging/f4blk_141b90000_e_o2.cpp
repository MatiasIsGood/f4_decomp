// src/f4staging/f4blk_141b90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141b9e0b0
namespace f4m_141b9e0b0 {
// Per-draw data: the first vertex index of the draw and its primitive count.
class BSGeometrySegmentData
{
public:
    struct DrawData
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
    };

    char pad0[0x20];
    DrawData* pSegmentDrawData; // 0x20
    unsigned int uiNumDraws;    // 0x28

    void MergeOverlappingDraws();
};

// src: PC_PDB_2019 0x141b9e0b0
void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (uiNumDraws <= 1)
        return;

    for (unsigned int i = uiNumDraws - 1; i > 0; i--)
    {
        unsigned int curStart = pSegmentDrawData[i].uiStartIndex / 3;
        DrawData* pPrev = &pSegmentDrawData[i - 1];
        unsigned int prevEnd = pSegmentDrawData[i - 1].uiStartIndex / 3 + pPrev->uiNumPrimitives;

        if (prevEnd < curStart)
            continue;

        unsigned int curEnd = curStart + pSegmentDrawData[i].uiNumPrimitives;
        unsigned int start = pPrev->uiStartIndex < pSegmentDrawData[i].uiStartIndex ? pPrev->uiStartIndex : pSegmentDrawData[i].uiStartIndex;
        unsigned int end = prevEnd > curEnd ? prevEnd : curEnd;

        pPrev->uiStartIndex = start;
        pPrev->uiNumPrimitives = end - start / 3;
        uiNumDraws--;
    }
}
}   // namespace f4m_141b9e0b0

// @f4 0x141b9e150
namespace f4m_141b9e150 {
// src: PDB 1.10.155
struct BSGeometrySegmentData;

extern "C"
{
    extern unsigned char DAT_145c08ef8[]; // SegmentBoneDefaultC
    extern unsigned char DAT_145c08f00[]; // SegmentBoneDisabledC
    void FUN_141b9a670(void* arFlagData, unsigned int nameIndex, const unsigned char* boneName);
}

// src: PDB 1.10.155
struct BSGeometrySegment
{
    char pad0[8];
    unsigned int uiParentArrayIndex;
    unsigned int uiChildCount;
    unsigned char ucDisabledCount;
    char pad11[3];
};

// src: PDB 1.10.155
struct BSGeometrySegmentData
{
    char niObjectBase[0x10];
    void* spSharedData;
    BSGeometrySegment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// BSGeometrySegmentData::StoreSegmentState  // src: PDB 1.10.155
void FUN_141b9e150(BSGeometrySegmentData* thisPtr, void* arFlagData)
{
    unsigned int v2 = 0;
    int v3 = -1;
    int i = 0;

    for (v2 = 0; v2 < thisPtr->uiTotalNumSegments; ++v2)
    {
        unsigned int v8 = 0xFF;
        if (thisPtr->pSegments[v2].uiParentArrayIndex == 0xFFFFFFFFu)
        {
            i = 0;
            ++v3;
        }
        else
        {
            v8 = (unsigned int)i;
            ++i;
        }
        if (thisPtr->pSegments[v2].uiChildCount == 0)
        {
            unsigned int uiSegToZeroMap;
            if (v3 == 0)
                uiSegToZeroMap = thisPtr->uiSegToZeroMap;
            else
                uiSegToZeroMap = (unsigned int)v3;

            const unsigned char* boneName =
                (thisPtr->pSegments[v2].ucDisabledCount == 0) ? DAT_145c08ef8 : DAT_145c08f00;

            FUN_141b9a670(arFlagData, ((unsigned char)v8 | ((unsigned int)(unsigned char)uiSegToZeroMap << 8)) << 8, boneName);
        }
    }
}
}   // namespace f4m_141b9e150

// @f4 0x141b9e210
namespace f4m_141b9e210 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(HeapManager *, unsigned *);
extern void *FUN_141b0efd0(HeapManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(HeapManager *, void *, bool);
struct SegmentStorage {
  static void *operator new[](size_t bytes) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
  }
  static void operator delete[](void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
  }
};
struct Segment : SegmentStorage {
  unsigned start, count, parent, children;
  bool enabled;
  Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
};
struct SegmentRange : SegmentStorage {
  unsigned start, count;
};
struct SegmentMapping {
  char metadata[0x14];
  unsigned count;
  unsigned *ids;
};
struct BSGeometrySegmentData {
  char state[0x10];
  SegmentMapping *mapping;
  Segment *segments;
  SegmentRange *ranges;
  unsigned rangeCount, groupCount, totalCount, triangleCount, wrapIndex;
  unsigned short flags;
  unsigned index(unsigned i) const {
    if (i == wrapIndex)
      i = 0;
    unsigned result = ~0u;
    if (i < groupCount)
      result = mapping ? mapping->ids[i] : i;
    return result;
  }
};
void FUN_141b9e210(BSGeometrySegmentData *data, unsigned groups,
                   unsigned triangles) {
  delete[] data->segments;
  delete[] data->ranges;
  data->segments = 0;
  data->ranges = 0;
  data->groupCount = groups;
  data->totalCount = data->mapping ? data->mapping->count : groups;
  if (data->totalCount) {
    data->segments = new Segment[data->totalCount];
    for (unsigned i = 0; i < data->totalCount; ++i)
      data->segments[i].enabled = true;
    for (unsigned i = 0; i < data->groupCount; ++i) {
      unsigned id = data->index(i);
      Segment &s = data->segments[id];
      s.parent = ~0u;
      if (data->mapping) {
        unsigned next =
            i < data->groupCount - 1 ? data->index(i + 1) : data->totalCount;
        unsigned numChildren = next - id - 1;
        s.children = numChildren;
        unsigned begin = id + 1;
        unsigned end = begin + numChildren;
        for (unsigned j = begin; j < end; ++j) {
          Segment &child = data->segments[j];
          child.parent = id;
          child.children = 0;
        }
      } else
        s.children = 0;
    }
    data->ranges = new SegmentRange[data->totalCount];
    memset(data->ranges, 0, sizeof(SegmentRange) * data->totalCount);
    data->rangeCount = 0;
  }
  data->triangleCount = triangles;
  data->flags = 0;
}
}   // namespace f4m_141b9e210

// @f4 0x141b9e4d0
namespace f4m_141b9e4d0 {
class NiObject {
public:
    virtual ~NiObject();

private:
    uint32_t referenceCount;
};

class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class BSGeometrySegmentSharedData {
public:
    struct Segment {
        uint32_t userIndex;
        uint32_t material;
        float validCutOffsets[8];
    };

    ~BSGeometrySegmentSharedData();

    long referenceCount;
    const char* sourceName;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t* segmentIndices;
    Segment* segments;
};

class BSGeometrySegmentData : public NiObject {
    struct Segment {
        uint32_t startIndex;
        uint32_t numPrimitives;
        uint32_t parentIndex;
        uint32_t subSegmentCount;
        uint8_t disableCount;
    };

    struct DrawRange;

    void RemoveEmptySubSegments();

    uint32_t GetSegmentArrayIndex(uint32_t segmentIndex) const
    {
        if (segmentIndex == defaultSegmentIndex) {
            segmentIndex = 0;
        }
        uint32_t arrayIndex = UINT32_MAX;
        if (segmentIndex < segmentCount) {
            if (sharedData) {
                arrayIndex = sharedData->segmentIndices[segmentIndex];
            } else {
                arrayIndex = segmentIndex;
            }
        }
        return arrayIndex;
    }

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawRange* drawRanges;
    uint32_t drawRangeCount;
    uint32_t segmentCount;
    uint32_t totalSegmentCount;
    uint32_t totalNumPrimitives;
    uint32_t defaultSegmentIndex;
};

// src: PC_PDB_2019 0x141b9e4d0
void BSGeometrySegmentData::RemoveEmptySubSegments()
{
    if (!sharedData) {
        return;
    }

    for (uint32_t segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const uint32_t parentIndex = GetSegmentArrayIndex(segmentIndex);
        Segment& parent = segments[parentIndex];
        const uint32_t firstSubSegment = parentIndex + 1;
        const uint32_t endSubSegments = firstSubSegment + parent.subSegmentCount;
        // Compaction brings the next child to the first slot. Only an empty prefix is removed.
        for (uint32_t checked = firstSubSegment; checked < endSubSegments; ++checked) {
            if (segments[firstSubSegment].numPrimitives == 0) {
                --parent.subSegmentCount;
                for (uint32_t nextSegment = segmentIndex + 1; nextSegment < segmentCount; ++nextSegment) {
                    const uint32_t nextParentIndex = GetSegmentArrayIndex(nextSegment);
                    const uint32_t firstChild = nextParentIndex + 1;
                    const uint32_t endChildren = firstChild + segments[nextParentIndex].subSegmentCount;
                    for (uint32_t child = firstChild; child < endChildren; ++child) {
                        segments[child].parentIndex = nextParentIndex - 1;
                    }
                    --sharedData->segmentIndices[nextSegment];
                }

                for (uint32_t moved = firstSubSegment; moved < totalSegmentCount - 1; ++moved) {
                    const uint32_t source = moved + 1;
                    const Segment& sourceSegment = segments[source];
                    Segment& destinationSegment = segments[moved];
                    destinationSegment = sourceSegment;
                    const BSGeometrySegmentSharedData::Segment& sourceShared = sharedData->segments[source];
                    BSGeometrySegmentSharedData::Segment& destinationShared = sharedData->segments[moved];
                    destinationShared = sourceShared;
                }
                --totalSegmentCount;
                --sharedData->totalSegmentCount;
            }
        }
    }

    // The shared data is no longer needed once every remaining entry is a parent segment.
    if (sharedData->segmentCount == sharedData->totalSegmentCount) {
        BSGeometrySegmentSharedData* oldSharedData = sharedData;
        if (oldSharedData) {
            sharedData = 0;
            if (_InterlockedDecrement(&oldSharedData->referenceCount) == 0) {
                oldSharedData->~BSGeometrySegmentSharedData();
                MemoryManager::GetSingleton()->Deallocate(oldSharedData, false);
            }
        }
    }
}
}   // namespace f4m_141b9e4d0

// @f4 0x141b9e950
namespace f4m_141b9e950 {
struct Segment_141b9e950 {
    unsigned int startIndex;
    unsigned int numPrimitives;
    unsigned int parent;
    unsigned int numSubSegments;
    unsigned int unk10;
};

struct SharedData_141b9e950 {
    char unk00[0x18];
    unsigned int* segmentStarts;
};

struct SegmentData_141b9e950 {
    char unk00[0x10];
    SharedData_141b9e950* shared;
    Segment_141b9e950* segments;
    char unk20[0xC];
    unsigned int numSegments;
    char unk30[4];
    unsigned int numPrimitives;
    unsigned int wrapSegment;
    bool dirty;

    unsigned int GetIndex(unsigned int aSegment, unsigned int aSubSegment) const
    {
        unsigned int index;
        if (shared) {
            index = shared->segmentStarts[aSegment];
            if (aSubSegment != 0xFF) {
                if (segments[index].numSubSegments <= aSubSegment) {
                    return 0xFFFFFFFF;
                }
                index = index + 1 + aSubSegment;
            }
        } else {
            if (aSubSegment != 0xFF) {
                return 0xFFFFFFFF;
            }
            index = aSegment;
        }
        return index;
    }

    void Disable(unsigned int aSegment, unsigned int aSubSegment)
    {
        unsigned int segment = aSegment == wrapSegment ? 0 : aSegment;
        if (segment < numSegments) {
            unsigned int index = GetIndex(segment, aSubSegment);
            if (index != 0xFFFFFFFF) {
                Segment_141b9e950& entry = segments[index];
                if (aSubSegment == 0xFF) {
                    numPrimitives -= entry.numPrimitives;
                }
                *reinterpret_cast<unsigned __int64*>(&entry.startIndex) = 0;
                dirty = true;
            }
        }
    }
};

struct Closure_141b9e950 {
    SegmentData_141b9e950* data;
};

// src: PC_PDB_2019 0x141b9e950
void FUN_141b9e950(const Closure_141b9e950* closure, unsigned int aSegment)
{
    const Segment_141b9e950& segment = closure->data->segments[closure->data->GetIndex(aSegment, 0xFF)];
    for (unsigned int i = 0; i < segment.numSubSegments; ++i) {
        closure->data->Disable(aSegment, i);
    }
    closure->data->Disable(aSegment, 0xFF);
}
}   // namespace f4m_141b9e950

// @f4 0x141b9eb60
namespace f4m_141b9eb60 {
struct ChannelRecord
{
    uint32_t id;
    uint32_t flags;
    uint32_t firstChild;
    uint32_t childCount;
    uint8_t disabled;
};
struct ChannelIndex
{
    void* allocator;
    void* keys;
    uint64_t countAndCapacity;
    uint32_t* recordIndices;
};
struct ChannelRegistry
{
    void* allocator;
    void* owner;
    ChannelIndex* index;
    ChannelRecord* records;
    uint64_t recordCapacity;
    uint32_t recordCount;
    uint32_t bankCount;
    uint64_t activeBank;
    uint32_t defaultBank;
};
struct ChannelHandle
{
    ChannelRegistry* registry;
};

void FUN_141b9d510(ChannelRegistry* registry, uint32_t bank, uint32_t channel, uint32_t flags);

uint32_t FUN_141b9eb60(ChannelHandle* handle, uint32_t packedChannel)
{
    ChannelRegistry* registry = handle->registry;
    uint32_t bank = static_cast<uint8_t>(packedChannel >> 16);
    uint32_t channel = static_cast<uint8_t>(packedChannel >> 8);
    uint32_t index = bank == registry->defaultBank ? 0 : bank;

    if (index < registry->bankCount)
    {
        if (registry->index)
        {
            index = registry->index->recordIndices[index];
            if (channel != 0xff)
            {
                if (registry->records[index].childCount <= channel)
                    return 1;
                index += 1 + channel;
            }
        }
        else if (channel != 0xff)
        {
            return 1;
        }

        if (index != UINT32_MAX && !registry->records[index].disabled)
            FUN_141b9d510(registry, bank, channel, 0);
    }
    return 1;
}
}   // namespace f4m_141b9eb60

// @f4 0x141b9ec10
namespace f4m_141b9ec10 {
struct RecordEntry
{
    uint8_t reserved0[0xc];
    uint32_t subCount;
    uint8_t enabled;
    uint8_t reserved1[3];
};

struct GroupTable
{
    uint8_t reserved[0x18];
    uint32_t* firstEntry; // first record of each group
};

struct RecordSet
{
    uint8_t reserved0[0x10];
    GroupTable* groups;
    RecordEntry* entries;
    uint8_t reserved1[0xc];
    uint32_t groupCount;
    uint8_t reserved2[0x8];
    uint32_t defaultGroup;
};

struct RecordCursor
{
    RecordSet* set;

    int32_t FUN_141b9ec10(uint32_t packedId);
};

void FUN_141b9d370(RecordSet* set, uint32_t group, uint32_t sub, uint32_t flags);

// Looks up the record named by a packed id (group in bits 16-23, sub-record in bits 8-15) and always returns 1;
// an unknown or enabled record is handed to the fallback routine.
int32_t RecordCursor::FUN_141b9ec10(uint32_t packedId)
{
    RecordSet* recordSet = set;
    uint32_t group = (packedId >> 16) & 0xff;
    uint32_t sub = (packedId >> 8) & 0xff;
    uint32_t groupIndex = group == recordSet->defaultGroup ? 0 : group;
    bool found = false;
    uint32_t record = 0;
    if (groupIndex < recordSet->groupCount)
    {
        if (recordSet->groups)
        {
            record = recordSet->groups->firstEntry[groupIndex];
            if (sub == 0xff)
            {
                found = true;
            }
            else if (recordSet->entries[record].subCount > sub)
            {
                record = record + 1 + sub;
                found = true;
            }
        }
        else if (sub == 0xff)
        {
            record = groupIndex;
            found = true;
        }
    }
    if (!found || record == 0xffffffff || recordSet->entries[record].enabled)
    {
        FUN_141b9d370(recordSet, group, sub, 0);
    }
    return 1;
}
}   // namespace f4m_141b9ec10

// @f4 0x141b9ecc0
namespace f4m_141b9ecc0 {
extern void* FUN_141b41ed0(void* dst, const void* src);
extern void FUN_141b41e60(void* str);

struct FixedStr_141b9ecc0 {
    uint64_t data;
    __forceinline FixedStr_141b9ecc0& operator=(const FixedStr_141b9ecc0& o) {
        FUN_141b41ed0(this, &o);
        return *this;
    }
    __forceinline ~FixedStr_141b9ecc0() {
        FUN_141b41e60(this);
    }
};

struct ScatterEntry_141b9ecc0 {
    uint32_t key;
    FixedStr_141b9ecc0 value;
    ScatterEntry_141b9ecc0* next;

    __forceinline ~ScatterEntry_141b9ecc0() {
        next = 0;
    }
};

struct ExtractFunctor_141b9ecc0 {
    FixedStr_141b9ecc0* outValue;
};

struct ScatterTable_141b9ecc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b9ecc0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141b9ecc0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141b9ecc0* pred);
};

// src: PC_PDB_2019 0x141b9ecc0
bool ScatterTable_141b9ecc0::ConditionalRemoveAt(ScatterEntry_141b9ecc0* entries, uint32_t hash, const uint32_t* key, ExtractFunctor_141b9ecc0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141b9ecc0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141b9ecc0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_141b9ecc0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141b9ecc0();
                    } else {
                        cur->~ScatterEntry_141b9ecc0();
                        memcpy_s(cur, sizeof(ScatterEntry_141b9ecc0), next, sizeof(ScatterEntry_141b9ecc0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141b9ecc0

// @f4 0x141b9edd0
namespace f4m_141b9edd0 {
extern "C" {
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* DAT_145c08ef8;
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
void __fastcall FUN_141b41e60(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9edd0
    void PurgeMatchingEntries();
};

void IterScatterTable::PurgeMatchingEntries() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == DAT_145c08ef8) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                FUN_141b41ed0(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            FUN_141b41e60(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_141b9edd0

// @f4 0x141b9ef40
namespace f4m_141b9ef40 {
extern "C" {
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern const char* DAT_145c08f00;
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
void __fastcall FUN_141b41e60(void* obj);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    const char* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x141b9ef40
    void FUN_141b9ef40();
};

void IterScatterTable::FUN_141b9ef40() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == DAT_145c08f00) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                FUN_141b41ed0(&cur->val, &next->val);
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
            FUN_141b41e60(&toFree->val);
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_141b9ef40
