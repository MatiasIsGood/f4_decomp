// src/f4staging/f4blk_141d40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <memory>
#include <dxgiformat.h>

// @f4 0x141d46000
namespace f4m_141d46000 {
struct Color
{
    uint8_t red;
    uint8_t green;
};

__m128 FUN_141d46000(const Color* color)
{
    __m128 result;
    result.m128_f32[0] = (float)color->red;
    result.m128_f32[1] = (float)color->green;
    result.m128_f32[2] = 0.0f;
    result.m128_f32[3] = 0.0f;
    return result;
}
}   // namespace f4m_141d46000

// @f4 0x141d46070
namespace f4m_141d46070 {
// The floating point view of a four-byte colour.  src: reasoned name
union ColorVector
{
    struct
    {
        float x;  // 0x00
        float y;  // 0x04
        float z;  // 0x08
        float w;  // 0x0c
    } f;
    __m128 v;
};

// Converts a colour byte to the 0..1 range.  src: reasoned name
extern "C" float DAT_142c5b73c;

// Converts the first two colour bytes to floats and clears the other two
// components.  src: reasoned name
__m128 FUN_141d46070(const uint8_t* bytes)
{
    ColorVector result;
    result.f.z = 0.0f;
    result.f.w = 0.0f;
    result.f.x = bytes[0] * DAT_142c5b73c;
    result.f.y = bytes[1] * DAT_142c5b73c;
    return result.v;
}
}   // namespace f4m_141d46070

// @f4 0x141d463e0
namespace f4m_141d463e0 {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3PK
{
    union
    {
        struct
        {
            uint32_t xm : 6;
            uint32_t xe : 5;
            uint32_t ym : 6;
            uint32_t ye : 5;
            uint32_t zm : 5;
            uint32_t ze : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d463e0
void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Result[3];

    // X & Y Channels (5-bit exponent, 6-bit mantissa)
    for (uint32_t j = 0; j < 2; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            // INF or NAN
            Result[j] = 0x7c0;
            if ((I & 0x7FFFFF) != 0)
            {
                Result[j] = 0x7c0 | (((I >> 17) | (I > 11) | (I >> 6) | (I)) & 0x3f);
            }
            else if (Sign)
            {
                // -INF is clamped to 0 since 3PK is positive only
                Result[j] = 0;
            }
        }
        else if (Sign)
        {
            // 3PK is positive only, so clamp to zero
            Result[j] = 0;
        }
        else if (I > 0x477E0000U)
        {
            // The number is too large to be represented as a float11, set to max
            Result[j] = 0x7BF;
        }
        else
        {
            if (I < 0x38800000U)
            {
                // Too small for a normalized float11: convert it to a denormalized value
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                // Rebias the exponent to represent the value as a normalized float11
                I += 0xC8000000U;
            }

            Result[j] = ((I + 0xFFFFU + ((I >> 17U) & 1U)) >> 17U) & 0x7ff;
        }
    }

    // Z Channel (5-bit exponent, 5-bit mantissa)
    uint32_t Sign = IValue[2] & 0x80000000;
    uint32_t I = IValue[2] & 0x7FFFFFFF;

    if ((I & 0x7F800000) == 0x7F800000)
    {
        // INF or NAN
        Result[2] = 0x3e0;
        if (I & 0x7FFFFF)
        {
            Result[2] = 0x3e0 | (((I >> 18) | (I > 13) | (I >> 3) | (I)) & 0x1f);
        }
        else if (Sign)
        {
            // -INF is clamped to 0 since 3PK is positive only
            Result[2] = 0;
        }
    }
    else if (Sign)
    {
        // 3PK is positive only, so clamp to zero
        Result[2] = 0;
    }
    else if (I > 0x477C0000U)
    {
        // The number is too large to be represented as a float10, set to max
        Result[2] = 0x3df;
    }
    else
    {
        if (I < 0x38800000U)
        {
            // Too small for a normalized float10: convert it to a denormalized value
            uint32_t Shift = 113U - (I >> 23U);
            I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
        }
        else
        {
            // Rebias the exponent to represent the value as a normalized float10
            I += 0xC8000000U;
        }

        Result[2] = ((I + 0x1FFFFU + ((I >> 18U) & 1U)) >> 18U) & 0x3ff;
    }

