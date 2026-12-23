// src/f4staging/f4blk_141540000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1415425d0
namespace f4m_1415425d0 {
// src: PC_PDB_2019 0x1415425d0
// hknpStaticCompoundShape::getInstanceAabb: looks the instance's node up in the shape's
// bounding volume tree and copies that node's AABB out.

typedef unsigned int hkUint32;
typedef unsigned char hkUint8;

class hkVector4f
{
public:
    float m_quad[4];
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{

// The tree stores six bytes per node.
class DynamicStorage6
{
public:
    void* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

template <class STORAGE>
class Tree : public STORAGE
{
public:
    void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;

private:
    hkAabb m_domain;
};

}

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAX_VALUE, typename DISC>
struct hkHandle
{
    T m_value;
};

// An instance of a compound shape. m_leafIndex holds the index of the instance's node in
// the bounding volume tree; the bits above the 24-bit index are not part of it.
struct hknpShapeInstance
{
    hkUint8 m_transformAndScale[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_tail[0x40];
};

class hknpStaticCompoundShapeData
{
public:
    void* m_vtable;
    hkUint32 m_referenceCount;
    hkUint32 m_padding;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> m_tree;
};

class hknpStaticCompoundShape
{
public:
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const;

private:
    hkUint8 m_inherited0x08[0x58];
    hknpShapeInstance* m_instances;
    hkUint8 m_inherited0x68[0x58];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

void hknpStaticCompoundShape::getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const
{
    const hknpShapeInstance& instance = m_instances[instanceId.m_value];
    m_boundingVolumeData->m_tree.getNodeAabb(instance.m_leafIndex & 0xC0FFFFFFu, aabbOut);
}
}   // namespace f4m_1415425d0

// @f4 0x141542610
namespace f4m_141542610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142dbd8a8[];
extern const unsigned char DAT_142c4a7c0[];
extern const unsigned char DAT_142dbdb98[];

extern const __m128 DAT_143828670;

extern "C" void FUN_141564520(const void* tree, const void* ray, void* visitor);
extern "C" void FUN_141564680(const void* tree, const void* ray, void* visitor);
extern "C" void FUN_14156ed70(const void* tree, const void* ray, void* visitor);
extern "C" void FUN_14156eed0(const void* tree, const void* ray, void* visitor);

struct hkMonitorStream
{
    unsigned char* m_begin;
    unsigned char* m_cursor;
    unsigned char* m_reserved;
    unsigned char* m_end;
};

struct hknpCollisionQueryContext
{
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    unsigned char m_rest[0x20];
};

struct hkcdRay
{
    unsigned char m_storage[0x30];
};

struct hknpRayCastQuery
{
    unsigned char m_rest[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData
{
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpShapeQueryInfo
{
    unsigned char m_rest[0x28];
    const void* m_shapeKeyMaskStorage;
};

struct hknpCollisionQueryCollector
{
    const void* m_vtable;
    int m_hints;
    float m_earlyOutThreshold;
};

struct hknpStaticCompoundShapeData
{
    unsigned char m_rest[0x10];
    unsigned char m_aabbTree[1];
};

struct ScaleAndTransformCollector
{
    const void* m_vtable;
    int m_hints;
    __m128 m_earlyOutThreshold;
};

struct RayCastVisitor
{
    const void* m_targetShape;
    const void* m_mask;
    const hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const void* m_shapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpCollisionQueryCollector* m_collector;
    ScaleAndTransformCollector m_scaleAndTransformCollector;
    unsigned char m_tail[0x30];
};

struct hknpStaticCompoundShape
{
    unsigned char m_rest[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;

    // src: PC_PDB_2019 0x141542610
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                     const hknpQueryFilterData& targetShapeFilterData,
                     const hknpShapeQueryInfo& targetShapeInfo,
                     hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x141542610
void hknpStaticCompoundShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                          const hknpQueryFilterData& targetShapeFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          hknpCollisionQueryCollector* collector) const
{
    if (targetShapeInfo.m_shapeKeyMaskStorage != nullptr)
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142dbd8a8;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142dbdb98;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = DAT_143828670;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            FUN_14156ed70(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            FUN_141564520(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142c4a7c0;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142c630d0;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
    else
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142dbd8a8;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142dbdb98;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = DAT_143828670;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            FUN_14156eed0(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            FUN_141564680(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)DAT_142c4a7c0;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = DAT_142c630d0;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
}
}   // namespace f4m_141542610

// @f4 0x141542de0
namespace f4m_141542de0 {
extern uint32_t DAT_145b02960;

void* FUN_14156f960(void* allocated, void* arg);

struct Object_141542de0
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData_141542de0
{
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    Object_141542de0* allocator;  
};

void* FUN_141542de0(void* arg)
{
    TlsData_141542de0* tls = (TlsData_141542de0*)TlsGetValue(DAT_145b02960);
    void* result = tls->allocator->unk08(0x30);
    if (result)
        return FUN_14156f960(result, arg);
    return result;
}
}   // namespace f4m_141542de0
