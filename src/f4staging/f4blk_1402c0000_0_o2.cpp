// src/f4staging/f4blk_1402c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1402c0060
namespace f4m_1402c0060 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0x380];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_1402c0060(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x380) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0x388);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x38;
    return slot;
}
}   // namespace f4m_1402c0060

// @f4 0x1402c00f0
namespace f4m_1402c00f0 {
struct ItemPoolBlock
{
    void* items[16];
    ItemPoolBlock* next;
};

struct ItemPoolHeap
{
    void* heap;
};

struct ItemPool
{
    ItemPoolHeap allocator;
    ItemPoolBlock** tail;
    ItemPoolBlock* current;
    ItemPoolBlock* freeBlocks;
    void** cursor;
    ItemPoolBlock* first;
    uint32_t count;
};

void* FUN_141b13790(ItemPoolHeap* allocator, size_t size);

// src: reasoned name (hands out the next slot, chaining a new block when the current one is full)
void** FUN_1402c00f0(ItemPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 16) {
        ItemPoolBlock* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = static_cast<ItemPoolBlock*>(FUN_141b13790(&pool->allocator, sizeof(ItemPoolBlock)));
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first)
            pool->first = block;
    }
    ++pool->count;
    return pool->cursor++;
}
}   // namespace f4m_1402c00f0

// @f4 0x1402c0180
namespace f4m_1402c0180 {
extern "C" void* FUN_141b13f70(void* allocator, uint32_t size, uint32_t align);

struct FUN_1402c0180_Struct
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void* FUN_1402c0180(FUN_1402c0180_Struct* self)
{
    void* node = self->unk18;
    if (node != nullptr)
    {
        if (self->unk28 != (uint8_t*)node + 0x80)
        {
            goto have_node;
        }
    }

    {
        void* next = self->unk20;
        if (next != nullptr)
        {
            self->unk20 = *(void**)((uint8_t*)next + 0x80);
            node = next;
        }
        else
        {
            node = FUN_141b13f70(self->unk00, 0x88, 0x10);
        }

        if (node != nullptr)
        {
            void* link = (uint8_t*)node + 0x80;
            *(void**)link = nullptr;
            *(void**)(self->unk10) = node;
            self->unk10 = link;
        }

        self->unk18 = node;
        self->unk28 = node;
        if (self->unk30 == nullptr)
        {
            self->unk30 = node;
        }
    }

have_node:
    void* result = self->unk28;
    ++self->unk38;
    self->unk28 = (uint8_t*)result + 4;
    return result;
}
}   // namespace f4m_1402c0180

