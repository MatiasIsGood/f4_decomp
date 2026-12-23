// src/f4staging/f4blk_141d10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <d3d11.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141d16400
namespace f4m_141d16400 {
namespace BSGraphics
{
	// Per-thread render context. Real class name from the symbol map (Context::Context at 0x141d09960, which
	// zeroes uiCurrentBuffer and uiCurrentOffset with one qword store). Only the fields this function uses.
	struct Context
	{
		char                 unknown[0x2D90];   // a qword at 0, two RendererShadowState at 0x1B70 and 0x2480 (see ctor); not used here
		ID3D11Buffer*        pBuffers[8];
		ID3D11Query*         pQueries[8];
		unsigned int         uiQueryDone[8];
		unsigned int         uiCurrentBuffer;
		unsigned int         uiCurrentOffset;
	};
}

extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;

namespace BSGraphics
{
	// src: PC_PDB_2019 0x141d16400
	void* AllocateAndMapDynamicVertexBuffer(ID3D11DeviceContext* apContext, unsigned int aSize, unsigned int& aOutOffset, unsigned int& aOutBufferIndex)
	{
		unsigned int uiOffset = DAT_146a8cb20->uiCurrentOffset;
		unsigned int uiIndex = DAT_146a8cb20->uiCurrentBuffer;
		unsigned int uiEnd = uiOffset + aSize;

		if (uiEnd > 0x100000) {
			uiOffset = 0;
			uiEnd = aSize;
			DAT_146a8cb20->uiQueryDone[uiIndex] = 0;
			apContext->End(DAT_146a8cb20->pQueries[uiIndex]);
			uiIndex++;
			if (uiIndex >= 8)
				uiIndex = 0;
		}

		unsigned int* pQueryDone = &DAT_146a8cb20->uiQueryDone[uiIndex];
		if (!*pQueryDone) {
			ID3D11Query* pQuery = DAT_146a8cb20->pQueries[uiIndex];
			unsigned int uiFlags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
			HRESULT hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			while (FAILED(hr) || !*pQueryDone) {
				Sleep(1);
				uiFlags = 0;
				hr = apContext->GetData(pQuery, pQueryDone, sizeof(unsigned int), uiFlags);
			}
		}
		D3D11_MAPPED_SUBRESOURCE mappedData;
		apContext->Map(DAT_146a8cb20->pBuffers[uiIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedData);
		DAT_146a8cb20->uiCurrentBuffer = uiIndex;
		aOutOffset = uiOffset;
		aOutBufferIndex = uiIndex;
		DAT_146a8cb20->uiCurrentOffset = uiEnd;
		return (char*)mappedData.pData + uiOffset;
	}
}
}   // namespace f4m_141d16400

// @f4 0x141d16570
namespace f4m_141d16570 {
struct ID3D11Query;

struct D3D11_QUERY_DESC { uint32_t Query; uint32_t MiscFlags; };

struct ID3D11Device
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual long CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery);    // 0xc0
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
struct PtrMultiProdCons { T* Next(); };
}

extern BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> DAT_1461dff00;
extern ID3D11Device* DAT_14609bf88;

inline ID3D11Device& GetDevice() { return *DAT_14609bf88; }

namespace BSGraphics {
// src: PC_PDB_2019 0x141d16570
ID3D11Query* AllocateEventQuery()
{
    ID3D11Query* presult = DAT_1461dff00.Next();
    if (!presult)
    {
        D3D11_QUERY_DESC queryDesc = {};
        GetDevice().CreateQuery(&queryDesc, &presult);
    }
    return presult;
}
}
}   // namespace f4m_141d16570

// @f4 0x141d165c0
namespace f4m_141d165c0 {
extern "C" uint8_t FUN_141d21070(void* self, void* arg);
extern "C" void* DAT_1461dff00;

extern "C" void FUN_141d165c0(void* self)
{
    if (FUN_141d21070(&DAT_1461dff00, self) == 0) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Func)(void*);
        Func fn = reinterpret_cast<Func>(vtable[2]);
        fn(self);
    }
}
}   // namespace f4m_141d165c0

