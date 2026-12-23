// src/f4staging/f4blk_142810000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142812cc0
namespace f4m_142812cc0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& other) const
    {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float Unitize()
    {
        const float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            const float recip = 1.0f / length;
            x *= recip;
            y *= recip;
            z *= recip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColor
{
    float r;
    float g;
    float b;

    NiColor(float red = 0.0f, float green = 0.0f, float blue = 0.0f)
        : r(red), g(green), b(blue) {}

    NiColor operator*(float scale) const
    {
        NiColor scaled(*this);
        scaled.r *= scale;
        scaled.g *= scale;
        scaled.b *= scale;
        return scaled;
    }
};

struct NiLight
{
    char objectHeader[0xa0];
    NiPoint3 position;
    char transformData[0x5c];
    uint8_t flags;
    char dynamicEffectData[0x23];
    NiColor diffuse;
    float radius;
    char specularData[0x8];
    float dimmer;
    char lightData[0x28];
    NiPoint3 direction;

    float AverageBrightness() const
    {
        NiColor scaled = diffuse * dimmer;
        return (scaled.r + scaled.g + scaled.b) / 3.0f;
    }

    NiPoint3 ReverseDirection() const
    {
        NiPoint3 reverse = -direction;
        reverse.Unitize();
        return reverse;
    }
};

struct BSLight
{
    char header[0xb8];
    NiLight* light;
};

// Scratch tables for light weights, normalized weights, and offsets.
extern float DAT_1467223f0[100];
extern float DAT_146722580[100];
extern NiPoint3 DAT_146722710[100];
extern uint32_t DAT_146722bc0;
extern NiPoint3 DAT_145c08da0;

struct ShadowSceneNode
{
    char header[0x158];
    BSLight** lights;
    char lightListData[0x8];
    uint16_t lightCount;
    char sceneData[0x8e];
    BSLight* sunLight;
    char shadowData[0x18];
    NiPoint3 shadowTarget;

    void FUN_142812cc0(const NiPoint3& origin, const NiPoint3& facing);
};

void ShadowSceneNode::FUN_142812cc0(const NiPoint3& origin, const NiPoint3& facing)
{
    NiPoint3 offset = DAT_145c08da0;
    uint32_t count = 0;
    const NiLight* sun = sunLight->light;
    if (sun->AverageBrightness() > 0.4) {
        offset = sun->ReverseDirection();
        offset *= 1000.0f;
    } else {
        if ((DAT_146722bc0 & 1) == 0)
            DAT_146722bc0 |= 1;
        float baseExtent = DAT_145c08da0.x > DAT_145c08da0.y ? DAT_145c08da0.x : DAT_145c08da0.y;
        if (!(baseExtent > DAT_145c08da0.z))
            baseExtent = DAT_145c08da0.z;

        int32_t significant = 0;
        float totalWeight = 0.0f;
        const uint16_t maxLights = lightCount;
        uint16_t index = 0;
        for (BSLight* entry = maxLights != 0 ? lights[0] : 0;
             entry != 0;
             entry = (++index < maxLights) ? lights[index] : 0) {
            if (count >= 100)
                break;
            const NiLight* light = entry->light;
            if (light->flags & 1)
                continue;
            NiPoint3 delta = light->position - origin;
            NiPoint3 direction = delta;
            const float distance = direction.Unitize();
            float alignment = direction.Dot(facing);
            if (!(alignment >= 0.0f))
                alignment = 0.0f;
            const float brightness = light->AverageBrightness();
            float falloff = 1.0f - (distance - baseExtent) / light->radius;
            if (!(falloff >= 0.0f))
                falloff = 0.0f;
            else if (falloff > 1.0f)
                falloff = 1.0f;
            const float weight = falloff * alignment * brightness;
            DAT_1467223f0[count] = weight;
            DAT_146722580[count] = weight;
            if (weight > 0.01f)
                ++significant;
            totalWeight += weight;
            DAT_146722710[count] = delta;
            ++count;
        }

        if (significant > 0) {
            for (uint32_t i = 0; i < count; ++i) {
                const float share = DAT_146722580[i] / totalWeight;
                if (share > 0.0f) {
                    offset += DAT_146722710[i] * share;
                }
            }
            if (count == 0) {
                shadowTarget = DAT_145c08da0;
                return;
            }
        } else {
            offset = sunLight->light->ReverseDirection();
            offset *= 1000.0f;
        }
    }
    shadowTarget = origin + offset;
}
}   // namespace f4m_142812cc0
