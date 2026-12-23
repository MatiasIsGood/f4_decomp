// src/f4staging/f4blk_141b90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include "NiRefObject.h"

// @f4 0x141b9d0a0
namespace f4m_141b9d0a0 {
struct SlotEntry {
    uint32_t value;
    uint32_t length;
    uint32_t unk08;
    uint32_t limit;
    uint32_t unk10;
};

struct IndexMap {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t* indices;
};

struct SlotList_FUN_141b9d0a0 {
    void* unk00;
    void* unk08;
    IndexMap* map;
    SlotEntry* slots;
    void* unk20;
    uint32_t unk28;
    uint32_t count;
    uint32_t unk30;
    uint32_t total;
    uint32_t emptyIndex;
    uint8_t dirty;

    void FUN_141b9d0a0(uint32_t index, uint32_t part, uint32_t value, uint32_t length);
};

void SlotList_FUN_141b9d0a0::FUN_141b9d0a0(uint32_t index, uint32_t part, uint32_t value, uint32_t length)
{
    if (index == emptyIndex)
        index = 0;
    uint32_t found = 0xffffffff;
    if (index < count) {
        if (map) {
            uint32_t first = map->indices[index];
            if (part == 0xff)
                found = first;
            else if (slots[first].limit > part)
                found = first + part + 1;
        } else if (part == 0xff) {
            found = index;
        }
    }
    SlotEntry* entry = &slots[found];
    if (part == 0xff)
        total += length - entry->length;
    entry->value = value;
    entry->length = length;
    dirty = 1;
}
}   // namespace f4m_141b9d0a0

// @f4 0x141b9d130
namespace f4m_141b9d130 {
struct EntryIndexMap
{
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    void* metadata;
    uint32_t* entryIndices;
};

struct EntryHeader
{
    uint32_t state;
    uint32_t weight;
};

struct SectionEntry
{
    EntryHeader header;
    uint32_t firstChild;
    uint32_t childCount;
    uint32_t flags;

    void ClearHeader()
    {
        header.state = 0;
        header.weight = 0;
    }
};

struct SectionTable
{
    void* dispatch;
    void* allocator;
    EntryIndexMap* mapping;
    SectionEntry* entries;
    uint32_t entryCapacity;
    uint32_t sectionCapacity;
    uint32_t entryCount;
    uint32_t sectionCount;
    uint32_t flags;
    uint32_t totalWeight;
    uint32_t defaultSection;
    bool dirty;
};

void FUN_141b9d130(SectionTable* table, uint32_t section, uint32_t child)
{
    const uint32_t wholeSection = 0xff;
    if (section == table->defaultSection)
    {
        section = 0;
    }
    if (section >= table->sectionCount)
    {
        return;
    }

    EntryIndexMap* mapping = table->mapping;
    if (mapping)
    {
        section = mapping->entryIndices[section];
        if (child != wholeSection)
        {
            if (table->entries[section].childCount <= child)
            {
                return;
            }
            section = section + 1 + child;
        }
    }
    else if (child != wholeSection)
    {
        return;
    }

    if (section != UINT32_MAX)
    {
        SectionEntry& entry = table->entries[section];
        if (child == wholeSection)
        {
            table->totalWeight -= entry.header.weight;
        }
        entry.ClearHeader();
        table->dirty = true;
    }
}
}   // namespace f4m_141b9d130

// @f4 0x141b9d1b0
namespace f4m_141b9d1b0 {
class BSGeometrySegmentData;

struct ClearSegmentFunctor
{
    BSGeometrySegmentData* self;
    void FUN_141b9e950(unsigned int index) const;
};

class BSGeometrySegmentData
{
public:
    void SetAllSegmentsEmpty(unsigned int segmentID);

private:
    static const unsigned int AllSegments = 0xffffffffu;
    static const unsigned int WholeSegment = 0xffu;

    struct SharedData
    {
        unsigned char sharedSegmentData[0x18];
        unsigned int* segmentStarts;
    };

    struct DrawRange
    {
        unsigned int startIndex;
        unsigned int primitiveCount;
    };

    struct Segment
    {
        DrawRange range;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned int flags;
    };

    unsigned int GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const;
    void SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID);

    unsigned char objectData[0x10];
    SharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int rootSegmentID;
    bool drawDataDirty;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int segmentID, unsigned int subSegmentID) const
{
    if (segmentID == rootSegmentID) {
        segmentID = 0;
    }
    if (segmentID >= segmentCount) {
        return AllSegments;
    }
    if (sharedData) {
        segmentID = sharedData->segmentStarts[segmentID];
        if (subSegmentID != WholeSegment) {
            if (segments[segmentID].subSegmentCount <= subSegmentID) {
                return AllSegments;
            }
            segmentID += 1 + subSegmentID;
        }
    } else if (subSegmentID != WholeSegment) {
        return AllSegments;
    }
    return segmentID;
}

inline void BSGeometrySegmentData::SetSegmentEmpty(unsigned int segmentID, unsigned int subSegmentID)
{
    const unsigned int index = GetSegmentIndex(segmentID, subSegmentID);
    if (index != AllSegments) {
        Segment& segment = segments[index];
        if (subSegmentID == WholeSegment) {
            totalPrimitiveCount -= segment.range.primitiveCount;
        }
        segment.range.startIndex = 0;
        segment.range.primitiveCount = 0;
        drawDataDirty = true;
    }
}

