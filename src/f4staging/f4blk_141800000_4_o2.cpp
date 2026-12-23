// src/f4staging/f4blk_141800000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141804000
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141804000 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class hkGeometryProcessing
{
public:
    static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f& point,
                                                       const hkVector4f& start, const hkVector4f& end,
                                                       hkVector4f& displacementOut, float* fractionOut);
};

// src: PC_PDB_2019 0x141804000
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(const hkVector4f& point,
                                                                  const hkVector4f& start,
                                                                  const hkVector4f& end,
                                                                  hkVector4f& displacementOut,
                                                                  float* fractionOut)
{
    hkVector4f startOffset;
    startOffset.setSub(start, point);
    hkVector4f direction;
    direction.setSub(end, start);
    const hkSimdFloat32 unclampedFraction = -startOffset.dot<3>(direction) / direction.lengthSquared<3>();
    hkSimdFloat32 fraction;
    fraction.setClampedZeroOne(unclampedFraction);

    hkVector4f closestOffset;
    closestOffset.setAddMul(startOffset, direction, fraction);
    displacementOut.setNeg<4>(closestOffset);
    if (fractionOut)
        fraction.store<1>(fractionOut);
    return closestOffset.lengthSquared<3>();
}
}   // namespace f4m_141804000
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141804840
namespace f4m_141804840 {
// src: PC_PDB_2019 0x141804840
class hkGeometryProcessing
{
public:
	static bool checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon);
};

// True when p lies on the inner side of all three edges of triangle abc (within epsilon).
bool hkGeometryProcessing::checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);

	{
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f n; n.setCross(pa, pb);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f n; n.setCross(pb, pc);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f n; n.setCross(pc, pa);
		return n.dot<3>(normal) >= epsilon;
	}
}
}   // namespace f4m_141804840

// @f4 0x141804960
namespace f4m_141804960 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

struct hkGeometryProcessing
{
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
                                     hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output);
};



// src: PC_PDB_2019 0x141804960
void hkGeometryProcessing::buildTransposedArray(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output)
{
    hkVector4f packet[4];
    for (int i = 0; i < 4; ++i)
        memcpy(&packet[i], &hkVector4f::getZero(), sizeof(packet[i]));  // Q14: copy the zero vector with aligned integer stores
    const int packetCount = (vertices.getSize() + 3) >> 2;
    int slot = 0;
    hkFourTransposedPointsf* out = output.expandBy(packetCount);

    const int vertexCount = vertices.getSize();
    for (int i = 0; i < vertexCount; ++i)
    {
        packet[slot++] = vertices[i];
        if (slot == 4)
        {
            slot = 0;  // Q14: reset the slot before advancing the output pointer
            hkFourTransposedPointsf* next = out + 1;  // Q14: keep the advanced output pointer in the packet loop
            const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
            out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
            const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
            out = next;  // Q14: preserve the advanced pointer across groups
        }
    }

    if (slot != 0)
    {
        for (ptrdiff_t i = slot; i < 4;)  // Q14: keep the tail index at pointer width
            _mm_store_ps(packet[i++].m_quad.m128_f32, _mm_load_ps(packet[0].m_quad.m128_f32));  // Q14: use aligned float-vector loads and stores

        const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
        out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
    }
}
}   // namespace f4m_141804960

// @f4 0x141804cf0
namespace f4m_141804cf0 {
struct hkGeometry;
class hkVector4f;
struct hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

class hkGeometryProcessing
{
public:
    template <class T, class F>
    struct IFunction;

    static bool generateUniformDistribution(const hkGeometry& geometry, int detail,
                                            hkArray<hkVector4f, hkContainerHeapAllocator>& points,
                                            int seed, int flags,
                                            const IFunction<hkVector4f, float>* function);
};

bool FUN_141804cf0(const hkGeometry& geometry, int detail,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& points, int seed)
{
    return hkGeometryProcessing::generateUniformDistribution(geometry, detail, points, seed, 0, nullptr);
}
}   // namespace f4m_141804cf0
