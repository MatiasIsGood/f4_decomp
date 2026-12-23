// src/f4staging/f4blk_141e30000_7_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e374c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e374c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *entry = m_end;
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};
class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
struct hclVectorBuffer {
    void *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};
struct hclTriangleBuffer {
    const void *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count)
      : hkArray<T>(count ? hkAllocateStack<T>(count) : 0, count, count),
        m_localMemory(this->m_data), m_initialCapacity(count) {}
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hclOperator : public hkReferencedObject {
public:
    const char* m_name;
    unsigned m_type;
};
class hclWorld;
class DualQuaternionSkinning;
struct DualQuaternion {
    hkQuaternionf real, dual;

    __forceinline void set(const hkMatrix4f& transform, const hkVector4f& reference) {
        hkRotationf rotation;
        rotation.setCols(transform.getColumn<0>(), transform.getColumn<1>(), transform.getColumn<2>());
        dual.m_vec = transform.getColumn<3>();
        real.set(rotation);
        const hkQuaternionf orientation = real;
        const hkVector4f& q = orientation.m_vec;
        hkVector4f negative;
        negative.setNeg<4>(q);
        real.m_vec.setSelect(q.dot<4>(reference).lessZero(), negative, q);
        dual.m_vec.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        dual.m_vec.zeroComponent<3>();
        dual.setMul(dual, real);
    }
};
struct hclSkinningParameters {
    const hkMatrix4f* m_compositeMatrices;
    const DualQuaternion* m_dualQuaternions;
    const void* m_boneInfluences;
    const hkUint16* m_boneInfluenceStartPerVertex;
    hclBuffer m_bufferIn, m_bufferOut;
    int m_numBones;
};

class hclSkinOperator : public hclOperator {
public:
    struct BoneInfluence { hkUint8 m_boneIndex, m_weight; };
    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<unsigned short> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short> m_usedBoneGroupIds;
    hkBool m_skinPositions, m_skinNormals, m_skinTangents, m_skinBiTangents;
    unsigned m_inputBufferIndex, m_outputBufferIndex, m_transformSetIndex;
    unsigned short m_startVertex, m_endVertex;
    hkBool m_partialSkinning, m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;

    __forceinline void buildDualQuaternions(const hkArray<hkMatrix4f>& matrices,
            hkArray<DualQuaternion>& quaternions, const hclTransformSet& transformSetIn) const {
        hkMonitorStream::getInstance().timer("TtBuild dual quaternions");
        unsigned num = numBones(transformSetIn);
        const hkMatrix4f* matrix = matrices.begin();
        DualQuaternion* output = quaternions.begin();
        hkVector4f first = hkVector4f::getConstant<HK_QUADREAL_1>();
        _mm_prefetch((const char*)(matrix + 1), _MM_HINT_NTA);
        _mm_prefetch((const char*)(output + 1), _MM_HINT_NTA);
        output->set(*matrix, first);
        hkVector4f reference = output->real.m_vec;
        ++matrix;
        ++output;
        for (unsigned i = 1; i < num; ++i, ++matrix, ++output) {
            _mm_prefetch((const char*)(matrix + 1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(output + 1), _MM_HINT_NTA);
            output->set(*matrix, reference);
        }
        hkMonitorStream::getInstance().timer(DAT_142c630d0);
    }
    int numBones(const hclTransformSet& transforms) const {
        int groups = m_usedBoneGroupIds.getSize();
        return groups > 0 ? groups * m_boneGroupSize : transforms.m_transforms.getSize();
    }
    template<class Skinning>
    void executeCpu(hclSkinningParameters&, const hclBuffer&, const hclTransformSet&, const hclBuffer&, const hclWorld*) const;
    void executeCpu_dual(const hclBuffer&, const hclTransformSet&, const hclBuffer&, const hclWorld*) const;
    __forceinline void buildCompositeMatrices(hkArray<hkMatrix4f>&, const hclTransformSet&, const hclBuffer&) const;
};

inline void hclSkinOperator::buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
        const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const {
    hkMonitorStream::getInstance().timer("TtBuild composite matrices");
    const int groups = m_usedBoneGroupIds.getSize();
    if (groups > 0) {
        compositeMatrices.setSizeUnchecked(groups * m_boneGroupSize);
        unsigned count = transformSetIn.m_transforms.getSize();
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* output = compositeMatrices.begin();
        for (unsigned group = 0; group < (unsigned)groups; ++group) {
            const hkMatrix4f* bone = transformSetIn.m_transforms.begin() + m_usedBoneGroupIds[group] * m_boneGroupSize;
            for (unsigned i = 0; i < m_boneGroupSize; ++i, ++bind, ++bone, ++output) {
                _mm_prefetch((const char*)(bind+1), _MM_HINT_NTA);
                _mm_prefetch((const char*)(bone+1), _MM_HINT_NTA);
                _mm_prefetch((const char*)(output+1), _MM_HINT_NTA);
                if (m_usedBoneGroupIds[group] * m_boneGroupSize + i < count) {
                    hkMatrix4f world;
                    world.setMulAffine(*bone, *bind);
                    output->setMulAffine(bufferOut.m_meshFromWorld, world);
                }
            }
        }
    } else {
        unsigned count = transformSetIn.m_transforms.getSize();
        compositeMatrices.setSizeUnchecked(count);
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* bone = transformSetIn.m_transforms.begin();
        hkMatrix4f* output = compositeMatrices.begin();
        for (unsigned i = 0; i < count; ++i, ++bind, ++bone, ++output) {
            _mm_prefetch((const char*)(bind+1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(bone+1), _MM_HINT_NTA);
            _mm_prefetch((const char*)(output+1), _MM_HINT_NTA);
            hkMatrix4f world;
            world.setMulAffine(*bone, *bind);
            output->setMulAffine(bufferOut.m_meshFromWorld, world);
        }
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}

// src: PC_PDB_2019 0x141e374c0
void hclSkinOperator::executeCpu_dual(const hclBuffer& bufferIn, const hclTransformSet& transformSetIn,
                                       const hclBuffer& bufferOut, const hclWorld* world) const {
    int count = numBones(transformSetIn);
    hkLocalArray<hkMatrix4f> matrices(count);
    buildCompositeMatrices(matrices, transformSetIn, bufferOut);
    hclSkinningParameters parameters;
    parameters.m_numBones = count;
    parameters.m_compositeMatrices = matrices.begin();
    hkLocalArray<DualQuaternion> quaternions(count);

    buildDualQuaternions(matrices, quaternions, transformSetIn);
    parameters.m_dualQuaternions = quaternions.begin();
    executeCpu<DualQuaternionSkinning>(parameters, bufferIn, transformSetIn, bufferOut, world);
}
}   // namespace f4m_141e374c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