// src: PC_PDB_2019 0x141b9d1b0
void BSGeometrySegmentData::SetAllSegmentsEmpty(unsigned int segmentID)
{
    const ClearSegmentFunctor clear = { this };
    if (segmentID != AllSegments) {
        clear.FUN_141b9e950(segmentID);
        return;
    }

    for (unsigned int index = 0; index < segmentCount; ++index) {
        const Segment& segment = segments[sharedData ? sharedData->segmentStarts[index] : index];
        for (unsigned int subSegmentID = 0; subSegmentID < segment.subSegmentCount; ++subSegmentID) {
            SetSegmentEmpty(index, subSegmentID);
        }
        SetSegmentEmpty(index, WholeSegment);
    }
}
}   // namespace f4m_141b9d1b0

// @f4 0x141b9d300
namespace f4m_141b9d300 {
struct Cls_141b9d300 {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xc];
    uint32_t field2c;
    uint8_t unk30[0x8];
    uint32_t field38;
};

extern "C" void FUN_141b9d300(Cls_141b9d300* self, uint32_t index, uint32_t a3, uint8_t value)
{
    uint32_t idx = index;
    if (idx == self->field38) {
        idx = 0;
    }
    if (idx >= self->field2c) {
        return;
    }
    void* p = self->ptr10;
    if (p != nullptr) {
        uint32_t* table = *reinterpret_cast<uint32_t**>(static_cast<uint8_t*>(p) + 0x18);
        uint32_t v = table[idx];
        if (a3 == 0xFF) {
            idx = v;
        } else {
            uint8_t* base = static_cast<uint8_t*>(self->ptr18);
            uint64_t off = static_cast<uint64_t>(v) * 5;
            if (*reinterpret_cast<uint32_t*>(base + off * 4 + 0xC) <= a3) {
                return;
            }
            idx = v + 1 + a3;
        }
    } else {
        if (a3 != 0xFF) {
            return;
        }
    }
    if (idx == 0xFFFFFFFF) {
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->ptr18);
    uint64_t off = static_cast<uint64_t>(idx) * 5;
    *reinterpret_cast<uint8_t*>(base + off * 4 + 0x10) = value;
}
}   // namespace f4m_141b9d300

// @f4 0x141b9d370
namespace f4m_141b9d370 {
// src: PC_PDB_2019 0x141b9d370

struct SegmentMap {
    uint8_t unk00[0x18];
    uint32_t* indices;
};

struct Segment {
    uint32_t startIndex;
    uint32_t numTris;
    uint32_t parentIdx;
    uint32_t numSubSegments;
    uint8_t unk10;
    uint8_t unk11[3];
};

class BSGeometrySegmentData {
public:
    void EnableSegment(uint32_t seg, uint32_t sub, bool enable);

    uint8_t unk00[0x10];
    SegmentMap* map;
    Segment* segments;
    uint8_t unk20[0xc];
    uint32_t numSegments;
    uint8_t unk30[8];
    uint32_t specialIdx;
    uint8_t dirty;

    inline uint32_t getSegIdx(uint32_t seg, uint32_t sub) {
        if (seg == specialIdx) {
            seg = 0;
        }
        if (seg >= numSegments) {
            return (uint32_t)-1;
        }
        if (map) {
            uint32_t m = map->indices[seg];
            if (sub == 0xff) {
                return m;
            }
            if (segments[m].numSubSegments > sub) {
                return m + 1 + sub;
            }
            return (uint32_t)-1;
        }
        if (sub == 0xff) {
            return seg;
        }
        return (uint32_t)-1;
    }
};

void BSGeometrySegmentData::EnableSegment(uint32_t seg, uint32_t sub, bool enable) {
    while (true) {
        uint32_t idx = getSegIdx(seg, sub);
        if (idx == (uint32_t)-1) {
            return;
        }
        Segment* s = &segments[idx];
        if (s->unk10 <= 0) {
            return;
        }
        s->unk10 = 0;
        dirty = 1;
        if (s->parentIdx != (uint32_t)-1) {
            uint32_t numSub = segments[s->parentIdx].numSubSegments;
            for (uint32_t j = 0; j < numSub; ++j) {
                uint32_t subIdx = getSegIdx(seg, j);
                if (subIdx == (uint32_t)-1 || segments[subIdx].unk10 != 0) {
                    return;
                }
            }
            enable = false;
            sub = 0xff;
        } else {
            if (enable && s->parentIdx == (uint32_t)-1 && sub == 0xff) {
                for (uint32_t j = 0; j < s->numSubSegments; ++j) {
                    EnableSegment(seg, j, false);
                }
            }
            return;
        }
    }
}
}   // namespace f4m_141b9d370

// @f4 0x141b9d510
namespace f4m_141b9d510 {
struct IndexMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* indices;  // 18
};

struct NodeEntry
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t parent;       // 08
    uint32_t childCount;  // 0C
    uint8_t refCount;     // 10
    uint8_t pad11;
    uint16_t pad12;
};