// @f4 0x141d16600
namespace f4m_141d16600 {
extern "C" ID3D11Device* DAT_14609bf88;
struct EventQueryQueue {
    ID3D11Query* entries[256];
    volatile long start;
    char padding0[124];
    volatile long fetched;
    char padding1[124];
    volatile long published;
    char padding2[124];
    volatile long allocated;
};
extern "C" EventQueryQueue DAT_1461dff00;  // EventQueryPool

namespace BSGraphics {
    static inline void AddEventQuery(ID3D11Query* query)
    {
        unsigned int ticket = DAT_1461dff00.allocated;
        for (;;) {
            const unsigned int next = ticket + 1;
            if (((next ^ DAT_1461dff00.fetched) & 255u) == 0) {
                Sleep(0);
            } else if (_InterlockedCompareExchange(&DAT_1461dff00.allocated, next, ticket) == ticket) {
                break;
            }
            ticket = DAT_1461dff00.allocated;
        }
        DAT_1461dff00.entries[ticket & 255u] = query;

        unsigned int ready = DAT_1461dff00.published;
        while (DAT_1461dff00.entries[ready & 255u] && DAT_1461dff00.published != DAT_1461dff00.allocated &&
               _InterlockedCompareExchange(&DAT_1461dff00.published, ready + 1, ready) == ready) {
            ready = DAT_1461dff00.published;
        }
    }

    // src: PC_PDB_2019 0x141d16600
    void InitEventQueries()
    {
        for (size_t i = 0; i < 128; ++i) {
            D3D11_QUERY_DESC queryDesc = { D3D11_QUERY_EVENT, 0 };
            ID3D11Query* pquery = 0;
            DAT_14609bf88->CreateQuery(&queryDesc, &pquery);
            AddEventQuery(pquery);
        }
    }
}
}   // namespace f4m_141d16600

// @f4 0x141d166e0
namespace f4m_141d166e0 {
namespace BSTLocklessQueue {
template <class T, unsigned Capacity, unsigned Flags> class PtrMultiProdCons {
public:
    T* Next();
    T* Pop();

    __declspec(align(128)) T* slots[Capacity];
    __declspec(align(128)) volatile long readClaim;
    __declspec(align(128)) volatile long readCommit;
    __declspec(align(128)) volatile long writeCommit;
};
}

typedef BSTLocklessQueue::PtrMultiProdCons<ID3D11Query, 256, 0> EventQueryQueue;
extern "C" EventQueryQueue DAT_1461dff00;

template <class T, unsigned Capacity, unsigned Flags>
inline T* BSTLocklessQueue::PtrMultiProdCons<T, Capacity, Flags>::Pop()
{
    long claim = readClaim;
    while (claim != writeCommit) {
        const long nextClaim = static_cast<long>(static_cast<unsigned long>(claim) + 1);
        if (_InterlockedCompareExchange(&readClaim, nextClaim, claim) == claim) {
            const size_t slot = static_cast<size_t>(claim) & (Capacity - 1);
            T* query = slots[slot];
            slots[slot] = nullptr;

            long commit = readCommit;
            while (!slots[static_cast<size_t>(readCommit) & (Capacity - 1)] &&
                   readCommit != readClaim &&
                   _InterlockedCompareExchange(
                       &readCommit, static_cast<long>(static_cast<unsigned long>(commit) + 1), commit) == commit)
                commit = readCommit;
            return query;
        }
        claim = readClaim;
    }
    return nullptr;
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d166e0
void ShutdownEventQueries()
{
    EventQueryQueue& queries = DAT_1461dff00;
    for (ID3D11Query* query = queries.Next(); query; query = queries.Pop())
        query->Release();
}
}
}   // namespace f4m_141d166e0

// @f4 0x141d167e0
namespace f4m_141d167e0 {
namespace BSGraphics
{
    // Texture/render-target format; values follow DXGI_FORMAT.
    enum Format
    {
        FORMAT_UNKNOWN = 0
    };

