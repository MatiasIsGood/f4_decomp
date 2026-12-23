// src/f4staging/f4blk_142150000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>

// @f4 0x142152900
namespace f4m_142152900 {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* allocatorMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* methods;

public:
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* DAT_146577eb0;

class String {
    struct DataDesc {
        size_t size;
        volatile long refCount;
    };
    uintptr_t heapTypeBits;

public:
    String(const char* text);
    String(const String& other);
    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(heapTypeBits & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->refCount) == 0)
            DAT_146577eb0->Free(data);
    }
};

namespace Render {
enum BlendMode { Blend_None = 0 };
enum EventType { Event_DepthStencil = 14 };

class RenderEvent {
public:
    virtual ~RenderEvent();
    virtual bool IsEnabled() const;
    virtual void Begin(String name);
    virtual void End();
};

enum ColorWriteMode { ColorWrite_Disabled = 0 };
struct DepthStencilModeDesc {
    unsigned depthStencilModes[3];
    ColorWriteMode colorWrite;
    unsigned stencilOperations[5];
};
extern "C" const DepthStencilModeDesc DAT_143872b80[];

class HAL {
public:
    virtual ~HAL();
    enum DepthStencilMode { DepthStencil_Disabled = 0 };

protected:
    unsigned char halState[0x218];
    BlendMode blendMode;
    bool sourceAlpha;
    bool forceAlpha;
    DepthStencilMode depthStencilMode;
    unsigned stencilRef;
};

namespace D3D1x {
class HAL : public Render::HAL {
    struct VTable {
        void* methodsBeforeBlend[42];
        void (*applyBlendModeImpl)(HAL*, BlendMode, bool, bool);
        void* methodsBeforeEvents[17];
        RenderEvent& (*GetEvent)(HAL*, EventType);
    };

    const VTable& Methods() const { return **reinterpret_cast<const VTable* const*>(this); }

    unsigned char driverState[0x38460];
    ID3D11DeviceContext* deviceContext;
    unsigned char pipelineStates[0x478];
    ID3D11DepthStencilState* depthStencilStates[8];

public:
    virtual void applyDepthStencilMode(DepthStencilMode mode, unsigned stencilReference);

    RenderEvent& GetEvent(EventType event) { return Methods().GetEvent(this, event); }
    void applyBlendModeImpl(BlendMode mode, bool source, bool force) { Methods().applyBlendModeImpl(this, mode, source, force); }
};

class ScopedRenderEvent {
    RenderEvent& event;

public:
    ScopedRenderEvent(HAL& hal, EventType type, String name) : event(hal.GetEvent(type)) { event.Begin(name); }
    ~ScopedRenderEvent() { event.End(); }
};

// src: PC_PDB_2019 0x142152900
void HAL::applyDepthStencilMode(DepthStencilMode mode, unsigned stencilReference)
{
    ScopedRenderEvent event(*this, Event_DepthStencil, "Scaleform::Render::D3D1x::HAL::applyDepthStencilMode");
    if (mode != depthStencilMode || stencilRef != stencilReference) {
        deviceContext->OMSetDepthStencilState(depthStencilStates[mode], stencilReference);
        stencilRef = stencilReference;
        if (DAT_143872b80[mode].colorWrite != DAT_143872b80[depthStencilMode].colorWrite) {
            depthStencilMode = mode;
            applyBlendModeImpl(blendMode, sourceAlpha, forceAlpha);
        }
        depthStencilMode = mode;
    }
}
}
}
}
}   // namespace f4m_142152900

// @f4 0x142152a40
namespace f4m_142152a40 {
extern bool DAT_14657d428;

namespace Scaleform {
namespace Render {
namespace D3D1x {
template <class T>
class ContextResource {
public:
    ContextResource() : Pointer(0) {}
    ~ContextResource()
    {
        if (Pointer)
            Pointer->Release();
    }
    T* Pointer;
};

class HAL {
public:
    virtual bool checkDepthStencilBufferCaps();

private:
    unsigned char BaseState[0x228];
    bool DepthStencilCapsChecked;
    bool HasStencil;
    bool CanUseStencil;
    bool HasDepth;
    unsigned char RenderState[0x38690 - 0x234];
    ID3D11DeviceContext* DeviceContext;
};

// src: PC_PDB_2019 0x142152a40
bool HAL::checkDepthStencilBufferCaps()
{
    if (!DepthStencilCapsChecked) {
        HasStencil = false;
        HasDepth = false;
        ContextResource<ID3D11DepthStencilView> depthStencil;
        ContextResource<ID3D11RenderTargetView> renderTarget;
        DeviceContext->OMGetRenderTargets(1, &renderTarget.Pointer, &depthStencil.Pointer);
        if (depthStencil.Pointer) {
            D3D11_DEPTH_STENCIL_VIEW_DESC desc;
            depthStencil.Pointer->GetDesc(&desc);
            switch (desc.Format) {
            case DXGI_FORMAT_D32_FLOAT:
            case DXGI_FORMAT_D16_UNORM:
                HasDepth = true;
                break;
            case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
            case DXGI_FORMAT_D24_UNORM_S8_UINT:
                HasStencil = true;
                CanUseStencil = true;
                HasDepth = true;
                break;
            default:
                break;
            }
        }
        DepthStencilCapsChecked = true;
    }
    if (HasStencil || HasDepth)
        return true;
    if (!DAT_14657d428)
        DAT_14657d428 = true;
    return false;
}
}
}
}
}   // namespace f4m_142152a40
