// src/f4staging/f4blk_141f00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f0f5e0
namespace f4m_141f0f5e0 {
// Marks in a bit field every material id that a polygon of the geometry uses.

typedef unsigned int hkUint32;

class hkMemoryAllocator;

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;   // src: Havok
    int m_numBits;   // src: Havok
};

// src: Havok (class name)
template <class Storage>
class hkBitFieldBase
{
public:
    // Sets one bit.
    void set(int index)
    {
        m_storage.m_words[index >> 5] |= (1 << (index & 31));
    }

    Storage m_storage;   // src: Havok
};

// src: Havok (class name)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

// src: Havok (class name)
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

// src: Havok (class name)
template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

// src: Havok (class name)
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject
{
public:
    hkUint32 m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        INVALID_MATERIAL_ID = 0x0FFFFFFF,   // src: reasoned name
        MATERIAL_MASK = 0x1FFFFFFF          // src: reasoned name
    };

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        PolygonId id = { getNextElement(0) };
        return id;
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        PolygonId id = { getNextElement(polygonId.m_value) };
        return id;
    }

    // src: reasoned name
    hkUint32 getMaterialId(PolygonId polygonId) const
    {
        return m_storage[polygonId.m_value] & MATERIAL_MASK;
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // src: reasoned name
};

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void collectUsedMaterialIds(hkBitField& usedMatIdsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f0f5e0
void hkcdPlanarGeometry::collectUsedMaterialIds(hkBitField& usedMatIdsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        const hkUint32 materialId = m_polys->getMaterialId(polygonId);
        if (materialId < hkcdPlanarGeometryPolygonCollection::INVALID_MATERIAL_ID)
        {
            usedMatIdsOut.set(materialId);
        }
    }
}
}   // namespace f4m_141f0f5e0
