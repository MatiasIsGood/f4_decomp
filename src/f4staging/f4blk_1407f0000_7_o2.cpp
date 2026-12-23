// src/f4staging/f4blk_1407f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407f7030
namespace f4m_1407f7030 {
class TESForm;
class BGSStoryManagerQuestNode;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(117, this);
}
}   // namespace f4m_1407f7030

// @f4 0x1407f7150
namespace f4m_1407f7150 {
struct TESQuest;  // TESQuest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407f7150();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestPtrArray::FUN_1407f7150()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407f7150

// @f4 0x1407f7210
namespace f4m_1407f7210 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1407f7ed0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407f7210(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407f7ed0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1407f7210

// @f4 0x1407f72d0
namespace f4m_1407f72d0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1407f7ee0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1407f72d0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407f7ee0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1407f72d0

// @f4 0x1407f73f0
namespace f4m_1407f73f0 {
class TESForm;
class BGSStoryManagerQuestNode;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory()
{
    FUN_140151c30(117);
    FUN_140151af0(this);
}
}   // namespace f4m_1407f73f0

// @f4 0x1407f7420
namespace f4m_1407f7420 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member68_Object
{
	char data[0x30];
};

struct Member98_Object
{
	char data[0x30];
};

#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
	BSTArrayHeapAllocator k48;
	unsigned int u58;
	char pad5c[0xc];
	Member68_Object k68;
	Member98_Object k98;
	BSTArrayHeapAllocator kc8;
	unsigned int ud8;
};
#pragma pack(pop)

extern void* DAT_142c56748[];
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_1407f72d0(void*);
void FUN_1407f7210(void*);
void FUN_1407f1db0(Object*);
void FUN_14072aa20(void*);
void FUN_140152030(Object*);

void FUN_1407f7420(Object* apThis)
{
	if (apThis->kc8.data)
	{
	apThis->kc8.Deallocate();
	apThis->ud8 = 0;
	}
	FUN_141b10fc0(&apThis->ud8);
	FUN_141b11250(&apThis->kc8);
	FUN_1407f72d0(&apThis->k98);
	FUN_1407f7210(&apThis->k68);
	if (apThis->k48.data)
	{
	apThis->k48.Deallocate();
	apThis->u58 = 0;
	}
	FUN_141b10fc0(&apThis->u58);
	FUN_141b11250(&apThis->k48);
	apThis->pVtable = DAT_142c56748;
	FUN_1407f1db0(apThis);
	FUN_14072aa20(&apThis->k40);
	FUN_140152030(apThis);
}
}   // namespace f4m_1407f7420

// @f4 0x1407f7520
namespace f4m_1407f7520 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1407f7520(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1407f7520

// @f4 0x1407f7570
namespace f4m_1407f7570 {
extern uint32_t DAT_1438cce00;   // pool init state
extern uint8_t DAT_1438cc980[];  // pool
void FUN_141b0f450(void* pool, uint32_t* initState);
void FUN_141b0f2e0(void* pool, void* block, uint32_t flags);

struct PooledEntryHolder {
    ~PooledEntryHolder() { entry = 0; }

    void* unk00;
    void* unk08;
    void* entry;
};

// src: reasoned name (scalar deleting destructor returning the block to the pool)
PooledEntryHolder* FUN_1407f7570(PooledEntryHolder* holder, uint32_t flags)
{
    holder->~PooledEntryHolder();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, holder, 0);
    }
    return holder;
}
}   // namespace f4m_1407f7570

// @f4 0x1407f75c0
namespace f4m_1407f75c0 {
class BGSStoryManagerQuestNode;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

template<class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};

class StoryManagerQuestNodeFactory : public ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>
{
public:
    StoryManagerQuestNodeFactory* FUN_1407f75c0(uint32_t deletionFlags);
};

