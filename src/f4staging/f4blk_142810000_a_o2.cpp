// src/f4staging/f4blk_142810000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x14281a010
namespace f4m_14281a010 {
namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };
enum AlphaBlendWriteMode { kDefaultColorWrites = 1 };
enum RasterStateCullMode { kDefaultCullMode = 1 };
enum AlphaBlendMode { kNoBlending = 0 };
enum ShadowStateDirtyFlags { kRasterStateDirty = 8, kAlphaBlendStateDirty = 16 };

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportDefault();
};

struct RendererShadowState {
    unsigned int dirtyFlags;
    unsigned char stateBeforeCullMode[0xb8];
    RasterStateCullMode cullMode;
    unsigned char stateBeforeBlendMode[8];
    AlphaBlendMode blendMode;
    unsigned char stateBeforeColorWriteMode[4];
    AlphaBlendWriteMode colorWriteMode;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::RendererContext* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;
}

namespace BSGraphics {
inline RendererShadowState& GetShadowState()
{
    RendererContext* context = DAT_146a8cb20;
    return context ? context->shadowState : DAT_1461ddc68->shadowState;
}

class Renderer {
public:
    void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.colorWriteMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.colorWriteMode = mode;
        }
    }

    void RasterStateSetCullMode(RasterStateCullMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.cullMode != mode) {
            state.dirtyFlags |= kRasterStateDirty;
            state.cullMode = mode;
        }
    }

    void AlphaBlendStateSetMode(AlphaBlendMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.blendMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.blendMode = mode;
        }
    }
};
}

extern "C" BSGraphics::Renderer DAT_1461e0900;

class BSImagespaceShaderLensFlare {
    static void RestoreRenderState();
};

// src: PC_PDB_2019 0x14281a010
void BSImagespaceShaderLensFlare::RestoreRenderState()
{
    DAT_14384fd30.SetCurrentRenderTarget(0, 1, BSGraphics::kRestoreTarget);
    DAT_1461e0900.AlphaBlendStateSetWriteMode(BSGraphics::kDefaultColorWrites);
    DAT_1461e0900.RasterStateSetCullMode(BSGraphics::kDefaultCullMode);
    DAT_1461e0900.AlphaBlendStateSetMode(BSGraphics::kNoBlending);
    DAT_14384fd30.SetCurrentViewportDefault();
}
}   // namespace f4m_14281a010

// @f4 0x14281a100
namespace f4m_14281a100 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0xa8];
	char* p1c8;
	char* p1d0;
	unsigned int u1d8;
};

extern char DAT_1430956e8[];
extern char DAT_142c70ec8[];
extern char DAT_1430956d8[];
extern void* DAT_1430954f8[];
extern void* DAT_143095590[];
extern void* DAT_1430955a8[];
void FUN_1428c8150(Object*, void*);
void FUN_1428c8fb0(Object*);

Object* FUN_14281a100(Object* apThis)
{
	FUN_1428c8150(apThis, DAT_1430956d8);
	apThis->pVtable = DAT_1430954f8;
	apThis->u1d8 = 1;
	apThis->pVtable10 = DAT_143095590;
	apThis->pVtable118 = DAT_1430955a8;
	apThis->p1c8 = DAT_1430956e8;
	apThis->p1d0 = DAT_142c70ec8;
	FUN_1428c8fb0(apThis);
	return apThis;
}
}   // namespace f4m_14281a100

