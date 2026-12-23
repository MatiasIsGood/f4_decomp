// src/f4staging/f4blk_1424d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "NiPoint3.h"
#include <string.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1424d50f0
namespace f4m_1424d50f0 {
void FUN_1424d5c00(void* allocator);

// Steps the allocator's cursor (+0x28) by one 0x98-byte item; past the end of the 0x13000-byte block (+0x0) moves on
// with FUN_1424d5c00. Lowers the count at +0x30 either way.
void FUN_1424d50f0(char** allocator)
{
    char* blockEnd = allocator[0] + 0x13000;
    char*& cursor = allocator[5];
    cursor += 0x98;
    if (cursor >= blockEnd) {
        FUN_1424d5c00(allocator);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 6);
}
}   // namespace f4m_1424d50f0

// @f4 0x1424d5130
namespace f4m_1424d5130 {
// FUN_1424d5130: empties a block pool: FUN_1424d1ce0 clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (FUN_141b137e0); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    void FUN_1424d5130(bool release);
    void FUN_1424d1ce0(PoolRoot* root, uint32_t* scratch, bool release);
    void FUN_141b137e0(PoolBlock* block);   // gives a block back

    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

void BlockPool::FUN_1424d5130(bool release)
{
    uint32_t scratch;
    FUN_1424d1ce0(&root, &scratch, release);
    if (release)
    {
        PoolBlock* block = blocks;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            FUN_141b137e0(freed);
        }
    }
    count = 0;
}
}   // namespace f4m_1424d5130

// @f4 0x1424d5190
namespace f4m_1424d5190 {
// src: PC_PDB_2019 0x1424d5190

class BSPathSmootherPOV;

enum ANGLE_DIRECTION
{
    kAngleDirection_Forward,
    kAngleDirection_Backward
};

struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV* rPOV;  // +0x00
    ANGLE_DIRECTION eDir;           // +0x08

    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV), eDir(arOther.eDir)
    {
    }
};

struct AngleSinCos
{
    float fCos;  // +0x00
    float fSin;  // +0x04
};

struct BSFastNavmeshEdgeHandle
{
    unsigned __int64 uiHandle;  // +0x00
    unsigned __int64 uiCell;    // +0x08
    unsigned __int64 uiEdge;    // +0x10
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;  // +0x18
};

struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;                    // +0x00
    AngleSinCos EntryAngle;                   // +0x08
    BSFastNavmeshEdgeLocation ExitLocation;   // +0x10
    BSFastNavmeshEdgeLocation EntryLocation;  // +0x38
};

struct BSTObjectArenaHeapAlloc
{
};

template <class TNode, class TLink>
class AStarNode;

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap;

// One page buffer of AStarNode objects; Reserve hands out the next slot.
template <class T, class TAlloc, int uiBlockSize>
class BSTObjectArena
{
    template <class TNode, class TLink, int uiHeapBlockSize>
    friend class AStarNodeHeap;

private:
    void* Reserve();
};

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap
{
public:
    AStarNode<TNode, TLink>* Reserve()
    {
        return static_cast<AStarNode<TNode, TLink>*>(Arena.Reserve());
    }

private:
    BSTObjectArena<AStarNode<TNode, TLink>, BSTObjectArenaHeapAlloc, uiBlockSize> Arena;  // +0x00
};

template <class TNode, class TLink>
class AStarNode
{
public:
    AStarNode(const TNode& arNodeData)
        : fCost(0.0f),
          fHeuristic(0.0f),
          NodeData(arNodeData),
          iKey(0),
          pParentAStarNode(0),
          ppPrevNode(0),
          pNextNode(0)
    {
    }

    float fCost;                   // +0x00
    float fHeuristic;              // +0x04
    TNode NodeData;                // +0x08
    TLink ParentLink;              // +0x18
    unsigned __int64 iKey;         // +0x78
    AStarNode* pParentAStarNode;   // +0x80
    AStarNode** ppPrevNode;        // +0x88
    AStarNode* pNextNode;          // +0x90
};

template <class TNode, class TLink>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<TNode, TLink, 512>& rHeap;  // +0x00
    const TNode& rNodeData;                   // +0x08

    AStarNode<TNode, TLink>* Create() const;
};

