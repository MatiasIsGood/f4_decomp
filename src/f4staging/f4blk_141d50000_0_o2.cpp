// src/f4staging/f4blk_141d50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d50340
namespace f4m_141d50340 {
// Creates the renderer's depth-stencil states: one per depth mode and stencil mode, then the fixed states of the
// special passes.

typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned char UINT8;

extern "C" __declspec(dllimport) void __stdcall DebugBreak();

// src: Windows SDK (d3d11.h)
enum D3D11_DEPTH_WRITE_MASK
{
    D3D11_DEPTH_WRITE_MASK_ZERO = 0,
    D3D11_DEPTH_WRITE_MASK_ALL = 1,
};

// src: Windows SDK (d3d11.h)
enum D3D11_COMPARISON_FUNC
{
    D3D11_COMPARISON_NEVER = 1,
    D3D11_COMPARISON_LESS = 2,
    D3D11_COMPARISON_EQUAL = 3,
    D3D11_COMPARISON_LESS_EQUAL = 4,
    D3D11_COMPARISON_GREATER = 5,
    D3D11_COMPARISON_NOT_EQUAL = 6,
    D3D11_COMPARISON_GREATER_EQUAL = 7,
    D3D11_COMPARISON_ALWAYS = 8,
};

// src: Windows SDK (d3d11.h)
enum D3D11_STENCIL_OP
{
    D3D11_STENCIL_OP_KEEP = 1,
    D3D11_STENCIL_OP_ZERO = 2,
    D3D11_STENCIL_OP_REPLACE = 3,
    D3D11_STENCIL_OP_INCR_SAT = 4,
    D3D11_STENCIL_OP_DECR_SAT = 5,
    D3D11_STENCIL_OP_INVERT = 6,
    D3D11_STENCIL_OP_INCR = 7,
    D3D11_STENCIL_OP_DECR = 8,
};

// src: Windows SDK (d3d11.h)
struct D3D11_DEPTH_STENCILOP_DESC
{
    D3D11_STENCIL_OP StencilFailOp;        // 00
    D3D11_STENCIL_OP StencilDepthFailOp;   // 04
    D3D11_STENCIL_OP StencilPassOp;        // 08
    D3D11_COMPARISON_FUNC StencilFunc;     // 0C
};

// src: Windows SDK (d3d11.h)
struct D3D11_DEPTH_STENCIL_DESC
{
    BOOL DepthEnable;                       // 00
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;  // 04
    D3D11_COMPARISON_FUNC DepthFunc;        // 08
    BOOL StencilEnable;                     // 0C
    UINT8 StencilReadMask;                  // 10
    UINT8 StencilWriteMask;                 // 11
    D3D11_DEPTH_STENCILOP_DESC FrontFace;   // 14
    D3D11_DEPTH_STENCILOP_DESC BackFace;    // 24
};

struct ID3D11DepthStencilState;

// The start of the Direct3D 11 device interface, up to CreateDepthStencilState.  src: Windows SDK (d3d11.h)
class ID3D11Device
{
public:
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall CreateBuffer(const void* desc, const void* initialData, void** buffer) = 0;
    virtual long __stdcall CreateTexture1D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture2D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateTexture3D(const void* desc, const void* initialData, void** texture) = 0;
    virtual long __stdcall CreateShaderResourceView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateUnorderedAccessView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateRenderTargetView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateDepthStencilView(void* resource, const void* desc, void** view) = 0;
    virtual long __stdcall CreateInputLayout(const void* elements, UINT count, const void* bytecode, size_t length,
                                             void** layout) = 0;
    virtual long __stdcall CreateVertexShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateGeometryShaderWithStreamOutput(const void* bytecode, size_t length,
                                                                const void* entries, UINT entryCount,
                                                                const UINT* strides, UINT strideCount,
                                                                UINT rasterizedStream, void* linkage,
                                                                void** shader) = 0;
    virtual long __stdcall CreatePixelShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateHullShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateDomainShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateComputeShader(const void* bytecode, size_t length, void* linkage, void** shader) = 0;
    virtual long __stdcall CreateClassLinkage(void** linkage) = 0;
    virtual long __stdcall CreateBlendState(const void* desc, void** state) = 0;
    virtual long __stdcall CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC* desc,
                                                   ID3D11DepthStencilState** state) = 0;
};