// @f4 0x14281a180
namespace f4m_14281a180 {
struct IUnknown {
  virtual long QueryInterface(const void *, void **) throw() = 0;
  virtual unsigned long AddRef() throw() = 0;
  virtual unsigned long Release() throw() = 0;
};
struct ID3D11Device : IUnknown {};
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) throw() = 0;
  virtual long GetPrivateData(const void *, unsigned *, void *) throw() = 0;
  virtual long SetPrivateData(const void *, unsigned, const void *) throw() = 0;
  virtual long SetPrivateDataInterface(const void *,
                                       const IUnknown *) throw() = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  void ReleaseReference() throw() { Release(); }
};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11View : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) throw() = 0;
};
struct ID3D11ShaderResourceView : ID3D11View {};
struct D3D11_MAPPED_SUBRESOURCE {
  void *pData;
  unsigned RowPitch, DepthPitch;
};
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext : ID3D11DeviceChild {
  virtual void VSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
  virtual void
  PSSetShaderResources(unsigned, unsigned,
                       ID3D11ShaderResourceView *const *) throw() = 0;
  virtual void PSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void PSSetSamplers(unsigned, unsigned, void *const *) throw() = 0;
  virtual void VSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void DrawIndexed(unsigned, unsigned, int) throw() = 0;
  virtual void Draw(unsigned, unsigned) throw() = 0;
  virtual long Map(ID3D11Resource *, unsigned, D3D11_MAP, unsigned,
                   D3D11_MAPPED_SUBRESOURCE *) throw() = 0;
  virtual void Unmap(ID3D11Resource *, unsigned) throw() = 0;
  virtual void PSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
};
struct NV_GET_CURRENT_SLI_STATE {
  unsigned version, maxNumAFRGroups, numAFRGroups, currentAFRIndex,
      nextFrameAFRIndex, previousFrameAFRIndex, bIsCurAFRGroupNew;
};
typedef struct NvResourceHandle__ *NvResourceHandle;
extern "C" int NvAPI_D3D_GetCurrentSLIState(IUnknown *,
                                            NV_GET_CURRENT_SLI_STATE *) throw();
extern "C" int NvAPI_D3D_GetObjectHandleForResource(IUnknown *,
                                                    ID3D11Resource *,
                                                    NvResourceHandle *) throw();
extern "C" int NvAPI_D3D_BeginResourceRendering(IUnknown *, NvResourceHandle,
                                                unsigned) throw();
extern "C" int NvAPI_D3D_EndResourceRendering(IUnknown *, NvResourceHandle,
                                              unsigned) throw();
