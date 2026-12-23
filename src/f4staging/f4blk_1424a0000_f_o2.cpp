// src/f4staging/f4blk_1424a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x1424af030
namespace f4m_1424af030 {
struct BSNavmeshInfo;  // src: PDB 1.10.155

struct BSNavmeshTriHandle  // src: PDB 1.10.155
{
    BSNavmeshInfo* pNavMeshInfo;
    unsigned short usTriangle;
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle  // src: PDB 1.10.155
{
    int iEdgeIndex;
};

struct BSNavmesh  // src: PDB 1.10.155
{
    char unused[0x1e8];
    BSNavmeshInfo* pNavmeshInfo;
};

// BSNavmesh::GetMatchingEdge  // src: PDB 1.10.155
bool FUN_1424af190(BSNavmesh* pMesh, unsigned short usTriangle, int iEdgeIndex,
                   BSNavmesh** arpReturnNavMesh, unsigned short* pusOtherTriangle,
                   int* piOtherEdgeIndex);

// BSNavmesh::GetMatchingTri  // src: PDB 1.10.155
bool FUN_1424af030(BSNavmesh* pMesh, const BSNavmeshEdgeHandle* arThisEdge,
                   BSNavmeshTriHandle* arRetOtherTri)
{
    int iEdgeIndex = arThisEdge->iEdgeIndex;
    unsigned short usTriangle = arThisEdge->usTriangle;
    unsigned short usOtherTriangle = 0xffff;
    BSNavmesh* pReturnNavMesh = nullptr;
    int iOtherEdgeIndex;

    bool matched = FUN_1424af190(pMesh, usTriangle, iEdgeIndex, &pReturnNavMesh,
                                 &usOtherTriangle, &iOtherEdgeIndex);
    if (matched)
    {
        BSNavmeshInfo* pNavmeshInfo = pReturnNavMesh->pNavmeshInfo;
        arRetOtherTri->usTriangle = usOtherTriangle;
        arRetOtherTri->pNavMeshInfo = pNavmeshInfo;
    }
    return matched;
}
}   // namespace f4m_1424af030

// @f4 0x1424af0a0
namespace f4m_1424af0a0 {
class BSNavmesh;

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edgeIndex;
};

static_assert(sizeof(BSFastNavmeshTriHandle) == 0x10, "Triangle handle stride");
static_assert(sizeof(BSFastNavmeshEdgeHandle) == 0x18, "Edge handle stride");

class BSNavmesh {
public:
    static bool GetMatchingTri(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshTriHandle& triangle);
    bool GetMatchingEdge(unsigned short triangleIndex, int edgeIndex, BSNavmesh*& matchingMesh,
                         unsigned short& matchingTriangle, int& matchingEdge);
};

// src: PC_PDB_2019 0x1424af0a0
bool BSNavmesh::GetMatchingTri(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshTriHandle& triangle)
{
    BSNavmesh* matchingMesh = 0;
    int matchingEdge;
    const bool found = edge.navmesh->GetMatchingEdge(edge.triangleIndex, edge.edgeIndex, matchingMesh,
                                                    triangle.triangleIndex, matchingEdge);
    if (found)
        triangle.navmesh = matchingMesh;
    return found;
}
}   // namespace f4m_1424af0a0

// @f4 0x1424af100
namespace f4m_1424af100 {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class BSNavmesh
{
public:
    virtual void DeleteThis(uint32_t flags);
    long refCount;                                  // 0x08

    bool GetMatchingEdge(unsigned short edge, int triangle, BSNavmesh*& matchedMesh, unsigned short& matchedEdge, int& matchedTriangle);
    bool FUN_1424af100(unsigned short edge, int triangle, BSNavmesh** out, unsigned short& matchedEdge, int& matchedTriangle);
};

bool BSNavmesh::FUN_1424af100(unsigned short edge, int triangle, BSNavmesh** out, unsigned short& matchedEdge, int& matchedTriangle)
{
    BSNavmesh* found = 0;
    bool result = GetMatchingEdge(edge, triangle, found, matchedEdge, matchedTriangle);
    if (result)
    {
        BSNavmesh* held = found;
        if (held)
            _InterlockedIncrement(&held->refCount);
        BSNavmesh* old = *out;
        if (old != found)
        {
            held = old;
            *out = found;
        }
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis(1);
    }
    return result;
}
}   // namespace f4m_1424af100

