// src/f4staging/f4blk_1411e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1411e7380
namespace f4m_1411e7380 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;
};

struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arLocation) : BSFastNavmeshTriHandle(arLocation)
    {
        Location.x = arLocation.Location.x;
        Location.y = arLocation.Location.y;
        Location.z = arLocation.Location.z;
    }

    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { kPreferredLocation = 4 };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          Flags(aFlags)
    {
    }

    unsigned int GetKey() const { return usTriangle | (pNavMesh->GetID() << 16); }

    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template <class NodeData, class Link>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

struct BSPathingActorAttributes
{
    float fRadius;
};

class CombatPathingRequest
{
public:
    uint8_t pad000[0xc0];
    BSPathingActorAttributes ActorAttributes;
    uint8_t pad0c4[0x158 - 0xc4];
    CombatPathingSearchArea* spSearchArea;
};

extern float DAT_143724140;

template <class NodeData, class Link, int ConnectedCount>
class AStarSearch
{
public:
    typedef AStarNode<NodeData, Link> Node;

    virtual ~AStarSearch();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual Node* AddNode(const NodeData& arNode, const Link& arLink, Node* apParent, float afCost);

protected:
    Node* GetAStarNode(unsigned __int64 aiKey);

    uint8_t pad008[0x170 - 8];
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    // The lambda that adds a neighbouring triangle to the search.
    struct AddNeighbour
    {
        void FUN_1411e7380(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const;

        Node*& rpNode;
        CombatNavmeshSearch* pSearch;
    };

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        return spRequest->spSearchArea && spRequest->spSearchArea->CheckPreferredLocation(arLocation.Location, spRequest->ActorAttributes.fRadius);
    }

    Node* FindOrAddNode(const CombatNavmeshSearchNode& arNode, const BSFastNavmeshEdgeHandle& arEdge, Node* apParent, float afCost)
    {
        Node* pNode = AddNode(arNode, arEdge, apParent, afCost);
        if (!pNode)
            pNode = GetAStarNode(arNode.GetKey());
        return pNode;
    }

    CombatPathingRequest* spRequest;
};

// <lambda_4ec4e1701e0b4a2a9b00d01660272ed8>::operator()
void CombatNavmeshSearch::AddNeighbour::FUN_1411e7380(const BSFastNavmeshTriLocation& arLocation, const BSFastNavmeshEdgeHandle& arEdge) const
{
    const float fCost = DAT_143724140;
    rpNode = pSearch->FindOrAddNode(CombatNavmeshSearchNode(arLocation, pSearch->IsPreferredLocation(arLocation) ? CombatNavmeshSearchNode::kPreferredLocation : 0), arEdge, rpNode, fCost);
}
}   // namespace f4m_1411e7380

// @f4 0x1411e74b0
namespace f4m_1411e74b0 {
uint64_t FUN_1411ea1c0(uint64_t);

uint32_t FUN_1411e74b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_1411ea1c0(value1);
    *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0xffffffffu);
    return 1;
}
}   // namespace f4m_1411e74b0

// @f4 0x1411e7ad0
namespace f4m_1411e7ad0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411e7ad0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411e7ad0

// @f4 0x1411e7b50
namespace f4m_1411e7b50 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411e7b50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411e7b50

// @f4 0x1411e7be0
namespace f4m_1411e7be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411e7be0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411e7be0

