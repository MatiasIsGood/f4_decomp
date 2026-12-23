// src/f4staging/f4blk_141e30000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e36b10
namespace f4m_141e36b10 {
// src: checked FO4 array-release reference. Destructor identities follow RTTI hclSkinOperator, hclOperator, hkBaseObject; field offsets and element strides recovered from target.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator DAT_14382a4d0;
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}~Array(){Clear(DAT_14382a4d0);}};
struct Record64{float field0,field4,field8,fieldc,field10,field14,field18,field1c,field20,field24,field28,field2c,field30,field34,field38,field3c;};struct String{const char* value;void FUN_1414b01c0();~String(){FUN_1414b01c0();}};
struct hkBaseObject{virtual ~hkBaseObject(){}};struct hclOperator:hkBaseObject{unsigned short field8,fielda;unsigned fieldc;String name;unsigned field18,field1c;virtual ~hclOperator(){}};
struct hclSkinOperator:hclOperator{Array<unsigned short> array20,array30;Array<Record64> array40;Array<unsigned short> array50;virtual ~hclSkinOperator();};hclSkinOperator::~hclSkinOperator(){}
}   // namespace f4m_141e36b10

// @f4 0x141e36df0
namespace f4m_141e36df0 {
extern "C" char DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

struct SkinningMatrixAllocator
{
    hkMemoryAllocator& get(const void*) const { return reinterpret_cast<hkMemoryAllocator&>(DAT_14382a4d0); }
};

class SkinningMatrixArray : public hkArray<hkMatrix4f, SkinningMatrixAllocator>
{
public:
    explicit SkinningMatrixArray(int capacity)
        : hkArray<hkMatrix4f, SkinningMatrixAllocator>(capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0, 0,
                                                      capacity),
          m_stackData(begin()), m_stackCapacity(capacity)
    {}

    __forceinline ~SkinningMatrixArray() { hkDeallocateStack(m_stackData, m_stackCapacity); }

private:
    hkMatrix4f* m_stackData;
    int m_stackCapacity;
};

class hkMonitorStream
{
public:
    static inline hkMonitorStream& getInstance();

    void addTimerCommand(const char* command)
    {
        char* end = m_end;
        if (end < m_capacityMinusPadding)
        {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(end);
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = end + sizeof(TimerCommand);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusPadding;
};

extern "C" hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *DAT_145b02f18.getData();
}

class hclWorld;
class LinearBlendSkinning;
struct hclDualQuaternion;

class hclBuffer : public hkReferencedObject
{
public:
    hclBuffer();
    virtual ~hclBuffer();

    const hkMatrix4f& getWorldToBuffer() const { return m_worldToBuffer; }

private:
    struct VectorChannel
    {
        void* m_data;
        int m_size;
        hkUint8 m_stride;
        hkUint32 m_flags;
    };

    struct IndexChannel
    {
        void* m_data;
        int m_size;
        hkUint16 m_stride;
    };

    VectorChannel m_positions;
    IndexChannel m_indices;
    VectorChannel m_normals;
    VectorChannel m_tangents;
    VectorChannel m_bitangents;
    hkMatrix4f m_bufferToWorld;
    hkMatrix4f m_worldToBuffer;
    hkUint32 m_bufferFlags;
};

class hclTransformSet : public hkReferencedObject
{
public:
    hkArrayBase<hkMatrix4f> m_transforms;
};

struct hclSkinningParameters;

class hclSkinOperator : public hkReferencedObject
{
public:
    struct BoneInfluence;

    void executeCpu_linear(const hclBuffer& inputBuffer, const hclTransformSet& transformSet,
                           const hclBuffer& outputBuffer, const hclWorld* world) const;

    template <class Skinning>
    void executeCpu(hclSkinningParameters& parameters, const hclBuffer& inputBuffer,
                    const hclTransformSet& transformSet, const hclBuffer& outputBuffer, const hclWorld* world) const;

private:
    void buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites, const hclTransformSet& transformSet,
                                const hclBuffer& outputBuffer) const;