// @f4 0x1424af190
namespace f4m_1424af190 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](int index) {
        return static_cast<T*>(this->data)[index];
    }
};

class BSNavmesh;

struct BSNavmeshVertex {
    float x;
    float y;
    float z;
};

struct BSNavmeshTriangle {
    uint16_t Vertices[3];   // +0x00
    uint16_t Triangles[3];  // +0x06 neighbour triangle, or extra edge info index on a portal edge
    float height;           // +0x0c
    uint32_t TriangleFlags; // +0x10 low bits: edge is a portal
    uint32_t TraversalFlags;// +0x14

    bool IsEdgePortal(unsigned int auiEdge) const {
        return (TriangleFlags & (1 << auiEdge)) != 0;
    }
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t Type;            // +0x00
    uint32_t NavmeshID;       // +0x04
    uint16_t Triangle;        // +0x08
    uint8_t EdgeIndex;        // +0x0a
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& arpNavmesh) const;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void Unk01();
    virtual BSNavmeshInfo* GetNavMeshInfo(uint32_t aID);
};

extern BSNavmeshInfoMap* DAT_145a05f90;

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
    void ResolvePortal(unsigned short ausTriangle, int aiEdge, unsigned short& arTriangle, int& arEdge) const;

    BSNavmeshTriangle* GetTriangle(unsigned short ausIndex) {
        return ausIndex < Triangles.size ? &Triangles[ausIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(int aiIndex) {
        return (unsigned int)aiIndex < ExtraEdgeInfo.size ? &ExtraEdgeInfo[aiIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(unsigned short ausTriangle, int aiEdge) {
        if (aiEdge >= 0 && aiEdge <= 2 && Triangles[ausTriangle].IsEdgePortal(aiEdge)) {
            return GetExtraEdgeInfo(Triangles[ausTriangle].Triangles[aiEdge]);
        }
        return 0;
    }

    uint32_t uiRefCount;                                                    // +0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;             // +0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;          // +0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo; // +0x40
};

// src: PC_PDB_2019 0x1424af190
bool BSNavmesh::GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex)
{
    bool bFound = false;
    BSNavmeshTriangle* pTriangle = GetTriangle(ausTriangleIndex);
    if (pTriangle && pTriangle->Triangles[aiEdgeIndex] != 0xFFFF) {
        if (pTriangle->IsEdgePortal(aiEdgeIndex)) {
            BSNavmeshEdgeExtraInfo* pInfo = GetExtraEdgeInfo(ausTriangleIndex, aiEdgeIndex);
            if (pInfo && pInfo->NavmeshID) {
                BSNavmeshInfo* pNavmeshInfo = DAT_145a05f90->GetNavMeshInfo(pInfo->NavmeshID);
                BSNavmesh* potherMesh;
                if (pNavmeshInfo && pNavmeshInfo->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xFFFF;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(pInfo->Triangle, pInfo->EdgeIndex, otherTriangleIndex, otherEdgeIndex);
                    if (otherTriangleIndex != 0xFFFF) {
                        if (otherTriangleIndex < potherMesh->Triangles.size && (unsigned int)otherEdgeIndex <= 2) {
                            arpReturnNavMesh = potherMesh;
                            bFound = true;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                        }
                    } else {
                        arpReturnNavMesh = this;
                        arOtherTriangleIndex = 0xFFFF;
                    }
                }
            }
        } else {
            arpReturnNavMesh = this;
            arOtherTriangleIndex = pTriangle->Triangles[(unsigned int)aiEdgeIndex];
            if (arOtherTriangleIndex < Triangles.size) {
                BSNavmeshTriangle& rOther = Triangles[arOtherTriangleIndex];
                for (int i = 0; i < 3 && !bFound; ++i) {
                    if (!rOther.IsEdgePortal(i) && rOther.Triangles[i] == ausTriangleIndex) {
                        arOtherEdgeIndex = i;
                        bFound = true;
                    }
                }
            }
        }
    }
    return bFound;
}
}   // namespace f4m_1424af190

// @f4 0x1424af450
namespace f4m_1424af450 {
// Keyed source record: a pointer, a 16-bit kind, and a 32-bit count.
struct KeyedSource {
    void* data;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t count;
};

// Target record whose first field is passed through as the address of the record itself.
struct KeyedTarget {
    void* field00;
    uint64_t field08;
    uint64_t field10;
};

int32_t FUN_1424af190(void* data, uint16_t kind, uint32_t count, KeyedTarget* target, uint64_t* field08,
                      uint64_t* field10);

// Forwards the source's data, kind and count to FUN_1424af190 together with the target and the addresses of its
// two trailing fields. Returns the callee's result.
int32_t FUN_1424af450(KeyedSource* source, KeyedTarget* target) {
    int32_t result = FUN_1424af190(source->data, source->kind, source->count, target, &target->field08,
                                   &target->field10);
    return result;
}
}   // namespace f4m_1424af450

// @f4 0x1424af490
namespace f4m_1424af490 {
struct BSNavmeshTriangle {
  unsigned short vertex[3];
  unsigned short neighbor[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};

struct BSNavmeshTriangleEdgePortal {
  unsigned otherMeshID;
  unsigned short triangle;
  unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
  unsigned type;
  BSNavmeshTriangleEdgePortal portal;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned index) const { return begin()[index]; }
  T *at(unsigned index) const { return index < size ? &(*this)[index] : 0; }
};
struct BSNavmeshVertex {
  float x, y, z;
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned refCount;
  BSTArray<BSNavmeshVertex> vertices;
  BSTArray<BSNavmeshTriangle> triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> connections;
  const BSNavmeshEdgeExtraInfo *extraInfo(unsigned short index,
                                          int edge) const {
    if (unsigned(edge) > 2 || !(triangles[index].flags & (1u << edge)))
      return 0;
    return connections.at(triangles[index].neighbor[edge]);
  }
};
struct NavTriangleRef {
  BSNavmesh *mesh;
  unsigned short triangle;
};

struct BSNavmeshInfo;
struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *DAT_145a05f90;
extern bool FUN_14250ee00(BSNavmeshInfo *, BSNavmesh **);
extern void FUN_1424b8780(BSNavmesh *, unsigned short, int, unsigned short *,
                          unsigned *);

struct NavTraversal {
  static bool neighborAcross(BSNavmesh *fromMesh, unsigned short index,
                             int edge, BSNavmesh *&mesh,
                             unsigned short &neighbor, unsigned &outEdge) {
    bool connected = false;
    const BSNavmeshTriangle *tri =
        index < fromMesh->triangles.size ? &fromMesh->triangles[index] : 0;
    if (!tri || tri->neighbor[edge] == 0xffff)
      return false;
    if (tri->flags & (1u << edge)) {
      const BSNavmeshEdgeExtraInfo *connection =
          fromMesh->extraInfo(index, edge);
      if (connection && connection->portal.otherMeshID) {
        BSNavmeshInfo *info =
            DAT_145a05f90->GetNavmeshInfo(connection->portal.otherMeshID);
        BSNavmesh *adjoining;
        if (info && FUN_14250ee00(info, &adjoining)) {
          int otherEdge = connection->portal.edgeIndex;
          unsigned short otherTriangle = connection->portal.triangle;
          unsigned short adjacent = 0xffff;
          unsigned side = ~0u;
          FUN_1424b8780(adjoining, otherTriangle, otherEdge, &adjacent, &side);
          if (adjacent == 0xffff) {
            mesh = fromMesh;
            neighbor = adjacent;
            return false;
          }
          if (adjacent >= adjoining->triangles.size || side > 2)
            return false;
          mesh = adjoining;
          neighbor = adjacent;
          outEdge = side;
          connected = true;
        }
      }
    } else {
      mesh = fromMesh;
      neighbor = tri->neighbor[edge];
      if (neighbor < fromMesh->triangles.size) {
        const BSNavmeshTriangle &adjacent = fromMesh->triangles[neighbor];
        for (int side = 0; side < 3 && !connected; ++side) {
          if (!(adjacent.flags & (1u << side)) &&
              adjacent.neighbor[side] == index) {
            outEdge = side;
            connected = true;
          }
        }
      }
    }
    return connected;
  }
};

bool FUN_1424af490(const NavTriangleRef &from, const NavTriangleRef &to,
                   unsigned &foundEdge) {
  foundEdge = ~0u;
  for (int edge = 0; edge < 3; ++edge) {
    BSNavmesh *mesh;
    unsigned short neighbor;
    unsigned outEdge;
    if (!NavTraversal::neighborAcross(from.mesh, from.triangle, edge, mesh,
                                      neighbor, outEdge))
      continue;
    if (mesh == to.mesh && neighbor == to.triangle) {
      foundEdge = edge;
      break;
    }
  }
  return foundEdge != ~0u;
}
}   // namespace f4m_1424af490

// @f4 0x1424af6b0
namespace f4m_1424af6b0 {
struct Entry
{
    uint8_t unknown000[6];
    uint16_t indices[5];
    uint32_t flags;
    uint8_t unknown014[4];
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries;
    uint8_t unknown030[0x10];
    int32_t* values;
};

struct Container
{
    Table* table;
    uint16_t count;
    uint8_t unknown00a[6];
    int32_t index;
};

int32_t FUN_1424af6b0(Container* object)
{
    uint16_t count = object->count;
    Entry* entry = &object->table->entries[count];
    int32_t index = object->index;
    if (entry->flags & (1u << index))
    {
        uint16_t value = entry->indices[index];
        return object->table->values[value * 3];
    }
    return -1;
}
}   // namespace f4m_1424af6b0

// @f4 0x1424af6f0
namespace f4m_1424af6f0 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint8_t unknown00a[0x6];
};

