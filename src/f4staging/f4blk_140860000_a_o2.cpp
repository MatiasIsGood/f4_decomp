// src/f4staging/f4blk_140860000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14086a280
namespace f4m_14086a280 {
struct BSNavmesh;

struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct __declspec(align(8)) BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

template<typename T> struct CombatFlagsT
{
    T Flags;
};

struct AStarNode;

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

struct CombatPathingRequest
{
    uint8_t pad00[0xC0];
    float fRadius;
    uint8_t padC4[0x94];
    void* pSearchArea;
};

struct CombatNavmeshSearch
{
    uint8_t pad00[0x120];
    AStarNode* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* pRequest;
};

struct BSNavmeshVtbl
{
    void* slot0;
    unsigned int (*QNavmeshID)(void* self);
};

struct BSNavmesh
{
    BSNavmeshVtbl* vtbl;
};

extern "C" bool FUN_14086c350(const void* area, const NiPoint3& location, float radius);
extern "C" AStarNode* FUN_140869890(void* self, unsigned __int64 key, const CombatNavmeshSearchNode& node,
    float cost, float heuristic);

// src: PC_PDB_2019 0x14086a280
AStarNode* FUN_14086a280(CombatNavmeshSearch* self, const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatPathingRequest* pPtr = self->pRequest;
    void* pArea = (&pPtr->pSearchArea)[0];
    int bPreferred = (pArea != nullptr && FUN_14086c350(pArea, arStartNode.Location, pPtr->fRadius)) ? 1 : 0;

    BSNavmesh* __restrict pNavMesh = arStartNode.pNavMesh;
    unsigned short usTriangle = arStartNode.usTriangle;
    float x = arStartNode.Location.x;

    CombatNavmeshSearchNode node;
    node.pNavMesh = pNavMesh;
    node.usTriangle = usTriangle;
    node.Location.x = x;
    node.Location.y = arStartNode.Location.y;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.z = arStartNode.Location.z;
    (&node.Flags.Flags)[0] = (unsigned char)bPreferred ? 4 : 0;

    BSNavmeshVtbl* vtbl = pNavMesh->vtbl;
    node.ucGoalIndex = 0;
    unsigned int id = vtbl->QNavmeshID(pNavMesh);
    unsigned int key = usTriangle | (id << 16);
    AStarNode* result = FUN_140869890(self, key, node, afCost, 0.0f);
    if (self->pStartAStarNode == nullptr)
        self->pStartAStarNode = result;
    return result;
}
}   // namespace f4m_14086a280

// @f4 0x14086a380
namespace f4m_14086a380 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
//                      CombatPathingSearchPolicyWithdraw>::AddStartNode
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyWithdraw
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    void* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyWithdraw
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;  // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x14086a380
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,
                     CombatPathingSearchPolicyWithdraw>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace f4m_14086a380

// @f4 0x14086a480
namespace f4m_14086a480 {
// Hands each 32-byte element of the given list's array to this object's handler (vtable slot 3) with a weight
// of zero.


struct Element
{
    unsigned char unknown000[0x20];
};

// A BSTArray of elements; a private stand-in until include/ has the BSTArray template.
struct ElementArray
{
    bool empty() const { return items.size == 0; }
    Element* begin() const { return empty() ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return empty() ? 0 : static_cast<Element*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

struct ElementList
{
    unsigned char unknown000[8];
    ElementArray elements;
};

class ElementHandler
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void Handle(const Element& element, float weight);

    void FUN_14086a480(const ElementList& list);
};

void ElementHandler::FUN_14086a480(const ElementList& list)
{
    for (const Element& element : list.elements)
        Handle(element, 0.0f);
}
}   // namespace f4m_14086a480

// @f4 0x14086a4e0
namespace f4m_14086a4e0 {
struct Elem_14086a4e0 { char data[0x20]; };

struct ElemList_14086a4e0 {
    void* unknown00;
    Elem_14086a4e0* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    Elem_14086a4e0* begin() { return size == 0 ? 0 : data; }
    Elem_14086a4e0* end() { return size == 0 ? 0 : data + size; }
};

struct Search_14086a4e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Visit(Elem_14086a4e0* e, float f);
};

void FUN_14086a4e0(Search_14086a4e0* self, ElemList_14086a4e0* list) {
    Elem_14086a4e0* it = list->begin();
    Elem_14086a4e0* last = list->end();
    for (; it != last; ++it)
        self->Visit(it, 0.0f);
}
}   // namespace f4m_14086a4e0