    unsigned int GetFormatBPP(Format aeFormat);
}

// src: PC_PDB_2019 0x141d167e0
unsigned int BSGraphics::GetFormatBPP(BSGraphics::Format aeFormat)
{
    unsigned int uiBPP = 0;
    switch (aeFormat)
    {
    case 1:
    case 2:
    case 3:
    case 4:
        uiBPP = 128;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        uiBPP = 96;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        uiBPP = 64;
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
        uiBPP = 32;
        break;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
        uiBPP = 16;
        break;
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
        uiBPP = 8;
        break;
    }
    return uiBPP;
}
}   // namespace f4m_141d167e0

// @f4 0x141d168a0
namespace f4m_141d168a0 {
// src: PC_PDB_2019 (MemoryManager, reduced)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
    }

    static char DAT_1438cc980;            // the singleton's storage (cbuffer)
    static unsigned int DAT_1438cce00;    // its init fence

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern char* DAT_14609dbd0;           // the preallocated microcode buffer
extern unsigned int DAT_146505700;    // uiOffset: bytes handed out so far

namespace BSGraphics
{
    void* AllocateUCodeBuffer(unsigned int auiSize);

    // src: PC_PDB_2019 0x141d168a0
    // Hands out microcode space from the preallocated buffer, or from the heap once the buffer is used up.
    void* AllocateUCodeBuffer(unsigned int auiSize)
    {
        void* pResult;
        if (DAT_146505700 + auiSize < 0x408800)
            pResult = DAT_14609dbd0 + DAT_146505700;
        else
            pResult = MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
        DAT_146505700 += auiSize;
        return pResult;
    }
}
}   // namespace f4m_141d168a0

// @f4 0x141d16920
namespace f4m_141d16920 {
namespace BSGraphics
{
    // src: PC_PDB_2019 enum BSGraphics::SetRenderTargetMode (enumerator names reasoned from their use here)
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_CLEAR_DEPTH = 1,
        SRTM_CLEAR_STENCIL = 2,
        SRTM_RESTORE = 3,
        SRTM_NO_CLEAR = 4,
        SRTM_FORCE_COPY_RESTORE = 5,
    };

    // src: PC_PDB_2019 struct BSGraphics::RendererShadowState (2320 bytes; gaps for the members not used here)
    struct RendererShadowState
    {
        int uiDirty;                                              // 0x000
        int uiVSTextureDirty;                                     // 0x004
        int uiVSTextureStateDirty;                                // 0x008
        int uiDSTextureDirty;                                     // 0x00c
        int uiDSTextureStateDirty;                                // 0x010
        int uiPSTextureDirty;                                     // 0x014
        int uiPSTextureStateDirty;                                // 0x018
        int uiCSTextureDirty;                                     // 0x01c
        int uiCSTextureStateDirty;                                // 0x020
        int uiCSUAVDirty;                                         // 0x024
        bool bReadOnlyDepth;                                      // 0x028
        bool bReadOnlyStencil;                                    // 0x029
        bool UsesVertexIndexBuffer;                               // 0x02a
        int iRenderTargets[8];                                    // 0x02c
        int iDepthStencil;                                        // 0x04c
        int iDepthStencilSlice;                                   // 0x050
        int iCubeMapRenderTarget;                                 // 0x054
        int iCubeMapRenderTargetView;                             // 0x058
        SetRenderTargetMode eSetRenderTargetMode[8];              // 0x05c
        SetRenderTargetMode eSetDepthStencilMode;                 // 0x07c
        SetRenderTargetMode eSetCubeMapRenderTargetMode;          // 0x080
        unsigned char ucUnknown084[0x8e0 - 0x84];                 // 0x084: viewport, depth, raster, blend and texture states
        float ClearColor[4];                                      // 0x8e0
        float PreviousClearColor[4];                              // 0x8f0
        unsigned char ClearStencil;                               // 0x900
        unsigned char ucUnknown901[0x910 - 0x901];                // 0x901: the members after the clear values
    };

    // src: reasoned layout (the per-thread renderer context: its shadow state and the state saved for a restore)
    struct RendererContext
    {
        unsigned char ucUnknown0000[0x1b70];                      // 0x0000: constant buffers and the rest of the context
        RendererShadowState kShadowState;                         // 0x1b70
        RendererShadowState kSavedShadowState;                    // 0x2480
    };