// The renderer's device data; only the device is used here.
struct RendererDevices_141d50340
{
    uint8_t unk00[0x48];
    ID3D11Device* device;   // 48
};

extern RendererDevices_141d50340* DAT_14609bf80;
extern ID3D11DepthStencilState* DAT_14609bfb0[7][39];
extern ID3D11DepthStencilState* DAT_14609c848;
extern ID3D11DepthStencilState* DAT_14609c850;
extern ID3D11DepthStencilState* DAT_14609c858;
extern ID3D11DepthStencilState* DAT_14609c860;
extern ID3D11DepthStencilState* DAT_14609c868;
extern ID3D11DepthStencilState* DAT_14609c870;
extern ID3D11DepthStencilState* DAT_14609c878;
extern ID3D11DepthStencilState* DAT_14609c880;
extern ID3D11DepthStencilState* DAT_14609c888;
extern ID3D11DepthStencilState* DAT_14609c890;
extern ID3D11DepthStencilState* DAT_14609c898;
extern ID3D11DepthStencilState* DAT_14609c8a0;
extern ID3D11DepthStencilState* DAT_14609c8a8;
extern ID3D11DepthStencilState* DAT_14609c8b0;

void FUN_141d50340()
{
    D3D11_DEPTH_STENCIL_DESC desc;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;

    for (UINT depthMode = 0; depthMode < 7; ++depthMode) {
        switch (depthMode) {
        case 0:
            desc.DepthEnable = false;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case 1:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case 2:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_ALWAYS;
            break;
        case 3:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
            desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            break;
        case 4:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_EQUAL;
            break;
        case 5:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
            break;
        case 6:
            desc.DepthEnable = true;
            desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
            desc.DepthFunc = D3D11_COMPARISON_GREATER;
            break;
        default:
            DebugBreak();
            break;
        }

        for (UINT stencilMode = 0; stencilMode < 39; ++stencilMode) {
            desc.StencilReadMask = 0xff;
            switch (stencilMode) {
            case 0:
                desc.StencilEnable = false;
                desc.StencilWriteMask = 0;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 1:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 2:
                desc.StencilWriteMask = 0x01;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 3:
                desc.StencilWriteMask = 0x02;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 4:
                desc.StencilWriteMask = 0x04;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 5:
                desc.StencilWriteMask = 0x08;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 6:
                desc.StencilWriteMask = 0x10;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 7:
                desc.StencilWriteMask = 0x20;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 8:
                desc.StencilWriteMask = 0x40;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 9:
                desc.StencilWriteMask = 0x80;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 10:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
                break;
            case 11:
                desc.StencilEnable = true;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_GREATER;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_GREATER;
                break;
            case 12:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 13:
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 14:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 15:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 16:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 17:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 18:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 19:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 20:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 21:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 22:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 23:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 24:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 25:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 26:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 27:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 28:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 29:
                desc.StencilEnable = true;
                desc.StencilReadMask = 0x01;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
                break;
            case 30:
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 31:
                desc.StencilReadMask = 0x02;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 32:
                desc.StencilReadMask = 0x04;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 33:
                desc.StencilReadMask = 0x08;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 34:
                desc.StencilReadMask = 0x10;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 35:
                desc.StencilReadMask = 0x20;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 36:
                desc.StencilReadMask = 0x40;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 37:
                desc.StencilReadMask = 0x80;
                desc.StencilWriteMask = 0xff;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INCR;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            case 38:
                desc.StencilWriteMask = 0;
                desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
                desc.StencilEnable = true;
                desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
                break;
            default:
                DebugBreak();
                break;
            }

            DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609bfb0[depthMode][stencilMode]);
        }
    }

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c848);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c850);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x0f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_INVERT;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c858);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x0f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c860);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x70;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c868);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = false;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c870);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x3f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c878);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x40;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c880);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x40;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_INVERT;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c888);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x3f;
    desc.StencilWriteMask = 0x3f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c890);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c8a0);

    desc.DepthEnable = true;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0x80;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c8a8);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x80;
    desc.StencilWriteMask = 0xff;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_EQUAL;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c898);

    desc.DepthEnable = false;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.StencilEnable = true;
    desc.StencilReadMask = 0x7f;
    desc.StencilWriteMask = 0x7f;
    desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
    desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_ZERO;
    desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_ZERO;
    DAT_14609bf80->device->CreateDepthStencilState(&desc, &DAT_14609c8b0);
}
}   // namespace f4m_141d50340

