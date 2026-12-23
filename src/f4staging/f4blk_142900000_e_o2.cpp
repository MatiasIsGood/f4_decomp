// src/f4staging/f4blk_142900000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x14290e060
namespace f4m_14290e060 {
struct AllocBuffer_14290e060 {
    uint64_t limit;
    void* data;
};

extern "C" uint32_t FUN_1428a4310();
extern "C" void FUN_1429034e0(AllocBuffer_14290e060* buffer, size_t size, bool flag);

// src: PC_PDB_2019 0x14290e060
void* FUN_14290e060()
{
    AllocBuffer_14290e060 buffer;
    int count = (int)FUN_1428a4310() + 2;
    buffer.limit = 0x7fffffff;
    buffer.data = nullptr;
    FUN_1429034e0(&buffer, 0x44, false);
    FUN_1429034e0(&buffer, 0x5ed8, false);
    FUN_1429034e0(&buffer, (size_t)(((count + 0x1f) >> 5) * 2) * 4 + 0x10, false);
    FUN_1429034e0(&buffer, 0x690, false);
    FUN_1429034e0(&buffer, (size_t)count * 2 + 0x10, false);
    return buffer.data;
}
}   // namespace f4m_14290e060

// @f4 0x14290e190
namespace f4m_14290e190 {
struct PortalHeader {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t count;
    uint32_t offset;
};

struct PortalTable {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint32_t field80;
    uint32_t clusterOffset;
};

struct MappedTome {
    uint64_t field00;
    PortalHeader* header;
    PortalTable* table;
    const uint8_t* base;

    const uint8_t* getClusterPortals(uint32_t index) const {
        uint32_t offset = index * 16 + table->clusterOffset;
        if (offset == 0)
            return 0;
        return reinterpret_cast<const uint8_t*>(table) + offset;
    }
};

struct ClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtClusterNode {
    uint32_t index;
    uint32_t count;
};

struct ExtPortalStream {
    const uint8_t* base;
    uint32_t offset;
    uint32_t stride;
    uint32_t count;

    ExtPortalStream() {}
    ExtPortalStream(const uint8_t* b, uint32_t off, uint32_t str, uint32_t cnt)
        : base(b), offset(off), stride(str), count(cnt) {}
};

struct PortalIterator {
    uint64_t field00;
    const uint8_t* entry;
    uint32_t count;
    uint32_t field14;
    ExtPortalStream extStream;
    uint8_t done;

    void setPortals(const uint8_t* ptr, uint32_t cnt) {
        entry = ptr;
        count = ptr ? cnt : 0;
        _mm_prefetch(reinterpret_cast<const char*>(ptr), _MM_HINT_T0);
    }

    uint32_t FUN_14290e190(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext);
};

uint32_t PortalIterator::FUN_14290e190(MappedTome& tome, ClusterNode& cluster, ExtClusterNode& ext)
{
    extStream.count = 0;
    done = 0;

    PortalHeader* header = tome.header;
    if (header != 0 && header->count != 0) {
        extStream = ExtPortalStream(tome.base, ext.index * 16 + header->offset, 16, ext.count);
    }

    uint32_t clusterCount = cluster.count;
    const uint8_t* portals = tome.getClusterPortals(cluster.index);
    setPortals(portals, clusterCount);
    return extStream.count + count;
}
}   // namespace f4m_14290e190

// @f4 0x14290e2a0
namespace f4m_14290e2a0 {
extern __m128 DAT_146733700;
extern const __m128 DAT_14309b9c0;

namespace Umbra
{
	typedef __m128 SIMDRegister;
	typedef __m128i SIMDRegister32;