struct Container
{
    uint8_t unknown000[0x58];
    Entry* entries;
    uint8_t unknown060[0x8];
    uint32_t count;
};

Entry* FUN_1424af6f0(Container* object, uint16_t value)
{
    uint32_t count = object->count;
    Entry* result = 0;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (result != 0)
                break;
            if (object->entries[index].unknown008 == value)
                result = object->entries + index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1424af6f0

// @f4 0x1424af740
namespace f4m_1424af740 {
struct Rec1424af740_1424af740 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t base;
};

uint64_t FUN_1424af740(Rec1424af740_1424af740* self, uint16_t index)
{
    return (uint64_t)index * 16 + self->base;
}
}   // namespace f4m_1424af740

// @f4 0x1424af760
namespace f4m_1424af760 {
struct Entry
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint8_t unknown00a[0x6];
};

struct Container
{
    uint8_t unknown000[0x58];
    Entry* entries;
    uint8_t unknown060[0x8];
    uint32_t count;
};

Entry* FUN_1424af760(Container* object, uint16_t value)
{
    uint32_t count = object->count;
    Entry* result = 0;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (result != 0)
                break;
            if (object->entries[index].unknown008 == value)
                result = object->entries + index;
            ++index;
        } while (index < count);
    }
    return result;
}
}   // namespace f4m_1424af760