class BSShaderProperty;
class BSLight;
class BSGeometry {};
class BSTriShape : public BSGeometry {};
class ImageSpaceEffectParam;
class BSShader {
public:
  virtual ~BSShader();
  char shaderData[0x110];
};
class ImageSpaceEffect {
public:
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};
class BSImagespaceShaderLensFlareVisibility : public BSImagespaceShader {
public:
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSRenderPass {
public:
  BSRenderPass(BSShader *, BSShaderProperty *, BSGeometry *, unsigned,
               unsigned char, BSLight **) throw();
  ~BSRenderPass() throw();
  char passData[96];
};
class BSBatchRenderer {
public:
  static bool RenderPassImmediately(BSRenderPass *, unsigned, bool) throw();
};
namespace BSGraphics {
enum SetRenderTargetMode { kRestore = 3 };
enum TextureAddressMode { kClamp = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode) throw();
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int,
                                    bool) throw();
  void SetTextureDepth(unsigned, int, TextureAddressMode) throw();
  void SetCurrentViewportForceToRenderTargetDimensions() throw();
};
void CheckCurrentThread() throw();
struct ShadowState {
  unsigned dirtyFlags;
  char rasterState[0x10];
  unsigned modifiedResources;
  char samplerState[0x10];
  unsigned char depthSlot;
  char buffersAndSamplers[0x3e0 - 0x29];
  ID3D11ShaderResourceView *depthView;
  char shaders[0x648 - 0x3e8];
  ID3D11Buffer *psConstantBuffer;
};
struct Context {
  char deviceState[0x88];
  ID3D11Buffer *lensBuffer;
  char resources[0x1b50 - 0x90];
  ID3D11Buffer *mappedBuffer;
  char constantGroups[0x18];
  ShadowState state;
};
} // namespace BSGraphics
extern unsigned FUN_141d33110(BSGraphics::RenderTargetManager *, int) throw();
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool DAT_1461e2ec8;
extern ID3D11Device *DAT_1461e0958;
struct RenderTarget {
  ID3D11View *view;
  void *otherViews[5];
};
extern RenderTarget DAT_1461e1378[];
extern unsigned DAT_146722be8, DAT_1438cb3e8;
extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern __declspec(thread) BSGraphics::Context *DAT_146a8cb20;
extern BSGraphics::Context *DAT_1461ddc68;
struct NiColorA {
  float r, g, b, a;
};
extern NiColorA DAT_146722c20[16];
// src: PC_PDB_2019 0x14281a180
void BSImagespaceShaderLensFlareVisibility::Render(BSTriShape *apGeometry,
                                                   ImageSpaceEffectParam *) {
  NvResourceHandle nvHandle = 0;
  ID3D11Resource *pLensFlareVisTexture = 0;
  if (DAT_1461e2ec8) {
    NV_GET_CURRENT_SLI_STATE sliState;
    sliState.version = 0x10000 | sizeof(sliState);
    NvAPI_D3D_GetCurrentSLIState(DAT_1461e0958, &sliState);
    if (sliState.numAFRGroups > 1) {
      unsigned index = FUN_141d33110(&DAT_14384fd30, 65);
      DAT_1461e1378[index].view->GetResource(&pLensFlareVisTexture);
      NvAPI_D3D_GetObjectHandleForResource(DAT_1461e0958, pLensFlareVisTexture,
                                           &nvHandle);
      NvAPI_D3D_BeginResourceRendering(DAT_1461e0958, nvHandle, 2);
    }
  }
  if (!DAT_146722be8)
    DAT_1438cb3e8 = 5;
  else if (DAT_146722be8 == 1)
    DAT_1438cb3e8 = 6;
  else if (DAT_146722be8 == 2)
    DAT_1438cb3e8 = 7;
  else
    DAT_1438cb3e8 = 8;
  using namespace BSGraphics;
  DAT_14384fd30.SetCurrentRenderTarget(0, 65, kRestore);
  DAT_14384fd30.SetCurrentDepthStencilTarget(0, kRestore, 0, false);
  DAT_14384fd30.SetTextureDepth(0, 1, kClamp);
  DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
  CheckCurrentThread();
  ID3D11Buffer *&buffer = DAT_146a8cb20->mappedBuffer;
  buffer = DAT_146a8cb20->lensBuffer;
  {
    D3D11_MAPPED_SUBRESOURCE mapped;
    DAT_146a8cb18->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    memcpy_s(mapped.pData, sizeof(DAT_146722c20), DAT_146722c20,
             sizeof(DAT_146722c20));
  }
  CheckCurrentThread();
  if (buffer)
    DAT_146a8cb18->Unmap(buffer, 0);
  CheckCurrentThread();
  ShadowState &state =
      (DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state);
  if (buffer != state.psConstantBuffer) {
    DAT_146a8cb18->PSSetConstantBuffers(2, 1, &buffer);
    state.psConstantBuffer = buffer;
  }
  BSRenderPass pass(this, 0, apGeometry, 0, 0, 0);
  BSBatchRenderer::RenderPassImmediately(&pass, 0, false);
  DAT_14384fd30.SetCurrentDepthStencilTarget(1, kRestore, 0, false);
  ShadowState &after =
      (DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state);
  if (after.depthView) {
    after.modifiedResources |= 1;
    after.dirtyFlags |= 1;
    after.depthView = 0;
    after.depthSlot = 0;
  }
  DAT_1438cb3e8 = 2;
  if (nvHandle) {
    NvAPI_D3D_EndResourceRendering(DAT_1461e0958, nvHandle, 0);
    pLensFlareVisTexture->ReleaseReference();
  }
}
}   // namespace f4m_14281a180