	static inline SIMDRegister SIMDAdd(SIMDRegister a, SIMDRegister b) { return _mm_add_ps(a, b); }
	static inline SIMDRegister SIMDSub(SIMDRegister a, SIMDRegister b) { return _mm_sub_ps(a, b); }
	static inline SIMDRegister SIMDMultiply(SIMDRegister a, SIMDRegister b) { return _mm_mul_ps(a, b); }
	static inline SIMDRegister SIMDMin(SIMDRegister a, SIMDRegister b) { return _mm_min_ps(a, b); }
	static inline SIMDRegister SIMDMax(SIMDRegister a, SIMDRegister b) { return _mm_max_ps(a, b); }
	static inline SIMDRegister SIMDBitwiseAnd(SIMDRegister a, SIMDRegister b) { return _mm_and_ps(a, b); }
	static inline SIMDRegister SIMDZero() { return _mm_setzero_ps(); }
	static inline SIMDRegister SIMDLoadAligned(const float* a) { return _mm_load_ps(a); }
	static inline void SIMDStoreAligned(float* dst, SIMDRegister a) { _mm_store_ps(dst, a); }
	template <int I> static inline SIMDRegister SIMDReplicate(SIMDRegister a) { return _mm_shuffle_ps(a, a, _MM_SHUFFLE(I, I, I, I)); }
	static inline SIMDRegister SIMDIntToFloat(SIMDRegister32 a) { return _mm_cvtepi32_ps(a); }
	static inline SIMDRegister32 SIMDSet1(int a) { return _mm_set1_epi32(a); }
	static inline SIMDRegister32 SIMDSet(int a, int b, int c, int d) { return _mm_set_epi32(d, c, b, a); }

	static inline float SIMDStoreScalar(SIMDRegister a)
	{
		float f;
		_mm_store_ss(&f, a);
		return f;
	}

	static inline SIMDRegister SIMDDot4(SIMDRegister a)
	{
		return SIMDAdd(SIMDAdd(SIMDAdd(SIMDReplicate<1>(a), SIMDReplicate<0>(a)), SIMDReplicate<2>(a)), SIMDReplicate<3>(a));
	}

	template <class T>
	static inline const T& min(const T& a, const T& b)
	{
		return (a >= b) ? b : a;
	}

	class Vector3
	{
	public:
		Vector3() {}
		Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

		float& operator[](int i) { return lane[i]; }
		const float& operator[](int i) const { return lane[i]; }

		Vector3 operator-(const Vector3& o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
		Vector3 operator+(const Vector3& o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
		Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
		Vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
		Vector3& operator-=(const Vector3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }

		float dot(const Vector3& o) const { return y * o.y + x * o.x + z * o.z; }
		float lengthSqr() const { return y * y + x * x + z * z; }
		float length() const { return sqrtf(lengthSqr()); }
		Vector3& normalize(float& len)
		{
			float l = length();
			len = l;
			if (l != 0.0f)
			{
				float inv = 1.0f / l;
				x *= inv;
				y *= inv;
				z *= inv;
			}
			return *this;
		}

		union
		{
			struct { float x, y, z; };
			float lane[3];
		};
	};

	// four-float SIMD vector, 16-byte aligned so it loads and stores as one aligned register
	struct __declspec(align(16)) Vector4
	{
		Vector4() { v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 0.0f; }
		Vector4(const Vector3& a, float w) { v[0] = a.x; v[1] = a.y; v[2] = a.z; v[3] = w; }

		float& operator[](int i) { return v[i]; }
		const float& operator[](int i) const { return v[i]; }

		float v[4];
	};

	class Portal
	{
	public:
		bool isPolygon() const { return ((m_data >> 27) & 1) != 0; }
		int getSide() const { return (int)((m_data >> 29) & 7); }
		int getAxis() const { return getSide() >> 1; }
		int getPlaneCoord() const { return (int)(m_target & 0xffff); }
		int getMinU() const { return (int)(m_xy >> 16); }
		int getMaxU() const { return (int)(m_xy & 0xffff); }
		int getMinV() const { return (int)(m_zw >> 16); }
		int getMaxV() const { return (int)(m_zw & 0xffff); }
		uint32_t getVertexIndex() const { return m_zw >> 12; }
		int getVertexCount() const { return (int)(m_zw & 0xfff); }

		uint32_t m_data;
		uint32_t m_target;
		uint32_t m_xy;
		uint32_t m_zw;
	};

	class ImpTome
	{
	public:
		// Q14: read the y component through the value accessor to reproduce
		// the load order of a triangle-fan copy. The source vertex is unchanged.
		Vector3 getFanVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 vertex;
			vertex.x = p[i].x;
			vertex.y = getPortalVertex(i)[1];
			vertex.z = p[i].z;
			return vertex;
		}

		const Vector3* getPortalVertices() const
		{
			return reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(this) + m_portalVerticesOfs);
		}

		Vector3 getPortalVertexRaw(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			Vector3 r = p[i];
			return r;
		}

		Vector3 getPortalVertex(size_t i) const
		{
			const Vector3* p = getPortalVertices();
			return Vector3(p[i].x, p[i].y, p[i].z);
		}

