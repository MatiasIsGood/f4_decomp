// src/f4staging/f4blk_141d10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <d3d11.h>

// @f4 0x141d11140
namespace f4m_141d11140 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void FUN_141d11140(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace f4m_141d11140

// @f4 0x141d11a40
namespace f4m_141d11a40 {
struct MappedSubresource_141d11a40
{
    void* pData;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct Buffer_141d11a40;

struct Context_141d11a40
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void Map(Buffer_141d11a40* resource, uint32_t subresource, uint32_t mapType, uint32_t flags, MappedSubresource_141d11a40* mapped);
    virtual void Unmap(Buffer_141d11a40* resource, uint32_t subresource);
};

struct RenderThread_141d11a40
{
    char pad[0x1b40];
    Buffer_141d11a40* buffer;   // 0x1b40
};

extern __declspec(thread) Context_141d11a40* DAT_146a8cb18;
extern __declspec(thread) RenderThread_141d11a40* DAT_146a8cb20;

void FUN_141d11a40(void* unused, const void* src, uint32_t size)
{
    if (src)
    {
        MappedSubresource_141d11a40 mapped;
        DAT_146a8cb18->Map(DAT_146a8cb20->buffer, 0, 4, 0, &mapped);
        memcpy_s(mapped.pData, 0x240, src, size);
        DAT_146a8cb18->Unmap(DAT_146a8cb20->buffer, 0);
    }
}
}   // namespace f4m_141d11a40

// @f4 0x141d11b00
namespace f4m_141d11b00 {
struct Localm18;
class Type_146a8cb18;
struct Type_146a8cb20;

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15(unsigned __int64, unsigned int);
};

struct Type_146a8cb20
{
	char pad00[0x1b48];
	unsigned __int64 u1b48;
};

extern unsigned char DAT_146541f90;
extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
extern __declspec(thread) Type_146a8cb20* DAT_146a8cb20;
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141d11b00(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	if (DAT_146541f90)
	{
	if (auiArg1)
	{
	DAT_146a8cb18->V14(DAT_146a8cb20->u1b48, 0, 4, 0, &kLocalm18);
	memcpy_s((void*)kLocalm18.u0, 0xfff0, (const void*)auiArg1, (unsigned int)auiArg2);
	DAT_146a8cb18->V15(DAT_146a8cb20->u1b48, 0);
	}
	}
}
}   // namespace f4m_141d11b00

// @f4 0x141d11bd0
namespace f4m_141d11bd0 {
struct Localm18;
class Type_146a8cb18;

struct Localm18
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned int, void*);
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;

void FUN_141d11bd0(void*, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = (unsigned int)auiArg1;
	kLocalm18.u8 = (unsigned int)auiArg1 + (unsigned int)auiArg3;
	kLocalm18.uc = (unsigned int)auiArg4 + (unsigned int)auiArg2;
	kLocalm18.u4 = (unsigned int)auiArg2;
	DAT_146a8cb18->V45(1, &kLocalm18);
}
}   // namespace f4m_141d11bd0

// @f4 0x141d11c30
namespace f4m_141d11c30 {
extern uint8_t DAT_1461e4100;
void* FUN_141d203c0(void*);

void* FUN_141d11c30(void) {
    return FUN_141d203c0(&DAT_1461e4100);
}
}   // namespace f4m_141d11c30

// @f4 0x141d11c50
namespace f4m_141d11c50 {
extern unsigned char DAT_1461e4100[];

void FUN_141d1e380(void*);

void FUN_141d11c50(void*, void* value2)
{
    if (value2 != 0) {
        FUN_141d1e380(DAT_1461e4100);
    }
}
}   // namespace f4m_141d11c50

// @f4 0x141d11c70
namespace f4m_141d11c70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t DAT_146a8cb18;

void FUN_141d11c70(uint64_t argument1,uint64_t *argument2)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &DAT_146a8cb18;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0xd8)))((uint64_t)(value1), (uint64_t)(*argument2));
  return;
}
}   // namespace f4m_141d11c70

// @f4 0x141d11ca0
namespace f4m_141d11ca0 {
struct Context_141d11ca0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void Handle(void* value);
};

extern __declspec(thread) Context_141d11ca0* DAT_146a8cb18;

void FUN_141d11ca0(void* unused, void** value)
{
    DAT_146a8cb18->Handle(*value);
}
}   // namespace f4m_141d11ca0

// @f4 0x141d11cd0
namespace f4m_141d11cd0 {
extern "C" __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

namespace BSGraphics {
    class OcclusionQuery {
    public:
        ID3D11Query* pOcclusionQuery;
        unsigned int uiInUse;
    };

