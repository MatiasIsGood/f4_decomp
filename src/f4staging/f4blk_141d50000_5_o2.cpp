// src/f4staging/f4blk_141d50000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x141d55040
namespace f4m_141d55040 {
// src: DirectXTex (MIT License, Microsoft Corporation), _DefaultDecompress in
// DirectXTexCompress.cpp: picks a plain format to decode a block-compressed one into.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8G8_UNORM = 49,
    DXGI_FORMAT_R8G8_SNORM = 51,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_R8_SNORM = 63,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

DXGI_FORMAT FUN_141d55040(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM;

    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
        return DXGI_FORMAT_R8_UNORM;

    case DXGI_FORMAT_BC4_SNORM:
        return DXGI_FORMAT_R8_SNORM;

    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
        return DXGI_FORMAT_R8G8_UNORM;

    case DXGI_FORMAT_BC5_SNORM:
        return DXGI_FORMAT_R8G8_SNORM;

    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
        // BC6H is always alpha 1.0, but this format is more widely supported
        return DXGI_FORMAT_R32G32B32A32_FLOAT;

    default:
        return DXGI_FORMAT_UNKNOWN;
    }
}
}   // namespace f4m_141d55040

// @f4 0x141d550e0
namespace f4m_141d550e0 {
// src: DirectXTex (MIT License, Microsoft Corporation), _DecompressBC in
// DirectXTexCompress.cpp: decodes a block-compressed image into a plain one.

typedef __m128 XMVECTOR;
typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

typedef void (*BC_DECODE)(XMVECTOR* pColor, const uint8_t* pBC);

extern "C" void DAT_141d55550(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d55560(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d55620(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d59430(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d594a0(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d59510(XMVECTOR* pColor, const uint8_t* pBC);
void FUN_141d595c0(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DAT_141d629a0(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DAT_141d629c0(XMVECTOR* pColor, const uint8_t* pBC);
extern "C" void DAT_141d629e0(XMVECTOR* pColor, const uint8_t* pBC);

size_t FUN_141d37f80(DXGI_FORMAT fmt);
bool   FUN_141d42770(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
void   FUN_141d44810(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, uint32_t flags);

HRESULT DecompressBC(const Image& cImage, const Image& result)
{
    if (!cImage.pixels || !result.pixels)
        return 0x80004003;

    // Image must be a multiple of 4 (degenerate sizes 1 and 2 are allowed)
    size_t width = cImage.width;
    if ((width % 4) != 0) {
        if (width != 1 && width != 2)
            return 0x80070057;
    }
    size_t height = cImage.height;
    if ((height % 4) != 0) {
        if (height != 1 && height != 2)
            return 0x80070057;
    }

    DXGI_FORMAT format = result.format;
    size_t dbpp = FUN_141d37f80(format);
    if (!dbpp)
        return 0x80004005;

    if (dbpp < 8)
        return 0x80070032;

    dbpp = (dbpp + 7) / 8;

    uint8_t* pDest = result.pixels;
    if (!pDest)
        return 0x80004003;

    DXGI_FORMAT cformat;
    switch (cImage.format) {
    case DXGI_FORMAT_BC1_TYPELESS:  cformat = DXGI_FORMAT_BC1_UNORM; break;
    case DXGI_FORMAT_BC2_TYPELESS:  cformat = DXGI_FORMAT_BC2_UNORM; break;
    case DXGI_FORMAT_BC3_TYPELESS:  cformat = DXGI_FORMAT_BC3_UNORM; break;
    case DXGI_FORMAT_BC4_TYPELESS:  cformat = DXGI_FORMAT_BC4_UNORM; break;
    case DXGI_FORMAT_BC5_TYPELESS:  cformat = DXGI_FORMAT_BC5_UNORM; break;
    case DXGI_FORMAT_BC6H_TYPELESS: cformat = DXGI_FORMAT_BC6H_UF16; break;
    case DXGI_FORMAT_BC7_TYPELESS:  cformat = DXGI_FORMAT_BC7_UNORM; break;
    default:                        cformat = cImage.format;         break;
    }

    BC_DECODE pfDecode;
    size_t sbpp;
    switch (cformat) {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:    pfDecode = DAT_141d55550; sbpp = 8;  break;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:    pfDecode = FUN_141d55560; sbpp = 16; break;
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:    pfDecode = FUN_141d55620; sbpp = 16; break;
    case DXGI_FORMAT_BC4_UNORM:         pfDecode = FUN_141d59430; sbpp = 8;  break;
    case DXGI_FORMAT_BC4_SNORM:         pfDecode = FUN_141d594a0; sbpp = 8;  break;
    case DXGI_FORMAT_BC5_UNORM:         pfDecode = FUN_141d59510; sbpp = 16; break;
    case DXGI_FORMAT_BC5_SNORM:         pfDecode = FUN_141d595c0; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_UF16:         pfDecode = DAT_141d629a0; sbpp = 16; break;
    case DXGI_FORMAT_BC6H_SF16:         pfDecode = DAT_141d629c0; sbpp = 16; break;
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:    pfDecode = DAT_141d629e0; sbpp = 16; break;
    default:
        return 0x80070032;
    }

    XMVECTOR temp[16];
    const uint8_t* pSrc = cImage.pixels;
    const size_t rowPitch = result.rowPitch;
    for (size_t h = 0; h < cImage.height; h += 4) {
        const uint8_t* sptr = pSrc;
        uint8_t* dptr = pDest;
        for (size_t count = 0; count < cImage.rowPitch; count += sbpp) {
            pfDecode(temp, sptr);
            FUN_141d44810(temp, 16, format, cformat, 0);

            if (!FUN_141d42770(dptr, rowPitch, format, &temp[0], 4))
                return 0x80004005;

            if (result.height > 1) {
                if (!FUN_141d42770(dptr + rowPitch, rowPitch, format, &temp[4], 4))
                    return 0x80004005;

                if (result.height > 2) {
                    if (!FUN_141d42770(dptr + rowPitch * 2, rowPitch, format, &temp[8], 4))
                        return 0x80004005;

                    if (!FUN_141d42770(dptr + rowPitch * 3, rowPitch, format, &temp[12], 4))
                        return 0x80004005;
                }
            }

            sptr += sbpp;
            dptr += dbpp * 4;
        }

        pSrc += cImage.rowPitch;
        pDest += rowPitch * 4;
    }

    return 0;
}
}   // namespace f4m_141d550e0

// @f4 0x141d55550
namespace f4m_141d55550 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141d57f00();

void FUN_141d55550(void)
{
    FUN_141d57f00();
    return;
}
}   // namespace f4m_141d55550

// @f4 0x141d559b0
namespace f4m_141d559b0 {
extern "C" void FUN_141d58040(unsigned char* pBC, const __m128* colors, unsigned char quantize, float alpha, unsigned long flags);
extern "C" float DAT_142e3b4c0;
extern "C" float DAT_142e3b4b8;
extern "C" float DAT_142c6a45c;
extern "C" float DAT_142c4b1a0;
extern "C" float DAT_142e3b4bc;
namespace DirectX {
// src: PC_PDB_2019 0x141d559b0
void D3DXEncodeBC1(unsigned char* pBC, const __m128* pColor, float alphaRef, unsigned long flags)
{
    __m128 Color[16];
    union { uint64_t q[8]; float fError[16]; } err;
    if (flags & (1UL << 17))
    {
        const float rnd = DAT_142c4b1a0;
        const float wright = DAT_142e3b4c0;
        const float wdown = DAT_142e3b4b8;
        const float wdown2 = DAT_142e3b4bc;
        const float wdiag = DAT_142c6a45c;
        memset(err.q, 0, sizeof(err.q));
        for (size_t i = 0; i < 16; ++i)
        {
            __m128 v = _mm_loadu_ps((const float*)&pColor[i]);
            Color[i].m128_f32[0] = v.m128_f32[0];
            Color[i].m128_f32[1] = v.m128_f32[1];
            Color[i].m128_f32[2] = v.m128_f32[2];
            float a = v.m128_f32[3] + err.fError[i];
            int qv = (int)(a + rnd);
            float qf = (float)qv;
            Color[i].m128_f32[3] = qf;
            float e = a - qf;
            size_t col = i & 3;
            if (col != 3) err.fError[i+1] += e * wright;
            if (i < 12)
            {
                if (col != 0) err.fError[i+3] += e * wdown;
                err.fError[i+4] += e * wdown2;
                if (col != 3) err.fError[i+5] += e * wdiag;
            }
        }
    }
    else
    {
        for (size_t i=0;i<16;++i) { __m128 t=_mm_load_ps((const float*)(pColor+i)); _mm_storeu_ps((float*)(Color+i),t); }
    }
    FUN_141d58040(pBC, Color, 1, alphaRef, flags);
}
}
}   // namespace f4m_141d559b0

// @f4 0x141d55b70
namespace f4m_141d55b70 {
// src: PC_PDB_2019 0x141d55b70
// src: DirectXTex (MIT, Microsoft) BC.cpp, 2012 release: D3DXEncodeBC2

namespace DirectX {

struct HDRColorA {
  float r, g, b, a;
};

struct D3DX_BC1 {
  uint16_t rgb[2];
  uint32_t bitmap;
};

struct D3DX_BC2 {
  uint32_t bitmap[2];
  D3DX_BC1 bc1;
};

enum BC_FLAGS { BC_FLAGS_DITHER_A = 0x20000 };

void FUN_141d58040(D3DX_BC1* pBC, const HDRColorA* pColor, bool bColorKey, float alphaRef, DWORD flags);
void D3DXEncodeBC2(uint8_t *pBC, const __m128 *pColor, DWORD flags)
{

    HDRColorA Color[16];
    for(size_t i = 0; 16 > i; ++i)
    {
        _mm_storeu_ps( reinterpret_cast<float*>( &Color[i] ), pColor[i] );
    }

    D3DX_BC2 *pBC2 = reinterpret_cast<D3DX_BC2 *>(pBC);

    // 4-bit alpha part.  Dithered using Floyd Stienberg error diffusion.
    pBC2->bitmap[0] = 0;
    pBC2->bitmap[1] = 0;

    float fError[16];
    if (flags & BC_FLAGS_DITHER_A)
        for (size_t i = 0; 16 > i; ++i) fError[i] = 0;

    for(size_t i = 0; i < 16; ++i)
    {
        float fAlph = Color[i].a;
        if (flags & BC_FLAGS_DITHER_A)
            fAlph += fError[i];

        uint32_t u = (uint32_t) static_cast<int32_t>(fAlph * 15.0f + 0.5f);

        pBC2->bitmap[i >> 3] >>= 4;
        pBC2->bitmap[i >> 3] = (u << 28) | pBC2->bitmap[i >> 3];

        if (flags & BC_FLAGS_DITHER_A)
        {     
            float fDiff = fAlph - (float) u * (1.0f / 15.0f);

            if(3 != (i & 3))
            {
                fError[i + 1] += fDiff * (7.0f / 16.0f);
            }

            if(i < 12)
            {
                if(i & 3)
                    fError[i + 3] += fDiff * (3.0f / 16.0f);

                fError[i + 4] += fDiff * (5.0f / 16.0f);

                if(3 != (i & 3))
                {
                    fError[i + 5] += fDiff * (1.0f / 16.0f);
                }
            }
        }
    }

    // RGB part

    FUN_141d58040(&pBC2->bc1, Color, false, 0.f, flags);
}

}
}   // namespace f4m_141d55b70
