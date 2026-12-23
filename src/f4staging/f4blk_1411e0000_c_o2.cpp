// src/f4staging/f4blk_1411e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

// @f4 0x1411ec060
namespace f4m_1411ec060 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x28-byte items to 0x141b10f40 with a heap-allocator functor.
void FUN_1411ec060(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x28);
}
}   // namespace f4m_1411ec060

// @f4 0x1411ec110
namespace f4m_1411ec110 {
struct Countdown
{
    int64_t startTick;
    int64_t remainingTicks;
};

struct TimedController
{
    static const size_t CountdownOffset = 0x128;

    Countdown& GetCountdown()
    {
        char* storage = reinterpret_cast<char*>(this);
        return *reinterpret_cast<Countdown*>(storage + CountdownOffset);
    }

    void FUN_1411ec110(float seconds);
};

extern float DAT_143845850;
int64_t FUN_141b158f0();

void TimedController::FUN_1411ec110(float seconds)
{
    if (!(seconds >= FLT_MAX))
    {
        GetCountdown().startTick = FUN_141b158f0();
        GetCountdown().remainingTicks = static_cast<int64_t>(DAT_143845850 * seconds);
    }
    else
    {
        GetCountdown().remainingTicks = 0;
    }
}
}   // namespace f4m_1411ec110

