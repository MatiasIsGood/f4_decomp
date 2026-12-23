// src/f4staging/f4blk_141e40000_c_o2_mhkmaskalign-hkmasktocmpfdat142e9bd90.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142e9bd90
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141e4ce80
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e4ce80 {
// 6 rows (cur.cpp 10): Havok _skinGeneric-shaped outer locals (boneInfluences/startInfluencePerVertex + inputStream/outputStream refs)
#define HK_MASKTOCMP_F DAT_142e9bd90
#define HKMASKALIGN_SPECIAL_MEMBERS

extern unsigned long DAT_145b02f18;

struct hkMonitorStream_local
{
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    __forceinline void addTimer(const char* name)
    {
        if (m_end < m_capacityMinus16)
        {
            struct Cmd
            {
                const char* m_commandAndMonitor;
                hkUint32 m_time0;
            };
            Cmd* h = reinterpret_cast<Cmd*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

struct hclDualQuaternion
{
    hkVector4f m_real;
    hkVector4f m_dual;
    __forceinline const hkVector4f& getReal() const { return m_real; }
    __forceinline const hkVector4f& getDual() const { return m_dual; }
};

struct hclSkinOperator
{
    struct BoneInfluence
    {
        hkUint8 m_boneIndex;
        hkUint8 m_weight;
    };
};

class SimdSkinIO
{
public:
    static __forceinline void prefetch(const char* p, hkUint32 stride) { _mm_prefetch(p + stride * 4, _MM_HINT_NTA); }
    static __forceinline void load(const char* p, hkVector4f& v) { v = *reinterpret_cast<const hkVector4f*>(p); }
    static __forceinline void store(void* __restrict out, hkVector4fParameter v) { *reinterpret_cast<hkVector4f*>(out) = v; }
    static __forceinline void advance(const char*& p, hkUint32 stride) { p += stride; }
    static __forceinline void advanceOut(char* __restrict& p, hkUint32 stride) { p += stride; }
};

class FloatSkinIO
{
public:
    static __forceinline void prefetch(const char* p, hkUint32 stride) { _mm_prefetch(p + stride * 4, _MM_HINT_NTA); }
    static __forceinline void load(const char* p, hkVector4f& v) { v.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32*>(p)); }
    static __forceinline void store(void* __restrict out, hkVector4fParameter v) { v.store<3, HK_IO_BYTE_ALIGNED>(static_cast<hkFloat32*>(out)); }
    static __forceinline void advance(const char*& p, hkUint32 stride) { p += stride; }
    static __forceinline void advanceOut(char* __restrict& p, hkUint32 stride) { p += stride; }
};

class EmptySkinIO
{
public:
    static __forceinline void prefetch(const char*, hkUint32) {}
    static __forceinline void load(const char*, hkVector4f&) {}
    static __forceinline void store(void* __restrict, hkVector4fParameter) {}
    static __forceinline void advance(const char*&, hkUint32) {}
    static __forceinline void advanceOut(char* __restrict&, hkUint32) {}
};

struct hclSkinBatchParams
{
    unsigned char pad00[0x08];
    const hclDualQuaternion* m_dualQuats;
    const hclSkinOperator::BoneInfluence* m_boneWeights;
    const hkUint16* m_vertexStartIndices;
    unsigned char pad20[0x10];
    const char* m_inPos;
    hkUint32 m_numVertices;
    hkUint8 m_inPosStride;
    unsigned char pad3D[0x1B];
    const char* m_inNorm;
    unsigned char pad60[0x04];
    hkUint8 m_inNormStride;
    unsigned char pad65[0x0B];
    const char* m_inTan;
    unsigned char pad78[0x04];
    hkUint8 m_inTanStride;
    unsigned char pad7D[0x0B];
    const char* m_inBiTan;
    unsigned char pad90[0x04];
    hkUint8 m_inBiTanStride;
    unsigned char pad95[0xAB];
    char* m_outPos;
    unsigned char pad148[0x04];
    hkUint8 m_outPosStride;
    unsigned char pad14D[0x1B];
    char* m_outNorm;
    unsigned char pad170[0x04];
    hkUint8 m_outNormStride;
    unsigned char pad175[0x0B];
    char* m_outTan;
    unsigned char pad188[0x04];
    hkUint8 m_outTanStride;
    unsigned char pad18D[0x0B];
    char* m_outBiTan;
    unsigned char pad1A0[0x04];
    hkUint8 m_outBiTanStride;
};


static __forceinline hkSimdFloat32 gc3m(const hkVector4f& v, const hkVector4fComparison& cmp)
{
    __m128 selected = _mm_and_ps(cmp.m_mask, v.m_quad);
    __m128 zwxy = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1,0,3,2));
    selected = _mm_or_ps(selected, zwxy);
    __m128 yxwz = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2,3,0,1));
    selected = _mm_or_ps(selected, yxwz);
    return hkSimdFloat32::convert(selected);
}
struct DualQuaternionSkinning
{
    static __forceinline hkSimdFloat32 weightToSimd(hkUint8 w, hkSimdFloat32Parameter inv255)
    {
        hkSimdFloat32 s((hkFloat32)w); s.mul(inv255); return s;
    }

