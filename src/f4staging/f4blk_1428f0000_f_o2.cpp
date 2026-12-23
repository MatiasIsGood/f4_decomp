// src/f4staging/f4blk_1428f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428ff220
namespace f4m_1428ff220 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 CalcPackedPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_1428ff220

// @f4 0x1428ffaa0
namespace f4m_1428ffaa0 {
struct ImageHeader {
    int32_t width;
    int32_t height;
    int32_t size;
    uint32_t format;
};

int32_t FUN_1428ff2c0(void* context, void* data);
int32_t FUN_1428ffb10(void* context, void* data);

// Validates a 64x64 block image and decodes it by format.
int32_t FUN_1428ffaa0(void* context, void* data, const ImageHeader* header) {
    if (!data) {
        return 4;
    }
    if (header->width != 64 || header->height != 64) {
        return 1;
    }
    uint32_t format = header->format;
    int32_t bits = static_cast<uint8_t>(format) * 64;
    if (header->size < (bits + 7) / 8) {
        return 2;
    }
    switch (format) {
    case 8:
        return FUN_1428ff2c0(context, data);
    case 0x120:
        return FUN_1428ffb10(context, data);
    default:
        return 3;
    }
}
}   // namespace f4m_1428ffaa0

// @f4 0x1428ffb10
namespace f4m_1428ffb10 {
namespace Umbra {
class OcclusionBuffer {
  public:
    enum ErrorCode { Success = 0, DepthUnavailable = 4 };
    enum Format : int;
    struct BufferDesc {
        int width, height, stride;
        Format format;
    };
};
class ImpOcclusionBuffer {
    char frustumState[0x4b0];
    int depthRange;
    char queryState[0xdc];
    const __m128 *depthBuffer;
    OcclusionBuffer::ErrorCode dumpFloat(float *output, const OcclusionBuffer::BufferDesc &layout) const;
};

extern const __m128 DAT_142c5b760, DAT_142cbef80, DAT_142c66b00;

template <bool Aligned> static __forceinline void storeDepth(float *pixel, __m128 value) {
    if (Aligned)
        _mm_store_ps(pixel, value);
    else
        _mm_storeu_ps(pixel, value);
}
template <bool Aligned>
static __forceinline void copyTiles(const __m128 *&source, float *dest, __m128 scale, __m128 bias) {
    size_t remaining = 4;
    do {
        __m128 depth0 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth1 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth2 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth3 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        float *next = dest + 16;
        storeDepth<Aligned>(next - 16, depth0);
        storeDepth<Aligned>(next - 12, depth1);
        storeDepth<Aligned>(next - 8, depth2);
        storeDepth<Aligned>(next - 4, depth3);
        dest = next;

    } while (--remaining);
}

// src: PC_PDB_2019 0x1428ffb10
OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dumpFloat(float *output,
                                                         const OcclusionBuffer::BufferDesc &layout) const {
    const __m128 *band = depthBuffer;
    if (!band)
        return OcclusionBuffer::DepthUnavailable;
    __m128 scale = DAT_142c5b760;
    __m128 bias = _mm_setzero_ps();
    if (depthRange == 1) {
        scale = DAT_142cbef80;
        bias = DAT_142c66b00;
    }
    for (int group = 0; group < 16; ++group) {
        const __m128 *row = band;
        for (int y = 0; y < 4; ++y) {
            const __m128 *source = row;
            float *dest = output;
            if ((reinterpret_cast<size_t>(dest) & 15) == 0)
                copyTiles<true>(source, dest, scale, bias);
            else
                copyTiles<false>(source, dest, scale, bias);
            ++row;
            output = reinterpret_cast<float *>(reinterpret_cast<char *>(output) + layout.stride);
        }
        band += 64;
    }
    return OcclusionBuffer::Success;
}
} // namespace Umbra
}   // namespace f4m_1428ffb10

// @f4 0x1428ffe90
namespace f4m_1428ffe90 {
struct Transformer_1428ffe90
{
    __m128 row0;
    __m128 row1;
    __m128 zPlane;
    __m128 wPlane;
    __m128 frustumState[48];
    __m128 selectionMask;
};

__declspec(align(16)) struct ProjectedZW_1428ffe90
{
    float z;
    float w;
};

float FUN_1428ffe90(const Transformer_1428ffe90* transformer, const __m128* minPoint, const __m128* maxPoint)
{
    __m128 mask = transformer->selectionMask;
    __m128 minVal = *minPoint;
    __m128 zRow = transformer->zPlane;
    __m128 wRow = transformer->wPlane;
    ProjectedZW_1428ffe90 projected = { 0.0f, 0.0f };

    __m128 corner = _mm_or_ps(_mm_and_ps(minVal, mask), _mm_andnot_ps(mask, *maxPoint));
    __m128 zProd = _mm_mul_ps(zRow, corner);
    __m128 wProd = _mm_mul_ps(wRow, corner);

    __m128 zSum = _mm_shuffle_ps(zProd, zProd, 0x55);
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0x00));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xaa));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xff));

    __m128 wSum = _mm_shuffle_ps(wProd, wProd, 0x55);
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0x00));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xaa));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xff));

    __m128 packed = _mm_unpacklo_ps(zSum, wSum);
    _mm_store_ps(reinterpret_cast<float*>(&projected), packed);

    if (projected.z <= 0.0f)
    {
        return 0.0f;
    }
    return projected.z / projected.w;
}
}   // namespace f4m_1428ffe90

// @f4 0x1428fff90
namespace f4m_1428fff90 {
struct Owner {
    void FUN_1428a9580(void* source);
    void FUN_1428fff90(void* source, void* attachment);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    void* attachment;
    bool attached;
    uint32_t counter;
};

// Sets the flag at 0x598, runs the base set-up on the source, then stores the second argument and clears the
// counter at 0x59C.
void Owner::FUN_1428fff90(void* source, void* attachment)
{
    attached = true;
    FUN_1428a9580(source);
    this->attachment = attachment;
    counter = 0;
}
}   // namespace f4m_1428fff90
