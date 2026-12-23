// src/f4staging/f4blk_141f00000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f0dac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f0dac0 {
// src: rebuilt from the listing and PDB layouts (hkcdPlanarGeometry.cpp is not in the SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct hkcdPlanarGeometryPrimitives_Plane;
}
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d,hkContainerHeapAllocator>
    {
        virtual ~VertexStorage();   // slot 0 (+0x0)
    };
    void weldPlanes(hkArray<int,hkContainerHeapAllocator> * planeRemapTable);   // the target
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection * newPlanes, int const * __restrict planeRemapTable);   // callee 0x141f0f820
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
};
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();   // slot 0 (+0x0)
    hkcdPlanarGeometryPlanesCollection(hkcdPlanarGeometryPlanesCollection const & other);   // callee 0x141f229d0
    void weldPlanes(hkArray<int,hkContainerHeapAllocator> * planesRemapTableOut);   // callee 0x141f24170
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
};
namespace hkcdPlanarGeometryPrimitives {
    struct hkcdPlanarGeometryPrimitives_Plane
    {
        hkInt64Vector4 m_iEqn;   // 0x0
        hkVector4d m_dEqn;   // 0x20
    };
}
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
namespace hkcdPlanarGeometryPrimitives {
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
    };
}
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
};
struct _LIST_ENTRY
{
    _LIST_ENTRY* Flink;   // 0x0
    _LIST_ENTRY* Blink;   // 0x8
};
struct _RTL_CRITICAL_SECTION_DEBUG
{
    unsigned short Type;   // 0x0
    unsigned short CreatorBackTraceIndex;   // 0x2
    _RTL_CRITICAL_SECTION* CriticalSection;   // 0x8
    _LIST_ENTRY ProcessLocksList;   // 0x10
    unsigned long EntryCount;   // 0x20
    unsigned long ContentionCount;   // 0x24
    unsigned long Flags;   // 0x28
    unsigned short CreatorBackTraceIndexHigh;   // 0x2c
    unsigned short SpareWORD;   // 0x2e
};



// Local volatile-qualified refcount helpers (lever: the SDK declares the count volatile).
namespace {
    struct RefAccess : public hkReferencedObject {
        static void del(const hkReferencedObject* o) { static_cast<const RefAccess*>(o)->deleteThisReferencedObject(); }
    };
    __forceinline bool casV(hkUint32 volatile* address, const hkUint32& oldValue, const hkUint32& newValue)
    {   // SDK hkAtomicPrimitives.h:22 (compareAndSwap takes T volatile*), hkAtomicPrimitives_Win32.inl:33 and :38
        return _InterlockedCompareExchange((long volatile*)address, (long)newValue, (long)oldValue) == (long)oldValue;
    }
    __forceinline void addRefV(const hkReferencedObject* o)
    {
        if (o->getMemorySizeAndFlags() != 0)
        {
            hkUint32 volatile* addr = (hkUint32 volatile*)((char*)o + 8);   // SDK hkReferencedObject.inl:105
            hkUint32 oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) + 1) & 0xFFFF);
            } while (!casV(addr, oldVal, newVal));
        }
    }
    __forceinline void removeRefV(const hkReferencedObject* o)
    {
        if (o->getMemorySizeAndFlags() != 0)
        {
            hkUint32 volatile* addr = (hkUint32 volatile*)((char*)o + 8);   // SDK hkReferencedObject.inl:133
            hkUint32 oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (!casV(addr, oldVal, newVal));
            if ((newVal & 0xFFFF) == 0) RefAccess::del(o);
        }
    }
}

void hkcdPlanarGeometry::weldPlanes(hkArray<int,hkContainerHeapAllocator>* planeRemapTable)
{
    hkcdPlanarGeometryPlanesCollection oldPlanes(*m_planes);
    hkArray<int,hkContainerHeapAllocator> remapTable;
    hkArray<int,hkContainerHeapAllocator>* remap = planeRemapTable ? planeRemapTable : &remapTable;
    m_planes->weldPlanes(remap);
    hkcdPlanarGeometryPlanesCollection* newPlanes = m_planes;
    addRefV(newPlanes);
    hkReferencedObject* op = &oldPlanes;
    addRefV(op);
    hkcdPlanarGeometryPlanesCollection* prev = m_planes;
    if (prev) removeRefV(prev);
    m_planes.unsetAndDontDecrementRefCount();
    m_planes.setAndDontIncrementRefCount(&oldPlanes);
    setPlanesCollection(newPlanes, remap->begin());
    removeRefV(newPlanes);
}
}   // namespace f4m_141f0dac0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
