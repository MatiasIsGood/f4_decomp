// src/f4staging/f4blk_141e40000_a_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142e9bd90.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e9bd90
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e4a360
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e4a360 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4a360, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e9bd90
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PC_PDB_2019 (hclVectorBuffer, hclTriangleBuffer, hclBuffer, hclDualQuaternion, hclSkinOperator, hclSkinningParameters)
struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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
    hkUint32 m_currentShadowIndex;
};

struct hclDualQuaternion
{
    hkQuaternionf m_nondualQuaternion;
    hkQuaternionf m_dualQuaternion;
};

class hclSkinOperator
{
public:
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

// src: Havok 2010.2.0 SDK hkSkinOperatorGeneric.inl
__forceinline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4a(reinterpret_cast<const hkReal*>(current));
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class SimdSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        transformedOut.setAddMul4(original, t2, hkSimdFloat32(2.0f));
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        *(reinterpret_cast<hkVector4f*>(current)) = blended;
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class FloatSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class FloatSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkSimdFloat32 qw = q.m_vec.getSimdAt(3);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        transformedOut.setAddMul4(original, t2, hkSimdFloat32(2.0f));
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class EmptySkinInputOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict, hkUint32) {}
    __forceinline static void getCurrentVector(const void* __restrict, hkVector4f&) {}
    __forceinline static void next(const void* __restrict&, hkUint32) {}
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
    }

    template <class PositionOutput, class NormalOutput, class TangentOutput, class BiTangentOutput>
    __forceinline static void skinVertex(
        const hkUint16& numEntries,
        const hclSkinOperator::BoneInfluence* __restrict& inf,
        const void* __restrict bones,
        const hkVector4f& Pin,
        const hkVector4f& Nin,
        const hkVector4f& Tin,
        const hkVector4f& Bin,
        void* __restrict Pout,
        void* __restrict Nout,
        void* __restrict Tout,
        void* __restrict Bout)
    {
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        nonDual.m_vec.setConstant<HK_QUADREAL_0>();
        dual.m_vec.setConstant<HK_QUADREAL_0>();
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                // Q14: bind dual-quaternion references before weight pointers and declare w0, w1 between influences to match addps operand order.
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                const hkUint8* w0i = &inf->m_weight; inf++;
                hkVector4f w0, w1;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex];
                const hkUint8* w1i = &inf->m_weight; inf++;

                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8* w0i = &inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w1i = &inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w2i = &inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                loadUCharToVector4(w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8* w0i = &inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w1i = &inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w2i = &inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8* w3i = &inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(w0i, w0);
                loadUCharToVector4(w1i, w1);
                loadUCharToVector4(w2i, w2);
                loadUCharToVector4(w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared4();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        hkVector4f dw;
        dw.setBroadcast(3, dual.m_vec);
        trans.subMul4(dw, nonDual.getImag());
        hkVector4f ndw;
        ndw.setBroadcast(3, nonDual.m_vec);
        trans.addMul4(ndw, dual.getImag());
        hkVector4f two;
        two.setAll(2.0f);
        trans.mul4(two);
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4a360
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtSkinBatch";
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    hkUint16 endEntry = firstInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    const void* __restrict positionsIn  = inputBuffer.m_positions.m_bufferStart;
    void*       __restrict positionsOut = outputBuffer.m_positions.m_bufferStart;
    const hkUint32 positionsInStride    = inputBuffer.m_positions.m_stride;
    const hkUint32 positionsOutStride   = outputBuffer.m_positions.m_stride;

    const void* __restrict normalsIn    = inputBuffer.m_normals.m_bufferStart;
    void*       __restrict normalsOut   = outputBuffer.m_normals.m_bufferStart;
    const hkUint32 normalsInStride      = inputBuffer.m_normals.m_stride;
    const hkUint32 normalsOutStride     = outputBuffer.m_normals.m_stride;

    const void* __restrict tangentsIn   = inputBuffer.m_tangents.m_bufferStart;
    void*       __restrict tangentsOut  = outputBuffer.m_tangents.m_bufferStart;
    const hkUint32 tangentsInStride     = inputBuffer.m_tangents.m_stride;
    const hkUint32 tangentsOutStride    = outputBuffer.m_tangents.m_stride;

    const void* __restrict biTangentsIn  = inputBuffer.m_biTangents.m_bufferStart;
    void*       __restrict biTangentsOut = outputBuffer.m_biTangents.m_bufferStart;
    const hkUint32 biTangentsInStride    = inputBuffer.m_biTangents.m_stride;
    const hkUint32 biTangentsOutStride   = outputBuffer.m_biTangents.m_stride;

    for (hkUint32 i = 0; i < numVertices; i++)
    {
        PositionInput::prefetchNext(positionsIn, positionsInStride * 4);
        NormalInput::prefetchNext(normalsIn, normalsInStride * 4);
        TangentInput::prefetchNext(tangentsIn, tangentsInStride * 4);
        BiTangentInput::prefetchNext(biTangentsIn, biTangentsInStride * 4);
        PositionOutput::prefetchNext(positionsOut, positionsOutStride * 4);
        NormalOutput::prefetchNext(normalsOut, normalsOutStride * 4);
        TangentOutput::prefetchNext(tangentsOut, tangentsOutStride * 4);
        BiTangentOutput::prefetchNext(biTangentsOut, biTangentsOutStride * 4);

        const hkUint16 startEntry = endEntry;
        currentStartInfluence++;
        endEntry = *currentStartInfluence;
        hkMath::prefetch128(currentStartInfluence + 1);

        if (endEntry > startEntry)
        {
            const hkUint16 numEntries = endEntry - startEntry;
            hkMath::prefetch128(currentInfluence + numEntries);

            hkVector4f originalPosition, originalNormal, originalTangent, originalBiTangent;
            PositionInput::getCurrentVector(positionsIn, originalPosition);
            NormalInput::getCurrentVector(normalsIn, originalNormal);
            TangentInput::getCurrentVector(tangentsIn, originalTangent);
            BiTangentInput::getCurrentVector(biTangentsIn, originalBiTangent);

            Skinning::template skinVertex<PositionOutput, NormalOutput, TangentOutput, BiTangentOutput>(
                numEntries, currentInfluence, bones,
                originalPosition, originalNormal, originalTangent, originalBiTangent,
                positionsOut, normalsOut, tangentsOut, biTangentsOut);
        }

        PositionInput::next(positionsIn, positionsInStride);
        NormalInput::next(normalsIn, normalsInStride);
        TangentInput::next(tangentsIn, tangentsInStride);
        BiTangentInput::next(biTangentsIn, biTangentsInStride);

        PositionOutput::next(positionsOut, positionsOutStride);
        NormalOutput::next(normalsOut, normalsOutStride);
        TangentOutput::next(tangentsOut, tangentsOutStride);
        BiTangentOutput::next(biTangentsOut, biTangentsOutStride);
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput,
                        FloatSkinInput, FloatSkinOutput>(const hclSkinningParameters& parameters);
}   // namespace f4m_141e4a360
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141e4ad30
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e4ad30 {
// Dual-quaternion batch skinning for Havok Cloth (hclSkinOperator).
// src: PC_PDB_2019 0x141e4ad30, 0x141e5c0f0
// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e9bd90
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* p) { m_end = p; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PC_PDB_2019 (hclVectorBuffer, hclTriangleBuffer, hclBuffer, hclDualQuaternion, hclSkinOperator, hclSkinningParameters)
struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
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
    hkUint32 m_currentShadowIndex;
};

struct hclDualQuaternion
{
    hkQuaternionf m_nondualQuaternion;
    hkQuaternionf m_dualQuaternion;
};

class hclSkinOperator
{
public:
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const hkUint16* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

// src: Havok 2010.2.0 SDK hkSkinOperatorGeneric.inl
inline void loadUCharToVector4(const hkUint8* c, hkVector4f& v)
{
    v.setAll(hkReal(*c));
}

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl
// src: PC_PDB_2019 (SimdSkinInput, SimdSkinOutput, FloatSkinInput, FloatSkinOutput, EmptySkinInputOutput)
class SimdSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut = *reinterpret_cast<const hkVector4f*>(current);
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class SimdSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkVector4f qw;
        qw.setBroadcast(3, q.m_vec);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setMul4(two, t2);
        transformedOut.add4(original);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        *(reinterpret_cast<hkVector4f*>(current)) = blended;
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class FloatSkinInput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void getCurrentVector(const void* __restrict current, hkVector4f& vectorOut)
    {
        vectorOut.load4(reinterpret_cast<const hkReal*>(current));
    }

    __forceinline static void next(const void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffsetConst(current, stride);
    }
};

class FloatSkinOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict current, hkUint32 stride)
    {
        hkMath::prefetch128(hkAddByteOffsetConst(current, stride));
    }

    __forceinline static void transformDirection(const hkVector4f& original, const hkQuaternionf& q, hkVector4f& transformedOut)
    {
        hkVector4f t;
        t.setCross(q.m_vec, original);
        hkVector4f qw;
        qw.setBroadcast(3, q.m_vec);
        t.addMul4(qw, original);
        hkVector4f t2;
        t2.setCross(q.m_vec, t);
        hkVector4f two;
        two.setAll(2.0f);
        transformedOut.setMul4(two, t2);
        transformedOut.add4(original);
    }

    __forceinline static void storeBlend(void* __restrict current, const hkVector4f& blended)
    {
        blended.store3(reinterpret_cast<hkReal*>(current));
    }

    __forceinline static void next(void* __restrict& current, hkUint32 stride)
    {
        current = hkAddByteOffset(current, stride);
    }
};

