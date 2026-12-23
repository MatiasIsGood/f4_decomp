// src/f4staging/f4blk_140770000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14077d090
namespace f4m_14077d090 {
// addr: 0x14077d090
// src: PC_PDB_2019 0x14077d090
// src: reasoned

struct WORLD_MAP_DATA_14077d090 {
    int iUsableWidth;
    int iUsableHeight;
};

// TESWorldSpace::GetWorldMapData
extern "C" WORLD_MAP_DATA_14077d090* FUN_140493610(void* apWorldSpace);

struct ParentSpaceNode_14077d090 {
    bool bInterior;
    void* pSpace;
    void* pCell;
};

struct SearchNode_14077d090 {
    void* pVtbl;
    ParentSpaceNode_14077d090 Space;
};

struct TeleportDoorSearch_14077d090 {
    char pad0[0x1a0];
    ParentSpaceNode_14077d090 GoalNode;
    int eRestriction;
};

bool FUN_14077d090(TeleportDoorSearch_14077d090* self, const SearchNode_14077d090* apNode) {
    if (self->eRestriction == 3) {
        WORLD_MAP_DATA_14077d090* pMap = apNode->Space.pSpace ? FUN_140493610(apNode->Space.pSpace) : 0;
        if (!apNode->Space.bInterior || !pMap || !pMap->iUsableWidth || !pMap->iUsableHeight) {
            return false;
        }
    } else if (apNode->Space.bInterior != self->GoalNode.bInterior || apNode->Space.pCell != self->GoalNode.pCell || apNode->Space.pSpace != self->GoalNode.pSpace) {
        return false;
    }
    return true;
}
}   // namespace f4m_14077d090