		Vector3 getBoundsMin() const { return Vector3(m_boundsMin[0], m_boundsMin[1], m_boundsMin[2]); }
		Vector3 getBoundsMax() const { return Vector3(m_boundsMax[0], m_boundsMax[1], m_boundsMax[2]); }

		uint32_t unk00;
		uint32_t unk04;
		uint32_t unk08;
		uint32_t unk0c;
		uint32_t unk10;
		float m_boundsMin[3];
		float m_boundsMax[3];
		uint32_t unk2c;
		uint32_t unk30;
		uint32_t unk34;
		uint32_t unk38;
		uint32_t unk3c;
		uint32_t unk40;
		uint32_t unk44;
		uint32_t unk48;
		uint32_t unk4c;
		uint32_t unk50;
		uint32_t unk54;
		uint32_t unk58;
		uint32_t unk5c;
		uint32_t unk60;
		uint32_t unk64;
		uint32_t unk68;
		uint32_t unk6c;
		uint32_t m_portalVerticesOfs;
	};

	static inline float unquantize(int v)
	{
		return SIMDStoreScalar(SIMDMultiply(SIMDIntToFloat(SIMDSet1(v)), DAT_146733700));
	}

	static inline SIMDRegister unquantize4(int a, int b, int c, int d)
	{
		return SIMDMultiply(SIMDIntToFloat(SIMDSet(a, b, c, d)), DAT_146733700);
	}

	class MappedTome
	{
	public:
		bool intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const;

