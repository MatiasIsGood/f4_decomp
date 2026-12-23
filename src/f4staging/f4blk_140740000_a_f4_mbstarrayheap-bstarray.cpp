// src/f4staging/f4blk_140740000_a_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14074a430
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14074a430 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESFile {
  public:
    bool GetChunkData(void *apData, unsigned auiMaxSize); // 0x1401317f0
    char fileState[0x2b8];
    unsigned uiChunkSize;
};

extern void FUN_1401549f0(unsigned &aiID, TESFile *apFile);

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue); // 0x141b107a0
}

typedef BSTArray<unsigned short, BSTArrayHeapAllocator> UShortArray;

// Resize the array after reading the 16-bit element count.
static __forceinline void Resize(UShortArray &array, unsigned count) {
    if (!count) {
        if (array.data)
            array.size = 0;
    } else if (count != array.size && count > array.capacity) {
        bool ok;
        if (array.capacity == 0)
            ok = array.Allocate(count, sizeof(unsigned short));
        else
            ok = array.Reallocate(count, array.size, 0, 0, sizeof(unsigned short));
        if (!ok)
            return;
    }
    array.size = count;
}

struct PrecutEntry {
    unsigned key;
    UShortArray *value;
    PrecutEntry *next;
    void Init(unsigned id, UShortArray *array, PrecutEntry *link) {
        key = id;
        value = array;
        next = link;
    }
};

struct PrecutTable {
    unsigned traits, capacity, freeCount, lastFree;
    PrecutEntry *sentinel;
    void *allocator;
    PrecutEntry *entries;

    static unsigned Hash(const unsigned &key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

// BSTHashMap passes the scatter table to the cleanup and rehash calls
// after the leading pointer. Only this specialization is needed here.
struct PrecutMap {
    void *hashPolicy;
    PrecutTable table;
};

// The deletion callback has an address but no stored state.
struct DeleteValues {};
extern void FUN_14074ae20(PrecutTable *table, const DeleteValues &);
extern void FUN_14074b430(const unsigned &key,
                          UShortArray *const &value); // BSTScatterTableKernel::NoOpFunctor
extern void FUN_140747d80(PrecutTable *table);        // BSTScatterTableBase::Rehash

// src: PC_PDB_2019 0x14074a430
void LoadPrecutMap(TESFile *apFile, PrecutMap &arOUTPrecuts) {
    PrecutTable &table = arOUTPrecuts.table;
    {
        DeleteValues deleter;
        FUN_14074ae20(&table, deleter);
    }
    if (PrecutEntry *entry = table.entries) {
        unsigned remaining = table.capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                FUN_14074b430(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        PrecutEntry *toFree = table.entries;
        MemoryManager::Instance().Deallocate(toFree, false);
        table.entries = 0;
        table.capacity = 0;
    } else {
        table.capacity = 0;
    }
    table.freeCount = 0;
    table.lastFree = 0;

    unsigned size = apFile->uiChunkSize;
    MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
    char *pointer = static_cast<char *>(autoBuffer.pPtr);
    apFile->GetChunkData(pointer, size);
    char *end = pointer + size;
    while (pointer < end) {
        unsigned formID = *reinterpret_cast<unsigned *>(pointer);
        pointer += sizeof(formID);
        FUN_1401549f0(formID, apFile);
        unsigned short count = *reinterpret_cast<unsigned short *>(pointer);
        pointer += sizeof(count);
        void *memory = MemoryManager::Instance().Allocate(sizeof(UShortArray), 0, false);
        UShortArray *array = memory ? new (memory) UShortArray : 0;
        unsigned hash = PrecutTable::Hash(formID);
        for (;;) {
            PrecutEntry *entries = table.entries;
            if (entries) {
                unsigned mask = table.capacity - 1;
                PrecutEntry *target = &entries[(table.capacity - 1) & hash];
                if (!target->next) {
                    target->Init(formID, array, table.sentinel);
                    --table.freeCount;
                    // Empty buckets jump directly to the shared array read.
                    goto inserted;
                }
                PrecutEntry *entry = target;
                do {
                    if (entry->key == formID) {
                        entry->value = array;
                        // A replacement exits both the chain walk and the rehash loop.
                        goto inserted;
                    }
                    entry = entry->next;
                } while (entry != table.sentinel);
                PrecutEntry *fresh = 0;
                unsigned freeCount = table.freeCount;
                if (freeCount) {
                    while (!fresh) {
                        table.lastFree = (table.lastFree - 1) & mask;
                        PrecutEntry *probe = &entries[table.lastFree];
                        if (!probe->next)
                            fresh = probe;
                    }
                    table.freeCount = freeCount - 1;
                    PrecutEntry *home = &entries[PrecutTable::Hash(target->key) & (table.capacity - 1)];
                    if (target == home) {
                        fresh->Init(formID, array, target->next);
                        target->next = fresh;
                    } else {
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        target->Init(formID, array, table.sentinel);
                    }
                    // Both insertion cases skip rehash and read the array.
                    goto inserted;
                }
            }
            FUN_140747d80(&table);
        }
    inserted:
        if (count) {
            Resize(*array, count);
            unsigned bytes = count * 2u;
            memcpy_s(array->data, bytes, pointer, bytes);
            pointer += bytes;
        }
    }
}
}   // namespace f4m_14074a430
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