    hkStringPtr m_name;
    int m_operatorType;
    hkArrayBase<BoneInfluence> m_boneInfluences;
    hkArrayBase<hkUint16> m_boneInfluenceStartPerVertex;
    hkArrayBase<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArrayBase<hkUint16> m_transformSubset;
    hkBool m_skinPosition;
    hkBool m_skinNormal;
    hkBool m_skinTangent;
    hkBool m_skinBitangent;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_transformSetIdx;
    hkUint16 m_startVertex;
    hkUint16 m_endVertex;
    hkUint16 m_dualQuaternionMode;
    hkUint8 m_numTransformsPerSubset;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_boneInfluenceStartPerVertex;
    hclBuffer m_input;
    hclBuffer m_output;
    int m_numCompositeMatrices;
};

static_assert(sizeof(hclBuffer) == 0x110, "Cloth buffer layout");
static_assert(sizeof(hclSkinningParameters) == 0x250, "Skinning parameter layout");

__forceinline void hclSkinOperator::buildCompositeMatrices(hkArrayBase<hkMatrix4f>& composites,
                                                          const hclTransformSet& transformSet,
                                                          const hclBuffer& outputBuffer) const
{
    hkMonitorStream::getInstance().addTimerCommand("TtBuild composite matrices");
    const int numSubsets = m_transformSubset.getSize();
    if (numSubsets > 0)
    {
        composites.setSizeUnchecked(numSubsets * m_numTransformsPerSubset);
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* composite = composites.begin();
        for (hkUint32 subset = 0; subset < static_cast<hkUint32>(numSubsets); ++subset)
        {
            const hkMatrix4f* transform = transformSet.m_transforms.begin() +
                                          m_transformSubset[subset] * m_numTransformsPerSubset;
            for (hkUint32 component = 0; component < m_numTransformsPerSubset; ++component)
            {
                hkMath::prefetch128(boneFromSkinMesh + 1);
                hkMath::prefetch128(transform + 1);
                hkMath::prefetch128(composite + 1);
                if (m_transformSubset[subset] * m_numTransformsPerSubset + component < numTransforms)
                {
                    hkMatrix4f worldFromSkinMesh;
                    worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
                    composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
                }
                ++boneFromSkinMesh;
                ++transform;
                ++composite;
            }
        }
    }
    else
    {
        const hkUint32 numTransforms = transformSet.m_transforms.getSize();
        composites.setSizeUnchecked(numTransforms);
        hkMatrix4f* composite = composites.begin();
        const hkMatrix4f* boneFromSkinMesh = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* transform = transformSet.m_transforms.begin();
        for (hkUint32 bone = 0; bone < numTransforms; ++bone)
        {
            hkMath::prefetch128(boneFromSkinMesh + 1);
            hkMath::prefetch128(transform + 1);
            hkMath::prefetch128(composite + 1);
            hkMatrix4f worldFromSkinMesh;
            worldFromSkinMesh.setMulAffine(*transform, *boneFromSkinMesh);
            composite->setMulAffine(outputBuffer.getWorldToBuffer(), worldFromSkinMesh);
            ++boneFromSkinMesh;
            ++transform;
            ++composite;
        }
    }
    hkMonitorStream::getInstance().addTimerCommand("Et");
}

// src: PC_PDB_2019 0x141e36df0
void hclSkinOperator::executeCpu_linear(const hclBuffer& inputBuffer, const hclTransformSet& transformSet,
                                        const hclBuffer& outputBuffer, const hclWorld* world) const
{
    const int numComposites = m_transformSubset.getSize() > 0
                                 ? m_transformSubset.getSize() * m_numTransformsPerSubset
                                 : transformSet.m_transforms.getSize();
    SkinningMatrixArray composites(numComposites);
    buildCompositeMatrices(composites, transformSet, outputBuffer);
    hclSkinningParameters parameters;
    parameters.m_numCompositeMatrices = numComposites;
    parameters.m_compositeMatrices = composites.begin();
    executeCpu<LinearBlendSkinning>(parameters, inputBuffer, transformSet, outputBuffer, world);
}
}   // namespace f4m_141e36df0
