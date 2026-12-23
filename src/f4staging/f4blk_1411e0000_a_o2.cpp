// src/f4staging/f4blk_1411e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1411ea020
namespace f4m_1411ea020 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1411e8460(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1411e8520(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1411ea020(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1411e8460(list, context, 0, last);
            if (pivot != 0)
                FUN_1411e8520(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1411e8520(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1411ea020

// @f4 0x1411ea0a0
namespace f4m_1411ea0a0 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void FUN_1411ea0a0();
};

uint32_t FUN_1411e8460(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void FUN_1411e8520(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = FUN_1411e8460(array, compare, 0, high);
            if (0 < pivot)
                FUN_1411e8520(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                FUN_1411e8520(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::FUN_1411ea0a0()
{
    SortAll(this, &Less());
}
}   // namespace f4m_1411ea0a0

// @f4 0x1411ea120
namespace f4m_1411ea120 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSNavmeshInfo;

struct NavmeshInfoArray
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> >,BSScr in the 2019 PC symbols; placeholder name kept (template: SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,ArrayQuickSortFunctor<BSTSmartPointer<B)
uint32_t FUN_1411ea120(const NavmeshInfoArray& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_1411ea120

// @f4 0x1411ea1c0
namespace f4m_1411ea1c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSNavmeshInfo;

struct NavmeshInfoArray_1411ea1c0
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor_1411ea1c0
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

// SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator> in the 2019 PC symbols; placeholder name kept (template: SortedFind<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>)
uint32_t FUN_1411ea1c0(const NavmeshInfoArray_1411ea1c0& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor_1411ea1c0& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_1411ea1c0

// @f4 0x1411ea280
namespace f4m_1411ea280 {
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* FUN_1411ea280(char* object)
{
    *reinterpret_cast<float*>(object) = -1.0f;
    memset(object + 8, 0, 0xA0);
    return object;
}
}   // namespace f4m_1411ea280

// @f4 0x1411ea2b0
namespace f4m_1411ea2b0 {
class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge>
class AStarNode {
    float cost;
    float heuristic;
    Node data;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** prev;
    AStarNode* next;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};

struct BSTObjectArenaHeapAlloc {
    void* Allocate(unsigned int size) const;
};

template <class T, class Allocator, unsigned int PageCapacity>
class __declspec(align(16)) BSTObjectArena : public Allocator {
    struct Page {
        T items[PageCapacity];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* nextItem;
    Page* currentPage;
    unsigned int count;

public:
    BSTObjectArena() : head(nullptr), tailLink(&head), tail(nullptr), freePages(nullptr), nextItem(nullptr), currentPage(nullptr), count(0) {}
};

template <class Entry, class Allocator, unsigned int PageBytes>
class BSTBTreeStorage : private Allocator {
    struct Node;
    enum { Capacity = (PageBytes - sizeof(Node*) - sizeof(uint64_t)) / (sizeof(Entry) + sizeof(Node*)) };

    struct Node {
        Entry entries[Capacity];
        Node* children[Capacity + 1];
        unsigned int count;
    };

    unsigned int count;
    unsigned int nodeCapacity;
    Node* root;
    Node* freeNodes;

public:
    BSTBTreeStorage() : count(0), nodeCapacity(Capacity), root(nullptr), freeNodes(nullptr)
    {
        Node* node = static_cast<Node*>(this->Allocate(PageBytes));
        node->count = 0;
        node->children[0] = nullptr;
        root = node;
    }
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <unsigned int LocalBytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[LocalBytes];
    };

public:
    BSTSmallArrayHeapAllocator() : capacityAndLocalFlag(0x80000000u) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
};

template <class Node, class Edge, unsigned int MaxLinks>
class AStarSearch : public BSIntrusiveRefCounted {
    typedef AStarNode<Node, Edge> SearchNode;

    struct MapEntry {
        uint64_t key;
        SearchNode* node;
    };

    BSTObjectArena<SearchNode, BSTObjectArenaHeapAlloc, 512> nodes;
    BSTBTreeStorage<MapEntry, BSTObjectArenaHeapAlloc, 2048> keyedNodes;
    float bestCost;
    struct OpenQueue {
        SearchNode* buckets[20];
        SearchNode* head;
        SearchNode* tail;

        OpenQueue()
        {
            memset(buckets, 0, sizeof(buckets));
            head = nullptr;
            tail = nullptr;
        }
    } open;
    SearchNode* fallbackNode;
    int64_t searchStartedAt;
    int64_t searchTimeBudget;
    BSTArray<SearchNode*, BSTSmallArrayHeapAllocator<MaxLinks * sizeof(SearchNode*)> > neighbors;
    bool runningOnTaskletThread;

public:
    AStarSearch();
    virtual ~AStarSearch();
    virtual bool IsGoalNode(const SearchNode* node) = 0;
    virtual void GetNodeLinks(const SearchNode* node) = 0;
};

// src: PC_PDB_2019 0x1411ea2b0
template <>
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AStarSearch()
    : bestCost(-1.0f), fallbackNode(nullptr), searchStartedAt(0), searchTimeBudget(0), runningOnTaskletThread(false)
{
}
}   // namespace f4m_1411ea2b0

// @f4 0x1411ea390
namespace f4m_1411ea390 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea390(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea390

// @f4 0x1411ea3c0
namespace f4m_1411ea3c0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1411ea3c0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1411ea3c0

// @f4 0x1411ea3f0
namespace f4m_1411ea3f0 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea3f0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea3f0

// @f4 0x1411ea420
namespace f4m_1411ea420 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea420(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea420

// @f4 0x1411ea450
namespace f4m_1411ea450 {
void FUN_141b10d00(void*);

void* FUN_1411ea450(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1411ea450

// @f4 0x1411ea480
namespace f4m_1411ea480 {
struct Object;
struct Localm18;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c4a948[];
void FUN_141b10fd0();
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, unsigned int, unsigned int);

Object* FUN_1411ea480(Object* apThis, unsigned int auiArg1)
{
	Localm18 kLocalm18;
	FUN_141b10fd0();
	FUN_141b10d00(&apThis->k10);
	kLocalm18.pVtable = DAT_142c4a948;
	kLocalm18.p8 = apThis;
	FUN_141b10d50(&apThis->k10, &kLocalm18, (unsigned int)auiArg1, 0x18);
	return apThis;
}
}   // namespace f4m_1411ea480

// @f4 0x1411ea4e0
namespace f4m_1411ea4e0 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea4e0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea4e0

// @f4 0x1411ea510
namespace f4m_1411ea510 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea510(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea510

// @f4 0x1411ea540
namespace f4m_1411ea540 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411ea540: construct the array allocator and base, then return it.
void* FUN_1411ea540(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea540

// @f4 0x1411ea560
namespace f4m_1411ea560 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea560(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea560

// @f4 0x1411ea590
namespace f4m_1411ea590 {
void FUN_141b10d00(void* apThis);

void** FUN_1411ea590(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1411ea590

// @f4 0x1411ea5c0
namespace f4m_1411ea5c0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411ea5c0: construct the array allocator and base, then return it.
void* FUN_1411ea5c0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea5c0

// @f4 0x1411ea5e0
namespace f4m_1411ea5e0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern uint32_t FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 40-byte elements: heap allocator followed by the shared base.
struct BSTArray40 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (array constructor that reserves an initial capacity of 40-byte elements)
BSTArray40* BSTArray40_ConstructWithCapacity(BSTArray40* array, uint32_t capacity)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 0x28);
    return array;
}
}   // namespace f4m_1411ea5e0

// @f4 0x1411ea640
namespace f4m_1411ea640 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411ea640: construct the array allocator and base, then return it.
void* FUN_1411ea640(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411ea640

// @f4 0x1411ea690
namespace f4m_1411ea690 {
inline void* operator new(size_t, void* p) throw() { return p; }
struct Block_1411ea690 {
    char pad0[0x540];
    uint64_t f540;
    char pad1[0x7e8 - 0x548];
    uint32_t f7e8;
};
struct Arr_1411ea690 {
    uint32_t size;
    uint32_t cap;
    Block_1411ea690* data;
    uint64_t f18;
    Arr_1411ea690() throw() : cap(0x54), size(0), data(0), f18(0) {}
    Block_1411ea690* FUN_141b13790(uint32_t n) throw();
};
struct Obj_1411ea690 {
    uint64_t f0;
    Arr_1411ea690 arr;
};
Obj_1411ea690* FUN_1411ea690(Obj_1411ea690* self)
{
Arr_1411ea690* a = &self->arr; a->cap = 0x54; a->size = 0; a->data = 0; a->f18 = 0; Block_1411ea690* b = a->FUN_141b13790(0x800); b->f7e8 = 0; b->f540 = 0; a->data = b; return self;
}
}   // namespace f4m_1411ea690

// @f4 0x1411ea6f0
namespace f4m_1411ea6f0 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* FUN_141b13790(Object* object, uint32_t size);

Object* FUN_1411ea6f0(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = FUN_141b13790(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace f4m_1411ea6f0

// @f4 0x1411ea740
namespace f4m_1411ea740 {
struct ArenaEntry {
    uint64_t unk00;
    uint64_t unk08;
};

struct ArenaPage {
    ArenaEntry entries[84];
    ArenaPage* next;
    uint64_t freeSlots[84];
    uint32_t count;
};

struct ArenaAllocator {
    uint32_t unk00;
    uint32_t pageCapacity;
    ArenaPage* head;
    ArenaPage* free;
    void* FUN_141b13790(uint32_t size);
};

struct ObjectArena {
    uint64_t unk00;
    ArenaAllocator allocator;
    ObjectArena* FUN_1411ea740();
};

// Sets up the arena and allocates its first, empty page.
ObjectArena* ObjectArena::FUN_1411ea740()
{
    ArenaAllocator& arena = allocator;
    arena.unk00 = 0;
    arena.pageCapacity = 84;
    arena.head = 0;
    arena.free = 0;
    ArenaPage* page = static_cast<ArenaPage*>(arena.FUN_141b13790(0x800));
    page->count = 0;
    page->next = 0;
    arena.head = page;
    return this;
}
}   // namespace f4m_1411ea740

// @f4 0x1411ea7c0
namespace f4m_1411ea7c0 {
void FUN_141b10d00(void*);

void* FUN_1411ea7c0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_1411ea7c0

// @f4 0x1411ea850
namespace f4m_1411ea850 {
extern "C" void* FUN_141b10fd0(void* aField);
extern "C" void* FUN_141b10d00(void* aField);

struct Self
{
    char pad000[0x08];
    char m_a08[0x10];
    char m_a18[0x08];
};

Self* FUN_1411ea850(Self* self)
{
    char* sub = (char*)self + 8;
    FUN_141b10fd0(sub);
    FUN_141b10d00(sub + 0x10);
    return self;
}
}   // namespace f4m_1411ea850

// @f4 0x1411ea880
namespace f4m_1411ea880 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1411ea880 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1411ea880() throw() {}
};

struct Block_FUN_142488da0
{
    Block_FUN_142488da0() throw();
    char data[0x30];
};

struct Object_1411ea880
{
    Object_1411ea880() throw();

    char unknown00[8];
    void* unknown08;                    // 0x08
    Block_FUN_142488da0 first;          // 0x10
    Block_FUN_142488da0 second;         // 0x40
    BSTArray_1411ea880<void*> items;    // 0x70
};

Object_1411ea880::Object_1411ea880() throw()
    : unknown08(0)
{
}
}   // namespace f4m_1411ea880

// @f4 0x1411ea8d0
namespace f4m_1411ea8d0 {
extern void* DAT_142d79fc0[]; // ??_7CheckNavmeshPathFilter@?A0xdc4416ee@@6B@

// The filter's settings block.
struct Settings_1411ea8d0
{
    void Clear()
    {
        unk10 = 0x10000;
        unk00 = NULL;
        unk08 = NULL;
        unk14 = 0;
    }

    void*    unk00; // 0x08
    void*    unk08; // 0x10
    uint32_t unk10; // 0x18
    uint8_t  unk14; // 0x1c
};

void FUN_1411ecdc0(Settings_1411ea8d0* settings);

// src: RTTI (CheckNavmeshPathFilter, in an anonymous namespace)
struct CheckNavmeshPathFilter_1411ea8d0
{
    CheckNavmeshPathFilter_1411ea8d0* FUN_1411ea8d0(); // constructor

    void**             vtable;   // 0x00
    Settings_1411ea8d0 settings; // 0x08
};

CheckNavmeshPathFilter_1411ea8d0* CheckNavmeshPathFilter_1411ea8d0::FUN_1411ea8d0()
{
    vtable = DAT_142d79fc0;
    settings.Clear();
    FUN_1411ecdc0(&settings);
    return this;
}
}   // namespace f4m_1411ea8d0

// @f4 0x1411ea940
namespace f4m_1411ea940 {
void FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
void FUN_141b10d00(BSTArrayBase* base);

class BSPathingLocation {
public:
    BSPathingLocation();
    uint64_t unk00[6];
};

class PathNodeArray {
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    PathNodeArray() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

class CombatRayCastPath {
public:
    CombatRayCastPath();

    void* spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    int32_t eResult;
    PathNodeArray PathNodes;
};

// src: PC_PDB_2019 0x1411ea940
CombatRayCastPath::CombatRayCastPath()
    : spRequest(0)
    , StartLocation()
    , EndLocation()
    , eResult(1)
    , PathNodes() {
}
}   // namespace f4m_1411ea940

// @f4 0x1411ea9b0
namespace f4m_1411ea9b0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1411ea9b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshEdgeLocationArrayScrap::FUN_1411ea9b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1411ea9b0

// @f4 0x1411ea9f0
namespace f4m_1411ea9f0 {
struct Entry
{
    uint8_t unknown000[0x48];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1424cae30(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_1411ea9f0(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_1424cae30(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_1411ea9f0

// @f4 0x1411eaa50
namespace f4m_1411eaa50 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_1411eaa50(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_1411eaa50

// @f4 0x1411eaa80
namespace f4m_1411eaa80 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411eaa80();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeLocationArray::FUN_1411eaa80()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411eaa80

// @f4 0x1411eaac0
namespace f4m_1411eaac0 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_141b114b0(BSTRefArray* array);
extern void* FUN_141b10fc0(void* sizeField);

void* FUN_1411eaac0(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        FUN_141b114b0(self);
        self->base.size = 0;
    }
    return FUN_141b10fc0(&self->base.size);
}
}   // namespace f4m_1411eaac0

// @f4 0x1411eab30
namespace f4m_1411eab30 {
struct Entry
{
    uint8_t unknown000[0x48];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1424cae30(Entry* entry);
void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_1411eab30(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                FUN_1424cae30(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_1411eab30

// @f4 0x1411eabd0
namespace f4m_1411eabd0 {
struct BSTArrayHeapAllocator_FUN_141b11250 : BSTArrayHeapAllocator
{
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class BSPathingNode_FUN_1424cae30
{
public:
    ~BSPathingNode_FUN_1424cae30() throw();
    char pad[0x48];
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    void Clear()
    {
        if (data)
        {
            T* p = static_cast<T*>(data);
            uint32_t count = size;
            if (count != 0)
            {
                uint64_t i = count;
                do
                {
                    p->~T();
                    ++p;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTArray() throw()
    {
    }
};

struct BSRayCastPath
{
    ~BSRayCastPath() throw();

    int eType;
    int eResult;
    BSTArray<BSPathingNode_FUN_1424cae30, BSTArrayHeapAllocator> Nodes;
};

// src: PC_PDB_2019 0x1411eabd0
BSRayCastPath::~BSRayCastPath() throw()
{
    Nodes.Clear();
}
}   // namespace f4m_1411eabd0

// @f4 0x1411eac40
namespace f4m_1411eac40 {
class VirtualRefCounted_1411eac40 {
public:
    virtual void Destroy(uint32_t flags) throw();
    long count;
};

struct StoredVirtualReference_1411eac40 {
    VirtualRefCounted_1411eac40* value;
    ~StoredVirtualReference_1411eac40() throw()
    {
        VirtualRefCounted_1411eac40* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0)
            v->Destroy(1);
    }
};

void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();
struct StoredArray_1411eac40 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1411eac40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

void FUN_1424891c0(void*) throw();
struct ProcedureStorage_1411eac40 {
    unsigned char state[0x30];
    ~ProcedureStorage_1411eac40() throw() { FUN_1424891c0(this); }
};

struct State_1411eac40 {
    unsigned char pad0[8];
    StoredVirtualReference_1411eac40 ref;      // 0x08
    ProcedureStorage_1411eac40 first;          // 0x10
    ProcedureStorage_1411eac40 second;         // 0x40
    StoredArray_1411eac40 array;               // 0x70

    void FUN_1411eac40();
};

void State_1411eac40::FUN_1411eac40()
{
    array.~StoredArray_1411eac40();
    second.~ProcedureStorage_1411eac40();
    first.~ProcedureStorage_1411eac40();
    ref.~StoredVirtualReference_1411eac40();
}
}   // namespace f4m_1411eac40

// @f4 0x1411ead00
namespace f4m_1411ead00 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_1411ead00(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_1411ead00

// @f4 0x1411ead40
namespace f4m_1411ead40 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1411ead40 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1411ead40 {
    RefCounted1411ead40* object;

    SmartPointer1411ead40* FUN_1411ead40(const SmartPointer1411ead40& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1411ead40* SmartPointer1411ead40::FUN_1411ead40(const SmartPointer1411ead40& other)
{
    RefCounted1411ead40* newObject = other.object;
    RefCounted1411ead40* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1411ead40

// @f4 0x1411eadb0
namespace f4m_1411eadb0 {
extern "C" void FUN_1424891f0(void* self, void* other);

struct RefCounted_1411eadb0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_1411eadb0 {
    uint8_t unk00[0x30];
    RefCounted_1411eadb0* ptr30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Cls_1411eadb0* FUN_1411eadb0(Cls_1411eadb0* self, Cls_1411eadb0* other)
{
    FUN_1424891f0(self, other);
    RefCounted_1411eadb0* rax = other->ptr30;
    RefCounted_1411eadb0* rcx = self->ptr30;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr30 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                void** vtbl = rcx->vtable;
                reinterpret_cast<void(*)(RefCounted_1411eadb0*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    self->unk40 = other->unk40;
    return self;
}
}   // namespace f4m_1411eadb0

// @f4 0x1411eafd0
namespace f4m_1411eafd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425540c0(void*, int);

void* FUN_1411eafd0(void* apArg1, int apArg2)
{
    FUN_1425540c0(apArg1, apArg2);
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
}   // namespace f4m_1411eafd0
