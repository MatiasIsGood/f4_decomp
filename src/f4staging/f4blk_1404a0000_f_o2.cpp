// src/f4staging/f4blk_1404a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1404af040
namespace f4m_1404af040 {
struct ImpactEntryTable;
struct ImpactDataSet;
struct MemoryManager;

extern const void* const DAT_142c8f808[];
extern const void* const DAT_142c8fa68[];
extern const void* const DAT_142c4bf38[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1404ae9c0(ImpactEntryTable* table);
void FUN_140152030(ImpactDataSet* form);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ImpactEntryTable
{
    uint32_t policy;
};

struct ImpactDataSet
{
    const void* const* formDispatch;
    uint64_t formState[3];
    const void* const* componentDispatch;
    uint64_t componentState;
    ImpactEntryTable entries;

    void Destroy()
    {
        formDispatch = DAT_142c8f808;
        componentDispatch = DAT_142c8fa68;
        FUN_1404ae9c0(&entries);
        componentDispatch = DAT_142c4bf38;
        FUN_140152030(this);
    }
};

ImpactDataSet* FUN_1404af040(ImpactDataSet* form, unsigned int flags)
{
    form->Destroy();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, form, false);
    }
    return form;
}
}   // namespace f4m_1404af040

// @f4 0x1404af0d0
namespace f4m_1404af0d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1404af0d0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1404af0d0