struct NodeTable
{
    uint64_t unk00;
    uint64_t unk08;
    IndexMap* map;          // 10
    NodeEntry* entries;     // 18
    uint64_t unk20;
    uint32_t unk28;
    uint32_t count;         // 2C
    uint64_t unk30;
    uint32_t rootId;        // 38
    bool dirty;             // 3C

    uint32_t GetIndex(uint32_t id, uint32_t child) const
    {
        uint32_t index = (id == rootId) ? 0 : id;
        if (index >= count)
            return 0xFFFFFFFF;
        if (map) {
            index = map->indices[index];
            if (child != 0xFF) {
                if (entries[index].childCount <= child)
                    return 0xFFFFFFFF;
                index = index + 1 + child;
            }
        } else if (child != 0xFF) {
            return 0xFFFFFFFF;
        }
        return index;
    }

    void FUN_141b9d510(uint32_t id, uint32_t child, bool includeChildren);
};

void NodeTable::FUN_141b9d510(uint32_t id, uint32_t child, bool includeChildren)
{
    uint32_t index = GetIndex(id, child);
    if (index == 0xFFFFFFFF)
        return;
    NodeEntry* entry = &entries[index];
    if (++entry->refCount == 0)
        return;
    dirty = true;
    if (child != 0xFF) {
        uint32_t parentIndex = GetIndex(id, 0xFF);
        if (parentIndex != 0xFFFFFFFF && entries[parentIndex].refCount == 0)
            FUN_141b9d510(id, 0xFF, false);
    }
    if (includeChildren && entry->parent == -1) {
        for (uint32_t i = 0; i < entry->childCount; ++i)
            FUN_141b9d510(id, i, false);
    }
}
}   // namespace f4m_141b9d510

// @f4 0x141b9d650
namespace f4m_141b9d650 {
// src: PC_PDB_2019 0x141b9d650
// BSGeometrySegmentData::GetSegmentEnabled (Gamebryo/CoreLibs/NiMain/BSGeometrySegmentData.cpp): looks up the
// segment (or one of its sub-segments) and reports whether it is drawn.

// src: PC_PDB_2019 (BSGeometrySegmentSharedData, reduced): where each segment starts in the segment table.
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentStarts;
};

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 (BSGeometrySegmentData)
class BSGeometrySegmentData : public NiObject
{
public:
    enum
    {
        ALL_SUB_SEGMENTS = 0xff,
        INVALID_INDEX = 0xffffffff
    };

    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiNumSubSegments;
        bool bDisabled;
    };

    bool GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    unsigned int GetSegmentArrayIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
    {
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            if (spSharedData)
            {
                unsigned int uiIndex = spSharedData->pSegmentStarts[auiSegmentIndex];
                if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
                    return uiIndex;
                if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
                    return uiIndex + 1 + auiSubSegmentIndex;
            }
            else if (auiSubSegmentIndex == ALL_SUB_SEGMENTS)
            {
                return auiSegmentIndex;
            }
        }
        return INVALID_INDEX;
    }

    BSTSmartPointer<BSGeometrySegmentSharedData> spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

bool BSGeometrySegmentData::GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentArrayIndex(auiSegmentIndex, auiSubSegmentIndex);
    return uiIndex != INVALID_INDEX && !pSegments[uiIndex].bDisabled;
}
}   // namespace f4m_141b9d650

// @f4 0x141b9d6c0
namespace f4m_141b9d6c0 {
// src: PC_PDB_2019 0x141b9d6c0

class NiObject
{
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
};

class BSGeometrySegmentSharedData
{
public:
    char pad00[0x18];
    unsigned int* pSegmentIndices;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int field_8;
        unsigned int uiSubSegmentCount;
        unsigned char uiDisableCount;
        unsigned char pad[3];
    };

    struct DrawData;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;

    unsigned int GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    bool GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
};

inline unsigned int BSGeometrySegmentData::GetSegmentIndex(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    if (auiSegmentIndex == uiSegToZeroMap)
    {
        auiSegmentIndex = 0;
    }

    if (auiSegmentIndex >= uiNumSegments)
    {
        return (unsigned int)-1;
    }

    if (spSharedData)
    {
        auiSegmentIndex = spSharedData->pSegmentIndices[auiSegmentIndex];
        if (auiSubSegmentIndex != 0xFF)
        {
            if (pSegments[auiSegmentIndex].uiSubSegmentCount <= auiSubSegmentIndex)
            {
                return (unsigned int)-1;
            }
            auiSegmentIndex += auiSubSegmentIndex + 1;
        }
    }
    else
    {
        if (auiSubSegmentIndex != 0xFF)
        {
            return (unsigned int)-1;
        }
    }

    return auiSegmentIndex;
}

bool BSGeometrySegmentData::GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiIndex = GetSegmentIndex(auiSegmentIndex, auiSubSegmentIndex);
    return (uiIndex == (unsigned int)-1) || (pSegments[uiIndex].uiNumPrimitives == 0);
}
}   // namespace f4m_141b9d6c0

