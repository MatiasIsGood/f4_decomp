// src/f4staging/f4blk_141e20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e253e0
namespace f4m_141e253e0 {
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
};

class hknpCompositeShape : public hkReferencedObject
{
public:
    hknpCompositeShape();
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    hknpExternMeshShape(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance);

    static hknpExternMeshShapeData* buildBoundingVolume(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance, hkArray<int, hkContainerHeapAllocator>* outTriangleIndices);

protected:
    void init(hknpExternMeshShapeGeometry const* geometry, hknpExternMeshShapeData const* boundingVolumeData);
};

// src: PC_PDB_2019 0x141e253e0
hknpExternMeshShape::hknpExternMeshShape(hknpExternMeshShapeGeometry const* geometry, bool optimizeForSpeed, float degenerateTriangleTolerance)
    : hknpCompositeShape()
{
    hknpExternMeshShapeData* data = buildBoundingVolume(geometry, optimizeForSpeed, degenerateTriangleTolerance, 0);
    init(geometry, data);
    data->removeReference();
}
}   // namespace f4m_141e253e0