// @f4 0x14281a490
namespace f4m_14281a490 {
class BSImagespaceShaderLensFlareVisibility;

void FUN_14281a490(BSImagespaceShaderLensFlareVisibility*)
{
}
}   // namespace f4m_14281a490

// @f4 0x14281a4a0
namespace f4m_14281a4a0 {
class BSRenderPass;

class BSImagespaceShaderLensFlareVisibility {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderLensFlareVisibility::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_14281a4a0

// @f4 0x14281a4b0
namespace f4m_14281a4b0 {
uint32_t *FUN_14281a4b0(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}
}   // namespace f4m_14281a4b0

// @f4 0x14281a4c0
namespace f4m_14281a4c0 {
extern unsigned __int64 DAT_1458d0800;

void FUN_14010d0b0(__int64 aStreamer, __int64 aEntry, int aEntryId);  // src: PDB 1.10.155 (BSResource::Streamer<...>::RescheduleEntry)

// src: PDB 1.10.155 (<lambda_350172397d96f18c2ed4025254eb3e78>::operator())
bool FUN_14281a4c0(void* aHandle, void** aEntryOut)
{
    void* entry = *aEntryOut;
    if (entry != nullptr) {
        FUN_14010d0b0(
            (__int64)DAT_1458d0800 + 0x200,
            (__int64)entry,
            *(int*)aHandle);
    }
    return false;
}
}   // namespace f4m_14281a4c0

// @f4 0x14281a550
namespace f4m_14281a550 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14281a550(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14281a550

// @f4 0x14281a570
namespace f4m_14281a570 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14281a570(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14281a570

// @f4 0x14281a5a0
namespace f4m_14281a5a0 {
struct Member240
{
	char data[0x90];
};

struct Member2d0
{
	char data[0x28];
};

struct Member2f8
{
	char data[0x28];
};

struct Member320
{
	char data[0x8];
};

struct Object
{
	char pad00[0x240];
	Member240 k240;
	Member2d0 k2d0;
	Member2f8 k2f8;
	Member320 k320;
};
void FUN_1428cd910(void* apThis);
void FUN_14282c290(void* apThis);
void FUN_1428c8290(Object* apThis);

void FUN_14281a5a0(Object* apThis)
{
	FUN_1428cd910(&apThis->k320);
	FUN_1428cd910(&apThis->k2f8);
	FUN_1428cd910(&apThis->k2d0);
	FUN_14282c290(&apThis->k240);
	FUN_1428c8290(apThis);
}
}   // namespace f4m_14281a5a0

// @f4 0x14281a650
namespace f4m_14281a650 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// A render target slot held by the shader (0x28 bytes).
struct RenderTargetSlot
{
    uint8_t data[0x28];
};

// The shader's parameter table.
struct ShaderParameters
{
    uint8_t data[0x90];
};

// Image-space lens flare shader.
struct BSImagespaceShaderLensFlare
{
    uint8_t base[0x240];
    ShaderParameters parameters;   // 0x240
    RenderTargetSlot target0;  // 0x2d0
    RenderTargetSlot target1;  // 0x2f8
    RenderTargetSlot target2;   // 0x320

    BSImagespaceShaderLensFlare* FUN_14281a650(uint32_t flags);
};

void FUN_1428cd910(RenderTargetSlot* slot);
void FUN_14282c290(ShaderParameters* parameters);
void FUN_1428c8290(BSImagespaceShaderLensFlare* shader);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
BSImagespaceShaderLensFlare* BSImagespaceShaderLensFlare::FUN_14281a650(uint32_t flags)
{
    FUN_1428cd910(&target2);
    FUN_1428cd910(&target1);
    FUN_1428cd910(&target0);
    FUN_14282c290(&parameters);
    FUN_1428c8290(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14281a650

// @f4 0x14281a6e0
namespace f4m_14281a6e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c8290(void*, int);

void* FUN_14281a6e0(void* apArg1, int apArg2)
{
    FUN_1428c8290(apArg1, apArg2);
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
}   // namespace f4m_14281a6e0

// @f4 0x14281a740
namespace f4m_14281a740 {
struct Table;
extern const Table DAT_142c4bb83;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VISIBILITY" entry.  src: STRING "VISIBILITY"
Descriptor* FUN_14281a740(Describer* describer, Descriptor* out)
{
    out->name = "VISIBILITY";
    out->table = &DAT_142c4bb83;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace f4m_14281a740

// @f4 0x14281a770
namespace f4m_14281a770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x40];
    Object2* m40;
    Object4* m48;
};

struct Object2
{
    uint8_t pad0[0xc];
    volatile int mc;
    uint8_t pad10[0x10];
    Object3* m20;
};

struct Object3
{
    bool pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*);
    int32_t m8;
    uint8_t padc[0xc];
    int m18;
};

void* FUN_14281a770(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        int hoist0 = apArg1->m40->mc & 0x70000000;
        hoist0 = hoist0 + 0xd0000000;
        if ((hoist0 & 0xefffffff) == 0)
        {
            Object3* hoist1 = apArg1->m40->m20;
            if ((void*)apArg1->m48 != (void*)hoist1)
            {
                void* value4 = hoist1;
                __declspec(align(16)) Object4* value5 = apArg1->m48;
                if (hoist1 != 0)
                {
                    void* value2 = (&apArg1->m48)[0];
                    void* value3 = (&apArg1->m40->m20)[0];
                    _InterlockedIncrement((long*)&apArg1->m40->m20->m8);
                    value5 = (Object4*)value2;
                    value4 = value3;
                }
                (&apArg1->m48)[0] = (Object4*)value4;
                if (value5 != 0)
                {
                    if (_InterlockedDecrement((long*)&value5->m8) == 0)
                    {
                        value5->vf1(value4);
                    }
                }
            }
            (apArg1->m48->m18) &= -0x41;
            goto tail_p2;
        }
    }
    tail_p2:
    return &apArg1->m48;
}
}   // namespace f4m_14281a770

// @f4 0x14281a880
namespace f4m_14281a880 {
struct Target_14281a880;

// The arguments passed on by value.
struct Arguments_14281a880
{
    float value; // 0x00
    bool  flag;  // 0x04
};

void FUN_142823900(Target_14281a880* target, const Arguments_14281a880* arguments);

struct Target_14281a880
{
    uint8_t  unk00[0xBC];
    uint32_t active; // 0xBC
};

// Passes the value and flag to the target when it exists and is active.
void FUN_14281a880(Target_14281a880* target, float value, bool flag)
{
    if (target && target->active)
    {
        Arguments_14281a880 arguments;
        arguments.value = value;
        arguments.flag = flag;
        FUN_142823900(target, &arguments);
    }
}
}   // namespace f4m_14281a880

// @f4 0x14281a8c0
namespace f4m_14281a8c0 {
uint64_t FUN_1427bc790(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint64_t FUN_14281a8c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1427bc790(arg1, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x30), static_cast<uint32_t>(static_cast<uint8_t>(arg2)), 0, 0x40);
    return callResult1;
}
}   // namespace f4m_14281a8c0

// @f4 0x14281a9f0
namespace f4m_14281a9f0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_146722d58;
extern "C" void* DAT_146722d60;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" int FUN_14281a9f0()
{
    void* rbx = DAT_146722d58;
    if (rbx != nullptr) {
        FUN_141b41e60(rbx);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
    rbx = DAT_146722d60;
    if (rbx != nullptr) {
        FUN_141b41e60(rbx);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
    DAT_146722d60 = nullptr;
    DAT_146722d58 = nullptr;
    return 0;
}
}   // namespace f4m_14281a9f0

// @f4 0x14281aaa0
namespace f4m_14281aaa0 {
struct NiAVObject
{
    uint8_t pad00[0x108];
    uint64_t m_uFlags;
};

struct ShadowFlagResult
{
    uint8_t found;
    uint8_t blocked;
};

extern "C" void FUN_142823d90(NiAVObject* apObject, ShadowFlagResult* result);

class BSShaderUtil
{
public:
    static void SetShadowFlags(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x14281aaa0
void BSShaderUtil::SetShadowFlags(NiAVObject* apObject)
{
    NiAVObject* const object = apObject;
    ShadowFlagResult shadowFlagFunctor;
    shadowFlagFunctor.found = 0;
    shadowFlagFunctor.blocked = 0;
    FUN_142823d90(object, &shadowFlagFunctor);
    if (!shadowFlagFunctor.blocked)
        apObject->m_uFlags |= 0x10000000000ull;
    else
        apObject->m_uFlags &= 0xfffffeffffffffffull;
}
}   // namespace f4m_14281aaa0

// @f4 0x14281ab00
namespace f4m_14281ab00 {
// The record whose field at +0x18 is passed on.
struct Record_14281ab00
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* m_value;  // 18
};

void FUN_14281ab10(void* a_first, void* a_second, void* a_value);

// Forwarder: hands the first two arguments and the record's field at +0x18 to FUN_14281ab10.
void FUN_14281ab00(void* a_first, void* a_second, Record_14281ab00* a_record)
{
	FUN_14281ab10(a_first, a_second, a_record->m_value);
}
}   // namespace f4m_14281ab00

// @f4 0x14281ab10
namespace f4m_14281ab10 {
class NiNode;
class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiPoint2
{
public:
    float x, y;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

// 112 bytes, 4-byte aligned (NiCullingProcess keeps two of them at 60 and 172).
class NiFrustumPlanes
{
public:
    NiPlane aPlanes[6]; // One plane per frustum face.
    unsigned int uiUnknown60; // meaning unknown
    unsigned int uiUnknown64; // meaning unknown
    unsigned int uiUnknown68; // meaning unknown
    unsigned int uiUnknown6C; // meaning unknown
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void UnknownVirtual08();

    unsigned int uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    // Intervening virtual entries in the NiObject interface (not used here).
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* pControllers;
    NiExtraDataContainer* pExtraData;
};

class NiBound
{
public:
    NiPoint3 kCenter;
    float fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usUnknown14; // meaning unknown
    unsigned short usUnknown16; // meaning unknown
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class NiCamera : public NiAVObject
{
};

class NiVisibleArray;

class NiFrustum
{
public:
    float fUnknown00; // meaning unknown
    float fUnknown04; // meaning unknown
    float fUnknown08; // meaning unknown
    float fUnknown0C; // meaning unknown
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    bool bUnknown18; // meaning unknown
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150(); // one of the CheckBound overloads
    virtual void UnknownVirtual158(); // one of the CheckBound overloads
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& arPlanes) const;
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool IsPlane() const; // name is a guess: true in BSOcclusionPlane, false in BSOcclusionBox

    NiPoint3 kCenter; // Name inferred from the constructor parameter.
    NiMatrix3 kRotation; // Name inferred from the constructor parameter.
    unsigned int uiCullState; // name is a guess: 0 = not tested yet, 1 = active, 2 = culled
    bool bUnknown54; // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& arViewPoint);
    bool ViewerOnCorrectSide(const NiPoint3& arViewPoint);
    void UpdateFrustumPlanes(const NiPoint3& arViewPoint);

    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& arCamera, const NiFrustumPlanes& arPlanes);
    bool UpdateFrustumPlanes(const NiCamera& arCamera);

    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* pNext;
    NiTListItem* pPrev;
    T Element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* pHead;
    NiTListItem<T>* pTail;
};

class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> kOccluders; // name is a guess (AddOccluder/RemoveOccluder use it)
};

class ShadowSceneNode : public NiNode
{
public:
    unsigned __int64 uiUnknown140; // meaning unknown
    unsigned __int64 uiUnknown148; // meaning unknown
    unsigned __int64 uiUnknown150; // meaning unknown
    unsigned __int64 uiUnknown158; // meaning unknown
    unsigned __int64 uiUnknown160; // meaning unknown
    unsigned __int64 uiUnknown168; // meaning unknown
    unsigned __int64 uiUnknown170; // meaning unknown
    unsigned __int64 uiUnknown178; // meaning unknown
    unsigned __int64 uiUnknown180; // meaning unknown
    unsigned __int64 uiUnknown188; // meaning unknown
    unsigned __int64 uiUnknown190; // meaning unknown
    unsigned __int64 uiUnknown198; // meaning unknown
    unsigned __int64 uiUnknown1A0; // meaning unknown
    unsigned __int64 uiUnknown1A8; // meaning unknown
    unsigned __int64 uiUnknown1B0; // meaning unknown
    unsigned __int64 uiUnknown1B8; // meaning unknown
    unsigned __int64 uiUnknown1C0; // meaning unknown
    unsigned __int64 uiUnknown1C8; // meaning unknown
    unsigned __int64 uiUnknown1D0; // meaning unknown
    unsigned __int64 uiUnknown1D8; // meaning unknown
    unsigned __int64 uiUnknown1E0; // meaning unknown
    unsigned __int64 uiUnknown1E8; // meaning unknown
    unsigned __int64 uiUnknown1F0; // meaning unknown
    unsigned __int64 uiUnknown1F8; // meaning unknown
    unsigned __int64 uiUnknown200; // meaning unknown
    unsigned __int64 uiUnknown208; // meaning unknown
    unsigned __int64 uiUnknown210; // meaning unknown
    unsigned __int64 uiUnknown218; // meaning unknown
    unsigned __int64 uiUnknown220; // meaning unknown
    unsigned __int64 uiUnknown228; // meaning unknown
    unsigned __int64 uiUnknown230; // meaning unknown
    BSPortalGraph* pPortalGraph; // name inferred from SetPortalGraph
};

extern ShadowSceneNode* DAT_146721b70; // the main shadow scene node (guess)

class BSShaderUtil
{
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape);
};

// src: PC_PDB_2019 0x14281ab10
bool BSShaderUtil::GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSMultiBoundShape* apMultiBoundShape)
{
    bool bVisible = true;
    NiTListItem<BSOcclusionShape*>* pItem = DAT_146721b70->pPortalGraph->kOccluders.pHead;
    while (pItem && bVisible)
    {
        BSOcclusionShape*& rpShape = pItem->Element;
        pItem = pItem->pNext;
        BSOcclusionShape* pShape = rpShape;
        if (!pShape)
            continue;

        if (pShape->IsPlane())
        {
            BSOcclusionPlane* pPlane = static_cast<BSOcclusionPlane*>(pShape);
            bool bActive = pPlane->uiCullState != 2;
            if (pPlane->uiCullState == 0)
            {
                bActive = pPlane->WithinAdjustedFrustum(akCuller.m_pkCamera->m_kWorld.m_Translate);
                bActive &= pPlane->ViewerOnCorrectSide(akViewPoint);
                pPlane->uiCullState = bActive ? 1 : 2;
            }
            if (bActive)
            {
                pPlane->UpdateFrustumPlanes(akViewPoint);
                if (apMultiBoundShape->CompletelyWithinFrustum(pPlane->kCachedPlanes))
                    bVisible = false;
            }
        }
        else
        {
            BSOcclusionBox* pBox = static_cast<BSOcclusionBox*>(pShape);
            bool bActive = pBox->uiCullState != 2;
            if (pBox->uiCullState == 0)
            {
                bActive = pBox->WithinFrustum(*akCuller.m_pkCamera, akCuller.m_kPlanes);
                if (bActive)
                    bActive = pBox->UpdateFrustumPlanes(*akCuller.m_pkCamera);
                pBox->uiCullState = bActive ? 1 : 2;
            }
            if (bActive && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[0])
                && apMultiBoundShape->CompletelyWithinFrustum(pBox->kCachedPlanes[1]))
                bVisible = false;
        }
    }
    return bVisible;
}
}   // namespace f4m_14281ab10

