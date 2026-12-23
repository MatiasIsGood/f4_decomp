// src/f4staging/f4blk_141960000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1419620a0
namespace f4m_1419620a0 {
// Havok geometry processing: triangulator destructor.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;  // src: Havok
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing
{
    // src: Havok (class name)
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        // src: PC_PDB_2019 (member of hkGeometryProcessing::PoolAllocator)
        ~PoolAllocator();

        uint64_t unk00;
        uint64_t unk08;
    };
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (class name)
    template <class T, class Base, class Allocator>
    struct List {
        // src: Havok (class name)
        struct Item : Base {
            T* m_prev;  // src: reasoned name
            T* m_next;  // src: reasoned name
        };

        ~List() { reset(); }

        // src: PC_PDB_2019 (member of hkgpAbstractMeshDefinitions::List)
        void reset();

        Allocator m_allocator;  // src: reasoned name
        T* m_used;              // src: reasoned name
    };
}

// src: Havok (class name)
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual ~hkgpAbstractMesh() {}

    typename Vertex::List m_vertices;     // src: Havok
    typename Triangle::List m_triangles;  // src: Havok
};

// src: Havok (class name)
struct hkgpTriangulatorBase {
    // src: Havok (class name)
    struct VertexBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    struct TriangleBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    template <class Allocator>
    struct DefaultEdgeData {
        uint32_t unk00;
    };

    // src: Havok (class name)
    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy {
        // src: PC_PDB_2019 (member of hkgpTriangulatorBase::SparseEdgeDataPolicy)
        ~SparseEdgeDataPolicy();

        uint64_t unk00;
    };
};

// src: reasoned name (16-byte entry of the triangulator's work array)
struct hkgpTriangulatorEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
template <class Allocator, class VertexBase, class TriangleBase, class EdgeData, class EdgeDataPolicy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkReferencedObject {
public:
    struct Vertex;
    struct Triangle;

    // src: Havok (class name)
    struct Edge {
        Triangle* m_triangle;  // src: reasoned name
        uint32_t m_index;      // src: reasoned name
    };

    typedef hkgpAbstractMeshDefinitions::List<Vertex, VertexBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > VertexItemList;  // src: reasoned name
    typedef typename VertexItemList::Item ItemBase;  // src: reasoned name

    // src: Havok (class name)
    struct Vertex : ItemBase {
        typedef hkgpAbstractMeshDefinitions::List<Vertex, ItemBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > List;  // src: reasoned name
    };

    // src: Havok (class name)
    struct Triangle : TriangleBase {
        typedef hkgpAbstractMeshDefinitions::List<Triangle, ItemBase, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator> > List;  // src: reasoned name
    };

    virtual ~hkgpTriangulatorType();

    // src: PC_PDB_2019 (member of hkgpTriangulatorType)
    void reset(bool full);

    hkgpAbstractMesh<Edge, Vertex, Triangle, Allocator> m_mesh;  // src: Havok
    hkArray<hkgpTriangulatorEntry, Allocator> unk50;
    struct
    {
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0a0;
        uint64_t unk0a8;
        uint64_t unk0b0;
        uint64_t unk0b8;
        uint64_t unk0c0;
        uint64_t unk0c8;
        uint64_t unk0d0;
        uint64_t unk0d8;
        uint64_t unk0e0;
        uint64_t unk0e8;
        uint64_t unk0f0;
        uint64_t unk0f8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
        uint64_t unk138;
        uint64_t unk140;
        uint64_t unk148;
        uint64_t unk150;
        uint64_t unk158;
        uint64_t unk160;
        uint64_t unk168;
        uint64_t unk170;
        uint64_t unk178;
        uint64_t unk180;
        uint64_t unk188;
        uint64_t unk190;
        uint64_t unk198;
        uint64_t unk1a0;
        uint64_t unk1a8;
        uint64_t unk1b0;
        uint64_t unk1b8;
        uint64_t unk1c0;
        uint64_t unk1c8;
        uint64_t unk1d0;
        uint64_t unk1d8;
        uint64_t unk1e0;
        uint64_t unk1e8;
        uint64_t unk1f0;
        uint64_t unk1f8;
        uint64_t unk200;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2a0;
        uint64_t unk2a8;
        uint64_t unk2b0;
        uint64_t unk2b8;
        uint64_t unk2c0;
        uint64_t unk2c8;
        uint64_t unk2d0;
        uint64_t unk2d8;
        uint64_t unk2e0;
        uint64_t unk2e8;
        uint64_t unk2f0;
        uint64_t unk2f8;
        uint64_t unk300;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint64_t unk380;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3a0;
        uint64_t unk3a8;
        uint64_t unk3b0;
        uint64_t unk3b8;
        uint64_t unk3c0;
        uint64_t unk3c8;
        uint64_t unk3d0;
        uint64_t unk3d8;
        uint64_t unk3e0;
        uint64_t unk3e8;
        uint64_t unk3f0;
        uint64_t unk3f8;
        uint64_t unk400;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
    } unk60;
    EdgeDataPolicy m_edgeDataPolicy;  // src: reasoned name
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    hkgpDefaultTriangulator;

// src: PC_PDB_2019 0x1419620a0
template <>
hkgpDefaultTriangulator::~hkgpTriangulatorType()
{
    reset(true);
}
}   // namespace f4m_1419620a0

// @f4 0x141962150
namespace f4m_141962150 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hkgpMesh;
namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_data[9];
};
struct ConcaveEdgeJob {
    ~ConcaveEdgeJob();
    const hkgpMesh* m_mesh;                                         // 00
    hkArray<Segment, hkContainerHeapAllocator> m_segments;          // 08
    hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;          // 18
};
}

// src: PC_PDB_2019 0x141962150
hkgpMeshInternals::ConcaveEdgeJob::~ConcaveEdgeJob() {
}
}   // namespace f4m_141962150

// @f4 0x1419621e0
namespace f4m_1419621e0 {
// src: PC_PDB_2019 0x1419621e0

class hkMemoryAllocator;
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((void (*)(hkMemoryAllocator*, void*, int))(*(void***)&DAT_14382a4d0)[4])(
                &DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkgpTriangulatorBase {
public:
    template <typename Allocator = hkContainerHeapAllocator>
    struct DefaultEdgeData {
        hkArray<uint64_t, Allocator> m_data;
        char pad[16];
    };

    template <typename TEDGE>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            uint64_t m_valid;
            TEDGE m_value;
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
            ~EdgeDataState();
        };
    };
};

// src: PC_PDB_2019 0x1419621e0
hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState::~EdgeDataState() {
}
}   // namespace f4m_1419621e0
