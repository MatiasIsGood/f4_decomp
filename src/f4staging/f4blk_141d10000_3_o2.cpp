// src/f4staging/f4blk_141d10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <d3d11.h>

// @f4 0x141d13960
namespace f4m_141d13960 {
class Source_141d13960 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07(void** result);
};

// src: reasoned; asks the source the argument points to for a value (slot 7) and returns it. Name unknown.
void* FUN_141d13960(void* unused, Source_141d13960* const* source)
{
    void* result;
    (*source)->Slot07(&result);
    return result;
}
}   // namespace f4m_141d13960

// @f4 0x141d13990
namespace f4m_141d13990 {
struct Entry_141d13990 {
    void* value;     // 00
    void* unk08[5];
};

struct Table_141d13990 {
    char unk000[0xa68];
    Entry_141d13990 entries[1];  // a68
};

// src: reasoned; the first pointer of 48-byte entry i. Name unknown.
void* FUN_141d13990(const Table_141d13990* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace f4m_141d13990

// @f4 0x141d139b0
namespace f4m_141d139b0 {
struct Entry_141d139b0 {
    void* unk00;     // 00
    void* unk08;     // 08
    void* value;     // 10
    void* unk18[3];
};

struct Table_141d139b0 {
    char unk000[0xa68];
    Entry_141d139b0 entries[1];  // a68
};

// src: reasoned; the third pointer of 48-byte entry i. Name unknown.
void* FUN_141d139b0(const Table_141d139b0* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace f4m_141d139b0

// @f4 0x141d139d0
namespace f4m_141d139d0 {
struct Entry_141d139d0 {
    void* value;          // 00
    char unk08[0x90];
};

struct Table_141d139d0 {
    char unk0000[0x1d60];
    Entry_141d139d0 entries[1];  // 1d60
};

// src: reasoned; the first pointer of 0x98-byte entry i. Name unknown.
void* FUN_141d139d0(const Table_141d139d0* table, unsigned int i)
{
    return table->entries[i].value;
}
}   // namespace f4m_141d139d0

// @f4 0x141d139f0
namespace f4m_141d139f0 {
// src: REASONED copies the observed fields in order.
void CopyQword58To0And60To8(const uint64_t* src, uint64_t* dest) {
    dest[0] = src[11];
    dest[1] = src[12];
}
}   // namespace f4m_141d139f0

// @f4 0x141d13a10
namespace f4m_141d13a10 {
// src: PC_PDB_2019 0x141d13a10

// Private stand-ins until include/ has the renderer types. Member names are descriptive; bytes whose
// meaning is unknown are named by their offset.

// a waitable event: the handle comes first
class BSEventFlag
{
public:
    HANDLE hEvent;
};

class BSD3DResourceCreator
{
public:
    enum EscalationResourceId
    {
        ESCALATE_VERTEX_INDEX = 0,
        ESCALATE_SHADER_RESOURCE = 1
    };

    void EscalatePriorityForResource(const void* apResource, EscalationResourceId aeId);
    void Flush(ID3D11DeviceContext* apContext);
};

class BSDynamicTriShape;

template <class T>
struct BSTAtomicValue
{
    T Value;
};

namespace BSGraphics
{
    void SetDirtyStates(bool abCompute, bool abForce);

    // a vertex, index or raw buffer streamed in by the resource creator
    struct Buffer
    {
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;  // declared volatile in the game's PDB
    };

    // a structured buffer streamed in by the resource creator
    struct StructuredBuffer
    {
        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    // a constant buffer that may still be uploading
    struct ConstantBuffer
    {
        ID3D11Buffer* pBuffer;
        uint64_t unk008;
        BSEventFlag* pRequestEvent;
        unsigned int uiPending;
    };

    class DynamicTriShape
    {
    public:
        uint64_t uiVertexDesc;
        Buffer* pVertexBuffer;
    };

    class DynamicTriShapeDrawData
    {
    public:
        ID3D11Buffer* pBuffer;
        unsigned int uiOffset;
    };

    struct Texture
    {
        ID3D11ShaderResourceView* pShaderResourceView;
uint64_t unk008, unk010, unk018, unk020, unk028, unk030;
uint32_t unk038;
        uint8_t ucSamplerIndex;
    };

    struct SamplerSource
    {
uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040;
        unsigned int uiConstantCount;
    };

    struct RendererShadowState
    {
        unsigned int uiStateUpdateFlags;
uint32_t unk004;
uint64_t unk008;
uint32_t unk010;
        unsigned int uiVertexShaderState;
        unsigned int uiPixelShaderState;
uint32_t unk01c;
uint64_t unk020;
uint8_t unk028, unk029;
        bool bIndexedDraw;
uint8_t unk02b;
uint32_t unk02c;
uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0;
        int iDepthStencilMode;
        int iDepthStencilState;
        unsigned int unk0b0;
        unsigned int uiStencilRef;
        int iRasterCullMode;
        int iRasterState;
        int iRasterFillMode;
        int iRasterDepthBias;
        unsigned int uiBlendState;
uint32_t unk0cc;
uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148;
uint64_t unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
uint64_t unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8;
uint64_t unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208;
uint64_t unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248;
uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
uint64_t unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
uint64_t unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348;
uint64_t unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388;
uint64_t unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
uint64_t unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408;
uint64_t unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448;
uint64_t unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488;
uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8;
uint64_t unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508;
uint64_t unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548;
uint64_t unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588;
uint64_t unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608;
uint64_t unk610, unk618;
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
uint64_t unk650, unk658, unk660, unk668, unk670, unk678;
        uint64_t uiVertexDesc;
        SamplerSource* pSamplerSource;
uint64_t unk690, unk698, unk6a0;
        unsigned int uiTopology;
        unsigned int unk6ac;
    };

    struct Context
    {
        uint64_t unk000;
        ID3D11Buffer* pConstantBufferPool[540];
        ID3D11Buffer* pPixelConstantBuffer;
uint64_t unk10f0, unk10f8, unk1100, unk1108, unk1110, unk1118, unk1120, unk1128;
uint64_t unk1130, unk1138, unk1140, unk1148, unk1150, unk1158, unk1160, unk1168;
uint64_t unk1170, unk1178, unk1180, unk1188, unk1190, unk1198, unk11a0, unk11a8;
uint64_t unk11b0, unk11b8, unk11c0, unk11c8, unk11d0, unk11d8;
        ID3D11Buffer* pVertexConstantBufferPool[302];
        ID3D11Buffer* pCurrentPixelConstantBuffer;
uint64_t unk1b58, unk1b60, unk1b68;
        RendererShadowState ShadowState;
uint64_t unk2220, unk2228, unk2230, unk2238, unk2240, unk2248, unk2250, unk2258;
uint64_t unk2260, unk2268, unk2270, unk2278, unk2280, unk2288, unk2290, unk2298;
uint64_t unk22a0, unk22a8, unk22b0, unk22b8, unk22c0, unk22c8, unk22d0, unk22d8;
uint64_t unk22e0, unk22e8, unk22f0, unk22f8, unk2300, unk2308, unk2310, unk2318;
uint64_t unk2320, unk2328, unk2330, unk2338, unk2340, unk2348, unk2350, unk2358;
uint64_t unk2360, unk2368, unk2370, unk2378, unk2380, unk2388, unk2390, unk2398;
uint64_t unk23a0, unk23a8, unk23b0, unk23b8, unk23c0, unk23c8, unk23d0, unk23d8;
uint64_t unk23e0, unk23e8, unk23f0, unk23f8, unk2400, unk2408, unk2410, unk2418;
uint64_t unk2420, unk2428, unk2430, unk2438, unk2440, unk2448, unk2450, unk2458;
uint64_t unk2460, unk2468, unk2470, unk2478, unk2480, unk2488, unk2490, unk2498;
uint64_t unk24a0, unk24a8, unk24b0, unk24b8, unk24c0, unk24c8, unk24d0, unk24d8;
uint64_t unk24e0, unk24e8, unk24f0, unk24f8, unk2500, unk2508, unk2510, unk2518;
uint64_t unk2520, unk2528, unk2530, unk2538, unk2540, unk2548, unk2550, unk2558;
uint64_t unk2560, unk2568, unk2570, unk2578, unk2580, unk2588, unk2590, unk2598;
uint64_t unk25a0, unk25a8, unk25b0, unk25b8, unk25c0, unk25c8, unk25d0, unk25d8;
uint64_t unk25e0, unk25e8, unk25f0, unk25f8, unk2600, unk2608, unk2610, unk2618;
uint64_t unk2620, unk2628, unk2630, unk2638, unk2640, unk2648, unk2650, unk2658;
uint64_t unk2660, unk2668, unk2670, unk2678, unk2680, unk2688, unk2690, unk2698;
uint64_t unk26a0, unk26a8, unk26b0, unk26b8, unk26c0, unk26c8, unk26d0, unk26d8;
uint64_t unk26e0, unk26e8, unk26f0, unk26f8, unk2700, unk2708, unk2710, unk2718;
uint64_t unk2720, unk2728, unk2730, unk2738, unk2740, unk2748, unk2750, unk2758;
uint64_t unk2760, unk2768, unk2770, unk2778, unk2780, unk2788, unk2790, unk2798;
uint64_t unk27a0, unk27a8, unk27b0, unk27b8, unk27c0, unk27c8, unk27d0, unk27d8;
uint64_t unk27e0, unk27e8, unk27f0, unk27f8, unk2800, unk2808, unk2810, unk2818;
uint64_t unk2820, unk2828, unk2830, unk2838, unk2840, unk2848, unk2850, unk2858;
uint64_t unk2860, unk2868, unk2870, unk2878, unk2880, unk2888, unk2890, unk2898;
uint64_t unk28a0, unk28a8, unk28b0, unk28b8, unk28c0, unk28c8, unk28d0, unk28d8;
uint64_t unk28e0, unk28e8, unk28f0, unk28f8, unk2900, unk2908, unk2910, unk2918;
uint64_t unk2920, unk2928, unk2930, unk2938, unk2940, unk2948, unk2950, unk2958;
uint64_t unk2960, unk2968, unk2970, unk2978, unk2980, unk2988, unk2990, unk2998;
uint64_t unk29a0, unk29a8, unk29b0, unk29b8, unk29c0, unk29c8, unk29d0, unk29d8;
uint64_t unk29e0, unk29e8, unk29f0, unk29f8, unk2a00, unk2a08, unk2a10, unk2a18;
uint64_t unk2a20, unk2a28, unk2a30, unk2a38, unk2a40, unk2a48, unk2a50, unk2a58;
uint64_t unk2a60, unk2a68, unk2a70, unk2a78, unk2a80, unk2a88, unk2a90, unk2a98;
uint64_t unk2aa0, unk2aa8, unk2ab0, unk2ab8, unk2ac0, unk2ac8, unk2ad0, unk2ad8;
uint64_t unk2ae0, unk2ae8, unk2af0, unk2af8, unk2b00, unk2b08, unk2b10, unk2b18;
uint64_t unk2b20, unk2b28, unk2b30, unk2b38, unk2b40, unk2b48, unk2b50, unk2b58;
uint64_t unk2b60, unk2b68, unk2b70, unk2b78, unk2b80, unk2b88, unk2b90, unk2b98;
uint64_t unk2ba0, unk2ba8, unk2bb0, unk2bb8, unk2bc0, unk2bc8, unk2bd0, unk2bd8;
uint64_t unk2be0, unk2be8, unk2bf0, unk2bf8, unk2c00, unk2c08, unk2c10, unk2c18;
uint64_t unk2c20, unk2c28, unk2c30, unk2c38, unk2c40, unk2c48, unk2c50, unk2c58;
uint64_t unk2c60, unk2c68, unk2c70, unk2c78, unk2c80, unk2c88, unk2c90, unk2c98;
uint64_t unk2ca0, unk2ca8, unk2cb0, unk2cb8, unk2cc0, unk2cc8, unk2cd0, unk2cd8;
uint64_t unk2ce0, unk2ce8, unk2cf0, unk2cf8, unk2d00, unk2d08, unk2d10, unk2d18;
uint64_t unk2d20, unk2d28, unk2d30, unk2d38, unk2d40, unk2d48, unk2d50, unk2d58;
uint64_t unk2d60, unk2d68, unk2d70, unk2d78, unk2d80, unk2d88, unk2d90, unk2d98;
uint64_t unk2da0, unk2da8, unk2db0, unk2db8, unk2dc0, unk2dc8, unk2dd0, unk2dd8;
uint64_t unk2de0, unk2de8, unk2df0, unk2df8, unk2e00, unk2e08, unk2e10, unk2e18;
uint64_t unk2e20, unk2e28, unk2e30, unk2e38, unk2e40, unk2e48, unk2e50, unk2e58;
uint64_t unk2e60, unk2e68, unk2e70;
        ID3D11Buffer* pCurrentVertexConstantBuffer;
        void* pCurrentVertexConstantData;
    };

    struct RendererData
    {
        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
    };

    class Renderer
    {
    public:
        void ProcessCommandBuffer(char** apBuffer);
        void* MapDynamicTriShapeDynamicData(BSDynamicTriShape* apShape, DynamicTriShape* apDynamicTriShape, DynamicTriShapeDrawData& arDrawData, unsigned int auiSize);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)(void);
        RendererData Data;
    };

    extern Renderer gRenderer;

    // one texture slot: the texture and its sampler states
    struct TextureCommand
    {
        unsigned int uiSlot;
        Texture** ppTexture;
        ID3D11SamplerState** ppSamplerStates;
    };

    // one buffer bound as a shader resource
    struct BufferCommand
    {
        union
        {
            StructuredBuffer* pStructuredBuffer;
            Buffer* pBuffer;
        };
        uint8_t ucSlot;
        uint8_t ucStage;
        uint8_t ucView;
    };

    // the state shared by all draws of one command
    struct CommandState
    {
        ID3D11InputLayout* pInputLayout;
        Buffer* pVertexBuffer;
        Buffer* pIndexBuffer;
        ConstantBuffer* pPixelConstants;
        ID3D11BlendState* pBlendState;
        unsigned int uiVertexStride;
    };

    // a command header, followed by constant data, texture commands, buffer commands and the state
    struct Command
    {
        unsigned int uiVertexConstantSize;
        uint8_t ucDrawCount;
        uint8_t ucTextureCount;
        uint8_t ucBufferCount;
        uint8_t ucStencilRef;
        unsigned int uiConstantSize;
        int iRasterState;
        int iDepthStencilState;
        unsigned int uiStartIndex[10];
        unsigned int uiIndexCount[10];
        unsigned int unk064;
        BSDynamicTriShape* pDynamicTriShape;
        Buffer* pIndexBuffer;
        uint64_t unk078;
        uint64_t unk080;
        char Data[1];
    };
}

class BSDynamicTriShape
{
public:
    void UnlockDynamicData();

uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
uint64_t unk140;
    BSGraphics::DynamicTriShape* pDynamicTriShape;
uint64_t unk150, unk158, unk160, unk168;
    unsigned int uiDynamicDataSize;
    unsigned int uiFrameCount;
uint64_t unk178, unk180, unk188, unk190, unk198;
    BSGraphics::DynamicTriShapeDrawData DynamicDrawData;
};

extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;   // this thread's device context
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;   // this thread's renderer context
extern BSGraphics::Context* DAT_1461ddc68;                      // the default renderer context
extern __declspec(thread) uint64_t DAT_146a8cb30;
extern BSGraphics::RendererData* DAT_14609bf80;                 // the renderer data
extern const float DAT_142e36080[4];                         // the blend factor
const void* FUN_141bc3460(BSDynamicTriShape* apShape);                // locks the dynamic data for reading
extern unsigned int DAT_146541f88;                              // the frame counter
extern ID3D11DepthStencilState* DAT_14609bfb0[][39];
extern ID3D11RasterizerState* DAT_14609c8c0[][3][9][2];

namespace BSGraphics
{
    // Q14: stand-in for the inline shadow-state accessor
    inline RendererShadowState* GetRendererShadowState()
    {
        Context* pcontext = DAT_146a8cb20;
        return pcontext ? &pcontext->ShadowState : &DAT_1461ddc68->ShadowState;
    }

    void WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext);
    void WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest);
}

// @f4-second-body 0x141d09810
void BSGraphics::WaitBufferUntilReady(Buffer* apBuffer, ID3D11DeviceContext* apContext)
{
    if (apBuffer)
    {
        if (apBuffer->PendingRequests.Value > 0)
            DAT_14609bf80->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_VERTEX_INDEX);
        while (apBuffer->PendingCopy)
            DAT_14609bf80->D3DResourceCreator->Flush(apContext);
        if (apBuffer->PendingRequests.Value > 0)
            WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
    }
}

// @f4-second-body 0x141d098d0
void BSGraphics::WaitStructuredBufferUntilReady(StructuredBuffer* apBuffer, bool aShouldEscalateRequest)
{
    if (aShouldEscalateRequest && apBuffer->PendingRequests.Value > 0)
        DAT_14609bf80->D3DResourceCreator->EscalatePriorityForResource(apBuffer, BSD3DResourceCreator::ESCALATE_SHADER_RESOURCE);
    if (apBuffer && apBuffer->PendingRequests.Value > 0)
        WaitForSingleObjectEx(apBuffer->pRequestEventToWait->hEvent, INFINITE, FALSE);
}

void BSGraphics::Renderer::ProcessCommandBuffer(char** apBuffer)
{
    RendererShadowState* pstate = GetRendererShadowState();
    pstate->uiStateUpdateFlags &= ~0x20u;
    SetDirtyStates(false, false);
    if (pstate->uiTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
    {
        pstate->uiTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        DAT_146a8cb18->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }

    ID3D11Buffer* pbconstants = 0;
    Context* pcontext = DAT_146a8cb20;
    unsigned int uiConstantCount = pstate->pSamplerSource->uiConstantCount;
    if (uiConstantCount)
    {
        pcontext->pCurrentVertexConstantBuffer = pcontext->pVertexConstantBufferPool[uiConstantCount];
    }
    else
    {
        pcontext->pCurrentVertexConstantBuffer = 0;
        pcontext->pCurrentVertexConstantData = &DAT_146a8cb30;
    }
    ID3D11Buffer* pvconstants = pcontext->pCurrentVertexConstantBuffer;

    Command* pcommand = (Command*)*apBuffer;
    if (pcommand->uiConstantSize)
    {
        pbconstants = DAT_146a8cb20->pPixelConstantBuffer;
        DAT_146a8cb18->VSSetConstantBuffers(10, 1, &pbconstants);
    }
    DAT_146a8cb18->VSSetConstantBuffers(2, 1, &pvconstants);
    pstate->pVertexConstantBuffer[2] = pvconstants;

    D3D11_MAPPED_SUBRESOURCE mappedData;
    ID3D11SamplerState* plastsampler[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    ID3D11InputLayout* plastlayout = 0;
    ID3D11BlendState* plastblend = 0;
    int iDepthStencilState = pstate->iDepthStencilState;
    int iRasterState = pstate->iRasterState;
    unsigned int uiStencilRef = pstate->uiStencilRef;

    do
    {
        ++apBuffer;
        _mm_prefetch(*apBuffer, _MM_HINT_T0);

        int iCommandRasterState = pcommand->iRasterState;
        unsigned int uiDrawCount = pcommand->ucDrawCount;
        unsigned int uiVertexConstantSize = pcommand->uiVertexConstantSize;
        unsigned int uiTextureCount = pcommand->ucTextureCount;
        unsigned int uiBufferCount = pcommand->ucBufferCount;
        unsigned int uiCommandStencilRef = pcommand->ucStencilRef;
        int iCommandDepthStencilState = pcommand->iDepthStencilState;
        BSDynamicTriShape* pdynamic = pcommand->pDynamicTriShape;

        if (uiDrawCount)
        {
            bool bdraw = false;
            for (unsigned int i = 0; i < uiDrawCount && !bdraw; ++i)
            {
                if (pcommand->uiIndexCount[i] > 0)
                    bdraw = true;
            }
            if (bdraw)
        {
            unsigned int uiConstantSize = pcommand->uiConstantSize;
            char* pconstants = pcommand->Data;
            char* pvertexconstants = pconstants + uiConstantSize;
            // The texture commands are only read here; the device calls below never write the command stream.
            TextureCommand* __restrict ptexture = (TextureCommand*)(pvertexconstants + uiVertexConstantSize);
            BufferCommand* pbuffercommand = (BufferCommand*)(ptexture + uiTextureCount);
            CommandState* pcommandstate = (CommandState*)(pbuffercommand + uiBufferCount);

            if (pbconstants)
            {
                {
                    Context* pcurrent = DAT_146a8cb20;
                    pcurrent->pCurrentPixelConstantBuffer = pcurrent->pConstantBufferPool[uiConstantSize >> 5];
                    D3D11_MAPPED_SUBRESOURCE mappedPixel;
                    DAT_146a8cb18->Map(pcurrent->pCurrentPixelConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedPixel);
                    memcpy_s(mappedPixel.pData, uiConstantSize >> 1, pconstants + (uiConstantSize >> 1), uiConstantSize >> 1);
                    if (pcurrent->pCurrentPixelConstantBuffer)
                        DAT_146a8cb18->Unmap(pcurrent->pCurrentPixelConstantBuffer, 0);
                    DAT_146a8cb18->VSSetConstantBuffers(9, 1, &pcurrent->pCurrentPixelConstantBuffer);
                }
                DAT_146a8cb18->Map(pbconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pconstants, uiConstantSize >> 1);
                DAT_146a8cb18->Unmap(pbconstants, 0);
            }

            if (pvconstants)
            {
                DAT_146a8cb18->Map(pvconstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
                memcpy(mappedData.pData, pvertexconstants, uiVertexConstantSize);
                DAT_146a8cb18->Unmap(pvconstants, 0);
            }

            ConstantBuffer* ppixelconstants = pcommandstate->pPixelConstants;
            if (ppixelconstants)
            {
                if (ppixelconstants->uiPending > 0)
                    WaitForSingleObjectEx(ppixelconstants->pRequestEvent->hEvent, INFINITE, FALSE);
                DAT_146a8cb18->PSSetConstantBuffers(2, 1, &ppixelconstants->pBuffer);
            }

            for (; ptexture != (TextureCommand*)pbuffercommand; ++ptexture)
            {
                DAT_146a8cb18->PSSetShaderResources(ptexture->uiSlot, 1, &(*ptexture->ppTexture)->pShaderResourceView);
                ID3D11SamplerState* pss = ptexture->ppSamplerStates[(*ptexture->ppTexture)->ucSamplerIndex];
                if (plastsampler[ptexture->uiSlot] != pss)
                {
                    plastsampler[ptexture->uiSlot] = pss;
                    DAT_146a8cb18->PSSetSamplers(ptexture->uiSlot, 1, &pss);
                }
            }

            for (; pbuffercommand != (BufferCommand*)pcommandstate; ++pbuffercommand)
            {
                ID3D11ShaderResourceView** ppview = 0;
                switch (pbuffercommand->ucView)
                {
                case 0:
                {
                    StructuredBuffer* pbuffer = pbuffercommand->pStructuredBuffer;
                    WaitStructuredBufferUntilReady(pbuffer, true);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                case 1:
                {
                    Buffer* pbuffer = pbuffercommand->pBuffer;
                    WaitBufferUntilReady(pbuffercommand->pBuffer, DAT_146a8cb18);
                    ppview = &pbuffer->pShaderResource;
                    break;
                }
                }
                switch (pbuffercommand->ucStage)
                {
                case 0:
                    DAT_146a8cb18->VSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                case 1:
                    DAT_146a8cb18->PSSetShaderResources(pbuffercommand->ucSlot, 1, ppview);
                    break;
                }
            }

            ID3D11BlendState* pblend = pcommandstate->pBlendState;
            if (pblend != plastblend)
            {
                DAT_146a8cb18->OMSetBlendState(pblend, DAT_142e36080, 0xFFFFFFFF);
                plastblend = pblend;
            }

            if (iCommandRasterState != iRasterState)
            {
                iRasterState = iCommandRasterState;
                DAT_146a8cb18->RSSetState(DAT_14609c8c0[pstate->iRasterCullMode][iCommandRasterState][pstate->iRasterFillMode][pstate->iRasterDepthBias]);
            }

            if (iCommandDepthStencilState != iDepthStencilState || uiCommandStencilRef != uiStencilRef)
            {
                iDepthStencilState = iCommandDepthStencilState;
                uiStencilRef = uiCommandStencilRef;
                DAT_146a8cb18->OMSetDepthStencilState(DAT_14609bfb0[pstate->iDepthStencilMode][iCommandDepthStencilState], uiCommandStencilRef);
            }

            if (pdynamic)
            {
                pdynamic->uiFrameCount = DAT_146541f88;
                DynamicTriShape* pshape = pdynamic->pDynamicTriShape;
                DynamicTriShapeDrawData& rdrawdata = pdynamic->DynamicDrawData;
                void* pmapped = gRenderer.MapDynamicTriShapeDynamicData(pdynamic, pshape, rdrawdata, 0);
                unsigned int uiSize = pdynamic->uiDynamicDataSize;
                memcpy_s(pmapped, uiSize, FUN_141bc3460(pdynamic), uiSize);
                pdynamic->UnlockDynamicData();
                ID3D11Buffer* pdynamicbuffer = rdrawdata.pBuffer;
                DAT_146a8cb18->Unmap(pdynamicbuffer, 0);

                unsigned int uioffsetA[2];
                unsigned int uistride[2];
                ID3D11Buffer* pbuffers[2];
                uistride[0] = (unsigned int)(pshape->uiVertexDesc << 2) & 0x3C;
                uistride[1] = (unsigned int)(pshape->uiVertexDesc >> 2) & 0x3C;
                uioffsetA[0] = pshape->pVertexBuffer->DataOffset;
                uioffsetA[1] = rdrawdata.uiOffset;
                WaitBufferUntilReady(pshape->pVertexBuffer, DAT_146a8cb18);
                pbuffers[0] = pshape->pVertexBuffer->pBuffer;
                pbuffers[1] = pdynamicbuffer;
                DAT_146a8cb18->IASetVertexBuffers(0, 2, pbuffers, uistride, uioffsetA);
            }
            else if (pstate->bIndexedDraw)
            {
                Buffer* pvertexbuffer = pcommandstate->pVertexBuffer;
                WaitBufferUntilReady(pvertexbuffer, DAT_146a8cb18);
                DAT_146a8cb18->IASetVertexBuffers(0, 1, &pvertexbuffer->pBuffer, &pcommandstate->uiVertexStride, &pvertexbuffer->DataOffset);
            }
            else
            {
                DAT_146a8cb18->IASetVertexBuffers(0, 0, 0, 0, 0);
            }

            if (pstate->bIndexedDraw)
            {
                ID3D11InputLayout* playout = pcommandstate->pInputLayout;
                if (playout != plastlayout)
                {
                    plastlayout = playout;
                    DAT_146a8cb18->IASetInputLayout(playout);
                }
                Buffer* pindexbuffer = pcommand->pIndexBuffer;
                if (pindexbuffer)
                {
                    DAT_146a8cb18->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                else
                {
                    pindexbuffer = pcommandstate->pIndexBuffer;
                    WaitBufferUntilReady(pindexbuffer, DAT_146a8cb18);
                    DAT_146a8cb18->IASetIndexBuffer(pindexbuffer->pBuffer, DXGI_FORMAT_R16_UINT, pindexbuffer->DataOffset);
                }
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        DAT_146a8cb18->DrawIndexed(pcommand->uiIndexCount[i], pcommand->uiStartIndex[i], 0);
                }
            }
            else
            {
                plastlayout = 0;
                DAT_146a8cb18->IASetIndexBuffer(0, DXGI_FORMAT_UNKNOWN, 0);
                DAT_146a8cb18->IASetInputLayout(0);
                for (unsigned int i = 0; i < pcommand->ucDrawCount; ++i)
                {
                    if (pcommand->uiIndexCount[i])
                        DAT_146a8cb18->Draw(pcommand->uiIndexCount[i], 0);
                }
            }
        }

        }
        pcommand = (Command*)*apBuffer;
    } while (pcommand);

    pstate->uiVertexShaderState = 0xFFFF;
    pstate->uiPixelShaderState = 0xFFFF;
    pstate->uiVertexDesc = 0xFFFFFFFFFFFFFFFFull;
    pstate->pPixelConstantBuffer[2] = 0;
    pstate->uiStateUpdateFlags |= 0x10;
    pstate->iRasterState = iRasterState;
    pstate->iDepthStencilState = iDepthStencilState;
    pstate->uiBlendState = 0;
    pstate->uiStencilRef = uiStencilRef;
}
}   // namespace f4m_141d13a10
