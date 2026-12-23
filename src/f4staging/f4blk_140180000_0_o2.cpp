// src/f4staging/f4blk_140180000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140180060
namespace f4m_140180060 {
struct TableEntry;
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_14017f120(ScatterTable* table);
bool FUN_14017b2e0(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t* key, const Value* value, bool* inserted);

void FUN_140180060(ScatterTable* table, const uint32_t& key, const Value& value)
{
    uint32_t computedHash;
    FUN_141b107a0(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!FUN_14017b2e0(table, table->entries, hash, &key, &value, &inserted))
    {
        FUN_14017f120(table);
    }
}
}   // namespace f4m_140180060

// @f4 0x1401800f0
namespace f4m_1401800f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401800f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14017b450(HashMap_1401800f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14017f230(HashMap_1401800f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1401800f0(HashMap_1401800f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14017b450(map, map->entries, hash, key, value, &existed))
    {
        FUN_14017f230(map);
    }
}
}   // namespace f4m_1401800f0

// @f4 0x140180180
namespace f4m_140180180 {
void FUN_141b107a0( uint32_t* outHash, uint32_t key, uint32_t seed );
bool FUN_14017b5c0( void* table, void* entries, uint32_t hash, const uint32_t* key, const void* value, bool* outInserted );
void FUN_14017f340( void* table );

struct ScatterTable  // src: reasoned
{
	uint64_t header[4];
	void* entries;

	__forceinline void InsertWithHash( uint32_t hash, const uint32_t* key, const void* value )
	{
		bool inserted;
		while ( !FUN_14017b5c0( this, entries, hash, key, value, &inserted ) )
		{
			FUN_14017f340( this );
		}
	}

	void FUN_140180180( const uint32_t* key, const void* value );  // src: reasoned
};

void ScatterTable::FUN_140180180( const uint32_t* key, const void* value )
{
	uint32_t hash;
	FUN_141b107a0( &hash, *key, 0 );
	InsertWithHash( hash, key, value );
}
}   // namespace f4m_140180180

// @f4 0x140180210
namespace f4m_140180210 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140180210
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14017b730(HashMap_140180210* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14017f450(HashMap_140180210* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140180210(HashMap_140180210* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14017b730(map, map->entries, hash, key, value, &existed))
    {
        FUN_14017f450(map);
    }
}
}   // namespace f4m_140180210

// @f4 0x1401802a0
namespace f4m_1401802a0 {
struct HashMap_1401802a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14017b8d0(HashMap_1401802a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14017f560(HashMap_1401802a0* map);

void FUN_1401802a0(HashMap_1401802a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14017b8d0(map, map->entries, keyHash, key, value, &result))
        FUN_14017f560(map);
}
}   // namespace f4m_1401802a0

