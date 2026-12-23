// src/f4staging/f4blk_141d10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141d1d000
namespace f4m_141d1d000 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* FUN_141d1d000();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d1d000()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_141d1d000

// @f4 0x141d1d040
namespace f4m_141d1d040 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* FUN_141d1d040();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d1d040()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace f4m_141d1d040

// @f4 0x141d1d0d0
namespace f4m_141d1d0d0 {
// src: RTTI (??_7?$TLockingUserPool@$0CA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e35c70, the vtable installed here).
extern const void* const DAT_142e35c70;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d1d0d0 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d1d0d0* FUN_141d1d0d0(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x20-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d1d0d0* LockingUserPool_141d1d0d0::FUN_141d1d0d0(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x20, a_flags);
	m_vtable = &DAT_142e35c70;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d1d0d0

// @f4 0x141d1d110
namespace f4m_141d1d110 {
// Forward declarations from DECLS.txt
extern "C" const unsigned char DAT_142e35c80[];

// UserPoolBase constructor (callee) // src: PDB 1.10.155
struct BSSmallBlockAllocator; // src: PDB 1.10.155
extern "C" void *FUN_141b1be00(void *pThis, BSSmallBlockAllocator *owner, unsigned int size, unsigned int initialReserve);

// TLockingUserPool template specialization // src: PDB 1.10.155
struct TLockingUserPool_40 { // src: reasoned
    const void *vftable;
    char pad_0x08[0x30];
    uint32_t lock; // offset 0x38 // src: PDB 1.10.155
};

TLockingUserPool_40 *FUN_141d1d110(TLockingUserPool_40 *pThis, BSSmallBlockAllocator *owner, unsigned int initialReserve) {
    FUN_141b1be00(pThis, owner, 0x28, initialReserve);
    const void **pVftable = &pThis->vftable;
    *pVftable = (const void *)&DAT_142e35c80;
    pThis->lock = 0;
    return pThis;
}
}   // namespace f4m_141d1d110

// @f4 0x141d1d150
namespace f4m_141d1d150 {
// src: RTTI (??_7?$TLockingUserPool@$0DA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e35f20, the vtable installed here).
extern const void* const DAT_142e35f20;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x30, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d1d150 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d1d150* FUN_141d1d150(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x30-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d1d150* LockingUserPool_141d1d150::FUN_141d1d150(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x30, a_flags);
	m_vtable = &DAT_142e35f20;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d1d150

// @f4 0x141d1d190
namespace f4m_141d1d190 {
// src: RTTI (??_7?$TLockingUserPool@$0DI@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at DAT_142e35c20, the vtable installed here).
extern const void* const DAT_142e35c20;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by FUN_141b1be00.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct NonReentrantSpinLockWord
{
	uint32_t m_lock;              // 00

	NonReentrantSpinLockWord& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void FUN_141b1be00(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x38, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141d1d190 : SmallBlockUserPoolBase
{
	NonReentrantSpinLockWord m_lock;  // 38

	LockingUserPool_141d1d190* FUN_141d1d190(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x38-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141d1d190* LockingUserPool_141d1d190::FUN_141d1d190(void* a_owner, uint32_t a_flags)
{
	FUN_141b1be00(this, a_owner, 0x38, a_flags);
	m_vtable = &DAT_142e35c20;
	m_lock = 0;
	return this;
}
}   // namespace f4m_141d1d190

// @f4 0x141d1d5f0
namespace f4m_141d1d5f0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct HWND__;
struct HINSTANCE__;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGISwapChain;
class BSD3DResourceCreator;

struct DXGI_RATIONAL
{
    unsigned int Numerator;
    unsigned int Denominator;
};

enum DXGI_MODE_SCALING
{
    DXGI_MODE_SCALING_UNSPECIFIED = 0
};

enum DXGI_MODE_SCANLINE_ORDER
{
    DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED = 0
};

class BSCriticalSection
{
public:
    BSCriticalSection() { InitializeCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(CriticalSection)); }

    uint64_t CriticalSection[5];
};

namespace BSGraphics
{
    class RendererShadowState;

    struct RenderTarget
    {
        uint8_t unk00[0x30];
    };

    struct DepthStencilTarget
    {
        uint8_t unk00[0x98];
    };

    struct CubeMapRenderTarget
    {
        uint8_t unk00[0x80];
    };

    struct RendererWindow
    {
        RendererWindow()
            : hWnd(0), iWindowX(0), iWindowY(0), uiWindowWidth(0), uiWindowHeight(0), pSwapChain(0),
              unk20(0), unk28(0), unk30(0), unk38(0), unk40(0)
        {
        }

        HWND__* hWnd;
        int iWindowX;
        int iWindowY;
        unsigned int uiWindowWidth;
        unsigned int uiWindowHeight;
        IDXGISwapChain* pSwapChain;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        void* unk40;
        uint32_t unk48;
    };

    struct RendererData
    {
        RendererData();

        RendererShadowState* pShadowState;
        BSD3DResourceCreator* D3DResourceCreator;
        unsigned int uiAdapter;
        DXGI_RATIONAL DesiredRefreshRate;
        DXGI_RATIONAL ActualRefreshRate;
        DXGI_MODE_SCALING ScaleMode;
        DXGI_MODE_SCANLINE_ORDER ScanlineMode;
        int bFullScreen;
        bool bAppFullScreen;
        bool bBorderlessWindow;
        bool bVSync;
        bool bInitialized;
        bool bRequestWindowSizeChange;
        unsigned int uiNewWidth;
        unsigned int uiNewHeight;
        unsigned int uiPresentInterval;
        ID3D11Device* pDevice;
        ID3D11DeviceContext* pContext;
        RendererWindow RenderWindowA[32];
        RenderTarget pRenderTargetsA[101];
        DepthStencilTarget pDepthStencilTargetsA[13];
        CubeMapRenderTarget pCubeMapRenderTargetsA[1];
        BSCriticalSection RendererLock;
        const char* pClassName;
        HINSTANCE__* hInstance;
        bool bNVAPIEnabled;
    };

    // src: PC_PDB_2019 0x141d1d5f0
    RendererData::RendererData()
        : D3DResourceCreator(0), uiAdapter(0), ScaleMode(DXGI_MODE_SCALING_UNSPECIFIED),
          ScanlineMode(DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED), bFullScreen(0), bAppFullScreen(false),
          bBorderlessWindow(false), bVSync(false), bInitialized(false), bRequestWindowSizeChange(false),
          pDevice(0), pContext(0), bNVAPIEnabled(false)
    {
        memset(pRenderTargetsA, 0, sizeof(pRenderTargetsA));
        memset(pDepthStencilTargetsA, 0, sizeof(pDepthStencilTargetsA));
    }
}
}   // namespace f4m_141d1d5f0

// @f4 0x141d1d6a0
namespace f4m_141d1d6a0 {
// src: PC_PDB_2019 0x141d1d6a0

struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Buffer;

struct NiPoint2 {
    float x;   // +0x00
    float y;   // +0x04
};

__declspec(align(16)) struct NiPoint3A {
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
    float w;   // +0x0c
};

template <class T>
struct NiRect {
    NiRect(T left, T right, T top, T bottom) : m_left(left), m_right(right), m_top(top), m_bottom(bottom) {}

    T m_left;     // +0x00
    T m_right;    // +0x04
    T m_top;      // +0x08
    T m_bottom;   // +0x0c
};

struct D3D11_VIEWPORT {
    float TopLeftX;   // +0x00
    float TopLeftY;   // +0x04
    float Width;      // +0x08
    float Height;     // +0x0c
    float MinDepth;   // +0x10
    float MaxDepth;   // +0x14
};

struct XMMATRIX {
    __m128 r[4];   // +0x00
};

extern NiPoint3 DAT_145c08da0;
extern NiPoint2 DAT_145c08fd8;

namespace BSGraphics {

class VertexShader;
class DomainShader;
class HullShader;
class PixelShader;

struct ViewData {
    ViewData() : kViewPort(0.0f, 1.0f, 1.0f, 0.0f), kViewDepthRange(DAT_145c08fd8) {}

    NiRect<float> kViewPort;                           // +0x00
    NiPoint2 kViewDepthRange;                          // +0x10
    __m128 kViewUp;                                    // +0x20
    __m128 kViewRight;                                 // +0x30
    __m128 kViewDir;                                   // +0x40
    XMMATRIX kViewMat;                                 // +0x50
    XMMATRIX kProjMat;                                 // +0x90
    XMMATRIX kViewProjMat;                             // +0xd0
    XMMATRIX kUnknownMat1;                             // +0x110
    XMMATRIX kViewProjMatrixUnjittered;                // +0x150
    XMMATRIX kPreviousViewProjMatrixUnjittered;        // +0x190
    XMMATRIX kProjMatrixUnjittered;                    // +0x1d0
};

class RendererShadowState {
public:
    RendererShadowState();
    void Invalidate();

    int uiDirty;                                       // +0x00
    int uiVSTextureDirty;                              // +0x04
    int uiVSTextureStateDirty;                         // +0x08
    int uiDSTextureDirty;                              // +0x0c
    int uiDSTextureStateDirty;                         // +0x10
    int uiPSTextureDirty;                              // +0x14
    int uiPSTextureStateDirty;                         // +0x18
    int uiCSTextureDirty;                              // +0x1c
    int uiCSTextureStateDirty;                         // +0x20
    int uiCSUAVDirty;                                  // +0x24
    bool bReadOnlyDepth;                               // +0x28
    bool bReadOnlyStencil;                             // +0x29
    bool UsesVertexIndexBuffer;                        // +0x2a
    int iRenderTargets[8];                             // +0x2c
    int iDepthStencil;                                 // +0x4c
    int iDepthStencilSlice;                            // +0x50
    int iCubeMapRenderTarget;                          // +0x54
    int iCubeMapRenderTargetView;                      // +0x58
    int eSetRenderTargetMode[8];                       // +0x5c
    int eSetDepthStencilMode;                          // +0x7c
    int eSetCubeMapRenderTargetMode;                   // +0x80
    int CurrentRenderTargetIndex;                      // +0x84
    int CurrentDepthStencilTargetIndex;                // +0x88
    int CurrentCubeMapRenderTargetIndex;               // +0x8c
    D3D11_VIEWPORT ViewPort;                           // +0x90
    int eDepthStencilDepthMode;                        // +0xa8
    int eDepthStencilStencilMode;                      // +0xac
    int eDepthStencilExMode;                           // +0xb0
    unsigned int uiStencilRef;                         // +0xb4
    int eRasterStateFillMode;                          // +0xb8
    int eRasterStateCullMode;                          // +0xbc
    int eRasterStateDepthBiasMode;                     // +0xc0
    int eRasterStateScissorMode;                       // +0xc4
    int eAlphaBlendMode;                               // +0xc8
    int eAlphaBlendAlphaToCoverage;                    // +0xcc
    int eAlphaBlendWriteMode;                          // +0xd0
    bool bAlphaTestEnabled;                            // +0xd4
    float fAlphaTestRef;                               // +0xd8
    int eVSTextureAddressMode[16];                     // +0xdc
    int eVSTextureFilterMode[16];                      // +0x11c
    ID3D11ShaderResourceView* pVSTexture[16];          // +0x160
    unsigned int uiVSTextureMinLodMode[16];            // +0x1e0
    int eDSTextureAddressMode[16];                     // +0x220
    int eDSTextureFilterMode[16];                      // +0x260
    ID3D11ShaderResourceView* pDSTexture[16];          // +0x2a0
    unsigned int uiDSTextureMinLodMode[16];            // +0x320
    int ePSTextureAddressMode[16];                     // +0x360
    int ePSTextureFilterMode[16];                      // +0x3a0
    ID3D11ShaderResourceView* pPSTexture[16];          // +0x3e0
    unsigned int uiPSTextureMinLodMode[16];            // +0x460
    int eCSTextureAddressMode[16];                     // +0x4a0
    int eCSTextureFilterMode[16];                      // +0x4e0
    ID3D11ShaderResourceView* pCSTexture[16];          // +0x520
    unsigned int uiCSTextureMinLodMode[16];            // +0x5a0
    ID3D11UnorderedAccessView* pCSUAV[8];              // +0x5e0
    ID3D11Buffer* pVertexConstantBuffer[3];            // +0x620
    ID3D11Buffer* pPixelConstantBuffer[3];             // +0x638
    ID3D11Buffer* pDomainConstantBuffer[3];            // +0x650
    ID3D11Buffer* pHullConstantBuffer[3];              // +0x668
    unsigned __int64 uiVertexDesc;                     // +0x680
    VertexShader* pCurrentVertexShader;                // +0x688
    DomainShader* pCurrentDomainShader;                // +0x690
    HullShader* pCurrentHullShader;                    // +0x698
    PixelShader* pCurrentPixelShader;                  // +0x6a0
    int eTopology;                                     // +0x6a8
    NiPoint3A PosAdjust;                               // +0x6b0
    NiPoint3A PreviousPosAdjust;                       // +0x6c0
    ViewData CameraData;                               // +0x6d0
    float ClearColor[4];                               // +0x8e0
    float PreviousClearColor[4];                       // +0x8f0
    unsigned char ClearStencil;                        // +0x900
};

RendererShadowState::RendererShadowState()
    : bReadOnlyDepth(false),
      bReadOnlyStencil(false),
      UsesVertexIndexBuffer(true),
      iCubeMapRenderTarget(-1),
      iCubeMapRenderTargetView(-1),
      eSetDepthStencilMode(0),
      eSetCubeMapRenderTargetMode(0),
      CurrentRenderTargetIndex(-1),
      CurrentDepthStencilTargetIndex(-1),
      CurrentCubeMapRenderTargetIndex(-1),
      eDepthStencilDepthMode(0),
      eDepthStencilStencilMode(0),
      eDepthStencilExMode(0),
      bAlphaTestEnabled(false),
      fAlphaTestRef(0.0f),
      eTopology(4),
      PosAdjust(DAT_145c08da0),
      PreviousPosAdjust(DAT_145c08da0),
      ClearStencil(0)
{
    for (int i = 0; i < 8; ++i) {
        iRenderTargets[i] = -1;
        eSetRenderTargetMode[i] = 0;
    }
    for (int i = 0; i < 16; ++i) {
        eDSTextureAddressMode[i] = 0;
        ePSTextureAddressMode[i] = 0;
        eCSTextureAddressMode[i] = 0;
        eDSTextureFilterMode[i] = 3;
        ePSTextureFilterMode[i] = 3;
        eCSTextureFilterMode[i] = 3;
        uiDSTextureMinLodMode[i] = 0;
        uiPSTextureMinLodMode[i] = 0;
        uiCSTextureMinLodMode[i] = 0;
        eVSTextureAddressMode[i] = 0;
        eVSTextureFilterMode[i] = 3;
        uiVSTextureMinLodMode[i] = 0;
    }
    ClearColor[0] = PreviousClearColor[0] = 0.3f;
    ClearColor[1] = PreviousClearColor[1] = 0.3f;
    ClearColor[2] = PreviousClearColor[2] = 0.3f;
    ClearColor[3] = PreviousClearColor[3] = 1.0f;
    Invalidate();
}

}  // namespace BSGraphics
}   // namespace f4m_141d1d6a0

// @f4 0x141d1d980
namespace f4m_141d1d980 {
extern "C" void* DAT_142e35c30;

struct com_error_141d1d980 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

extern "C" com_error_141d1d980* FUN_141d1d980(com_error_141d1d980* self, uint32_t hr, void* msg, bool copy)
{
    self->unk08 = hr;
    self->unk10 = msg;
    self->unk18 = nullptr;
    self->vtable = &DAT_142e35c30;
    if (msg != nullptr && copy) {
        void** vt = *reinterpret_cast<void***>(msg);
        reinterpret_cast<void(*)(void*)>(vt[1])(msg);
    }
    return self;
}
}   // namespace f4m_141d1d980

// @f4 0x141d1d9f0
namespace f4m_141d1d9f0 {
struct Slot_141d1d9f0 {
    uint64_t f0;
};

struct Block_141d1d9f0 {
    Slot_141d1d9f0 slots[128];
    Block_141d1d9f0* next;
};

struct BlockQueue_141d1d9f0 {
    Block_141d1d9f0* head;
    Block_141d1d9f0** tailPtr;
    Block_141d1d9f0* tail;
    Block_141d1d9f0* freeList;
    Slot_141d1d9f0* writeCur;
    Slot_141d1d9f0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_141d1d9f0* blk);
    void FUN_141d1d9f0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_141d1d9f0::FUN_141d1d9f0() {
    while (count != 0) {
        ++readCur;
        Slot_141d1d9f0* end = reinterpret_cast<Slot_141d1d9f0*>(&head->next);
        if (readCur >= end) {
            Block_141d1d9f0* next = *reinterpret_cast<Block_141d1d9f0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_141d1d9f0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_141d1d9f0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_141d1d9f0

// @f4 0x141d1db00
namespace f4m_141d1db00 {
struct MemoryManager;
struct EntryValue;

struct HashEntry
{
    uintptr_t key;
    EntryValue* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* end;
    void* allocator;
    HashEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141d20480(uintptr_t& key, EntryValue*& value);
void FUN_141b0f450(MemoryManager*, int32_t* state);
void FUN_141b0f2e0(MemoryManager*, void* allocation, bool aligned);

inline void FreeEntries(HashEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_141d1db00(HashTable* table)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_141d20480(entry->key, entry->value);
                entry->next = nullptr;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = nullptr;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->freeCursor = 0;
}
}   // namespace f4m_141d1db00

// @f4 0x141d1dc50
namespace f4m_141d1dc50 {
void FUN_141d3f990();

void FUN_141d1dc50(void)
{
    FUN_141d3f990();
    return;
}
}   // namespace f4m_141d1dc50

// @f4 0x141d1dc60
namespace f4m_141d1dc60 {
extern "C" void* DAT_142e35c30;
extern "C" void* DAT_142c17558;

struct com_error_141d1dc60 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_141d1dc60(com_error_141d1dc60* self)
{
    self->vtable = &DAT_142e35c30;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
    }
    void* q = self->unk18;
    if (q != nullptr) {
        reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17558)(q);
    }
}
}   // namespace f4m_141d1dc60

// @f4 0x141d1dcb0
namespace f4m_141d1dcb0 {
void FUN_141cc5a20(unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_141d1dcb0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141cc5a20(auiArg0 + 8, auiArg1, 8);
	return auiArg0;
}
}   // namespace f4m_141d1dcb0

// @f4 0x141d1dd30
namespace f4m_141d1dd30 {
class NiObject {
public:
    bool FUN_141d1dd30(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141d1dd30(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_141d1dd30

// @f4 0x141d1dd40
namespace f4m_141d1dd40 {
class NiObject {
public:
    bool FUN_141d1dd40(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_141d1dd40(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_141d1dd40

// @f4 0x141d1dd50
namespace f4m_141d1dd50 {
struct Object_141d1dd50
{
    uint64_t* FUN_141d1dd50(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_141d1dd50::FUN_141d1dd50(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_141d1dd50

// @f4 0x141d1dd60
namespace f4m_141d1dd60 {
struct Object_141d1dd60
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141d1dd60(const Object_141d1dd60* object)
{
    return object->value;
}
}   // namespace f4m_141d1dd60

// @f4 0x141d1dd70
namespace f4m_141d1dd70 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_141d1dd70

// @f4 0x141d1dda0
namespace f4m_141d1dda0 {
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};



unsigned int FUN_141d1dda0(void*, void*, Arg2* apArg2)
{
	apArg2->V2();
	return 1;
}
}   // namespace f4m_141d1dda0

// @f4 0x141d1ddc0
namespace f4m_141d1ddc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d1d9f0(void*, int);

void* FUN_141d1ddc0(void* apArg1, int apArg2)
{
    FUN_141d1d9f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1ddc0

// @f4 0x141d1de20
namespace f4m_141d1de20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_141d1de20(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141d1de20

// @f4 0x141d1de70
namespace f4m_141d1de70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d1de70(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1de70

// @f4 0x141d1ded0
namespace f4m_141d1ded0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d1ded0(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1ded0

// @f4 0x141d1df30
namespace f4m_141d1df30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d1df30(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1df30

// @f4 0x141d1df90
namespace f4m_141d1df90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d1df90(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d1df90

// @f4 0x141d1dff0
namespace f4m_141d1dff0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142e35c30[];
extern "C" __declspec(dllimport) void* LocalFree(void* memory);

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ErrorInfo
{
    virtual long QueryInterface(const void* interfaceId, void** result);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ComError
{
    const void* dispatch;
    long result;
    ErrorInfo* errorInfo;
    wchar_t* message;

    ComError* FUN_141d1dff0(uint32_t deletionFlags);
};

ComError* ComError::FUN_141d1dff0(uint32_t deletionFlags)
{
    dispatch = DAT_142e35c30;
    if (errorInfo)
        errorInfo->Release();
    if (message)
        LocalFree(message);

    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141d1dff0