// @f4 0x141b9d730
namespace f4m_141b9d730 {
// FUN_141b9d730: resolves an entry of a table addressed by a two-level index.
// Unknown real name; kept as a placeholder.

// One 20-byte table entry. Only the result value and the sub-entry count are used.
struct TableEntry
{
    int           value;   // +0x00  value handed back for this entry
    int           unk04;   // +0x04
    int           unk08;   // +0x08
    unsigned int  count;   // +0x0c  number of sub-entries that follow
    int           unk10;   // +0x10
};

// Mapping from a top-level index to a first table entry.
struct TableIndexMap
{
    unsigned char pad00[0x18];
    unsigned int* items;   // +0x18
};

// The owning table.
struct IndexTable
{
    unsigned char pad00[0x10];
    TableIndexMap* map;      // +0x10  optional index map
    TableEntry*    entries;  // +0x18
    unsigned char  pad20[0x0c];
    unsigned int   count;    // +0x2c  number of top-level indices
    unsigned char  pad30[0x08];
    unsigned int   special;  // +0x38  index treated as 0
    unsigned char  pad3c[0x01];
    unsigned char  locked;   // +0x3d  when set, nothing resolves
};

int FUN_141b9d730(IndexTable* table, unsigned int index, unsigned int sub)
{
    int result = 0;
    unsigned int id;

    if (table->locked)
        goto done;
    if (index == table->special)
        index = 0;
    if (index >= table->count)
        goto done;

    if (table->map)
    {
        id = table->map->items[index];
        if (sub != 0xff)
        {
            if (table->entries[id].count <= sub)
                goto done;
            id = id + 1 + sub;
        }
    }
    else
    {
        // Without a map only the entry itself can be selected.
        if (sub != 0xff)
            goto done;
        id = index;
    }

    if (id == 0xffffffffu)
        goto done;
    result = table->entries[id].value;
done:
    return result;
}
}   // namespace f4m_141b9d730

// @f4 0x141b9d7a0
namespace f4m_141b9d7a0 {
class BSGeometrySegmentSharedData
{
public:
    virtual ~BSGeometrySegmentSharedData();
    uint32_t uiRefCount;
    uint32_t uiNumSegments;      // not read here; name guessed
    uint32_t* pSegmentStarts;    // not read here; name guessed
    uint32_t* pSegmentMap;
};

class NiObject
{
public:
    virtual ~NiObject();
    uint32_t m_uiRefCount;
};

class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        uint32_t uiStartIndex;
        uint32_t uiNumPrimitives;
        uint32_t uiField08;   // not read here; name unknown
        uint32_t uiNumSubSegments;
        uint32_t uiField10;   // not read here; name unknown
    };

    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9d7a0
unsigned int BSGeometrySegmentData::GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    unsigned int uiResult;
    if (!bIgnoreSegments)
    {
        uiResult = 0;
        if (auiSegmentIndex == uiSegToZeroMap)
            auiSegmentIndex = 0;
        if (auiSegmentIndex < uiNumSegments)
        {
            unsigned int uiIndex = auiSegmentIndex;
            if (spSharedData)
            {
                uiIndex = spSharedData->pSegmentMap[auiSegmentIndex];
                if (auiSubSegmentIndex != 0xff)
                {
                    if (pSegments[uiIndex].uiNumSubSegments > auiSubSegmentIndex)
                        uiIndex = uiIndex + 1 + auiSubSegmentIndex;
                    else
                        uiIndex = 0xFFFFFFFF;
                }
            }
            else if (auiSubSegmentIndex != 0xff)
            {
                uiIndex = 0xFFFFFFFF;
            }

            if (uiIndex != 0xFFFFFFFF)
                uiResult = pSegments[uiIndex].uiNumPrimitives;
        }
    }
    else
    {
        uiResult = uiTotalNumPrimitives;
    }
    return uiResult;
}
}   // namespace f4m_141b9d7a0

// @f4 0x141b9d810
namespace f4m_141b9d810 {
struct FUN_141b9d810_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" uint32_t FUN_141b9d810(FUN_141b9d810_Struct* self, uint32_t index)
{
    uint32_t idx = index;
    if (idx == self->unk38) {
        idx = 0;
    }
    uint32_t result = 0xFFFFFFFF;
    if (idx < self->unk2c) {
        void* p = self->unk10;
        if (p != nullptr) {
            uint32_t* table = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            result = table[idx];
        } else {
            result = idx;
        }
    }
    uint64_t offset = static_cast<uint64_t>(result) * 5;
    uint32_t* arr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    return arr[offset + 3];
}
}   // namespace f4m_141b9d810

// @f4 0x141b9d860
namespace f4m_141b9d860 {
struct BSGeometrySegmentSharedData
{
    struct Row { unsigned value; unsigned unk04[9]; };
    char unk00[0x18];
    unsigned* indices;
    Row* rows;
};
class BSGeometrySegmentData
{
public:
    struct Segment { unsigned unk00; unsigned unk04; unsigned unk08; unsigned count; unsigned unk10; };
    unsigned int FUN_141b9d860(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char unk00[0x10];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    char unk20[0x0c];
    unsigned uiNumSegments;
    char unk30[8];
    unsigned uiSegToZeroMap;
};
// src: PC_PDB_2019 0x141b9d860
unsigned int BSGeometrySegmentData::FUN_141b9d860(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const
{
    BSGeometrySegmentSharedData* shared = spSharedData;
    if (shared)
    {
        unsigned seg = auiSegmentIndex;
        if (seg == uiSegToZeroMap)
            seg = 0;
        if (seg < uiNumSegments)
        {
            unsigned idx = shared->indices[seg];
            if (auiSubSegmentIndex == 0xff || pSegments[idx].count > auiSubSegmentIndex)
            {
                if (auiSubSegmentIndex != 0xff)
                    idx += auiSubSegmentIndex + 1;
                if (idx != 0xffffffffu)
                    return shared->rows[idx].value;
            }
        }
    }
    return 0xff;
}
}   // namespace f4m_141b9d860

// @f4 0x141b9d8c0
namespace f4m_141b9d8c0 {
// src: PC_PDB_2019 0x141b9d8c0

class BSGeometrySegmentData {
public:
    struct SubSegment {
        uint32_t m_id;
        uint32_t m_unk4[9];
    };