// @f4 0x140180530
namespace f4m_140180530 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140180530(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140180530

// @f4 0x140180580
namespace f4m_140180580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140180580(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140180580

// @f4 0x1401805f0
namespace f4m_1401805f0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1401805f0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1401805f0

// @f4 0x140180650
namespace f4m_140180650 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140180650(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140180650

// @f4 0x140180690
namespace f4m_140180690 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const void* DAT_142c5b000[];

// The lock-free ring behind the static message queue.
struct PendingDecalRing;
PendingDecalRing* FUN_140185520(void* ring);

struct DecalArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>  src: RTTI
struct PendingSkinnedDecalQueue {
    const void* const* vtable;
    __declspec(align(128)) uint8_t storage[0x2000];
    PendingDecalRing* ring;

    void Construct() {
        vtable = DAT_142c5b000;
        ring = storage ? (FUN_140185520(storage), reinterpret_cast<PendingDecalRing*>(storage)) : 0;
    }
};

struct DecalSlots {
    uint32_t slots[63];
};

// The decal manager singleton; its constructor registers the instance first.  src: RTTI
struct BGSDecalManager {
    uint8_t singleton;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    PendingSkinnedDecalQueue pendingSkinnedDecals;
    DecalArray unk2180;
    DecalArray unk2198;
    uint32_t unk21B0;
    DecalArray unk21B8;
    uint32_t unk21D0;
    DecalArray unk21D8;
    DecalSlots unk21F0;

    BGSDecalManager* FUN_140180690();
};

extern BGSDecalManager* DAT_1458d4660;

BGSDecalManager* BGSDecalManager::FUN_140180690() {
    DAT_1458d4660 = this;
    unk04 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    pendingSkinnedDecals.Construct();
    unk2180.Construct();
    unk2198.Construct();
    unk21B0 = 0;
    unk21B8.Construct();
    unk21D0 = 0;
    unk21D8.Construct();
    uint32_t savedContext = DAT_146a8c9c0;
    memset(&unk21F0, 0, sizeof(unk21F0));
    DAT_146a8c9c0 = savedContext;
    return this;
}
}   // namespace f4m_140180690

// @f4 0x1401807a0
namespace f4m_1401807a0 {
extern const void* const DAT_142c5afd0[];
extern void* DAT_1458d4660;

void FUN_140181ca0(void* object, int mode);
void FUN_140184dc0(void* array, void* local);
void FUN_140185dc0(void* component);
void FUN_140185d50(void* component);
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct MessageQueue_1401807a0
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct DecalManager_1401807a0
{
    uint8_t unk000[0x80];
    const void* const* vtable;      
    uint8_t unk088[0x2078];
    void* unk2100;                  
    uint8_t unk2108[0x78];
    MessageQueue_1401807a0 queue;  
    uint8_t unk21a8[0x10];
    uint8_t unk21b8[0x10];
    uint8_t unk21c8[0x10];
};

void FUN_1401807a0(DecalManager_1401807a0* manager)
{
    FUN_140181ca0(manager, 0);

    MessageQueue_1401807a0* queue = (MessageQueue_1401807a0*)((uint8_t*)manager + 0x2180);
    uint32_t local;
    FUN_140184dc0(queue, &local);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    FUN_140185dc0((uint8_t*)manager + 0x21d8);
    FUN_140185dc0((uint8_t*)manager + 0x21b8);
    FUN_140185d50((uint8_t*)manager + 0x2198);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    FUN_141b10fc0(&queue->base);
    FUN_141b11250(queue);

    manager->unk2100 = 0;
    manager->vtable = DAT_142c5afd0;
    DAT_1458d4660 = 0;
}
}   // namespace f4m_1401807a0

// @f4 0x140180a10
namespace f4m_140180a10 {
struct BGSDecalEmitter;

struct BGSDecalManager {
    uint8_t pad00[0x2180];
    BSTArrayHeapAllocator DecalEmitterA_allocator;
    BSTArrayBase DecalEmitterA_base;
    uint8_t pad21a8[0x18];

    void AddDecalEmitter(BGSDecalEmitter* apEmitter);
};

extern const void* const DAT_142c4a948[];

extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, void* functor, uint32_t capacity, uint32_t elemSize);

// src: PC_PDB_2019 0x140180a10
void BGSDecalManager::AddDecalEmitter(BGSDecalEmitter* apEmitter)
{
    if (!apEmitter)
        return;

    BGSDecalManager* manager = this;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(DAT_142c4a948));
    functor[1] = &manager->DecalEmitterA_allocator;

    BSTArrayHeapAllocator* allocator = &manager->DecalEmitterA_allocator;
    uint32_t index = FUN_141b10d80(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(allocator) + 0x10), functor, allocator->capacity, 8);
    if (index != 0xFFFFFFFF) {
        BGSDecalEmitter** slot = reinterpret_cast<BGSDecalEmitter**>(allocator->data) + index;
        if (slot)
            *slot = apEmitter;
    }
}
}   // namespace f4m_140180a10
