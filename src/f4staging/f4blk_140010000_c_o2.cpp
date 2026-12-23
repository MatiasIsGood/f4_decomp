// src/f4staging/f4blk_140010000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x14001c000
namespace f4m_14001c000 {

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct RangeFollowerInfo
{
    float fExpiration;
    unsigned int iGroup;
};

extern void* DAT_1458ceb20;
RangeFollowerInfo* FUN_14001a300(void*, const ActorHandle&);

struct FollowerGroupLess
{
    bool operator()(ActorHandle a, ActorHandle b) const
    {
        ActorHandle tmp = a;
        RangeFollowerInfo* infoA = FUN_14001a300(DAT_1458ceb20, tmp);
        tmp = b;
        RangeFollowerInfo* infoB = FUN_14001a300(DAT_1458ceb20, tmp);
        unsigned int ga = infoA ? infoA->iGroup : -1;
        unsigned int gb = infoB ? infoB->iGroup : -1;
        return ga > gb;
    }
};

template <class T>
inline void Swap(T& a, T& b)
{
    unsigned int ta = a.iBits, tb = b.iBits;
    b.iBits = ta;
    a.iBits = tb;
}

unsigned int FUN_14001c000(BSTArray<ActorHandle, BSTArrayHeapAllocator>& arArray, const FollowerGroupLess& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    unsigned int j = aiHighIndex;
    const ActorHandle& pivot = ((ActorHandle*)arArray.data)[aiLowIndex];
    while (i < j)
    {
        while (i < j && arFunctor(((ActorHandle*)arArray.data)[j], pivot))
        {
            --j;
        }
        while (i < j)
        {
            if (arFunctor(((ActorHandle*)arArray.data)[i], pivot))
            {
                Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[i]);
                break;
            }
            ++i;
        }
    }
    Swap(((ActorHandle*)arArray.data)[j], ((ActorHandle*)arArray.data)[aiLowIndex]);
    return j;
}
}   // namespace f4m_14001c000

// @f4 0x14001c170
namespace f4m_14001c170 {
// Sorts the items from first to last of an array with a comparison: partitions the range around a pivot and
// sorts both sides.


class Comparison;

// A BSTArray; a private stand-in until include/ has the BSTArray template.
class SortedArray
{
public:
    uint32_t FUN_14001c000(Comparison& compare, uint32_t first, uint32_t last);  // partitions, returns the pivot
    void FUN_14001c170(Comparison& compare, uint32_t first, uint32_t last);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

void SortedArray::FUN_14001c170(Comparison& compare, uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = FUN_14001c000(compare, first, last);
        if (pivot != 0)
            FUN_14001c170(compare, first, pivot - 1);
        if (pivot < items.size - 1)
            FUN_14001c170(compare, pivot + 1, last);
    }
}
}   // namespace f4m_14001c170

// @f4 0x14001c250
namespace f4m_14001c250 {
extern "C" void FUN_141b107a0(int*, int, int);

int FUN_14001c250(int* self, int a)
{
    int result;
    FUN_141b107a0(&result, *self, a);
    return result;
}
}   // namespace f4m_14001c250

// @f4 0x14001c270
namespace f4m_14001c270 {
extern "C" void FUN_141b107a0(int*, int, int);

int FUN_14001c270(int* self, int a, int unused)
{
    int result;
    FUN_141b107a0(&result, *self, a);
    return result;
}
}   // namespace f4m_14001c270

// @f4 0x14001c290
namespace f4m_14001c290 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

// Lets the ray cross every edge.  src: modding community (Buffout 4 PDB)
struct NullEdgeTraversalFunctor {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE) { return true; }
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            if (!matchEdge(current, next)) {
                success = false;
                break;
            }
            success = canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, NullEdgeTraversalFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, NullEdgeTraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_14001c290

// @f4 0x14001c700
namespace f4m_14001c700 {
extern "C" void FUN_14001c7c0(void*, void*, void*, bool);
extern "C" void FUN_141b137e0(void*, void*);

struct Node { char pad[0x40]; Node* next; };
struct S { uint32_t f0; char pad4[0xc]; Node* list; };

void FUN_14001c700(S* self, void* a, bool flag)
{
    FUN_14001c7c0(self, (char*)self + 8, a, flag);
    if (flag && self->list) {
        Node* p = self->list;
        do {
            Node* old = p;
            p = p->next;
            FUN_141b137e0(self, old);
        } while (p);
    }
    self->f0 = 0;
}
}   // namespace f4m_14001c700

// @f4 0x14001c7c0
namespace f4m_14001c7c0 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b137e0(void*, void*);

struct P {
    char pad[0x40];
    char arr[0x28];
    uint32_t count;
};
struct M {
    char pad[4];
    uint32_t f4;
    char pad2[8];
    P* list;
};