// @f4 0x14281acb0
namespace f4m_14281acb0 {
class NiColorA {
public:
    float r, g, b, a;
};

struct NiFrustumPlanes {
    char data[112];
};

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
};

class NiCamera : public NiAVObject {};

class NiCullingProcess {
public:
    virtual ~NiCullingProcess();

    const bool m_bUseVirtualAppend;
    void* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    char m_kFrustum[28];
    NiFrustumPlanes m_kPlanes;
};

class BSMultiBoundShape {
public:
    enum BSMBCullResult { BS_CULL_UNTESTED, BS_CULL_VISIBLE, BS_CULL_CULLED, BS_CULL_OCCLUDED };

    virtual void Vfn00();  virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();  virtual void Vfn18();  virtual void Vfn19();
    virtual void Vfn20();  virtual void Vfn21();  virtual void Vfn22();  virtual void Vfn23();
    virtual void Vfn24();  virtual void Vfn25();  virtual void Vfn26();  virtual void Vfn27();
    virtual void Vfn28();  virtual void Vfn29();  virtual void Vfn30();  virtual void Vfn31();
    virtual void Vfn32();  virtual void Vfn33();  virtual void Vfn34();  virtual void Vfn35();
    virtual void Vfn36();  virtual void Vfn37();  virtual void Vfn38();  virtual void Vfn39();
    virtual void Vfn40();  virtual void Vfn41();  virtual void Vfn42();  virtual void Vfn43();
    virtual bool WithinFrustum(const NiFrustumPlanes& arPlanes);

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    BSMBCullResult kCullResult;
};

