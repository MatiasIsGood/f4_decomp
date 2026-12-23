// src/f4staging/f4blk_140170000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140178a80
namespace f4m_140178a80 {
extern "C" void FUN_141b111f0(void* self);

struct BSTArrayHeapAllocator_140178a80 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" void FUN_140178a80(BSTArrayHeapAllocator_140178a80* self)
{
    uint64_t count = 3;
    BSTArrayHeapAllocator_140178a80* p = self;
    do {
        if (p->data != nullptr) {
            FUN_141b111f0(p);
            p->size = 0;
        }
        p = reinterpret_cast<BSTArrayHeapAllocator_140178a80*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    } while (--count);
}
}   // namespace f4m_140178a80

// @f4 0x140178ad0
namespace f4m_140178ad0 {
extern "C" void FUN_14017d7b0(void* self, void* arg);

struct Cls_140178ad0 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x18];
    uint8_t unk30[0x8];
};

extern "C" void FUN_140178ad0(Cls_140178ad0* self, void** arg)
{
    void* obj = *arg;
    void* vtable = *static_cast<void**>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x198))(obj);
    if (result != nullptr) {
        FUN_14017d7b0(self->unk30, arg);
        return;
    }
    uint8_t* inner = static_cast<uint8_t*>(*arg);
    uint8_t type = *reinterpret_cast<uint8_t*>(inner + 0x1a);
    if (type == 0x3f || type == 0x4a) {
        FUN_14017d7b0(self->unk18, arg);
    } else {
        FUN_14017d7b0(self, arg);
    }
}
}   // namespace f4m_140178ad0

// @f4 0x140178b50
namespace f4m_140178b50 {
extern "C" bool FUN_1401798f0(const void* entry, uint32_t value);

struct Entry_140178b50 {
    uint8_t unk00[0x10];
};

struct Sub_140178b50 {
    Entry_140178b50* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool FUN_140178b50(Sub_140178b50* self, uint32_t value)
{
    for (uint32_t outer = 0; outer < 3; ++outer) {
        uint32_t count = self->count;
        uint32_t idx = 0xFFFFFFFFU;
        for (uint32_t i = 0; i < count && idx == 0xFFFFFFFFU; ++i) {
            if (FUN_1401798f0(&self->data[i], value)) {
                idx = i;
            }
        }
        if (idx != 0xFFFFFFFFU) {
            return true;
        }
        self = reinterpret_cast<Sub_140178b50*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    }
    return false;
}
}   // namespace f4m_140178b50

// @f4 0x140178be0
namespace f4m_140178be0 {
struct HeapArrayStorage
{
    void* elements;
    uint32_t capacity;
};

struct HeapArraySize
{
    uint32_t count;
};

struct HeapArray
{
    HeapArrayStorage storage;
    HeapArraySize size;
};

struct HashEntry;

struct EntryIndex
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const HashEntry* chainEnd;
    uint64_t allocatorReserved;
    HashEntry* entries;
};

struct EntryCollection
{
    EntryIndex index;
    HeapArray groups[3];
    uint32_t flags;
};

extern const HashEntry DAT_1436d859c;

HeapArrayStorage* FUN_141b10fd0(HeapArrayStorage* storage);
HeapArraySize* FUN_141b10d00(HeapArraySize* size);

inline void InitializeArray(HeapArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.size);
}

EntryCollection* FUN_140178be0(EntryCollection* collection)
{
    collection->index.capacity = 0;
    collection->index.freeSlots = 0;
    collection->index.lastFreeSlot = 0;
    collection->index.chainEnd = &DAT_1436d859c;
    collection->index.entries = 0;

    HeapArray* group = collection->groups;
    const int groupCount = sizeof(collection->groups) / sizeof(*group);
    for (int remaining = groupCount - 1; remaining >= 0; --remaining, ++group)
        InitializeArray(*group);

    collection->flags = 0;
    return collection;
}
}   // namespace f4m_140178be0

// @f4 0x140178cd0
namespace f4m_140178cd0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array and frees its buffer.
    void Clear()
    {
        if (Allocator::data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class TESFile;
class TESForm;

// src: PC_PDB_2019 (BGSConstructFormsInFileMap)
class BGSConstructFormsInFileMap
{
public:
    ~BGSConstructFormsInFileMap();

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTHashMap<const TESFile*, BGSConstructFormsInFileMap*>: the capacity at 0x0c, the free count at 0x10,
// the last free index at 0x14, the entries at 0x28; an entry owns its map)
class ConstructFormsByFileMap
{
public:
    struct Entry
    {
        const TESFile* pKey;                   // 0x00
        BGSConstructFormsInFileMap* pValue;    // 0x08
        Entry* pNext;                          // 0x10
    };

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    char cData18[0x28 - 0x18];
    Entry* pEntries;           // 0x28
};

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap: the maps by file, three form lists at 0x30, a count at 0x78)
class BGSConstructFormsInAllFilesMap
{
public:
    void Clear();

    ConstructFormsByFileMap kFileMaps;       // 0x00
    BSTArray<TESForm*> kForms[3];            // 0x30
    unsigned int uiCount;                    // 0x78
};

// Forgets every file's construct forms.
// src: PC_PDB_2019 0x140178cd0
void BGSConstructFormsInAllFilesMap::Clear()
{
    if (kFileMaps.pEntries)
    {
        ConstructFormsByFileMap::Entry* pEntry = kFileMaps.pEntries;
        unsigned int uiRemaining = kFileMaps.uiCapacity;
        while (uiRemaining--)
        {
            if (pEntry->pNext)
            {
                BGSConstructFormsInFileMap* pMap = pEntry->pValue;
                delete pMap;
                pEntry->pNext = 0;
            }
            ++pEntry;
        }
    }
    else
        kFileMaps.uiCapacity = 0;
    kFileMaps.uiFree = kFileMaps.uiCapacity;
    kFileMaps.uiLastFree = kFileMaps.uiCapacity;
    for (unsigned int i = 0; i < 3; ++i)
        kForms[i].Clear();
    uiCount = 0;
}
}   // namespace f4m_140178cd0