template <class TNode, class TLink>
AStarNode<TNode, TLink>* CopyConstructNodeHelper<TNode, TLink>::Create() const
{
    // Q14: the pointer local keeps the node data live across Reserve, as the original does.
    const TNode* pData = &rNodeData;
    AStarNode<TNode, TLink>* pNode = rHeap.Reserve();
    return pNode ? new (pNode) AStarNode<TNode, TLink>(*pData) : 0;
}

template struct CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>;
}   // namespace f4m_1424d5190

// @f4 0x1424d51f0
namespace f4m_1424d51f0 {
void FUN_141b137e0(void);

void FUN_1424d51f0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b137e0();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace f4m_1424d51f0

// @f4 0x1424d52a0
namespace f4m_1424d52a0 {
struct AngleSinCos
{
    float fCos;
    float fSin;
    void DivideBy2();
};

extern float DAT_143036304;

static inline float InverseSquareRoot(float value)
{
    const float half = value * 0.5f;
    union { float f; int i; } u;
    u.f = value;

    u.i = 0x5f3759df - (u.i >> 1);
    const float estimate = u.f;
    return estimate * (1.5f - half * estimate * estimate);
}

// src: PC_PDB_2019 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    const float cosine = fCos + 1.0f;
    const float sine = fSin;
    const float inverseLength = InverseSquareRoot(sine * sine + cosine * cosine);
    if (inverseLength >= DAT_143036304 * DAT_143036304)
    {
        fCos = cosine * inverseLength;
        fSin = sine * inverseLength;
    }
    else
    {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}
}   // namespace f4m_1424d52a0

// @f4 0x1424d5340
namespace f4m_1424d5340 {
// src: reasoned - atan2f(self[1], self[0])
float FUN_1424d5340(float* self)
{
    return atan2f(self[1], self[0]);
}
}   // namespace f4m_1424d5340

// @f4 0x1424d53f0
namespace f4m_1424d53f0 {
struct BTreeEntry_1424d53f0
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode_1424d53f0
{
    BTreeEntry_1424d53f0 entries[84];   // 000
    BTreeNode_1424d53f0* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap_1424d53f0
{
    uint64_t unk00;   // 00
    BTreeNode_1424d53f0* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool FUN_1424d53f0(const BTreeMap_1424d53f0* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode_1424d53f0* node = map->root;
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
}   // namespace f4m_1424d53f0

// @f4 0x1424d5570
namespace f4m_1424d5570 {
float FUN_1424d5350(void* object, float value);

// Returns FUN_1424d5350's result for the value, scaled by the value again.
float FUN_1424d5570(void* object, float value)
{
    return FUN_1424d5350(object, value) * value;
}
}   // namespace f4m_1424d5570

// @f4 0x1424d56b0
namespace f4m_1424d56b0 {
struct Pair_1424d56b0 {
    void* member;
    void* extra;
};

void FUN_1424d2560(void* object, void* first, void* second, Pair_1424d56b0* pair, void* fourth);

// Calls FUN_1424d2560 with a local pair of the object's member at +0x10 and the third argument.
void FUN_1424d56b0(char* object, void* first, void* second, void* third, void* fourth)
{
    Pair_1424d56b0 pair;
    pair.member = object + 0x10;
    pair.extra = third;
    FUN_1424d2560(object, first, second, &pair, fourth);
}
}   // namespace f4m_1424d56b0

// @f4 0x1424d56e0
namespace f4m_1424d56e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1424d56e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1424d56e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1424d56e0::FUN_1424d56e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1424d56e0

// @f4 0x1424d5720
namespace f4m_1424d5720 {
// FUN_1424d5720: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5720 {
    void FUN_1424d5720(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5720::FUN_1424d5720(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 20);
}
}   // namespace f4m_1424d5720

// @f4 0x1424d5760
namespace f4m_1424d5760 {
// FUN_1424d5760: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 96-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5760 {
    void FUN_1424d5760(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5760::FUN_1424d5760(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 96);
}
}   // namespace f4m_1424d5760

// @f4 0x1424d57a0
namespace f4m_1424d57a0 {
// FUN_1424d57a0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d57a0 {
    void FUN_1424d57a0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d57a0::FUN_1424d57a0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_1424d57a0

// @f4 0x1424d57e0
namespace f4m_1424d57e0 {
// FUN_1424d57e0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 40-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d57e0 {
    void FUN_1424d57e0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d57e0::FUN_1424d57e0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 40);
}
}   // namespace f4m_1424d57e0

// @f4 0x1424d5820
namespace f4m_1424d5820 {
// FUN_1424d5820: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 20-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_1424d5820 {
    void FUN_1424d5820(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_1424d5820::FUN_1424d5820(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 20);
}
}   // namespace f4m_1424d5820

// @f4 0x1424d5860
namespace f4m_1424d5860 {
struct Array_1424d5860 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves `count` 0x14-byte items of the array at +0x8 from index `source` to index `target`.
void FUN_1424d5860(char* object, uint32_t target, uint32_t source, uint32_t count)
{
    Array_1424d5860* array = reinterpret_cast<Array_1424d5860*>(object + 8);
    array->MoveItems(array->data, target, source, count, 0x14);
}
}   // namespace f4m_1424d5860

// @f4 0x1424d5890
namespace f4m_1424d5890 {
// FUN_1424d5890: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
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

void FUN_1424d5890(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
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
}   // namespace f4m_1424d5890

// @f4 0x1424d5930
namespace f4m_1424d5930 {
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

Object* FUN_1424d5930(Container* container)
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
}   // namespace f4m_1424d5930

// @f4 0x1424d5990
namespace f4m_1424d5990 {
// src: PC_PDB_2019 0x1424d5990
struct BSPathSmootherPOVNode {
    char pad[16];
};

struct BSPathSmootherPOVLink {
    char pad[96];
};

template <class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    // src: PC_PDB_2019 0x1424d5990
    AStarNode<TNode, TEdge>* PopFront();
};

template <class TNode, class TEdge>
AStarNode<TNode, TEdge>* AStarQueue<TNode, TEdge>::PopFront()
{
    AStarNode<TNode, TEdge>* ret = 0;
    for (unsigned int i = 0; i < 20; ++i) {
        AStarNode<TNode, TEdge>** p = Buckets + i;
        if (*p) {
            ret = *p;
            if (ret->pNextNode) {
                ret->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            ret->ppPrevNode = 0;
            ret->pNextNode = 0;
            break;
        }
    }
    return ret;
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
}   // namespace f4m_1424d5990

// @f4 0x1424d5a00
namespace f4m_1424d5a00 {
struct Record_1424d5a00
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_1424d5a00(const Record_1424d5a00* record)
{
    return record->unk10;
}
}   // namespace f4m_1424d5a00

// @f4 0x1424d5a10
namespace f4m_1424d5a10 {
struct Record_1424d5a10
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_1424d5a10(const Record_1424d5a10* record)
{
    return record->unk10;
}
}   // namespace f4m_1424d5a10

// @f4 0x1424d5a20
namespace f4m_1424d5a20 {
bool FUN_1424d5a20(const unsigned int* value)
{
    return *value == 0x5u;
}
}   // namespace f4m_1424d5a20

// @f4 0x1424d5a30
namespace f4m_1424d5a30 {
struct UnkObject {
    float unk00;
};

float FUN_1424d5a30(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1424d5a30

// @f4 0x1424d5a40
namespace f4m_1424d5a40 {
// FUN_1424d5a40: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object_1424d5a40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool FUN_1424d5a40();
};

bool Object_1424d5a40::FUN_1424d5a40()
{
    return value == 0;
}
}   // namespace f4m_1424d5a40

// @f4 0x1424d5a50
namespace f4m_1424d5a50 {
// Returns the sum of the two floats at the start of the object (the second plus the first).
float FUN_1424d5a50(const float* pair)
{
    return pair[1] + pair[0];
}
}   // namespace f4m_1424d5a50

// @f4 0x1424d5a60
namespace f4m_1424d5a60 {
bool FUN_1424d5a60(const unsigned int* value)
{
    return *value == 0x3u;
}
}   // namespace f4m_1424d5a60

// @f4 0x1424d5a70
namespace f4m_1424d5a70 {
bool FUN_1424d5a70(const unsigned int* value)
{
    return *value == 0x9u;
}
}   // namespace f4m_1424d5a70

// @f4 0x1424d5a80
namespace f4m_1424d5a80 {
bool FUN_1424d5a80(const unsigned int* value)
{
    return *value == 0x7u;
}
}   // namespace f4m_1424d5a80

// @f4 0x1424d5a90
namespace f4m_1424d5a90 {
struct S1424d5a90 { int f00; float value04; };
float FUN_1424d5a90(S1424d5a90* self) { return self->value04; }
}   // namespace f4m_1424d5a90

// @f4 0x1424d5aa0
namespace f4m_1424d5aa0 {
extern void* DAT_1459d75b8;

bool FUN_1424d5aa0()
{
    return DAT_1459d75b8 != 0;
}
}   // namespace f4m_1424d5aa0

// @f4 0x1424d5ab0
namespace f4m_1424d5ab0 {
struct Object_1424d5ab0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1424d5ab0(const Object_1424d5ab0* object)
{
    return object->value;
}
}   // namespace f4m_1424d5ab0

// @f4 0x1424d5ac0
namespace f4m_1424d5ac0 {
// Returns pointer `index` of the pointer table at offset 0x540 of the object.
void* FUN_1424d5ac0(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index];
}
}   // namespace f4m_1424d5ac0

// @f4 0x1424d5ad0
namespace f4m_1424d5ad0 {
struct Obj {
    int m_value;
};

bool FUN_1424d5ad0(Obj* self) { return self->m_value == 0; }
}   // namespace f4m_1424d5ad0

// @f4 0x1424d5ae0
namespace f4m_1424d5ae0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1424d5ae0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1424d5ae0

// @f4 0x1424d5af0
namespace f4m_1424d5af0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1424d5af0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1424d5af0

// @f4 0x1424d5b00
namespace f4m_1424d5b00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_1424d5b00(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_1424d5b00

// @f4 0x1424d5b10
namespace f4m_1424d5b10 {
// Returns the pointer that follows entry `index` in the pointer table at offset 0x540 of the object.
void* FUN_1424d5b10(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index + 1];
}
}   // namespace f4m_1424d5b10

// @f4 0x1424d5b20
namespace f4m_1424d5b20 {
bool FUN_1424d5b20(const unsigned int* value)
{
    return *value == 0x1u;
}
}   // namespace f4m_1424d5b20

// @f4 0x1424d5b30
namespace f4m_1424d5b30 {
// Answers whether the object's pointer at offset 0x118 is null.
bool FUN_1424d5b30(void* object)
{
    return *reinterpret_cast<void**>(static_cast<char*>(object) + 0x118) == 0;
}
}   // namespace f4m_1424d5b30

// @f4 0x1424d5b40
namespace f4m_1424d5b40 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

bool FUN_1424d5b40(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1424d5b40

// @f4 0x1424d5b50
namespace f4m_1424d5b50 {
bool FUN_1424d5b50(const unsigned int* value)
{
    return *value == 0x2u;
}
}   // namespace f4m_1424d5b50

// @f4 0x1424d5b60
namespace f4m_1424d5b60 {
bool FUN_1424d5b60(const unsigned int* value)
{
    return *value == 0x8u;
}
}   // namespace f4m_1424d5b60

// @f4 0x1424d5b70
namespace f4m_1424d5b70 {
bool FUN_1424d5b70(const unsigned int* value)
{
    return *value == 0x6u;
}
}   // namespace f4m_1424d5b70

// @f4 0x1424d5b80
namespace f4m_1424d5b80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1424d5b80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1424d5b80

// @f4 0x1424d5b90
namespace f4m_1424d5b90 {
bool FUN_1424d5b90(const unsigned int* value)
{
    return *value <= 0x1u;
}
}   // namespace f4m_1424d5b90

// @f4 0x1424d5ba0
namespace f4m_1424d5ba0 {
class Container_1424d5ba0
{
public:
	void FUN_1424d5ba0(uint32_t index, uint32_t count);

	char pad00[0x8];
	void* data;                 // 0x08
	char pad10[0x18 - 0x10];
	BSTArrayBase base;          // 0x18
};

void Container_1424d5ba0::FUN_1424d5ba0(uint32_t index, uint32_t count)
{
	uint32_t moved = count;
	uint32_t tail = base.size - index - count;
	if (tail < moved)
		moved = tail;
	uint32_t newEnd = base.size - moved;
	base.MoveItems(data, index, newEnd, moved, 0x14);
	base.size -= count;
}
}   // namespace f4m_1424d5ba0

// @f4 0x1424d5c00
namespace f4m_1424d5c00 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b137e0(void* block);
};

// A stand-in for AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> (152 bytes, read from the page size).  src: reasoned
struct AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem {
    uint8_t bytes[0x98];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        FUN_141b137e0(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1424d5c00

// @f4 0x1424d5cd0
namespace f4m_1424d5cd0 {
struct ArenaEntry
{
    std::aligned_storage<0x98, 8>::type entryState;
};

struct ArenaBlock
{
    ArenaEntry entries[512];
    ArenaBlock* next;
};

struct EntryArena
{
    ArenaBlock* blocks;
    ArenaBlock** tailLink;
    ArenaBlock* active;
    ArenaBlock* recycled;
    ArenaEntry* cursor;
    ArenaEntry* firstEntry;
    uint32_t count;
};

ArenaBlock* FUN_141b13790(EntryArena* arena, uint32_t size);

ArenaEntry* FUN_1424d5cd0(EntryArena* arena)
{
    ArenaBlock* active = arena->active;
    if (!active || arena->cursor == active->entries + 512)
    {
        ArenaBlock* block = arena->recycled;
        if (block)
        {
            arena->recycled = block->next;
        }
        else
        {
            block = FUN_141b13790(arena, sizeof(ArenaBlock));
        }

        if (block)
        {
            block->next = 0;
            *arena->tailLink = block;
            arena->tailLink = &block->next;
        }

        arena->active = block;
        arena->cursor = block ? block->entries : 0;
        if (!arena->firstEntry)
        {
            arena->firstEntry = arena->cursor;
        }
    }

    ArenaEntry* entry = arena->cursor;
    ++arena->count;
    arena->cursor = entry + 1;
    return entry;
}
}   // namespace f4m_1424d5cd0

// @f4 0x1424d5d80
namespace f4m_1424d5d80 {
struct BSPathSmootherPOV;  // BSPathSmootherPOV
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>
struct BSPathSmootherPOVPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(BSPathSmootherPOV*));
}
}   // namespace f4m_1424d5d80

// @f4 0x1424d5dc0
namespace f4m_1424d5dc0 {
struct BSPathSmootherPOVLink;  // BSPathSmootherPOVLink
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>
struct BSPathSmootherPOVLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVLinkArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 96  /* sizeof(BSPathSmootherPOVLink) */);
}
}   // namespace f4m_1424d5dc0

// @f4 0x1424d5e00
namespace f4m_1424d5e00 {
struct BSPathSmootherPOVNode;  // BSPathSmootherPOVNode
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>
struct BSPathSmootherPOVNodeArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPathSmootherPOVNodeArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSPathSmootherPOVNode) */);
}
}   // namespace f4m_1424d5e00