    struct Data {
        void* m_unk0[3];
        uint32_t* m_segIndices;
        SubSegment* m_subSegments;
    };

    struct Segment {
        uint32_t m_unk0[3];
        uint32_t m_numSubSegments;
        uint32_t m_unk10;
    };

    void* m_unk0[2];
    Data* m_data;
    Segment* m_segments;
    void* m_unk20;
    uint32_t m_unk28;
    uint32_t m_numSegments;
    uint32_t m_unk30;
    uint32_t m_unk34;
    uint32_t m_sentinel;

    unsigned int GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const;
};

unsigned int BSGeometrySegmentData::GetSubSegmentIndex(unsigned int aSegIdx, unsigned int aSubIdx) const {
    Data* data = m_data;
    if (data) {
        if (aSegIdx == m_sentinel) {
            aSegIdx = 0;
        }
        uint32_t idx = 0xffffffff;
        if (aSegIdx < m_numSegments) {
            idx = data->m_segIndices[aSegIdx];
        }

        uint32_t start = idx + 1;
        uint32_t end = start + m_segments[idx].m_numSubSegments;
        for (uint32_t i = start; i < end; ++i) {
            if (data->m_subSegments[i].m_id == aSubIdx) {
                return i - start;
            }
        }
        return 0xff;
    }
    return 0xff;
}
}   // namespace f4m_141b9d8c0

// @f4 0x141b9d950
namespace f4m_141b9d950 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char DAT_145c08f00[];
unsigned __int64 FUN_141b9a770(unsigned __int64, unsigned int);
unsigned char FUN_141b42140(unsigned __int64, void*);

unsigned char FUN_141b9d950(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned __int64 r0 = FUN_141b9a770(v0 + 0x28, (((unsigned char)auiArg1 << 8) | (unsigned char)auiArg2) << 8);
	return FUN_141b42140(r0, DAT_145c08f00);

	}
	return 1;
}
}   // namespace f4m_141b9d950

// @f4 0x141b9d9a0
namespace f4m_141b9d9a0 {
class BSGeometrySegmentSharedData {
public:
    unsigned char prefix[0x18];
    unsigned int* segmentIndices;
};

class BSGeometrySegmentData {
public:
    unsigned int GetSegmentIDFromTriIndex(unsigned int triangleIndex);

private:
    struct Segment {
        unsigned int startIndex;
        unsigned int primitiveCount;
        unsigned int parentIndex;
        unsigned int subSegmentCount;
        unsigned char flags;
    };

    unsigned char objectHeader[0x10];
    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    unsigned char drawData[0xc];
    unsigned int segmentCount;
    unsigned int totalSegmentCount;
    unsigned int totalPrimitiveCount;
    unsigned int firstSegmentAlias;
};

// src: PC_PDB_2019 0x141b9d9a0
unsigned int BSGeometrySegmentData::GetSegmentIDFromTriIndex(unsigned int triangleIndex)
{
    const unsigned int noSubSegment = 0xff;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    unsigned int segmentID = 0xffff00;
    unsigned int subSegmentID = noSubSegment;

    for (unsigned int segmentIndex = 0; segmentIndex < segmentCount; ++segmentIndex) {
        const unsigned int index = sharedData ? sharedData->segmentIndices[segmentIndex] : segmentIndex;
        const Segment* segment = &segments[index];
        const unsigned int firstTriangle = segment->startIndex / 3;
        if (triangleIndex >= firstTriangle && triangleIndex < firstTriangle + segment->primitiveCount) {
            segmentID = segmentIndex;
            if (const unsigned int numSubSegments = segment->subSegmentCount) {
                unsigned int subSegment = 0;
                do {
                    unsigned int index = segmentIndex;
                    if (index == firstSegmentAlias)
                        index = 0;
                    if (index >= segmentCount) {
                        index = invalidIndex;
                    } else if (sharedData) {
                        index = sharedData->segmentIndices[index];
                        if (subSegment != noSubSegment) {
                            if (segments[index].subSegmentCount > subSegment)
                                index = index + 1 + subSegment;
                            else
                                index = invalidIndex;
                        }
                    } else if (subSegment != noSubSegment) {
                        index = invalidIndex;
                    }

                    if (index != invalidIndex) {
                        const Segment* child = &segments[index];
                        const unsigned int firstTriangle = child->startIndex / 3;
                        if (triangleIndex >= firstTriangle && triangleIndex < firstTriangle + child->primitiveCount) {
                            subSegmentID = subSegment;
                            break;
                        }
                    }
                } while (++subSegment < numSubSegments);
            }
            break;
        }
    }

    return ((segmentID & 0xff) << 16) | ((subSegmentID & 0xff) << 8);
}
}   // namespace f4m_141b9d9a0