// @f4 0x1424af7b0
namespace f4m_1424af7b0 {
struct Rec1424af7b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t base;
};

uint64_t FUN_1424af7b0(Rec1424af7b0* self, uint16_t index)
{
    return (uint64_t)index * 16 + self->base;
}
}   // namespace f4m_1424af7b0

// @f4 0x1424af7d0
namespace f4m_1424af7d0 {
struct Item
{
    uint8_t unknown000[0x8];
    uint16_t value;
    uint8_t unknown00a[0x6];
};

struct Object
{
    uint8_t unknown000[0x58];
    Item* items;
    uint8_t unknown060[0x8];
    uint32_t count;
};

int32_t FUN_1424af7d0(Object* object, uint16_t value)
{
    int64_t count = object->count;
    uint32_t index = 0;
    int64_t position = 0;
    if (count > 0)
    {
        Item* item = object->items;
        do
        {
            if (item->value == value)
                return index;
            ++position;
            ++index;
            ++item;
        } while (position < count);
    }
    return -1;
}
}   // namespace f4m_1424af7d0

// @f4 0x1424af810
namespace f4m_1424af810 {
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool WriteBytes(const void*, uint32_t) = 0;
    virtual bool WriteByte(uint8_t) = 0;
    virtual bool WriteShort(uint16_t) = 0;
    virtual bool WriteInt(uint32_t) = 0;
    virtual bool WriteVersion(uint32_t) = 0;
};