// @f4 0x141d50eb0
namespace f4m_141d50eb0 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();
struct RasterState;
struct RasterDesc {
  unsigned fill, cull;
  int frontCounterClockwise, depthBias;
  float depthBiasClamp, slopeScaledDepthBias;
  int depthClip, scissor, multisample, antialiasedLine;
};
struct Device;
struct DeviceMethods {
  void *other[22];
  long (*createRasterizerState)(Device *, const RasterDesc *, RasterState **);
};
struct Device {
  DeviceMethods *methods;
};
struct Renderer {
  char setup[72];
  Device *device;
};
extern Renderer *DAT_14609bf80;
extern RasterState *DAT_14609c8c0[2][3][9][2];

void FUN_141d50eb0() {
  RasterDesc desc;
  desc.depthBiasClamp = -100.0f;
  desc.multisample = 0;
  desc.depthClip = 1;
  desc.frontCounterClockwise = 1;
  desc.slopeScaledDepthBias = 0;
  desc.antialiasedLine = 0;
  for (unsigned f = 0; f < 2; ++f) {
    switch (f) {
    case 0:
      desc.fill = 3;
      break;
    case 1:
      desc.fill = 2;
      break;
    default:
      DebugBreak();
      break;
    }
    for (unsigned c = 0; c < 3; ++c) {
      switch (c) {
      case 0:
        desc.cull = 1;
        break;
      case 1:
        desc.cull = 3;
        break;
      case 2:
        desc.cull = 2;
        break;
      default:
        DebugBreak();
        break;
      }
      for (unsigned b = 0; b < 9; ++b) {
        switch (b) {
        case 0:
          desc.depthBias = 0;
          desc.slopeScaledDepthBias = 0;
          break;
        case 1:
        case 5:
          desc.depthBias = -3;
          desc.slopeScaledDepthBias = -0.4f;
          break;
        case 2:
          desc.depthBias = -6;
          desc.slopeScaledDepthBias = -0.8f;
          break;
        case 3:
        case 4:
          desc.depthBias = -9;
          desc.slopeScaledDepthBias = -1.2f;
          break;
        case 6:
          desc.depthBias = 3;
          desc.slopeScaledDepthBias = 0.4f;
          break;
        case 7:
          desc.depthBias = 6;
          desc.slopeScaledDepthBias = 0.8f;
          break;
        case 8:
          desc.depthBias = 12;
          desc.slopeScaledDepthBias = 6;
          break;
        default:
          DebugBreak();
          break;
        }
        for (unsigned s = 0; s < 2; ++s) {
          switch (s) {
          case 0:
            desc.scissor = 0;
            break;
          case 1:
            desc.scissor = 1;
            break;
          default:
            DebugBreak();
            break;
          }
          Device *device = DAT_14609bf80->device;
          device->methods->createRasterizerState(device, &desc,
                                                 &DAT_14609c8c0[f][c][b][s]);
        }
      }
    }
  }
}
}   // namespace f4m_141d50eb0