// @f4 0x14086a540
namespace f4m_14086a540 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14086a540(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14086a540

// @f4 0x14086a5a0
namespace f4m_14086a5a0 {
// A 32-byte item.
struct Item_14086a5a0
{
    uint64_t unk00[4];
};

struct List_14086a5a0
{
    Item_14086a5a0* begin() { return size == 0 ? NULL : items; }
    Item_14086a5a0* end() { return size == 0 ? NULL : items + size; }

    uint64_t        unk00;
    Item_14086a5a0* items; // 0x08
    uint64_t        unk10;
    uint32_t        size;  // 0x18
};

struct Builder_14086a5a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Add(const Item_14086a5a0& item, float weight); // slot 3

    void FUN_14086a5a0(List_14086a5a0& list);
};

// Adds every item of the list with weight 0.
void Builder_14086a5a0::FUN_14086a5a0(List_14086a5a0& list)
{
    for (Item_14086a5a0& item : list)
    {
        Add(item, 0.0f);
    }
}
}   // namespace f4m_14086a5a0

// @f4 0x14086a600
namespace f4m_14086a600 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18 bytes inline (count after the inline space).
struct SmallArray18 : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_14086a600(SmallArray18* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_14086a600

// @f4 0x14086a640
namespace f4m_14086a640 {
// A BSTArray of 0x40-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray40 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x40-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_14086a640(ScrapArray40* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x40);
}
}   // namespace f4m_14086a640

