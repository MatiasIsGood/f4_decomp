// src/f4staging/f4blk_140780000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140784060
namespace f4m_140784060 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* FUN_140783ea0(Object* object, void* second, void* third, float fourth, float value);

void FUN_140784060(Object* object, void* second, void* third, float value)
{
    void* result = FUN_140783ea0(object, second, third, 0.0f, value);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace f4m_140784060

// @f4 0x140784090
namespace f4m_140784090 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* FUN_140783ea0(Object* object, void* second, void* third, void* fourth, float value);

void FUN_140784090(Object* object, void* second, void* third, void* fourth, float value)
{
    void* result = FUN_140783ea0(object, second, third, fourth, value);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace f4m_140784090

// @f4 0x1407840d0
namespace f4m_1407840d0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t FUN_1407840d0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1407840d0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1407840d0

// @f4 0x140784110
namespace f4m_140784110 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeHandleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
}
}   // namespace f4m_140784110

// @f4 0x140784150
namespace f4m_140784150 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshTriLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFastNavmeshTriLocation) */);
}
}   // namespace f4m_140784150

// @f4 0x140784190
namespace f4m_140784190 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
public:
    uint32_t FUN_140784190();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140784190()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140784190

// @f4 0x1407841d0
namespace f4m_1407841d0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void FUN_1407841d0(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_1407841d0

// @f4 0x140784220
namespace f4m_140784220 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140784220(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 64); }
}   // namespace f4m_140784220

// @f4 0x140784230
namespace f4m_140784230 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* FUN_140785390();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHeap : public TriEdgeNodeArena {
public:
    TriEdgeNode* FUN_140784230();
};