// @f4 0x1402c0270
namespace f4m_1402c0270 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1402bf190(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1402c0270(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1402bf190(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1402c0270

// @f4 0x1402c03d0
namespace f4m_1402c03d0 {
struct Allocator;
struct InternedString;
struct EntryValue;

struct EntryBlock
{
    InternedString* keys[6];
    EntryBlock* next;
    EntryValue* values[6];
    uint32_t count;
};

struct BlockTable
{
    Allocator* allocator;
    uint32_t size;
    uint32_t capacity;
    EntryBlock* root;
    EntryBlock* freeBlocks;
};

EntryBlock* FUN_141b138a0(BlockTable* table, uint32_t size);
bool FUN_1402ba0d0(BlockTable* table, EntryBlock** root, const InternedString* key,
                   const EntryValue* value, uint32_t* insertionIndex, bool insert);

inline EntryBlock* AcquireBlock(BlockTable* table)
{
    EntryBlock* block = table->freeBlocks;
    if (block)
        table->freeBlocks = block->next;
    else
    {
        block = FUN_141b138a0(table, 128);
        table->capacity += 6;
    }
    block->count = 0;
    return block;
}

bool FUN_1402c03d0(BlockTable* table, const InternedString* key, const EntryValue* value)
{
    if (!table->root)
    {
        EntryBlock* root = AcquireBlock(table);
        table->root = root;
        root->next = 0;
    }

    uint32_t insertionIndex;
    return FUN_1402ba0d0(table, &table->root, key, value, &insertionIndex, true);
}
}   // namespace f4m_1402c03d0

// @f4 0x1402c0460
namespace f4m_1402c0460 {
// FUN_1402c0460: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (FUN_141b138a0, 0x80 bytes, counting 6 more units), emptied and made the root;
// then FUN_1402b9fc0 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void FUN_1402c0460(void* key, void* value);
    MapBlock* FUN_141b138a0(uint32_t size);   // allocates a block
    void FUN_1402b9fc0(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::FUN_1402c0460(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = FUN_141b138a0(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    FUN_1402b9fc0(&root, key, value, &result, false);
}
}   // namespace f4m_1402c0460

// @f4 0x1402c04f0
namespace f4m_1402c04f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402c04f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1402ba5b0(HashMap_1402c04f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1402bfbc0(HashMap_1402c04f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1402c04f0(HashMap_1402c04f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1402ba5b0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1402bfbc0(map);
    }
}
}   // namespace f4m_1402c04f0

// @f4 0x1402c05b0
namespace f4m_1402c05b0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

extern "C" void FUN_1402c05b0(uint8_t* self, uint32_t index, uint8_t* src)
{
    uint8_t* slot = self + (static_cast<uint64_t>(index) * 8);
    if (slot != nullptr) {
        FUN_141b41d70(slot, src);
    }
    uint64_t value = *reinterpret_cast<uint64_t*>(src + 8);
    uint32_t next = index + 1;
    *reinterpret_cast<uint64_t*>(self + static_cast<uint64_t>(next) * 8 + 0x30) = value;
}
}   // namespace f4m_1402c05b0

// @f4 0x1402c0730
namespace f4m_1402c0730 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void FUN_1402c0730(uint64_t* elements, uint32_t index, uint32_t count)
{
    uint32_t remaining = count - index;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(elements + index + 1, size, elements + index, size);
    memmove_s(elements + index + 8, size, elements + index + 7, size);
}
}   // namespace f4m_1402c0730

// @f4 0x1402c07a0
namespace f4m_1402c07a0 {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void FUN_1402c07a0(EntrySlots* slots, uint32_t first, uint32_t end)
{
    const uint32_t count = end - first;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(slots->entries[0]);
        Entry** entries = slots->entries + first;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = first;
        memmove_s(&slots->metadata[firstSlot + 1], bytes, &slots->metadata[firstSlot], bytes);
    }
}
}   // namespace f4m_1402c07a0

// @f4 0x1402c0830
namespace f4m_1402c0830 {
// src: reasoned name

extern unsigned char DAT_1458e2a00[];

void* FUN_1402c0830()
{
    return DAT_1458e2a00;
}
}   // namespace f4m_1402c0830

// @f4 0x1402c0840
namespace f4m_1402c0840 {
// src: reasoned name

extern unsigned char DAT_146723118[];

void* FUN_1402c0840()
{
    return DAT_146723118;
}
}   // namespace f4m_1402c0840

// @f4 0x1402c0850
namespace f4m_1402c0850 {
// src: reasoned name

extern unsigned char DAT_146723138[];

void* FUN_1402c0850()
{
    return DAT_146723138;
}
}   // namespace f4m_1402c0850

// @f4 0x1402c09b0
namespace f4m_1402c09b0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary700_1402c09b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x700) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x700);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1402c09b0

// @f4 0x1402c0c20
namespace f4m_1402c0c20 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c0c20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c0c20

// @f4 0x1402c0c70
namespace f4m_1402c0c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c0c70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c0c70

// @f4 0x1402c0cc0
namespace f4m_1402c0cc0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1402c0cc0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c0cc0

// @f4 0x1402c0cf0
namespace f4m_1402c0cf0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1402c0cf0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c0cf0

// @f4 0x1402c0d20
namespace f4m_1402c0d20 {
extern const unsigned char DAT_142c6b718[];

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* base);                // src: PDB 1.10.155

// Base subobject of a scene action.  // src: PDB 1.10.155
struct SceneActionBase {
    const void* vftable;          // 0x00
    uint32_t iActorID;            // 0x08
    uint16_t iStartPhase;         // 0x0c
    uint16_t iEndPhase;           // 0x0e
    uint32_t iFlags;              // 0x10
    uint8_t bActive : 1;          // 0x14
    uint8_t bActionComplete : 1;  // 0x14
    uint32_t iUniqueID : 30;      // 0x18
};

// BSTArray<unsigned int, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct __declspec(align(8)) HeadTrackArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BGSSceneActionConversationBase  // src: PDB 1.10.155
struct ConversationAction {
    SceneActionBase base;                  // 0x00
    void* pResponseTopicsA[4];             // 0x20
    void* pResponseSubtypeKeywordsA[4];    // 0x40
    void* pOutputModel;                    // 0x60
    HeadTrackArray iHeadTrackTargetA;      // 0x68
    uint32_t iHeadTargetValue;             // 0x80
    float fHeadTrackChangeTimer;           // 0x84
    void* pCurrentTopic;                   // 0x88
};

// BGSSceneActionConversationBase::BGSSceneActionConversationBase  // src: PDB 1.10.155
ConversationAction* FUN_1402c0d20(ConversationAction* thisPtr)
{
    HeadTrackArray* headTrack = &thisPtr->iHeadTrackTargetA;
    thisPtr->base.bActive = false;
    thisPtr->base.bActionComplete = false;
    thisPtr->base.iUniqueID = 0;
    thisPtr->base.vftable = DAT_142c6b718;
    thisPtr->base.iActorID = 0xFFFFFFFFu;
    thisPtr->base.iFlags = 0;
    thisPtr->base.iStartPhase = 0;
    thisPtr->base.iEndPhase = 0;
    FUN_141b10fd0(&headTrack->allocator);
    FUN_141b10d00(&headTrack->base);
    thisPtr->iHeadTargetValue = 0;
    thisPtr->fHeadTrackChangeTimer = 0.0f;
    thisPtr->pCurrentTopic = nullptr;
    for (uint32_t i = 0; i < 4; ++i) {
        thisPtr->pResponseTopicsA[i] = nullptr;
        thisPtr->pResponseSubtypeKeywordsA[i] = nullptr;
    }
    thisPtr->pOutputModel = nullptr;
    return thisPtr;
}
}   // namespace f4m_1402c0d20