class EmptySkinInputOutput
{
public:
    __forceinline static void prefetchNext(const void* __restrict, hkUint32) {}
    __forceinline static void getCurrentVector(const void* __restrict, hkVector4f&) {}
    __forceinline static void next(const void* __restrict&, hkUint32) {}
    __forceinline static void transformDirection(const hkVector4f&, const hkQuaternionf&, hkVector4f&) {}
    __forceinline static void storeBlend(void* __restrict, const hkVector4f&) {}
    __forceinline static void next(void* __restrict&, hkUint32) {}
};

// src: PC_PDB_2019 0x141e5c0f0
class DualQuaternionSkinning
{
public:
    __forceinline static void prefetchBones(const hclSkinningParameters& parameters)
    {
        hkMath::forcePrefetch<256>(parameters.m_dualQuaternions);
    }

    __forceinline static const void* getBones(const hclSkinningParameters& parameters)
    {
        return parameters.m_dualQuaternions;
    }

    template <class PositionOutput, class NormalOutput, class TangentOutput, class BiTangentOutput>
    __forceinline static void skinVertex(
        const hkUint16& numEntries,
        const hclSkinOperator::BoneInfluence* __restrict& inf,
        const void* __restrict bones,
        const hkVector4f& Pin,
        const hkVector4f& Nin,
        const hkVector4f& Tin,
        const hkVector4f& Bin,
        void* __restrict Pout,
        void* __restrict Nout,
        void* __restrict Tout,
        void* __restrict Bout)
    {
        const hclDualQuaternion* dualQuats = static_cast<const hclDualQuaternion*>(bones);
        hkQuaternionf nonDual;
        hkQuaternionf dual;
        hkVector4f inv255;
        inv255.setAll(1.0f / 255.0f);
        nonDual.m_vec.setZero4();
        dual.m_vec.setZero4();

        switch (numEntries)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex];
                nonDual = dq0.m_nondualQuaternion;
                dual = dq0.m_dualQuaternion;
                inf++;
            }
            break;
        case 2:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                w0.mul4(inv255);
                w1.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 3:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        case 4:
            {
                const hkUint8& w0i = inf->m_weight;
                const hclDualQuaternion& dq0 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w1i = inf->m_weight;
                const hclDualQuaternion& dq1 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w2i = inf->m_weight;
                const hclDualQuaternion& dq2 = dualQuats[inf->m_boneIndex]; inf++;
                const hkUint8& w3i = inf->m_weight;
                const hclDualQuaternion& dq3 = dualQuats[inf->m_boneIndex]; inf++;

                hkVector4f w0, w1, w2, w3;
                loadUCharToVector4(&w0i, w0);
                loadUCharToVector4(&w1i, w1);
                loadUCharToVector4(&w2i, w2);
                loadUCharToVector4(&w3i, w3);
                w0.mul4(inv255);
                w1.mul4(inv255);
                w2.mul4(inv255);
                w3.mul4(inv255);

                nonDual.m_vec.setMul4(dq0.m_nondualQuaternion.m_vec, w0);
                dual.m_vec.setMul4(dq0.m_dualQuaternion.m_vec, w0);
                nonDual.m_vec.addMul4(dq1.m_nondualQuaternion.m_vec, w1);
                dual.m_vec.addMul4(dq1.m_dualQuaternion.m_vec, w1);
                nonDual.m_vec.addMul4(dq2.m_nondualQuaternion.m_vec, w2);
                dual.m_vec.addMul4(dq2.m_dualQuaternion.m_vec, w2);
                nonDual.m_vec.addMul4(dq3.m_nondualQuaternion.m_vec, w3);
                dual.m_vec.addMul4(dq3.m_dualQuaternion.m_vec, w3);

                hkSimdFloat32 lenSq = nonDual.m_vec.lengthSquared<4>();
                hkSimdFloat32 invLen = lenSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                nonDual.m_vec.mul4(invLen);
                dual.m_vec.mul4(invLen);
            }
            break;
        }

        hkVector4f blendedPosition, blendedNormal, blendedTangent, blendedBiTangent;
        PositionOutput::transformDirection(Pin, nonDual, blendedPosition);
        NormalOutput::transformDirection(Nin, nonDual, blendedNormal);
        TangentOutput::transformDirection(Tin, nonDual, blendedTangent);
        BiTangentOutput::transformDirection(Bin, nonDual, blendedBiTangent);

        hkVector4f trans;
        trans.setCross(nonDual.getImag(), dual.getImag());
        hkVector4f dw;
        dw.setBroadcast(dual.m_vec, 3);
        trans.subMul4(nonDual.getImag(), dw);
        hkVector4f ndw;
        ndw.setBroadcast(nonDual.m_vec, 3);
        trans.addMul4(dual.getImag(), ndw);
        trans.mul4(hkSimdFloat32(2.0f));
        blendedPosition.add4(trans);

        PositionOutput::storeBlend(Pout, blendedPosition);
        NormalOutput::storeBlend(Nout, blendedNormal);
        TangentOutput::storeBlend(Tout, blendedTangent);
        BiTangentOutput::storeBlend(Bout, blendedBiTangent);
    }
};

