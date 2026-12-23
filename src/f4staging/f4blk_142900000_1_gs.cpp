// src/f4staging/f4blk_142900000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>

// @f4 0x1429017a0
namespace f4m_1429017a0 {
namespace Umbra
{
    // src: modding community, Umbra matrix and camera transform types.
    struct Matrix4x4
    {
        float elements[16];

        Matrix4x4& operator=(const Matrix4x4& source)
        {
            for (unsigned int element = 0; element < 16; ++element)
                elements[element] = source.elements[element];
            return *this;
        }
    };

    struct Vector4
    {
        float x, y, z, w;
    };

    struct Vector3
    {
        float x, y, z;
    };

    // src: reasoned names from the perspective matrix and camera state.
    struct Frustum
    {
        float left, right, top, bottom, nearPlane, farPlane;
        float aspectRatio;
    };

    class ImpCameraTransform
    {
    public:
        void update();

    private:
        Matrix4x4 worldToClip;
        Vector4 userClipPlanes[16];
        Vector3 cameraPosition;
        int userClipPlaneCount;
        int depthRange;
        Matrix4x4 worldToCamera;
        Frustum frustum;
        int matrixFormat;
        bool hasFrustum;
    };
}

void UmbraMatrix4x4Transpose(float (*matrix)[4]);
Umbra::Matrix4x4 FUN_1428f77a0(const Umbra::Matrix4x4& view, const Umbra::Matrix4x4& projection);
void FUN_1428f9e20(Umbra::Matrix4x4* result, const Umbra::Matrix4x4* matrix);

// src: reasoned name, rebuilds the combined camera projection and position.
void Umbra::ImpCameraTransform::update()
{
    if (hasFrustum)
    {
        // Q14: Declare the projection before copying the view in adjacent pairs.
        Matrix4x4 projection;
        Matrix4x4 view;
        for (int element = 0; element < 16; element += 2)
            memcpy(&view.elements[element], &worldToCamera.elements[element], 2 * sizeof(float));
        if (matrixFormat == 0)
            UmbraMatrix4x4Transpose(reinterpret_cast<float (*)[4]>(view.elements));

        // Q14: Fill each projection row before calculating the next.
        const float twiceNear = frustum.nearPlane * 2.0f;
        const float width = frustum.right - frustum.left;
        projection.elements[0] = twiceNear / width;
        projection.elements[1] = 0.0f;
        projection.elements[2] = (frustum.left + frustum.right) / width;
        projection.elements[3] = 0.0f;
        projection.elements[4] = 0.0f;

        const float height = frustum.top - frustum.bottom;
        projection.elements[5] = twiceNear / height;
        projection.elements[6] = (frustum.bottom + frustum.top) / height;
        projection.elements[7] = 0.0f;
        projection.elements[8] = 0.0f;
        projection.elements[9] = 0.0f;

        const float depth = frustum.farPlane - frustum.nearPlane;
        projection.elements[10] = frustum.farPlane / depth;
        projection.elements[11] = (frustum.nearPlane * -1.0f) * frustum.farPlane / depth;
        projection.elements[12] = 0.0f;
        projection.elements[13] = 0.0f;
        projection.elements[14] = 1.0f;
        projection.elements[15] = 0.0f;

        worldToClip = FUN_1428f77a0(view, projection);

        FUN_1428f9e20(&view, &view);
        const Vector3 position = {view.elements[3], view.elements[7], view.elements[11]};
        cameraPosition = position;
    }
}
}   // namespace f4m_1429017a0

