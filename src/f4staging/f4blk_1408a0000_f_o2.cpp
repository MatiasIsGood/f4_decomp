// src/f4staging/f4blk_1408a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1408af1e0
namespace f4m_1408af1e0 {
extern uint32_t DAT_145a5ce4c;
extern const char DAT_142d0eb70[];
extern uint32_t DAT_145a5ce48;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408af1e0()
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = FUN_14108a550(DAT_142d0eb70);
    }
    return DAT_145a5ce48;
}
}   // namespace f4m_1408af1e0

// @f4 0x1408af340
namespace f4m_1408af340 {
class IndexSource;

// src: reasoned name. One 0x30-byte entry of the table.
struct TableEntry30 {
    char unk[0x30];
};

// src: reasoned name. The table: its entries at +8.
struct EntryTable30 {
    void* unk00;            // 00
    TableEntry30* entries;  // 08
};

// src: reasoned name. A visitor holding the table (whose first word is also the index source).
struct TableVisitor30 {
    EntryTable30* table;  // 00
};

uint32_t FUN_1406f1d20(EntryTable30* table);  // the current index
void FUN_14248aa70(TableEntry30* entry);      // handles the entry

// src: reasoned name (one instance of a visitor template). Handles the table's current entry; asks for the next.
uint32_t FUN_1408af340(TableVisitor30* visitor)
{
    uint32_t index = FUN_1406f1d20(visitor->table);
    FUN_14248aa70(&visitor->table->entries[index]);
    return 1;
}
}   // namespace f4m_1408af340

// @f4 0x1408af4f0
namespace f4m_1408af4f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408af4f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408af4f0