// @f4 0x141b9dae0
namespace f4m_141b9dae0 {
class NiObject
{
public:
    virtual ~NiObject();
    char unk08[8];
};
class BSGeometrySegmentSharedData
{
public:
    char unk00[0x18];
    unsigned int* pSegmentMap;
};
class BSGeometrySegmentData : public NiObject
{
public:
    struct Segment
    {
        unsigned int uiStartIndex;
        unsigned int uiNumPrimitives;
        unsigned int uiParentArrayIndex;
        unsigned int uiNumSubSegments;
        unsigned int uiSubSegmentOffset;
    };
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    void* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
    void CalculateTotalNumPrimitives();
};
// src: PC_PDB_2019 0x141b9dae0
void BSGeometrySegmentData::CalculateTotalNumPrimitives()
{
    uiTotalNumPrimitives = 0;
    for (unsigned int i = 0; i < uiNumSegments; ++i)
    {
        unsigned int uiIndex;
        if (spSharedData)
            uiIndex = spSharedData->pSegmentMap[i];
        else
            uiIndex = i;
        uiTotalNumPrimitives += pSegments[uiIndex].uiNumPrimitives;
    }
}
}   // namespace f4m_141b9dae0

// @f4 0x141b9db40
namespace f4m_141b9db40 {
struct Entry
{
    uint8_t unknown000[0xc];
    uint32_t unknown00c;
    uint8_t unknown010[0x4];
};

struct FloatBlock
{
    uint8_t unknown000[0x8];
    float unknown008[1];
};

struct Data
{
    uint8_t unknown000[0x18];
    uint32_t* unknown018;
    FloatBlock* unknown020;
};

struct Object
{
    uint8_t unknown000[0x10];
    Data* unknown010;
    Entry* unknown018;
    uint8_t unknown020[0xc];
    uint32_t unknown02c;
    uint8_t unknown030[0x8];
    uint32_t unknown038;
};

void FUN_141b9db40(Object* object, uint32_t index, uint32_t value, uint32_t other, float data)
{
    if (index == object->unknown038)
        index = 0;
    uint32_t mapped = -1;
    if (index < object->unknown02c)
    {
        Data* dataPtr = object->unknown010;
        if (dataPtr)
        {
            uint32_t selected = dataPtr->unknown018[index];
            if (value == 0xff)
                mapped = selected;
            else if (object->unknown018[selected].unknown00c > value)
                mapped = selected + value + 1;
        }
        else if (value == 0xff)
            mapped = index;
    }
    object->unknown010->unknown020->unknown008[(uint64_t)mapped * 10 + other] = data;
}
}   // namespace f4m_141b9db40

// @f4 0x141b9dbc0
namespace f4m_141b9dbc0 {
// FUN_141b9dbc0: looks up a float for (a_slot, a_sub, a_component): the slot (the default slot
// maps to 0) is mapped through the group table to a row - the group's own row for a_sub 0xFF,
// else row base + 1 + a_sub when the group has that many entries - and component a_component
// of that row (10 floats per row, after a 2-float header) is returned.

struct RowGroup
{
    unsigned char pad00[0xc];
    unsigned int count;
    unsigned char pad10[0x4];
};

struct RowTables
{
    unsigned char pad00[0x18];
    unsigned int* groupBase;
    float* rows;
};

struct RowLookup
{
    float FUN_141b9dbc0(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const;

    unsigned char pad00[0x10];
    RowTables* tables;
    RowGroup* groups;
    unsigned char pad20[0xc];
    unsigned int slotCount;
    unsigned char pad30[0x8];
    unsigned int defaultSlot;
};

float RowLookup::FUN_141b9dbc0(unsigned int a_slot, unsigned int a_sub, unsigned int a_component) const
{
    if (a_slot == defaultSlot) {
        a_slot = 0;
    }
    unsigned int row = 0xffffffff;
    if (a_slot < slotCount) {
        if (tables) {
            unsigned int base = tables->groupBase[a_slot];
            if (a_sub == 0xff) {
                row = base;
            } else if (groups[base].count > a_sub) {
                row = a_sub + 1 + base;
            }
        } else if (a_sub == 0xff) {
            row = a_slot;
        }
    }
    return tables->rows[static_cast<unsigned long long>(row) * 10 + a_component + 2];
}
}   // namespace f4m_141b9dbc0

// @f4 0x141b9dc40
namespace f4m_141b9dc40 {
// src: symbol ??0BSTObjectArenaScrapAllocBase@@QEAA@XZ: grabs the calling thread's scrap heap.
class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;  // +0x00
};

struct QueueChunk;

// src: symbol ??1ChunkQueue_1402a0070@@QEAA@XZ: a chunked queue of indices in scrap memory.
struct ChunkQueue_1402a0070 : public BSTObjectArenaScrapAllocBase
{
    ChunkQueue_1402a0070()
        : pHead(0), ppTail(&pHead), pTailChunk(0), pReadPos(0), uiCount(0)
    {
    }
    ~ChunkQueue_1402a0070() throw();

