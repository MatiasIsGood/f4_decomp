// src/f4staging/f4blk_1424b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1424b85a0
namespace f4m_1424b85a0 {
struct CodeList_1424b85a0 {
    uint16_t* data;
    uint64_t unk08;
    uint32_t count;
};

struct Entry_1424b85a0 {
    uint32_t value;
    CodeList_1424b85a0* codes;
    uint64_t unk10;
};

struct ScrapHeap_1424b85a0 {
    void* heap;
    uint32_t* items;
    uint32_t capacity;
};

struct ResultArray_1424b85a0 : ScrapHeap_1424b85a0 {
    BSTArrayBase base;
};

struct Source_1424b85a0 {
    uint64_t pad[0x28];
    uint32_t unk140;
    uint32_t count;
    uint64_t pad2[3];
    Entry_1424b85a0* entries;
};

struct PrivateFunctor_1424b85a0 {
    const void* const* vtable;
    ScrapHeap_1424b85a0* allocator;
};

extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

static bool IsEmpty_1424b85a0(const Entry_1424b85a0* cur, const Entry_1424b85a0* end)
{
    return cur < end && cur->unk10 == 0;
}

static Entry_1424b85a0* EndOf_1424b85a0(Source_1424b85a0* source)
{
    return source->entries ? source->entries + source->count : 0;
}

// src: PC_PDB_2019 0x1424b85a0
void FUN_1424b85a0(Source_1424b85a0* source, uint16_t word, ResultArray_1424b85a0* result)
{
    Entry_1424b85a0* entries = source->entries;
    Entry_1424b85a0* it = 0;
    Entry_1424b85a0* endA = 0;
    if (entries != 0) {
        uint32_t count = source->count;
        it = entries;
        endA = entries + count;
        while (IsEmpty_1424b85a0(it, endA))
            ++it;
    }
    Entry_1424b85a0* endB = EndOf_1424b85a0(source);

    if (it == endB)
        return;

    for (;;) {
        CodeList_1424b85a0* codes = it->codes;
        uint32_t value = it->value;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < codes->count && found == UINT32_MAX; ++i) {
            if (codes->data[i] == word)
                found = i;
        }
        if (found != UINT32_MAX) {
            PrivateFunctor_1424b85a0 functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = result;
            uint32_t index = result->base.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                result->capacity, sizeof(uint32_t));
            functor.vtable = DAT_142c496c8;
            if (index != UINT32_MAX) {
                uint32_t* slot = result->items + index;
                if (slot)
                    *slot = value;
            }
        }
        ++it;
        while (IsEmpty_1424b85a0(it, endA))
            ++it;
        if (it == endB)
            break;
    }
}
}   // namespace f4m_1424b85a0

// @f4 0x1424b86e0
namespace f4m_1424b86e0 {
extern "C" void FUN_1424b7f90(void* ctx, uint32_t key, bool flag);
struct _1424b86e0_Entry {
    uint32_t key;
    uint32_t pad04;
    _1424b86e0_Entry* next;
};

struct _1424b86e0_Iter {
    _1424b86e0_Entry* cur;
    _1424b86e0_Entry* end;

