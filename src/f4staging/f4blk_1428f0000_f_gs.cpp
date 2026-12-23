// src/f4staging/f4blk_1428f0000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1428ff2c0
namespace f4m_1428ff2c0 {
// src: PDB 1.10.155 ?dump8bpp@ImpOcclusionBuffer@Umbra@@AEBA?AW4ErrorCode@OcclusionBuffer@2@PEAEAEBUBufferDesc@42@@Z
// Umbra occlusion buffer: writes the 64x64 depth buffer as an 8-bit histogram-equalised image.
// Member layouts are stand-ins built from the uses here.

namespace Umbra
{
    typedef __m128 SIMDRegister;

    // Four-float vector overlaid on a SIMD register.
    struct Vector4
    {
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

        float& operator[](int i) { return lane[i]; }

        union
        {
            struct
            {
                float x;
                float y;
                float z;
                float w;
            };
            float lane[4];
            SIMDRegister simd;
        };
    };

    // Aligned store of a SIMD register into a vector.
    inline void SIMDStore(const SIMDRegister& r, Vector4& v)
    {
        _mm_store_ps(&v.x, r);
    }

    class Vector3
    {
    public:
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
        float length() const { return sqrtf(x * x + y * y + z * z); }
        float x, y, z;
    };

    inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

    struct Plane
    {
        Vector3 normal() const { return Vector3(x, y, z); }
        float x, y, z, w;
    };

    class OcclusionBuffer
    {
    public:
        enum ErrorCode
        {
            ERROR_OK = 0,
            ERROR_NO_DATA = 4
        };

        struct BufferDesc
        {
            int width;
            int height;
            int stride;
            int format;
        };
    };

    class ImpOcclusionBuffer
    {
    public:
        uint64_t unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038;
        uint64_t unknown040, unknown048, unknown050, unknown058, unknown060, unknown068, unknown070, unknown078;
        Plane nearPlane;
        Plane farPlane;
        SIMDRegister unknown0a0, unknown0b0, unknown0c0, unknown0d0, unknown0e0, unknown0f0;
        SIMDRegister unknown100, unknown110, unknown120, unknown130, unknown140, unknown150, unknown160, unknown170;
        SIMDRegister unknown180, unknown190, unknown1a0, unknown1b0, unknown1c0, unknown1d0, unknown1e0, unknown1f0;
        SIMDRegister unknown200, unknown210, unknown220, unknown230, unknown240, unknown250, unknown260, unknown270;
        SIMDRegister unknown280, unknown290, unknown2a0, unknown2b0, unknown2c0, unknown2d0, unknown2e0, unknown2f0;
        SIMDRegister unknown300, unknown310, unknown320, unknown330, unknown340, unknown350, unknown360, unknown370;
        SIMDRegister unknown380, unknown390, unknown3a0, unknown3b0, unknown3c0, unknown3d0, unknown3e0, unknown3f0;
        SIMDRegister unknown400, unknown410, unknown420, unknown430, unknown440, unknown450, unknown460, unknown470;
        SIMDRegister unknown480, unknown490;
        Vector3 cameraPos;
        uint32_t unknown4ac;
        SIMDRegister unknown4b0, unknown4c0, unknown4d0, unknown4e0, unknown4f0;
        SIMDRegister unknown500, unknown510, unknown520, unknown530, unknown540, unknown550;
        bool hasFarPlane;
        bool linearDepth;
        uint8_t unknown562, unknown563;
        uint32_t unknown564;
        uint64_t unknown568, unknown570, unknown578, unknown580, unknown588;
        const SIMDRegister* depth;

    private:
        OcclusionBuffer::ErrorCode dump8bpp(unsigned char* pixels, const OcclusionBuffer::BufferDesc& desc) const;
    };

    inline SIMDRegister SIMDSet1(float v) { return _mm_set1_ps(v); }

    // Lane select by mask.
    inline SIMDRegister SIMDSelect(SIMDRegister mask, SIMDRegister a, SIMDRegister b)
    {
        return _mm_or_ps(_mm_andnot_ps(mask, b), _mm_and_ps(mask, a));
    }