    QueueChunk* pHead;         // +0x08
    QueueChunk** ppTail;       // +0x10
    QueueChunk* pTailChunk;   // +0x18
    struct Cursor
    {
        Cursor() : pChunk(0), pPos(0) {}

        QueueChunk* pChunk;
        void* pPos;
    };
    Cursor kWrite;              // +0x20
    unsigned int* pReadPos;     // +0x30
    unsigned int uiCount;      // +0x38
};

// src: symbol ?CollectMatchingSubsegments@@YAXPEAUSegments@@IAEBUName@@PEAUIndexList@@_N@Z
struct Segments
{
};
struct Name;
struct IndexList : public ChunkQueue_1402a0070
{
};

void CollectMatchingSubsegments(Segments* pSegments, unsigned int uiKey, const Name& name, IndexList* pIndices, bool bAppend) throw();

// Visits every collected subsegment and keeps the value nearest to the target.
struct FindClosestValueFunctor
{
    Segments* pSegments;
    unsigned int* pKey;
    float* pTarget;
    float* pBestDistance;
    float* pResult;
};

void FUN_141b9f180(IndexList* pIndices, FindClosestValueFunctor& functor) throw();  // IndexList::ForEach

// src: PDB
class BSGeometrySegmentData : public Segments
{
public:
    float FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const;
};

float BSGeometrySegmentData::FindClosestValidCutOffset(unsigned int auiSegmentIndex, const Name& arBoneName, float afCutOffset) const
{
    float fResult = FLT_MAX;
    float fBestDistance = FLT_MAX;
    IndexList indices;
    BSGeometrySegmentData* pThis = const_cast<BSGeometrySegmentData*>(this);
    CollectMatchingSubsegments(pThis, auiSegmentIndex, arBoneName, &indices, true);
    FindClosestValueFunctor functor = { pThis, &auiSegmentIndex, &afCutOffset, &fBestDistance, &fResult };
    FUN_141b9f180(&indices, functor);
    return fResult;
}
}   // namespace f4m_141b9dc40

// @f4 0x141b9ddb0
namespace f4m_141b9ddb0 {
// BSGeometrySegmentSharedData  // src: PDB 1.10.155
struct BSGeometrySegmentSharedData
{
    char pad0[0x18];                  // 0x00
    unsigned int* pSegmentStarts;     // 0x18
};

// BSGeometrySegmentData  // src: PDB 1.10.155
struct BSGeometrySegmentData
{
    struct Segment
    {
        unsigned int uiStartIndex;       // 0x00
        unsigned int uiNumPrimitives;    // 0x04
        unsigned int uiParentArrayIndex; // 0x08
        unsigned int uiChildCount;       // 0x0c
        unsigned char ucDisabledCount;   // 0x10
    };

    struct DrawData
    {
        unsigned int uiStartIndex;    // 0x00
        unsigned int uiNumPrimitives; // 0x04
    };

    char niObjectBase[0x10];                          // 0x00 NiObject
    BSGeometrySegmentSharedData* spSharedData;        // 0x10
    Segment* pSegments;                               // 0x18
    DrawData* pSegmentDrawData;                       // 0x20
    unsigned int uiNumDraws;                          // 0x28
    unsigned int uiNumSegments;                       // 0x2c
    unsigned int uiTotalNumSegments;                  // 0x30
    unsigned int uiTotalNumPrimitives;                // 0x34
    unsigned int uiSegToZeroMap;                      // 0x38
    bool bSegmentsChanged;                            // 0x3c
    bool bIgnoreSegments;                             // 0x3d
};

void FUN_141b9ded0(__int64 thisPtr, unsigned int segmentIndex); // BSGeometrySegmentData::AddSegmentToDrawDataIfEnabled  // src: PDB 1.10.155
void FUN_141b9df50(__int64 thisPtr, unsigned int startIndex, unsigned int numPrimitives); // BSGeometrySegmentData::AddRangeToDrawData  // src: PDB 1.10.155
void FUN_142936d38(__int64 dest, int value, __int64 size); // memset  // src: PDB 1.10.155

// BSGeometrySegmentData::UpdateDrawData  // src: PDB 1.10.155
void FUN_141b9ddb0(BSGeometrySegmentData* thisPtr)
{
    if (thisPtr->bSegmentsChanged)
    {
        FUN_142936d38((__int64)thisPtr->pSegmentDrawData, 0, 8LL * thisPtr->uiTotalNumSegments);
        thisPtr->uiNumDraws = 0;

        for (unsigned int i = 0; i < thisPtr->uiNumSegments; ++i)
        {
            unsigned int segmentIndex = i;
            if (i == thisPtr->uiSegToZeroMap)
                segmentIndex = 0;

            unsigned int segmentStart = 0xFFFFFFFFu;
            if (segmentIndex < thisPtr->uiNumSegments)
            {
                BSGeometrySegmentSharedData* sharedData = thisPtr->spSharedData;
                if (sharedData != nullptr)
                    segmentStart = sharedData->pSegmentStarts[segmentIndex];
                else
                    segmentStart = segmentIndex;
            }

            BSGeometrySegmentData::Segment* segment = &thisPtr->pSegments[segmentStart];
            if (segment->ucDisabledCount != 0 || segment->uiNumPrimitives == 0)
            {
                unsigned int childCount = segment->uiChildCount;
                if (childCount != 0)
                {
                    unsigned int childIndex = segmentStart + 1;
                    unsigned int childEnd = childIndex + childCount;
                    for (; childIndex < childEnd; ++childIndex)
                        FUN_141b9ded0((__int64)thisPtr, childIndex);
                }
            }
            else
            {
                FUN_141b9df50((__int64)thisPtr, segment->uiStartIndex, segment->uiNumPrimitives);
            }
        }

        thisPtr->bSegmentsChanged = false;
    }
}
}   // namespace f4m_141b9ddb0

