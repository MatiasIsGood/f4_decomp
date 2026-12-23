// src/f4staging/f4blk_141d50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <float.h>

// @f4 0x141d59430
namespace f4m_141d59430 {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block decoder D3DXDecodeBC4U: for each of the 16 texels it
// reads the 3-bit palette index and expands the red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_UNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                uint8_t red_0;
                uint8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float FUN_141d5b3b0(const BC4_UNORM* block, size_t uOffset);   // BC4_UNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_UNORM* pBlock4 = reinterpret_cast<const BC4_UNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(FUN_141d5b3b0(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace f4m_141d59430

// @f4 0x141d594a0
namespace f4m_141d594a0 {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block decoder D3DXDecodeBC4S: for each of the 16 texels it
// reads the 3-bit palette index and expands the signed red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_SNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                int8_t red_0;
                int8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float FUN_141d5b280(const BC4_SNORM* block, size_t uOffset);   // BC4_SNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_SNORM* pBlock4 = reinterpret_cast<const BC4_SNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(FUN_141d5b280(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace f4m_141d594a0

// @f4 0x141d595c0
namespace f4m_141d595c0 {
struct Vec4_141d595c0
{
    __m128 v;
};

struct Packed_141d595c0
{
    uint64_t a;   // 0x00
    uint64_t b;   // 0x08
};

float FUN_141d5b280(Packed_141d595c0* self, uint32_t bits) throw();

void FUN_141d595c0(Vec4_141d595c0* out, Packed_141d595c0* p)
{
    for (uint64_t shift = 16; shift < 64; shift += 3)
    {
        out->v = _mm_set_ps(1.0f, 0.0f, (FUN_141d5b280((Packed_141d595c0*)&p->b, (uint32_t)(p->b >> shift) & 7)), (FUN_141d5b280(p, (uint32_t)(p->a >> shift) & 7)));
        ++out;
    }
}
}   // namespace f4m_141d595c0

// @f4 0x141d59670
namespace f4m_141d59670 {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block encoder D3DXEncodeBC4U: takes the red channel of 16
// texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void FUN_141d598e0(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void FUN_141d5a830(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_UNORM* pBC4 = reinterpret_cast<BC4_UNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    FUN_141d598e0(theTexelsU, pBC4->red_0, pBC4->red_1);
    FUN_141d5a830(pBC4, theTexelsU);
}
}   // namespace f4m_141d59670

// @f4 0x141d596c0
namespace f4m_141d596c0 {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block encoder D3DXEncodeBC4S: takes the red channel
// of 16 texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void FUN_141d59fa0(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void FUN_141d5aa20(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_SNORM* pBC4 = reinterpret_cast<BC4_SNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    FUN_141d59fa0(theTexelsU, pBC4->red_0, pBC4->red_1);
    FUN_141d5aa20(pBC4, theTexelsU);
}
}   // namespace f4m_141d596c0

// @f4 0x141d59710
namespace f4m_141d59710 {
// src: DirectXTex (BC4BC5.cpp), the public BC5 block encoder D3DXEncodeBC5U: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void FUN_141d598e0(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void FUN_141d5a830(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_UNORM* pBCR = reinterpret_cast<BC4_UNORM*>(pBC);
    BC4_UNORM* pBCG = reinterpret_cast<BC4_UNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    FUN_141d598e0(theTexelsU, pBCR->red_0, pBCR->red_1);
    FUN_141d598e0(theTexelsV, pBCG->red_0, pBCG->red_1);

    FUN_141d5a830(pBCR, theTexelsU);
    FUN_141d5a830(pBCG, theTexelsV);
}
}   // namespace f4m_141d59710

// @f4 0x141d597b0
namespace f4m_141d597b0 {
// src: DirectXTex (BC4BC5.cpp), the public signed BC5 block encoder D3DXEncodeBC5S: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void FUN_141d59fa0(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void FUN_141d5aa20(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_SNORM* pBCR = reinterpret_cast<BC4_SNORM*>(pBC);
    BC4_SNORM* pBCG = reinterpret_cast<BC4_SNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    FUN_141d59fa0(theTexelsU, pBCR->red_0, pBCR->red_1);
    FUN_141d59fa0(theTexelsV, pBCG->red_0, pBCG->red_1);

    FUN_141d5aa20(pBCR, theTexelsU);
    FUN_141d5aa20(pBCG, theTexelsV);
}
}   // namespace f4m_141d597b0

// @f4 0x141d59850
namespace f4m_141d59850 {
extern const float DAT_142c48d60;  // upper bound
extern const float DAT_142c4b1f0;  // lower bound
extern const float DAT_142c865cc;  // scale
extern const float DAT_142c4b1a0;  // rounding for positive values
extern const float DAT_142c5d278;  // rounding for negative values

// Packs a normalised float into a signed byte: NaN becomes 0, the value is clamped, scaled and rounded.
void FUN_141d59850(float value, int8_t* packed)
{
    if (_isnan(value))
        value = 0.0f;
    else if (value > DAT_142c48d60)
        value = DAT_142c48d60;
    else if (!(value >= DAT_142c4b1f0))
        value = DAT_142c4b1f0;
    value *= DAT_142c865cc;
    if (value >= 0.0f)
        value += DAT_142c4b1a0;
    else
        value += DAT_142c5d278;
    *packed = static_cast<int8_t>(value);
}
}   // namespace f4m_141d59850