		uint64_t unk00;
		uint64_t unk08;
		const ImpTome* m_tome;
	};
}

// Q14: same-unit point-to-triangle squared distance, reconstructed from the local call target.
// The helper uses an absolute determinant and rejects degenerate triangles.
// It is included for the call's register usage. Only intersectPortalSphere is claimed here.
// @f4-second-body 0x14290f570
static float FUN_14290f570(const Umbra::Vector3& point, const Umbra::Vector3& v0, const Umbra::Vector3& v1, const Umbra::Vector3& v2)
{
	Umbra::Vector3 diff = v0 - point;
	Umbra::Vector3 edge0 = v1 - v0;
	Umbra::Vector3 edge1 = v2 - v0;
	float a00 = edge0.dot(edge0);
	float a01 = edge0.dot(edge1);
	float a11 = edge1.dot(edge1);
	float b0 = diff.dot(edge0);
	float b1 = diff.dot(edge1);
	float c = diff.dot(diff);
	float det = fabsf(a00 * a11 - a01 * a01);
	float s = a01 * b1 - a11 * b0;
	float t = a01 * b0 - a00 * b1;
	if (det < 1.0e-4f)
		return FLT_MAX;
	
	float sqrDist;
	if (s + t <= det)
	{
		if (s < 0.0f)
		{
			if (t < 0.0f)
			{
				if (b0 < 0.0f)
				{
					t = 0.0f;
					if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
					else { s = -b0 / a00; sqrDist = b0 * s + c; }
				}
				else
				{
					s = 0.0f;
					if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
					else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
					else { t = -b1 / a11; sqrDist = b1 * t + c; }
				}
			}
			else
			{
				s = 0.0f;
				if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else if (-b1 >= a11) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			t = 0.0f;
			if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
			else if (-b0 >= a00) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
			else { s = -b0 / a00; sqrDist = b0 * s + c; }
		}
		else
		{
			float invDet = 1.0f / det;
			s *= invDet;
			t *= invDet;
			sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
		}
	}
	else
	{
		if (s < 0.0f)
		{
			float tmp0 = a01 + b0;
			float tmp1 = a11 + b1;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				s = 0.0f;
				if (tmp1 <= 0.0f) { t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else if (b1 >= 0.0f) { t = 0.0f; sqrDist = c; }
				else { t = -b1 / a11; sqrDist = b1 * t + c; }
			}
		}
		else if (t < 0.0f)
		{
			float tmp0 = a01 + b1;
			float tmp1 = a00 + b0;
			if (tmp1 > tmp0)
			{
				float numer = tmp1 - tmp0;
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { t = 1.0f; s = 0.0f; sqrDist = a11 + 2.0f * b1 + c; }
				else { t = numer / denom; s = 1.0f - t; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
			else
			{
				t = 0.0f;
				if (tmp1 <= 0.0f) { s = 1.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else if (b0 >= 0.0f) { s = 0.0f; sqrDist = c; }
				else { s = -b0 / a00; sqrDist = b0 * s + c; }
			}
		}
		else
		{
			float numer = a11 + b1 - a01 - b0;
			if (numer <= 0.0f) { s = 0.0f; t = 1.0f; sqrDist = a11 + 2.0f * b1 + c; }
			else
			{
				float denom = a00 - 2.0f * a01 + a11;
				if (numer >= denom) { s = 1.0f; t = 0.0f; sqrDist = a00 + 2.0f * b0 + c; }
				else { s = numer / denom; t = 1.0f - s; sqrDist = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c; }
			}
		}
	}
	return fabsf(sqrDist);
}

// src: reasoned from Umbra::ImpTome portal layout and sibling portal traversal functions
// Sphere against a stored portal shape: a disc with a triangle fan (flag bit 27) or a quantised rectangle inside the
// tile bounds. Folds the penetration depth or the gap into the optional minimum outputs; returns true when inside.
bool Umbra::MappedTome::intersectPortalSphere(const Portal& portal, const Vector3& point, float radius, float* insideDist, float* outsideDist) const
{
	float radiusSq = radius * radius;
	if (portal.isPolygon())
	{
		const ImpTome* tome = m_tome;
		uint32_t index = portal.getVertexIndex();
		int count = portal.getVertexCount();

		float innerRadius = tome->getPortalVertexRaw((size_t)index + 2)[1];
		Vector3 center = tome->getPortalVertex(index);
		const Vector3& normal = tome->getPortalVertex((size_t)index + 1);
		float outerRadius = tome->getPortalVertexRaw((size_t)index + 2)[2];
		float planeD = tome->getPortalVertexRaw((size_t)index + 2).x;

		// Q14: accumulate Y, X, Z explicitly to preserve the original product order.
		float planeDist = normal.y * point.y;
		planeDist += normal.x * point.x;
		planeDist += normal.z * point.z;
		planeDist += planeD;
		Vector3 diff = center - point;
		Vector3 proj = point - normal * planeDist;
		proj -= center;
		float dist;
		proj.normalize(dist);

		float clampedOuter = min(dist, outerRadius);
		Vector3 outerVec = diff + proj * clampedOuter;
		float outerSq = outerVec.lengthSqr();
		if (outerSq > radiusSq)
		{
			if (outsideDist)
				*outsideDist = min(sqrtf(outerSq) - radius, *outsideDist);
			return false;
		}

		float clampedInner = min(dist, innerRadius);
		Vector3 innerVec = diff + proj * clampedInner;
		float innerSq = innerVec.lengthSqr();
		if (innerSq < radiusSq)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(innerSq), *insideDist);
			return true;
		}

		float minDistSq = FLT_MAX;
		int numTris = count - 5;
		for (int i = 0; i < numTris; i++)
		{
			Vector3 v0 = tome->getPortalVertex((size_t)index + 3);
			Vector3 v1 = tome->getPortalVertex((size_t)index + 4 + i);
			Vector3 v2 = tome->getFanVertex((size_t)index + 5 + i);
			float triDistSq = FUN_14290f570(point, v0, v1, v2);
			minDistSq = min(triDistSq, minDistSq);
			if (!insideDist && minDistSq <= radiusSq)
				break;
		}

		bool inside = (minDistSq <= radiusSq);
		if (inside)
		{
			if (insideDist)
				*insideDist = min(radius - sqrtf(minDistSq), *insideDist);
		}
		else if (outsideDist)
		{
			*outsideDist = min(sqrtf(minDistSq) - radius, *outsideDist);
		}
		return inside;
	}

	const ImpTome* tome = m_tome;
	int axis = portal.getAxis();
	float expand = 0.0f;
	Vector3 mn = tome->getBoundsMin();
	Vector3 mx = tome->getBoundsMax();

	Vector4 boxMin;
	Vector4 boxMax;
	Vector4 uv;

	float tPlane = unquantize(portal.getPlaneCoord());
	SIMDRegister t4 = unquantize4(portal.getMinU(), portal.getMaxU(), portal.getMinV(), portal.getMaxV());
	SIMDStoreAligned(uv.v, t4);

	float p = mn[axis] * (1.0f - tPlane) + mx[axis] * tPlane;
	boxMax[axis] = p;
	boxMin[axis] = p;

	int a1 = (axis + 1) % 3;
	float lo1 = mn[a1];
	float hi1 = mx[a1];
	boxMin[a1] = (lo1 * (1.0f - uv[0]) + hi1 * uv[0]) - expand;
	boxMax[a1] = (lo1 * (1.0f - uv[1]) + hi1 * uv[1]) + expand;

	int a2 = (a1 + 1) % 3;
	float lo2 = mn[a2];
	float hi2 = mx[a2];
	boxMin[a2] = (lo2 * (1.0f - uv[2]) + hi2 * uv[2]) - expand;
	boxMax[a2] = (lo2 * (1.0f - uv[3]) + hi2 * uv[3]) + expand;

	Vector4 pt(point, 0.0f);

	SIMDRegister pVec = SIMDLoadAligned(pt.v);
	SIMDRegister clamped = SIMDMin(SIMDLoadAligned(boxMax.v), SIMDMax(SIMDLoadAligned(boxMin.v), pVec));
	SIMDRegister delta = SIMDBitwiseAnd(SIMDSub(clamped, pVec), DAT_14309b9c0);
	float distSq = SIMDStoreScalar(SIMDDot4(SIMDMultiply(delta, delta)));

	bool inside = (distSq <= radiusSq);
	if (inside)
	{
		if (insideDist)
			*insideDist = min(radius - sqrtf(distSq), *insideDist);
	}
	else if (outsideDist)
	{
		*outsideDist = min(sqrtf(distSq) - radius, *outsideDist);
	}
	return inside;
}
}   // namespace f4m_14290e2a0

// @f4 0x14290eb90
namespace f4m_14290eb90 {
// A three-component vector.  src: reasoned name
struct Vector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The unit scale used when normalising.  src: reasoned name
extern "C" float DAT_142c48d60;

// Normalises the vector in place and reports its original length.
// src: reasoned name
Vector3* NormalizeVector(Vector3* vector, float* length)
{
    float len = sqrtf(vector->m_x * vector->m_x + vector->m_y * vector->m_y +
                      vector->m_z * vector->m_z);
    *length = len;

    if (len != 0.0f) {
        float scale = DAT_142c48d60 / len;
        vector->m_x *= scale;
        vector->m_y *= scale;
        vector->m_z *= scale;
    }

    return vector;
}
}   // namespace f4m_14290eb90

// @f4 0x14290ec20
namespace f4m_14290ec20 {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  float lengthSquared() const { return x * x + y * y + z * z; }
  float distance(const Vector3 &p) const {
    Vector3 delta = {x - p.x, y - p.y, z - p.z};
    return sqrtf(delta.lengthSquared());
  }
};
struct Portal {
  unsigned flags, depth, horizontal, vertical;
  Portal() : flags(0), depth(0), horizontal(0), vertical(0) {}
  static inline unsigned gateBit(unsigned flags) {
    return (static_cast<unsigned char>(flags >> 27) & 1);
  }
};
struct PortalRange {
  uint64_t packed;
  int first() const { return static_cast<int>(packed); }
  int count() const { return static_cast<int>(packed >> 32); }
};
struct Cluster {
  unsigned words[5];
  PortalRange portals() const {
    PortalRange range;
    memcpy(&range, words, sizeof(range));
    return range;
  }
};

struct ImpTome {
  unsigned version, checksum, byteSize, metadata[2];
  Vector3 minimum, maximum;
  unsigned spatialIndex[17];
  unsigned gateVertices, gateVertexCount, gateIndices;
  int numClusters;
  unsigned clusterOffset, portalOffset;
  unsigned objectTables[10];
  int numTomes, hasPortalStarts;
  unsigned portalStartsOffset;
  template <class T> const T *at(unsigned offset) const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + offset);
  }
  int portalCount() const;
  Vector3 FUN_14290dc50(const Portal &) const;
};
__forceinline int ImpTome::portalCount() const {
  if (hasPortalStarts)
    return at<int>(portalStartsOffset)[numTomes];
  const Cluster *array = at<Cluster>(clusterOffset);
  ptrdiff_t index = numClusters;
  Cluster last = *(array + index - 1);
  return last.portals().first() + last.portals().count();
}