StoryManagerQuestNodeFactory* StoryManagerQuestNodeFactory::FUN_1407f75c0(uint32_t deletionFlags)
{
    ConcreteFormFactory<BGSStoryManagerQuestNode, 0x75>::~ConcreteFormFactory();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1407f75c0

// @f4 0x1407f7630
namespace f4m_1407f7630 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407f7420(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407f7630(void* object, uint32_t flags)
{
    FUN_1407f7420(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407f7630

// @f4 0x1407f7690
namespace f4m_1407f7690 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1407f7690(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1407f7690

// @f4 0x1407f76f0
namespace f4m_1407f76f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1407f76f0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1407f76f0

// @f4 0x1407f7750
namespace f4m_1407f7750 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuest*));
}
}   // namespace f4m_1407f7750

// @f4 0x1407f7790
namespace f4m_1407f7790 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407f7790(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407f7790

// @f4 0x1407f77e0
namespace f4m_1407f77e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1407f77e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1407f77e0

// @f4 0x1407f7830
namespace f4m_1407f7830 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407f7830

// @f4 0x1407f7900
namespace f4m_1407f7900 {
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

class TESForm;

// BGSStoryManagerQuestNode: a form class (0xE0 bytes).
class BGSStoryManagerQuestNode {
public:
    // BGSStoryManagerQuestNode::BGSStoryManagerQuestNode  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_1407f7080();
};

// ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: makes the forms of type 117.
class BGSStoryManagerQuestNodeFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSStoryManagerQuestNode.
TESForm* BGSStoryManagerQuestNodeFormFactory::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0xE0, 0, false);  // sizeof(BGSStoryManagerQuestNode)
    if (memory) {
        return static_cast<BGSStoryManagerQuestNode*>(memory)->FUN_1407f7080();
    }
    return nullptr;
}
}   // namespace f4m_1407f7900

