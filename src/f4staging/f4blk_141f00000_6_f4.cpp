// src/f4staging/f4blk_141f00000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f062d0
namespace f4m_141f062d0 {
class hkcdPlanarEntityDebugger : public hkReferencedObject {};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
    explicit hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger):m_debugger(debugger){}
    virtual ~hkcdPlanarEntity();
};
namespace hkcdPlanarGeometryPrimitives {
template<int Bits> class Collection : public hkReferencedObject {
public:
    hkArray<int> m_storage;
    unsigned int m_primaryBitmap;
    unsigned int m_secondaryBitmaps[26];
    unsigned int m_freeBlocks[26][32];
    void create(int count);
};
}
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    hkcdPlanarGeometryPolygonCollection();
};
extern "C" hkcdPlanarGeometryPolygonCollection* FUN_141f2a7e0(hkcdPlanarGeometryPolygonCollection*);
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    struct VertexStorage : public hkReferencedObject,public hkArray<hkVector4d> {
        using hkReferencedObject::operator new;
        using hkReferencedObject::operator delete;
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,int initialPolyCapacity,hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarGeometry();
};

// src: PC_PDB_2019 0x141f062d0
hkcdPlanarGeometry::hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
    int initialPolyCapacity,hkcdPlanarEntityDebugger* debugger)
    :hkcdPlanarEntity(debugger),m_planes(planesCollection),m_polys(0),m_vertices(0) {
    void* memory=
        hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarGeometryPolygonCollection));
    hkcdPlanarGeometryPolygonCollection* polygons;
    if(memory) polygons=FUN_141f2a7e0(static_cast<hkcdPlanarGeometryPolygonCollection*>(memory));
    else polygons=0;
    m_polys.setAndDontIncrementRefCount(polygons);
    m_vertices.setAndDontIncrementRefCount(new VertexStorage());
    if(initialPolyCapacity) m_polys->create(initialPolyCapacity);
}



}   // namespace f4m_141f062d0

// @f4 0x141f06580
namespace f4m_141f06580 {
namespace hkcdPlanarGeometryPrimitives {
    template <int Bits> class Collection;
    template <> class Collection<28> : public hkReferencedObject {
    public:
        // The collection constructor and copy routine manage this storage.
        unsigned char m_collectionStorage[3456];
        void copy(const Collection& other);
    };
}
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {};
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {};
hkcdPlanarGeometryPolygonCollection* FUN_141f2a7e0(hkcdPlanarGeometryPolygonCollection* collection);

class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntity(const hkcdPlanarEntity& other) : hkReferencedObject(other), m_entityData(other.m_entityData) {}
    hkRefPtr<hkReferencedObject> m_entityData;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d> {
        using hkReferencedObject::operator new;
        using hkReferencedObject::operator delete;
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
    hkcdPlanarGeometry(const hkcdPlanarGeometry& other);
};

// src: PC_PDB_2019 0x141f06580
hkcdPlanarGeometry::hkcdPlanarGeometry(const hkcdPlanarGeometry& other)
    : hkcdPlanarEntity(other), m_planes(other.m_planes) {
    void* polygonMemory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkcdPlanarGeometryPolygonCollection));
    hkcdPlanarGeometryPolygonCollection* polygons = polygonMemory
        ? FUN_141f2a7e0(static_cast<hkcdPlanarGeometryPolygonCollection*>(polygonMemory)) : 0;
    m_polys.setAndDontIncrementRefCount(polygons);
    m_vertices.setAndDontIncrementRefCount(new VertexStorage());
    m_polys->copy(*other.m_polys);
    m_vertices->append(*other.m_vertices);
}
}   // namespace f4m_141f06580

// @f4 0x141f067c0
namespace f4m_141f067c0 {
// src: PC_PDB_2019 0x141f067c0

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

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkcdPlanarGeometry : public hkReferencedObject {
public:
    virtual ~hkcdPlanarGeometry();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkRefPtr<hkReferencedObject> m_unk20; // +0x20
    hkRefPtr<hkReferencedObject> m_unk28; // +0x28
};

hkcdPlanarGeometry::~hkcdPlanarGeometry() {
    m_unk18.setNull();
    m_unk20.setNull();
}
}   // namespace f4m_141f067c0