// @f4 0x1424d5e50
namespace f4m_1424d5e50 {
struct TreeKey_1424d5e50 {
    uint64_t low;
    uint64_t high;
};

struct TreeNode_1424d5e50 {
    TreeKey_1424d5e50 keys[84];
    TreeNode_1424d5e50* children[85];
    uint32_t keyCount;
};

struct TreeSplit_1424d5e50 {
    TreeKey_1424d5e50 key;
    TreeNode_1424d5e50* right;
    TreeSplit_1424d5e50() : right(0) {}
};

struct TreePosition_1424d5e50 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1424d5e50(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1424d5e50;
void* FUN_141b13790(Tree_1424d5e50* tree, uint32_t blockSize);
bool FUN_1424d2880(Tree_1424d5e50* tree, TreeNode_1424d5e50* node, uint32_t& splitNeeded,
                   TreeSplit_1424d5e50& split, const TreeKey_1424d5e50& key, const uint64_t& value,
                   TreePosition_1424d5e50& position, bool replace);

struct Tree_1424d5e50 {
    uint32_t count;
    uint32_t capacity;
    TreeNode_1424d5e50* root;
    TreeNode_1424d5e50* freeList;

    TreeNode_1424d5e50* AllocNode() {
        TreeNode_1424d5e50* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1424d5e50*)FUN_141b13790(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool FUN_1424d5e50(Tree_1424d5e50* tree, const TreeKey_1424d5e50& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1424d5e50* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1424d5e50* oldRoot = tree->root;
    TreeSplit_1424d5e50 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1424d5e50 position(&found);
    bool inserted = FUN_1424d2880(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode_1424d5e50* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1424d5e50
