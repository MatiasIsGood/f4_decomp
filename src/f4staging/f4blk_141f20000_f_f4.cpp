// src/f4staging/f4blk_141f20000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f2f200
namespace f4m_141f2f200 {
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
}

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
};
class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant;
};
typedef hkHandle<unsigned,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
typedef hkHandle<unsigned,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkArray<PolygonId> Polygons;
class hkcdPlanarEntity : public hkReferencedObject {
    hkcdPlanarEntityDebugger *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *,const int *__restrict);
    void appendGeometryPolygons(const hkcdPlanarGeometry &,const Polygons &,bool,Polygons &,int);
    void keepPolygons(const Polygons &);
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
public:
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;
    void collectSolidCells(hkArray<CellId> &) const;
    void extractBoundaryPolygonsFromCellIds(const hkArray<CellId> &,hkcdPlanarGeometry &,Polygons &);
    void getUniquePolygonIdsFromCellIds(const hkArray<CellId> &,Polygons &);
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
}
extern void FUN_141f346f0(Polygons *, Polygons &);

class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned,0xffffffff,NodeIdDiscriminant> NodeId;
  void *m_nodes;
  hkcdPlanarGeometryPlanesCollection *m_planes;
  NodeId m_rootNodeId;
protected:
  void classifyPolygons(hkcdPlanarGeometry &,NodeId,const Polygons &,Polygons &,Polygons &,Polygons &,ArrayMgr &) const;
public:
  void computeBoundary(hkcdConvexCellsTree3D *,hkcdPlanarGeometry &,hkcdPlanarEntityDebugger *);
};
// src: PC_PDB_2019 0x141f2f200
void hkcdPlanarSolid::computeBoundary(hkcdConvexCellsTree3D *cellGraph,hkcdPlanarGeometry &boundaryGeomOut,hkcdPlanarEntityDebugger *debugger) {
    boundaryGeomOut.setPlanesCollection(m_planes,0);
    if (cellGraph->m_buildCellConnectivity) {
        hkArray<CellId> solidCellIds;
        cellGraph->collectSolidCells(solidCellIds);
        Polygons boundaryPolygonsIds;
        cellGraph->extractBoundaryPolygonsFromCellIds(solidCellIds,boundaryGeomOut,boundaryPolygonsIds);
    } else {
        hkArray<CellId> solidCellIds;
        cellGraph->collectSolidCells(solidCellIds);
        Polygons cellPolys;
        cellGraph->getUniquePolygonIdsFromCellIds(solidCellIds,cellPolys);
        {
            Polygons insidePolys,boundaryPolys,outsidePolys,geomOutPolys;
            boundaryGeomOut.appendGeometryPolygons(*cellGraph->m_mesh,cellPolys,false,geomOutPolys,0);
            {
                ArrayMgr mgr;
                mgr.clear();
                classifyPolygons(boundaryGeomOut,m_rootNodeId,geomOutPolys,insidePolys,boundaryPolys,outsidePolys,mgr);
            }
            FUN_141f346f0(&cellPolys,boundaryPolys);
        }
        hkAlgorithm::quickSort(cellPolys.begin(),cellPolys.getSize());
        boundaryGeomOut.keepPolygons(cellPolys);
    }
}
}   // namespace f4m_141f2f200

// @f4 0x141f2f700
namespace f4m_141f2f700 {
// Havok planar solid: prints every node of the BSP tree to the report stream.

typedef unsigned int hkUint32;

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    // src: PC_PDB_2019 0x14175c1a0
    void printf(const char* format, ...);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok SDK
    int16_t m_referenceCount;    // src: Havok SDK
};

class hkStreamWriter;

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174d6a0
    hkOstream& operator<<(const hkStringBuf& str);

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkErrStream : public hkOstream {
public:
    // src: PC_PDB_2019 0x1416de070
    hkErrStream(void* buffer, int bufferSize);
    // src: PC_PDB_2019 0x1416de130
    virtual ~hkErrStream();
};

// src: PC_PDB_2019 (class name)
class hkError {
public:
    // src: PC_PDB_2019 0x1416ddf70
    static int messageReport(int id, const char* description, const char* file, int line);
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(TYPE i) : m_value(i) {}

    TYPE value() const { return m_value; }
    bool isValid() const { return m_value != INVALID_VALUE; }
    static hkHandle invalid() { return hkHandle(INVALID_VALUE); }

    TYPE m_value;
};

// src: Havok (namespace name)
namespace hkcdPlanarGeometryPrimitives {
    // src: Havok
    enum {
        FLIPPED_PLANE_FLAG = 1 << 28,   // src: reasoned name
        NUM_BOUNDING_PLANES = 6,        // src: reasoned name
        INVALID_PLANE_ID = 0x0FFFFFFF   // src: reasoned name
    };

    struct PlaneIdDiscriminant;
    typedef hkHandle<hkUint32, INVALID_PLANE_ID, PlaneIdDiscriminant> PlaneId;
}

extern const char DAT_142ea1fd0[];  // node print format

// src: PC_PDB_2019 (class name)
class hkcdPlanarSolid : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct Node {
        hkUint32 m_parent;   // src: reasoned name
        hkUint32 m_left;     // src: reasoned name
        hkUint32 m_right;    // src: reasoned name
        hkUint32 unk0C;
        hkcdPlanarGeometryPrimitives::PlaneId m_planeId;  // src: reasoned name
        hkUint32 m_typeAndFlags;  // src: reasoned name
        hkUint32 m_data;          // src: reasoned name
    };

    // src: PC_PDB_2019 (class name)
    struct NodeStorage : public hkReferencedObject {
        hkArray<Node, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };

    void dbgPrint() const;

    void* m_planes;          // src: reasoned name
    NodeStorage* m_nodes;    // src: reasoned name
};

// src: PC_PDB_2019 0x141f2f700
void hkcdPlanarSolid::dbgPrint() const
{
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkStringBuf strb;
    for (int k = 0; k < m_nodes->m_storage.getSize(); k++) {
        const Node& node = m_nodes->m_storage[k];
        const PlaneId& nodePlaneId = node.m_planeId;
        const int planeIdx = nodePlaneId.isValid()
            ? int((nodePlaneId.value() & ~hkUint32(hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)) - hkcdPlanarGeometryPrimitives::NUM_BOUNDING_PLANES)
            : int(hkcdPlanarGeometryPrimitives::INVALID_PLANE_ID);
        const PlaneId printedId = nodePlaneId.isValid()
            ? PlaneId((nodePlaneId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) | planeIdx)
            : PlaneId::invalid();
        strb.printf(DAT_142ea1fd0, k, node.m_parent, node.m_left, node.m_right, printedId.value(), planeIdx, node.m_typeAndFlags, node.m_data);

        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << strb;
        hkError::messageReport(-1, reportBuf, "DataStructures\\Planar\\Solid\\hkcdPlanarSolid.cpp", 1472);
    }
}
}   // namespace f4m_141f2f700