class BSNavmeshExtension {
public:
    virtual ~BSNavmeshExtension();
    virtual uint32_t GetType() const = 0;
    virtual void Write(BSPathingStreamWrite&) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    uint64_t scatterTable[6];
};
class BSPathingStream {
public:
    template <class T>
    class Trait {
    public:
        static bool Write(BSPathingStreamWrite&, const T&);
    };
};

class BSNavmeshVertex {
    float position[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangle {
    uint32_t triangleData[6];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshEdgeExtraInfo {
    uint32_t extraInfo[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangleDoorPortal {
    uint64_t portalData[2];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshCoverEdge {
    uint16_t edgeData[4];
public:
    void Write(BSPathingStreamWrite&) const;
};
struct BSNavmeshWaypoint;
class BSNavmeshGrid {
    uint64_t gridData[34];
public:
    void Write(BSPathingStreamWrite&);
};

class BSNavmesh {
    uint64_t baseData[2];
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> edgeExtraInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> doorPortals;
    uint64_t portalData[3];
    BSTArray<BSNavmeshCoverEdge> coverEdges;
    BSTHashMap<uint16_t, uint16_t> coverEdgeMap;
    BSNavmeshGrid grid;
    BSNavmeshExtension* extension;
    uint64_t extensionData;
    BSTArray<BSNavmeshWaypoint> waypoints;
public:
    void Write(BSPathingStreamWrite&);
};

template <class T>
static void WriteArray(BSPathingStreamWrite& stream, const BSTArray<T>& array)
{
    const uint32_t count = array.size;
    stream.WriteInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        array[i].Write(stream);
    }
}

// src: PC_PDB_2019 0x1424af810
void BSNavmesh::Write(BSPathingStreamWrite& stream)
{
    stream.WriteVersion(15);
    if (extension) {
        const uint32_t extensionType = extension->GetType();
        stream.WriteInt(extensionType);
        extension->Write(stream);
    } else {
        stream.WriteInt(0);
    }
    WriteArray(stream, vertices);
    WriteArray(stream, triangles);
    WriteArray(stream, edgeExtraInfo);
    WriteArray(stream, doorPortals);
    WriteArray(stream, coverEdges);
    BSPathingStream::Trait<BSTHashMap<uint16_t, uint16_t>>::Write(stream, coverEdgeMap);
    BSPathingStream::Trait<BSTArray<BSNavmeshWaypoint>>::Write(stream, waypoints);
    grid.Write(stream);
}
}   // namespace f4m_1424af810

// @f4 0x1424afd40
namespace f4m_1424afd40 {
void FUN_14255b0f0(void* pChild, void* pContext);
void FUN_142510120(void* pChild, void* pContext);

// An entry of the first visited block; the visit is handed its second word.  src: reasoned name
struct ChildA
{
    uint32_t m_uiUnk00;     // 0x00
    uint8_t m_uiUnk04[0x08];  // 0x04
};

// An entry of the second visited block; the visited object is its first member.  src: reasoned name
struct ChildB
{
    void* m_pObject;        // 0x00
    uint8_t m_uiUnk08[0x08];  // 0x08
};

// The object refreshed before the child blocks are visited.  src: reasoned name
class VisitContext
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Refresh();  // 0x20
};

// Two child blocks and the context that visits them.  src: reasoned name
struct ChildContainer
{
    uint8_t m_uiUnk000[0x40];
    ChildA* m_pChildrenA;    // 0x40
    uint8_t m_uiUnk048[0x08];
    uint32_t m_uiCountA;     // 0x50
    ChildB* m_pChildrenB;    // 0x58
    uint8_t m_uiUnk060[0x08];
    uint32_t m_uiCountB;     // 0x68
    uint8_t m_uiUnk06C[0x1E0 - 0x6C];
    VisitContext* m_pContext;  // 0x1E0
};

// Visits every child of both blocks with the given context.  src: reasoned name
void VisitChildren(ChildContainer* pContainer, void* pContext)
{
    pContainer->m_pContext->Refresh();

    ChildA*& pChildrenA = pContainer->m_pChildrenA;
    uint32_t uiCountA = pContainer->m_uiCountA;
    for (uint32_t i = 0; i < uiCountA; ++i)
        FUN_14255b0f0(&pChildrenA[i], pContext);

    ChildB*& pChildrenB = pContainer->m_pChildrenB;
    uint32_t uiCountB = pContainer->m_uiCountB;
    for (uint32_t i = 0; i < uiCountB; ++i)
        FUN_142510120(&pChildrenB[i], pContext);
}
}   // namespace f4m_1424afd40

// @f4 0x1424aff70
namespace f4m_1424aff70 {
struct BSNavmeshVertex;

struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

struct BSNavmeshTriangleEdgePortal
{
    uint32_t OtherMeshID;
    uint16_t sTriangle;
    uint8_t EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE : int;

struct BSNavmeshEdgeExtraInfo
{
    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo
{
public:
    uint32_t NavMeshID;
};

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424aff70
bool BSNavmesh::HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo)
{
    const auto GetEdgeType = [](const BSFastNavmeshEdgeHandle& handle) -> EDGE_EXTRA_INFO_TYPE
    {
        const BSNavmesh* mesh = handle.pNavMesh;
        const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(mesh->Triangles.data)[handle.usTriangle];
        const int edge = handle.iEdgeIndex;
        if (triangle.TriangleFlags & (1u << edge))
            return static_cast<const BSNavmeshEdgeExtraInfo*>(mesh->ExtraEdgeInfo.data)[triangle.Triangles[edge]].eType;
        return static_cast<EDGE_EXTRA_INFO_TYPE>(-1);
    };

    const auto LookupEdge = [this](uint16_t triangleIndex, int edge, const BSNavmeshTriangle& triangle)
        -> const BSNavmeshEdgeExtraInfo*
    {
        const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
        const BSNavmeshEdgeExtraInfo* extraEdges = static_cast<const BSNavmeshEdgeExtraInfo*>(ExtraEdgeInfo.data);
        const BSNavmeshEdgeExtraInfo* extraEdge = 0;
        if (static_cast<unsigned int>(edge) <= 2 && (triangle.TriangleFlags & (1u << static_cast<unsigned int>(edge))))
        {
            // Q14: Keep the portal index lookup separate from the flag test.
            const uint32_t index = triangles[triangleIndex].Triangles[edge];
            if (index < ExtraEdgeInfo.size)
                extraEdge = &extraEdges[index];
        }
        return extraEdge;
    };

    const int triangleCount = static_cast<uint16_t>(Triangles.size);
    const uint32_t targetNavMeshID = arTargetNavmeshInfo.NavMeshID;
    bool found = false;
    BSFastNavmeshEdgeHandle handle;
    handle.pNavMesh = this;
    for (uint16_t triangleIndex = 0; triangleIndex < triangleCount && !found; ++triangleIndex)
    {
        handle.usTriangle = triangleIndex;
        for (int edge = 0; edge < 3 && !found; ++edge)
        {
            handle.iEdgeIndex = edge;
            if (GetEdgeType(handle) != static_cast<EDGE_EXTRA_INFO_TYPE>(-1))
            {
                const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
                const BSNavmeshTriangle& triangle = triangles[triangleIndex];
                const BSNavmeshEdgeExtraInfo* extraEdge = LookupEdge(triangleIndex, edge, triangle);
                // A portal edge with extra data is expected to reference a valid record.
                found = extraEdge->Portal.OtherMeshID == targetNavMeshID;
            }
        }
    }
    return found;
}
}   // namespace f4m_1424aff70
