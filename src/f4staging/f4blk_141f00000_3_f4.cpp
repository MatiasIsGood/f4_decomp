// src/f4staging/f4blk_141f00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f035c0
namespace f4m_141f035c0 {
namespace hkcdPlanarGeometryPrimitives
{
    template <unsigned int N>
    class Collection
    {
    public:
        Collection()
        {
            m_flags = 0xffff0001u;
            m_capacity = 0x80000000u;
            m_data = 0;
            m_size = 0;
        }

        virtual ~Collection();
        void clear();

    private:
        uint32_t m_flags;
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
    };
}

class hkcdPlanarGeometry
{
};

struct hkContainerHeapAllocator
{
};

struct hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
};

template <typename T, unsigned int INVALID, typename DISC>
struct hkHandle
{
    T m_value;
};

template <typename T, typename ALLOC>
class hkArray
{
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacity;
};

struct hkcdPlanarSolid
{
    struct NodeIdDiscriminant
    {
    };

    typedef hkHandle<unsigned int, 0xFFFFFFFFu, NodeIdDiscriminant> NodeHandle;
    typedef hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolygonArray;

    struct Pool
    {
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
        uint32_t m_flags;

        Pool()
        {
            m_data = 0;
            m_size = 0;
            m_capacity = 0x80000000u;
            m_flags = 0xffffffffu;
        }
    };

    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        ArrayMgr()
        {
            clear();
        }

        virtual ~ArrayMgr();

    private:
        uint64_t m_workspace[430];
        Pool m_pool;
    };

    void FUN_141f035c0(hkcdPlanarGeometry& geometry,
                       const PolygonArray& polygonsA,
                       PolygonArray& polygonsB,
                       PolygonArray& polygonsC,
                       PolygonArray& polygonsD,
                       ArrayMgr* mgr) const;

protected:
    void classifyPolygons(hkcdPlanarGeometry& geometry,
                          NodeHandle node,
                          const PolygonArray& polygonsA,
                          PolygonArray& polygonsB,
                          PolygonArray& polygonsC,
                          PolygonArray& polygonsD,
                          ArrayMgr& mgr) const;

private:
    void* m_field00;
    void* m_field08;
    void* m_field10;
    void* m_field18;
    void* m_field20;
    NodeHandle m_nodeId;
};

void hkcdPlanarSolid::FUN_141f035c0(hkcdPlanarGeometry& geometry,
                                    const PolygonArray& polygonsA,
                                    PolygonArray& polygonsB,
                                    PolygonArray& polygonsC,
                                    PolygonArray& polygonsD,
                                    ArrayMgr* mgr) const
{
    if (!mgr)
    {
        ArrayMgr localMgr;
        classifyPolygons(geometry, m_nodeId, polygonsA, polygonsB, polygonsC, polygonsD, localMgr);
    }
    else
    {
        classifyPolygons(geometry, m_nodeId, polygonsA, polygonsB, polygonsC, polygonsD, *mgr);
    }
}
}   // namespace f4m_141f035c0
