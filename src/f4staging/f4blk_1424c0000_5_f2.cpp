// src/f4staging/f4blk_1424c0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1424c5240
namespace f4m_1424c5240 {
struct Point2_1424c5240
{
    float x;  
    float y;  
};

struct Object_1424c5240
{
    float x;  
    float y;  
    float z;  
};

bool FUN_1424c5240(const Point2_1424c5240* a, const Point2_1424c5240* b, const Point2_1424c5240* c, const Point2_1424c5240* d, Object_1424c5240* result)
{
    float denom = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (denom == 0.0f)
        return false;

    float inv = 1.0f / denom;

    float t = ((b->x - d->x) * (c->y - d->y) - (c->x - d->x) * (b->y - d->y)) * inv;
    result->x = t;

    float u = ((c->x - d->x) * (a->y - d->y) - (a->x - d->x) * (c->y - d->y)) * inv;
    result->y = u;

    float v = ((a->x - d->x) * (b->y - d->y) - (b->x - d->x) * (a->y - d->y)) * inv;
    result->z = v;

    return true;
}
}   // namespace f4m_1424c5240

// @f4 0x1424c55a0
namespace f4m_1424c55a0 {
// src: PC_PDB_2019 0x1424c55a0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3 operator*(float afScalar) const
	{
		NiPoint3 r;
		r.x = x * afScalar;
		r.y = y * afScalar;
		r.z = z * afScalar;
		return r;
	}
	NiPoint3 operator+(const NiPoint3& arPt) const
	{
		NiPoint3 r;
		r.x = x + arPt.x;
		r.y = y + arPt.y;
		r.z = z + arPt.z;
		return r;
	}
};

class BSNavmeshMath {
public:
	static void ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
	                                    const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint);
};

void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart,
                                            const NiPoint3& arSegmentEnd, float& arfRetPercent, NiPoint3& arRetPoint)
{
	NiPoint3 seg;
	seg.x = arSegmentEnd.x - arSegmentStart.x;
	seg.y = arSegmentEnd.y - arSegmentStart.y;
	seg.z = arSegmentEnd.z - arSegmentStart.z;
	float lengthSq = seg.x * seg.x;
	lengthSq += seg.y * seg.y;
	lengthSq += seg.z * seg.z;
	if (lengthSq < 1.1920929e-7f) {
		arRetPoint.x = arSegmentEnd.x;
		arRetPoint.y = arSegmentEnd.y;
		arRetPoint.z = arSegmentEnd.z;
		arfRetPercent = 1.0f;
	} else {
		NiPoint3 diff;
		diff.x = arPoint.x - arSegmentStart.x;
		diff.y = arPoint.y - arSegmentStart.y;
		diff.z = arPoint.z - arSegmentStart.z;
		float dot = diff.x * seg.x + diff.y * seg.y + diff.z * seg.z;
		if (dot <= 0.0f) {
			arRetPoint.x = arSegmentStart.x;
			arRetPoint.y = arSegmentStart.y;
			arRetPoint.z = arSegmentStart.z;
			arfRetPercent = 0.0f;
		} else if (lengthSq <= dot) {
			arRetPoint.x = arSegmentEnd.x;
			arRetPoint.y = arSegmentEnd.y;
			arRetPoint.z = arSegmentEnd.z;
			arfRetPercent = 1.0f;
		} else {
			float t = dot / lengthSq;
			arfRetPercent = t;
			NiPoint3 projected = arSegmentStart + seg * t;
			arRetPoint.x = projected.x;
			arRetPoint.y = projected.y;
			arRetPoint.z = projected.z;
		}
	}
}
}   // namespace f4m_1424c55a0

// @f4 0x1424c5970
namespace f4m_1424c5970 {
extern const float DAT_142c4b198;

__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}

    NiPoint3A(__m128 aQuad)
    {
        _mm_store_ps(&x, aQuad);
    }

    NiPoint3A& operator=(const NiPoint3A& arOther)
    {
        _mm_store_ps(&x, arOther.Load());
        return *this;
    }

    __m128 Load() const
    {
        return _mm_load_ps(&x);
    }

    NiPoint3A operator-(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_sub_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator+(const NiPoint3A& arOther) const
    {
        return NiPoint3A(_mm_add_ps(Load(), arOther.Load()));
    }

    NiPoint3A operator*(float afScalar) const
    {
        __m128 s = _mm_set_ss(afScalar);
        return NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(s, s, 0), Load()));
    }

    float Dot(const NiPoint3A& arOther) const
    {
        __m128 m = _mm_mul_ps(Load(), arOther.Load());
        __m128 t = _mm_shuffle_ps(m, m, _MM_SHUFFLE(2, 1, 2, 1));
        m = _mm_add_ss(m, t);
        t = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
        return _mm_cvtss_f32(_mm_add_ss(m, t));
    }

    float pad;
};

class BSNavmeshMath
{
public:
    // src: PC_PDB_2019 0x1424c5970
    static bool GetIntersectionOfPlaneAndSegment(
        const NiPoint3A& arPlaneNormal,
        float afPlaneDistance,
        const NiPoint3A& arSegmentPos0,
        const NiPoint3A& arSegmentPos1,
        NiPoint3A& arOutIntersection);
};

// src: PC_PDB_2019 0x1424c5970
bool BSNavmeshMath::GetIntersectionOfPlaneAndSegment(
    const NiPoint3A& arPlaneNormal,
    float afPlaneDistance,
    const NiPoint3A& arSegmentPos0,
    const NiPoint3A& arSegmentPos1,
    NiPoint3A& arOutIntersection)
{
    NiPoint3A kDelta = arSegmentPos1 - arSegmentPos0;
    float fDot0 = arPlaneNormal.Dot(arSegmentPos0);
    float fDot1 = arPlaneNormal.Dot(arSegmentPos1);

    if ((fDot0 < afPlaneDistance && fDot1 > afPlaneDistance) ||
        (fDot1 < afPlaneDistance && fDot0 > afPlaneDistance))
    {
        float fDenom = kDelta.Dot(arPlaneNormal);
        if (fabsf(fDenom) > DAT_142c4b198)
        {
            float fT = (afPlaneDistance - fDot0) / fDenom;
            if (fT >= 0.0f && fT <= 1.0f)
            {
                arOutIntersection = (kDelta * fT) + arSegmentPos0;
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1424c5970