    // Reciprocal estimate with one refinement step, zero divisors replaced by one.
    inline SIMDRegister SIMDReciprocal(SIMDRegister d)
    {
        SIMDRegister safe = SIMDSelect(_mm_cmpeq_ps(d, _mm_setzero_ps()), SIMDSet1(1.0f), d);
        SIMDRegister r = _mm_rcp_ps(safe);
        return _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(d, r), r));
    }

    // Converts projected depth to linear depth between the near and far distances.
    struct Linearizer
    {
        bool linear;
        bool useFar;
        SIMDRegister n, f, scale;
        Linearizer(bool lin, bool uf, float nearD, float farD) : linear(lin), useFar(uf)
        {
            n = SIMDSet1(nearD);
            f = SIMDSet1(farD);
            scale = _mm_mul_ps(_mm_mul_ps(SIMDSet1(2.0f), n), f);
        }
        SIMDRegister apply(SIMDRegister z) const
        {
            if (linear || !useFar)
                return z;
            SIMDRegister d = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(n, z), f), _mm_mul_ps(f, z));
            return _mm_mul_ps(SIMDReciprocal(d), scale);
        }
        SIMDRegister applyPerspective(SIMDRegister z) const
        {
            SIMDRegister d = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(n, z), f), _mm_mul_ps(f, z));
            return _mm_mul_ps(SIMDReciprocal(d), scale);
        }
    };

    inline float planeDistance(const Plane& p, const Vector3& c)
    {
        Vector3 n = p.normal();
        return (dot(n, c) + p.w) / n.length();
    }

    // Minimum of two values by reference.
    template <class T> inline const T& min2(const T& a, const T& b)
    {
        return a <= b ? a : b;
    }

    // Maximum of two values by reference.
    template <class T> inline const T& max2(const T& a, const T& b)
    {
        return a >= b ? a : b;
    }

    OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dump8bpp(unsigned char* pixels, const OcclusionBuffer::BufferDesc& desc) const
    {
        const SIMDRegister* buffer = depth;
        if (!buffer)
            return OcclusionBuffer::ERROR_NO_DATA;

        int histogram[512];
        unsigned char lut[512];
        memset(histogram, 0, sizeof(histogram));

        bool useFar = hasFarPlane;
        bool linear = linearDepth;

        float nearDist = -planeDistance(nearPlane, cameraPos);
        float farDist = 0.0f;
        if (useFar)
        {
            farDist = planeDistance(farPlane, cameraPos);
            if (nearDist > farDist)
                std::swap(nearDist, farDist);
        }

        SIMDRegister one = SIMDSet1(1.0f);
        SIMDRegister zero = _mm_setzero_ps();
        SIMDRegister mn = one;
        SIMDRegister mx = zero;
        for (int i = 0; i < 1024; i++)
        {
            SIMDRegister z = buffer[i];
            mx = _mm_max_ps(mx, SIMDSelect(_mm_cmpeq_ps(SIMDSet1(1.0f), z), _mm_setzero_ps(), z));
            mn = _mm_min_ps(mn, z);
        }

        Vector4 lanes;
        SIMDStore(mn, lanes);
        if (lanes.x == 1.0f && lanes.y == 1.0f && lanes.z == 1.0f && lanes.w == 1.0f)
        {
            memset(pixels, 0xff, 64 * 64);
            return OcclusionBuffer::ERROR_OK;
        }

        Linearizer lin(linear, useFar, nearDist, farDist);
        mn = lin.apply(mn);
        mx = lin.apply(mx);

        SIMDStore(mn, lanes);
        float minValue = min2(lanes.x, min2(lanes.y, min2(lanes.z, lanes.w)));
        SIMDStore(mx, lanes);
        float maxValue = max2(lanes.x, max2(lanes.y, max2(lanes.z, lanes.w)));

        SIMDRegister scale = zero;
        SIMDRegister offset = zero;
        if (minValue == maxValue)
        {
            scale = one;
            offset = SIMDSet1(-minValue);
        }
        else if (maxValue > minValue)
        {
            scale = _mm_mul_ps(SIMDSet1(1.0f / (maxValue - minValue)), SIMDSet1(511.0f));
            offset = _mm_mul_ps(SIMDSet1(-minValue), scale);
        }

        float upper = _mm_cvtss_f32(_mm_add_ps(_mm_mul_ps(SIMDSet1(maxValue), scale), offset));
        int minBin = 0x7fffffff;
        int total = 0;
        Vector4 values;
        for (int i = 0; i < 1024; i++)
        {
            SIMDRegister z = buffer[i];
            z = lin.apply(z);
            SIMDStore(_mm_add_ps(_mm_mul_ps(z, scale), offset), values);
            for (int j = 0; j < 4; j++)
            {
                float v = values[j];
                if (v < 0.0f || v > upper)
                    continue;
                int bin = (int)v;
                histogram[bin]++;
                minBin = min2(minBin, bin);
                total++;
            }
        }

        if (total != 0)
        {
            int sum = 0;
            int minCount = histogram[minBin];
            float range = (float)(total - minCount);
            if (range == 0.0f)
                range = 1.0f;
            for (int i = 0; i < 512; i++)
            {
                if (histogram[i] == 0)
                {
                    lut[i] = 0;
                }
                else
                {
                    sum += histogram[i];
                    lut[i] = (unsigned char)(unsigned int)((float)(sum - minCount) / range * 254.0f);
                }
            }
        }

        for (int by = 0; by < 16; by++)
        {
            const SIMDRegister* src = buffer;
            for (int x = 0; x < 64; x += 4)
            {
                for (int y = 0; y < 4; y++)
                {
                    unsigned char* out = pixels + (y * desc.stride + x);
                    SIMDRegister z = _mm_max_ps(zero, *src);
                    if (!linear && useFar)
                        z = lin.applyPerspective(z);
                    SIMDStore(_mm_add_ps(_mm_mul_ps(z, scale), offset), values);
                    for (int j = 0; j < 4; j++)
                    {
                        float v = values[j];
                        if (v < 0.0f || v > upper)
                            *out++ = 0xff;
                        else
                            *out++ = lut[(int)v];
                    }
                    src++;
                }
            }
            buffer += 64;
            pixels += desc.stride * 4;
        }
        return OcclusionBuffer::ERROR_OK;
    }
}
}   // namespace f4m_1428ff2c0