    static __forceinline hkVector4f rotateDir(hkVector4fParameter q0, hkVector4fParameter v, const hkVector4fComparison& m3)
    {
        hkVector4f t;
        t.setCross(q0, v);
        t.addMul(gc3m(q0, m3), v);
        hkVector4f r;
        r.setCross(q0, t);
        r.mul(hkSimdFloat32(2.0f));
        r.add(v);
        return r;
    }

    template <typename PosOut, typename NormOut, typename TanOut, typename BiTanOut>
    static __forceinline void skinVertex(
        const hkUint16& numInfluences,
        const hclSkinOperator::BoneInfluence* __restrict& boneInfluence,
        const void* __restrict transforms,
        const hkVector4f& pos,
        const hkVector4f& norm,
        const hkVector4f& tan,
        const hkVector4f& bitan,
        void* __restrict outPos,
        void* __restrict outNorm,
        void* __restrict outTan,
        void* __restrict outBiTan)
    {
        const hclDualQuaternion* __restrict dualQuats = static_cast<const hclDualQuaternion*>(transforms);
        const hkSimdFloat32 inv255(1.0f / 255.0f);

        hkVector4fComparison m3; m3.set((hkVector4ComparisonMask::Mask)(hkVector4ComparisonMask::MASK_X << 3));
        hkVector4f q0; q0.setZero();
        hkVector4f q1; q1.setZero();

        switch (numInfluences)
        {
        case 1:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                ++boneInfluence;
                q0 = dq0.m_real;
                q1 = dq0.m_dual;
            }
            break;
        case 2:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkVector4f r0, r1, d0, d1;
                r0.setMul(dq0.m_real, w0); r1.setMul(dq1.m_real, w1);
                q0.setAdd(r0, r1);
                d0.setMul(dq0.m_dual, w0); d1.setMul(dq1.m_dual, w1);
                q1.setAdd(d0, d1);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        case 3:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq2 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w2r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkSimdFloat32 w2 = weightToSimd(w2r, inv255);
                hkVector4f r0, r1, r2, d0, d1, d2;
                r0.setMul(dq0.m_real, w0); r1.setMul(dq1.m_real, w1); r2.setMul(dq2.m_real, w2);
                q0.setAdd(r0, r1); q0.add(r2);
                q1.setMul(dq0.m_dual, w0); q1.addMul(dq1.m_dual, w1); q1.addMul(dq2.m_dual, w2);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        case 4:
            {
                const hclDualQuaternion& dq0 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w0r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq1 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w1r = boneInfluence->m_weight;
                int __dz27 = 0; (void)__dz27;
                ++boneInfluence;
                const hclDualQuaternion& dq2 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w2r = boneInfluence->m_weight;
                ++boneInfluence;
                const hclDualQuaternion& dq3 = dualQuats[boneInfluence->m_boneIndex];
                const hkUint8& w3r = boneInfluence->m_weight;
                ++boneInfluence;
                hkSimdFloat32 w0 = weightToSimd(w0r, inv255);
                hkSimdFloat32 w1 = weightToSimd(w1r, inv255);
                hkSimdFloat32 w2 = weightToSimd(w2r, inv255);
                hkSimdFloat32 w3 = weightToSimd(w3r, inv255);
                q0.setMul(dq0.m_real, w0); q0.addMul(dq1.m_real, w1); q0.addMul(dq2.m_real, w2); q0.addMul(dq3.m_real, weightToSimd(w3r, inv255));
                q1.setMul(dq0.m_dual, w0); q1.addMul(dq1.m_dual, w1); q1.addMul(dq2.m_dual, w2); q1.addMul(dq3.m_dual, w3);
                hkSimdFloat32 invLen = q0.lengthInverse<4>();
                q0.mul(invLen);
                q1.mul(invLen);
            }
            break;
        default:
            break;
        }
        hkVector4f rotP = rotateDir(q0, pos, m3);
        hkVector4f rotN = rotateDir(q0, norm, m3);
        hkVector4f rotT = rotateDir(q0, tan, m3);
        hkVector4f rotB = rotateDir(q0, bitan, m3);
        hkVector4f trans;
        trans.setCross(q0, q1);
        trans.subMul(gc3m(q1, m3), q0);
        trans.addMul(gc3m(q0, m3), q1);
        trans.mul(hkSimdFloat32(2.0f));
        hkVector4f outP;
        outP.setAdd(rotP, trans);
        PosOut::store(outPos, outP);
        NormOut::store(outNorm, rotN);
        TanOut::store(outTan, rotT);
        BiTanOut::store(outBiTan, rotB);
    }
};