    // src: reasoned layout (render target views by target index, from the access offsets)
    struct RenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11Texture2D* pTextureCopy;                            // 0x08
        ID3D11RenderTargetView* pRTV;                             // 0x10
        ID3D11ShaderResourceView* pSRV;                           // 0x18
        ID3D11ShaderResourceView* pSRVCopy;                       // 0x20
        ID3D11UnorderedAccessView* pUAV;                          // 0x28
    };

    // src: reasoned layout (one depth view per slice for each read-only combination)
    struct DepthStencilData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11DepthStencilView* pViews[4];                        // 0x08
        ID3D11DepthStencilView* pReadOnlyDepthViews[4];           // 0x28
        ID3D11DepthStencilView* pReadOnlyStencilViews[4];         // 0x48
        ID3D11DepthStencilView* pReadOnlyViews[4];                // 0x68
        ID3D11ShaderResourceView* pDepthSRV;                      // 0x88
        ID3D11ShaderResourceView* pStencilSRV;                    // 0x90
    };

    // src: reasoned layout (one render target view per cube face)
    struct CubeMapRenderTargetData
    {
        ID3D11Texture2D* pTexture;                                // 0x00
        ID3D11RenderTargetView* pCubeSideRTV[6];                  // 0x08
        ID3D11ShaderResourceView* pSRV;                           // 0x38
    };

    // src: reasoned layout (the renderer's target tables, from the access offsets)
    struct RendererData
    {
        unsigned char ucUnknown000[0xa58];                        // 0x000: device, swap chains, windows
        RenderTargetData pRenderTargets[101];                     // 0xa58
        DepthStencilData pDepthStencils[13];                      // 0x1ee8
        CubeMapRenderTargetData pCubeMapRenderTargets[2];         // 0x26b0
    };

    void SetDirtyRenderTargets();
}

extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern BSGraphics::RendererContext* DAT_1461ddc68;
extern BSGraphics::RendererData* DAT_14609bf80;
extern bool DAT_14609c8bc;

