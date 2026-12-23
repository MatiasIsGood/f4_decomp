// src/f4staging/f4blk_140290000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140298090
namespace f4m_140298090 {
struct NiPoint2 {
    float x;
    float y;
};

class TESRegionPoint {
public:
    static bool LineSegmentsIntersect(const TESRegionPoint* apP1, const TESRegionPoint* apP2,
                                      const TESRegionPoint* apP3, const TESRegionPoint* apP4);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    bool Validate(bool abMinPointsTest) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    uint32_t iDistanceInsideAtMax;
    uint32_t iCount;
};

// src: PC_PDB_2019 0x140298090
bool TESRegionPointList::Validate(bool abMinPointsTest) const {
    if (abMinPointsTest && iCount < 3) {
        goto fail;
    }

    if (iCount >= 4) {
        const BSSimpleList<TESRegionPoint*>* pNode1 = this;
        const BSSimpleList<TESRegionPoint*>* pNode2 = m_pkNext;
        while (pNode2) {
            const BSSimpleList<TESRegionPoint*>* pNode3 = pNode2->m_pkNext;
            if (!pNode3) {
                break;
            }
            const BSSimpleList<TESRegionPoint*>* pNode4 = pNode3->m_pkNext;
            bool bDone = false;
            do {
                if (!pNode4) {
                    if (pNode1 != this) {
                        pNode4 = this;
                        bDone = true;
                    } else {
                        bDone = true;
                    }
                }
                if (pNode1 && pNode2 && pNode3 && pNode4) {
                    if (TESRegionPoint::LineSegmentsIntersect(pNode1->m_item, pNode2->m_item, pNode3->m_item, pNode4->m_item)) {
                        goto fail;
                    }
                }
                pNode3 = pNode4;
                if (pNode4) {
                    pNode4 = pNode4->m_pkNext;
                }
            } while (!bDone);
            pNode1 = pNode2;
            pNode2 = pNode2->m_pkNext;
        }
    }

    return true;
fail:
    return false;
}
}   // namespace f4m_140298090

// @f4 0x140298160
namespace f4m_140298160 {
class NiPoint2
{
public:
    float x;
    float y;
};

class TESRegionPoint
{
public:
    static bool PointLiesOnLine(const TESRegionPoint* apLineStart, const TESRegionPoint* apLineEnd, const TESRegionPoint* apPoint, float afDelta);

    NiPoint2 Point;
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140298160
bool TESRegionPointList::CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const
{
    const BSSimpleList<TESRegionPoint*>* pIter = this;
    if (!apPoint || !(afDelta >= 0.0f) || Find(const_cast<TESRegionPoint*>(apPoint), afDelta))
        return false;
    while (pIter && pIter->m_item)
    {
        const BSSimpleList<TESRegionPoint*>* pNext = pIter->m_pkNext;
        if (pNext && pNext->m_item)
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, pIter->m_pkNext->m_item, apPoint, afDelta))
                return true;
        }
        else
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, m_item, apPoint, afDelta))
                return true;
        }
        pIter = pIter->m_pkNext;
    }
    return false;
}
}   // namespace f4m_140298160

// @f4 0x140298200
namespace f4m_140298200 {
// addr: 0x140298200
// src: public PC_PDB_2019 0x140298200

struct TESRegionPoint;

bool FUN_140296c50(const TESRegionPoint* p1, const TESRegionPoint* p2,
                   const TESRegionPoint* p3, const TESRegionPoint* p4);

typedef BSSimpleList<TESRegionPoint*> PointNode;

class TESRegionPointList : public PointNode
{
public:
    bool SelfIntersects(bool abClosePolygon) const;

private:
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    float Minimums[2];
    float Maximums[2];
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

bool TESRegionPointList::SelfIntersects(bool abClosePolygon) const
{
    if (iCount < 4)
        return false;

    PointNode* next = m_pkNext;
    PointNode* first = (PointNode*)this;

    while (next != nullptr)
    {
        PointNode* second = next->m_pkNext;
        if (second == nullptr)
            break;

        PointNode* third = second->m_pkNext;
        bool wrapped = false;

        do
        {
            if (third == nullptr)
            {
                if (abClosePolygon && first != (PointNode*)this)
                {
                    third = (PointNode*)this;
                    wrapped = true;
                }
                else
                {
                    wrapped = true;
                }
            }

            if (first != nullptr && second != nullptr && third != nullptr &&
                FUN_140296c50(first->m_item, next->m_item, second->m_item, third->m_item))
                return true;

            second = third;
            if (third != nullptr)
                third = third->m_pkNext;
        } while (!wrapped);

        first = next;
        next = next->m_pkNext;
    }

    return false;
}
}   // namespace f4m_140298200

// @f4 0x140298800
namespace f4m_140298800 {
class NiPoint2 {
public:
    float x, y;
};

class TESRegionPoint {
public:
    NiPoint2 position;

