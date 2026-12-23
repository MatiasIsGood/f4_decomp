// src/f4staging/f4blk_142720000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1427280e0
namespace f4m_1427280e0 {
// Scatter-table header; only the table pointer is read here. src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    int uiSize;
    int uiFree;
    int uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    void* pTable;
};

void FUN_141b10830(unsigned int* out, unsigned __int64 data, unsigned int seed);
int FUN_142727c90(ScatterTable* table, void* pTable, unsigned int hash, const BSFixedString* key,
                  void* const* value, void* previousValue);
void FUN_14272e500(ScatterTable* table);

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl. src: PDB 1.10.155
bool FUN_1427280e0(ScatterTable* table, const BSFixedString* aKey, void* const* aValue,
                   void* arPreviousValue)
{
    unsigned int computedHash;
    FUN_141b10830(&computedHash, (unsigned __int64)aKey->pData, 0);
    unsigned int hash = computedHash;
    int status;
    for (status = FUN_142727c90(table, table->pTable, hash, aKey, aValue, arPreviousValue);
         status == 0;
         status = FUN_142727c90(table, table->pTable, hash, aKey, aValue, arPreviousValue))
    {
        FUN_14272e500(table);
    }
    return status == 1;
}
}   // namespace f4m_1427280e0

// @f4 0x142728180
namespace f4m_142728180 {
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142728180
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int FUN_142727e00(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void FUN_14272e5d0();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool FUN_142728180(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142728180::FUN_142728180(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = FUN_142727e00(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        FUN_14272e5d0();
        result = FUN_142727e00(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142728180

// @f4 0x142728220
namespace f4m_142728220 {
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142728220
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int FUN_142727f70(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void FUN_14272e840();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool FUN_142728220(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142728220::FUN_142728220(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = FUN_142727f70(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        FUN_14272e840();
        result = FUN_142727f70(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142728220

// @f4 0x1427282c0
namespace f4m_1427282c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14272e430(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427276d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427282c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427276d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14272e430(table);
    }
}
}   // namespace f4m_1427282c0

// @f4 0x142728350
namespace f4m_142728350 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14272e6a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142727840(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142728350(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142727840(table, table->entries, keyHash, key, value, extra)) {
        FUN_14272e6a0(table);
    }
}
}   // namespace f4m_142728350

// @f4 0x1427283e0
namespace f4m_1427283e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14272e770(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427279b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427283e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427279b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14272e770(table);
    }
}
}   // namespace f4m_1427283e0

// @f4 0x142728470
namespace f4m_142728470 {
struct TableKey;
struct TableValue;

struct TableEntry
{
    TableKey* key;
    TableValue* value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_142727b20(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const* key, const TableValue* value, bool* inserted);
void FUN_14272e910(PointerTable* table);

void FUN_142728470(PointerTable* table, TableKey* const* key, const TableValue* value, bool* inserted)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!FUN_142727b20(table, table->entries, hash, key, value, inserted))
        FUN_14272e910(table);
}
}   // namespace f4m_142728470

// @f4 0x142728570
namespace f4m_142728570 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142728570(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142728570

// @f4 0x1427285c0
namespace f4m_1427285c0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1427285c0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1427285c0

// @f4 0x142728610
namespace f4m_142728610 {
void FUN_142728a60(void* apThis);

void* FUN_142728610(void* apThis)
{
	FUN_142728a60(apThis);
	return apThis;
}
}   // namespace f4m_142728610

// @f4 0x142728630
namespace f4m_142728630 {
void FUN_142728b50(void* apThis);

void* FUN_142728630(void* apThis)
{
	FUN_142728b50(apThis);
	return apThis;
}
}   // namespace f4m_142728630

// @f4 0x142728650
namespace f4m_142728650 {
void FUN_142728c40(void* apThis);

void* FUN_142728650(void* apThis)
{
	FUN_142728c40(apThis);
	return apThis;
}
}   // namespace f4m_142728650

// @f4 0x142728670
namespace f4m_142728670 {
extern const char DAT_1438be1b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142728670(Entry* entry)
{
    entry->field_10 = DAT_1438be1b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728670

// @f4 0x1427286d0
namespace f4m_1427286d0 {
void FUN_142728d90(void* apThis);

void* FUN_1427286d0(void* apThis)
{
	FUN_142728d90(apThis);
	return apThis;
}
}   // namespace f4m_1427286d0

// @f4 0x1427286f0
namespace f4m_1427286f0 {
extern char DAT_1438cc980[];      // cbuffer
extern uint32_t DAT_1438cce00;    // uiinitFence
extern uint32_t DAT_1438be1a4;    // deadbeef sentinel

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

class BSFixedString { const char* data; };
namespace BSScript { namespace UnlinkedTypes { struct ObjVariable { uint32_t type; uint64_t value; }; } }

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}
    ScrapHeap* pHeap;
    E* pEntries;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t capacity;
        if (auiSize) {
            capacity = 1;
            uint32_t n = 31;
            while (capacity < auiSize) {
                if (n-- == 0)
                    break;
                capacity += capacity;
            }
        } else {
            capacity = 0;
        }
        uiSize = capacity;
        uiFree = capacity;
        pSentinel = (entry_type*)&DAT_1438be1a4;
        uiLastFree = capacity;
    }
};

template <class Traits> class BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    BSTScatterTableBase(uint32_t auiSize) : BSTScatterTableKernel<Traits>(auiSize)
    {
        typename Traits::entry_type* table = auiSize
            ? (typename Traits::entry_type*)this->pHeap->Allocate((size_t)this->uiSize * sizeof(typename Traits::entry_type), 16)
            : 0;
        this->pEntries = table;
        if (auiSize && table) {
            uint32_t count = this->uiSize;
            if (count) {
                do {
                    table->next = 0;
                    ++table;
                } while (--count);
            }
        }
    }
};

template <class K, class V> class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
protected:
    BSTDefaultScrapScatterTable();
};

// src: PC_PDB_2019 0x1427286f0
template <>
BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable()
    : BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage> >, 8> >(0)
{
}
}   // namespace f4m_1427286f0

// @f4 0x142728750
namespace f4m_142728750 {
extern const char DAT_14382e0b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142728750(Entry* entry)
{
    entry->field_10 = DAT_14382e0b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728750

// @f4 0x1427287b0
namespace f4m_1427287b0 {
extern const char DAT_1438be1a8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1427287b0(Entry* entry)
{
    entry->field_10 = DAT_1438be1a8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1427287b0

// @f4 0x142728810
namespace f4m_142728810 {
void FUN_142728a60(void*);

void* FUN_142728810(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728a60(ptr);
    return apArg1;
}
}   // namespace f4m_142728810

// @f4 0x142728830
namespace f4m_142728830 {
void FUN_142728b50(void*);

void* FUN_142728830(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728b50(ptr);
    return apArg1;
}
}   // namespace f4m_142728830

// @f4 0x142728850
namespace f4m_142728850 {
// BSTScatterTableBase<...> constructor  // src: PDB 1.10.155
void FUN_142728c40(void* table, unsigned int baseSize);

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    char traitsBase[8];
    char table[1]; // BSTDefaultScrapScatterTable<...> at offset 8

    BSTHashMapBase* FUN_142728850(unsigned int auiBaseSize);
};

BSTHashMapBase* BSTHashMapBase::FUN_142728850(unsigned int auiBaseSize)
{
    BSTHashMapBase* self = this;
    FUN_142728c40(&this->table, auiBaseSize);
    return self;
}
}   // namespace f4m_142728850

// @f4 0x142728870
namespace f4m_142728870 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_142728870(InitObject* self)
{
    self->vtable = &DAT_1438be1b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142728870

// @f4 0x1427288d0
namespace f4m_1427288d0 {
void FUN_142728d90(void*);

void* FUN_1427288d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142728d90(ptr);
    return apArg1;
}
}   // namespace f4m_1427288d0

// @f4 0x1427288f0
namespace f4m_1427288f0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427288f0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427288f0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427288f0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427288f0* FUN_1427288f0(InitObject_1427288f0* self)
{
    self->vtable = &DAT_1438be1a4;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427288f0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427288f0

// @f4 0x142728950
namespace f4m_142728950 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_142728950(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_142728950

// @f4 0x1427289a0
namespace f4m_1427289a0 {
// The two handles the object takes from the database.
struct DatabaseHandles_1427289a0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1427289a0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1427289a0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14382e0b0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1427289a0* FUN_1427289a0(InitObject_1427289a0* self)
{
    self->vtable = &DAT_14382e0b0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1427289a0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1427289a0

// @f4 0x142728a00
namespace f4m_142728a00 {
// The two handles the object takes from the database.
struct DatabaseHandles_142728a00
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_142728a00
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_142728a00 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438be1a8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_142728a00* FUN_142728a00(InitObject_142728a00* self)
{
    self->vtable = &DAT_1438be1a8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_142728a00 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_142728a00

// @f4 0x142728a60
namespace f4m_142728a60 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1b4;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728a60 {
    uint64_t payload[2];
    ScrapEntry_142728a60* next;
};

struct ScrapStorage_142728a60 {
    ScrapHeap* heap;
    ScrapEntry_142728a60* entries;

    ScrapStorage_142728a60() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728a60 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728a60 storage;

    void ClearEntries() {
        ScrapEntry_142728a60* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728a60(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728a60(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728a60::ScrapTable_142728a60(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728a60(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1b4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728a60*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728a60), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728a60

// @f4 0x142728b50
namespace f4m_142728b50 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1ac;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728b50 {
    uint64_t payload[2];
    ScrapEntry_142728b50* next;
};

struct ScrapStorage_142728b50 {
    ScrapHeap* heap;
    ScrapEntry_142728b50* entries;

    ScrapStorage_142728b50() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728b50 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728b50 storage;

    void ClearEntries() {
        ScrapEntry_142728b50* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728b50(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728b50(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728b50::ScrapTable_142728b50(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728b50(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1ac),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728b50*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728b50), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728b50

// @f4 0x142728c40
namespace f4m_142728c40 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1b8;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728c40 {
    uint64_t payload[2];
    ScrapEntry_142728c40* next;
};

struct ScrapStorage_142728c40 {
    ScrapHeap* heap;
    ScrapEntry_142728c40* entries;

    ScrapStorage_142728c40() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728c40 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728c40 storage;

    void ClearEntries() {
        ScrapEntry_142728c40* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_142728c40(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728c40(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728c40::ScrapTable_142728c40(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728c40(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1b8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728c40*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728c40), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728c40

// @f4 0x142728d30
namespace f4m_142728d30 {
extern unsigned char DAT_1438be1b0[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" void FUN_141b0f450(void* cbuffer, void* initFence);
extern "C" void* FUN_141b0e470(void* cbuffer);

struct ScatterEntry;
struct ScrapHeap;

struct ScatterKernel
{
    char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
};

struct ScrapAllocator
{
    ScrapHeap* pThreadScrapHeap;
};

struct FUN_142728d30 : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    FUN_142728d30();
};

// Initializes an empty scatter table with the shared scrap heap.
FUN_142728d30::FUN_142728d30()
{
    pTerminator = (ScatterEntry*)DAT_1438be1b0;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    pThreadScrapHeap = (ScrapHeap*)FUN_141b0e470(&DAT_1438cc980);
    pTable = nullptr;
}
}   // namespace f4m_142728d30

// @f4 0x142728d90
namespace f4m_142728d90 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438be1a4;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_142728d90 {
    uint64_t payload[3];
    ScrapEntry_142728d90* next;
};

struct ScrapStorage_142728d90 {
    ScrapHeap* heap;
    ScrapEntry_142728d90* entries;

    ScrapStorage_142728d90() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_142728d90 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_142728d90 storage;

    void ClearEntries() {
        ScrapEntry_142728d90* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_142728d90(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_142728d90(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_142728d90::ScrapTable_142728d90(uint32_t initialSize)
    : capacity(CalcPow2Cap_142728d90(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438be1a4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_142728d90*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_142728d90), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_142728d90

// @f4 0x142728e80
namespace f4m_142728e80 {
extern const char DAT_1438be1a4[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142728e80(Entry* entry)
{
    entry->field_10 = DAT_1438be1a4;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728e80

// @f4 0x142728ee0
namespace f4m_142728ee0 {
extern const char DAT_14382e0b0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142728ee0(Entry* entry)
{
    entry->field_10 = DAT_14382e0b0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728ee0

// @f4 0x142728f40
namespace f4m_142728f40 {
extern const char DAT_1438be1a8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_142728f40(Entry* entry)
{
    entry->field_10 = DAT_1438be1a8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_142728f40

// @f4 0x142728fa0
namespace f4m_142728fa0 {
extern "C" {
    void FUN_141b41d70(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* FUN_142728fa0(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    FUN_141b41d70(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace f4m_142728fa0

// @f4 0x142728fd0
namespace f4m_142728fd0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_142728fd0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_142728fd0