// src: PC_PDB_2019 0x141d16920
void BSGraphics::SetDirtyRenderTargets()
{
    RendererShadowState& kState = DAT_146a8cb20 ? DAT_146a8cb20->kShadowState : DAT_1461ddc68->kShadowState;
    if (kState.uiDirty & 1)
    {
        ID3D11RenderTargetView* prt[8];
        unsigned int uiCount;
        if (kState.iCubeMapRenderTarget != -1)
        {
            uiCount = 1;
            prt[0] = DAT_14609bf80->pCubeMapRenderTargets[kState.iCubeMapRenderTarget].pCubeSideRTV[kState.iCubeMapRenderTargetView];
            if (kState.eSetCubeMapRenderTargetMode == SRTM_CLEAR)
            {
                DAT_146a8cb18->ClearRenderTargetView(prt[0], kState.ClearColor);
                kState.eSetCubeMapRenderTargetMode = SRTM_RESTORE;
            }
        }
        else
        {
            for (uiCount = 0; uiCount < 8 && kState.iRenderTargets[uiCount] != -1; ++uiCount)
            {
                prt[uiCount] = DAT_14609bf80->pRenderTargets[kState.iRenderTargets[uiCount]].pRTV;
                if (kState.eSetRenderTargetMode[uiCount] == SRTM_CLEAR)
                {
                    DAT_146a8cb18->ClearRenderTargetView(prt[uiCount], kState.ClearColor);
                    kState.eSetRenderTargetMode[uiCount] = SRTM_RESTORE;
                }
            }
        }

        if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
        {
            kState.bReadOnlyDepth = false;
            kState.bReadOnlyStencil = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
        {
            kState.bReadOnlyDepth = false;
        }
        else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
        {
            kState.bReadOnlyStencil = false;
        }
        ID3D11DepthStencilView** ppDepthViews;
        if (kState.bReadOnlyDepth && kState.bReadOnlyStencil)
            ppDepthViews = DAT_14609bf80->pDepthStencils[kState.iDepthStencil].pReadOnlyViews;
        else if (kState.bReadOnlyDepth)
            ppDepthViews = DAT_14609bf80->pDepthStencils[kState.iDepthStencil].pReadOnlyDepthViews;
        else if (kState.bReadOnlyStencil)
            ppDepthViews = DAT_14609bf80->pDepthStencils[kState.iDepthStencil].pReadOnlyStencilViews;
        else
            ppDepthViews = DAT_14609bf80->pDepthStencils[kState.iDepthStencil].pViews;

        const int iSlice = kState.iDepthStencilSlice;
        if (ppDepthViews[iSlice])
        {
            unsigned int uiClearFlags = 0;
            if (kState.eSetDepthStencilMode == SRTM_CLEAR || kState.eSetDepthStencilMode == SRTM_FORCE_COPY_RESTORE)
                uiClearFlags = D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_STENCIL)
                uiClearFlags = D3D11_CLEAR_STENCIL;
            else if (kState.eSetDepthStencilMode == SRTM_CLEAR_DEPTH)
                uiClearFlags = D3D11_CLEAR_DEPTH;
            if (uiClearFlags)
            {
                DAT_146a8cb18->ClearDepthStencilView(ppDepthViews[iSlice], uiClearFlags, 1.0f, 0);
                kState.eSetDepthStencilMode = SRTM_RESTORE;
            }
        }
        if (uiCount)
        {
            DAT_146a8cb18->OMSetRenderTargets(uiCount, prt, ppDepthViews[iSlice]);
        }
        else
        {
            ID3D11RenderTargetView* pnullView = 0;
            DAT_146a8cb18->OMSetRenderTargets(1, &pnullView, ppDepthViews[iSlice]);
        }
        if (DAT_14609c8bc)
        {
            RendererShadowState& kSaved = DAT_146a8cb20 ? DAT_146a8cb20->kSavedShadowState : DAT_1461ddc68->kSavedShadowState;
            kSaved.bReadOnlyDepth = kState.bReadOnlyDepth;
            memcpy_s(kSaved.iRenderTargets, sizeof(kSaved.iRenderTargets), kState.iRenderTargets, sizeof(kState.iRenderTargets));
            kSaved.iDepthStencil = kState.iDepthStencil;
            kSaved.iDepthStencilSlice = kState.iDepthStencilSlice;
            kSaved.iCubeMapRenderTarget = kState.iCubeMapRenderTarget;
            kSaved.iCubeMapRenderTargetView = kState.iCubeMapRenderTargetView;
            memcpy_s(kSaved.eSetRenderTargetMode, sizeof(kSaved.eSetRenderTargetMode), kState.eSetRenderTargetMode,
                     sizeof(kState.eSetRenderTargetMode));
            kSaved.eSetDepthStencilMode = kState.eSetDepthStencilMode;
            kSaved.eSetCubeMapRenderTargetMode = kState.eSetCubeMapRenderTargetMode;
        }
    }
}
}   // namespace f4m_141d16920

// @f4 0x141d16c00
namespace f4m_141d16c00 {
// Flushes the dirty parts of the cached render state to the device context.

struct Viewport
{
    float x, y, w, h, minZ, maxZ;
};

class DeviceContext
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void PSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x40
    virtual void v09();
    virtual void PSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x50
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void IASetInputLayout(void* layout); // 0x88
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void IASetPrimitiveTopology(uint32_t topology); // 0xc0
    virtual void VSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0xc8
    virtual void VSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0xd0
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void OMSetBlendState(void* state, const float* factor, uint32_t mask); // 0x118
    virtual void OMSetDepthStencilState(void* state, uint32_t ref); // 0x120
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(void* state); // 0x158
    virtual void RSSetViewports(uint32_t count, const Viewport* viewports); // 0x160
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void DSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x1f8
    virtual void v64();
    virtual void DSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x208
    virtual void v66();
    virtual void CSSetShaderResources(uint32_t start, uint32_t count, void* const* views); // 0x218
    virtual void CSSetUnorderedAccessViews(uint32_t start, uint32_t count, void* const* views, const uint32_t* counts); // 0x220
    virtual void v69();
    virtual void CSSetSamplers(uint32_t start, uint32_t count, void* const* samplers); // 0x230
};