// @f4 0x14077d200
namespace f4m_14077d200 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14077d200(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077d200

// @f4 0x14077d280
namespace f4m_14077d280 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14077d280(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077d280

// @f4 0x14077d310
namespace f4m_14077d310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14077d310(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077d310

// @f4 0x14077d330
namespace f4m_14077d330 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14077d330(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077d330

// @f4 0x14077d3c0
namespace f4m_14077d3c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14077d3c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077d3c0

// @f4 0x14077d410
namespace f4m_14077d410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14077d410(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077d410

// @f4 0x14077d490
namespace f4m_14077d490 {
extern "C" void FUN_1407779e0(void* self, uint32_t val);
extern "C" void* DAT_142d00078;

struct BSPathfindingTemporary_14077d490 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_14077d490* FUN_14077d490(BSPathfindingTemporary_14077d490* self, uint32_t* val_ptr)
{
    FUN_1407779e0(self, *val_ptr);
    self->vtable = &DAT_142d00078;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace f4m_14077d490

// @f4 0x14077d4e0
namespace f4m_14077d4e0 {
// Fixed-size block pool handing out 0x58-byte list nodes.
struct NodeBlockPool;
void* FUN_14077fb20(NodeBlockPool* pool);

struct NodeKey
{
    void* first;
    void* second;
    void* third;
};

struct NodeLinks
{
    NodeLinks() {}
    void* parent;
    void* sibling;
    void* child;
};

struct PooledListNode
{
    PooledListNode(const NodeKey& k) : next(0), key(k), cost(0), estimate(0), owner(0), data(0) {}

    PooledListNode* next;   // 00
    NodeKey key;            // 08
    NodeLinks links;        // 20
    void* cost;             // 38
    void* estimate;         // 40
    void* owner;            // 48
    void* data;             // 50
};


// src: reasoned name; takes a node from the block pool and constructs it in place around the key.
PooledListNode* AllocatePooledListNode(NodeBlockPool* pool, const NodeKey& key)
{
    return new (FUN_14077fb20(pool)) PooledListNode(key);
}
}   // namespace f4m_14077d4e0

// @f4 0x14077d530
namespace f4m_14077d530 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void FUN_14077d530(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    FUN_141b10f40((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 0x18);
    return;
}
}   // namespace f4m_14077d530

// @f4 0x14077d570
namespace f4m_14077d570 {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void FUN_14077d570(UnkEntryArray* array, uint32_t extra)
{
    if (array->size + extra > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(array);
        FUN_141b10f40(array, allocatorFunctor, array->capacity, array->size + extra, 0x18);
    }
}
}   // namespace f4m_14077d570

// @f4 0x14077d5b0
namespace f4m_14077d5b0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct ParentSpaceNode
{
    char pad00[0x18];
};

namespace BSTArrayInternal
{
void SwapElements(void* first, void* second, void* temp, uint32_t itemSize);
}

// src: PC_PDB_2019 0x14077d5b0
template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& array, uint32_t start, uint32_t end)
{
    for (uint32_t front = start, back = end; front < back; ++front, --back)
    {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&array[front], &array[back], temp, sizeof(T));
    }
}

template void ArrayReverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& array, uint32_t start, uint32_t end);
}   // namespace f4m_14077d5b0

// @f4 0x14077d610
namespace f4m_14077d610 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct TeleportLink
{
    char data[0x18];
};

extern "C" void FUN_141b11260(void* element1, void* element2, void* temp, unsigned int elemSize);

// ArrayReverse<TeleportLink,BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x14077d610
void FUN_14077d610(BSTArray<TeleportLink, BSTArrayHeapAllocator>* arArray, unsigned int auiStart, unsigned int auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    unsigned int v4 = auiStart;
    unsigned int v3 = auiEnd;

    do
    {
        char temp[0x18];
        FUN_141b11260(
            (TeleportLink*)arArray->data + v4++,
            (TeleportLink*)arArray->data + v3--,
            temp,
            0x18u);
    } while (v4 < v3);
}
}   // namespace f4m_14077d610

// @f4 0x14077d670
namespace f4m_14077d670 {
extern void FUN_14077d6d0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b137e0(void* self, void* node);

void FUN_14077d670(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_14077d6d0(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            FUN_141b137e0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace f4m_14077d670

// @f4 0x14077d6d0
namespace f4m_14077d6d0 {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void FUN_141b137e0(TreePool* pool, TreeNode* node);

void FUN_14077d6d0(TreePool* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				FUN_14077d6d0(pool, child, context, release);
				++child;
			} while (--count);
			FUN_14077d6d0(pool, child, context, release);
		}
		if (release)
		{
			FUN_141b137e0(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace f4m_14077d6d0

// @f4 0x14077d910
namespace f4m_14077d910 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x44];
    Object4* m48;
    Object5* m50;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    void* m0;
    uint8_t pad8[0x30];
    void* m38;
    void* m40;
    void* m48;
    void* m50;
};

extern "C" unsigned char FUN_14077f690(void*, void*, void*, void*);
extern "C" Object7* FUN_14077fb20(void*);
extern "C" void* FUN_14077fbe0(void*, void*, void*);

int FUN_14077d910(Object* aiKey, void* afCost, float arHelper, Object6* arpRetNode, Object2* apArg5)
{
    int result = 0;
    if (FUN_14077f690(&aiKey->m50, &afCost, apArg5, arpRetNode) != 0)
    {
        Object3* node = apArg5->m0;
        if (arHelper >= node->m0)
        {
            result = 2;
        }
        else
        {
            if (node->m48 != 0)
            {
                node->m48->m0 = node->m50;
            }
            if (node->m50 != 0)
            {
                node->m50->m48 = node->m48;
            }
            node->m48 = 0;
            node->m50 = 0;
            apArg5->m0->m0 = arHelper;
            result = result + 1;
        }
    }
    else
    {
        Object7* newNode = FUN_14077fb20(arpRetNode->m0);
        result = 0;
        if (newNode != 0)
        {
            newNode->m0 = 0;
            newNode->m38 = 0;
            newNode->m40 = 0;
            newNode->m48 = 0;
            newNode->m50 = 0;
        }
        else
        {
            newNode = 0;
        }
        apArg5->m0 = (Object3*)newNode;
        newNode->m38 = afCost;
        apArg5->m0->m0 = arHelper;
        FUN_14077fbe0(&aiKey->m50, &afCost, apArg5);
    }
    return result;
}
}   // namespace f4m_14077d910

// @f4 0x14077da00
namespace f4m_14077da00 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14077da00Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown14077da00Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A worldspace or an interior cell the search passes through.  src: PC_PDB_2019 ParentSpaceNode
struct ParentSpaceNode {
    bool bWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pInteriorCell;
};

// The door that leads from one parent space to the next.  src: PC_PDB_2019 TeleportLink
struct TeleportLink {
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<ParentSpaceNode,TeleportLink>
struct Unknown14077da00Node {
    float fCost;
    float fHeuristic;
    ParentSpaceNode NodeData;
    TeleportLink ParentLink;
    uint64_t iKey;
    Unknown14077da00Node* pParentAStarNode;
    Unknown14077da00Node** ppPrevNode;
    Unknown14077da00Node* pNextNode;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown14077da00Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t newCapacity = size + count;
        if (newCapacity > capacity) {
            Unknown14077da00Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            FUN_141b10f40(this, functor, capacity, newCapacity, sizeof(T));
        }
    }

    void Push(const T& item)
    {
        Unknown14077da00Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

typedef Unknown14077da00Array<ParentSpaceNode> Unknown14077da00NodeArray;
typedef Unknown14077da00Array<TeleportLink> Unknown14077da00LinkArray;

// The out-of-line add and the reversals of the two arrays.  src: f4decomp_symbols.json
uint32_t FUN_140774480(Unknown14077da00NodeArray* array, const ParentSpaceNode& item);
void FUN_14077e0b0(Unknown14077da00NodeArray& array);
void FUN_14077e110(Unknown14077da00LinkArray& array);

// The A* search over parent spaces.  src: PC_PDB_2019 AStarSearch<ParentSpaceNode,TeleportLink,1>
class Unknown14077da00Search {
public:
    void FUN_14077da00(const Unknown14077da00Node* apFinalNode, Unknown14077da00NodeArray& arReturnArray, Unknown14077da00LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the parent spaces passed through and the doors taken, in
// order from the start.
// src: PC_PDB_2019 0x14077da00
void Unknown14077da00Search::FUN_14077da00(const Unknown14077da00Node* apFinalNode, Unknown14077da00NodeArray& arReturnArray, Unknown14077da00LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const Unknown14077da00Node* node = apFinalNode;
        while (node->pParentAStarNode) {
            arReturnArray.Push(node->NodeData);
            arReturnLinkArray.Push(node->ParentLink);
            node = node->pParentAStarNode;
        }
        FUN_140774480(&arReturnArray, node->NodeData);
        FUN_14077e0b0(arReturnArray);
        FUN_14077e110(arReturnLinkArray);
    }
}
}   // namespace f4m_14077da00

// @f4 0x14077dbe0
namespace f4m_14077dbe0 {
// src: reasoned names from the tree layout and insertion behavior.
struct BTreeEntry
{
    uintptr_t key;
    uintptr_t value;
};

struct BTreeNode
{
    BTreeEntry entries[84];
    BTreeNode* children[85];
    unsigned int count;

    void FUN_14077fda0(unsigned int index, unsigned int count);
    void FUN_14077f800(unsigned int destination, BTreeNode* source, unsigned int start,
                       unsigned int count);
};

struct BTreeSplit
{
    BTreeEntry entry;
    BTreeNode* right;

    void FUN_14077ef00(BTreeNode* node, unsigned int index);
};

struct BTreePosition
{
    BTreeNode* node;
    unsigned int index;
};

struct BTree
{
    BTreeNode* FUN_14077f8a0();

    bool InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                        const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                        bool insertOnly);
};

// src: reasoned name from the recursive insert and node split.
bool BTree::InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                           const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                           bool insertOnly)
{
    unsigned int copied = 0;
    const unsigned int count = node->count;
    unsigned int first = 0;
    unsigned int index = count;
    while (first < index)
    {
        const unsigned int middle = (index + first) / 2;
        if (key <= node->entries[middle].key)
            index = middle;
        else
            first = middle + 1;
    }

    if (index < count && node->entries[index].key == key)
    {
        position.index = 0;
        if (!insertOnly)
        {
            node->entries[index].value = value;
            return true;
        }
        return false;
    }

    BTreeSplit promoted;
    promoted.right = 0;
    BTreeNode* child = node->children[index];
    if (child)
    {
        const bool inserted = InsertIntoNode(child, splitPending, promoted, key, value, position,
                                             insertOnly);
        if (splitPending == 0)
            return inserted;
    }
    else
    {
        promoted.entry.key = key;
        promoted.entry.value = value;
        splitPending = 1;
    }

    if (count < 84)
    {
        node->FUN_14077fda0(index, count);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        node->count = count + 1;
        splitPending = 0;
        return true;
    }

    BTreeNode* right = FUN_14077f8a0();
    if (index < 42)
    {
        split.FUN_14077ef00(node, 41);
        node->FUN_14077fda0(index, 41);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        memcpy_s(right->entries, 42 * sizeof(BTreeEntry), &node->entries[42],
                 42 * sizeof(BTreeEntry));
        memcpy_s(&right->children[1], 42 * sizeof(BTreeNode*), &node->children[43],
                 42 * sizeof(BTreeNode*));
    }
    else
    {
        index -= 42;
        if (index != 0)
        {
            split.FUN_14077ef00(node, 42);
            const unsigned int destination = index - 1;
            right->FUN_14077f800(0, node, 43, destination);
            new (&right->entries[destination]) BTreeEntry(promoted.entry);
            right->children[destination + 1] = promoted.right;
            copied = index;
        }
        else
        {
            split = promoted;
        }

        if (copied < 42)
            right->FUN_14077f800(copied, node, copied + 42, 42 - copied);
    }

    node->count = 42;
    right->count = 42;
    right->children[0] = split.right;
    split.right = right;
    return true;
}
}   // namespace f4m_14077dbe0

// @f4 0x14077df10
namespace f4m_14077df10 {
// A 0x800-byte pool block: the link to the previous block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock {
    void* first;              // 0x000
    void* second;             // 0x008
    uint8_t pad010[0x530];    // 0x010
    PoolBlock* previous;      // 0x540
    void* third;              // 0x548
    uint8_t pad550[0x298];    // 0x550
    uint32_t state;           // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool {
    uint32_t field00;   // 0x00
    uint32_t field04;   // 0x04
    PoolBlock* block;   // 0x08
    PoolBlock* free;    // 0x10
};

// The three words a stored entry contributes.  src: reasoned name
struct Entry {
    void* first;   // 0x00
    void* second;  // 0x08
    void* third;   // 0x10
};

// The value handed to the block walker together with the number of entries it
// actually inserted.  src: reasoned name
struct AddParams {
    void* value;      // 0x00
    uint32_t count;   // 0x08
};

// Builds the next pool block on demand.  src: reasoned name
extern "C" void* FUN_141b13790(Pool* self, uint32_t size);

// Walks the current block, inserting the entry when it fits.  src: reasoned name
extern "C" bool FUN_14077dbe0(Pool* self, PoolBlock* block, int32_t* inserted,
                              Entry* entry, void* a3, void* a4, AddParams* params,
                              bool a6);

// Adds an entry to the pool's current block, starting a new block when the walk
// fills the old one.  src: reasoned name
bool Pool_AddEntry(Pool* self, PoolBlock** apBlock, void* a3, void* a4,
                   void* a5, bool a6)
{
    PoolBlock* current = *apBlock;

    Entry entry;
    entry.third = NULL;
    int32_t inserted = 0;

    AddParams params;
    params.value = a5;
    params.count = 1;

    bool ok = FUN_14077dbe0(self, current, &inserted, &entry, a3, a4, &params, a6);

    if (inserted != 0) {
        PoolBlock* block;
        if (self->free != NULL) {
            block = self->free;
            self->free = block->previous;
        } else {
            block = (PoolBlock*)FUN_141b13790(self, 0x800);
            self->field04 += 0x54;
        }

        block->state = 1;
        block->previous = current;
        block->first = entry.first;
        block->second = entry.second;
        block->third = entry.third;
        *apBlock = block;
    }

    self->field00 += params.count;
    return ok;
}
}   // namespace f4m_14077df10