// @f4 0x1429019d0
namespace f4m_1429019d0 {
namespace Umbra
{
struct Vector3
{
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3 operator-(const Vector3& b) const { return Vector3(x - b.x, y - b.y, z - b.z); }
    float dot(const Vector3& b) const { return x * b.x + y * b.y + z * b.z; }
    Vector3 normalized() const
    {
        double squared = dot(*this);
        if (squared == 0)
            return *this;
        double scale = 1.0 / sqrt(squared);
        return Vector3(float(x * scale), float(y * scale), float(z * scale));
    }
    void normalize()
    {
        double squared = dot(*this);
        if (squared != 0)
        {
            double scale = 1.0 / sqrt(squared);
            x = float(x * scale);
            y = float(y * scale);
            z = float(z * scale);
        }
    }
};
struct Vector4
{
    float x, y, z, w;
    Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};
struct Matrix4x4
{
    float m[4][4];
    Matrix4x4(const Matrix4x4& other)
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i][j] = other.m[i][j];
    }
    Vector3 project(const Vector3& p) const
    {
        double iw = 1.0 / (m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3]);
        return Vector3(float((m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3]) * iw),
                       float((m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3]) * iw),
                       float((m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3]) * iw));
    }
};
struct DebugRenderer;
extern void FUN_1428f9e20(Matrix4x4*, const Matrix4x4*);
extern void FUN_142903140(DebugRenderer*, const Vector3&, const Vector3&, const Vector3&, const Vector3&,
                          const Vector4&);
static inline const int& minimum(const int& a, const int& b)
{
    return a <= b ? a : b;
}
struct Vector2i
{
    int x, y;
    Vector2i(int x, int y) : x(x), y(y) {}
};
struct DepthBlock
{
    float values[4][4];
};
struct OcclusionBuffer
{
    Matrix4x4 worldToClip;
    char cameraState[0x550];
    const DepthBlock* depth;
    float sample(int x, int y) const
    {
        return depth[(ptrdiff_t(y) >> 2) * 16 + (ptrdiff_t(x) >> 2)].values[y & 3][x & 3];
    }
    void FUN_1429019d0(DebugRenderer* renderer) const;
};

// Draw adjacent equal-depth cells as one quad with side walls along the outer edges.
void OcclusionBuffer::FUN_1429019d0(DebugRenderer* renderer) const
{
    if (!depth)
        return;
    Matrix4x4 inverse(worldToClip);
    FUN_1428f9e20(&inverse, &inverse);
    int y = 0;
    Vector3 diagonal;
    const Vector3 light = Vector3(1, 1, 1).normalized();
    for (; y < 63; ++y)
    {
        const int nextY = y + 1;
        int x = 0;
        while (x < 63)
        {
            int end = x;
            int run = 0;
            Vector2i start(x, y);
            float d = sample(start.x, start.y);
            if (sample(start.x, start.y + 1) == d)
            {
                int limit = minimum(x + 16, 63);
                for (Vector2i cursor(start.x + 1, start.y); cursor.x < limit; ++cursor.x)
                {
                    if (sample(cursor.x, cursor.y) != d || sample(cursor.x, cursor.y + 1) != d)
                        break;
                    ++end;
                    ++run;
                }
            }
            if (!run)
                end = x + 1;
            Vector3 nearPlane[4], surface[4];
            for (int i = 0; i < 4; ++i)
            {
                int u = (i >> 1) == (i & 1) ? x : end;
                int v = (i & 2) ? nextY : y;
                float depthValue = sample(u, v);
                float sx = float(u) * (2.0f / 64) - 1.0f;
                float sy = float(v) * (2.0f / 64) - 1.0f;
                nearPlane[i] = inverse.project(Vector3(sx, sy, 0));
                surface[i] = inverse.project(Vector3(sx, sy, depthValue));
            }
            diagonal = surface[2] - surface[0];
            diagonal.normalize();
            float diffuse = light.dot(diagonal);
            float intensity = 0.5f * diffuse + 0.5f;
            FUN_142903140(renderer, surface[0], surface[1], surface[2], surface[3],
                          Vector4(0, intensity, 0, 0.5f));
            if (x == 0)
                FUN_142903140(renderer, nearPlane[0], nearPlane[3], surface[3], surface[0],
                              Vector4(0, 0.5f, 0, 0.5f));
            if (end == 63)
                FUN_142903140(renderer, nearPlane[1], nearPlane[2], surface[2], surface[1],
                              Vector4(0, 0.5f, 0, 0.5f));
            if (y == 0)
                FUN_142903140(renderer, nearPlane[0], nearPlane[1], surface[1], surface[0],
                              Vector4(0, 1, 0, 0.5f));
            if (nextY == 63)
                FUN_142903140(renderer, nearPlane[3], nearPlane[2], surface[2], surface[3],
                              Vector4(0, 1, 0, 0.5f));
            x = end;
        }
    }
}
}
}   // namespace f4m_1429019d0