struct VertexShader
{
    uint8_t  pad00[0x60];
    uint64_t inputMask; // 0x60
};

struct RenderState
{
    uint32_t      dirty;            // 0x000
    uint32_t      vsViewDirty;      // 0x004
    uint32_t      vsSamplerDirty;   // 0x008
    uint32_t      dsViewDirty;      // 0x00c
    uint32_t      dsSamplerDirty;   // 0x010
    uint32_t      psViewDirty;      // 0x014
    uint32_t      psSamplerDirty;   // 0x018
    uint32_t      csViewDirty;      // 0x01c
    uint32_t      csSamplerDirty;   // 0x020
    uint32_t      csAccessDirty;    // 0x024
    uint8_t       pad028[2];
    uint8_t       useLayout;        // 0x02a
    uint8_t       pad02b[0x65];
    Viewport      viewport;         // 0x090
    int32_t       depthMode;        // 0x0a8
    int32_t       stencilMode;      // 0x0ac
    int32_t       depthOverride;    // 0x0b0
    uint32_t      stencilRef;       // 0x0b4
    int32_t       fillMode;         // 0x0b8
    int32_t       cullMode;         // 0x0bc
    int32_t       depthBias;        // 0x0c0
    int32_t       scissor;          // 0x0c4
    int32_t       blendMode;        // 0x0c8
    int32_t       blendAlpha;       // 0x0cc
    int32_t       blendWrite;       // 0x0d0
    uint8_t       blendFlag;        // 0x0d4
    uint32_t      blendExtra;       // 0x0d8
    int32_t       vsAddress[16];    // 0x0dc
    int32_t       vsFilter[16];     // 0x11c
    void*         vsViews[16];      // 0x160
    uint32_t      vsLevel[16];      // 0x1e0
    int32_t       dsAddress[16];    // 0x220
    int32_t       dsFilter[16];     // 0x260
    void*         dsViews[16];      // 0x2a0
    uint32_t      dsLevel[16];      // 0x320
    int32_t       psAddress[16];    // 0x360
    int32_t       psFilter[16];     // 0x3a0
    void*         psViews[16];      // 0x3e0
    uint32_t      psLevel[16];      // 0x460
    int32_t       csAddress[16];    // 0x4a0
    int32_t       csFilter[16];     // 0x4e0
    void*         csViews[16];      // 0x520
    uint32_t      csLevel[16];      // 0x5a0
    void*         csAccess[20];     // 0x5e0
    uint64_t      vertexDesc;       // 0x680
    VertexShader* vertexShader;     // 0x688
    uint8_t       pad690[0x18];
    uint32_t      topology;         // 0x6a8
    uint8_t       pad6ac[0x264];
};

bool FUN_141d1c580(struct LayoutMap* map, struct LayoutEntry* entries, uint32_t hash, uint64_t* key, void** value, uint32_t* slot);
void FUN_141d20930(struct LayoutMap* map);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct LayoutEntry
{
    uint64_t     key;
    void*        value;
    LayoutEntry* next;
};

struct LayoutMap
{
    uint32_t     pad00;
    uint32_t     capacity;  // 0x04
    uint32_t     freeCount;
    uint32_t     lastFree;
    LayoutEntry* sentinel;  // 0x10
    void*        pad18;
    LayoutEntry* entries;   // 0x20