    static bool LineSegmentsIntersect(const TESRegionPoint* start, const TESRegionPoint* end,
        const TESRegionPoint* edgeStart, const TESRegionPoint* edgeEnd);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    bool SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const;

private:
    struct CachedScale;
    CachedScale* cachedScale;
    bool ownsPoints;
    NiPoint2 min, max;
    unsigned int edgeFalloff;
    unsigned int pointCount;
};

// src: PC_PDB_2019 0x140298800
bool TESRegionPointList::SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const
{
    if (!start || !end || pointCount < 3)
        return false;

    const BSSimpleList<TESRegionPoint*>* node = this;
    do {
        const BSSimpleList<TESRegionPoint*>* next = node->m_pkNext;
        if (!next)
            next = this;
        if (TESRegionPoint::LineSegmentsIntersect(start, end, node->m_item, next->m_item))
            return true;
        node = next;
    } while (node != this);
    return false;
}
}   // namespace f4m_140298800

// @f4 0x1402989e0
namespace f4m_1402989e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402989e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402989e0

// @f4 0x140298a60
namespace f4m_140298a60 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140298a60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140298a60

// @f4 0x140298af0
namespace f4m_140298af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140298af0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140298af0

// @f4 0x140298b40
namespace f4m_140298b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140298b40(ManagedObject* const& object)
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
}   // namespace f4m_140298b40

// @f4 0x140298bc0
namespace f4m_140298bc0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140298bc0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140298bc0

// @f4 0x140298be0
namespace f4m_140298be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140298be0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140298be0

// @f4 0x140298c40
namespace f4m_140298c40 {
void FUN_140296780(void* apThis);

void* FUN_140298c40(void* apThis)
{
	FUN_140296780(apThis);
	return apThis;
}
}   // namespace f4m_140298c40

// @f4 0x140298c60
namespace f4m_140298c60 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140298c60(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140298c60(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140298c60

// @f4 0x140298d00
namespace f4m_140298d00 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140298fc0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140298d00 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls140298d00* FUN_140298d00(int flags);
};

Cls140298d00* Cls140298d00::FUN_140298d00(int flags)
{
    FUN_140298fc0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140298d00

// @f4 0x140298d60
namespace f4m_140298d60 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140298d60(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140298d60

// @f4 0x140298e00
namespace f4m_140298e00 {
// FUN_140298e00: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* FUN_140297a40();

bool FUN_140298e00()
{
    return FUN_140297a40() != 0;
}
}   // namespace f4m_140298e00

// @f4 0x140298e90
namespace f4m_140298e90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140298fc0(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140298e90(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140298fc0(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140298fc0(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140298e90

// @f4 0x140298fc0
namespace f4m_140298fc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

void FUN_140298fc0(ListNode* head, ReleaseNode releaseNode, void* context)
{
    while (head->next)
    {
        ListNode* following = head->next->next;
        head->next->next = 0;
        if (releaseNode)
        {
            releaseNode(head->next, context);
        }
        else
        {
            ListNode* node = head->next;
            if (node)
            {
                FUN_140298fc0(node, 0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
        }
        head->next = following;
    }
    head->value = 0;
}
}   // namespace f4m_140298fc0