    _1424b86e0_Iter(_1424b86e0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1424b86e0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1424b86e0_Entry* entries;

    _1424b86e0_Iter Begin() const {
        return _1424b86e0_Iter(entries, cap);
    }

    _1424b86e0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied precut entries and applies each active precut.
// src: PC_PDB_2019 0x1424b86e0
void _1424b86e0_ApplyActivePrecuts(void* ctx, _1424b86e0_Table* table) {
    _1424b86e0_Iter it = table->Begin();
    _1424b86e0_Entry* end = table->End();
    while (it.cur != end) {
        FUN_1424b7f90(ctx, it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1424b86e0

// @f4 0x1424b8780
namespace f4m_1424b8780 {
struct Slot_1424b8780
{
    uint32_t key;                           
    uint32_t value;                         
    Slot_1424b8780* next;                   
};

struct Table_1424b8780
{
    uint8_t unk00[0x1a4];                   
    uint32_t size;                          
    uint8_t unk1a8[8];                      
    Slot_1424b8780* end;                    
    uint8_t unk1b8[8];                      
    Slot_1424b8780* slots;                  
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline bool Find_1424b8780(Table_1424b8780* table, uint32_t key, uint32_t* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_1424b8780* found = 0;
    if (table->slots) {
        Slot_1424b8780* slot = &table->slots[(table->size - 1) & hash];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

void FUN_1424b8780(Table_1424b8780* table, uint16_t value, int key, uint16_t* out, uint32_t* resultOut)
{
    int combined = key;
    if (value == 0xffff || key == 3)
        *out = value;
    else {
        combined = key % 3 | ((int)value << 2);
        for (;;) {
            uint32_t slotValue;
            if (Find_1424b8780(table, (uint32_t)combined, &slotValue)) {
                combined = (int)slotValue;
                continue;
            }
            *out = (uint16_t)((uint32_t)combined >> 2);
            combined &= 3;
            break;
        }
    }
    *resultOut = (uint32_t)combined;
}
}   // namespace f4m_1424b8780

// @f4 0x1424b8870
namespace f4m_1424b8870 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aValue, unsigned int aSeed);
}

struct PortalTableEntry;

struct PortalScatterTable {
    struct NoOpPreviousValueFunctor {};

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PortalTableEntry* pEntries;

    bool FUN_1400345a0(PortalTableEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arPrev);
    void FUN_1400363d0();

    static unsigned int Hash(const unsigned int& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& arKey, const unsigned int& arValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kPrev;
        while (!FUN_1400345a0(pEntries, uiHash, arKey, arValue, kPrev)) {
            FUN_1400363d0();
        }
    }
};

struct BSNavmeshArrayStub {
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

struct BSNavmeshMapStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSNavmeshGridStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSNavmesh {
public:
    void* pVftable;
    uint64_t iRefCount;
    BSNavmeshArrayStub Vertices;
    BSNavmeshArrayStub Triangles;
    BSNavmeshArrayStub ExtraEdgeInfo;
    BSNavmeshArrayStub DoorPortals;
    BSNavmeshArrayStub ClosedDoors;
    BSNavmeshArrayStub CoverArray;
    BSNavmeshMapStub CoverMap;
    BSNavmeshGridStub MeshGrid;
    BSNavmeshArrayStub Obstacles;
    void* pTriangleToObstacleMap;
    BSNavmeshArrayStub ObstaclePOVs;
    BSNavmeshMapStub Precuts;
    BSNavmeshMapStub ActivePrecutsA;
    uint64_t portalSwapsHeader;
    PortalScatterTable PortalSwapsA;

    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex);
};

static inline unsigned int PackPortalEdge(unsigned short aTriIndex, int aEdgeIndex)
{
    return (static_cast<unsigned int>(aTriIndex) << 2) | static_cast<unsigned int>(aEdgeIndex % 3);
}

// src: PC_PDB_2019 0x1424b8870
void BSNavmesh::SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex)
{
    PortalSwapsA.SetAt(PackPortalEdge(aOriginalTriIndex, aOriginalEdgeIndex), PackPortalEdge(aNewTriIndex, aNewEdgeIndex));
}
}   // namespace f4m_1424b8870

// @f4 0x1424b8960
namespace f4m_1424b8960 {
void FUN_1424ba020(void* table, const uint32_t* key);

struct Object_1424b8960
{
    void FUN_1424b8960(uint16_t index, int32_t value);

    uint8_t unk000[0x1a0];
    uint8_t table[8]; // 0x1a0
};

void Object_1424b8960::FUN_1424b8960(uint16_t index, int32_t value)
{
    uint32_t key = (value % 3) | ((uint32_t)index << 2);
    FUN_1424ba020(table, &key);
}
}   // namespace f4m_1424b8960

// @f4 0x1424b89b0
namespace f4m_1424b89b0 {
void FUN_1424b8870(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void FUN_1424b89b0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1424b8870(auiArg0, auiArg1, auiArg2, 0xffff, 0);
}
}   // namespace f4m_1424b89b0

// @f4 0x1424b89e0
namespace f4m_1424b89e0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct PortalSwapEntry {
    unsigned key;
    unsigned value;
    PortalSwapEntry* next;
};

struct PortalSwapTable {
    unsigned allocator, capacity;
    struct Availability {
        unsigned freeCount, freeIndex;
    } availability;
    PortalSwapEntry* sentinel;
    void* context;
    PortalSwapEntry* entries;

    static unsigned Hash(unsigned key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
    bool Get(unsigned key, unsigned& value) const {
        unsigned hash = Hash(key);
        PortalSwapEntry* found = 0;
        if (entries) {
            PortalSwapEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
    __forceinline void Erase(unsigned key) {
        unsigned hash = Hash(key);
        if (entries) {
            PortalSwapEntry* cursor = entries + (hash & (capacity - 1));
            if (cursor->next) {
                PortalSwapEntry* previous = 0;
                do {
                    if (cursor->key == key) {
                        PortalSwapEntry* next = cursor->next;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            cursor->next = 0;
                        } else {
                            cursor->next = 0;
                            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++availability.freeCount;
                        break;
                    }
                    previous = cursor;
                    cursor = cursor->next;
                } while (cursor != sentinel);
            }
        }
    }
};

class BSNavmesh {
public:
    void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

    char pad000[0x198];
    void* pad198;
    PortalSwapTable PortalSwapsA;
};

// src: PC_PDB_2019 0x1424b89e0
void BSNavmesh::ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex)
{
    unsigned key = (aEdgeIndex % 3) | (aTriangleIndex << 2);
    unsigned value;
    if (PortalSwapsA.Get(key, value)) {
        if (static_cast<unsigned short>(value >> 2) == 0xffff)
            PortalSwapsA.Erase(key);
    }
}
}   // namespace f4m_1424b89e0

// @f4 0x1424b8b60
namespace f4m_1424b8b60 {
uint64_t FUN_1424ba170(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1424b8b60(uint64_t arg1, uint16_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = static_cast<uint16_t>(arg3);
    FUN_1424ba170((arg1 + 0x1a0), reinterpret_cast<uintptr_t>(&localState1), arg3, arg4);
    return;
}
}   // namespace f4m_1424b8b60

// @f4 0x1424b8b90
namespace f4m_1424b8b90 {
struct Entry {
    uint8_t data[0x14];
    uint8_t flags;
    uint8_t rest[3];
};

class EntryTable {
public:
    bool HasFlag(uint16_t index);

    uint8_t pad0[0x28];
    Entry* entries;
    uint32_t unk30;
    uint8_t pad34[0x4];
    uint32_t count;
};

bool EntryTable::HasFlag(uint16_t index)
{
    if (index < count) {
        Entry* entry = &entries[index];
        if (entry && (entry->flags & 4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424b8b90
