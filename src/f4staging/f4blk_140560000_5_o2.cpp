// src/f4staging/f4blk_140560000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstring>

// @f4 0x140565010
namespace f4m_140565010 {
// Each element is tested against two values carried by the caller's context.
int FUN_140565630(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140565010(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140565630(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140565010

// @f4 0x140565090
namespace f4m_140565090 {
// Each element is tested against two values carried by the caller's context.
int FUN_140565930(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140565090(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140565930(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140565090

// @f4 0x140565110
namespace f4m_140565110 {
// Each element is tested against two values carried by the caller's context.
int FUN_140565210(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140565110(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140565210(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140565110

// @f4 0x140565190
namespace f4m_140565190 {
// Each element is tested against two values carried by the caller's context.
int FUN_1405656e0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140565190(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1405656e0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140565190

// @f4 0x140565210
namespace f4m_140565210 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140565210(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140565210(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140565210

// @f4 0x1405652e0
namespace f4m_1405652e0 {
struct Node;

struct NodeArray {
    Node** data;
    uint64_t capacity;
    uint32_t size;

    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { Node** p = 0; if (size) p = data + size; return p; }
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodeArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t pad;

    int FUN_1405652e0(void* context, int** counter);
};

int Node::FUN_1405652e0(void* context, int** counter)
{
    if (ParentSlotA.size != 0) {
        int result = 1;
        Node** it = ParentSlotA.begin();
        Node** last = ParentSlotA.end();
        while (it != last) {
            result = (*it)->FUN_1405652e0(context, counter);
            if (result != 1)
                break;
            ++it;
        }
        return result;
    }
    ++**counter;
    return 1;
}
}   // namespace f4m_1405652e0

// @f4 0x140565380
namespace f4m_140565380 {
// An empty tag object.
struct Tag140565380 {
};
void FUN_1405653a0(void* a, const Tag140565380& tag, void* b);

void FUN_140565380(void* a, void* b)
{
    FUN_1405653a0(a, Tag140565380(), b);
}
}   // namespace f4m_140565380

// @f4 0x1405653a0
namespace f4m_1405653a0 {
struct Node;
struct NodeArray
{
    Node** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool Empty() const { return count == 0; }
    Node** Begin() const
    {
        Node** iterator = 0;
        if (count)
            iterator = entries;
        return iterator;
    }
    Node** End() const
    {
        Node** iterator = 0;
        if (count)
            iterator = entries + count;
        return iterator;
    }
};

struct Node
{
    uint8_t nodeState[0x20];
    NodeArray children;
};

struct Selection
{
    Node** selected;
    uint32_t* remaining;
};

struct TraversalFilter;

uint32_t FUN_1405653a0(Node* node, TraversalFilter* filter, Selection* selection)
{
    uint32_t result = 0;
    if (!node->children.Empty())
    {
        result = 1;
        Node** current = node->children.Begin();
        Node** end = node->children.End();
        for (; current != end; ++current)
        {
            const uint32_t childResult = FUN_1405653a0(*current, filter, selection);
            result = childResult;
            if (childResult != 1)
                break;
        }
        return result;
    }
    else
    {
        if ((*selection->remaining)-- != 0)
            node = 0;
        *selection->selected = node;
        result = *selection->selected == 0 ? 1 : 0;
    }
    return result;
}
}   // namespace f4m_1405653a0

// @f4 0x140565460
namespace f4m_140565460 {
struct BGSEquipSlot;
enum VisitResult { Stop, Continue };
struct CountSlot {
    unsigned int& count;
    const BGSEquipSlot* const& target;
    VisitResult operator()(const BGSEquipSlot* slot) const {
        ++count;
        return slot == target ? Stop : Continue;
    }
};
struct AlwaysVisit { bool operator()(const BGSEquipSlot*) const { return true; } };
struct Slots : BSTArrayHeapAllocator, BSTArrayBase {
    BGSEquipSlot* const* begin() const {
        BGSEquipSlot* const* first = 0;
        if (size) first = static_cast<BGSEquipSlot**>(data);
        return first;
    }
    BGSEquipSlot* const* end() const {
        BGSEquipSlot* const* last = 0;
        if (size) last = static_cast<BGSEquipSlot**>(data) + size;
        return last;
    }
};
struct BGSEquipSlot {
    char formData[0x20];
    Slots parents;
    VisitResult FUN_140565630(const AlwaysVisit&, const CountSlot&) const;
    VisitResult FUN_140565460(const CountSlot&) const;
};
VisitResult BGSEquipSlot::FUN_140565460(const CountSlot& visitor) const {
    AlwaysVisit accept = {};
    VisitResult result = Stop;
    if (parents.size) {
        VisitResult status = Continue;
        for (BGSEquipSlot* slot : parents) {
            status = slot->FUN_140565630(accept, visitor);
            if (status != Continue)
                break;
        }
        return status;
    } else {
        result = visitor(this);
    }
    return result;
}
}   // namespace f4m_140565460

// @f4 0x140565510
namespace f4m_140565510 {
// addr: 0x140565510
// src: reasoned PC_PDB_2019 0x140565510 BGSEquipSlot::ForEachBaseSlot

enum ForEachResult_140565510 : int
{
    kStop_140565510 = 0,
    kContinue_140565510 = 1
};

struct EquipSlot_140565510;

struct SlotArray_140565510
{
    EquipSlot_140565510** pData;
    uint32_t uiCapacity;
    uint32_t unk0C;
    uint32_t uiSize;
    uint32_t unk14;
};

struct EquipSlot_140565510
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    SlotArray_140565510 ParentSlotA;
    uint32_t uiFlags;
    void* pConditionActorValue;
};

struct Functor_140565510
{
    bool bFlag;
};

ForEachResult_140565510 FUN_1405656e0(EquipSlot_140565510* apSlot, Functor_140565510* apFunctor1, void const* apFunctor2);

ForEachResult_140565510 FUN_140565510(EquipSlot_140565510 const* apThis, void const* apFunctor)
{
    Functor_140565510 kFunctor = {};
    if (apThis->ParentSlotA.uiSize != 0)
    {
        const SlotArray_140565510* pArray = &apThis->ParentSlotA;
        ForEachResult_140565510 eResult = kContinue_140565510;
        EquipSlot_140565510* const* pBegin = 0;
        if (pArray->uiSize)
            pBegin = pArray->pData;
        EquipSlot_140565510* const* pIter = pBegin;
        EquipSlot_140565510* const* pLast = 0;
        if (pArray->uiSize)
            pLast = pArray->pData + pArray->uiSize;
        EquipSlot_140565510* const* pEnd = pLast;
        for (; pIter != pEnd; ++pIter)
        {
            eResult = FUN_1405656e0(*pIter, &kFunctor, apFunctor);
            if (eResult != kContinue_140565510)
                break;
        }
        return eResult;
    }
    bool bFlag = (apThis->uiFlags >> 2) & 1;
    return (ForEachResult_140565510)!bFlag;
}
}   // namespace f4m_140565510

// @f4 0x1405655a0
namespace f4m_1405655a0 {
enum ForEachResult_140565510
{
    kStop_140565510 = 0,
    kContinue_140565510 = 1
};

struct EquipSlot_140565510;

struct SlotArray_140565510
{
    EquipSlot_140565510** pData;
    uint32_t uiCapacity;
    uint32_t unk0C;
    uint32_t uiSize;
    uint32_t unk14;
};

struct EquipSlot_140565510
{
    uint8_t pad00[0x20];
    SlotArray_140565510 ParentSlotA;
    uint32_t uiFlags;
    void* pConditionActorValue;
};

struct Functor_140565510
{
    bool bFlag;
};

ForEachResult_140565510 FUN_1405652e0(EquipSlot_140565510* apSlot, Functor_140565510* apFunctor, void const* apOuter);

ForEachResult_140565510 FUN_1405655a0(EquipSlot_140565510 const* apThis, void const* apFunctor)
{
    Functor_140565510 kFunctor = {};
    if (apThis->ParentSlotA.uiSize != 0)
    {
        const SlotArray_140565510* pArray = &apThis->ParentSlotA;
        ForEachResult_140565510 eResult = kContinue_140565510;
        EquipSlot_140565510* const* pBegin = 0;
        if (pArray->uiSize)
            pBegin = pArray->pData;
        EquipSlot_140565510* const* pIter = pBegin;
        EquipSlot_140565510* const* pLast = 0;
        if (pArray->uiSize)
            pLast = pArray->pData + pArray->uiSize;
        EquipSlot_140565510* const* pEnd = pLast;
        for (; pIter != pEnd; ++pIter)
        {
            eResult = FUN_1405652e0(*pIter, &kFunctor, apFunctor);
            if (eResult != kContinue_140565510)
                break;
        }
        return eResult;
    }
    uint32_t* pIndex = *(uint32_t**)apFunctor;
    ++*pIndex;
    return kContinue_140565510;
}
}   // namespace f4m_1405655a0

// @f4 0x140565630
namespace f4m_140565630 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSEquipSlot;

struct CheckSlotFunctor
{
    bool operator()(const BGSEquipSlot*) const
    {
        return true;
    }
};

struct CountBaseSlotFunctor
{
    uint32_t& uiCount;
    const BGSEquipSlot* const& pTargetSlot;

    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        ++uiCount;
        return (apSlot != pTargetSlot) ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class ParentSlotArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BGSEquipSlot* const* begin() const
    {
        BGSEquipSlot* const* p = 0;
        if (this->size)
        {
            p = static_cast<BGSEquipSlot* const*>(this->data);
        }
        return p;
    }

    BGSEquipSlot* const* end() const
    {
        BGSEquipSlot* const* p = 0;
        if (this->size)
        {
            p = static_cast<BGSEquipSlot* const*>(this->data) + this->size;
        }
        return p;
    }
};

class BGSEquipSlot
{
public:
    BSContainer::ForEachResult ForEachBaseSlot(const CheckSlotFunctor& arCheckSlotFunctor, const CountBaseSlotFunctor& arFunctor) const;

    uint8_t kTESFormData[0x20];
    ParentSlotArray ParentSlotA;
};

// src: PC_PDB_2019 0x140565630
BSContainer::ForEachResult BGSEquipSlot::ForEachBaseSlot(const CheckSlotFunctor& arCheckSlotFunctor, const CountBaseSlotFunctor& arFunctor) const
{
    if (ParentSlotA.size != 0)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        BGSEquipSlot* const* it = ParentSlotA.begin();
        BGSEquipSlot* const* last = ParentSlotA.end();
        for (; it != last; ++it)
        {
            if (arCheckSlotFunctor(*it))
            {
                eResult = (*it)->ForEachBaseSlot(arCheckSlotFunctor, arFunctor);
                if (eResult != BSContainer::kContinue)
                {
                    break;
                }
            }
        }
        return eResult;
    }

    return arFunctor(this);
}
}   // namespace f4m_140565630

// @f4 0x1405656e0
namespace f4m_1405656e0 {
struct Node_1405656e0;

struct NodeArray_1405656e0
{
    Node_1405656e0** data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    bool empty() const { return size == 0; }
    Node_1405656e0** begin() { return size == 0 ? 0 : data; }
    Node_1405656e0** end() { return size == 0 ? 0 : data + size; }
};

struct Node_1405656e0
{
    char pad00[0x20];
    NodeArray_1405656e0 children;   // 0x20
    uint32_t flags;                 // 0x38

    bool IsFlag4() const { return (flags >> 2) & 1; }
};

// A leaf passes unless it has flag 4; an inner node passes when every child passes (stops at the first other result).
int FUN_1405656e0(Node_1405656e0* node, void* first, void* second)
{
    if (!node->children.empty())
    {
        int result = 1;
        Node_1405656e0** it = node->children.begin();
        Node_1405656e0** last = node->children.end();
        for (; it != last; ++it)
        {
            result = FUN_1405656e0(*it, first, second);
            if (result != 1)
                break;
        }
        return result;
    }
    return !node->IsFlag4();
}
}   // namespace f4m_1405656e0

// @f4 0x140565780
namespace f4m_140565780 {
struct GeometryEntry;
struct GeometryVisitor;

struct GeometryArray
{
    GeometryEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    GeometryEntry** GetIterator(uint32_t index, uint32_t length) const
    {
        GeometryEntry** position = 0;
        if (length)
        {
            position = entries + index;
        }
        return position;
    }
};

struct GeometryGroups
{
    void FUN_140565780(int32_t group, GeometryVisitor* visitor);

    const GeometryArray& GetGroup(int32_t group) const
    {
        const size_t groupArrayOffset = 0x68;
        const uint8_t* storage = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<const GeometryArray*>(storage + groupArrayOffset)[group];
    }
};

int32_t FUN_140564860(GeometryVisitor* visitor, GeometryEntry* entry);

void GeometryGroups::FUN_140565780(int32_t group, GeometryVisitor* visitor)
{
    const GeometryArray& entries = GetGroup(group);
    const uint32_t count = entries.count;
    GeometryEntry** position = entries.GetIterator(0, count);
    GeometryEntry** end = entries.GetIterator(count, count);
    for (; position != end; ++position)
    {
        GeometryEntry* entry = *position;
        if (entry && FUN_140564860(visitor, entry) == 0)
        {
            break;
        }
    }
}
}   // namespace f4m_140565780

// @f4 0x1405657f0
namespace f4m_1405657f0 {
struct SceneElement;

struct ChildArray
{
    SceneElement** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneElement** At(bool end) const
    {
        SceneElement** iterator = 0;
        if (count)
            iterator = entries + (end ? count : 0);
        return iterator;
    }
};

struct SceneElement
{
    uint8_t nodeState[0x20];
    ChildArray children;
    uint8_t flags;
};

struct CountLeaves
{
    uint32_t* count;
};

enum VisitResult
{
    kContinue = 1
};

VisitResult FUN_140565890(SceneElement* element, bool& traversalState, CountLeaves& visitor);

VisitResult FUN_1405657f0(SceneElement* element, CountLeaves& visitor)
{
    bool traversalState;
    memset(&traversalState, 0, sizeof(traversalState));
    if (element->children.count && !(element->flags & 1))
    {
        VisitResult result = kContinue;
        SceneElement** current = element->children.At(false);
        SceneElement** end = element->children.At(true);
        for (; current != end; ++current)
        {
            VisitResult childResult = FUN_140565890(*current, traversalState, visitor);
            result = childResult;
            if (childResult != kContinue)
                break;
        }
        return result;
    }
    ++*visitor.count;
    return kContinue;
}
}   // namespace f4m_1405657f0

// @f4 0x140565890
namespace f4m_140565890 {
struct Node;

struct NodeArray {
    Node** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Node** begin() { return size == 0 ? 0 : data; }
    Node** end() { Node** p = 0; if (size) p = data + size; return p; }
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodeArray children;
    uint8_t flags;

    int FUN_140565890(void* context, int** counter);
};

int Node::FUN_140565890(void* context, int** counter)
{
    if (children.size == 0 || (flags & 1)) {
        ++**counter;
        return 1;
    }
    int result = 1;
    Node** it = children.begin();
    Node** last = children.end();
    while (it != last) {
        result = (*it)->FUN_140565890(context, counter);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140565890

// @f4 0x140565930
namespace f4m_140565930 {
// family_gen fg1: instantiated from verified 0x1405659f0 for the PDB-family member 0x140565930; positional 0; names aligned; plain

struct Node;

// One node's child list: the engine's dynamic array of pointers, kept as the
// shared allocator and count members so the layout is the game's.
struct NodeArray {
    BSTArrayHeapAllocator allocator;   // +0x00: data, capacity
    BSTArrayBase base;                 // +0x10: size

    Node** begin() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data); }
    Node** end() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data) + base.size; }
};

struct Node {
    uint8_t unk_00[0x20];
    NodeArray children;   // +0x20
    uint8_t flags;        // +0x38
};

// State carried down the walk: the output node and remaining count.
struct WalkState {
    Node** ppFirst;       // +0x00
    uint32_t* pCount;     // +0x08
};

// Walks the node and, depth first, every child under it.
uint32_t FUN_140565930(Node* node, void* request, WalkState* state)
{
    if (node->children.base.size != 0 && (node->flags & 1) == 0) {
        uint32_t result = 1;
        for (Node* child : node->children) {
            result = FUN_140565930(child, request, state);
            if (result != 1)
                break;
        }
        return result;
    }

    if ((*state->pCount)-- != 0)
        node = 0;

    *state->ppFirst = node;
    return *state->ppFirst == 0;
}
}   // namespace f4m_140565930

// @f4 0x1405659f0
namespace f4m_1405659f0 {
struct Node;

// One node's child list: the engine's dynamic array of pointers, kept as the
// shared allocator and count members so the layout is the game's.
struct NodeArray {
    BSTArrayHeapAllocator allocator;   // +0x00: data, capacity
    BSTArrayBase base;                 // +0x10: size

    Node** begin() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data); }
    Node** end() const { return base.size == 0 ? 0 : static_cast<Node**>(allocator.data) + base.size; }
};

struct Node {
    uint8_t unk_00[0x20];
    NodeArray children;   // +0x20
    uint8_t flags;        // +0x38
};

// State carried down the walk: nodes visited so far, and the node the walk
// started from.
struct WalkState {
    uint32_t* pCount;     // +0x00
    Node** ppFirst;       // +0x08
};

// Walks the node and, depth first, every child under it.  Returns 1 when the
// whole subtree accepted the request, otherwise the first status that did not.
uint32_t FUN_1405659f0(Node* node, void* request, WalkState* state)
{
    if (node->children.base.size != 0 && (node->flags & 1) == 0) {
        uint32_t result = 1;
        for (Node* child : node->children) {
            result = FUN_1405659f0(child, request, state);
            if (result != 1)
                break;
        }
        return result;
    }
    ++*state->pCount;
    return node != *state->ppFirst;
}
}   // namespace f4m_1405659f0

// @f4 0x140565aa0
namespace f4m_140565aa0 {
// An empty tag object.
struct Tag140565aa0 {
};
void FUN_140565930(void* a, const Tag140565aa0& tag, void* b);

void FUN_140565aa0(void* a, void* b)
{
    FUN_140565930(a, Tag140565aa0(), b);
}
}   // namespace f4m_140565aa0

// @f4 0x140565ac0
namespace f4m_140565ac0 {
// An empty tag object.
struct Tag140565ac0 {
};
void FUN_1405659f0(void* a, const Tag140565ac0& tag, void* b);

void FUN_140565ac0(void* a, void* b)
{
    FUN_1405659f0(a, Tag140565ac0(), b);
}
}   // namespace f4m_140565ac0

// @f4 0x140565ae0
namespace f4m_140565ae0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140565ae0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140565ae0

// @f4 0x140565b00
namespace f4m_140565b00 {
// The form factory built here.  src: RTTI (ConcreteFormFactory<BGSEquipSlot,0x3fc>)
struct FormFactory {
    void* vtable;   // +0x00
    void* form;     // +0x08
};

// ConcreteFormFactory<BGSEquipSlot,0x3fc> vtable.  src: RTTI
extern "C" void* DAT_142cb4738[];

void FUN_140151bd0(char kind, void* self);

// Builds the equip-slot form factory.  src: reasoned name
FormFactory* FUN_140565b00(FormFactory* self, void* form)
{
    self->form = form;
    self->vtable = DAT_142cb4738;
    FUN_140151bd0(0x7c, self);
    return self;
}
}   // namespace f4m_140565b00

// @f4 0x140565b70
namespace f4m_140565b70 {
struct BGSEquipSlot;  // BGSEquipSlot
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140565b70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSEquipSlotPtrArray::FUN_140565b70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140565b70

// @f4 0x140565bb0
namespace f4m_140565bb0 {
class TESForm;
class BGSEquipSlot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSEquipSlot, 124>::~ConcreteFormFactory()
{
    FUN_140151c30(124);
    FUN_140151af0(this);
}
}   // namespace f4m_140565bb0

// @f4 0x140565ca0
namespace f4m_140565ca0 {
// ConcreteFormFactory<BGSEquipSlot, 124>'s scalar deleting destructor: unregisters the factory for its form type,
// runs the IFormFactory destructor and frees the object on the engine heap when asked.
// src: RTTI (??_7?$ConcreteFormFactory@VBGSEquipSlot@@$0HM@@@6B@)

enum ENUM_FORM_ID {};

class BGSEquipSlot;

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void FUN_141b0f450(void* heap, int32_t* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);
void FUN_140151c30(uint8_t formType);   // clears the factory slot of a form type
class IFormFactory;
void FUN_140151af0(IFormFactory* factory);   // IFormFactory's destructor

class IFormFactory {
public:
    virtual void* Create();
};

template <class T, ENUM_FORM_ID FORM_ID>
class ConcreteFormFactory : public IFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(static_cast<uint8_t>(FORM_ID));
        FUN_140151af0(this);
    }

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, false);
    }
};

template class ConcreteFormFactory<BGSEquipSlot, static_cast<ENUM_FORM_ID>(124)>;
}   // namespace f4m_140565ca0

// @f4 0x140565d10
namespace f4m_140565d10 {
class BGSEquipSlot;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1405639f0(BGSEquipSlot* slot);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BGSEquipSlot* FUN_140565d10(BGSEquipSlot* slot, uint32_t deletionFlags)
{
    FUN_1405639f0(slot);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, slot, false);
    }
    return slot;
}
}   // namespace f4m_140565d10

// @f4 0x140565d70
namespace f4m_140565d70 {
struct BGSEquipSlot;  // BGSEquipSlot

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSEquipSlotPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140565d70

// @f4 0x140565e50
namespace f4m_140565e50 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSEquipSlot;

const ENUM_FORM_ID kEQUP = static_cast<ENUM_FORM_ID>(0x7C);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSEquipSlot, kEQUP>*)
{
    return kEQUP;
}
}   // namespace f4m_140565e50

// @f4 0x140565e60
namespace f4m_140565e60 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140565e60(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140565e60

// @f4 0x140565e70
namespace f4m_140565e70 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSEquipSlot;

const OBJECT_CATEGORY_TYPE kBGSEquipSlotObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSEquipSlot, static_cast<ENUM_FORM_ID>(0x7C),
    static_cast<OBJECT_TYPE>(81), kBGSEquipSlotObjectCategory> BGSEquipSlotObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSEquipSlotObjectFactory*)
{
    return kBGSEquipSlotObjectCategory;
}
}   // namespace f4m_140565e70

// @f4 0x140565e80
namespace f4m_140565e80 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140565e80(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140565e80

// @f4 0x140565e90
namespace f4m_140565e90 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSEquipSlot;

const OBJECT_TYPE kBGSEquipSlotObjectType = static_cast<OBJECT_TYPE>(81);
typedef ConcreteObjectFormFactory<
    BGSEquipSlot, static_cast<ENUM_FORM_ID>(0x7C),
    kBGSEquipSlotObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSEquipSlotObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSEquipSlotObjectFactory*)
{
    return kBGSEquipSlotObjectType;
}
}   // namespace f4m_140565e90

// @f4 0x140565ea0
namespace f4m_140565ea0 {
struct BGSEquipSlot;  // BGSEquipSlot

// BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>
struct BGSEquipSlotPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSEquipSlotPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSEquipSlot*));
}
}   // namespace f4m_140565ea0

// @f4 0x140565ee0
namespace f4m_140565ee0 {
void FUN_140565ee0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140565ee0

// @f4 0x140565f60
namespace f4m_140565f60 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140565f60 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140565f60(PointerArray_140565f60* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140565f60