    LayoutEntry* Find(LayoutEntry* table, uint32_t hash, uint64_t key) const
    {
        LayoutEntry* result = 0;
        if (table) {
            LayoutEntry* e = &table[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(uint64_t key, void*& value, uint32_t& hash) const
    {
        FUN_141b10830(&hash, key, 0);
        LayoutEntry* e = Find(entries, hash, key);
        bool ok = e != 0;
        if (ok)
            value = e->value;
        return ok;
    }

    void Insert(uint32_t hash, const uint64_t& key, void* const& value, uint32_t& slot)
    {
        while (!FUN_141d1c580(this, entries, hash, const_cast<uint64_t*>(&key), const_cast<void**>(&value), &slot))
            FUN_141d20930(this);
    }
};

struct RendererData
{
    uint8_t     pad0000[0x1b70];
    RenderState state;         // 0x1b70
    RenderState shadow;        // 0x2480
    uint8_t     pad2d90[0x228];
    LayoutMap   layouts;       // 0x2fb8
};

struct RendererOwner
{
    void* unk00;
    void* unk08;
};

extern __declspec(thread) RendererData* DAT_146a8cb20;
extern RendererData* DAT_1461ddc68;
extern RendererOwner* DAT_14609bf80;
extern uint8_t DAT_14609c8bc;
extern void* DAT_14609bfb0[][39];
extern void* DAT_14609c840[];
extern void* DAT_14609c8c0[][3][9][2];
extern void* DAT_14609cc20[][2][13];
extern void* DAT_14609d1d0[][5][16];
extern const float DAT_14384f8b8[4];

void FUN_141d49f40(void* a, DeviceContext* context);
bool FUN_141d20590(RenderState* state, RenderState* shadow);
void FUN_141d16920();
void* FUN_141d15e90(uint64_t desc);

extern __declspec(thread) DeviceContext* DAT_146a8cb18;

static inline RenderState* GetState()
{
    RendererData* d = DAT_146a8cb20;
    if (d)
        return &d->state;
    return &DAT_1461ddc68->state;
}

static inline RenderState* GetShadow()
{
    RendererData* d = DAT_146a8cb20;
    if (d)
        return &d->shadow;
    return &DAT_1461ddc68->shadow;
}

static inline void* GetDepthState(int32_t depth, int32_t stencil)
{
    return DAT_14609bfb0[depth][stencil];
}

void FUN_141d16c00(bool shadersOnly, bool keepLayout)
{
    RenderState* __restrict state = GetState();
    FUN_141d49f40(DAT_14609bf80->unk08, DAT_146a8cb18);
    if (state->dirty) {
        RenderState* shadow = GetShadow();
        bool targets = (state->dirty & 1) != 0;
        if (DAT_14609c8bc && shadow->dirty != 0xffffffff && FUN_141d20590(state, shadow))
            state->dirty = 0;
        shadow->dirty = 0;
        if ((shadersOnly && targets) || (state->dirty & 1))
            FUN_141d16920();
        if (state->dirty & 2) {
            Viewport* vp = &state->viewport;
            DAT_146a8cb18->RSSetViewports(1, vp);
            shadow->viewport.x = vp->x;
            shadow->viewport.y = vp->y;
            shadow->viewport.w = vp->w;
            shadow->viewport.h = vp->h;
            shadow->viewport.minZ = vp->minZ;
            shadow->viewport.maxZ = vp->maxZ;
        }
        uint32_t flags = state->dirty;
        if (flags & 4) {
            int32_t over = state->depthOverride;
            if (over == 0)
                DAT_146a8cb18->OMSetDepthStencilState(GetDepthState(state->depthMode, state->stencilMode), state->stencilRef);
            else
                DAT_146a8cb18->OMSetDepthStencilState(DAT_14609c840[over], 0xff);
            shadow->depthMode = state->depthMode;
            shadow->depthOverride = over;
            shadow->stencilMode = state->stencilMode;
            shadow->stencilRef = state->stencilRef;
        }
        if (flags & 8) {
            DeviceContext* context = DAT_146a8cb18;
            int32_t fill = state->fillMode;
            int32_t cull = state->cullMode;
            int32_t bias = state->depthBias;
            int32_t scissor = state->scissor;
            context->RSSetState(DAT_14609c8c0[fill][cull][bias][scissor]);
            shadow->fillMode = fill;
            shadow->cullMode = cull;
            shadow->depthBias = bias;
            shadow->scissor = scissor;
        }
        if (flags & 0x10) {
            DeviceContext* context = DAT_146a8cb18;
            int32_t mode = state->blendMode;
            int32_t alpha = state->blendAlpha;
            int32_t write = state->blendWrite;
            context->OMSetBlendState(DAT_14609cc20[mode][alpha][write], DAT_14384f8b8, 0xffffffff);
            shadow->blendFlag = state->blendFlag;
            shadow->blendMode = mode;
            shadow->blendExtra = state->blendExtra;
            shadow->blendAlpha = alpha;
            shadow->blendWrite = write;
        }
        if (!shadersOnly) {
            if (!keepLayout && (flags & 0x20)) {
                VertexShader* shader = state->vertexShader;
                if (shader) {
                    if (state->useLayout) {
                        uint64_t desc = shader->inputMask & state->vertexDesc;
                        uint64_t key = desc;
                        RendererData* data = DAT_146a8cb20;
                        void* layout;
                        uint32_t slot;
                        if (!data->layouts.Lookup(desc, layout, slot)) {
                            layout = FUN_141d15e90(desc);
                            void* created = layout;
                            uint32_t hash;
                            FUN_141b10830(&hash, desc, 0);
                            data->layouts.Insert(hash, key, created, slot);
                        }
                        DAT_146a8cb18->IASetInputLayout(layout);
                        shadow->vertexDesc = state->vertexDesc;
                        shadow->vertexShader = shader;
                    } else {
                        DAT_146a8cb18->IASetInputLayout(0);
                    }
                }
            }
            if (flags & 0x40) {
                uint32_t topology = state->topology;
                DAT_146a8cb18->IASetPrimitiveTopology(topology);
                shadow->topology = topology;
            }
            if (keepLayout)
                flags &= 0x20;
            else
                flags = 0;
            state->dirty = flags;
        }
    }

    if (!shadersOnly) {
        unsigned long i;
        uint32_t mask;
        while (state->csAccessDirty) {
            _BitScanForward(&i, state->csAccessDirty);
            state->csAccessDirty &= ~(1 << i);
            DAT_146a8cb18->CSSetUnorderedAccessViews(i, 1, &state->csAccess[i], 0);
        }
        mask = state->vsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->vsSamplerDirty = mask;
            DAT_146a8cb18->VSSetSamplers(i, 1, &DAT_14609d1d0[state->vsAddress[i]][state->vsFilter[i]][state->vsLevel[i]]);
        }
        while (state->vsViewDirty) {
            _BitScanForward(&i, state->vsViewDirty);
            state->vsViewDirty &= ~(1 << i);
            DAT_146a8cb18->VSSetShaderResources(i, 1, &state->vsViews[i]);
        }
        mask = state->dsSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->dsSamplerDirty = mask;
            DAT_146a8cb18->DSSetSamplers(i, 1, &DAT_14609d1d0[state->dsAddress[i]][state->dsFilter[i]][state->dsLevel[i]]);
        }
        while (state->dsViewDirty) {
            _BitScanForward(&i, state->dsViewDirty);
            state->dsViewDirty &= ~(1 << i);
            DAT_146a8cb18->DSSetShaderResources(i, 1, &state->dsViews[i]);
        }
        mask = state->psSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->psSamplerDirty = mask;
            DAT_146a8cb18->PSSetSamplers(i, 1, &DAT_14609d1d0[state->psAddress[i]][state->psFilter[i]][state->psLevel[i]]);
        }
        mask = state->csSamplerDirty;
        while (mask) {
            _BitScanForward(&i, mask);
            mask &= ~(1 << i);
            state->csSamplerDirty = mask;
            DAT_146a8cb18->CSSetSamplers(i, 1, &DAT_14609d1d0[state->csAddress[i]][state->csFilter[i]][state->csLevel[i]]);
        }
        while (state->psViewDirty) {
            _BitScanForward(&i, state->psViewDirty);
            state->psViewDirty &= ~(1 << i);
            DAT_146a8cb18->PSSetShaderResources(i, 1, &state->psViews[i]);
        }
        while (state->csViewDirty) {
            _BitScanForward(&i, state->csViewDirty);
            state->csViewDirty &= ~(1 << i);
            DAT_146a8cb18->CSSetShaderResources(i, 1, &state->csViews[i]);
        }
    }
}
}   // namespace f4m_141d16c00