void FUN_14001c7c0(M* self, P** slot, void* arg3, bool flag)
{
    P* p = *slot;
    if (p) {
        uint32_t n = p->count;
        if (n) {
            P** a = (P**)((char*)p + 0x40);
            char* q = (char*)p;
            do {
                FUN_14001c7c0(self, a, arg3, flag);
                FUN_141b41e60(q);
                q += 0x10;
                a++;
            } while (--n);
            FUN_14001c7c0(self, a, arg3, flag);
        }
        if (flag) {
            FUN_141b137e0(self, p);
            self->f4 -= 4;
        } else {
            *(P**)((char*)p + 0x40) = self->list;
            p->count = 0;
            self->list = p;
        }
    }
    *slot = 0;
}
}   // namespace f4m_14001c7c0

// @f4 0x14001c8a0
namespace f4m_14001c8a0 {
extern "C" int FUN_14001bab0(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_14001c8a0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_14001c8a0 {
    uint32_t* ptr;
    UInt32EndIter_14001c8a0(const UInt32Array_14001c8a0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_14001c8a0() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: PC_PDB_2019 0x14001c8a0
void UInt32Array_14001c8a0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_14001c8a0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_14001bab0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14001c8a0

// @f4 0x14001ca10
namespace f4m_14001ca10 {
struct ScatterTableEntry14001ca10
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry14001ca10* next;
};

struct ScatterTable14001ca10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14001ca10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14001ca10(ScatterTable14001ca10* table, ScatterTableEntry14001ca10* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14001ca10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14001ca10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14001ca10* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14001ca10

// @f4 0x14001cb30
namespace f4m_14001cb30 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSNavmeshWaypoint {
    NiPoint3 position;
    unsigned short triangleIndex;
    unsigned flags;
};

class BGSProcedureRangeExecState {
public:
    struct WaypointRecord {
        float score, evaluationTime;
        BSNavmeshWaypoint waypoint;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x14001cb30
void BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::ConstructItems<const BGSProcedureRangeExecState::WaypointRecord&>(
    unsigned aiStartIndex, unsigned aiCount, const BGSProcedureRangeExecState::WaypointRecord& aP0)
{
    BGSProcedureRangeExecState::WaypointRecord* next = static_cast<BGSProcedureRangeExecState::WaypointRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSProcedureRangeExecState::WaypointRecord(aP0);
}
}   // namespace f4m_14001cb30

// @f4 0x14001ccf0
namespace f4m_14001ccf0 {
// A 0x48-byte element with an out-of-line copy constructor.
struct LargeElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

void FUN_1424cac90(LargeElement* element, const LargeElement* source);

struct ElementArray {
    LargeElement* data;
};

// Copy-constructs count elements from source starting at index.
void FUN_14001ccf0(ElementArray* array, uint32_t index, uint32_t count, const LargeElement* source) {
    LargeElement* element = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        LargeElement* slot = &element[i];
        if (slot) {
            FUN_1424cac90(slot, source);
        }
    }
}
}   // namespace f4m_14001ccf0

// @f4 0x14001cd50
namespace f4m_14001cd50 {
struct WaypointRecordPoint
{
    WaypointRecordPoint& operator=(const WaypointRecordPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        uint32_t unk00;
        uint32_t unk04;
        WaypointRecordPoint kPoint;
        uint16_t unk14;
        uint32_t unk18;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14001cd50
template <>
template <>
bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSProcedureRangeExecState::WaypointRecord)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_14001cd50

// @f4 0x14001cef0
namespace f4m_14001cef0 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_14001cef0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, uint32_t start, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14001cef0

// @f4 0x14001cf40
namespace f4m_14001cf40 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14001cf40(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14001cf40

// @f4 0x14001cf90
namespace f4m_14001cf90 {
extern const float DAT_142c4b198;  // squared position tolerance

struct LocationPoint {
    float x, y, z;
    float DistanceSquared(const LocationPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

struct SearchLocation {
    LocationPoint point;
    unsigned short kind;
    unsigned int context;
};

struct ScoredLocation {
    float score, weight;
    SearchLocation position;
};

struct LocationEqual {
    bool operator()(const SearchLocation& lhs, const SearchLocation& rhs) const {
        if (lhs.kind == rhs.kind) {
            if (!(lhs.point.DistanceSquared(rhs.point) >= DAT_142c4b198))
                return true;
        }
        return false;
    }
};

struct LocationArray : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_14001cf90(const LocationArray* locations, const ScoredLocation& target,
                  unsigned start, const LocationEqual& equal) {
    int result = -1;
    for (unsigned i = start; i < locations->size && result == -1; ++i) {
        const ScoredLocation& entry = static_cast<const ScoredLocation*>(locations->data)[i];
        if (equal(entry.position, target.position))
            result = i;
    }
    return result;
}
}   // namespace f4m_14001cf90
