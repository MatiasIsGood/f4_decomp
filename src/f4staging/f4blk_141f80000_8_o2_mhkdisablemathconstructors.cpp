// src/f4staging/f4blk_141f80000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f880a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f880a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct NoOffsetCalc
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PortedFunctor141f880a0
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// Helpers bound by their FUN_<address> names (kit 2026-12-03.6): ports of 0x141f871c0 / 0x141f873a0 from their listings, defined here because the
// caller's register allocation depends on them (static functions: MSVC uses their actual register usage).
static void FUN_141f86280(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);

    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    pos = newPos;
}

static void FUN_141f86460(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& posRef = particlePositions[localConstraint.m_particleIndex];
    const hkVector4f pos = posRef;
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setSubMul(pos, refNormal, normalDist);
    radial.sub(refPos);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - invLen * len2) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    posRef = newPos;
}

// src: PC_PDB_2019 0x141f880a0
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclFloatVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PortedFunctor141f880a0>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86280(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                const LocalConstraint& localConstraint = m_localConstraints[i];
                FUN_141f86460(particlePositions, particlePositionsPrev, localConstraint, referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f880a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f88180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f88180 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclFloatVectorAccessor
{
};

struct hclSimdVectorAccessor
{
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_type;

    class PreserveVelocityFunctor
    {
    };
};

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkFloat32 m_maximumDistance;
        hkFloat32 m_maxNormalDistance;
        hkFloat32 m_minNormalDistance;
    };

    enum ShapeType
    {
        SHAPE_SPHERE = 0,
        SHAPE_CYLINDER = 1
    };

    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    hkFloat32 m_stiffness;
    hkEnum<ShapeType, hkUint32> m_shapeType;
    hkBool m_applyNormalComponent;

private:
    template<class PosAccessor, class PrevAccessor, class Functor>
    void _applyCpu_PN(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const;
};

// _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the sphere constraint on one particle. The functor keeps the particle's velocity: the previous position moves with
// the new one (prev = prev - pos + newPos, i.e. the old velocity is kept).
static void FUN_141f85e70(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    diff.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = diff.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    diff.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness;
    excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal) * (excess + dist);
    hkVector4f newPos; newPos.setAddMul(pos, diff, excess);
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    hkVector4f& prev = particlePositionsPrev[localConstraint.m_particleIndex];
    hkVector4f newPrev; newPrev.setSub(prev, pos);
    pos = newPos;
    newPrev.add(newPos);
    prev = newPrev;
}