// @f4 0x14086a680
namespace f4m_14086a680 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_14086a680(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace f4m_14086a680

// @f4 0x14086a6c0
namespace f4m_14086a6c0 {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_14086a6c0(HeapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace f4m_14086a6c0

// @f4 0x14086a700
namespace f4m_14086a700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_14086a700(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_14086a700

// @f4 0x14086a740
namespace f4m_14086a740 {
void FUN_14108e9c0(unsigned __int64, unsigned int, unsigned __int64, float, unsigned char);

void FUN_14086a740(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2)
{
	FUN_14108e9c0(auiArg0, 0, auiArg1, afArg2, 1);
}
}   // namespace f4m_14086a740

// @f4 0x14086a760
namespace f4m_14086a760 {
void FUN_14108e9c0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_14086a760(void* first, void* second, void* third, void* fourth)
{
    FUN_14108e9c0(first, second, third, fourth, 1);
}
}   // namespace f4m_14086a760

// @f4 0x14086a780
namespace f4m_14086a780 {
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

void FUN_14086a780(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace f4m_14086a780

// @f4 0x14086a7e0
namespace f4m_14086a7e0 {
// src: reasoned name. A freshly made record: the fields its constructor clears.
struct ClearedRecord {
    void* unk00;          // 00
    char unk08[0x20];     // 08
    void* unk28;          // 28
    char unk30[0x18];     // 30
    void* unk48;          // 48
    void* unk50;          // 50
    void* unk58;          // 58
    void* unk60;          // 60
};

ClearedRecord* FUN_14087aef0();  // allocates a record

// src: reasoned name (one instance of a factory). Allocates a record and clears its fields, or returns null.
ClearedRecord* FUN_14086a7e0()
{
    ClearedRecord* record = FUN_14087aef0();
    ClearedRecord* result = 0;
    if (record) {
        record->unk00 = 0;
        record->unk28 = 0;
        record->unk48 = 0;
        record->unk50 = 0;
        record->unk58 = 0;
        record->unk60 = 0;
        result = record;
    }
    return result;
}
}   // namespace f4m_14086a7e0

// @f4 0x14086a820
namespace f4m_14086a820 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14086a820(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14086a820

// @f4 0x14086a870
namespace f4m_14086a870 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14086a870(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14086a870

// @f4 0x14086a8e0
namespace f4m_14086a8e0 {
// src: reasoned name. A freshly made record: the fields its constructor clears.
struct ClearedRecord {
    void* unk00;          // 00
    char unk08[0x20];     // 08
    void* unk28;          // 28
    char unk30[0x18];     // 30
    void* unk48;          // 48
    void* unk50;          // 50
    void* unk58;          // 58
    void* unk60;          // 60
};

ClearedRecord* FUN_14087aef0();  // allocates a record

// src: reasoned name (one instance of a factory). Allocates a record and clears its fields, or returns null.
ClearedRecord* FUN_14086a8e0()
{
    ClearedRecord* record = FUN_14087aef0();
    ClearedRecord* result = 0;
    if (record) {
        record->unk00 = 0;
        record->unk28 = 0;
        record->unk48 = 0;
        record->unk50 = 0;
        record->unk58 = 0;
        record->unk60 = 0;
        result = record;
    }
    return result;
}
}   // namespace f4m_14086a8e0

// @f4 0x14086a920
namespace f4m_14086a920 {
struct CombatBehaviorStack;

// Where an object lives: its stack and the byte offset on it.
struct StackLocation
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackLocation FUN_14086a920(uint32_t size);
};

void FUN_14086c050(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes (rounded up to four) on top of the stack and returns where they start.
StackLocation CombatBehaviorStack::FUN_14086a920(uint32_t size)
{
    uint32_t newTop = top + ((size + 3) & ~3);
    FUN_14086c050(this, newTop);
    StackLocation location;
    location.stack = this;
    location.offset = top;
    top = newTop;
    return location;
}
}   // namespace f4m_14086a920

// @f4 0x14086a9b0
namespace f4m_14086a9b0 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class CombatBlackboard {
public:
  char sharedData[0x48];
  unsigned flags;
};
class CombatController {
public:
  char controllerState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData[0x328 - 0x30];
  CombatController *pCombatController;
};
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
extern bool FUN_140023740(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  inline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->Release();
    }
  }
  inline ActorRef(ActorHandle h) : held(0) {
    FUN_140023740(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  inline AcquirePartnerLock(ActorHandle attacker, ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() throw() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  void Release() throw();
};

extern void FUN_1408631e0(AcquirePartnerLock *) throw();
inline void AcquirePartnerLock::Release() throw() { FUN_1408631e0(this); }

class CombatPath : public NiRefObject {
public:
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];

protected:
  void SetState(STATE) throw();
};
class CombatCoveredPath : public CombatPath {
protected:
  char coveredPathState[0x78 - 0x40];
  void Repath() throw();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool FUN_1409b4050(Actor &, CombatMovementRequest *) throw();
extern unsigned DAT_145a5c828;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size ? static_cast<ActorHandle *>(PartnerArray.data)[0]
                             : DAT_1438cce04;
  }

protected:
  bool StartQueuedPath() throw();
  void ClearCurrentPartner() throw();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086a9b0
void CombatSharedPathT<CombatCoveredPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          FUN_1409b4050(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->pCombatBlackboard->flags |= DAT_145a5c828;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          old->DecRefCount();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
    partnerLock.Release();
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace f4m_14086a9b0

// @f4 0x14086aef0
namespace f4m_14086aef0 {
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t FUN_141b12cf0();  // the position
    bool FUN_14086aef0();
};

// Whether the position is valid.
bool PositionedValue::FUN_14086aef0()
{
    return FUN_141b12cf0() < 0x7fffffff;
}
}   // namespace f4m_14086aef0
