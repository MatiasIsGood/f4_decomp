// src/f4staging/f4blk_140170000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14017d040
namespace f4m_14017d040 {
struct Local18;
struct Arg2;

struct Local18
{
	char pad00[0x8];
};

struct Member8_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x8];
	Member8_Arg2 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14017ad50(void*, void*, unsigned char);
void FUN_14017c900(void*);
void FUN_141b0f450(void*, void*);

unsigned int FUN_14017d040(void*, void*, Arg2* apArg2)
{
	Local18 kLocal18;
	if (apArg2)
	{
	FUN_14017ad50(&apArg2->k8, &kLocal18, 1);
	FUN_14017c900(&apArg2->k8);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg2, false);
	}
	return 1;
}
}   // namespace f4m_14017d040

// @f4 0x14017d0b0
namespace f4m_14017d0b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_14017ae60(void* table, void** deleter, bool value);
extern "C" void FUN_14017c9c0(void* table);
extern "C" void FUN_141b0f450(char* buffer, unsigned* fence);
extern "C" void FUN_141b0f2e0(void* buffer, void* item, bool free);

struct BGSConstructCellSubBlocksMap {
    void* mapTraits;     // src: PDB 1.10.155
    void* scatterTable;  // src: PDB 1.10.155
};

namespace BSContainer {
// HashMapDeleter<unsigned int, BGSConstructCellSubBlocksMap*>::operator()  // src: PDB 1.10.155
__int64 HashMapDeleter_BGSConstructCellSubBlocksMap_operator(void* deleter, const unsigned int* key, BGSConstructCellSubBlocksMap* apItem)
{
    void* apItema;
    if (apItem != nullptr) {
        FUN_14017ae60(&apItem->scatterTable, &apItema, true);
        FUN_14017c9c0(&apItem->scatterTable);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, apItem, false);
    }
    return 1;
}
}  // namespace BSContainer
}   // namespace f4m_14017d0b0

// @f4 0x14017d120
namespace f4m_14017d120 {
extern "C" {
void FUN_14017af70(void* a, void* b, bool c);
void FUN_14017ca80(void* a);
void FUN_141b0f2e0(void* a, void* b, bool c);
void FUN_141b0f450(void* a, void* b);
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
}

int FUN_14017d120(void* a1, void* a2, unsigned char* a3)
{
    if (!a3)
        return 1;
    unsigned char scratch;
    FUN_14017af70(a3 + 8, &scratch, true);
    FUN_14017ca80(a3 + 8);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, a3, false);
    return 1;
}
}   // namespace f4m_14017d120

// @f4 0x14017d190
namespace f4m_14017d190 {
// FUN_14017d190: deleter callback: tears down the given object and returns its block to the
// small-block pool; always reports success.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct PooledEntry
{
    void FUN_1401764d0();
};

unsigned int FUN_14017d190(void* a_context, void* a_key, PooledEntry* a_entry)
{
    if (a_entry) {
        a_entry->FUN_1401764d0();
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a_entry, 0);
    }
    return 1;
}
}   // namespace f4m_14017d190

