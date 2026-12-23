// src/f4staging/f4blk_141ef0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141efb750
namespace f4m_141efb750 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    struct GeomSource {
        ~GeomSource();
        uint8_t unk00[0x18];
    };

    virtual ~hkcdPlanarCsgOperand();

    hkRefPtr<hkReferencedObject> m_solid;
    hkRefPtr<hkReferencedObject> m_danglingGeometry;
    hkRefPtr<hkReferencedObject> m_regions;
    hkObjArray<GeomSource> m_geomSources;
    hkRefPtr<hkReferencedObject> m_extra;
};

// src: PC_PDB_2019 0x141efb750
hkcdPlanarCsgOperand::~hkcdPlanarCsgOperand() {
    m_extra.setNull();
    m_regions.setNull();
    m_solid.setNull();
}
}   // namespace f4m_141efb750

// @f4 0x141efb9c0
namespace f4m_141efb9c0 {
// Getting the operand's convex cell tree, building it when there is none (or when its connectivity setting does not
// match and a rebuild was asked for): a new cell geometry on the solid's planes, a new cell tree over it, then the
// tree is built from the solid.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

// hkReferencedObject's class allocator, reading the router through the TLS placeholder.
class hkcdPlanarEntityBase : public hkReferencedObject
{
public:
    void* operator new(hk_size_t nbytes)
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap().blockAlloc(static_cast<int>(nbytes));
    }
    void operator delete(void* p, hk_size_t nbytes)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap().blockFree(p, static_cast<int>(nbytes));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkcdPlanarEntityBase
{
public:
    hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection, int initialPolyCapacity,
                       hkcdPlanarEntityDebugger* debugger);

    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    void* m_unk18;
    hkcdPlanarGeometryPlanesCollection* m_planes;

    hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { return m_planes; }
    hkcdPlanarEntityDebugger* accessDebugger() { return m_debugger; }
};

class hkcdConvexCellsTree3D : public hkcdPlanarEntityBase
{
public:
    hkcdConvexCellsTree3D(hkcdPlanarGeometry* geom, bool withConnectivity);
    void buildFromSolid(hkcdPlanarSolid* solid);

    hkUint8 m_unk10[0x30];
    bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // the three remaining fields' names are not known
        int m_unk0C;
        int m_unk10;
    };

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141efb9c0
hkcdConvexCellsTree3D* hkcdPlanarCsgOperand::getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch)
{
    if (!m_regions || (rebuildIfConnectivityDoesntMatch && m_regions->m_buildCellConnectivity != withConnectivity))
    {
        hkcdPlanarGeometry* cellsGeom = new hkcdPlanarGeometry(m_solid->accessPlanesCollection(), 0, m_solid->accessDebugger());
        m_regions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(cellsGeom, withConnectivity));
        cellsGeom->removeReference();
        m_regions->buildFromSolid(m_solid);
    }
    return m_regions;
}
}   // namespace f4m_141efb9c0

// @f4 0x141efbc40
namespace f4m_141efbc40 {
extern "C" {
extern unsigned long DAT_145b02960;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdConvexCellsTree3D;

struct HkRefBase {
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
};

inline void releaseRef(HkRefBase* obj)
{
    if (obj->immortalFlags != 0) {
        for (;;) {
            unsigned int oldRef = *(unsigned int*)&obj->refCount;
            unsigned int newRef = (oldRef & 0xffff0000u) | ((oldRef - 1u) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&obj->refCount, (long)newRef, (long)oldRef) == (long)oldRef) {
                if (!(newRef & 0xffffu)) {
                    void** const vt = obj->vftable;
                    ((void(__fastcall*)(HkRefBase*))vt[3])(obj);
                }
                return;
            }
        }
    }
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
    char reserved[0x28];

    hkcdPlanarGeometryPlanesCollection();
};

// The global Havok allocator used by hkArray's deallocation.
struct HkAllocatorGlobal {
    void** vftable;
    char reserved[0x28];
};
extern "C" HkAllocatorGlobal DAT_14382a4d0;

namespace hkcdPlanarGeometryPolygonCollection {
struct PolygonIdDiscriminant {};
}
namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
}
struct hkContainerHeapAllocator {};