// @f4 0x1402c0dc0
namespace f4m_1402c0dc0 {
enum ChunkID
{
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_DTID = 0x44495444,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class ScrapHeap
{
public:
    void* FUN_141b13f70(size_t size, uint32_t alignment);         // Allocate
    void FUN_141b14580(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // creates the singleton

extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern const uint32_t DAT_1436e0218[4];                           // topic chunks (PTOP NTOP NETO QTOP)
extern const uint32_t DAT_1436e0228[4];                           // keyword chunks (VENC PLVD JOUT DALC)

class TESTopic;
class BGSKeyword;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class DialogueTargetIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_1400dd160(uint32_t count);                           // resizes the array to count elements

    uint32_t* data_() const { return static_cast<uint32_t*>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual uint32_t GetType() const;                             // slot 8 (5 = dialogue)

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool LoadConversationChunk(TESFile* file);              // reads one chunk shared by the conversation actions

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    TESTopic* m_onam;                       // 60 ONAM
    DialogueTargetIDArray m_dialogueTargets; // 68 DTID
};

// src: reasoned name (loads the chunks shared by the conversation scene actions; called from their Load)
bool BGSSceneActionConversationBase::LoadConversationChunk(TESFile* file)
{
    bool handled = false;
    const ChunkID chunk = file->FUN_1401316e0();
    for (uint32_t i = 0; !handled && i < 4; ++i) {
        if (chunk == DAT_1436e0218[i]) {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_topics[i] = (TESTopic*)(uintptr_t)formID;
            handled = true;
        } else if (chunk == DAT_1436e0228[i]) {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, 4);
            m_keywords[i] = (BGSKeyword*)(uintptr_t)(formID == 2 ? 0 : formID);
            handled = true;
        }
    }
    if (!handled) {
        if (file->FUN_1401316e0() == CHUNK_ONAM) {
        uint32_t formID = 0;
        if (file->FUN_1401317f0(&formID, 4))
            m_onam = (TESTopic*)(uintptr_t)formID;
            handled = true;
        } else if (file->FUN_1401316e0() == CHUNK_DTID && (file->m_formVersion >= 0x42 || GetType() == 5)) {
        const uint32_t count = file->m_chunkSize >> 2;
        if (count) {
            uint32_t* ids = (uint32_t*)GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(count * sizeof(uint32_t), 8);
            file->FUN_1401317f0(ids, count * sizeof(uint32_t));
            m_dialogueTargets.FUN_1400dd160(count);
            for (uint32_t i = 0; i < count; ++i)
                m_dialogueTargets.data_()[i] = ids[i];
            GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(ids);
        }
            handled = true;
        }
    }
    return handled;
}
}   // namespace f4m_1402c0dc0

// @f4 0x1402c0fd0
namespace f4m_1402c0fd0 {
class TESFile;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

TESForm* FUN_140152c90(uint32_t formID);                          // looks a form up by its form ID

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void FUN_1402c26e0(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* m_ownerQuest;     // 40
};

class BGSKeyword : public TESForm
{
};

class BGSSoundOutput : public TESForm
{
};

template <class T>
inline bool FixupForm(T*& form, BGSScene* scene)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && scene) {
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        form = dynamic_cast<T*>(FUN_140152c90(formID));
        return form != 0;
    }
    return true;
}
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void FUN_140597710(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    TESTopic* m_topics[4];                  // 20 PTOP NTOP NETO QTOP
    BGSKeyword* m_keywords[4];              // 40 VENC PLVD JOUT DALC
    BGSSoundOutput* m_soundOutput;          // 60 ONAM
};

// src: RTTI (vtable slot 2 of BGSSceneActionConversationBase)
void BGSSceneActionConversationBase::InitItem(BGSScene* scene)
{
    uint32_t formID;
    FUN_140597710(scene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(m_topics[i], scene) && m_topics[i]) {
            m_topics[i]->m_ownerQuest = scene->m_parentQuest;
            m_topics[i]->FUN_1402c26e0(scene);
        }
        FixupForm(m_keywords[i], scene);
    }
    BGSSoundOutput* output = m_soundOutput;
    if (output) {
        formID = (uint32_t)(uintptr_t)output;
        if (formID && scene) {
            TESForm::AddCompileIndex(formID, scene->GetFile(-1));
            output = dynamic_cast<BGSSoundOutput*>(FUN_140152c90(formID));
        }
        m_soundOutput = output;
    }
}
}   // namespace f4m_1402c0fd0