// @f4 0x14017d1e0
namespace f4m_14017d1e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401777a0(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_14017d1e0(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_1401777a0(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_14017d1e0

// @f4 0x14017d230
namespace f4m_14017d230 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_1401322b0(unsigned __int64, unsigned int);
void FUN_140177e50(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int FUN_14017d230(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_1401322b0(auiArg1, 0x4000);
	FUN_140177e50(auiArg2, r0, apThis->u0);
	return 1;
}
}   // namespace f4m_14017d230

// @f4 0x14017d290
namespace f4m_14017d290 {
struct Arg;
void FUN_140179590(Arg* arg, uint8_t key);

// Hands the argument the captured key; always continues.
int FUN_14017d290(const uint8_t* key, Arg* arg)
{
    FUN_140179590(arg, *key);
    return 1;
}
}   // namespace f4m_14017d290

// @f4 0x14017d2b0
namespace f4m_14017d2b0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* FUN_14017d2b0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntry::FUN_14017d2b0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14017d2b0

// @f4 0x14017d300
namespace f4m_14017d300 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* FUN_14017d300(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntry::FUN_14017d300(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14017d300

// @f4 0x14017d350
namespace f4m_14017d350 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* FUN_14017d350(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntry::FUN_14017d350(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14017d350

// @f4 0x14017d3a0
namespace f4m_14017d3a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* FUN_14017d3a0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntry::FUN_14017d3a0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14017d3a0

// @f4 0x14017d3f0
namespace f4m_14017d3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_14017d3f0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_14017d3f0

// @f4 0x14017d440
namespace f4m_14017d440 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* FUN_14017d440(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntry::FUN_14017d440(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14017d440

// @f4 0x14017d490
namespace f4m_14017d490 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140e34b00(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14017d490(void* object, uint32_t flags)
{
    FUN_140e34b00(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14017d490

// @f4 0x14017d4f0
namespace f4m_14017d4f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14017ad50(void*, void*, unsigned char);
void* FUN_14017c900(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14017d4f0(Object* apArg1, int apArg2)
{
    int tmp;
    FUN_14017ad50(&apArg1->m8, &tmp, 1);
    FUN_14017c900(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14017d4f0

// @f4 0x14017d570
namespace f4m_14017d570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14017ae60(void*, void*, unsigned char);
void* FUN_14017c9c0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14017d570(Object* apArg1, int apArg2)
{
    int tmp;
    FUN_14017ae60(&apArg1->m8, &tmp, 1);
    FUN_14017c9c0(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14017d570

// @f4 0x14017d5f0
namespace f4m_14017d5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14017af70(void*, void*, unsigned char);
void* FUN_14017ca80(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14017d5f0(Object* apArg1, int apArg2)
{
    int tmp;
    FUN_14017af70(&apArg1->m8, &tmp, 1);
    FUN_14017ca80(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14017d5f0

// @f4 0x14017d670
namespace f4m_14017d670 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401777a0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14017d670(void* object, uint32_t flags)
{
    FUN_1401777a0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14017d670

// @f4 0x14017d6d0
namespace f4m_14017d6d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401764d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14017d6d0(void* object, uint32_t flags)
{
    FUN_1401764d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14017d6d0

// @f4 0x14017d730
namespace f4m_14017d730 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14017ac40(void*, void*, unsigned char);
void* FUN_14017c840(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14017d730(Object* apArg1, int apArg2)
{
    int tmp;
    FUN_14017ac40(&apArg1->m8, &tmp, 1);
    FUN_14017c840(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14017d730

// @f4 0x14017d7b0
namespace f4m_14017d7b0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_14017d7b0(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_14017d7b0

// @f4 0x14017d820
namespace f4m_14017d820 {
// OffsetData
struct OffsetData {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const OffsetData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t OffsetDataArrayScrap::Add(const OffsetData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(OffsetData));
    if (index != (uint32_t)-1) {
        new (&static_cast<OffsetData*>(data)[index]) OffsetData(item);
    }
    return index;
}
}   // namespace f4m_14017d820

// @f4 0x14017d890
namespace f4m_14017d890 {
// addr: 0x14017d890
// src: reasoned name

class BSScrapArrayAllocator;

struct Element_14017d890 {
    uint32_t first;
    void* second;
};

struct Array_14017d890 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

void FUN_14017d890(Array_14017d890* self, uint32_t first, void* second)
{
    Element_14017d890 item;
    item.first = first;
    item.second = second;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(self));
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, sizeof(Element_14017d890));
    if (index != 0xffffffff) {
        Element_14017d890* slot = &static_cast<Element_14017d890*>(self->data)[index];
        if (slot != NULL) {
            *slot = item;
        }
    }
}
}   // namespace f4m_14017d890

// @f4 0x14017d900
namespace f4m_14017d900 {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ConstructFormDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ConstructFormData) */);
}
}   // namespace f4m_14017d900

// @f4 0x14017d940
namespace f4m_14017d940 {
struct OffsetData;  // OffsetData
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OffsetDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(OffsetData) */);
}
}   // namespace f4m_14017d940

// @f4 0x14017d980
namespace f4m_14017d980 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>>
struct UintBGSConstructCellBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14017d980(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellBlocksMapEntryAllocator::FUN_14017d980(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSConstructCellBlocksMapEntry), 0, false);
}
}   // namespace f4m_14017d980

// @f4 0x14017d9d0
namespace f4m_14017d9d0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>>
struct UintBGSConstructCellSubBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14017d9d0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellSubBlocksMapEntryAllocator::FUN_14017d9d0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSConstructCellSubBlocksMapEntry), 0, false);
}
}   // namespace f4m_14017d9d0

// @f4 0x14017da20
namespace f4m_14017da20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellsMap*>>
struct UintBGSConstructCellsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14017da20(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellsMapEntryAllocator::FUN_14017da20(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSConstructCellsMapEntry), 0, false);
}
}   // namespace f4m_14017da20

// @f4 0x14017da70
namespace f4m_14017da70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructFormsMap*>>
struct UintBGSConstructFormsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14017da70(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructFormsMapEntryAllocator::FUN_14017da70(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSConstructFormsMapEntry), 0, false);
}
}   // namespace f4m_14017da70

// @f4 0x14017dac0
namespace f4m_14017dac0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_14017dac0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_14017dac0

// @f4 0x14017db10
namespace f4m_14017db10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>>
struct TESFileBGSConstructFormsInFileMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14017db10(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFileBGSConstructFormsInFileMapEntryAllocator::FUN_14017db10(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESFileBGSConstructFormsInFileMapEntry), 0, false);
}
}   // namespace f4m_14017db10

// @f4 0x14017dc60
namespace f4m_14017dc60 {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ConstructFormDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14017dc60

// @f4 0x14017dc90
namespace f4m_14017dc90 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void FUN_141b114b0(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void FUN_14017dc90(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            FUN_141b114b0(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_14017dc90

// @f4 0x14017de10
namespace f4m_14017de10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017de10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017de10

// @f4 0x14017de50
namespace f4m_14017de50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017de50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017de50

// @f4 0x14017de90
namespace f4m_14017de90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017de90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017de90

// @f4 0x14017ded0
namespace f4m_14017ded0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017ded0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017ded0

// @f4 0x14017df10
namespace f4m_14017df10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017df10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017df10

// @f4 0x14017df50
namespace f4m_14017df50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14017df50(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14017df50
