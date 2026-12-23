// src/f4staging/f4blk_1405b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1405b12f0
namespace f4m_1405b12f0 {
// FUN_1405b12f0: TESNPC copy of another NPC's owned data (src: pack; sits next to TESNPC virtual slot 8).
// Copies or frees each owned block to follow the source NPC, then optionally records the source.

extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern void FUN_141b10d00(BSTArrayBase* base);
extern void FUN_141b10fc0(BSTArrayBase* base);
extern void FUN_141b11250(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
};

struct BGSCharacterTint {
    struct Entry;
};

void FUN_1402aa9c0(void* list);

template <class T>
class BSTArray : public HeapObject, public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        if (data)
            size = 0;
        size = 0;
    }
    ~BSTArray()
    {
        FUN_1402aa9c0(this);
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

void CopyCharacterTints(BSTArray<BGSCharacterTint::Entry*>* dst, BSTArray<BGSCharacterTint::Entry*>* src);

struct Block24 : HeapObject {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    Block24() : a(0), b(0), c(0) {}
};

struct ListEntry {
    char data[0x28];
    ListEntry* next;
};

void FUN_1405d0a30(void* entry, void* value);

struct TableBlock : HeapObject {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;          // +0x0c
    uint32_t free;              // +0x10
    uint32_t good;              // +0x14
    void* sentinel;             // +0x18
    uint64_t unk20;
    ListEntry* entries;         // +0x28
};

extern char DAT_143715828[];
extern char DAT_143715824[];

void FUN_1405cc030(void* part);
void FUN_1405cc0f0(void* part);

struct Block1 : TableBlock {
    Block1()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = DAT_143715828;
        entries = 0;
    }
    ~Block1() { FUN_1405cc030(&unk08); }
};

struct Block2 : TableBlock {
    Block2()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = DAT_143715824;
        entries = 0;
    }
    ~Block2() { FUN_1405cc0f0(&unk08); }
    void Clear()
    {
        ListEntry* entry = entries;
        if (entry) {
            uint32_t count = capacity;
            while (count) {
                --count;
                if (entry->next) {
                    FUN_1405d0a30(entry, entry->data + 4);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }
};

struct Pointer8 : HeapObject {
    void* p;
};

void FUN_1405b97c0(void* npc);
void FUN_1405c5420(Block1* src, Block1* dst);
void FUN_1405c54c0(Block2* src, Block2* dst);

extern char* DAT_145aa4388;

struct NPC_FUN_1405b12f0 {
    char pad00[0x248];
    Block24* block248;          // +0x248
    char pad250[0x270 - 0x250];
    NPC_FUN_1405b12f0* source;  // +0x270
    char pad278[0x2d0 - 0x278];
    Pointer8* list2d0;          // +0x2d0
    void* array2d8;             // +0x2d8
    Block2* block2e0;           // +0x2e0
    uint8_t count2e8;           // +0x2e8
    uint8_t pad2e9;
    uint8_t byte2ea;            // +0x2ea
    uint8_t byte2eb;            // +0x2eb
    uint8_t byte2ec;            // +0x2ec
    uint8_t byte2ed;            // +0x2ed
    char pad2ee[0x2f8 - 0x2ee];
    Block1* block2f8;           // +0x2f8
    BSTArray<BGSCharacterTint::Entry*>* tints;  // +0x300
};

void FUN_1405b12f0(NPC_FUN_1405b12f0* npc, NPC_FUN_1405b12f0* other, bool setSource)
{
    FUN_1405b97c0(npc);

    Block24* src = other->block248;
    if (src && (src->a || src->b || src->c)) {
        if (!npc->block248)
            npc->block248 = new Block24;
        *npc->block248 = *other->block248;
    } else {
        Block24* block = npc->block248;
        if (block) {
            delete block;
            npc->block248 = 0;
        }
    }

    npc->byte2ea = other->byte2ea;
    npc->byte2eb = other->byte2eb;
    npc->byte2ec = other->byte2ec;
    npc->byte2ed = other->byte2ed;
    npc->count2e8 = other->count2e8;
    if (npc->count2e8) {
        npc->list2d0 = new Pointer8[npc->count2e8];
        for (uint32_t i = 0; i < npc->count2e8; ++i)
            npc->list2d0[i] = other->list2d0[i];
    }

    if (other->block2f8) {
        if (!npc->block2f8)
            npc->block2f8 = new Block1;
        FUN_1405c5420(other->block2f8, npc->block2f8);
    } else {
        Block1* block = npc->block2f8;
        if (block) {
            delete block;
            npc->block2f8 = 0;
        }
    }

    if (other->tints) {
        if (!npc->tints)
            npc->tints = new BSTArray<BGSCharacterTint::Entry*>;
        CopyCharacterTints(npc->tints, other->tints);
    } else {
        delete npc->tints;
        npc->tints = 0;
    }

    if (other->block2e0) {
        Block2* block = npc->block2e0;
        if (!block)
            npc->block2e0 = new Block2;
        else {
            ListEntry* entry = block->entries;
            if (entry) {
                uint32_t count = block->capacity;
                while (count) {
                    --count;
                    if (entry->next) {
                        FUN_1405d0a30(entry, entry->data + 4);
                        entry->next = 0;
                    }
                    ++entry;
                }
            } else {
                block->capacity = 0;
            }
            block->free = block->capacity;
            block->good = block->capacity;
        }
        FUN_1405c54c0(other->block2e0, npc->block2e0);
    } else {
        delete npc->block2e0;
        npc->block2e0 = 0;
    }

    if (setSource) {
        char* player = DAT_145aa4388;
        if (!player || npc != *(NPC_FUN_1405b12f0**)(player + 0xe0))
            npc->source = other;
    }
}
}   // namespace f4m_1405b12f0
