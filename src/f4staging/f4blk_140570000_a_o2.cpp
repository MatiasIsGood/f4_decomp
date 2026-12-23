// src/f4staging/f4blk_140570000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14057aaf0
namespace f4m_14057aaf0 {
struct HashEntry_14057aaf0
{
    void* key;
    void* value;
    HashEntry_14057aaf0* next;
};

struct HashTable_14057aaf0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    HashEntry_14057aaf0* sentinel;
    uint64_t unk18;
    HashEntry_14057aaf0* entries;
    uint64_t unk28;
};

struct MemoryManager_14057aaf0;
extern MemoryManager_14057aaf0 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager_14057aaf0* manager, int* state);
void FUN_141b0f2e0(MemoryManager_14057aaf0* manager, void* memory, bool aligned);  // src: symbol map (MemoryManager::Deallocate)

void FUN_140585600(void* key, void* value);
void FUN_140585580(void* key, void* value);
void FUN_140585590(void* key, void* value);
void FUN_1405855a0(void* key, void* value);
void FUN_1405855c0(void* key, void* value);
void FUN_1405855d0(void* key, void* value);
void FUN_1405855e0(void* key, void* value);
void FUN_1405855b0(void* key, void* value);
void FUN_140585560(void* key, void* value);
void FUN_140585610(void* key, void* value);
void FUN_1405855f0(void* key, void* value);
void FUN_1405800a0(HashTable_14057aaf0* table, void* unused, bool freeEntries);

extern HashTable_14057aaf0 DAT_143714138;
extern HashTable_14057aaf0 DAT_143714168;
extern HashTable_14057aaf0 DAT_143714198;
extern HashTable_14057aaf0 DAT_1437141c8;
extern HashTable_14057aaf0 DAT_1437141f8;
extern HashTable_14057aaf0 DAT_143714228;
extern HashTable_14057aaf0 DAT_143714258;
extern HashTable_14057aaf0 DAT_143714288;
extern HashTable_14057aaf0 DAT_1437142b8;
extern HashTable_14057aaf0 DAT_1437142e8;
extern HashTable_14057aaf0 DAT_143714350;
extern HashTable_14057aaf0 DAT_143714380;

template <void (*DestroyEntry)(void*, void*)>
__forceinline void Clear_14057aaf0(HashTable_14057aaf0* table)
{
    HashEntry_14057aaf0* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                DestroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        table->capacity = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->unk0c = table->capacity;
}

// Empties every lookup table of the set and frees their entry arrays.
void FUN_14057aaf0()
{
    Clear_14057aaf0<FUN_140585600>(&DAT_143714198);
    Clear_14057aaf0<FUN_140585580>(&DAT_1437141c8);
    Clear_14057aaf0<FUN_140585590>(&DAT_1437141f8);
    Clear_14057aaf0<FUN_1405855a0>(&DAT_143714228);
    Clear_14057aaf0<FUN_1405855c0>(&DAT_143714258);
    Clear_14057aaf0<FUN_1405855d0>(&DAT_143714288);
    Clear_14057aaf0<FUN_1405855e0>(&DAT_1437142b8);
    Clear_14057aaf0<FUN_1405855b0>(&DAT_1437142e8);
    Clear_14057aaf0<FUN_140585560>(&DAT_143714138);
    uint32_t unused;
    FUN_1405800a0(&DAT_143714168, &unused, true);
    Clear_14057aaf0<FUN_140585610>(&DAT_143714350);
    Clear_14057aaf0<FUN_1405855f0>(&DAT_143714380);
}
}   // namespace f4m_14057aaf0