// @f4 0x1411ec180
namespace f4m_1411ec180 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshEdgeLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 40  /* sizeof(BSNavmeshEdgeLocation) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 40  /* sizeof(BSNavmeshEdgeLocation) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1411ec180

// @f4 0x1411ec210
namespace f4m_1411ec210 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_1411eb920(void*, uint32_t, uint32_t);
void __fastcall FUN_1407a4250(void*, uint32_t, uint32_t);
void __fastcall FUN_1424cae30(void*);
}

struct ArrElem {
    uint8_t data[0x48];
    __forceinline ~ArrElem() {
        FUN_1424cae30(this);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1411ec210
    bool SetSize(uint32_t newSize);
};

bool DynArray::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_1411eb920(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1407a4250(this, newSize, size - newSize);
    } else {
        FUN_1411eb920(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1411ec210

// @f4 0x1411ec530
namespace f4m_1411ec530 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411ec530(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ec530

// @f4 0x1411ec580
namespace f4m_1411ec580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411ec580(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411ec580

// @f4 0x1411ec610
namespace f4m_1411ec610 {
struct Node_1411ec610
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ec610* a_node, Node_1411ec610* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411ec610
{
    Node_1411ec610* node;
};

uint32_t FUN_1411ec610(NodeRef_1411ec610* a_this, Node_1411ec610* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ec610

// @f4 0x1411ec680
namespace f4m_1411ec680 {
struct Node_1411ec680
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ec680* a_node, Node_1411ec680* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411ec680
{
    Node_1411ec680* node;
};

uint32_t FUN_1411ec680(NodeRef_1411ec680* a_this, Node_1411ec680* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ec680

// @f4 0x1411ec6f0
namespace f4m_1411ec6f0 {
typedef bool (*FUN_1411ec6f0_Test)(unsigned char* item, unsigned char* other);

extern FUN_1411ec6f0_Test** DAT_145a5cf50;

int FUN_1411ec6f0(unsigned char** owner, unsigned char* item)
{
    if (item[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = DAT_145a5cf50[item[2]][other[2]](item, other);
        if (result != (unsigned char)(item[3] & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_1411ec6f0

// @f4 0x1411ec750
namespace f4m_1411ec750 {
extern float DAT_142c4b1c4;

extern "C" void FUN_14248c5c0(void* filter, uint8_t flags, float height, float radius);
extern "C" bool FUN_142489ab0(void* location, void* filter);
extern "C" bool FUN_142489990(const void* location, void* result);

struct BSFastNavmeshTriLocation {
    uint64_t tri;
    uint16_t flags;
    uint8_t pad0A[6];
    float position[3];
};

struct FindTriangleForLocationTraversableFilter {
    uint8_t data[0x20];
};

struct CombatPathingRequest {
    uint8_t data[0xdc];
    uint8_t flagsByte;
    uint8_t padDD[0x23];
};

struct CombatPathingGoalPolicy {
    uint8_t data[8];
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    void SetupGoal(CombatPathingRequest* apRequest);
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 0x1411ec750
void CombatPathingGoalPolicyLocation::SetupGoal(CombatPathingRequest* apRequest)
{
    FindTriangleForLocationTraversableFilter filter;
    FUN_14248c5c0(&filter, apRequest->flagsByte, 0.0f, DAT_142c4b1c4);

    void* location = reinterpret_cast<uint8_t*>(apRequest) + 0x58;
    if (!FUN_142489ab0(location, &filter) || !FUN_142489990(location, &Goal)) {
        float x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 0);
        float y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 4);
        float z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 8);
        Goal.tri = 0;
        Goal.flags = 0xffff;
        Goal.position[0] = x;
        Goal.position[1] = y;
        Goal.position[2] = z;
    }
}
}   // namespace f4m_1411ec750

// @f4 0x1411ec7e0
namespace f4m_1411ec7e0 {
struct FUN_1411ec7e0_Part
{
    uint8_t data[8];
};

void FUN_142489990(FUN_1411ec7e0_Part* source, void* destination);

struct FUN_1411ec7e0_Shared
{
    uint8_t            unk00[0x80];
    FUN_1411ec7e0_Part part; // 0x80
};

struct FUN_1411ec7e0_Owner
{
    uint8_t               unk000[0x168];
    FUN_1411ec7e0_Shared* shared; // 0x168
};

// Reasoned: a view bound to an owner; copies the owner's shared part into itself.
struct FUN_1411ec7e0_View
{
    void FUN_1411ec7e0(FUN_1411ec7e0_Owner* owner);

    FUN_1411ec7e0_Owner* owner; // 0x00
    uint8_t              data[8]; // 0x08
};

void FUN_1411ec7e0_View::FUN_1411ec7e0(FUN_1411ec7e0_Owner* o)
{
    owner = o;
    FUN_142489990(&o->shared->part, data);
}
}   // namespace f4m_1411ec7e0

// @f4 0x1411ec800
namespace f4m_1411ec800 {
class BSNavmesh;
class BSPathingLockData;
class CombatPathingRequest;
class CombatNavmeshSearch;

// The kind of record an edge's extra information entry carries.
// 1 and 2 are the two directions of a one-way ledge edge: a backward search blocks the other direction.
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_LEDGE_DOWN = 2,
};

// The flags of a navmesh triangle (BSNavmeshTriangle::usTriangleFlags).
enum BSNavmeshTriangleFlags
{
    NAVMESH_TRIANGLE_NO_LARGE_ACTOR = 0x01,
    NAVMESH_TRIANGLE_SWIM_WATER = 0x04,
    NAVMESH_TRIANGLE_DOOR = 0x08,
    NAVMESH_TRIANGLE_FLOAT_WATER = 0x10,
};

struct BSNavmeshTriangle
{
    unsigned short usVertex[3];        // 0x00
    unsigned short usEdgeExtraInfo[3]; // 0x06
    unsigned int unk0C;                // 0x0c
    unsigned int uiDoorEdges;          // 0x10
    unsigned short usTriangleFlags;    // 0x14
    unsigned short unk16;              // 0x16
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
    unsigned short unk0A;      // 0x0a
    unsigned int unk0C;        // 0x0c
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);

    void* unk00;                   // 0x00
    void* unk08;                   // 0x08
    void* unk10;                   // 0x10
    void* unk18;                   // 0x18
    void* unk20;                   // 0x20
    BSNavmeshTriangle* pTriangles; // 0x28
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle,
                                                  const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspLockData,
                                                  float& arfCost);
}

template<> class BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr; // 0x0
};

class CombatPathingRequest
{
public:
    void* unk00;     // 0x00
    void* unk08;     // 0x08
    void* unk10;     // 0x10
    void* unk18;     // 0x18
    void* unk20;     // 0x20
    void* unk28;     // 0x28
    void* unk30;     // 0x30
    void* unk38;     // 0x38
    void* unk40;     // 0x40
    void* unk48;     // 0x48
    void* unk50;     // 0x50
    void* unk58;     // 0x58
    void* unk60;     // 0x60
    void* unk68;     // 0x68
    void* unk70;     // 0x70
    void* unk78;     // 0x78
    void* unk80;     // 0x80
    void* unk88;     // 0x88
    void* unk90;     // 0x90
    void* unk98;     // 0x98
    void* unkA0;     // 0xa0
    void* unkA8;     // 0xa8
    void* unkB0;     // 0xb0
    void* unkB8;     // 0xb8
    void* unkC0;     // 0xc0
    void* unkC8;     // 0xc8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData; // 0xd0
};

class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch; // 0x00
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const;

    CombatPathingRequest* pRequest; // 0x08
    bool bBackwardSearch;           // 0x10
    bool bLargeActor;               // 0x11
    bool bCanWalk;                  // 0x12
    bool bCanSwim;                  // 0x13
    bool bCanFloat;                 // 0x14
};

// Checks the destination triangle's traversal flags and, for a door triangle, whether the actor can open it.
// Q14: an inlined static helper with the four flag checks in a single `||` chain places the shared `return false`
// block after the walk check and lets the edge check jump forward to it.
static inline bool CanCrossTriangle(const CombatPathingSearchPolicyStandard& arPolicy, const BSFastNavmeshEdgeHandle& arEndEdge, float& arfIgnore)
{
    const BSNavmeshTriangle& rTriangle = arEndEdge.pNavMesh->pTriangles[arEndEdge.usTriangle];
    if ((arPolicy.bLargeActor && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_NO_LARGE_ACTOR)) ||
        (!arPolicy.bCanSwim && !arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_SWIM_WATER)) ||
        (!arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_FLOAT_WATER)) ||
        (!arPolicy.bCanWalk && !(rTriangle.usTriangleFlags & (NAVMESH_TRIANGLE_SWIM_WATER | NAVMESH_TRIANGLE_FLOAT_WATER))))
        return false;
    if (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_DOOR)
    {
        if (!arPolicy.pRequest)
            return false;
        return BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(*arEndEdge.pNavMesh, arEndEdge.usTriangle, arPolicy.pRequest->spLockData, arfIgnore);
    }
    return true;
}

// src: PC_PDB_2019 0x1411ec800
bool CombatPathingSearchPolicyStandard::CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const
{
    float fignore = 0.0f;
    // A one-way edge may only be crossed in the direction of the search.
    // Q14: widening GetEdgeType's return value through a 64-bit integer keeps the call result in edx
    // and allocates eax to the ternary expression (`mov edx, eax; xor eax, eax; ...; cmp edx, eax`).
    const long long iEdgeType = static_cast<long long>(BSNavmesh::GetEdgeType(arStartEdge));
    if (static_cast<EDGE_EXTRA_INFO_TYPE>(iEdgeType) == (bBackwardSearch ? EDGE_EXTRA_INFO_LEDGE_DOWN : EDGE_EXTRA_INFO_LEDGE_UP))
        return false;
    return CanCrossTriangle(*this, arEndEdge, fignore);
}
}   // namespace f4m_1411ec800

// @f4 0x1411ecd60
namespace f4m_1411ecd60 {
// src: reasoned (flags at 0xDC)
struct Data_1411ecd60
{
    uint8_t unk000[0xDC];
    bool    flag0 : 1; // 0xDC
    bool    flag1 : 1;
    bool    flag2 : 1;
    bool    flag3 : 1;
};

// src: reasoned
struct Source_1411ecd60
{
    uint8_t         unk000[0x170];
    Data_1411ecd60* data; // 0x170
};

bool FUN_1424c2ad0(Data_1411ecd60* data);

// src: reasoned
struct State_1411ecd60
{
    void FUN_1411ecd60(Source_1411ecd60* source);

    Source_1411ecd60* source; // 0x00
    Data_1411ecd60*   data;   // 0x08
    uint8_t           unk10;
    bool              valid;  // 0x11
    bool              flag0;  // 0x12
    bool              flag1;  // 0x13
    bool              flag3;  // 0x14
};

// Captures the source, its data and the data's flags.
void State_1411ecd60::FUN_1411ecd60(Source_1411ecd60* s)
{
    source = s;
    data = s->data;
    valid = FUN_1424c2ad0(data);
    flag0 = data->flag0;
    flag1 = data->flag1;
    flag3 = data->flag3;
}
}   // namespace f4m_1411ecd60

// @f4 0x1411ecdc0
namespace f4m_1411ecdc0 {
uint64_t FUN_1424c2ad0(uint64_t);

void FUN_1411ecdc0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    const uint64_t callResult1 = FUN_1424c2ad0(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(callResult1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = (static_cast<uint8_t>(static_cast<uint32_t>(value5)) & 1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x13) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = ((static_cast<uint8_t>(static_cast<uint32_t>(value9)) >> 3) & 1);
}
}   // namespace f4m_1411ecdc0

// @f4 0x1411ece20
namespace f4m_1411ece20 {
// Actor queried for its combat state; the ninety-first virtual function is one of the queries.
class Actor
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual bool IsInCombatState();
};

bool FUN_140d71b50(Actor* actor);
bool FUN_140d71a00(Actor* actor);
bool FUN_140d71ad0(Actor* actor);

// Cached state flags of an actor.
struct ActorStateSnapshot
{
    uint8_t pad00[0x11];
    bool flag11;  // 0x11
    bool flag12;  // 0x12
    bool flag13;  // 0x13
    bool flag14;  // 0x14

    void FUN_1411ece20(Actor* actor);
};

// Records the actor's state flags, if there is an actor.
void ActorStateSnapshot::FUN_1411ece20(Actor* actor)
{
    if (actor)
    {
        flag11 = FUN_140d71b50(actor);
        flag12 = FUN_140d71a00(actor);
        flag13 = FUN_140d71ad0(actor);
        flag14 = actor->IsInCombatState();
    }
}
}   // namespace f4m_1411ece20

// @f4 0x1411ecfc0
namespace f4m_1411ecfc0 {
// Stand-in types for the objects this routine touches.  It takes a ref-counted
// resource from a local resolver object, records it on the owner and streams a
// fixed identifier from the owner to a sink.
struct ResultObj;

// vtable of the ref-counted value returned by the local resolver
struct ResultVtbl {
    void (*destroy)(ResultObj* self, int flag);
};

struct ResultObj {
    ResultVtbl* vtbl;
    volatile long refCount;
};

struct ResolverObj;

struct ResolverVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*slot2)();
    void (*slot3)();
    void (*slot4)();
    void (*slot5)();
    void (*slot6)();
    void (*slot7)();
    void (*slot8)();
    void (*slot9)();
    void (*slot10)();
    void (*slot11)();
    void (*slot12)();
    void (*get)(ResolverObj* self, ResultObj** out);
};

struct ResolverObj {
    ResolverVtbl* vtbl;
    char reserved[8];
};

// owner object passed in rcx
struct OwnerObj {
    void* unused0;
    ResultObj* result;
    char identifier[5];
};

struct SinkObj;

void FUN_140f3fa20(ResolverObj* resolver);
void FUN_140f3fa40(ResolverObj* resolver);
void FUN_140d06e20(SinkObj* sink, const char* data, int length, int flags);

// FUN_1411ecfc0
void FUN_1411ecfc0(OwnerObj* owner, SinkObj* sink)
{
    ResolverObj resolver;
    FUN_140f3fa20(&resolver);

    ResultObj* result = nullptr;
    resolver.vtbl->get(&resolver, &result);
    owner->result = result;

    FUN_140d06e20(sink, &owner->identifier[0], 1, 1);
    FUN_140d06e20(sink, &owner->identifier[1], 1, 1);
    FUN_140d06e20(sink, &owner->identifier[2], 1, 1);
    FUN_140d06e20(sink, &owner->identifier[3], 1, 1);
    FUN_140d06e20(sink, &owner->identifier[4], 1, 1);

    ResultObj* held = result;
    if (held != nullptr) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->vtbl->destroy(held, 1);
    }

    FUN_140f3fa40(&resolver);
}
}   // namespace f4m_1411ecfc0