class BSMultiBound {
public:
    virtual ~BSMultiBound();

    unsigned int m_uiRefCount;
    unsigned int m_uiPad0C;
    unsigned int uiBoundFrameCount;
    BSMultiBoundShape* spShape;
};

extern "C" NiColorA DAT_14384e4e0[4];   // debug colors, by cull result

class BSShaderUtil {
public:
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3& arCameraPos, NiCullingProcess& akCuller,
                                                           BSMultiBoundShape* apShape);
    static NiColorA GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound);
};

// src: PC_PDB_2019 0x14281acb0
NiColorA BSShaderUtil::GetMultiBoundDebugColor(NiCullingProcess& akCuller, BSMultiBound* apMultiBound)
{
    bool bInFrustum = apMultiBound->spShape->WithinFrustum(akCuller.m_kPlanes);
    BSMultiBoundShape* pShape = apMultiBound->spShape;
    if (pShape->kCullResult == BSMultiBoundShape::BS_CULL_UNTESTED) {
        bool bVisible = GetMultiBoundVisibleAgainstActiveOccluders(akCuller.m_pkCamera->m_kWorldTranslate, akCuller, pShape);
        if (bInFrustum) {
            if (bVisible) {
                apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_VISIBLE;
                return DAT_14384e4e0[BSMultiBoundShape::BS_CULL_VISIBLE];
            }
            apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_OCCLUDED;
            return DAT_14384e4e0[BSMultiBoundShape::BS_CULL_OCCLUDED];
        }
        apMultiBound->spShape->kCullResult = BSMultiBoundShape::BS_CULL_CULLED;
        return DAT_14384e4e0[BSMultiBoundShape::BS_CULL_CULLED];
    }
    return DAT_14384e4e0[pShape->kCullResult];
}
}   // namespace f4m_14281acb0