struct TomeContext {
  unsigned indices[4], gateMap, externalClusters, externalPortals;
};
struct DataArray {
  const char *base;
  struct Layout {
    unsigned offset;
    int stride, count;
  } layout;
  DataArray() : base(0) {
    layout.offset = 0;
    layout.stride = sizeof(Portal);
    layout.count = 0;
  }
  const char *pointer() const {
    if (!layout.offset)
      return 0;
    return base + layout.offset;
  }
  DataArray(const DataArray &source) { *this = source; }
};
struct MappedTome {
  struct IndexPair {
    int index, slot;
    IndexPair() : index(-1) {}
  } location;
  const TomeContext *context;
  const ImpTome *tome;
  const char *externalBase;
  struct StartIndices {
    int cluster, portal;
  } start;
  struct Counts {
    int portal, tile;
  } count;
  DataArray portals() const {
    int count = tome->portalCount();
    DataArray array;
    array.base = reinterpret_cast<const char *>(tome);
    array.layout.offset = tome->portalOffset;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count;
    return array;
  }
  DataArray external() const {
    if (!context)
      return DataArray();
    DataArray array;
    array.base = externalBase;
    array.layout.offset = context->externalPortals;
    array.layout.stride = sizeof(Portal);
    array.layout.count = count.portal - tome->portalCount();
    return array;
  }
  unsigned localPortal(unsigned id) const {
    if (context)
      id -= start.portal;
    return id;
  }
};
class QueryState {
public:
  char resources[32];
  float *gateCosts;
  bool useGateCosts;
  char runtime[0xb0 - 0x29];
  MappedTome defaultTome;
  int findTomeByClusterPortal(int);
};
struct QueryContext {
  QueryState *state;
};
struct PortalReader {
  const char *data;
  char cache[24];
  int stride;
  int cacheRange[2];
  int count;
  char mapping[8];
  void setArray(const DataArray &array) {
    const char *p = array.pointer();
    count = array.layout.count;
    data = p;
  }
  const Portal &get(ptrdiff_t index) const {
    return *reinterpret_cast<const Portal *>(data + index * stride);
  }
};
struct PathSearch {
  QueryContext *context;
  QueryState &queryState() const { return *context->state; }
  char state[0x78];
  PortalReader portals, external;
  char searchNodes[0x5ec8 - 0xf0];
  unsigned short *previous;
  unsigned short endNode, startNode;
};
struct PathNode {
  Vector3 pos;
  int portal;
  float distance;
  unsigned reserved[3];
};
struct Path {
  PathNode *nodes;
  int capacity, size;
  __forceinline void append(const Vector3 &p, int portal, float distance) {
    union AlignedRecord {
      PathNode node;
      __m128 lanes[2];
    };
    AlignedRecord temp = {{p, portal, distance, {0, 0, 0}}};
    if (size < capacity) {
      PathNode &dst = nodes[size];
      dst = temp.node;
    }
    ++size;
  }
};
extern void FUN_142905060(QueryState *, MappedTome &, int);
extern float FUN_142904770(QueryContext *, const Portal &);
}
using namespace Umbra;