void FUN_141e4ce80(const hclSkinBatchParams* params)
{
    static_cast<hkMonitorStream_local*>(TlsGetValue(DAT_145b02f18))->addTimer("TtSkinBatch");

    const hkUint16* startInfluencePerVertex = params->m_vertexStartIndices;
    const hkUint16* startIndices = startInfluencePerVertex;
    hkUint16 curStart = *startIndices;
    const hclSkinOperator::BoneInfluence* boneInfluences = params->m_boneWeights;
    const hclSkinOperator::BoneInfluence* __restrict bw = boneInfluences + curStart;
    _mm_prefetch(reinterpret_cast<const char*>(bw), _MM_HINT_NTA);

    const hclDualQuaternion* __restrict dualQuats = params->m_dualQuats;
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x00, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x40, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0x80, _MM_HINT_NTA);
    _mm_prefetch(reinterpret_cast<const char*>(dualQuats) + 0xC0, _MM_HINT_NTA);

    const hkUint32 numVertices = params->m_numVertices;
    const hclSkinBatchParams& inputStream = *params;
    const hclSkinBatchParams& outputStream = *params;
    const char* inPos = inputStream.m_inPos;
    char* __restrict outPos = outputStream.m_outPos;
    const hkUint32 inPosStride = inputStream.m_inPosStride;
    const hkUint32 outPosStride = outputStream.m_outPosStride;
    const char* inNorm = inputStream.m_inNorm;
    char* __restrict outNorm = outputStream.m_outNorm;
    const hkUint32 inNormStride = inputStream.m_inNormStride;
    const hkUint32 outNormStride = outputStream.m_outNormStride;
    const char* inTan = inputStream.m_inTan;
    char* __restrict outTan = outputStream.m_outTan;
    const hkUint32 inTanStride = inputStream.m_inTanStride;
    const hkUint32 outTanStride = outputStream.m_outTanStride;
    const char* inBiTan = inputStream.m_inBiTan;
    char* __restrict outBiTan = outputStream.m_outBiTan;
    const hkUint32 inBiTanStride = inputStream.m_inBiTanStride;
    const hkUint32 outBiTanStride = outputStream.m_outBiTanStride;

    for (hkUint32 v = 0; v < numVertices; ++v)
    {
        SimdSkinIO::prefetch(inPos, inPosStride);
        FloatSkinIO::prefetch(inNorm, inNormStride);
        EmptySkinIO::prefetch(inTan, inTanStride);
        EmptySkinIO::prefetch(inBiTan, inBiTanStride);
        SimdSkinIO::prefetch(outPos, outPosStride);
        FloatSkinIO::prefetch(outNorm, outNormStride);
        EmptySkinIO::prefetch(outTan, outTanStride);
        EmptySkinIO::prefetch(outBiTan, outBiTanStride);

        ++startIndices;
        hkUint16 prevStart = curStart;
        curStart = *startIndices;
        _mm_prefetch(reinterpret_cast<const char*>(startIndices + 1), _MM_HINT_NTA);

        if (curStart > prevStart)
        {
            hkUint16 numInfluences = static_cast<hkUint16>(curStart - prevStart);
            _mm_prefetch(reinterpret_cast<const char*>(bw + numInfluences), _MM_HINT_NTA);

            hkVector4f vPos; SimdSkinIO::load(inPos, vPos);
            hkVector4f vNorm; FloatSkinIO::load(inNorm, vNorm);
            hkVector4f vTan; EmptySkinIO::load(inTan, vTan);
            hkVector4f vBiTan; EmptySkinIO::load(inBiTan, vBiTan);
            DualQuaternionSkinning::skinVertex<SimdSkinIO, FloatSkinIO, EmptySkinIO, EmptySkinIO>(
                numInfluences, bw, dualQuats, vPos, vNorm, vTan, vBiTan, outPos, outNorm, outTan, outBiTan);
        }

        SimdSkinIO::advance(inPos, inPosStride);
        FloatSkinIO::advance(inNorm, inNormStride);
        EmptySkinIO::advance(inTan, inTanStride);
        EmptySkinIO::advance(inBiTan, inBiTanStride);
        SimdSkinIO::advanceOut(outPos, outPosStride);
        FloatSkinIO::advanceOut(outNorm, outNormStride);
        EmptySkinIO::advanceOut(outTan, outTanStride);
        EmptySkinIO::advanceOut(outBiTan, outBiTanStride);
    }

    static_cast<hkMonitorStream_local*>(TlsGetValue(DAT_145b02f18))->addTimer("Et");
}
}   // namespace f4m_141e4ce80
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