// @f4 0x1407f7950
namespace f4m_1407f7950 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407f7950(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f7950

// @f4 0x1407f7990
namespace f4m_1407f7990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1407f7990(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1407f7990

// @f4 0x1407f7a30
namespace f4m_1407f7a30 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1407f7a30(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407f7a30

// @f4 0x1407f7a90
namespace f4m_1407f7a90 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1407f7a90(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1407f7a90

// @f4 0x1407f7af0
namespace f4m_1407f7af0 {
struct HandleMap1407f7af0Entry {
    void* key;
    unsigned int value;
    HandleMap1407f7af0Entry* next;
};

struct HandleMap1407f7af0 {
    unsigned int pad00;
    unsigned int capacity;
    char pad08[0x8];
    HandleMap1407f7af0Entry* sentinel;
    char pad18[0x8];
    HandleMap1407f7af0Entry* entries;
};

extern void FUN_141b10830(unsigned int* hash, const void* key, unsigned int seed);

// src: reasoned name (hash lookup that copies the stored value out when the key is present)
bool HandleMap1407f7af0_GetAt(HandleMap1407f7af0* map, void* const* key, unsigned int* value)
{
    unsigned int hash;
    FUN_141b10830(&hash, *key, 0);
    HandleMap1407f7af0Entry* result = 0;
    if (map->entries) {
        HandleMap1407f7af0Entry* e = &map->entries[hash & (map->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == *key) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != map->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}
}   // namespace f4m_1407f7af0

// @f4 0x1407f7b90
namespace f4m_1407f7b90 {
struct TESQuest;

struct BSTScatterEntry1407f7b90 {
    TESQuest* key;
    uint8_t pad08[0x8];
    BSTScatterEntry1407f7b90* next;
};

struct BSTScatterTable1407f7b90 {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    BSTScatterEntry1407f7b90* sentinel;
    uint8_t pad18[0x8];
    BSTScatterEntry1407f7b90* entries;
};

extern void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x1407f7b90
bool FUN_1407f7b90(BSTScatterTable1407f7b90* table, TESQuest* const& aKey, float& aValue)
{
    uint32_t hash;
    FUN_141b10830(&hash, aKey, 0);
    BSTScatterEntry1407f7b90* result = 0;
    if (table->entries) {
        BSTScatterEntry1407f7b90* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry) {
            if (entry->next) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->sentinel);
            }
        }
    }
    bool found = result != 0;
    if (found)
        aValue = *(float*)&result->pad08[0];
    return found;
}
}   // namespace f4m_1407f7b90

// @f4 0x1407f7c30
namespace f4m_1407f7c30 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerQuestNode;

const ENUM_FORM_ID kSMQN = static_cast<ENUM_FORM_ID>(0x75);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerQuestNode, kSMQN>*)
{
    return kSMQN;
}
}   // namespace f4m_1407f7c30

// @f4 0x1407f7c40
namespace f4m_1407f7c40 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1407f7c40(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1407f7c40

// @f4 0x1407f7c50
namespace f4m_1407f7c50 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407f7c50(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f7c50

// @f4 0x1407f7cb0
namespace f4m_1407f7cb0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407f7cb0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407f7cb0

// @f4 0x1407f7df0
namespace f4m_1407f7df0 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_1407f7df0(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_1407f7df0

// @f4 0x1407f7e60
namespace f4m_1407f7e60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407f7e60(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1407f7e60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_1407f7e60

// @f4 0x1407f7ea0
namespace f4m_1407f7ea0 {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuest*));
}
}   // namespace f4m_1407f7ea0

// @f4 0x1407f7ed0
namespace f4m_1407f7ed0 {
// Does nothing (an empty override or callback).
void FUN_1407f7ed0()
{
}
}   // namespace f4m_1407f7ed0

// @f4 0x1407f7ee0
namespace f4m_1407f7ee0 {
// Does nothing (an empty override or callback).
void FUN_1407f7ee0()
{
}
}   // namespace f4m_1407f7ee0

// @f4 0x1407f7ef0
namespace f4m_1407f7ef0 {
// Stand-in for the object whose int field at 0x58 is read.
struct UnkObject_1407f7ef0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    int unk58;
};

int FUN_1407f7ef0(UnkObject_1407f7ef0* self)
{
    return self->unk58;
}
}   // namespace f4m_1407f7ef0

// @f4 0x1407f7f00
namespace f4m_1407f7f00 {
// Returns the object it is given unchanged.
void* FUN_1407f7f00(void* self)
{
    return self;
}
}   // namespace f4m_1407f7f00

// @f4 0x1407f7f10
namespace f4m_1407f7f10 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_1407f7f10(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f10

// @f4 0x1407f7f20
namespace f4m_1407f7f20 {
// Returns the object it is given, unchanged.
void* FUN_1407f7f20(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f20

// @f4 0x1407f7f30
namespace f4m_1407f7f30 {
// Returns the object it is given, unchanged.
void* FUN_1407f7f30(void* object)
{
    return object;
}
}   // namespace f4m_1407f7f30

// @f4 0x1407f7f40
namespace f4m_1407f7f40 {
// src: reasoned name

extern unsigned char DAT_14374b018[];

void* FUN_1407f7f40()
{
    return DAT_14374b018;
}
}   // namespace f4m_1407f7f40

// @f4 0x1407f7f50
namespace f4m_1407f7f50 {
// src: reasoned name

extern unsigned char DAT_14374b01c[];

void* FUN_1407f7f50()
{
    return DAT_14374b01c;
}
}   // namespace f4m_1407f7f50

// @f4 0x1407f7f60
namespace f4m_1407f7f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f7f60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f60

// @f4 0x1407f7f70
namespace f4m_1407f7f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f7f70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f70

// @f4 0x1407f7f80
namespace f4m_1407f7f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f7f80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f80

// @f4 0x1407f7f90
namespace f4m_1407f7f90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1407f7f90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1407f7f90

// @f4 0x1407f7fa0
namespace f4m_1407f7fa0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1407f8430(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1407f7fa0();
};

void BSTScatterTable::FUN_1407f7fa0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1407f8430(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f7fa0