// @f4 0x141b9dea0
namespace f4m_141b9dea0 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Table_141b9dea0 {
    char unk00[0x20];
    void** buckets;       // 20
    unsigned int count;   // 28
    unsigned int unk2c;   // 2c
    unsigned int size;    // 30
};

// src: reasoned; clears every bucket and the element count. Name unknown.
void FUN_141b9dea0(Table_141b9dea0* table)
{
    memset(table->buckets, 0, (unsigned long long)table->size * 8);
    table->count = 0;
}
}   // namespace f4m_141b9dea0

// @f4 0x141b9ded0
namespace f4m_141b9ded0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSGeometrySegmentData
{
public:
    void FUN_141b9ded0(unsigned int auiArrayIndex);
    void AddRangeToDrawData(unsigned int start, unsigned int count);

    struct Segment
    {
        uint32_t first;
        uint32_t count;
        uint8_t unknown008[0x4];
        uint32_t numPrimitives;
        uint8_t enabled;
        uint8_t unknown011[0x3];
    };

    uint8_t unknown000[0x18];
    Segment* pSegments;
};

void BSGeometrySegmentData::FUN_141b9ded0(unsigned int auiArrayIndex)
{
    if (!pSegments[auiArrayIndex].enabled && pSegments[auiArrayIndex].count != 0)
    {
        AddRangeToDrawData(pSegments[auiArrayIndex].first, pSegments[auiArrayIndex].count);
        return;
    }
    unsigned int numPrimitives = pSegments[auiArrayIndex].numPrimitives;
    if (numPrimitives != 0)
    {
        unsigned int start = auiArrayIndex + 1;
        unsigned int end = start + numPrimitives;
        for (unsigned int index = start; index < end; ++index)
            FUN_141b9ded0(index);
    }
}
}   // namespace f4m_141b9ded0

// @f4 0x141b9df50
namespace f4m_141b9df50 {
class NiObject : public NiRefObject {};
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    void AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives);
    void MergeOverlappingDraws();

private:
    struct Segment;
    struct DrawData {
        uint32_t startIndex;
        uint32_t numPrimitives;
    };

    BSGeometrySegmentSharedData* sharedData;
    Segment* segments;
    DrawData* drawData;
    uint32_t drawCount;
};

inline void BSGeometrySegmentData::MergeOverlappingDraws()
{
    if (drawCount > 1) {
        for (uint32_t index = drawCount - 1; index > 0; --index) {
            const uint32_t currentStartIndex = drawData[index].startIndex;
            const uint32_t currentStart = currentStartIndex / 3;
            const uint32_t previousEnd = drawData[index - 1].startIndex / 3 + drawData[index - 1].numPrimitives;
            if (previousEnd >= currentStart) {
                const uint32_t currentEnd = currentStart + drawData[index].numPrimitives;
                DrawData& previous = drawData[index - 1];
                previous.startIndex = previous.startIndex < currentStartIndex ? previous.startIndex : currentStartIndex;
                previous.numPrimitives = (previousEnd > currentEnd ? previousEnd : currentEnd) - previous.startIndex / 3;
                --drawCount;
            }
        }
    }
}

// src: reasoned name (adds a triangle range to the draw list)
void BSGeometrySegmentData::AddRangeToDrawData(uint32_t startIndex, uint32_t numPrimitives)
{
    const uint32_t start = startIndex / 3;
    const uint32_t end = start + numPrimitives;
    if (drawCount != 0) {
        for (uint32_t index = 0; index < drawCount; ++index) {
            DrawData& draw = drawData[index];
            const uint32_t drawStart = draw.startIndex / 3;
            const uint32_t drawEnd = drawStart + draw.numPrimitives;
            if ((start >= drawStart && start <= drawEnd) || (end >= drawStart && end <= drawEnd) ||
                (start < drawStart && end > drawEnd)) {
                if (start >= drawStart && end <= drawEnd) {
                    return;
                }
                const uint32_t firstIndex = draw.startIndex < startIndex ? draw.startIndex : startIndex;
                const uint32_t last = end > drawEnd ? end : drawEnd;
                draw.startIndex = firstIndex;
                draw.numPrimitives = last - firstIndex / 3;
                MergeOverlappingDraws();
                return;
            }
        }
    }
    ++drawCount;
    DrawData& draw = drawData[drawCount - 1];
    draw.startIndex = startIndex;
    draw.numPrimitives = numPrimitives;
}
}   // namespace f4m_141b9df50
