// src/f4staging/f4blk_1424f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <cstdint>

// @f4 0x1424fe030
namespace f4m_1424fe030 {
void* FUN_1424fea80(void* pool);

struct Block_1424fe030 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fe030() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return FUN_1424fea80(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Gets a block from the pool with FUN_1424fea80 and resets its fields, leaving +0x8 alone; returns the block or null.
Block_1424fe030* FUN_1424fe030(void* pool)
{
    return new (pool) Block_1424fe030;
}
}   // namespace f4m_1424fe030

// @f4 0x1424fe070
namespace f4m_1424fe070 {
struct Result;

// Polls a pending operation until it completes or times out.
struct PendingRequest
{
    uint8_t unk000[0x110];
    Result* result;       // 0x110
    void* connection;     // 0x118
    uint8_t unk120[0x8];
    int64_t startTime;    // 0x128
    int64_t timeout;      // 0x130, zero waits forever

    Result* FUN_1424fe070();
};

int64_t FUN_141b158f0();
void FUN_1424fe0d0(PendingRequest* request);
bool FUN_1424fe150(PendingRequest* request);

// Starts the request and polls it; returns the result, or null when the connection drops or the timeout passes.
Result* PendingRequest::FUN_1424fe070()
{
    FUN_1424fe0d0(this);
    do
    {
        if (!connection)
            return 0;
        if (timeout && FUN_141b158f0() - startTime > timeout)
            return 0;
    } while (!FUN_1424fe150(this));
    return result;
}
}   // namespace f4m_1424fe070

// @f4 0x1424fe0d0
namespace f4m_1424fe0d0 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x28];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void FUN_1424fe0d0(AStarSearch_1407881e0* self) {
    if (self->start) return;
    AStarNode_1407881e0* e = 0;
    AStarNode_1407881e0** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace f4m_1424fe0d0

// @f4 0x1424fe310
namespace f4m_1424fe310 {
extern "C" uint64_t FUN_141b158f0();

struct FUN_14077f2c0_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool FUN_1424fe310(FUN_14077f2c0_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = FUN_141b158f0();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424fe310

// @f4 0x1424fe350
namespace f4m_1424fe350 {
// FUN_1424fe350: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1424fe350 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

struct SmallArray_1424fe350 {
    void FUN_1424fe350(bool a_freeMemory);

    SmallArrayAllocator_1424fe350 allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray_1424fe350::FUN_1424fe350(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1424fe350

// @f4 0x1424fe390
namespace f4m_1424fe390 {
struct RefObj_1424fe390 {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem_1424fe390 {
    uint64_t leadData[2];
    RefObj_1424fe390* ptr;
    uint64_t tailData[4];
    ~QueueElem_1424fe390() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1424fe390 {
    QueueElem_1424fe390 items[512];
    QueuePage_1424fe390* next;
};

struct PagedQueue_1424fe390 {
    QueuePage_1424fe390* headPage;
    QueuePage_1424fe390** tailNextPtr;
    QueuePage_1424fe390* tailPage;
    QueuePage_1424fe390* freePages;
    QueueElem_1424fe390* writePtr;
    QueueElem_1424fe390* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1424fe390* queue, QueuePage_1424fe390* page);

inline void PagedQueue_1424fe390::ReleaseHeadPage(bool freeMem) {
    QueuePage_1424fe390* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1424fe390(PagedQueue_1424fe390* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1424fe390();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_1424fe390* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1424fe390

// @f4 0x1424fe4e0
namespace f4m_1424fe4e0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct StackEntry {
    uint8_t unk00[0x10];
    NiRefObject* object;
    uint8_t unk18[0x20];
};

struct EntryStack {
    void FUN_1424fe9d0(bool flag);
    void FUN_1424fe4e0(bool flag);

    StackEntry* base;
    uint8_t unk08[0x20];
    StackEntry* top;
    int32_t depth;
};

// Pops the top entry.
void EntryStack::FUN_1424fe4e0(bool flag) {
    NiRefObject* object = top->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
    ++top;
    if (top >= base + 0x200) {
        FUN_1424fe9d0(flag);
    }
    --depth;
}
}   // namespace f4m_1424fe4e0

// @f4 0x1424fe590
namespace f4m_1424fe590 {
void* FUN_1424fea80(void* pool);

struct Block_1424fe590 {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block_1424fe590() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return FUN_1424fea80(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the owner's pool (its first field) and clears its fields except +0x8; returns the block or null.
Block_1424fe590* FUN_1424fe590(void** owner)
{
    return new (*owner) Block_1424fe590;
}
}   // namespace f4m_1424fe590

// @f4 0x1424fe5f0
namespace f4m_1424fe5f0 {
struct BTreeEntry_1424fe5f0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1424fe5f0
{
    BTreeEntry_1424fe5f0 entries[84];   // 000
    BTreeNode_1424fe5f0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1424fe5f0
{
    uint64_t unk00;   // 00
    BTreeNode_1424fe5f0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool FUN_1424fe5f0(const BTreeMap_1424fe5f0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1424fe5f0* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1424fe5f0

// @f4 0x1424fe6f0
namespace f4m_1424fe6f0 {
void FUN_1424fc920(void* object, void* first, void* second, void** member, void* third);

// Calls FUN_1424fc920 with the address of a local holding the object's member at +0x10.
void FUN_1424fe6f0(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    FUN_1424fc920(object, first, second, &member, third);
}
}   // namespace f4m_1424fe6f0

// @f4 0x1424fe720
namespace f4m_1424fe720 {
// Identifies the path agent being handed to the tracking helper.
struct AgentContext {
    void* node;
    void* agent;
};

// Helper in another unit of the movement module.
extern "C" int FUN_1424fc820(void* owner, void* path, float radius, const AgentContext& context, void* request);

// src: reasoned name from the neighbouring MovementPathManagerArbiter::RemoveAgent (modding community)
struct MovementPathManagerArbiter {
    void* field0;
    void* field8;
    void* field10;

    int TrackAgent(void* path, float radius, void* agent, void* request);
};

int MovementPathManagerArbiter::TrackAgent(void* path, float radius, void* agent, void* request) {
    AgentContext context;
    context.node = &this->field10;
    context.agent = agent;
    return FUN_1424fc820(this, path, radius, context, request);
}
}   // namespace f4m_1424fe720

// @f4 0x1424fe760
namespace f4m_1424fe760 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    bool FUN_1424fe760() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1424fe760() const
{
    return part && part->Check();
}
}   // namespace f4m_1424fe760

// @f4 0x1424fe790
namespace f4m_1424fe790 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool FUN_1424fe790() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_1424fe790() const
{
    return part && part->Check();
}
}   // namespace f4m_1424fe790

// @f4 0x1424fe7d0
namespace f4m_1424fe7d0 {
// FUN_1424fe7d0: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void FUN_1424fe7d0(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424fe7d0

// @f4 0x1424fe870
namespace f4m_1424fe870 {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* FUN_141b13790(Container* container, uint32_t size);

Object* FUN_1424fe870(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = FUN_141b13790(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace f4m_1424fe870

// @f4 0x1424fe9d0
namespace f4m_1424fe9d0 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x7000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_1424fe9d0(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_1424fe9d0

// @f4 0x1424fea80
namespace f4m_1424fea80 {
extern "C" uint8_t* FUN_141b13790(void* alloc, uint32_t sz);

void* FUN_1424fea80(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 28672) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 28672);
        } else {
            blk = FUN_141b13790(pool, 28680);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 28672) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 28672;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 56;
    return res;
}
}   // namespace f4m_1424fea80

// @f4 0x1424feb40
namespace f4m_1424feb40 {
struct TreeKey_1424feb40 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1424feb40 {
    TreeKey_1424feb40 keys[84];
    TreeNode_1424feb40* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1424feb40 {
    TreeKey_1424feb40 key;
    TreeNode_1424feb40* right;
    TreeSplit_1424feb40() : right(0) {}
};

struct TreePosition_1424feb40 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1424feb40(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1424feb40;
void* FUN_141b13790(Tree_1424feb40* tree, uint32_t blockSize);
bool FUN_1424fcca0(Tree_1424feb40* tree, TreeNode_1424feb40* node, uint32_t& splitNeeded,
                   TreeSplit_1424feb40& split, const TreeKey_1424feb40& key, const uint64_t& value,
                   TreePosition_1424feb40& position, bool replace);

struct Tree_1424feb40 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1424feb40* root;
    TreeNode_1424feb40* freeList;

    TreeNode_1424feb40* AllocNode() {
        TreeNode_1424feb40* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1424feb40*)FUN_141b13790(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool FUN_1424feb40(Tree_1424feb40* tree, const TreeKey_1424feb40& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1424feb40* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1424feb40* oldRoot = tree->root;
    TreeSplit_1424feb40 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1424feb40 position(&found);
    bool inserted = FUN_1424fcca0(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1424feb40* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1424feb40

// @f4 0x1424fed40
namespace f4m_1424fed40 {
// One 16-byte entry.
struct SlotEntry
{
    uint64_t data[2];
};

// Two parallel tables: 16-byte entries and a word per entry.
struct ParallelTables
{
    SlotEntry entries[84];  // 0x000
    uint64_t header;        // 0x540
    uint64_t words[84];     // 0x548

    void FUN_1424fed40(uint32_t first, uint32_t last);
};

// Moves the entries in [first, last) up one place in both tables, freeing slot first.
void ParallelTables::FUN_1424fed40(uint32_t first, uint32_t last)
{
    uint32_t count = last - first;
    if (count)
    {
        memmove_s(entries + first + 1, count * sizeof(SlotEntry), entries + first, count * sizeof(SlotEntry));
        memmove_s(words + first + 1, count * sizeof(uint64_t), words + first, count * sizeof(uint64_t));
    }
}
}   // namespace f4m_1424fed40

// @f4 0x1424fee20
namespace f4m_1424fee20 {
class IMovementPathManagerAgent;

void FUN_1424fee20(IMovementPathManagerAgent*)
{
}
}   // namespace f4m_1424fee20

// @f4 0x1424fee30
namespace f4m_1424fee30 {
class IMovementPathManagerAgent;

void FUN_1424fee30(IMovementPathManagerAgent*)
{
}
}   // namespace f4m_1424fee30

// @f4 0x1424fee40
namespace f4m_1424fee40 {
extern void* DAT_14302fdc8[];
extern void* DAT_14302fe48[];
void FUN_1424e6cc0(void* apThis);

void** FUN_1424fee40(void** apThis)
{
	FUN_1424e6cc0(apThis);
	apThis[0] = DAT_14302fdc8;
	apThis[3] = DAT_14302fe48;
	return apThis;
}
}   // namespace f4m_1424fee40

// @f4 0x1424fee80
namespace f4m_1424fee80 {
// IMovementPathManagerAgent subobject of MovementPathManagerAgent: only its vtable is touched here
struct MovementPathManagerAgent_IMovementPathManagerAgent {
    const void* const* vtable;
};

// MovementPathManagerAgent: a MovementAgent (vtable at +0) implementing IMovementPathManagerAgent (vtable at +0x18).  src: RTTI
struct MovementPathManagerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPathManagerAgent_IMovementPathManagerAgent iface;
};

// vtables of MovementPathManagerAgent and of its IMovementPathManagerAgent subobject (src: RTTI)
extern const void* const DAT_14302fdc8[];
extern const void* const DAT_14302fe48[];
// IMovementPathManagerAgent subobject destructor
void FUN_1424ef0f0(MovementPathManagerAgent_IMovementPathManagerAgent* iface);
// MovementAgent base destructor
void FUN_1424e6d00(MovementPathManagerAgent* agent);

// src: RTTI: destructor of MovementPathManagerAgent
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent)
{
    agent->vtable = DAT_14302fdc8;
    agent->iface.vtable = DAT_14302fe48;
    FUN_1424ef0f0(&agent->iface);
    FUN_1424e6d00(agent);
}
}   // namespace f4m_1424fee80

// @f4 0x1424feec0
namespace f4m_1424feec0 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_1424feec0(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424feec0

// @f4 0x1424feee0
namespace f4m_1424feee0 {
extern "C" {
    extern const void* DAT_146594840;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* FUN_1424feee0(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == DAT_146594840)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_1424feee0

// @f4 0x1424fef00
namespace f4m_1424fef00 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// BSTArrayHeapAllocator / BSTArrayBase constructors (not declared by BSTArray.h yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator) throw();
void FUN_141b10d00(BSTArrayBase* apBase) throw();

// src: PC_PDB_2019 (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// BSReadWriteLock::BSReadWriteLock
BSReadWriteLock* FUN_141b10910(BSReadWriteLock* apLock) throw();

// src: modding community (a spin lock constructed unlocked)
struct BSSpinLockConstructed
{
    BSSpinLockConstructed() { uiOwningThread = 0; uiLockCount = 0; }

    volatile uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: local storage flagged by the capacity's top bit)
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    BSTSmallArray()
    {
        BSTArrayBase& base = *this;
        FUN_141b10d00(&base);
    }
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue, reduced to what its constructor sets)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;                   // 00
    BSTSmallArray<void*, 3> messages;  // 08
    BSSpinLockConstructed lock;        // 30
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { if (pObject) pObject->IncRef(); }

    T* pObject;
};

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerRegisterInterface;

// src: PC_PDB_2019
class MovementArbiter
{
public:
    MovementArbiter() throw();
    virtual ~MovementArbiter();

    void* pMovementController;     // 08
    uint32_t uiFlags;              // 10
};

// src: PC_PDB_2019
class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
};

// src: PC_PDB_2019
class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
};

// src: PC_PDB_2019
class IMovementPathManagerDataTracker
{
public:
    virtual ~IMovementPathManagerDataTracker();
};

// src: PC_PDB_2019
class MovementPathManagerNullTracker : public IMovementPathManagerDataTracker
{
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class IMovementPathManagerAgent;

// src: PC_PDB_2019
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    enum PATH_MANAGER_STATE
    {
        PMS_NONE = 0
    };

    MovementPathManagerArbiter();
    virtual ~MovementPathManagerArbiter();

    BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator> pAgentsA; // 28
    IMovementControllerRegisterInterface* pRegisterInterface;         // 40
    PATH_MANAGER_STATE eState;                                        // 48
    BSTSmartPointer<BSPathingRequest> spRequest;                      // 50
    BSTSmartPointer<BSPathingSolution> spPath;                        // 58
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;       // 60
    BSReadWriteLock Lock;                                             // 68
    unsigned int MyID;                                                // 70
    IMovementPathManagerDataTracker* pDataTracker;                    // 78
};

// src: PC_PDB_2019 0x1424fef00
MovementPathManagerArbiter::MovementPathManagerArbiter()
    : pRegisterInterface(0), eState(PMS_NONE), spMessageQueue(new BSActorPathingMessageQueue)
{
    *FUN_141b10910(&Lock);
    MyID = 0;
    pDataTracker = &BSTSingletonImplicit<MovementPathManagerNullTracker>::QInstance();
}
}   // namespace f4m_1424fef00