// A new, cleared node (the same code as AStarNodeHeap::AllocateNode for another search).  src: reasoned
TriEdgeNode* TriEdgeNodeHeap::FUN_140784230()
{
    void* memory = FUN_140785390();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace f4m_140784230

// @f4 0x140784280
namespace f4m_140784280 {
// BSFastNavmeshTriHandle  // src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    const void* pNavMesh;
    unsigned __int16 usTriangle;
    unsigned __int16 pad0A;
    unsigned int pad0C;
};

// BSFastNavmeshTriLocation  // src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

// BSFastNavmeshEdgeHandle  // src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle
{
    const void* pHandle;
    unsigned __int64 uiData1;
    unsigned __int64 uiData2;
};

// AStarNode  // src: PDB 1.10.155
struct AStarNode
{
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

void* FUN_140785390(void* arena);

// src: PC_PDB_2019 0x140781a10
AStarNode* FUN_140784280(void* arena, const BSFastNavmeshTriLocation* arU0)
{
    AStarNode* result = (AStarNode*)FUN_140785390(arena);
    if (result)
    {
        result->fCost = 0.0f;
        result->fHeuristic = 0.0f;
        result->NodeData.pNavMesh = arU0->pNavMesh;
        result->NodeData.usTriangle = arU0->usTriangle;
        (&result->NodeData.Location)[0] = arU0->Location;
        result->iKey = 0;
        result->pParentAStarNode = nullptr;
        result->ppPrevNode = nullptr;
        result->pNextNode = nullptr;
    }
    else
    {
        result = nullptr;
    }
    return result;
}
}   // namespace f4m_140784280

// @f4 0x1407842f0
namespace f4m_1407842f0 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* FUN_140785390();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHeap : public TriEdgeNodeArena {
public:
    TriEdgeNode* AllocateNode();
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriEdgeNode* TriEdgeNodeHeap::AllocateNode()
{
    void* memory = FUN_140785390();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace f4m_1407842f0

// @f4 0x140784330
namespace f4m_140784330 {
extern "C" void FUN_140784390(void* self);
extern "C" bool FUN_140784410(void* self);
extern "C" int64_t FUN_141b158f0();

struct FUN_14077f020_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* FUN_140784330(FUN_14077f020_Struct* self)
{
    FUN_140784390(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = FUN_141b158f0() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!FUN_140784410(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace f4m_140784330

// @f4 0x140784390
namespace f4m_140784390 {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode_1407881e0 {
    char pad00[0x50];
    void* prev;
    AStarNode_1407881e0* next;
};

struct AStarSearch_1407881e0 {
    char pad00[0x70];
    AStarNode_1407881e0* buckets[20];
    AStarNode_1407881e0* current;
    AStarNode_1407881e0* start;
};

void FUN_140784390(AStarSearch_1407881e0* self) {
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
}   // namespace f4m_140784390

// @f4 0x1407845d0
namespace f4m_1407845d0 {
class BSNavmesh;
class BSNavmeshInfo;

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes: the navmesh first)
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavmesh;
    char cEdgeData[0x10];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: the navmesh first)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    char cTriData[0x08];
};

// src: reasoned (a navmesh triangle: its traversal flag index at 0x14)
struct BSNavmeshTriangle
{
    char cTriangleData[0x14];
    uint8_t ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (NavmeshSearchTraversalData, 88 bytes)
struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;                   // 0x00
    NiPoint3 ToNodeCenter;                     // 0x0c
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;             // 0x30
    BSNavmeshTriangle* pFromTriangle;          // 0x40
    BSNavmeshTriangle* pToTriangle;            // 0x48
    float fCostUpToFromNode;                   // 0x50
};

BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* apNavmesh);   // the navmesh's info

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = -1,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 0,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 2,
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
};

class BSNavmeshFlagFilters
{
public:
    bool CanTraverse(unsigned int auiFromFlags, unsigned int auiToFlags, float& arfInOutCost) const;
};

// The navmesh infos of a high-level path.
class BSNavmeshInfoList
{
public:
    void* pVTable;
    BSNavmeshInfo** pInfos;     // 0x08
    uint64_t uiCapacity;        // 0x10
    uint32_t uiSize;            // 0x18

    bool Contains(const BSNavmeshInfo* apInfo) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiCount = uiSize;
        for (uint32_t i = 0; i < uiCount && uiIndex == (uint32_t)-1; ++i)
        {
            if (pInfos[i] == apInfo)
                uiIndex = i;
        }
        return uiIndex != (uint32_t)-1;
    }
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
class NavmeshSearchHighLevelSolutionFilter
{
public:
    // Leaving a navmesh is allowed only into one on the high-level path.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
    {
        bool bAllowed = true;
        if (arTraversalData.hFromTriAndEdge.pNavmesh != arTraversalData.hToTri.pNavmesh)
            bAllowed = pSolution->Contains(FUN_1424acdf0(arTraversalData.hToTri.pNavmesh));
        return bAllowed;
    }

    const BSNavmeshInfoList* pSolution;   // 0x00
    char cFilterData[0x110];
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter)
class NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->ucTraversalFlags, arTraversalData.pToTriangle->ucTraversalFlags, arfInOutCost);
    }

    BSNavmeshFlagFilters FlagFilters;
    char cFilterData[0x58 - sizeof(BSNavmeshFlagFilters)];
};

// src: PC_PDB_2019 (NavmeshSearchLedgeFilter)
class NavmeshSearchLedgeFilter
{
public:
    // Ledges can only be dropped down, never climbed.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        switch (BSNavmesh::GetEdgeType(arTraversalData.hFromTriAndEdge))
        {
        case EDGE_EXTRA_INFO_TYPE_NONE:
        case EDGE_EXTRA_INFO_TYPE_PORTAL:
        case EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN:
            return true;
        default:
            return false;
        }
    }

    char cFilterData[0x08];
};

class NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const;
};

// src: PC_PDB_2019 (NavmeshSearchClosePointFilters, 392 bytes)
class NavmeshSearchClosePointFilters
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x000
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x118
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x170
    NavmeshSearchDoorFilter DoorFilter;                             // 0x178
};

// src: PC_PDB_2019 0x1407845d0
bool NavmeshSearchClosePointFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace f4m_1407845d0