void FUN_14290ec20(PathSearch *search, Path &path, float scale, const Vector3 &start,
                   const Vector3 &end) {
  float distance = 0;
  Vector3 position = start;
  int node = search->endNode;
  path.append(start, -1, 0);
  MappedTome mapped = search->queryState().defaultTome;
  for (node = search->previous[node]; node != search->startNode; node = search->previous[node]) {
    int tome = search->queryState().findTomeByClusterPortal(node);
    if (tome != mapped.location.index) {
      FUN_142905060(&search->queryState(), mapped, tome);
      search->portals.setArray(mapped.portals());
      search->external.setArray(mapped.external());
    }
    int local = mapped.localPortal(node);
    int internalCount = mapped.tome->portalCount();
    Portal portal;
    if (local >= internalCount)
      portal = search->external.get(ptrdiff_t(local) - mapped.tome->portalCount());
    else
      portal = search->portals.get(local);
    unsigned gateFlags = portal.flags;
    Vector3 center = mapped.tome->FUN_14290dc50(portal);
    distance += center.distance(position) * scale;
    if (Portal::gateBit(gateFlags) && search->queryState().gateCosts &&
        search->queryState().useGateCosts)
      distance += FUN_142904770(search->context, portal);
    const Vector3 pathPosition = center;
    path.append(pathPosition, node, distance);
    position = pathPosition;
  }
  path.append(end, -1, distance + end.distance(position) * scale);
}
}   // namespace f4m_14290ec20