// @f4 0x1408af570
namespace f4m_1408af570 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408af570(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408af570

// @f4 0x1408af600
namespace f4m_1408af600 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408af600(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408af600

// @f4 0x1408af620
namespace f4m_1408af620 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1408af620(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408af620

// @f4 0x1408af670
namespace f4m_1408af670 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408af670(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408af670

// @f4 0x1408af6c0
namespace f4m_1408af6c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408af6c0(ManagedObject* const& object)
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
}   // namespace f4m_1408af6c0

// @f4 0x1408af750
namespace f4m_1408af750 {
struct BSNavmesh;
struct BSNavmeshVertex;
struct BSNavmeshTriangle;

// Element block of a BSTArray: only the data pointer is read here.
template <class T>
struct NavmeshArray
{
    T* pBuffer;       // 0x00
    char allocator[0x10];
};

// src: PDB 1.10.155 (layout of the 1.10.163 build)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];     // 0x00
    unsigned short Triangles[3];    // 0x06
    float fHeight;                  // 0x0C
    unsigned int TriangleFlags;     // 0x10
    unsigned char ucTraversalFlags; // 0x14
};

// src: PDB 1.10.155 (Vertices at 0x10, Triangles at 0x28)
struct BSNavmesh
{
    void* pVtbl;                               // 0x00
    unsigned int uiRefCount;                   // 0x08
    unsigned int uiUnused0C;                   // 0x0C
    NavmeshArray<BSNavmeshVertex> Vertices;    // 0x10
    NavmeshArray<BSNavmeshTriangle> Triangles; // 0x28
};

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location; // 0x10
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

// The handles and output slots the ray cast functor works with.  src: reasoned
struct BSNavmeshEdgeSearchContext
{
    const BSFastNavmeshTriLocation* pStartLocation; // 0x00
    bool* pbMatches;                                // 0x08
    const BSFastNavmeshTriLocation* pQueryLocation; // 0x10
    void* pEdgeHandler;                             // 0x18
    int* piEdgeIndex;                               // 0x20
};

extern const float DAT_142c4b19c;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_1424aedf0(BSNavmesh* pNavMesh, unsigned short usTriangle, int iEdgeIndex,
                   NiPoint3* pVertex0, NiPoint3* pVertex1);
bool FUN_1424c7680(const NiPoint3* pEdge0, const NiPoint3* pEdge1, const NiPoint3* pQuery,
                   const NiPoint3* pVertices, NiPoint3* pIntersection);
void FUN_1408af3a0(void* pEdgeHandler, const BSFastNavmeshTriLocation* pEdge,
                   const BSFastNavmeshEdgeHandle* pEdgeHandle);

// Matches an edge found by the navmesh ray cast against the searched triangle and hands the
// resulting edge location to the path builder.  src: PC_PDB_2019 0x1408af750
bool FUN_1408af750(const BSNavmeshEdgeSearchContext* pSearch, const BSFastNavmeshEdgeHandle* pEdge,
                   const BSFastNavmeshEdgeHandle* pTarget)
{
    NiPoint3 edgeVertexArray[2];
    FUN_1424aedf0(pEdge->pNavMesh, pEdge->usTriangle, pEdge->iEdgeIndex, edgeVertexArray,
                  &edgeVertexArray[1]);

    NiPoint3 intersection;
    intersection.x = DAT_145c08da0;
    intersection.y = DAT_145c08da4;
    intersection.z = DAT_145c08da8;

    NiPoint3 center;
    BSNavmesh* pTargetNavMesh = pTarget->pNavMesh;
    const BSFastNavmeshTriLocation* pStart = pSearch->pStartLocation;
    if (pTargetNavMesh == pStart->pNavMesh && pTarget->usTriangle == pStart->usTriangle)
    {
        center.x = pStart->Location.x;
        center.y = pStart->Location.y;
        center.z = pStart->Location.z;
        *pSearch->pbMatches = true;
    }
    else
    {
        const BSNavmeshTriangle* pTriangles = pTargetNavMesh->Triangles.pBuffer;
        const BSNavmeshTriangle& triangle = pTriangles[pTarget->usTriangle];
        const BSNavmeshVertex* pVertices = pTargetNavMesh->Vertices.pBuffer;
        const BSNavmeshVertex* pVertex = &pVertices[triangle.Vertices[0]];
        center.x = pVertex->Location.x;
        center.y = pVertex->Location.y;
        center.z = pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[1]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        pVertex = &pVertices[triangle.Vertices[2]];
        center.x += pVertex->Location.x;
        center.y += pVertex->Location.y;
        center.z += pVertex->Location.z;
        center.x *= DAT_142c4b19c;
        center.y *= DAT_142c4b19c;
        center.z *= DAT_142c4b19c;

        if (FUN_1424c7680(edgeVertexArray, &edgeVertexArray[1], &pSearch->pQueryLocation->Location,
                          &pSearch->pStartLocation->Location, &intersection))
        {
            center.x -= intersection.x;
            center.y -= intersection.y;
            center.z -= intersection.z;
            center.x *= 0.02f;
            center.y *= 0.02f;
            center.z *= 0.02f;
            center.x += intersection.x;
            center.y += intersection.y;
            center.z += intersection.z;
        }
    }

    BSFastNavmeshTriLocation result;
    result.pNavMesh = pTarget->pNavMesh;
    result.usTriangle = pTarget->usTriangle;
    result.Location.x = center.x;
    result.Location.y = center.y;
    result.Location.z = center.z;
    FUN_1408af3a0(pSearch->pEdgeHandler, &result, pEdge);
    *pSearch->piEdgeIndex = pTarget->iEdgeIndex;
    return *pSearch->pbMatches == false;
}
}   // namespace f4m_1408af750

// @f4 0x1408af9c0
namespace f4m_1408af9c0 {
struct Reference_1408afa90;
struct Reference_140853bf0;

struct Object_1408af9c0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408af9c0 handleRef;
};

struct PathSource_1408af9c0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408af9c0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1408af9c0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1408af9c0 {
    Params_1408af9c0* params;
};

struct __declspec(align(16)) ReferenceHolder_1408af9c0 {
    Reference_1408af9c0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_1408afa90**);
float FUN_1410b6b10(Reference_1408afa90*,const void*);

static inline const void* PointsOrNull_1408af9c0(const PathSource_1408af9c0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408af9c0(const Filter_1408af9c0* self, Reference_1408af9c0* reference)
{
    float distance = FUN_1410b6b10((Reference_1408afa90*)((Reference_140853bf0*)reference), PointsOrNull_1408af9c0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408af9c0
int FUN_1408af9c0(Filter_1408af9c0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408af9c0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_1408afa90**)((Reference_140853bf0**)&sppartner.pointer));

    Reference_1408af9c0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408af9c0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408af9c0

// @f4 0x1408afa90
namespace f4m_1408afa90 {
struct Object_1408afa90 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1408afa90 handleRef;
};

struct PathSource_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1408afa90 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1408afa90* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1408afa90 {
    Params_1408afa90* params;
};

struct __declspec(align(16)) ReferenceHolder_1408afa90 {
    Reference_1408afa90* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_1408afa90** reference);
float FUN_1410b6b10(Reference_1408afa90* reference, const void* points);

static inline const void* PointsOrNull_1408afa90(const PathSource_1408afa90* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1408afa90(const Filter_1408afa90* self, Reference_1408afa90* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_1408afa90(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1408afa90
int FUN_1408afa90(Filter_1408afa90* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1408afa90 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_1408afa90* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1408afa90(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1408afa90

// @f4 0x1408afb90
namespace f4m_1408afb90 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_28 {
    char bytes[0xa0];

    BlockA0_28* FUN_1408afb90(const void* source);
};

// Copies 0x28 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_28* BlockA0_28::FUN_1408afb90(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x28);
    return this;
}
}   // namespace f4m_1408afb90

// @f4 0x1408afbd0
namespace f4m_1408afbd0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408afbd0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>
template <class T>
class ShapeT : public Shape {
};

// A line from a start point along a vector.  src: PC_PDB_2019 CombatMathUtilities::LineSegment
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// A cone around a line segment.  src: PC_PDB_2019 CombatMathUtilities::Cone
class Cone : public ShapeT<Cone> {
public:
    LineSegment Segment;
    float fRadius1;
    float fRadius2;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afbd0
class Unknown1408afbd0Array {
public:
    // Adds a shape built from the cone and returns its index, or -1 when the array could not grow.
    uint32_t FUN_1408afbd0(CombatMathUtilities::Cone aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown1408afbd0Array::FUN_1408afbd0(CombatMathUtilities::Cone aP0)
{
    Unknown1408afbd0Functor functor;
    functor.vtable = DAT_142d0ef30;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        CombatMathUtilities::Cone shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace f4m_1408afbd0

// @f4 0x1408afce0
namespace f4m_1408afce0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}
};

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    void Construct(uint32_t aIndex, P0 aP0, P1 aP1) {
        new (&static_cast<T*>(Allocator::pData)[aIndex]) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);
};

// src: PC_PDB_2019 0x1408afce0
template <>
template <>
unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Add<NiPoint3, float>(NiPoint3 aP0, float aP1) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    uint32_t uiIndex = AddUninitialized(kFunctor, uiCapacity, sizeof(BSTTuple<NiPoint3, float>));
    if (uiIndex != 0xFFFFFFFFu) {
        Construct(uiIndex, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_1408afce0

// @f4 0x1408afd70
namespace f4m_1408afd70 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d0ef30[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown1408afd70Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A point in 3D.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities {

// The base of every combat shape: its type.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint32_t uiType;
};

// src: PC_PDB_2019 CombatMathUtilities::ShapeT<CombatMathUtilities::Sphere>
template <class T>
class ShapeT : public Shape {
};

// A sphere.  src: PC_PDB_2019 CombatMathUtilities::Sphere
class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

// Room for any one shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class GenericShape {
public:
    static const uint32_t uiMaxShapeSize = 160;

    template <class T>
    GenericShape(const T& aShape)
    {
        memcpy_s(pBuffer, uiMaxShapeSize, &aShape, sizeof(T));
    }

    unsigned char pBuffer[uiMaxShapeSize];
};

}  // namespace CombatMathUtilities

// A BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >.  src: PC_PDB_2019 0x1408afd70
class Unknown1408afd70Array {
public:
    // Adds a shape built from the sphere and returns its index, or -1 when the array could not grow.
    uint32_t FUN_1408afd70(CombatMathUtilities::Sphere aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        CombatMathUtilities::GenericShape* heap;
        unsigned char local[320];
    };
    BSTArrayBase base;
};

uint32_t Unknown1408afd70Array::FUN_1408afd70(CombatMathUtilities::Sphere aP0)
{
    Unknown1408afd70Functor functor;
    functor.vtable = DAT_142d0ef30;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(CombatMathUtilities::GenericShape));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        CombatMathUtilities::Sphere shape(aP0);
        CombatMathUtilities::GenericShape* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<CombatMathUtilities::GenericShape*>(&local);
        } else {
            pData = heap;
        }
        new (&pData[index]) CombatMathUtilities::GenericShape(shape);
    }
    return index;
}
}   // namespace f4m_1408afd70

// @f4 0x1408afe50
namespace f4m_1408afe50 {
struct TransformRecord_1408afe50 {
    uint32_t tag;      
    float unk04;       
    float unk08;       
    float unk0c;       
    float unk10;       
    float unk14;       
    float unk18;       
    float unk1c;       
    float unk20;       
    float unk24;       
};

void FUN_1408afbd0(void* target, TransformRecord_1408afe50* record);

void FUN_1408afe50(void* target, const TransformRecord_1408afe50* source)
{
    TransformRecord_1408afe50 copy;
    copy.tag = source->tag;
    copy.unk04 = source->unk04;
    copy.unk08 = source->unk08;
    copy.unk0c = source->unk0c;
    copy.unk10 = source->unk10;
    copy.unk14 = source->unk14;
    copy.unk18 = source->unk18;
    copy.unk1c = source->unk1c;
    copy.unk20 = source->unk20;
    copy.unk24 = source->unk24;
    FUN_1408afbd0(target, &copy);
}
}   // namespace f4m_1408afe50

// @f4 0x1408afed0
namespace f4m_1408afed0 {
struct Params_1408afed0
{
    uint32_t a;
    float b, c, d, e;

    Params_1408afed0(const Params_1408afed0& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e) {}
};

struct Flags_1408afed0
{
    uint8_t value;
};

struct Slot_1408afed0
{
    uint16_t id;            // 0x00
    uint8_t pad02;
    uint8_t flags;          // 0x03
    char rest[0x9c];
};

struct Owner_1408afed0
{
    uint32_t state;         // 0x00
    uint32_t pad04;
    Slot_1408afed0* heapData;   // 0x08  (inline storage starts here when the flag is set)

    uint32_t FUN_1408afd70(Params_1408afed0 params);
    void FUN_1408afed0(const Params_1408afed0* params, uint16_t id, Flags_1408afed0 flags);

    Slot_1408afed0* GetData()
    {
        return (state & 0x80000000) ? (Slot_1408afed0*)&heapData : heapData;
    }
};

void Owner_1408afed0::FUN_1408afed0(const Params_1408afed0* params, uint16_t id, Flags_1408afed0 flags)
{
    uint32_t index = FUN_1408afd70(*params);
    GetData()[index].id = id;
    GetData()[index].flags |= flags.value;
}
}   // namespace f4m_1408afed0

// @f4 0x1408aff70
namespace f4m_1408aff70 {
// src: PC_PDB_2019 0x1408aff70

extern const unsigned char DAT_142c49db8[];
extern const unsigned char DAT_142c496c8[];

class BSNavmesh;

// src: PDB 1.10.155 (the navmesh triangle an edge belongs to)
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arOther) : pNavMesh(arOther.pNavMesh), usTriangle(arOther.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155 (the triangle handle plus the edge's index in that triangle)
struct __declspec(align(8)) BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) : BSFastNavmeshTriHandle(arOther), iEdgeIndex(arOther.iEdgeIndex) {}

    int iEdgeIndex;
};

// The allocator functor BSTArray hands to BSTArrayBase.  src: RTTI (vtable)
struct ScrapArrayFunctor
{
    ScrapArrayFunctor(BSScrapArrayAllocator* apAllocator) : vftable(DAT_142c49db8), allocator(apAllocator) {}

    const unsigned char* vftable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSTArrayConstIterator
{
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount) {
            ScrapArrayFunctor kFunctor(this);
            return SetAllocSize(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, auiCount, sizeof(T));
        }
        return true;
    }

    __forceinline unsigned int Grow()
    {
        ScrapArrayFunctor kFunctor(this);
        unsigned int uiIndex = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&kFunctor), this->capacity, sizeof(T));
        // the functor's destructor puts the base class vtable back
        kFunctor.vftable = DAT_142c496c8;
        return uiIndex;
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }

    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>&) const;
}   // namespace f4m_1408aff70