// _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>:
// the cylinder constraint on one particle (the distance is measured from the axis through the reference vertex along
// its normal), with the same velocity preservation as the sphere version.
static void FUN_141f86080(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int refVertex = localConstraint.m_referenceVertex;
    hkVector4f refPosLocal; refPosLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_positions.m_bufferStart + referenceBuffer.m_positions.m_stride * refVertex));
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.setFromFloat(localConstraint.m_maxNormalDistance);
    hkVector4f refNormalLocal; refNormalLocal.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)((const char*)referenceBuffer.m_normals.m_bufferStart + referenceBuffer.m_normals.m_stride * refVertex));
    hkSimdFloat32 minNormalDistance; minNormalDistance.setFromFloat(localConstraint.m_minNormalDistance);
    hkVector4f& pos = particlePositions[localConstraint.m_particleIndex];
    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refPosLocal, refPos);
    hkVector4f refNormal; referenceBuffer.m_worldFromMesh.transformDirection(refNormalLocal, refNormal);
    hkVector4f diff; diff.setSub(pos, refPos);
    const hkSimdFloat32 normalDist = diff.dot<3>(refNormal);
    hkVector4f radial; radial.setAddMul(refPos, refNormal, normalDist);
    radial.setSub(pos, radial);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 len2 = radial.lengthSquared<3>();
    const hkSimdFloat32 invLen = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(invLen);
    const hkSimdFloat32 dist = invLen * len2;
    hkSimdFloat32 over = maxNormalDistance - normalDist; over.setMin(over, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 excess = (maxDistance - dist) * constraintStiffness; excess.setMin(excess, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 under = normalDist - minNormalDistance; under.setMin(under, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f newPos; newPos.setAddMul(pos, radial, excess);
    newPos.subMul(refNormal, under);
    newPos.addMul(refNormal, over);
    hkVector4f& prev = particlePositionsPrev[localConstraint.m_particleIndex];
    hkVector4f newPrev; newPrev.setSub(prev, pos);
    pos = newPos;
    newPrev.add(newPos);
    prev = newPrev;
}

// src: PC_PDB_2019 0x141f88180
template<>
void hclLocalRangeConstraintSet::_applyCpu_PN<hclSimdVectorAccessor, hclFloatVectorAccessor, hclConstraintSet::PreserveVelocityFunctor>(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev, const hclBuffer& referenceBuffer, ShapeType shape, const hkSimdFloat32& constraintStiffness) const
{
    hkSimdFloat32 lrStiffness; lrStiffness.m_real = _mm_set1_ps(constraintStiffness.getReal() * m_stiffness);

    switch (shape)
    {
        case SHAPE_SPHERE:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                FUN_141f85e70(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
        case SHAPE_CYLINDER:
        {
            for (int i = 0; i < m_localConstraints.getSize(); i++)
            {
                FUN_141f86080(particlePositions, particlePositionsPrev, m_localConstraints[i], referenceBuffer, 0, lrStiffness);
            }
            break;
        }
    }
}
}   // namespace f4m_141f88180
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f88550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f88550 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
        void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    void timer(const char *name) {
        if (m_end.val() < m_capacityMinus16.val()) {
            TimerCommand *__restrict entry = reinterpret_cast<TimerCommand *>(m_end.val());
            entry->m_commandAndMonitor = name;
            entry->setTime();
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() { return *DAT_145b02f18.getData(); }
};
struct hclVectorBuffer {
    void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkEnum<hclOperatorType, unsigned> m_type;
};

class hclObjectSpaceDeformer {
  public:
    static void _buildCompositeMatricesCpu(const hkMatrix4f &, const hkMatrix4f *__restrict,
                                           const hkMatrix4f *__restrict, unsigned, hkMatrix4f *__restrict);
};

struct MethodIGNORE {};
struct MethodAPPLY {};
struct MethodINVERT {};

class hclObjectSpaceMeshMeshDeformOperator : public hclOperator {
    enum ScaleNormalBehaviour { IGNORE, APPLY, INVERT };
    unsigned m_inputBufferIdx, m_outputBufferIdx;
    hkEnum<ScaleNormalBehaviour, unsigned> m_scaleNormalBehaviour;
    hkArray<unsigned short> m_inputTrianglesSubset;
    hkArray<hkMatrix4f> m_triangleFromMeshTransforms;
    template <class Method> void _buildTriangleTransforms(const hclBuffer &, hkArray<hkMatrix4f> &) const;

  protected:
    void buildTriangleTransforms(const hclBuffer &, const hkMatrix4f &, hkArray<hkMatrix4f> &) const;
};

// src: PC_PDB_2019 0x141f88550
void hclObjectSpaceMeshMeshDeformOperator::buildTriangleTransforms(
    const hclBuffer &inputMesh, const hkMatrix4f &ouputMeshFromWorld,
    hkArray<hkMatrix4f> &triangleTransforms) const {
    switch (m_scaleNormalBehaviour) {
    case IGNORE:
        _buildTriangleTransforms<MethodIGNORE>(inputMesh, triangleTransforms);
        break;
    case INVERT:
        _buildTriangleTransforms<MethodINVERT>(inputMesh, triangleTransforms);
        break;
    default:
        _buildTriangleTransforms<MethodAPPLY>(inputMesh, triangleTransforms);
        break;
    }

    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBuild Composite Matrices");
    hkVector4f x, y, z, position;
    inputMesh.m_worldFromMesh.getCols(x, y, z, position);
    hkMatrix4f inputTransform;
    inputTransform.setCols(x, y, z, position);
    hkMatrix4f outputMeshFromInputMesh;
    outputMeshFromInputMesh.setMulAffine(ouputMeshFromWorld, inputTransform);
    hclObjectSpaceDeformer::_buildCompositeMatricesCpu(
        outputMeshFromInputMesh, triangleTransforms.begin(), m_triangleFromMeshTransforms.begin(),
        triangleTransforms.getSize(), triangleTransforms.begin());
    monitor.timer(DAT_142c630d0);
}
}   // namespace f4m_141f88550
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
