// src/f4staging/f4blk_141f00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f0ba40
namespace f4m_141f0ba40 {
// src: PC_PDB_2019 0x141f0ba40
// hkcdPlanarGeometry::removePolygons: free the storage block of every given polygon, last one first.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    const T* begin() const { return m_data; }
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hkReferencedObject
{
    void* m_vfptr;
    unsigned int m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        void blockFree(unsigned int blockAddr, unsigned int blockSize);

        hkArray<unsigned int> m_storage;
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        END_PAYLOAD_FLAG = 0x20000000
    };

    // Number of words used by a polygon: its words up to and including the one marked with the end flag.
    unsigned int getPolygonSize(PolygonId polyId) const
    {
        const unsigned int polyAddr = polyId.value();
        const unsigned int* ptr = m_storage.begin() + polyAddr;
        unsigned int endAddr = polyAddr;
        unsigned int isLast;
        do
        {
            isLast = *ptr & END_PAYLOAD_FLAG;
            endAddr++;
            ptr++;
        } while (!isLast);
        return endAddr - polyAddr;
    }

    void destroyPolygon(PolygonId polyId) { blockFree(polyId.value(), getPolygonSize(polyId)); }
};

struct hkcdPlanarGeometryPlanesCollection;
struct hkContainerHeapAllocator;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;

    void removePolygons(const hkArray<PolygonId>& polygonIds);

    hkcdPlanarGeometryPlanesCollection* m_planes;
    hkcdPlanarGeometryPolygonCollection* m_polys;
    VertexStorage* m_vertices;
};

void hkcdPlanarGeometry::removePolygons(const hkArray<PolygonId>& polygonIds)
{
    for (int k = polygonIds.getSize() - 1; k >= 0; k--)
    {
        m_polys->destroyPolygon(polygonIds[k]);
    }
}
}   // namespace f4m_141f0ba40

// @f4 0x141f0bab0
namespace f4m_141f0bab0 {
namespace hkcdPlanarGeometryPrimitives
{
template <int DataBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 index, hkUint32 size);

protected:
    enum : hkUint32
    {
        FREE_BLOCK = 0x80000000u,
        BLOCK_END = 0x40000000u,
        PAYLOAD_END = 0x20000000u
    };
    enum { SENTINEL_SIZE = 4 };
    __forceinline int getPrevAllocatedBlock(int index) const
    {
        do
        {
            const hkUint32 block = index;
            if (m_storage[block - 1] & FREE_BLOCK)
            {
                index -= m_storage[block - 2];
            }
            else
            {
                for (index -= 2; index >= 0 && !(m_storage[index] & BLOCK_END); --index)
                {
                }
                ++index;
            }
        } while (index > 0 && (m_storage[index] & FREE_BLOCK));
        return index;
    }

    __forceinline hkUint32 getPayloadSize(hkUint32 index) const
    {
        int end = index;
        const hkUint32* p = m_storage.begin() + index;
        do
        {
            ++end;
        } while (!(*p++ & PAYLOAD_END));
        return static_cast<hkUint32>(end - index);
    }

    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline PolygonId getLastPolygon() const
    {
        return PolygonId(getPrevAllocatedBlock(m_storage.getSize() - SENTINEL_SIZE));
    }

    __forceinline PolygonId getPrevPolygon(PolygonId polygon) const
    {
        return PolygonId(getPrevAllocatedBlock(polygon.value()));
    }

    __forceinline void freePolygon(PolygonId polygon)
    {
        const hkUint32 index = polygon.value();
        blockFree(index, getPayloadSize(index));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    void keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep);

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

// src: PC_PDB_2019 0x141f0bab0
void hkcdPlanarGeometry::keepPolygons(const hkArray<PolygonId, hkContainerHeapAllocator>& polygonsToKeep)
{
    PolygonId polygon = m_polygons->getLastPolygon();
    int keepIndex = polygonsToKeep.getSize() - 1;
    while (keepIndex >= 0)
    {
        if (!polygon.isValid())
        {
            return;
        }

        const PolygonId keep = polygonsToKeep[keepIndex];
        if (keep > polygon)
        {
            --keepIndex;
        }
        else if (keep == polygon)
        {
            --keepIndex;
            polygon = m_polygons->getPrevPolygon(polygon);
        }
        else
        {
            const PolygonId removed = polygon;
            polygon = m_polygons->getPrevPolygon(polygon);
            m_polygons->freePolygon(removed);
        }
    }

    while (polygon.isValid())
    {
        const PolygonId removed = polygon;
        polygon = m_polygons->getPrevPolygon(polygon);
        m_polygons->freePolygon(removed);
    }
}
}   // namespace f4m_141f0bab0