// @f4 0x1407846b0
namespace f4m_1407846b0 {
bool FUN_14248c440(void* owner, uint16_t id, void* self, void* arg);

struct FlagsHolder {
    char unk00[0x14];
    uint8_t flags14;
};

struct RecordData {
    char unk00[0x30];
    void* owner;
};

struct Record {
    char unk00[0x38];
    uint16_t id;
    char unk3A[0xE];
    FlagsHolder* holder;
};

struct Context {
    char unk00[0x8];
    uint8_t active;
    uint8_t unk09;
};

bool FUN_1407846b0(Context* context, Record* record, void* arg)
{
    if (record->holder->flags14 & 8) {
        if (context->active) {
            if (FUN_14248c440(((RecordData*)record)->owner, record->id, context, arg)) {
                return true;
            }
        }
        if (!context->unk09) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1407846b0

// @f4 0x140784700
namespace f4m_140784700 {
class BSNavmesh;
class BSNavmeshInfo;
class ScrapHeap;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};
struct NavmeshSearchTraversalData {
    NiPoint3 fromPoint, toPoint;
    BSFastNavmeshEdgeHandle fromEdge;
    BSFastNavmeshTriHandle toTriangle;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class T, class Key> struct ArrayEqualFunctor {
    bool operator()(const T& item, const Key& key) const { return item == key; }
};
template <class T, class Predicate, class Allocator, class Key>
unsigned Find(const BSTArray<T, Allocator>& array, const Key& key, unsigned start, const Predicate& equals) {
    unsigned found = UINT32_MAX;
    for (unsigned index = start; index < array.size && found == UINT32_MAX; ++index) {
        if (equals(array[index], key))
            found = index;
    }
    return found;
}
class NavmeshSearchHighLevelSolutionFilter {
    const BSScrapArray<const BSNavmeshInfo*>& path;
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& traversal, float& cost);
};
extern "C" const BSNavmeshInfo* FUN_1424acdf0(const BSNavmesh* mesh);

// src: PC_PDB_2019 0x140784700
bool NavmeshSearchHighLevelSolutionFilter::CanCrossEdge(const NavmeshSearchTraversalData& traversal, float&) {
    bool canCross = true;
    if (traversal.fromEdge.mesh != traversal.toTriangle.mesh) {
        const BSNavmeshInfo* destination = FUN_1424acdf0(traversal.toTriangle.mesh);
        canCross = Find(path, destination, 0,
            ArrayEqualFunctor<const BSNavmeshInfo*, const BSNavmeshInfo*>()) != UINT32_MAX;
    }
    return canCross;
}
}   // namespace f4m_140784700

// @f4 0x140784760
namespace f4m_140784760 {
// Asks which state one of an object's entries is in, and answers whether it is in one of the three
// states this caller takes to mean the same thing: the entry does not apply here at all, or it is
// in the lowest state, or in the third.  Any other state is refused.  Everything the answer turns on
// comes out of the entry the object carries 0x18 into itself, and the entry is only addressed here -
// what decides the answer is the value the lookup answers with, not anything read back from a cell.
// src: no name is recoverable for this function.  The only structure in the executable that names
// this range is its own unwind entry, a run of packed four-byte relative addresses bracketing just
// these 40 bytes, so it belongs to no table of routines and is no class's member in a table; nothing
// calls it directly either, it reads no string, and it holds no table of its own.  The two types it
// names for are therefore described only as far as this function can see them.

// The entry whose state is asked for, and the object that carries it 0x18 into itself.  Neither is
// looked inside here.
struct EntryLookup;
struct EntryHolder;

// Answers with the state the entry is in, or with the negative value that stands for "this entry
// does not apply to what is being asked about".
int FUN_1424af6b0(EntryLookup* entry);

bool FUN_140784760(void* notConsulted, EntryHolder* holder)
{
    int state = FUN_1424af6b0((EntryLookup*)((char*)holder + 0x18));

    return state == -1 || state == 0 || state == 2;
}
}   // namespace f4m_140784760

// @f4 0x1407847b0
namespace f4m_1407847b0 {
template<class T, unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacityAndLocalFlag;
    union {
        T local[N];
        T* heap;
    } storage;

    const T* data() const
    {
        return (capacityAndLocalFlag & 0x80000000u) ? storage.local : storage.heap;
    }
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T,N>, public BSTArrayBase
{
public:
    const T& operator[](unsigned index) const { return this->data()[index]; }
};

struct BSNavmeshFlagFilters
{
    struct FlagCosts
    {
        unsigned mask;
        float withFlag, withoutFlag, transition;
    };

    BSTSmallArray<FlagCosts,4> FlagCostsA;
    unsigned uiMustHaveFlags;
    unsigned uiCantHaveFlags;
    bool CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const;
};

// src: PC_PDB_2019 0x1407847b0
bool BSNavmeshFlagFilters::CanTraverse(unsigned auiFromTriFlags, unsigned auiToTriFlags, float& arfInOutCost) const
{
    bool allowed = false;
    if (!(auiToTriFlags & uiCantHaveFlags) && (auiToTriFlags & uiMustHaveFlags) == uiMustHaveFlags)
    {
        const unsigned changed = auiFromTriFlags ^ auiToTriFlags;
        for (unsigned i = 0; i < FlagCostsA.size; ++i)
        {
            const FlagCosts& entry = FlagCostsA[i];
            const unsigned mask = entry.mask;
            if (changed & mask)
                arfInOutCost *= entry.transition;
            if (auiToTriFlags & mask)
                arfInOutCost *= entry.withFlag;
            else
                arfInOutCost *= entry.withoutFlag;
        }
        allowed = true;
    }
    return allowed;
}
}   // namespace f4m_1407847b0

// @f4 0x140784850
namespace f4m_140784850 {
extern "C" uint64_t FUN_141b158f0();

struct FUN_14077f2c0_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool FUN_140784850(FUN_14077f2c0_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = FUN_141b158f0();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140784850

// @f4 0x140784890
namespace f4m_140784890 {
// FUN_140784890: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140784890 {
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
};

struct SmallArray_140784890 {
    void FUN_140784890(bool a_freeMemory);

    SmallArrayAllocator_140784890 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_140784890::FUN_140784890(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140784890

// @f4 0x1407848d0
namespace f4m_1407848d0 {
// FUN_1407848d0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1407848d0 {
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
};

struct SmallArray_1407848d0 {
    void FUN_1407848d0(bool a_freeMemory);

    SmallArrayAllocator_1407848d0 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_1407848d0::FUN_1407848d0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1407848d0

// @f4 0x140784910
namespace f4m_140784910 {
extern "C" void FUN_141b11be0(void* self);

typedef void (*FUN_VTABLE_DTOR_140784910)(void*, int);

struct RefCounted_140784910 {
    void** vtable;
    volatile long refCount;
};

struct Element_140784910 {
    RefCounted_140784910* ptr;
};

struct Container_140784910 {
    uint32_t flags;
    uint32_t pad04;
    Element_140784910* data;
    uint8_t unk10[0xF8];
    uint32_t count;
};

extern "C" void FUN_140784910(Container_140784910* self, uint8_t param)
{
    uint32_t flags = self->flags;
    Element_140784910* base = reinterpret_cast<Element_140784910*>(reinterpret_cast<uint8_t*>(self) + 8);
    uint32_t isInline = flags >> 31;
    Element_140784910* data = base;
    if (isInline == 0) {
        data = reinterpret_cast<Element_140784910*>(base->ptr);
    }
    if (data != nullptr) {
        uint32_t count = self->count;
        if (isInline == 0) {
            base = reinterpret_cast<Element_140784910*>(base->ptr);
        }
        if (count != 0) {
            Element_140784910* p = base;
            for (uint32_t i = 0; i < count; ++i) {
                RefCounted_140784910* obj = p->ptr;
                if (obj != nullptr) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        FUN_VTABLE_DTOR_140784910 dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR_140784910>(obj->vtable[0]);
                        dtor(obj, 1);
                    }
                }
                ++p;
            }
        }
        if (param != 0) {
            FUN_141b11be0(self);
        }
        self->count = 0;
    }
}
}   // namespace f4m_140784910

// @f4 0x1407849b0
namespace f4m_1407849b0 {
struct QueueElem_1407849b0 {
    uint64_t payload[12];
};

struct QueuePage_1407849b0 {
    QueueElem_1407849b0 items[512];
    QueuePage_1407849b0* next;
};

struct PagedQueue_1407849b0 {
    QueuePage_1407849b0* headPage;
    QueuePage_1407849b0** tailNextPtr;
    QueuePage_1407849b0* tailPage;
    QueuePage_1407849b0* freePages;
    QueueElem_1407849b0* writePtr;
    QueueElem_1407849b0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1407849b0* queue, QueuePage_1407849b0* page);

inline void PagedQueue_1407849b0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1407849b0* next = headPage->next;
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

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_1407849b0(PagedQueue_1407849b0* q, bool freeAll) {
    while (q->count != 0) {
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
            QueuePage_1407849b0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1407849b0

// @f4 0x140784ae0
namespace f4m_140784ae0 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b137e0(void* block);
};

// A stand-in for AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle> (96 bytes, the front pointer's step).  src: reasoned
struct AStarNodeBSFastNavmeshTriLocationBSFastNavmeshEdgeHandleItem {
    uint8_t bytes[0x60];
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

    // BSTObjectArena::RemoveHeadPage  // src: modding community (Buffout 4 PDB)
    void FUN_1407852e0(bool freePage);

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page.
// src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSFastNavmeshTriLocationBSFastNavmeshEdgeHandleItem, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool freePage)
{
    ++front;
    if (front >= head->items + 512) {
        FUN_1407852e0(freePage);
    }
    --size;
}
}   // namespace f4m_140784ae0

// @f4 0x140784b20
namespace f4m_140784b20 {
struct Node_140784b20
{
    char pad000[0x540];
    Node_140784b20* next;       // 0x540
};

struct Pool_140784b20
{
    uint32_t count;             // 0x00
    uint32_t pad04;
    char list08[0x8];           // 0x08
    Node_140784b20* head;       // 0x10
};

void FUN_140781c30(Pool_140784b20* pool, void* list, uint32_t* scratch, bool release);
void FUN_141b137e0(Pool_140784b20* pool, Node_140784b20* node);

// Resets the pool; with release set, also frees every node in its chain.
void FUN_140784b20(Pool_140784b20* pool, bool release)
{
    uint32_t scratch;
    FUN_140781c30(pool, pool->list08, &scratch, release);
    if (release)
    {
        Node_140784b20* node = pool->head;
        while (node)
        {
            Node_140784b20* current = node;
            node = node->next;
            FUN_141b137e0(pool, current);
        }
    }
    pool->count = 0;
}
}   // namespace f4m_140784b20

// @f4 0x140784c00
namespace f4m_140784c00 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriEdgeNode {
    TriEdgeNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x38];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* FUN_140785390();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TriEdgeNodeHelper {
public:
    TriEdgeNode* Create();

    TriEdgeNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriEdgeNode* TriEdgeNodeHelper::Create()
{
    void* memory = arena->FUN_140785390();
    return memory ? new (memory) TriEdgeNode : 0;
}
}   // namespace f4m_140784c00

// @f4 0x140784c40
namespace f4m_140784c40 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_140784c40();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_140784c40()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_140784c40

// @f4 0x140784c50
namespace f4m_140784c50 {
void FUN_141b11be0();

void FUN_140784c50(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140784c50

// @f4 0x140784c60
namespace f4m_140784c60 {
void FUN_141b11be0();

void FUN_140784c60(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140784c60

// @f4 0x140784c70
namespace f4m_140784c70 {
void FUN_141b137e0(void);

void FUN_140784c70(void* apArg1, void* apArg2, uint8_t apArg3)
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
}   // namespace f4m_140784c70

// @f4 0x140784cd0
namespace f4m_140784cd0 {
class NiRefObject_140784cd0 {
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;   // 0x08
};

struct SmallArray_140784cd0 {
    uint32_t capacity;    // 0x00: high bit = inline storage
    uint32_t pad04;
    union {
        NiRefObject_140784cd0** heap;
        NiRefObject_140784cd0* local[1];
    };                    // 0x08

    NiRefObject_140784cd0** GetData() { return (capacity & 0x80000000) ? local : heap; }
    void FUN_140784cd0(uint32_t index, uint32_t count);
};

void SmallArray_140784cd0::FUN_140784cd0(uint32_t index, uint32_t count)
{
    NiRefObject_140784cd0** p = &GetData()[index];
    for (uint32_t i = 0; i < count; ++i, ++p) {
        NiRefObject_140784cd0* o = *p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
    }
}
}   // namespace f4m_140784cd0

// @f4 0x140784d40
namespace f4m_140784d40 {
struct BTreeEntry
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode
{
    BTreeEntry entries[84];   // 000
    BTreeNode* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap
{
    uint64_t unk00;   // 00
    BTreeNode* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool FUN_140784d40(const BTreeMap* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode* node = map->root;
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
}   // namespace f4m_140784d40

// @f4 0x140784e90
namespace f4m_140784e90 {
class DispatchInterface140784e90_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_140784e90(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140784e90_f*>(value1)->Invoke();
    const uint16_t value4 = *reinterpret_cast<const uint16_t*>(arg1 + 0x8);
    return ((static_cast<uint32_t>(callResult1) << 16) | static_cast<uint32_t>(value4));
}
}   // namespace f4m_140784e90

// @f4 0x140784ee0
namespace f4m_140784ee0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_140782000(void* object, void* source, void* count, void** results, void* context);

void FUN_140784ee0(Entry* object, void* source, void* count, void* context)
{
    void* results[1];
    results[0] = &object->unknown010;
    FUN_140782000(object, source, count, results, context);
}
}   // namespace f4m_140784ee0

// @f4 0x140784f10
namespace f4m_140784f10 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void FUN_140781f30(void* object, void* source, void* count, void** results, void* context);

void FUN_140784f10(Entry* object, void* source, void* count, void* context, void* result)
{
    void* results[2];
    results[0] = &object->unknown010;
    results[1] = context;
    FUN_140781f30(object, source, count, results, result);
}
}   // namespace f4m_140784f10

// @f4 0x140784f80
namespace f4m_140784f80 {
struct Sample
{
    uint64_t first;
    uint64_t second;
};

struct SampleMetadata
{
    uint64_t value;
};

struct SampleBuffer
{
    Sample* Samples() { return reinterpret_cast<Sample*>(this); }
    const Sample* Samples() const { return reinterpret_cast<const Sample*>(this); }

    SampleMetadata* Metadata()
    {
        return reinterpret_cast<SampleMetadata*>(reinterpret_cast<uint8_t*>(this) + 0x548);
    }

    const SampleMetadata* Metadata() const
    {
        return reinterpret_cast<const SampleMetadata*>(reinterpret_cast<const uint8_t*>(this) + 0x548);
    }

    void FUN_140784f80(uint32_t destinationIndex, const SampleBuffer& source,
                       uint32_t sourceIndex, uint32_t count);
};

void SampleBuffer::FUN_140784f80(uint32_t destinationIndex, const SampleBuffer& source,
                               uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        const size_t sampleBytes = static_cast<size_t>(count) * sizeof(Sample);
        memcpy_s(Samples() + destinationIndex, sampleBytes, source.Samples() + sourceIndex, sampleBytes);

        const size_t metadataBytes = static_cast<size_t>(count) * sizeof(SampleMetadata);
        memcpy_s(Metadata() + destinationIndex, metadataBytes, source.Metadata() + sourceIndex, metadataBytes);
    }
}
}   // namespace f4m_140784f80