// src: Havok 2010.2.0 / 2014.1.0 SDK hkSkinOperatorGeneric.inl (_skinGeneric)
// src: PC_PDB_2019 0x141e4ad30
template <class Skinning,
          class PositionInput,  class PositionOutput,
          class NormalInput,    class NormalOutput,
          class TangentInput,   class TangentOutput,
          class BiTangentInput, class BiTangentOutput>
void skinBatch(const hclSkinningParameters& parameters)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtSkinBatch";
            hkUint64 ticks = __rdtsc();
            h->m_time0 = hkUint32(ticks);
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hclSkinOperator::BoneInfluence* boneInfluences = parameters.m_boneInfluences;
    const hkUint16* startInfluencePerVertex = parameters.m_startInfluencePerVertex;
    const hkUint16* currentStartInfluence = startInfluencePerVertex;

    const hkUint16 firstInfluence = *currentStartInfluence;
    hkUint16 endEntry = firstInfluence;
    const hclSkinOperator::BoneInfluence* __restrict currentInfluence = boneInfluences + endEntry;
    hkMath::prefetch128(currentInfluence);
    Skinning::prefetchBones(parameters);
    const void* __restrict bones = Skinning::getBones(parameters);

    const hclBuffer& inputBuffer = parameters.m_bufferIn;
    const hclBuffer& outputBuffer = parameters.m_bufferOut;
    const hkUint32 numVertices = inputBuffer.m_positions.m_numElements;

    // Q14: bind const hclVectorBuffer& stream references before cursor reads to match andps operand order.
    const hclVectorBuffer& posInBuf     = inputBuffer.m_positions;
    const hclVectorBuffer& posOutBuf    = outputBuffer.m_positions;
    const void* __restrict positionsIn  = posInBuf.m_bufferStart;
    void*       __restrict positionsOut = posOutBuf.m_bufferStart;
    const hkUint32 positionsInStride    = posInBuf.m_stride;
    const hkUint32 positionsOutStride   = posOutBuf.m_stride;

    const hclVectorBuffer& normInBuf    = inputBuffer.m_normals;
    const hclVectorBuffer& normOutBuf   = outputBuffer.m_normals;
    const void* __restrict normalsIn    = normInBuf.m_bufferStart;
    void*       __restrict normalsOut   = normOutBuf.m_bufferStart;
    const hkUint32 normalsInStride      = normInBuf.m_stride;
    const hkUint32 normalsOutStride     = normOutBuf.m_stride;

    const hclVectorBuffer& tanInBuf     = inputBuffer.m_tangents;
    const hclVectorBuffer& tanOutBuf    = outputBuffer.m_tangents;
    const void* __restrict tangentsIn   = tanInBuf.m_bufferStart;
    void*       __restrict tangentsOut  = tanOutBuf.m_bufferStart;
    const hkUint32 tangentsInStride     = tanInBuf.m_stride;
    const hkUint32 tangentsOutStride    = tanOutBuf.m_stride;

    const hclVectorBuffer& biTanInBuf    = inputBuffer.m_biTangents;
    const hclVectorBuffer& biTanOutBuf   = outputBuffer.m_biTangents;
    const void* __restrict biTangentsIn  = biTanInBuf.m_bufferStart;
    void*       __restrict biTangentsOut = biTanOutBuf.m_bufferStart;
    const hkUint32 biTangentsInStride    = biTanInBuf.m_stride;
    const hkUint32 biTangentsOutStride   = biTanOutBuf.m_stride;

    for (hkUint32 i = 0; i < numVertices; i++)
    {
        PositionInput::prefetchNext(positionsIn, positionsInStride * 4);
        NormalInput::prefetchNext(normalsIn, normalsInStride * 4);
        TangentInput::prefetchNext(tangentsIn, tangentsInStride * 4);
        BiTangentInput::prefetchNext(biTangentsIn, biTangentsInStride * 4);
        PositionOutput::prefetchNext(positionsOut, positionsOutStride * 4);
        NormalOutput::prefetchNext(normalsOut, normalsOutStride * 4);
        TangentOutput::prefetchNext(tangentsOut, tangentsOutStride * 4);
        BiTangentOutput::prefetchNext(biTangentsOut, biTangentsOutStride * 4);

        const hkUint16 startEntry = endEntry;
        endEntry = *(++currentStartInfluence);
        hkMath::prefetch128(currentStartInfluence + 1);

        if (endEntry > startEntry)
        {
            const hkUint16 numEntries = endEntry - startEntry;
            hkMath::prefetch128(currentInfluence + numEntries);

            hkVector4f originalPosition, originalNormal, originalTangent, originalBiTangent;
            PositionInput::getCurrentVector(positionsIn, originalPosition);
            NormalInput::getCurrentVector(normalsIn, originalNormal);
            TangentInput::getCurrentVector(tangentsIn, originalTangent);
            BiTangentInput::getCurrentVector(biTangentsIn, originalBiTangent);

            Skinning::template skinVertex<PositionOutput, NormalOutput, TangentOutput, BiTangentOutput>(
                numEntries, currentInfluence, bones,
                originalPosition, originalNormal, originalTangent, originalBiTangent,
                positionsOut, normalsOut, tangentsOut, biTangentsOut);
        }

        PositionInput::next(positionsIn, positionsInStride);
        NormalInput::next(normalsIn, normalsInStride);
        TangentInput::next(tangentsIn, tangentsInStride);
        BiTangentInput::next(biTangentsIn, biTangentsInStride);

        PositionOutput::next(positionsOut, positionsOutStride);
        NormalOutput::next(normalsOut, normalsOutStride);
        TangentOutput::next(tangentsOut, tangentsOutStride);
        BiTangentOutput::next(biTangentsOut, biTangentsOutStride);
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            hkUint64 ticks = __rdtsc();
            h->m_time0 = hkUint32(ticks);
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

template void skinBatch<DualQuaternionSkinning,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        SimdSkinInput, SimdSkinOutput,
                        EmptySkinInputOutput, EmptySkinInputOutput>(const hclSkinningParameters& parameters);
}   // namespace f4m_141e4ad30
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
