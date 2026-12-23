// src/f4staging/f4blk_140780000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140785020
namespace f4m_140785020 {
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

Object* FUN_140785020(Container* container)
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
}   // namespace f4m_140785020

// @f4 0x1407852e0
namespace f4m_1407852e0 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0xc000];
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
void FUN_1407852e0(Queue* q, bool freeBlk) {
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
}   // namespace f4m_1407852e0

// @f4 0x140785390
namespace f4m_140785390 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0xc000];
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
void* FUN_140785390(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xc000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0xc008);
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
    q->cur += 0x60;
    return slot;
}
}   // namespace f4m_140785390

// @f4 0x140785440
namespace f4m_140785440 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140785440(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140785440(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_140785440

// @f4 0x140785480
namespace f4m_140785480 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140785480(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140785480(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 32);
}
}   // namespace f4m_140785480

// @f4 0x1407854d0
namespace f4m_1407854d0 {
struct TreeKey_1407854d0 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1407854d0 {
    TreeKey_1407854d0 keys[84];
    TreeNode_1407854d0* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1407854d0 {
    TreeKey_1407854d0 key;
    TreeNode_1407854d0* right;
    TreeSplit_1407854d0() : right(0) {}
};

struct TreePosition_1407854d0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1407854d0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1407854d0;
void* FUN_141b13790(Tree_1407854d0* tree, uint32_t blockSize);
bool FUN_1407822d0(Tree_1407854d0* tree, TreeNode_1407854d0* node, uint32_t& splitNeeded,
                   TreeSplit_1407854d0& split, const TreeKey_1407854d0& key, const uint64_t& value,
                   TreePosition_1407854d0& position, bool replace);

struct Tree_1407854d0 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1407854d0* root;
    TreeNode_1407854d0* freeList;

    TreeNode_1407854d0* AllocNode() {
        TreeNode_1407854d0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1407854d0*)FUN_141b13790(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool FUN_1407854d0(Tree_1407854d0* tree, const TreeKey_1407854d0& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1407854d0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1407854d0* oldRoot = tree->root;
    TreeSplit_1407854d0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1407854d0 position(&found);
    bool inserted = FUN_1407822d0(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1407854d0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1407854d0

// @f4 0x1407856d0
namespace f4m_1407856d0 {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void FUN_1407856d0(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable_1407856d0
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable_1407856d0* table = static_cast<SlotTable_1407856d0*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace f4m_1407856d0

// @f4 0x140785750
namespace f4m_140785750 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_140785750(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_140785750

// @f4 0x140785790
namespace f4m_140785790 {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void FUN_141b11260(Record* first, Record* second, Record* result, uint64_t size);

void FUN_140785790(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record));
}
}   // namespace f4m_140785790

// @f4 0x1407857d0
namespace f4m_1407857d0 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_1407857d0(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_1407857d0

// @f4 0x1407857f0
namespace f4m_1407857f0 {
struct Record
{
    uint8_t unknown000[0x20];
};

void FUN_141b11260(void* object, void* source, Record* record, uint32_t size);

void FUN_1407857f0(void* object, void* source)
{
    Record record;
    FUN_141b11260(object, source, &record, sizeof(record));
}
}   // namespace f4m_1407857f0

// @f4 0x140785810
namespace f4m_140785810 {
struct BSTArrayHeapAllocator_FUN_141b10fd0 : BSTArrayHeapAllocator { BSTArrayHeapAllocator_FUN_141b10fd0() throw(); };
struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase { BSTArrayBase_FUN_141b10d00() throw(); };

struct BSFastNavmeshTriLocation;
class BSPathingAvoidNodeArray;

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
};

extern NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
struct NavmeshPtrArray : BSTArrayHeapAllocator_FUN_141b10fd0, BSTArrayBase_FUN_141b10d00
{
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    char pad08[0x168 - 8];
};

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3>
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    NiPoint3 SearchCenter;                      // 0x168
    float fSearchRadius;                        // 0x174
    float fSphereRadius;                        // 0x178
    NavmeshPtrArray keepMeshesAround;           // 0x180
    BSPathingAvoidNodeArray* pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;                  // 0x1a0
    unsigned char ucActorTraversalFlags;        // 0x1a1
};

// src: PC_PDB_2019 0x140785810
NavMeshSearchFitSphere::NavMeshSearchFitSphere()
    : SearchCenter(DAT_145c08da0), fSearchRadius(0.0f), fSphereRadius(0.0f), pAvoidNodeArray(0), bAllowWaterTriangles(true), ucActorTraversalFlags(3)
{
}
}   // namespace f4m_140785810

// @f4 0x1407858b0
namespace f4m_1407858b0 {
struct Member180
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x178];
	Member180 k180;
};
extern void* DAT_142d00208[];
void FUN_140787700(void* apThis);
void FUN_1407875d0(Object* apThis);

void FUN_1407858b0(Object* apThis)
{
	apThis->pVtable = DAT_142d00208;
	FUN_140787700(&apThis->k180);
	FUN_1407875d0(apThis);
}
}   // namespace f4m_1407858b0
