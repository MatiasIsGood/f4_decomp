// src/f4staging/f4blk_141fd0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141fdd9d0
namespace f4m_141fdd9d0 {
// src: PC_PDB_2019 0x141fdd9d0

class hkcdPlanarEntityDebugger;

// Havok's reference-counted base object. The reference count and the
// memory-size flags share one 32-bit word at +0x8.
class hkReferencedObject
{
public:
    hkReferencedObject()
    {
        m_referenceCount = 1;
        m_memSizeAndFlags = 0xffff;
    }

    virtual ~hkReferencedObject();
    virtual void getClassType();
    virtual void calcContentStatistics();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags == 0)
            return;

        long oldValue;
        long newValue;
        do
        {
            oldValue = m_referenceCountAndFlags;
            newValue = (long)(((unsigned long)oldValue & 0xffff0000UL) |
                              (((unsigned long)oldValue + 1) & 0xffffUL));
        } while (_InterlockedCompareExchange(&m_referenceCountAndFlags, newValue, oldValue) != oldValue);
    }

    union
    {
        long m_referenceCountAndFlags;   // 0x08
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// A counted pointer to a Havok object; keeping one adds a reference.
template <typename T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p != 0)
            p->addReference();
        m_pntr = p;
    }

    T* m_pntr;
};

// The plane collection a vertex geometry is built from.
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();
};

// The debugger an entity reports to.
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntityDebugger();
};

// Havok's planar entity base: a reference to its debugger.
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger)
        : m_debugger(debugger)
    {
    }

    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArray
{
public:
    hkArray()
        : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000)
    {
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

// The polygon collection's base; its constructor is out of line.
class _FUN_141fdd950
{
public:
    _FUN_141fdd950();
    virtual ~_FUN_141fdd950();
};

// The vertex geometry: vertices, lines and edges plus the polygon collection.
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    class VPolygonCollection : public _FUN_141fdd950
    {
    public:
        virtual ~VPolygonCollection();
    };

    struct Vertex
    {
        float m_coordinates[4];
    };

    struct Line
    {
        unsigned short m_start;
        unsigned short m_end;
    };

    struct Edge
    {
        unsigned short m_vertices[2];
        unsigned short m_faces[2];
    };

    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                       hkcdPlanarEntityDebugger* debugger);

    virtual ~hkcdVertexGeometry();

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;        // 0x18
    hkArray<Vertex> m_vertices;                                   // 0x20
    hkArray<Line> m_lines;                                        // 0x30
    hkArray<Edge> m_edges;                                        // 0x40
    VPolygonCollection m_polys;                                   // 0x50
};

hkcdVertexGeometry::hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                                       hkcdPlanarEntityDebugger* debugger)
    : hkcdPlanarEntity(debugger)
    , m_planes(planesCollection)
    , m_vertices()
    , m_lines()
    , m_edges()
    , m_polys()
{
}
}   // namespace f4m_141fdd9d0

// @f4 0x141fddac0
namespace f4m_141fddac0 {
// src: PC_PDB_2019 0x141fddac0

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

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem32 {
    uint8_t b[32];
};

struct Elem16 {
    uint8_t b[16];
};

class hkcdVertexGeometry : public hkReferencedObject {
public:
    virtual ~hkcdVertexGeometry();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkPodArray<Elem32> m_unk20;           // +0x20
    hkPodArray<Elem16> m_unk30;           // +0x30
    hkPodArray<Elem16> m_unk40;           // +0x40
    hkBaseObject m_sub50;                 // +0x50
    uint64_t unk58;                       // +0x58
    hkPodArray<uint32_t> m_unk60;         // +0x60
};

hkcdVertexGeometry::~hkcdVertexGeometry() {
}
}   // namespace f4m_141fddac0