template <typename T, unsigned int N, typename D>
struct hkHandle {
    T value;
};

template <typename T, typename A>
class hkArray {
public:
    T* data;
    int size;
    int capacity;

    hkArray() : data(nullptr), size(0), capacity((int)0x80000000) {}

    ~hkArray()
    {
        const int cap = capacity;
        size = 0;
        if (cap >= 0) {
            void** const vt = DAT_14382a4d0.vftable;
            ((void(__fastcall*)(HkAllocatorGlobal*, T*, int))vt[4])(&DAT_14382a4d0, data,
                                                                   (cap & 0x3fffffff) * (int)sizeof(T));
        }
        data = nullptr;
        capacity = (int)0x80000000;
    }
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 0x0fffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometry {
public:
    char reserved[0x28];
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int, hkcdPlanarEntityDebugger* dbg);
    virtual ~hkcdPlanarGeometry();
    void getAllPolygons(hkArray<PolygonId, hkContainerHeapAllocator>& ids) const;
    void getAllPolygonsPlanes(hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                              hkArray<PlaneId, hkContainerHeapAllocator>& planeIds, bool computeUnused) const;
};

class hkPseudoRandomGenerator {
public:
    int seed;
    int state;
    hkPseudoRandomGenerator(int s) : seed(s), state(s) {}
};

class hkcdPlanarSolid {
public:
    void computeBoundary(hkcdConvexCellsTree3D* tree, hkcdPlanarGeometry& geom, hkcdPlanarEntityDebugger* dbg);
    void clear();
    void buildTree(hkcdPlanarGeometry& geom,
                   hkPseudoRandomGenerator& rng,
                   hkArray<PlaneId, hkContainerHeapAllocator>& planeIds,
                   hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                   bool deleteInput,
                   hkcdPlanarEntityDebugger* dbg);
};

class hkReferencedObject {
public:
    void** vftable;
    char reserved[8];
};

class hkcdConvexCellsTree3D;

// src: PC_PDB_2019 0x141efbc40
class hkcdPlanarCsgOperand {
public:
    hkReferencedObject base;
    void* m_geometry;
    void* m_danglingGeometry;
    hkcdPlanarSolid* m_solid;
    char m_geomSources[16];
    hkcdConvexCellsTree3D* m_regions;

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool, bool);
    void simplifyFromBoundaries();
};

void hkcdPlanarCsgOperand::simplifyFromBoundaries()
{
    void* tls = TlsGetValue(DAT_145b02960);
    void* allocator = *(void**)((char*)tls + 0x58);
    void** allocVt = *(void***)allocator;
    void* mem = ((void*(__fastcall*)(void*, size_t))allocVt[1])(allocator, 0x40);

    hkcdPlanarGeometryPlanesCollection* planes = mem ? new (mem) hkcdPlanarGeometryPlanesCollection() : nullptr;

    hkcdPlanarGeometry boundaries(planes, 0, nullptr);
    releaseRef((HkRefBase*)planes);

    hkcdPlanarSolid* solid = m_solid;
    solid->computeBoundary(getOrCreateConvexCellTree(true, true), boundaries, nullptr);

    hkArray<PolygonId, hkContainerHeapAllocator> polygonIds;
    boundaries.getAllPolygons(polygonIds);
    if (polygonIds.size != 0) {
        hkArray<PlaneId, hkContainerHeapAllocator> planeIds;
        boundaries.getAllPolygonsPlanes(polygonIds, planeIds, false);
        hkPseudoRandomGenerator rng(13);
        m_solid->clear();
        m_solid->buildTree(boundaries, rng, planeIds, polygonIds, false, nullptr);
    }

    if (m_regions)
        releaseRef((HkRefBase*)m_regions);
    m_regions = nullptr;
}
}   // namespace f4m_141efbc40