    // Pack Result into memory
    pDestination->v = (Result[0] & 0x7ff) | ((Result[1] & 0x7ff) << 11) | ((Result[2] & 0x3ff) << 22);
}
}
}
}   // namespace f4m_141d463e0

// @f4 0x141d465b0
namespace f4m_141d465b0 {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d465b0
void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Frac[3];
    uint32_t Exp[3];

    for (uint32_t j = 0; j < 3; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            Exp[j] = 0x1f;
            if ((I & 0x7FFFFF) != 0)
            {
                Frac[j] = ((I >> 14) | (I > 5) | (I)) & 0x1ff;
            }
            else if (Sign)
            {
                Exp[j] = Frac[j] = 0;
            }
        }
        else if (Sign)
        {
            Exp[j] = Frac[j] = 0;
        }
        else if (I > 0x477FC000U)
        {
            Exp[j] = 0x1e;
            Frac[j] = 0x1ff;
        }
        else
        {
            if (I < 0x38800000U)
            {
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                I += 0xC8000000U;
            }

            uint32_t T = ((I + 0x1FFFU + ((I >> 14U) & 1U)) >> 14U) & 0x3fff;

            Exp[j] = (T & 0x3E00) >> 9;
            Frac[j] = T & 0x1ff;
        }
    }

    uint32_t T = XMMax(Exp[0], XMMax(Exp[1], Exp[2]));

    Frac[0] = Frac[0] >> (T - Exp[0]);
    Frac[1] = Frac[1] >> (T - Exp[1]);
    Frac[2] = Frac[2] >> (T - Exp[2]);

    pDestination->xm = Frac[0];
    pDestination->ym = Frac[1];
    pDestination->zm = Frac[2];
    pDestination->e = T;
}
}
}
}   // namespace f4m_141d465b0

// @f4 0x141d46740
namespace f4m_141d46740 {
// src: PC_PDB_2019 0x141d46740
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};

namespace PackedVector
{

struct XMHALF4
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

uint16_t XMConvertFloatToHalf(float Value);

void XMStoreHalf4(XMHALF4* pDestination, FXMVECTOR V)
{
    XMFLOAT4A t;
    _mm_store_ps(&t.x, V);

    pDestination->x = XMConvertFloatToHalf(t.x);
    pDestination->y = XMConvertFloatToHalf(t.y);
    pDestination->z = XMConvertFloatToHalf(t.z);
    pDestination->w = XMConvertFloatToHalf(t.w);
}

}

}
}   // namespace f4m_141d46740

// @f4 0x141d46d30
namespace f4m_141d46d30 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_141d46d30(void** self)
{
    void* ptr = *self;
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, true);
    }
}
}   // namespace f4m_141d46d30

