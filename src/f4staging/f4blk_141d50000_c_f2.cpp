// src/f4staging/f4blk_141d50000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d5c740
namespace f4m_141d5c740 {
// src: DirectXTex BC6HBC7.cpp, D3DX_BC6H::MapColorsQuantized.
struct BC6HIntegerColor {
    int channels[3];
};
struct BC6HEndpointPair {
    BC6HIntegerColor a;
    BC6HIntegerColor b;
};
struct BC6HEncodeParams {
    float bestError;
    bool isSigned;
    uint8_t mode;
};
struct BC6HModeInfo {
    uint8_t tag;
    uint8_t partitions;
    bool transformed;
    uint8_t indexPrecision;
    uint8_t colorPrecisions[2][2][4];
};
struct BC6HEncoder;

extern const BC6HModeInfo DAT_143851c90[];
extern void FUN_141d5c500(const BC6HEncoder*, const BC6HEncodeParams*,
                         const BC6HEndpointPair&, BC6HIntegerColor*) throw();

static float ColorDistance(const BC6HIntegerColor& a, const BC6HIntegerColor& b)
{
    const float red = float(a.channels[0]) - float(b.channels[0]);
    const float green = float(a.channels[1]) - float(b.channels[1]);
    const float blue = float(a.channels[2]) - float(b.channels[2]);
    return red * red + green * green + blue * blue;
}

float FUN_141d5c740(const BC6HEncoder* encoder, const BC6HEncodeParams* parameters,
                    const BC6HIntegerColor* pixels, size_t pixelCount,
                    const BC6HEndpointPair& endpoints) throw()
{
    const uint8_t precision = DAT_143851c90[parameters->mode].indexPrecision;
    const uint8_t paletteSize = 1 << precision;
    BC6HIntegerColor palette[16];
    FUN_141d5c500(encoder, parameters, endpoints, palette);

    float totalError = 0.0f;
    for (size_t i = 0; i < pixelCount; ++i) {
        float bestError = ColorDistance(pixels[i], palette[0]);
        for (int j = 1; j < paletteSize && bestError > 0.0f; ++j) {
            const float error = ColorDistance(pixels[i], palette[j]);
            if (error > bestError)
                break;
            if (error < bestError)
                bestError = error;
        }
        totalError += bestError;
    }
    return totalError;
}
}   // namespace f4m_141d5c740

// @f4 0x141d5cd90
namespace f4m_141d5cd90 {
// DirectX::D3DX_BC6H::OptimizeOne  // src: PDB 1.10.155

struct EncodeParams  // src: PDB 1.10.155
{
};

struct INTColor  // src: PDB 1.10.155
{
    int r;
    int g;
    int b;
};

struct INTEndPntPair  // src: PDB 1.10.155
{
    INTColor A;
    INTColor B;
};

namespace DirectX
{
class D3DX_BC6H;
}

float FUN_141d5cac0( const DirectX::D3DX_BC6H* pThis, const EncodeParams* pEP, const INTColor* aColors,
                     unsigned __int64 np, unsigned __int8 i, const INTEndPntPair* aEndPts,
                     INTEndPntPair* pNewEndPts, float aErr, int do_b );

namespace DirectX
{

class D3DX_BC6H
{
public:
    void OptimizeOne( const EncodeParams* pEP, const INTColor* aColors, unsigned __int64 np, float aOrgErr,
                      const INTEndPntPair* aOrgEndPts, INTEndPntPair* aOptEndPts );
};

}

void DirectX::D3DX_BC6H::OptimizeOne( const EncodeParams* pEP, const INTColor* aColors, unsigned __int64 np,
                                     float aOrgErr, const INTEndPntPair* aOrgEndPts, INTEndPntPair* aOptEndPts )
{
    INTEndPntPair newEndPts;
    INTEndPntPair new_a;
    INTEndPntPair new_b;

    *aOptEndPts = *aOrgEndPts;

    for( unsigned __int8 i = 0; i < 3; ++i )
    {
        float err_a = FUN_141d5cac0( this, pEP, aColors, np, i, aOptEndPts, &new_a, aOrgErr, 0 );
        float err_b = FUN_141d5cac0( this, pEP, aColors, np, i, aOptEndPts, &new_b, aOrgErr, 1 );
        int do_b;

        if( err_a < err_b )
        {
            if( err_a >= aOrgErr )
                continue;

            aOrgErr = err_a;
            do_b = 1;
            (&aOptEndPts->A.r)[i] = (&new_a.A.r)[i];
        }
        else
        {
            if( err_b >= aOrgErr )
                continue;

            aOrgErr = err_b;
            do_b = 0;
            (&aOptEndPts->B.r)[i] = (&new_b.B.r)[i];
        }

        for( float j = FUN_141d5cac0( this, pEP, aColors, np, i, aOptEndPts, &newEndPts, aOrgErr, do_b );
             j < aOrgErr; j = FUN_141d5cac0( this, pEP, aColors, np, i, aOptEndPts, &newEndPts, j, do_b ) )
        {
            if( do_b == 0 )
                (&aOptEndPts->A.r)[i] = (&newEndPts.A.r)[i];
            else
                (&aOptEndPts->B.r)[i] = (&newEndPts.B.r)[i];

            aOrgErr = j;
            do_b = 1 - do_b;
        }
    }
}
}   // namespace f4m_141d5cd90
