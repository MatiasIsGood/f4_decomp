// src/f4staging/f4blk_141d10000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x141d17460
namespace f4m_141d17460 {
struct GUID_ {
  unsigned long Data1;
  unsigned short Data2;
  unsigned short Data3;
  unsigned char Data4[8];
};
typedef void *HWND_;
typedef void *HDC_;
typedef long HRESULT_;

extern "C" HRESULT_ __stdcall CreateDXGIFactory(const GUID_ &riid, void **ppFactory);
extern "C" __declspec(dllimport) HDC_ __stdcall GetDC(HWND_ hWnd);
extern "C" __declspec(dllimport) int __stdcall GetDeviceCaps(HDC_ hdc, int index);
extern "C" int NvAPI_Initialize();

struct DXGI_RATIONAL {
  unsigned Numerator;
  unsigned Denominator;
};
struct DXGI_MODE_DESC {
  unsigned Width;
  unsigned Height;
  DXGI_RATIONAL RefreshRate;
  int Format;
  int ScanlineOrdering;
  int Scaling;
};
struct DXGI_SAMPLE_DESC {
  unsigned Count;
  unsigned Quality;
};
struct DXGI_SWAP_CHAIN_DESC {
  DXGI_MODE_DESC BufferDesc;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned BufferUsage;
  unsigned BufferCount;
  HWND_ OutputWindow;
  int Windowed;
  int SwapEffect;
  unsigned Flags;
};
struct LUID_ {
  unsigned long LowPart;
  long HighPart;
};
struct DXGI_ADAPTER_DESC {
  wchar_t Description[128];
  unsigned VendorId;
  unsigned DeviceId;
  unsigned SubSysId;
  unsigned Revision;
  size_t DedicatedVideoMemory;
  size_t DedicatedSystemMemory;
  size_t SharedSystemMemory;
  LUID_ AdapterLuid;
};

struct IUnknown_ {
  virtual HRESULT_ __stdcall QueryInterface(const GUID_ &riid, void **ppvObject) = 0;
  virtual unsigned long __stdcall AddRef() = 0;
  virtual unsigned long __stdcall Release() = 0;
};
struct IDXGIObject : IUnknown_ {
  virtual HRESULT_ __stdcall SetPrivateData(const GUID_ &Name, unsigned DataSize, const void *pData) = 0;
  virtual HRESULT_ __stdcall SetPrivateDataInterface(const GUID_ &Name, const IUnknown_ *pUnknown) = 0;
  virtual HRESULT_ __stdcall GetPrivateData(const GUID_ &Name, unsigned *pDataSize, void *pData) = 0;
  virtual HRESULT_ __stdcall GetParent(const GUID_ &riid, void **ppParent) = 0;
};
struct IDXGIOutput : IDXGIObject {
  virtual HRESULT_ __stdcall GetDesc(void *pDesc) = 0;
  virtual HRESULT_ __stdcall GetDisplayModeList(int EnumFormat, unsigned Flags, unsigned *pNumModes,
                                                DXGI_MODE_DESC *pDesc) = 0;
};
struct IDXGIAdapter : IDXGIObject {
  virtual HRESULT_ __stdcall EnumOutputs(unsigned Output, IDXGIOutput **ppOutput) = 0;
  virtual HRESULT_ __stdcall GetDesc(DXGI_ADAPTER_DESC *pDesc) = 0;
};
struct IDXGIFactory : IDXGIObject {
  virtual HRESULT_ __stdcall EnumAdapters(unsigned Adapter, IDXGIAdapter **ppAdapter) = 0;
  virtual HRESULT_ __stdcall MakeWindowAssociation(HWND_ WindowHandle, unsigned Flags) = 0;
};
struct IDXGISwapChain;
struct ID3D11Device : IUnknown_ {};
struct ID3D11DeviceContext : IUnknown_ {
  virtual void __stdcall GetDevice(ID3D11Device **ppDevice) = 0;
};

extern "C" HRESULT_ __stdcall D3D11CreateDeviceAndSwapChain(IDXGIAdapter *pAdapter, int DriverType, void *Software,
                                                           unsigned Flags, const int *pFeatureLevels,
                                                           unsigned FeatureLevels, unsigned SDKVersion,
                                                           const DXGI_SWAP_CHAIN_DESC *pSwapChainDesc,
                                                           IDXGISwapChain **ppSwapChain, ID3D11Device **ppDevice,
                                                           int *pFeatureLevel,
                                                           ID3D11DeviceContext **ppImmediateContext);

struct GFSDK_SSAO_Version {
  GFSDK_SSAO_Version() : Major(3), Minor(0), Branch(1), Revision(0x1313ef1) {}
  unsigned Major;
  unsigned Minor;
  unsigned Branch;
  unsigned Revision;
};
struct GFSDK_SSAO_CustomHeap {
  void *(*new_)(size_t);
  void (*delete_)(void *);
};
struct GFSDK_SSAO_Context_D3D11;
extern "C" int GFSDK_SSAO_CreateContext_D3D11(ID3D11Device *pDevice, GFSDK_SSAO_Context_D3D11 **ppContext,
                                              const GFSDK_SSAO_CustomHeap *pCustomHeap = 0,
                                              GFSDK_SSAO_Version HeaderVersion = GFSDK_SSAO_Version());

struct SSAOParameters {
  float fRadius;
  float fBias;
  float fDetailAO;
  float fCoarseAO;
  float fPowerExponent;
  int iDepthClampMode;
  float fForegroundViewDepth;
  int pad1c;
  int iBlurRadius;
  int bBlurSharpnessProfile;
  float fBlurSharpness;
  float fBlurForegroundScale;
  int bDepthThreshold;
  int iDepthStorage;
  float fDepthThresholdMaxViewDepth;
  int bBackgroundAO;
  float fDepthThresholdSharpness;
  float fBackgroundViewDepth;
  float fForegroundSharpnessScale;
  int pad4c;
  int iOutputMode;
};
extern SSAOParameters DAT_14384f660;
extern Setting DAT_14384f648;
extern Setting DAT_14384f6d0;
extern Setting DAT_14384f7c0;
extern Setting DAT_14384f6e8;
extern Setting DAT_14384f700;
extern Setting DAT_14384f718;
extern Setting DAT_14384f730;
extern Setting DAT_14384f748;
extern Setting DAT_14384f760;
extern Setting DAT_14384f778;
extern Setting DAT_14384f790;
extern Setting DAT_14384f7a8;
extern Setting DAT_14384f7d8;
extern Setting DAT_14384f7f0;
extern Setting DAT_14384f808;
extern Setting DAT_14384f820;
extern Setting DAT_14384f838;
extern Setting DAT_14384f850;
extern Setting DAT_14384f868;
extern void FUN_141c91e10(const Setting &arSetting);

class ScrapHeap {
public:
  void *Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
  void Deallocate(void *apMem);
};
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap();
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);

static inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return DAT_1438cc980;
}
static inline void *ScrapAllocate(size_t aSize) { return GetMemoryManager().GetThreadScrapHeap()->Allocate(aSize, 8); }
static inline void ScrapDeallocate(void *apMem) { GetMemoryManager().GetThreadScrapHeap()->Deallocate(apMem); }

extern void *FUN_1400030d0(size_t aSize);
extern void FUN_140003110(void *apMem);
extern void FUN_142878490();

struct RendererResourceList {
  RendererResourceList() : pHead(0), pTail(this), p10(0), p18(0), p20(0), p28(0), uiCount(0) {}
  static void *operator new(size_t aSize) { return GetMemoryManager().Allocate(aSize, 0, false); }
  void *pHead;
  void *pTail;
  void *p10;
  void *p18;
  void *p20;
  void *p28;
  unsigned uiCount;
};

struct RendererData {
  char pad00[0x10];
  unsigned uiAdapter;
  DXGI_RATIONAL DesiredRefreshRate;
  DXGI_RATIONAL RefreshRate;
  int iScaling;
  int iScanlineOrdering;
  int pad2c;
  bool bFullScreen;
  bool b31;
  bool bLimitPresentInterval;
  char pad33[0xd];
  unsigned uiPresentInterval;
  int pad44;
  ID3D11Device *pDevice;
  ID3D11DeviceContext *pContext;
  HWND_ hWnd;
  char pad60[0x10];
  IDXGISwapChain *pSwapChain;
  char pad78[0x2540];
  bool bNvAPIInitialized;
};