// @f4 0x141d46da0
namespace f4m_141d46da0 {
// src: PC_PDB_2019 0x141d46da0
// src: DirectXTex (MIT, Microsoft) DirectXTexMisc.cpp, 2012 release: CopyRectangle

void* ourMemalign(unsigned int auiAlignment, size_t asSize);

namespace DirectX {

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct Rect {
  size_t x;
  size_t y;
  size_t w;
  size_t h;
};

inline bool IsCompressed( DXGI_FORMAT fmt )
{
    switch ( fmt )
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return true;

    default:
        return false;
    }
}

// the game's aligned free goes to its memory manager
struct aligned_deleter {
  void operator()(void* p) { MemoryManager::Instance().Deallocate(p, true); }
};

typedef std::unique_ptr<__m128, aligned_deleter> ScopedAlignedArrayXMVECTOR;

size_t BitsPerPixel(DXGI_FORMAT fmt);
bool _LoadScanline(__m128* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
void _ConvertScanline(__m128* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

HRESULT CopyRectangle( const Image& srcImage, const Rect& srcRect, const Image& dstImage, DWORD filter, size_t xOffset, size_t yOffset )
{
    if ( !srcImage.pixels || !dstImage.pixels )
        return E_POINTER;

    if ( IsCompressed( srcImage.format ) || IsCompressed( dstImage.format ) )
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );

    // Validate rectangle/offset
    if ( !srcRect.w || !srcRect.h || ( (srcRect.x + srcRect.w) > srcImage.width ) || ( (srcRect.y + srcRect.h) > srcImage.height ) )
    {
        return E_INVALIDARG;
    }

    if ( ( (xOffset + srcRect.w) > dstImage.width ) || ( (yOffset + srcRect.h) > dstImage.height ) )
    {
        return E_INVALIDARG;
    }

    // Compute source bytes-per-pixel
    size_t sbpp = BitsPerPixel( srcImage.format );
    if ( !sbpp )
        return E_FAIL;

    if ( sbpp < 8 )
    {
        // We don't support monochrome (DXGI_FORMAT_R1_UNORM)
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    const uint8_t* pEndSrc = srcImage.pixels + srcImage.rowPitch*srcImage.height;
    const uint8_t* pEndDest = dstImage.pixels + dstImage.rowPitch*dstImage.height;

    // Round to bytes
    sbpp = ( sbpp + 7 ) / 8;

    const uint8_t* pSrc = srcImage.pixels + (srcRect.y * srcImage.rowPitch) + (srcRect.x * sbpp);

    if ( srcImage.format == dstImage.format )
    {
        // Direct copy case (avoid intermediate conversions)
        uint8_t* pDest = dstImage.pixels + (yOffset * dstImage.rowPitch) + (xOffset * sbpp);
        const size_t copyW = srcRect.w * sbpp;
        for( size_t h=0; h < srcRect.h; ++h )
        {
            if ( ( (pSrc+copyW) > pEndSrc ) || (pDest > pEndDest) )
                return E_FAIL;

            memcpy_s( pDest, pEndDest - pDest, pSrc, copyW );

            pSrc += srcImage.rowPitch;
            pDest += dstImage.rowPitch;
        }

        return S_OK;
    }

    // Compute destination bytes-per-pixel (not the same format as source)
    size_t dbpp = BitsPerPixel( dstImage.format );
    if ( !dbpp )
        return E_FAIL;

    if ( dbpp < 8 )
    {
        // We don't support monochrome (DXGI_FORMAT_R1_UNORM)
        return HRESULT_FROM_WIN32( ERROR_NOT_SUPPORTED );
    }

    // Round to bytes
    dbpp = ( dbpp + 7 ) / 8;

    uint8_t* pDest = dstImage.pixels + (yOffset * dstImage.rowPitch) + (xOffset * dbpp);

    ScopedAlignedArrayXMVECTOR scanline( reinterpret_cast<__m128*>( ourMemalign( 16, sizeof(__m128)*srcRect.w ) ) );
    if ( !scanline )
        return E_OUTOFMEMORY;

    const size_t copyS = srcRect.w * sbpp;
    const size_t copyD = srcRect.w * dbpp;

    for( size_t h=0; h < srcRect.h; ++h )
    {
        if ( ( (pSrc+copyS) > pEndSrc) || ((pDest+copyD) > pEndDest) )
            return E_FAIL;

        if ( !_LoadScanline( scanline.get(), srcRect.w, pSrc, copyS, srcImage.format ) )
            return E_FAIL;

        _ConvertScanline( scanline.get(), srcRect.w, dstImage.format, srcImage.format, filter );

        if ( !_StoreScanline( pDest, copyD, dstImage.format, scanline.get(), srcRect.w ) )
            return E_FAIL;

        pSrc += srcImage.rowPitch;
        pDest += dstImage.rowPitch;
    }

    return S_OK;
}

}
}   // namespace f4m_141d46da0
