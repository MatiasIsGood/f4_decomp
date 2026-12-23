// src/f4staging/f4blk_141ba0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141bad300
namespace f4m_141bad300 {
struct CameraPoint {
    float x, y, z;

    CameraPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    CameraPoint() {}
    CameraPoint operator+(const CameraPoint& p) const {
        return CameraPoint(x + p.x, y + p.y, z + p.z);
    }
    CameraPoint operator-(const CameraPoint& p) const {
        return CameraPoint(x - p.x, y - p.y, z - p.z);
    }
    CameraPoint& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    float dot(const CameraPoint& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct CameraRow {
    float value[4];

    void direction(CameraPoint& p) const {
        p.x = value[0];
        p.y = value[1];
        p.z = value[2];
    }

    float evaluate(const CameraPoint& point) const {
        return value[0] * point.x + value[1] * point.y +
               value[2] * point.z + value[3];
    }
};

struct CameraSphere {
    CameraPoint center;
    float radius;
};

struct CameraProjection {
    unsigned char sceneObject[0x70];
    CameraRow forward, up, right;
    CameraPoint translation;
    unsigned char sceneState[0x120 - 0xac];
    CameraRow matrix[4];
    float left, rightEdge, top, bottom, nearDepth, farDepth;
    bool orthographic;
};

void FUN_141bad300(const CameraProjection& camera, const CameraSphere& bound,
                   CameraPoint& lower, CameraPoint& upper, float tolerance)
{
    const float radius = bound.radius;
    const CameraPoint center(bound.center.x, bound.center.y, bound.center.z);
    const CameraPoint delta = center - camera.translation;
    const float nearDepth = camera.nearDepth;
    const float reciprocal = 1.0f / (camera.farDepth - nearDepth);
    CameraPoint forward;
    camera.forward.direction(forward);
    const float depth = delta.dot(forward) - nearDepth;
    if (camera.orthographic) {
        lower.z = 0.0f;
        upper.z = 0.0f;
    } else {
        lower.z = (depth - radius) * reciprocal;
        upper.z = (depth + radius) * reciprocal;
    }

    auto project = [&](const CameraPoint& point, unsigned row, float& screen) {
        float w = camera.matrix[3].evaluate(point);
        if (w > tolerance) {
            screen = camera.matrix[row].evaluate(point) / w;
            return true;
        }
        return false;
    };
    CameraPoint horizontal;
    camera.right.direction(horizontal);
    horizontal *= radius;
    if (project(center - horizontal, 0, lower.x) &&
        project(center + horizontal, 0, upper.x)) {
        CameraPoint vertical;
        camera.up.direction(vertical);
        vertical *= radius;
        if (project(center - vertical, 1, lower.y) &&
            project(center + vertical, 1, upper.y)) {
            return;
        }
    }
    lower.x = lower.y = -1.0f;
    upper.y = upper.x = 1.0f;
}
}   // namespace f4m_141bad300

// @f4 0x141bad780
namespace f4m_141bad780 {
class NiCamera;
class NiPoint3;
class NiCamera {
public:
    bool WorldPtToScreenPt(NiPoint3 const & kPt, float & fBx, float & fBy, float fZeroTolerance) const;
};

// src: PC_PDB_2019 0x141bad780
bool NiCamera::WorldPtToScreenPt(NiPoint3 const & kPt, float & fBx, float & fBy, float fZeroTolerance) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kPt;
    float * a2 = (float *)&fBx;
    float * a3 = (float *)&fBy;
    float v1;
    float v2;