    class Renderer {
    public:
        unsigned int GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
    };
}

// src: PC_PDB_2019 0x141d11cd0
unsigned int BSGraphics::Renderer::GetOcclusionQueryResults(
    OcclusionQuery* apQuery, bool abWait, bool abFlush)
{
    if (abWait)
        abFlush = true;
    const unsigned int flags = abFlush ? 0 : D3D11_ASYNC_GETDATA_DONOTFLUSH;
    UINT64 uiqueryData;
    HRESULT result = DAT_146a8cb18->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    while (abWait && result != S_OK) {
        Sleep(0);
        result = DAT_146a8cb18->GetData(apQuery->pOcclusionQuery, &uiqueryData, sizeof(uiqueryData), flags);
    }
    if (result == S_OK)
        return static_cast<unsigned int>(uiqueryData);
    return ~0u;
}
}   // namespace f4m_141d11cd0

// @f4 0x141d11da0
namespace f4m_141d11da0 {
struct Buffer;
struct DeviceContext;
typedef void (*SetConstantBuffers)(DeviceContext*, uint32_t startSlot, uint32_t count, Buffer* const* buffers);

// ID3D11DeviceContext methods used here, in Windows SDK vtable order.
struct DeviceContextMethods {
    void* inheritedMethods[7];
    SetConstantBuffers vsSetConstantBuffers;
    void* beforePS[8];
    SetConstantBuffers psSetConstantBuffers;
    void* beforeDS[49];
    SetConstantBuffers dsSetConstantBuffers;
    void* beforeCS[4];
    SetConstantBuffers csSetConstantBuffers;
};
struct DeviceContext {
    const DeviceContextMethods* methods;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unknown04[0x24];
    bool state28, state29, state2a;
    uint8_t unknown2b[0x7d];
    uint32_t depthMode, stencilMode, unknownB0, stencilRef;
    uint32_t rasterOption0, rasterOption1, rasterOption2, rasterOption3;
    uint32_t blendMode, alphaToCoverage, writeMode;
    uint8_t remaining[0x910 - 0xd4];

    void Set(uint32_t& field, uint32_t value, uint32_t mask)
    {
        if (field != value) {
            dirty |= mask;
            field = value;
        }
    }
};
struct RenderContext {
    uint8_t unknown00[0x1b38];
    Buffer* perFrame;
    Buffer* compute;
    Buffer* instanceTransforms;
    uint8_t miscConstants[0x20];
    RenderState shadowState, lastDrawCallShadowState;
};
static_assert(sizeof(RenderState) == 0x910, "render state layout");

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern __declspec(thread) DeviceContext* DAT_146a8cb18;
extern RenderContext* DAT_1461ddc68;
void FUN_141d1ffd0(RenderState* state);

static inline RenderState* CurrentState()
{
    return DAT_146a8cb20 ? &DAT_146a8cb20->shadowState : &DAT_1461ddc68->shadowState;
}

static inline RenderState* PreviousState()
{
    return DAT_146a8cb20 ? &DAT_146a8cb20->lastDrawCallShadowState : &DAT_1461ddc68->lastDrawCallShadowState;
}
// src: CommonLibF4 BSGraphics::Context layout and Direct3D 11 shader constant-buffer methods.
void ResetRenderContextState()
{
    RenderState* state = CurrentState();
    FUN_141d1ffd0(state);
    FUN_141d1ffd0(PreviousState());
    state->state28 = false;
    state->state2a = true;
    DAT_146a8cb18->methods->vsSetConstantBuffers(DAT_146a8cb18, 12, 1, &DAT_146a8cb20->perFrame);
    DAT_146a8cb18->methods->vsSetConstantBuffers(DAT_146a8cb18, 13, 1, &DAT_146a8cb20->instanceTransforms);
    DAT_146a8cb18->methods->psSetConstantBuffers(DAT_146a8cb18, 12, 1, &DAT_146a8cb20->perFrame);
    DAT_146a8cb18->methods->psSetConstantBuffers(DAT_146a8cb18, 13, 1, &DAT_146a8cb20->instanceTransforms);
    DAT_146a8cb18->methods->dsSetConstantBuffers(DAT_146a8cb18, 12, 1, &DAT_146a8cb20->perFrame);
    DAT_146a8cb18->methods->csSetConstantBuffers(DAT_146a8cb18, 0, 1, &DAT_146a8cb20->compute);
    DAT_146a8cb18->methods->csSetConstantBuffers(DAT_146a8cb18, 12, 1, &DAT_146a8cb20->perFrame);

    state = CurrentState();
    state->Set(state->blendMode, 0, 16);
    state = CurrentState();
    state->Set(state->alphaToCoverage, 0, 16);
    state = CurrentState();
    state->Set(state->writeMode, 1, 16);
    state = CurrentState();
    state->Set(state->depthMode, 3, 4);
    state = CurrentState();
    if (state->stencilMode != 0 || state->stencilRef != 255) {
        state->dirty |= 4;
        state->stencilMode = 0;
        state->stencilRef = 255;
    }
    state = CurrentState();
    state->Set(state->rasterOption0, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption1, 1, 8);
    state = CurrentState();
    state->Set(state->rasterOption2, 0, 8);
    state = CurrentState();
    state->Set(state->rasterOption3, 0, 8);
}
}   // namespace f4m_141d11da0
