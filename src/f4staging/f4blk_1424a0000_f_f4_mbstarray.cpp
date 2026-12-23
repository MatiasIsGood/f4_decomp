// src/f4staging/f4blk_1424a0000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include <new>

// @f4 0x1424af9c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424af9c0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float&) = 0;
    virtual void ReadDouble(double&) = 0;
    virtual void ReadSigned(int&) = 0;
    virtual void Read(unsigned&) = 0;
    virtual void ReadShort(short&) = 0;
    virtual void ReadUShort(unsigned short&) = 0;
};
struct BSNavmeshTriangleDoorPortal { class BSPathingDoor* door; unsigned short owningTriangleIndex; };
struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
template<class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void SetSize(unsigned n) {
        if (!n || n == size || n <= capacity ||
            (!capacity ? Allocate(n, sizeof(T)) : Reallocate(n, size, 0, 0, sizeof(T)))) size = n;
    }
    ~MeshArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct BSNavmeshGrid {
    unsigned iGridSize;
    float fColumnSectionLen, fRowSectionLen;
    NiPoint3 GridBoundsMin, GridBoundsMax;
    MeshArray<unsigned short>* GridData;
};
extern bool FUN_14248bfb0(class BSPathingStreamRead & arStream, void * aspRetObject);
extern bool FUN_1424c06d0(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool FUN_1424c0600(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool FUN_1424c0590(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool FUN_140748de0(void *self, unsigned int aiNewSize);
extern void FUN_1425100e0(BSNavmeshTriangleDoorPortal *self, class BSPathingStreamRead & arStream);
extern bool FUN_1424bca60(BSPathingStreamRead *self, void * arRetVal);
extern bool FUN_1424c0860(class BSPathingStreamRead & arStream, void * arRetVal);
extern void FUN_141b107a0(unsigned int & aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern bool FUN_1407447f0(void *self, void * apTable, unsigned int auiHashValue, unsigned short const & aKey, unsigned short const & aValue, void * arPreviousValueHandler);
extern void FUN_140747b60(void *self);
extern bool FUN_1424c0740(class BSPathingStreamRead & arStream, void * arRetVal);
extern void FUN_14250cc30(BSNavmeshGrid *self, class BSPathingStreamRead & arStream);

extern char DAT_1438a3a94;
extern void FUN_1424be240(void*);
struct CoverEntry { unsigned short key, value; CoverEntry* next; };
struct CoverIterator {
    CoverEntry *entry, *end;
    bool Empty() const { return entry < end && !entry->next; }
    CoverIterator() : entry(0), end(0) {}
    CoverIterator(CoverEntry* first, unsigned size) : entry(0), end(0) {
        if (first) {
            entry = first;
            end = first + size;
            while (Empty()) ++entry;
        }
    }
    void Advance() { do { ++entry; } while (entry < end && !entry->next); }
};
struct CoverTable {
    unsigned reserved, capacity, freeCount, freeIndex;
    void *sentinel, *allocator;
    CoverEntry *entries;
    CoverTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1438a3a94), entries(0) {}
    ~CoverTable() { FUN_1424be240(this); }
    CoverIterator begin() const { return CoverIterator(entries,capacity); }
    CoverIterator end() const {
        CoverIterator pos;
        if (entries) pos.entry = pos.end = entries + capacity;
        return pos;
    }
    void SetAt(const unsigned short& key, const unsigned short& value) {
        unsigned crc;
        FUN_141b107a0(crc, key, 0);
        const unsigned hash = crc;
        struct NoOpPreviousValueFunctor {} handler;
        if (!FUN_1407447f0(this, entries, hash, key, value, &handler)) {
            do {
                FUN_140747b60(this);
            } while (!FUN_1407447f0(this, entries, hash, key, value, &handler));
        }
    }
};
struct CoverHashMap {
    void* policy;
    CoverTable table;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};
static inline void ReadPortals(BSPathingStreamRead& aStream, MeshArray<BSNavmeshTriangleDoorPortal>& DoorPortals) {
    unsigned portalCount;
    aStream.Read(portalCount);
    FUN_140748de0(&DoorPortals, portalCount);
    for (unsigned i = 0; i < portalCount; ++i) FUN_1425100e0(&DoorPortals[i], aStream);
}
struct BSNavmeshVertex;
class BSNavmesh {
    virtual ~BSNavmesh();
    unsigned refCount;
    BSTArray<struct BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<struct BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    MeshArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<struct BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    CoverHashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*, BSTArrayHeapAllocator> Obstacles;
    void* pTriangleToObstacleMap;
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    char Precuts[48], ActivePrecutsA[48], PortalSwapsA[48];
    BSTArray<struct DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    class BSNavmeshInfo* pNavmeshInfo;
    BSTArray<struct BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
public:
    void Read(BSPathingStreamRead&);
};
// src: PC_PDB_2019 0x1424af9c0
void BSNavmesh::Read(BSPathingStreamRead& aStream) {
    ScopedMemoryContext context(0x48);
    unsigned ifileVersion = 0;
    aStream.Read(ifileVersion);
    FUN_14248bfb0(aStream, &spParentCell);
    FUN_1424c06d0(aStream, &Vertices);
    FUN_1424c0600(aStream, &Triangles);
    FUN_1424c0590(aStream, &ExtraEdgeInfo);
    ReadPortals(aStream, DoorPortals);
    if (ifileVersion >= 13) {
        FUN_1424bca60(&aStream, &CoverArray);
        if (ifileVersion >= 15) {
            FUN_1424c0860(aStream, &CoverMap);
        } else {
            CoverHashMap* destination = &CoverMap;
            CoverHashMap tempCoverMap;
            FUN_1424c0860(aStream, &tempCoverMap);
            CoverTable& table = tempCoverMap.table;
            CoverIterator it = table.begin(), finish = table.end();
            while (it.entry != finish.entry) {
                unsigned short value = it.entry->value;
                // Older files reserve one low bit in the key. Leave room for a second.
                const unsigned short oldKey = it.entry->key;
                destination->table.SetAt(
                    static_cast<unsigned short>(((oldKey & 0xfffe) << 1) | (oldKey & 1)), value);
                it.Advance();
            }
        }
        if (ifileVersion >= 14) FUN_1424c0740(aStream, &WaypointsA);
    } else {
        MeshArray<unsigned short> tempArray;
        unsigned count;
        aStream.Read(count);
        tempArray.SetSize(count);
        for (unsigned i = 0; i < count; ++i) aStream.ReadUShort(tempArray[i]);
        for (unsigned i = 0; i < Triangles.size; ++i)
            static_cast<BSNavmeshTriangle*>(Triangles.data)[i].TriangleFlags &= 0xb000ffff;
    }
    FUN_14250cc30(&MeshGrid, aStream);
}
}   // namespace f4m_1424af9c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424afdf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1424afdf0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool HasPortals() const { return (TriangleFlags & 7) != 0; }
};

struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short sTriangle;
  unsigned char EdgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
  int eType;
  BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo {
public:
  unsigned NavMeshID;
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  void Clear() {
    if (data) {
      if (!__has_trivial_destructor(T)) {
        T *items = static_cast<T *>(data);
        for (unsigned i = 0; i < size; ++i)
          items[i].~T();
      }
      size = 0;
    }
    size = 0;
  }

  void Reserve(unsigned amount) {
    SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                 capacity, amount, sizeof(T));
  }

  void Add(const T &item) {
    unsigned pos = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                    capacity, sizeof(T));
    if (pos != ~0u)
      new (static_cast<T *>(QBuffer()) + pos) T(item);
  }
};

struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  struct EdgeLocation {
    const BSNavmeshTriangle *triangle;
    int edge;
    unsigned mask;
  };

  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;

  bool FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                           BSScrapArray<int> &arOUTPortalTriangleIndicesA);
};

// src: PC_PDB_2019 0x1424afdf0
bool BSNavmesh::FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                                    BSScrapArray<int> &arOUTPortalTriangleIndicesA) {
  arOUTPortalTriangleIndicesA.Clear();
  arOUTPortalTriangleIndicesA.Reserve(100);
  const unsigned short count = static_cast<unsigned short>(Triangles.size);

  for (unsigned short i = 0; i < count; ++i) {
    const BSNavmeshTriangle &tri = static_cast<const BSNavmeshTriangle *>(Triangles.data)[i];
    const unsigned &flags = tri.TriangleFlags;
    if ((static_cast<unsigned char>(flags >> 5) & 1) || !tri.HasPortals())
      continue;

    const unsigned edgeFlags = flags;
    for (int edge = 0; edge < 3; ++edge) {
      EdgeLocation location = { &tri, edge, 1u << edge };
      if (edgeFlags & location.mask) {
        const int index = i;
        const BSNavmeshEdgeExtraInfo *info =
            static_cast<const BSNavmeshEdgeExtraInfo *>(ExtraEdgeInfo.data);
        if (info[location.triangle->Triangles[location.edge]].eType != -1 &&
            info[tri.Triangles[edge]].Portal.OtherMeshID == apNavMeshInfo->NavMeshID) {
          arOUTPortalTriangleIndicesA.Add(index);
          break;
        }
      }
    }
  }

  return arOUTPortalTriangleIndicesA.size > 0;
}
}   // namespace f4m_1424afdf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
