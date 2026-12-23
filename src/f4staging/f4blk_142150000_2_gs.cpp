// src/f4staging/f4blk_142150000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142152f90
#pragma push_macro("FAILED")
namespace f4m_142152f90 {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_HAL.cpp, HAL::createBlendStates (D3D11 instantiation)
// src: PC_PDB_2019 0x142152f90

extern "C" void* memset(void*, int, size_t);

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    int           BlendEnable;
    unsigned      SrcBlend;
    unsigned      DestBlend;
    unsigned      BlendOp;
    unsigned      SrcBlendAlpha;
    unsigned      DestBlendAlpha;
    unsigned      BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

class ID3D11BlendState;

class ID3D11Device
{
public:
    virtual long QueryInterface();
    virtual long AddRef();
    virtual long Release();
    virtual long s3();
    virtual long s4();
    virtual long s5();
    virtual long s6();
    virtual long s7();
    virtual long s8();
    virtual long s9();
    virtual long s10();
    virtual long s11();
    virtual long s12();
    virtual long s13();
    virtual long s14();
    virtual long s15();
    virtual long s16();
    virtual long s17();
    virtual long s18();
    virtual long s19();
    virtual long CreateBlendState(const D3D11_BLEND_DESC* pBlendStateDesc, ID3D11BlendState** ppBlendState);
};

#define FAILED(hr) (((long)(hr)) < 0)

namespace Scaleform { namespace Render {

enum { Blend_Count = 20, BlendTypeCount = 41 };

struct BlendModeDescriptor
{
    int Operator;
    int SourceColor;
    int DestColor;
    int AlphaOperator;
    int SourceAlpha;
    int DestAlpha;
};

extern const BlendModeDescriptor DAT_1438729a0[Blend_Count];
extern const unsigned DAT_142ebc2c0[4];
extern const unsigned DAT_142ebc2d0[6];

namespace D3D1x {

class HAL
{
public:
    bool createBlendStates();
private:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x389c8 - 0x38690];
    ID3D11BlendState* BlendStates[BlendTypeCount];
};

bool HAL::createBlendStates()
{
    memset(BlendStates, 0, sizeof BlendStates);
    for (unsigned i = 0; i < BlendTypeCount; ++i)
    {
        D3D11_BLEND_DESC desc;

        memset(&desc, 0, sizeof desc);
        unsigned mode = i;
        bool sourceAc = false;

        D3D11_RENDER_TARGET_BLEND_DESC& rt0 = desc.RenderTarget[0];

        if (i >= Blend_Count * 2)
        {
            rt0.BlendEnable = 0;
            rt0.RenderTargetWriteMask = 0;
        }
        else
        {
            rt0.BlendEnable = 1;
            rt0.RenderTargetWriteMask = 0xf;

            if (i >= Blend_Count)
            {
                mode -= Blend_Count;
                sourceAc = true;
            }
        }
        mode %= Blend_Count;

        rt0.BlendOp        = DAT_142ebc2c0[DAT_1438729a0[mode].Operator];
        rt0.SrcBlend       = DAT_142ebc2d0[DAT_1438729a0[mode].SourceColor];
        rt0.DestBlend      = DAT_142ebc2d0[DAT_1438729a0[mode].DestColor];
        rt0.BlendOpAlpha   = DAT_142ebc2c0[DAT_1438729a0[mode].AlphaOperator];
        rt0.SrcBlendAlpha  = DAT_142ebc2d0[DAT_1438729a0[mode].SourceAlpha];
        rt0.DestBlendAlpha = DAT_142ebc2d0[DAT_1438729a0[mode].DestAlpha];

        if (sourceAc && rt0.SrcBlend == 5)
            rt0.SrcBlend = 2;

        if (FAILED(pDevice->CreateBlendState(&desc, &BlendStates[i])))
            return false;
    }
    return true;
}

}}}
}   // namespace f4m_142152f90
#pragma pop_macro("FAILED")
