// src/f4staging/f4blk_141650000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416511d0
namespace f4m_1416511d0 {
struct hkResult { hkResult() {} int m_enum; };
class hkVector4f { public: float v[4]; };
struct hkDiagonalizedMassProperties;

template <class T>
struct hkRelArray
{
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	uint16_t m_size;    // 00
	uint16_t m_offset;  // 02
};

class hknpShape
{
public:
	struct MassConfig;
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

	uint8_t unk08[0xC];
	float m_convexRadius;  // 14
	uint8_t unk18[0x18];
};

class hknpConvexShape;

struct hknpConvexShapeUtil { static int getNumberOfUniqueVertices(const hknpConvexShape* shape); };
struct hknpShapeUtil
{
	static hkResult buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices, int numVertices, float radius, hkDiagonalizedMassProperties& out);
};

class hknpConvexShape : public hknpShape
{
public:
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	hkRelArray<hkVector4f> m_vertices;  // 30
};

// src: PC_PDB_2019 0x1416511d0
void hknpConvexShape::buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const
{
	const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(this);
	const hkResult result = hknpShapeUtil::buildHullMassProperties(massConfig, m_vertices.begin(), numVertices, m_convexRadius, massPropertiesOut);
	if (result.m_enum == 1)
		hknpShape::buildMassProperties(massConfig, massPropertiesOut);
}
}   // namespace f4m_1416511d0

// @f4 0x141651250
namespace f4m_141651250 {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int FUN_1417bae20(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x141651250
BuildConfig* FUN_141651250(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    FUN_1417bae20(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace f4m_141651250

// @f4 0x141651280
namespace f4m_141651280 {
// src: PC_PDB_2019 0x141651280
hkSimdFloat32 FUN_141651280(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_141651280

// @f4 0x141651370
namespace f4m_141651370 {
// Only the two virtual entries this function calls are named.
// src: reasoned (Havok hknpShape face queries; slots 0x68 and 0x70)
class hknpConvexShape
{
public:
	virtual void unknown00();
	virtual void unknown08();
	virtual void unknown10();
	virtual void unknown18();
	virtual void unknown20();
	virtual void unknown28();
	virtual void unknown30();
	virtual void unknown38();
	virtual void unknown40();
	virtual void unknown48();
	virtual void unknown50();
	virtual void unknown58();
	virtual void unknown60();
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual void getFaceVertices(int faceId, hkVector4f& planeOut, hkVector4f* vertexBuffer) const;
};

namespace
{
	// True when the stored face id still describes the face the direction and the
	// support point were found for. The point is projected into the plane basis of
	// the face and has to land inside one of its two triangles.
	// src: PC_PDB_2019 0x141651370
	bool prevFaceIdStillGood(const hknpConvexShape* shape, const hkVector4f& direction, const hkVector4f& gskPoint_local, int origFaceIdB)
	{
		if (origFaceIdB == -1)
			return false;

		hkVector4f negDirection;
		negDirection.setNeg4(direction);

		int dummy;
		hkVector4f prevPlane;
		hkVector4f plane2;
		hkVector4f verticesB_inB[4];
		hkVector4f verticesB_inA_0[4];
		// The basis is built in place over the face-relative vertices.
		hkMatrix3f& M = reinterpret_cast<hkMatrix3f&>(verticesB_inA_0);

		shape->getFaceInfo(origFaceIdB, prevPlane, dummy);

		if (prevPlane.dot3(negDirection) > 0.99f)
		{
			shape->getFaceVertices(origFaceIdB, plane2, verticesB_inB);

			hkVector4f point = gskPoint_local;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[0]);

			hkVector4f pointOffset;
			pointOffset.setSub(point, verticesB_inB[0]);

			hkVector4f normal;
			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			hkVector4f bary;
			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[2]);

			pointOffset.setSub(point, verticesB_inB[2]);

			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;
		}
		return false;
	}
}
}   // namespace f4m_141651370