extern RendererData *DAT_14609bf80;
extern ID3D11Device *DAT_14609bf88;
extern HWND_ *DAT_14609bf90;
extern ID3D11DeviceContext *DAT_14609bf98;
extern ID3D11DeviceContext *DAT_1461ddc60;
extern GFSDK_SSAO_Context_D3D11 *DAT_1461ddc58;
extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern RendererResourceList *DAT_14609bfa8;
extern RendererResourceList *DAT_14609c838;
extern size_t DAT_143850d10;
extern unsigned DAT_146541f70;
extern unsigned DAT_146541f74;
extern const GUID_ DAT_142e352c0;

namespace BSGraphics {
// src: PC_PDB_2019 0x141d17460
void CreateD3DAndSwapChain() {
  IDXGIFactory *pdxgifactory;
  CreateDXGIFactory(DAT_142e352c0, reinterpret_cast<void **>(&pdxgifactory));
  IDXGIAdapter *padapter = 0;
  pdxgifactory->EnumAdapters(DAT_14609bf80->uiAdapter, &padapter);

  if (DAT_14609bf80->bFullScreen) {
    IDXGIOutput *padapterOutput;
    padapter->EnumOutputs(0, &padapterOutput);
    unsigned uinummodes = 0;
    padapterOutput->GetDisplayModeList(0x1c, 1, &uinummodes, 0);
    DXGI_MODE_DESC *pmodes = static_cast<DXGI_MODE_DESC *>(GetMemoryManager().GetThreadScrapHeap()->Allocate(sizeof(DXGI_MODE_DESC) * uinummodes, 8));
    padapterOutput->GetDisplayModeList(0x1c, 1, &uinummodes, pmodes);
    bool bfound = false;
    for (unsigned i = 0; i < uinummodes; ++i) {
      if (pmodes[i].Width == DAT_146541f70 && pmodes[i].Height == DAT_146541f74) {
        if (pmodes[i].Scaling != 0)
          DAT_14609bf80->iScaling = 2;
        if (!bfound) {
          DAT_14609bf80->RefreshRate = pmodes[i].RefreshRate;
          bfound = true;
        } else {
          unsigned numerator = pmodes[i].RefreshRate.Numerator;
          unsigned denominator = pmodes[i].RefreshRate.Denominator;
          float desired = static_cast<float>(DAT_14609bf80->DesiredRefreshRate.Numerator) /
                          static_cast<float>(DAT_14609bf80->DesiredRefreshRate.Denominator);
          float newDelta = fabsf(desired - fmodf(static_cast<float>(numerator) / static_cast<float>(denominator), desired));
          float curDelta = fabsf(desired - fmodf(static_cast<float>(DAT_14609bf80->RefreshRate.Numerator) /
                                                     static_cast<float>(DAT_14609bf80->RefreshRate.Denominator),
                                                 desired));
          if (newDelta < curDelta) {
            DAT_14609bf80->RefreshRate.Numerator = numerator;
            DAT_14609bf80->RefreshRate.Denominator = denominator;
          }
        }
      }
    }
    padapterOutput->Release();
    if (!bfound)
      DAT_14609bf80->bFullScreen = false;
    ScrapDeallocate(pmodes);
  } else {
    DAT_14609bf80->RefreshRate.Numerator = GetDeviceCaps(GetDC(DAT_14609bf80->hWnd), 0x74);
    DAT_14609bf80->RefreshRate.Denominator = 1;
  }

  if (DAT_14609bf80->bLimitPresentInterval) {
    unsigned interval = (DAT_14609bf80->RefreshRate.Numerator / DAT_14609bf80->RefreshRate.Denominator - 1 +
                         DAT_14609bf80->DesiredRefreshRate.Numerator) /
                        DAT_14609bf80->DesiredRefreshRate.Numerator;
    DAT_14609bf80->uiPresentInterval = interval < 1 ? 1 : interval;
  }

  DXGI_SWAP_CHAIN_DESC swapChainDesc;
  memset(&swapChainDesc, 0, sizeof(swapChainDesc));
  swapChainDesc.BufferCount = 2;
  swapChainDesc.BufferDesc.Format = 0x1c;
  swapChainDesc.BufferDesc.Width = DAT_146541f70;
  swapChainDesc.BufferDesc.Height = DAT_146541f74;
  swapChainDesc.BufferDesc.RefreshRate = DAT_14609bf80->RefreshRate;
  swapChainDesc.BufferDesc.Scaling = DAT_14609bf80->iScaling;
  swapChainDesc.BufferDesc.ScanlineOrdering = DAT_14609bf80->iScanlineOrdering;
  swapChainDesc.BufferUsage = 0x430;
  swapChainDesc.OutputWindow = DAT_14609bf80->hWnd;
  swapChainDesc.SampleDesc.Count = 1;
  swapChainDesc.SampleDesc.Quality = 0;
  swapChainDesc.Windowed = 1;
  swapChainDesc.SwapEffect = 0;
  swapChainDesc.Flags = 2;
  int kfeaturelevel = 0x9100;
  D3D11CreateDeviceAndSwapChain(padapter, 0, 0, 0, 0, 0, 7, &swapChainDesc, &DAT_14609bf80->pSwapChain,
                                &DAT_14609bf80->pDevice, &kfeaturelevel, &DAT_14609bf80->pContext);

  DAT_14609bf90 = &DAT_14609bf80->hWnd;
  DAT_14609bf88 = DAT_14609bf80->pDevice;
  DAT_14609bf98 = DAT_1461ddc60 = DAT_146a8cb18 = DAT_14609bf80->pContext;
  pdxgifactory->MakeWindowAssociation(*DAT_14609bf90, 3);

  DXGI_ADAPTER_DESC desc;
  if (padapter->GetDesc(&desc) >= 0)
    DAT_143850d10 = desc.DedicatedVideoMemory - 0x28000000;
  padapter->Release();
  pdxgifactory->Release();

  DAT_14609bf80->bNvAPIInitialized = NvAPI_Initialize() == 0;
  FUN_142878490();

  ID3D11Device *pDevice11 = 0;
  GFSDK_SSAO_CustomHeap CustomHeap;
  CustomHeap.new_ = FUN_1400030d0;
  CustomHeap.delete_ = FUN_140003110;
  DAT_146a8cb18->GetDevice(&pDevice11);
  int status = GFSDK_SSAO_CreateContext_D3D11(DAT_14609bf88, &DAT_1461ddc58, &CustomHeap);
  if (pDevice11)
    pDevice11->Release();

  if (status == 0) {
    DAT_14384f660.fRadius = DAT_14384f6d0.uValue.f;
    DAT_14384f660.iOutputMode = 0;
    DAT_14384f660.fBias = DAT_14384f6e8.uValue.f;
    DAT_14384f660.fPowerExponent = DAT_14384f700.uValue.f;
    DAT_14384f660.bDepthThreshold = DAT_14384f718.uValue.b;
    DAT_14384f660.iDepthStorage = DAT_14384f730.uValue.i;
    DAT_14384f660.fDepthThresholdMaxViewDepth = DAT_14384f748.uValue.f;
    DAT_14384f660.bBackgroundAO = DAT_14384f760.uValue.b;
    DAT_14384f660.fDepthThresholdSharpness = DAT_14384f778.uValue.f;
    DAT_14384f660.fBackgroundViewDepth = DAT_14384f790.uValue.f;
    DAT_14384f660.fForegroundSharpnessScale = DAT_14384f7a8.uValue.f;
    DAT_14384f660.fDetailAO = DAT_14384f7c0.uValue.f;
    DAT_14384f660.fCoarseAO = DAT_14384f7d8.uValue.f;
    DAT_14384f660.iBlurRadius = DAT_14384f7f0.uValue.i;
    DAT_14384f660.bBlurSharpnessProfile = DAT_14384f808.uValue.b;
    DAT_14384f660.fBlurSharpness = DAT_14384f820.uValue.f;
    DAT_14384f660.fBlurForegroundScale = DAT_14384f838.uValue.f;
    DAT_14384f660.iDepthClampMode = DAT_14384f850.uValue.b;
    DAT_14384f660.fForegroundViewDepth = DAT_14384f868.uValue.f;
  } else {
    DAT_14384f648.uValue.b = false;
    FUN_141c91e10(DAT_14384f648);
    DAT_1461ddc58 = 0;
  }

  DAT_14609bfa8 = new RendererResourceList;
  DAT_14609c838 = new RendererResourceList;
}
} // namespace BSGraphics
}   // namespace f4m_141d17460