// @f4 0x1411e7c00
namespace f4m_1411e7c00 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1411e7c00(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411e7c00

// @f4 0x1411e7c50
namespace f4m_1411e7c50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411e7c50(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411e7c50

// @f4 0x1411e7ca0
namespace f4m_1411e7ca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411e7ca0(ManagedObject* const& object)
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
}   // namespace f4m_1411e7ca0

// @f4 0x1411e7d30
namespace f4m_1411e7d30 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a,float b,float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; return *this; }
    NiPoint3& operator+=(const NiPoint3& p) { x+=p.x; y+=p.y; z+=p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x+p.x,y+p.y,z+p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x*k,y*k,z*k); }
};
struct Triangle {
    unsigned short vertex[3], adjacent[3];
    unsigned flags, cover, extra;
};
class BSNavmesh {
public:
    void* vtable;
    void* parent;
    NiPoint3* vertices;
    unsigned vertexCapacity, vertexSize;
    void* triangleAllocator;
    Triangle* triangles;
    bool GetEdgeVertices(unsigned short,int,NiPoint3*,NiPoint3*);
    NiPoint3 Center(unsigned short index) const {
        const Triangle& t = triangles[index];
        NiPoint3 center = vertices[t.vertex[0]];
        center += vertices[t.vertex[1]];
        center += vertices[t.vertex[2]];
        return center * 0.333333f;
    }
};
class BSNavmeshMath {
public: static bool Find2DIntersection(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,NiPoint3*);
};
struct Edge { BSNavmesh* mesh; unsigned short triangle; unsigned edgeFlags; int edge; };
struct Location { BSNavmesh* mesh; unsigned short triangle; unsigned locationFlags; NiPoint3 point; };
extern const NiPoint3 DAT_145c08da0;
extern float DAT_1437240f8;
class Route;
void FUN_1411e7380(Route*,const Location&,const Edge&);
struct PathVisitor {
    const Location& goal;
    bool& reached;
    const Location& start;
    Route& route;
    int& lastEdge;
    int FUN_1411e7d30(const Edge& from,const Edge& to) const;
};
int PathVisitor::FUN_1411e7d30(const Edge& from,const Edge& to) const {
    NiPoint3 ends[2];
    from.mesh->GetEdgeVertices(from.triangle,from.edge,&ends[0],&ends[1]);
    NiPoint3 crossing = DAT_145c08da0;
    NiPoint3 point;
    if (to.mesh == goal.mesh && to.triangle == goal.triangle) {
        point = goal.point;
        reached = true;
    } else {
        point = to.mesh->Center(to.triangle);
        if (BSNavmeshMath::Find2DIntersection(ends[0],ends[1],start.point,goal.point,&crossing))
            point = crossing + (point - crossing) * DAT_1437240f8;
    }
    Location next;
    next.mesh = to.mesh;
    next.triangle = to.triangle;
    next.point = point;
    FUN_1411e7380(&route,next,from);
    lastEdge = to.edge;
    return reached ? 0 : 1;
}
}   // namespace f4m_1411e7d30

// @f4 0x1411e7f60
namespace f4m_1411e7f60 {
struct PathData;

void FUN_1411e7f80(PathData* data);

// Path data that is set up by one helper.
struct PathData
{
    PathData* FUN_1411e7f60();
};

// Initialises the object and returns it.
PathData* PathData::FUN_1411e7f60()
{
    FUN_1411e7f80(this);
    return this;
}
}   // namespace f4m_1411e7f60

// @f4 0x1411e7f80
namespace f4m_1411e7f80 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class BSNavmesh;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1411e7f80Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1411e7f80Functor& functor, uint32_t count, uint32_t itemSize);

// A triangle of a navmesh.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 (layout)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// A BSTArray of edge handles on the heap allocator.
class Unknown1411e7f80Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const BSFastNavmeshEdgeHandle* begin() const
    {
        const BSFastNavmeshEdgeHandle* first = nullptr;
        if (size) {
            first = static_cast<const BSFastNavmeshEdgeHandle*>(data);
        }
        return first;
    }
    const BSFastNavmeshEdgeHandle* end() const
    {
        const BSFastNavmeshEdgeHandle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSFastNavmeshEdgeHandle*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of edge handles on the scrap heap.
class Unknown1411e7f80 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1411e7f80 (copy constructor)
    Unknown1411e7f80* FUN_1411e7f80(const Unknown1411e7f80Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown1411e7f80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BSFastNavmeshEdgeHandle));
    }

    void Add(const BSFastNavmeshEdgeHandle& item)
    {
        Unknown1411e7f80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BSFastNavmeshEdgeHandle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshEdgeHandle*>(pBuffer) + index) BSFastNavmeshEdgeHandle(item);
        }
    }
};

Unknown1411e7f80* Unknown1411e7f80::FUN_1411e7f80(const Unknown1411e7f80Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    InitialReserve(aCopy.size);
    const BSFastNavmeshEdgeHandle* item = aCopy.begin();
    const BSFastNavmeshEdgeHandle* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_1411e7f80