    v2 = *(float *)a1 * *(float *)(self + 0x150) + *(float *)(a1 + 4) * *(float *)(self + 0x154) + *(float *)(a1 + 8) * *(float *)(self + 0x158) + *(float *)(self + 0x15c);
    if (fZeroTolerance < v2) {
        v2 = 1.0f / v2;
        *a2 = *(float *)a1 * *(float *)(self + 0x120) + *(float *)(a1 + 4) * *(float *)(self + 0x124) + *(float *)(a1 + 8) * *(float *)(self + 0x128) + *(float *)(self + 300);
        *a3 = *(float *)(self + 0x134) * *(float *)(a1 + 4) + *(float *)(self + 0x130) * *(float *)a1 + *(float *)(self + 0x138) * *(float *)(a1 + 8) + *(float *)(self + 0x13c);
        *a2 = v2 * *a2;
        v2 = v2 * *a3;
        *a3 = v2;
        v1 = *a2;
        if (-1.0f <= v1 && !(v1 > 1.0f) && -1.0f <= v2 && !(v2 > 1.0f)) {
            *a2 = (*(float *)(self + 0x188) - *(float *)(self + 0x184)) * 0.5f * v1;
            *a3 = (*(float *)(self + 0x18c) - *(float *)(self + 400)) * 0.5f * *a3;
            *a2 = (*(float *)(self + 0x184) + *(float *)(self + 0x188)) * 0.5f + *a2;
            *a3 = (*(float *)(self + 400) + *(float *)(self + 0x18c)) * 0.5f + *a3;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141bad780

// @f4 0x141bad940
namespace f4m_141bad940 {
void FUN_141bad940(uint8_t *self,uint8_t *a1,float *a2,float *a3,float a4)
{
    float v1;

    v1 = *(float *)a1 * *(float *)(self + 0x150) + *(float *)(a1 + 4) * *(float *)(self + 0x154) + *(float *)(a1 + 8) * *(float *)(self + 0x158) + *(float *)(self + 0x15c);
    if (a4 < v1) {
        v1 = 1.0f / v1;
        *a2 = *(float *)a1 * *(float *)(self + 0x120) + *(float *)(a1 + 4) * *(float *)(self + 0x124) + *(float *)(a1 + 8) * *(float *)(self + 0x128) + *(float *)(self + 300);
        *a3 = *(float *)(self + 0x134) * *(float *)(a1 + 4) + *(float *)(self + 0x130) * *(float *)a1 + *(float *)(self + 0x138) * *(float *)(a1 + 8) + *(float *)(self + 0x13c);
        *a2 = v1 * *a2;
        *a3 = v1 * *a3;
        *a2 = (*(float *)(self + 0x188) - *(float *)(self + 0x184)) * 0.5f * *a2;
        *a3 = (*(float *)(self + 0x18c) - *(float *)(self + 400)) * 0.5f * *a3;
        *a2 = (*(float *)(self + 0x184) + *(float *)(self + 0x188)) * 0.5f + *a2;
        *a3 = (*(float *)(self + 400) + *(float *)(self + 0x18c)) * 0.5f + *a3;
    }
    return;
}
}   // namespace f4m_141bad940

// @f4 0x141badab0
namespace f4m_141badab0 {
extern "C" void FUN_141badb00(void* a, void* b, void* c, void* d, void* e, void* f, float g);

extern "C" void FUN_141badab0(void* self, void* a2, void* a3, void* a4, void* a5, float a6)
{
    FUN_141badb00(reinterpret_cast<uint8_t*>(self) + 0x120,
                  reinterpret_cast<uint8_t*>(self) + 0x184,
                  a2, a3, a4, a5, a6);
}
}   // namespace f4m_141badab0

// @f4 0x141badb00
namespace f4m_141badb00 {
// src: PDB 1.10.155
template <class T>
class NiRect
{
public:
	T m_left;
	T m_right;
	T m_top;
	T m_bottom;
};

// src: PDB 1.10.155
class NiCamera
{
public:
	static bool WorldPtToScreenPt3(const float (*const afWorldToCam)[4], const NiRect<float>& arPort,
		const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance);
};

// src: PC_PDB_2019 0x141badb00
bool NiCamera::WorldPtToScreenPt3(const float (*const afWorldToCam)[4], const NiRect<float>& arPort,
	const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance)
{
	float fW = afWorldToCam[3][0] * kPt.x + afWorldToCam[3][1] * kPt.y + afWorldToCam[3][2] * kPt.z
		+ afWorldToCam[3][3];
	fW = fW < 0.0f ? -fW : fW;

	if (fW > fZeroTolerance)
	{
		float fInvW = 1.0f / fW;

		fBx = afWorldToCam[0][1] * kPt.y + afWorldToCam[0][0] * kPt.x + afWorldToCam[0][2] * kPt.z
			+ afWorldToCam[0][3];
		fBy = afWorldToCam[1][1] * kPt.y + afWorldToCam[1][0] * kPt.x + afWorldToCam[1][2] * kPt.z
			+ afWorldToCam[1][3];

		fBx = fInvW * fBx;
		fBy = fInvW * fBy;

		// Map the normalised coordinates onto the port rectangle.
		fBx = (arPort.m_right - arPort.m_left) * 0.5f * fBx;
		fBy = (arPort.m_top - arPort.m_bottom) * 0.5f * fBy;
		fBx = (_mm_cvtss_f32(_mm_load_ss(&arPort.m_right)) + arPort.m_left) * 0.5f + fBx;
		fBy = (_mm_cvtss_f32(_mm_load_ss(&arPort.m_bottom)) + arPort.m_top) * 0.5f + fBy;

		fBz = (afWorldToCam[2][1] * kPt.y + afWorldToCam[2][0] * kPt.x + afWorldToCam[2][2] * kPt.z
			+ afWorldToCam[2][3]) * fInvW;

		return true;
	}

	return false;
}
}   // namespace f4m_141badb00

// @f4 0x141badc90
namespace f4m_141badc90 {
// src: PC_PDB_2019 0x141badc90 (function name)
// src: PDB 1.10.155 (class, member and method names, layouts)

// src: PDB 1.10.155 (members, constructors, Dot)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float Dot(const NiPoint3& point) const { return x * point.x + y * point.y + z * point.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PDB 1.10.155 (member, GetCol): three entries of four floats; column i is entry i (as the game's kept copy
// of GetCol reads it)
class NiMatrix3
{
public:
    void GetCol(unsigned int column, NiPoint3& result) const
    {
        result.x = m_pEntry[column].m_pt[0];
        result.y = m_pEntry[column].m_pt[1];
        result.z = m_pEntry[column].m_pt[2];
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (member)
class NiAVObject
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
    uint8_t unknown0b0[0x70];
};

// src: PDB 1.10.155 (members)
class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PDB 1.10.155 (base, members, methods)
class NiCamera : public NiAVObject
{
public:
    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }

    NiPoint3 GetWorldDirection() const
    {
        NiPoint3 direction;
        m_kWorld.m_Rotate.GetCol(0, direction);
        return direction;
    }

    NiPoint3 GetWorldUpVector() const
    {
        NiPoint3 up;
        m_kWorld.m_Rotate.GetCol(1, up);
        return up;
    }

    NiPoint3 GetWorldRightVector() const
    {
        NiPoint3 right;
        m_kWorld.m_Rotate.GetCol(2, right);
        return right;
    }

    void WorldToCameraMatrix();

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
};

// Builds the world-to-screen matrix: the view transform (rows: the right, up and direction axes, each with minus its
// projection of the camera's location) multiplied by the frustum's projection, parallel or perspective.
void NiCamera::WorldToCameraMatrix()
{
    NiPoint3 location = GetWorldLocation();
    NiPoint3 direction = GetWorldDirection();
    NiPoint3 up = GetWorldUpVector();
    NiPoint3 right = GetWorldRightVector();

    float rightOffset = -(right.Dot(location));
    float upOffset = -(up.Dot(location));
    float directionOffset = -(direction.Dot(location));

    float widthSum = m_kViewFrustum.m_fRight + m_kViewFrustum.m_fLeft;
    float heightSum = m_kViewFrustum.m_fTop + m_kViewFrustum.m_fBottom;
    float inverseWidth = 1.0f / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    float inverseHeight = 1.0f / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
    float inverseDepth = 1.0f / (m_kViewFrustum.m_fFar - m_kViewFrustum.m_fNear);

    if (m_kViewFrustum.m_bOrtho)
    {
        // parallel projection
        float scaleX = 2.0f * inverseWidth;
        float shiftX = widthSum * inverseWidth;
        float scaleY = 2.0f * inverseHeight;
        float shiftY = heightSum * inverseHeight;
        float scaleZ = inverseDepth;
        float shiftZ = -m_kViewFrustum.m_fNear * scaleZ;

        m_aafWorldToCam[0][0] = scaleX * right.x;
        m_aafWorldToCam[0][1] = scaleX * right.y;
        m_aafWorldToCam[0][2] = scaleX * right.z;
        m_aafWorldToCam[0][3] = scaleX * rightOffset + shiftX;
        m_aafWorldToCam[1][0] = scaleY * up.x;
        m_aafWorldToCam[1][1] = scaleY * up.y;
        m_aafWorldToCam[1][2] = scaleY * up.z;
        m_aafWorldToCam[1][3] = scaleY * upOffset + shiftY;
        m_aafWorldToCam[2][0] = scaleZ * direction.x;
        m_aafWorldToCam[2][1] = scaleZ * direction.y;
        m_aafWorldToCam[2][2] = scaleZ * direction.z;
        m_aafWorldToCam[2][3] = scaleZ * directionOffset + shiftZ;
        m_aafWorldToCam[3][0] = 0.0f;
        m_aafWorldToCam[3][1] = 0.0f;
        m_aafWorldToCam[3][2] = 0.0f;
        m_aafWorldToCam[3][3] = 1.0f;
    }
    else
    {
        // perspective projection: the depth row's w is the distance along the view direction
        float scaleX = 2.0f * inverseWidth;
        float skewX = -widthSum * inverseWidth;
        float scaleY = 2.0f * inverseHeight;
        float skewY = -heightSum * inverseHeight;
        float scaleZ = m_kViewFrustum.m_fFar * inverseDepth;
        float shiftZ = -m_kViewFrustum.m_fNear * scaleZ;

        m_aafWorldToCam[0][0] = scaleX * right.x + skewX * direction.x;
        m_aafWorldToCam[0][1] = scaleX * right.y + skewX * direction.y;
        m_aafWorldToCam[0][2] = scaleX * right.z + skewX * direction.z;
        m_aafWorldToCam[0][3] = scaleX * rightOffset + skewX * directionOffset;

        m_aafWorldToCam[1][0] = scaleY * up.x + skewY * direction.x;
        m_aafWorldToCam[1][1] = scaleY * up.y + skewY * direction.y;
        m_aafWorldToCam[1][2] = scaleY * up.z + skewY * direction.z;
        m_aafWorldToCam[1][3] = scaleY * upOffset + skewY * directionOffset;

        m_aafWorldToCam[2][0] = scaleZ * direction.x;
        m_aafWorldToCam[2][1] = scaleZ * direction.y;
        m_aafWorldToCam[2][2] = scaleZ * direction.z;
        m_aafWorldToCam[2][3] = scaleZ * directionOffset + shiftZ;

        m_aafWorldToCam[3][0] = direction.x;
        m_aafWorldToCam[3][1] = direction.y;
        m_aafWorldToCam[3][2] = direction.z;
        m_aafWorldToCam[3][3] = directionOffset;
    }
}
}   // namespace f4m_141badc90