// @f4 0x1404af120
namespace f4m_1404af120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1404af120(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1404af120

// @f4 0x1404af190
namespace f4m_1404af190 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_1404af190(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1404af190

// @f4 0x1404af1e0
namespace f4m_1404af1e0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_1404af1e0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1404af1e0

// @f4 0x1404af230
namespace f4m_1404af230 {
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

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>>
struct BGSMaterialTypeBGSImpactDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1404af230(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMaterialTypeBGSImpactDataEntryAllocator::FUN_1404af230(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSMaterialTypeBGSImpactDataEntry), 0, false);
}
}   // namespace f4m_1404af230

// @f4 0x1404af320
namespace f4m_1404af320 {
extern void FUN_1404ad4b0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1404af320(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1404ad4b0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404af320

// @f4 0x1404af380
namespace f4m_1404af380 {
extern void FUN_1404ad590(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1404af380(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1404ad590(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404af380

// @f4 0x1404af4a0
namespace f4m_1404af4a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1404af4a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404af4a0

// @f4 0x1404af4e0
namespace f4m_1404af4e0 {
void FUN_141b138c0(void);

void FUN_1404af4e0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1404af4e0

// @f4 0x1404af520
namespace f4m_1404af520 {
void FUN_141b138c0(void);

void FUN_1404af520(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1404af520

// @f4 0x1404af5e0
namespace f4m_1404af5e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1404af5e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1404af5e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_1404af5e0

// @f4 0x1404af640
namespace f4m_1404af640 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1404af640
{
    uint64_t key;
    uint64_t value;
    HashEntry_1404af640* next;
};

struct HashMap_1404af640
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1404af640* sentinel;
    uint64_t unk18;
    HashEntry_1404af640* entries;
};

bool FUN_1404af640(HashMap_1404af640* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1404af640* found = nullptr;
    if (map->entries) {
        HashEntry_1404af640* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1404af640

// @f4 0x1404af6e0
namespace f4m_1404af6e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSImpactDataSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x68);
}
}   // namespace f4m_1404af6e0

// @f4 0x1404af6f0
namespace f4m_1404af6f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404af6f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404af6f0

// @f4 0x1404af700
namespace f4m_1404af700 {
// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BGSImpactData*: the counts of a hash table.
struct BGSMaterialTypeBGSImpactDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* FUN_1404af700(BGSMaterialTypeBGSImpactDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntryKernel::FUN_1404af700(BGSMaterialTypeBGSImpactDataEntry* entries)
{
    BGSMaterialTypeBGSImpactDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1404af700

// @f4 0x1404af760
namespace f4m_1404af760 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSImpactDataSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404af760

// @f4 0x1404af770
namespace f4m_1404af770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404af770(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404af770

// @f4 0x1404af780
namespace f4m_1404af780 {
class BGSImpactDataSet;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6> {
public:
    virtual unsigned FUN_1404af780() const;
};

unsigned ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6>::FUN_1404af780() const
{
    return 45;
}
}   // namespace f4m_1404af780

// @f4 0x1404af790
namespace f4m_1404af790 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1404af790(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1404af790

// @f4 0x1404af7b0
namespace f4m_1404af7b0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_1404af7b0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7b0

// @f4 0x1404af7d0
namespace f4m_1404af7d0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_1404af7d0(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7d0

// @f4 0x1404af7f0
namespace f4m_1404af7f0 {
extern "C" uint64_t FUN_1404af7f0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404af7f0

// @f4 0x1404af810
namespace f4m_1404af810 {
extern "C" uint64_t FUN_1404af810(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404af810

// @f4 0x1404af830
namespace f4m_1404af830 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1404af830(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404af830

// @f4 0x1404af840
namespace f4m_1404af840 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1404af840(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1404af840

// @f4 0x1404af860
namespace f4m_1404af860 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_1404af860(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1404af860

// @f4 0x1404af8e0
namespace f4m_1404af8e0 {
void FUN_1404af8e0(uint64_t* destination, uint32_t destinationIndex,
                   const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        const size_t bytes = static_cast<size_t>(count) * sizeof(*source);
        memcpy_s(destination + to, bytes, source + from, bytes);

        const size_t channelStride = 7;
        from += channelStride;
        to += channelStride;
        memcpy_s(destination + to, bytes, source + from, bytes);
    }
}
}   // namespace f4m_1404af8e0

// @f4 0x1404af960
namespace f4m_1404af960 {
// A free-list node.  Its link pointer lives at +0x30 and its use flag at +0x68.
struct PoolNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PoolNode* next;   // +0x30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;   // +0x68
};

struct NodePool
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;   // +0x0c
    uint32_t unk10;
    uint32_t unk14;
    PoolNode* head;   // +0x18

    void* FUN_141b138a0(uint32_t size);  // src: modding community
};

// src: reasoned name -- reclaims the head free-list node, or allocates a fresh one.
PoolNode* FUN_1404af960(NodePool* self)
{
    PoolNode* node = self->head;
    PoolNode* result;
    if (node)
    {
        result = node;
        self->head = node->next;
    }
    else
    {
        result = (PoolNode*)self->FUN_141b138a0(0x80);
        self->count += 6;
    }
    result->next = nullptr;
    result->unk68 = 0;
    return result;
}
}   // namespace f4m_1404af960

// @f4 0x1404af9b0
namespace f4m_1404af9b0 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_1404af9b0(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1404af9b0

// @f4 0x1404afa00
namespace f4m_1404afa00 {
void FUN_1404afa00()
{
}
}   // namespace f4m_1404afa00

// @f4 0x1404afa10
namespace f4m_1404afa10 {
// Returns the object itself.
void* FUN_1404afa10(void* self) { return self; }
}   // namespace f4m_1404afa10

// @f4 0x1404afa20
namespace f4m_1404afa20 {
// Returns the object itself.
void* FUN_1404afa20(void* self) { return self; }
}   // namespace f4m_1404afa20

// @f4 0x1404afa30
namespace f4m_1404afa30 {
// Returns the object itself.
void* FUN_1404afa30(void* self) { return self; }
}   // namespace f4m_1404afa30

// @f4 0x1404afa40
namespace f4m_1404afa40 {
// Returns the object itself.
void* FUN_1404afa40(void* self) { return self; }
}   // namespace f4m_1404afa40

// @f4 0x1404afa50
namespace f4m_1404afa50 {
unsigned __int64 FUN_1404afa50(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}
}   // namespace f4m_1404afa50

// @f4 0x1404afa60
namespace f4m_1404afa60 {
unsigned __int64 FUN_1404afa60(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}
}   // namespace f4m_1404afa60

// @f4 0x1404afa70
namespace f4m_1404afa70 {
struct Object_1404afa70
{
    void* FUN_1404afa70(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1404afa70::FUN_1404afa70(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1404afa70

// @f4 0x1404afa80
namespace f4m_1404afa80 {
struct Object_1404afa80
{
    void* FUN_1404afa80(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1404afa80::FUN_1404afa80(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1404afa80

// @f4 0x1404afa90
namespace f4m_1404afa90 {
// src: reasoned name

extern unsigned char DAT_1436ef0d8[];

void* FUN_1404afa90()
{
    return DAT_1436ef0d8;
}
}   // namespace f4m_1404afa90

// @f4 0x1404afaa0
namespace f4m_1404afaa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404afaa0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404afaa0

// @f4 0x1404afab0
namespace f4m_1404afab0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404afab0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404afab0

// @f4 0x1404afac0
namespace f4m_1404afac0 {
// Returns the object itself.
void* FUN_1404afac0(void* self) { return self; }
}   // namespace f4m_1404afac0

// @f4 0x1404afad0
namespace f4m_1404afad0 {
// Returns the object itself.
void* FUN_1404afad0(void* self) { return self; }
}   // namespace f4m_1404afad0

// @f4 0x1404afae0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404afae0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1404afc20(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1404afae0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1404afc20(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1404afae0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404afc20
namespace f4m_1404afc20 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_1404afc20(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1404af700(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1404afc20(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1404af700(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1404afc20

// @f4 0x1404afd90
namespace f4m_1404afd90 {
struct TreeNode_1404afd90 {
    uint64_t keys[6];
    TreeNode_1404afd90* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1404afd90 {
    uint64_t key;
    TreeNode_1404afd90* right;
    TreeSplit_1404afd90() : right(0) {}
};

struct TreePosition_1404afd90 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1404afd90(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1404afd90;
void* FUN_141b138a0(Tree_1404afd90* tree, uint32_t blockSize);
bool FUN_1404ad750(Tree_1404afd90* tree, TreeNode_1404afd90* node, uint32_t& splitNeeded,
                   TreeSplit_1404afd90& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1404afd90& position, bool replace);

struct Tree_1404afd90 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1404afd90* root;
    TreeNode_1404afd90* freeList;

    TreeNode_1404afd90* AllocNode() {
        TreeNode_1404afd90* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1404afd90*)FUN_141b138a0(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_1404afd90(Tree_1404afd90* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1404afd90* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1404afd90* oldRoot = tree->root;
    TreeSplit_1404afd90 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1404afd90 position(&found);
    bool inserted = FUN_1404ad750(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1404afd90* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1404afd90

// @f4 0x1404afeb0
namespace f4m_1404afeb0 {
struct Tree_1404afd90;

struct TreeNode_1404afeb0 {
    uint64_t keys[6];
    TreeNode_1404afeb0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1404afeb0 {
    uint64_t key;
    TreeNode_1404afeb0* right;
    TreeSplit_1404afeb0() : right(0) {}
};

struct TreePosition_1404afeb0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1404afeb0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1404afeb0;
void* FUN_141b138a0(Tree_1404afd90*,uint32_t);
bool FUN_1404ada30(Tree_1404afeb0* tree, TreeNode_1404afeb0* node, uint32_t& splitNeeded,
                   TreeSplit_1404afeb0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1404afeb0& position, bool replace);

struct Tree_1404afeb0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1404afeb0* root;
    TreeNode_1404afeb0* freeList;

    TreeNode_1404afeb0* AllocNode() {
        TreeNode_1404afeb0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1404afeb0*)FUN_141b138a0((Tree_1404afd90*)this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool FUN_1404afeb0(Tree_1404afeb0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1404afeb0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1404afeb0* oldRoot = tree->root;
    TreeSplit_1404afeb0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1404afeb0 position(&found);
    bool inserted = FUN_1404ada30(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1404afeb0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1404afeb0

// @f4 0x1404affd0
namespace f4m_1404affd0 {
struct HashMap_1404affd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1404ae0d0(HashMap_1404affd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1404afae0(HashMap_1404affd0* map);

void FUN_1404affd0(HashMap_1404affd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1404ae0d0(map, map->entries, keyHash, key, value, &result))
        FUN_1404afae0(map);
}
}   // namespace f4m_1404affd0
