// src/f4staging/f4blk_142810000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142819560
namespace f4m_142819560 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColor {
    float r, g, b;
    NiColor() {}
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    NiColor& operator+=(const NiColor& c) { r += c.r; g += c.g; b += c.b; return *this; }
    NiColor& operator-=(const NiColor& c) { r -= c.r; g -= c.g; b -= c.b; return *this; }
    NiColor& operator*=(float f) { r *= f; g *= f; b *= f; return *this; }
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x12c - 0xb0];
    NiColor diffuse;
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
    float colorLerp;
};

class BSLight {
public:
    char pad[0xa4];
    float spotFalloff;
    char pad1[0xb8 - 0xa8];
    NiLight* spLight;
    char pad2[0x180 - 0xc0];
    unsigned lightType;
    char pad3[0x188 - 0x184];
    BSLensFlareRenderData* pLensFlare;
};

struct SkyLike {
    char pad[0x1f8];
    BSLight* sunLight;
};

class ImageSpaceShaderParam {
public:
    char data[144];
    void SetVertexConstant(int aiIndex, float afVal0, float afVal1, float afVal2, float afVal3);
};

extern BSLensFlareRenderData* DAT_146722bd0;
extern SkyLike* DAT_146721b70;
extern NiPoint3 DAT_146722c08;
extern float DAT_146722d2c;
extern float DAT_1438c7a14;
extern float DAT_1438c7b40;
extern NiColor DAT_143848c20;
extern NiColor DAT_146722d40;
extern unsigned DAT_146541f68;
extern unsigned DAT_146541f6c;

class BSImagespaceShaderLensFlare {
public:
    char pad[0x240];
    ImageSpaceShaderParam Param;
    char pad2[0x348 - 0x240 - 144];
    float fAngle;
    float fLensFlareAlignment;

    bool SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight);
};

static inline NiColor Sub(const NiColor& a, const NiColor& b) {
    NiColor c = a;
    c -= b;
    return c;
}

static inline float Clamp01(float v) {
    if (v > 1.0f)
        v = 1.0f;
    else if (v < 0.0f)
        v = 0.0f;
    return v;
}

// src: PC_PDB_2019 0x142819560
bool BSImagespaceShaderLensFlare::SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight) {
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : DAT_146722bd0;
    if (!lensFlare)
        return false;

    bool bSun = !apLight;
    if (!apLight)
        apLight = DAT_146721b70->sunLight;
    NiLight* nl = apLight->spLight;

    NiPoint3 lensFlareOrigin;
    if (bSun) {
        lensFlareOrigin = DAT_146722c08 + arCamera.world.translate;
        DAT_1438c7a14 = DAT_146722d2c;
    } else {
        lensFlareOrigin = nl->world.translate;
        DAT_1438c7a14 = 1.0f;
    }

    NiColor kColor = apLight->spLight->diffuse;
    NiColor kDiff;
    kDiff = Sub(kColor, DAT_143848c20);
    NiColor kRes;
    kRes = NiColor(DAT_143848c20.r, DAT_143848c20.g, DAT_143848c20.b);
    kDiff *= lensFlare->colorLerp;
    kRes += kDiff;
    DAT_146722d40 = kRes;

    float fx, fy, fz;
    if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, fx, fy, fz, 1.0e-5f)) {
        if (bSun)
            fz = 1.0f;

        NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
        camDir.Unitize();

        NiPoint3 dir = bSun ? DAT_146722c08 : lensFlareOrigin - arCamera.world.translate;
        if (!bSun) {
            float distance = dir.Length();
            float t = distance - nl->radius * lensFlare->radius;
            if (!(t > 0.0f))
                t = 0.0f;
            t = t / DAT_1438c7b40;
            if (!(t < 1.0f))
                t = 1.0f;
            float fade = 1.0f - t;
            DAT_1438c7a14 = fade;
            if (apLight->lightType == 6) {
                NiPoint3 lightDir(-nl->world.rotate[0].x, -nl->world.rotate[0].y, -nl->world.rotate[0].z);
                dir.Unitize();
                float d = Clamp01(dir.Dot(lightDir));
                float a = Clamp01(apLight->spotFalloff);
                float f = 0.0f;
                if (a < 1.0f)
                    f = Clamp01((1.0f - d) / (1.0f - a));
                DAT_1438c7a14 *= 1.0f - f;
            }
        }

        dir.Unitize();
        float alignment = dir.Dot(camDir);
        fLensFlareAlignment = alignment;
        if (alignment > 0.0f && DAT_1438c7a14 > 0.0f) {
            Param.SetVertexConstant(1, fx, fy, fz, 0.0f);
            float aspect = (float)DAT_146541f68 / (float)DAT_146541f6c;
            fAngle = atan2f((fy - 0.5f) / aspect, fx - 0.5f);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_142819560
