// src/f4staging/f4blk_141d00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <d3d11.h>
#include <xmmintrin.h>

// @f4 0x141d0a370
namespace f4m_141d0a370 {
// Does nothing (an empty override or callback).
void FUN_141d0a370()
{
}
}   // namespace f4m_141d0a370

// @f4 0x141d0a380
namespace f4m_141d0a380 {
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(void* window);
extern "C" __declspec(dllimport) int __stdcall UnregisterClassA(const char* className, void* instance);

// COM's base interface.  src: Windows SDK (method order)
struct IUnknown {
    virtual long __stdcall QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// The Direct3D 11 device context. Parameters are left out: this file only calls ClearState and Flush.
// src: Windows SDK (method order)
struct ID3D11DeviceContext : IUnknown {
    virtual void __stdcall GetDevice() = 0;
    virtual void __stdcall GetPrivateData() = 0;
    virtual void __stdcall SetPrivateData() = 0;
    virtual void __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers() = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual void __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion() = 0;
    virtual void __stdcall CopyResource() = 0;
    virtual void __stdcall UpdateSubresource() = 0;
    virtual void __stdcall CopyStructureCount() = 0;
    virtual void __stdcall ClearRenderTargetView() = 0;
    virtual void __stdcall ClearUnorderedAccessViewUint() = 0;
    virtual void __stdcall ClearUnorderedAccessViewFloat() = 0;
    virtual void __stdcall ClearDepthStencilView() = 0;
    virtual void __stdcall GenerateMips() = 0;
    virtual void __stdcall SetResourceMinLOD() = 0;
    virtual void __stdcall GetResourceMinLOD() = 0;
    virtual void __stdcall ResolveSubresource() = 0;
    virtual void __stdcall ExecuteCommandList() = 0;
    virtual void __stdcall HSSetShaderResources() = 0;
    virtual void __stdcall HSSetShader() = 0;
    virtual void __stdcall HSSetSamplers() = 0;
    virtual void __stdcall HSSetConstantBuffers() = 0;
    virtual void __stdcall DSSetShaderResources() = 0;
    virtual void __stdcall DSSetShader() = 0;
    virtual void __stdcall DSSetSamplers() = 0;
    virtual void __stdcall DSSetConstantBuffers() = 0;
    virtual void __stdcall CSSetShaderResources() = 0;
    virtual void __stdcall CSSetUnorderedAccessViews() = 0;
    virtual void __stdcall CSSetShader() = 0;
    virtual void __stdcall CSSetSamplers() = 0;
    virtual void __stdcall CSSetConstantBuffers() = 0;
    virtual void __stdcall VSGetConstantBuffers() = 0;
    virtual void __stdcall PSGetShaderResources() = 0;
    virtual void __stdcall PSGetShader() = 0;
    virtual void __stdcall PSGetSamplers() = 0;
    virtual void __stdcall VSGetShader() = 0;
    virtual void __stdcall PSGetConstantBuffers() = 0;
    virtual void __stdcall IAGetInputLayout() = 0;
    virtual void __stdcall IAGetVertexBuffers() = 0;
    virtual void __stdcall IAGetIndexBuffer() = 0;
    virtual void __stdcall GSGetConstantBuffers() = 0;
    virtual void __stdcall GSGetShader() = 0;
    virtual void __stdcall IAGetPrimitiveTopology() = 0;
    virtual void __stdcall VSGetShaderResources() = 0;
    virtual void __stdcall VSGetSamplers() = 0;
    virtual void __stdcall GetPredication() = 0;
    virtual void __stdcall GSGetShaderResources() = 0;
    virtual void __stdcall GSGetSamplers() = 0;
    virtual void __stdcall OMGetRenderTargets() = 0;
    virtual void __stdcall OMGetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMGetBlendState() = 0;
    virtual void __stdcall OMGetDepthStencilState() = 0;
    virtual void __stdcall SOGetTargets() = 0;
    virtual void __stdcall RSGetState() = 0;
    virtual void __stdcall RSGetViewports() = 0;
    virtual void __stdcall RSGetScissorRects() = 0;
    virtual void __stdcall HSGetShaderResources() = 0;
    virtual void __stdcall HSGetShader() = 0;
    virtual void __stdcall HSGetSamplers() = 0;
    virtual void __stdcall HSGetConstantBuffers() = 0;
    virtual void __stdcall DSGetShaderResources() = 0;
    virtual void __stdcall DSGetShader() = 0;
    virtual void __stdcall DSGetSamplers() = 0;
    virtual void __stdcall DSGetConstantBuffers() = 0;
    virtual void __stdcall CSGetShaderResources() = 0;
    virtual void __stdcall CSGetUnorderedAccessViews() = 0;
    virtual void __stdcall CSGetShader() = 0;
    virtual void __stdcall CSGetSamplers() = 0;
    virtual void __stdcall CSGetConstantBuffers() = 0;
    virtual void __stdcall ClearState() = 0;
    virtual void __stdcall Flush() = 0;
};

struct IDXGIOutput;

// A DXGI swap chain. Parameters are left out except for SetFullscreenState.  src: Windows SDK (method order)
struct IDXGISwapChain : IUnknown {
    virtual void __stdcall SetPrivateData() = 0;
    virtual void __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall GetPrivateData() = 0;
    virtual void __stdcall GetParent() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual void __stdcall Present() = 0;
    virtual void __stdcall GetBuffer() = 0;
    virtual long __stdcall SetFullscreenState(int fullscreen, IDXGIOutput* target) = 0;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void FUN_141b0f2e0(void* block, bool aligned);
};

// The MemoryManager singleton.  src: PC_PDB_2019 (data name cbuffer)
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: PC_PDB_2019 (data name uiinitFence)
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The page allocator of an object arena: pages from the game heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc {
    // BSTObjectArenaHeapAlloc::Deallocate  // src: PC_PDB_2019 0x141b137e0
    void Deallocate(void* block) const;
};

namespace BSGraphics {
    class StructuredBuffer;
}

// An arena of objects in pages of N items, used as a queue.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();
    static void operator delete(void* block) { GetMemoryManager().FUN_141b0f2e0(block, false); }

    // Removes the first page and frees it.  src: reasoned
    void RemoveHeadPage()
    {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        this->Deallocate(head);
        head = next;
    }

    // Drops the front item (items need no destructor); past the end of the first page, frees that page.  src: reasoned
    void ClearFront()
    {
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            this->Deallocate(page);
            head = next;
        }
        --size;
    }

    // Removes every item.  src: reasoned
    void ClearAll()
    {
        while (size) {
            ClearFront();
        }
    }

    // Frees every page and empties the arena.  src: reasoned
    void FreeAllPages()
    {
        while (head) {
            RemoveHeadPage();
        }
        tail = &head;
        last = 0;
        back = 0;
        front = 0;
    }

    // Frees the pages kept for reuse.  src: reasoned
    void FreeSparePages()
    {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }

    // Removes every item and frees every page.  src: reasoned
    void Clear()
    {
        ClearAll();
        FreeAllPages();
        FreeSparePages();
    }

    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

typedef BSTObjectArena<BSGraphics::StructuredBuffer*, BSTObjectArenaHeapAlloc, 128> StructuredBufferArena;

// An object the renderer owns and destroys in place.  src: reasoned
class RendererObject {
public:
    virtual ~RendererObject();
};

// An object the renderer deletes.  src: reasoned
class OwnedObject {
public:
    virtual ~OwnedObject();
};

// The object at DAT_1461ddc58: told to shut down.  src: reasoned
class ShutdownTarget {
public:
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Shutdown() = 0;
};

// Renderer creation settings (only the NVAPI flag is read here).  src: reasoned
struct RendererSettings {
    uint8_t pad0000[0x25b8];
    bool nvapiLoaded;  // src: reasoned (+0x25b8)
};

// A COM object with a slot in a 16-byte table entry.  src: reasoned
struct ResourceEntry {
    IUnknown* resource;
    void* unk08;
};

namespace BSGraphics {
    class Context;

    // The render target manager.  src: PC_PDB_2019 (class name)
    class RenderTargetManager {
    public:
        // BSGraphics::RenderTargetManager::DestroyRenderTargets  // src: PC_PDB_2019 0x141d32d80
        void DestroyRenderTargets();
    };

    // BSGraphics::ShutdownEventQueries  // src: PC_PDB_2019 0x141d166e0
    void ShutdownEventQueries();
    // BSGraphics::ReleaseStateObjects  // src: PC_PDB_2019 0x141d512b0
    void ReleaseStateObjects();

    // One output window and its swap chain (0x50 bytes).  src: reasoned
    struct RendererWindow {
        void* window;               // +0x00
        uint8_t pad08[0x10];
        IDXGISwapChain* swapChain;  // +0x18
        uint8_t pad20[0x30];
    };

    // The renderer's state.  src: PC_PDB_2019 (class name); layout src: reasoned (offsets from the code)
    struct RendererData {
        uint8_t pad000[0x8];
        OwnedObject* unk08;               // +0x08
        uint8_t pad010[0x38];
        IUnknown* device;                 // +0x48
        IUnknown* factory;                // +0x50
        RendererWindow windows[32];       // +0x58
        IUnknown* unkA58;                 // +0xa58
        IUnknown* unkA60;
        IUnknown* unkA68;
        IUnknown* unkA70;
        IUnknown* unkA78;
        IUnknown* unkA80;
        uint8_t padA88[0x25a8 - 0xa88];
        const char* className;            // +0x25a8
        void* instance;                   // +0x25b0
    };

    // The renderer.  src: PC_PDB_2019
    class Renderer {
    public:
        void Shutdown();
        // BSGraphics::Renderer::DestroyContext  // src: PC_PDB_2019 0x141d14bc0
        void DestroyContext(Context* context);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

namespace NVGodrays {
    // NVGodrays::Shutdown  // src: PC_PDB_2019 0x142878560
    void Shutdown();
}

// NvAPI_Unload  // src: PC_PDB_2019 0x142938400
extern "C" int NvAPI_Unload();

// The thread's Direct3D context.  src: reasoned
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

extern RendererObject* DAT_1461e2f40;  // src: reasoned (five renderer-owned objects, 0x50 apart)
extern RendererObject* DAT_1461e2f90;
extern RendererObject* DAT_1461e2fe0;
extern RendererObject* DAT_1461e3030;
extern RendererObject* DAT_1461e3080;
extern ResourceEntry DAT_1461e3090[256];  // src: reasoned
extern BSGraphics::RenderTargetManager DAT_14384fd30;  // src: reasoned (the render target manager singleton)
extern BSGraphics::Context* DAT_1461ddc68;  // src: reasoned (the immediate context)
extern RendererSettings* DAT_14609bf80;     // src: reasoned
extern ShutdownTarget* DAT_1461ddc58;       // src: reasoned
extern void* DAT_14609dbd0;                 // src: reasoned
extern StructuredBufferArena* DAT_14609bfa8;  // src: reasoned
extern StructuredBufferArena* DAT_14609c838;  // src: reasoned

// Releases everything the renderer created.  src: PC_PDB_2019 0x141d0a380
void BSGraphics::Renderer::Shutdown()
{
    DAT_1461e2f40->~RendererObject();
    DAT_1461e2f40 = 0;
    DAT_1461e2f90->~RendererObject();
    DAT_1461e2f90 = 0;
    DAT_1461e2fe0->~RendererObject();
    DAT_1461e2fe0 = 0;
    DAT_1461e3030->~RendererObject();
    DAT_1461e3030 = 0;
    DAT_1461e3080->~RendererObject();
    DAT_1461e3080 = 0;
    DAT_146a8cb18->ClearState();
    DAT_146a8cb18->Flush();
    for (uint32_t i = 0; i < 256; ++i) {
        if (DAT_1461e3090[i].resource) {
            DAT_1461e3090[i].resource->Release();
        }
    }
    ShutdownEventQueries();
    ReleaseStateObjects();
    if (Data.unkA68) {
        Data.unkA68->Release();
        if (Data.unkA70) {
            Data.unkA70->Release();
        }
        if (Data.unkA80) {
            Data.unkA80->Release();
        }
        if (Data.unkA58) {
            Data.unkA58->Release();
        }
        Data.unkA68 = 0;
        Data.unkA70 = 0;
        Data.unkA58 = 0;
        if (Data.unkA60) {
            Data.unkA60->Release();
            if (Data.unkA78) {
                Data.unkA78->Release();
            }
            Data.unkA60 = 0;
            Data.unkA78 = 0;
        }
    }
    DAT_14384fd30.DestroyRenderTargets();
    DAT_146a8cb18->ClearState();
    DAT_146a8cb18->Flush();
    DestroyContext(DAT_1461ddc68);
    if (DAT_14609bf80->nvapiLoaded) {
        NvAPI_Unload();
    }
    NVGodrays::Shutdown();
    if (DAT_1461ddc58) {
        DAT_1461ddc58->Shutdown();
    }
    delete Data.unk08;
    Data.unk08 = 0;
    Data.factory->Release();
    for (uint32_t i = 0; i < 32; ++i) {
        RendererWindow& w = Data.windows[i];
        if (w.swapChain) {
            w.swapChain->SetFullscreenState(0, 0);
            w.swapChain->Release();
            w.swapChain = 0;
            DestroyWindow(w.window);
        }
    }
    Data.device->Release();
    UnregisterClassA(Data.className, Data.instance);
    GetMemoryManager().FUN_141b0f2e0(DAT_14609dbd0, false);
    if (DAT_14609bfa8) {
        DAT_14609bfa8->Clear();
        delete DAT_14609bfa8;
        DAT_14609bfa8 = 0;
    }
    if (DAT_14609c838) {
        DAT_14609c838->Clear();
        delete DAT_14609c838;
        DAT_14609c838 = 0;
    }
}
}   // namespace f4m_141d0a380

// @f4 0x141d0a870
namespace f4m_141d0a870 {
// Does nothing (an empty override or callback).
void FUN_141d0a870()
{
}
}   // namespace f4m_141d0a870

// @f4 0x141d0a880
namespace f4m_141d0a880 {
// Does nothing (an empty override or callback).
void FUN_141d0a880()
{
}
}   // namespace f4m_141d0a880

// @f4 0x141d0a890
namespace f4m_141d0a890 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x10];
    void* other;
    uint8_t unknown020[0x30];
};

struct Object
{
    uint8_t unknown000[0x68];
    Entry entries[0x20];
};

int FUN_141d0a890(Object* object, void** target)
{
    for (uint32_t index = 0; index < 0x20; ++index)
    {
        Entry* entry = &object->entries[index];
        if (entry->other != 0 && entry->value == *target)
            return (int)index;
    }
    return -1;
}
}   // namespace f4m_141d0a890

// @f4 0x141d0a8d0
namespace f4m_141d0a8d0 {
void FUN_141d0a8d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint32_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4)) * 8) + 0x70) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4)) * 8) + 0x74) = static_cast<uint32_t>(arg4);
}
}   // namespace f4m_141d0a8d0

// @f4 0x141d0a8f0
namespace f4m_141d0a8f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSGraphics
{

struct RendererData
{
    uint8_t unknown000[0x30];
    bool fullscreen;
    bool borderless;
    uint8_t unknown032[0x36];
    struct WindowDimension
    {
        uint32_t width;
        uint32_t height;
        uint8_t unknown008[0x48];
    } windowDimensions[10];
    uint8_t unknown388[0x2238];
};

class Renderer
{
public:
    void FUN_141d0a8f0(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless);
    void ResetWindow(unsigned int auiIndex);
    void WindowSizeChanged(unsigned int auiIndex);

    bool bSkipNextPresent;
    uint8_t unknown001[0x7];
    void (*ResetRenderTargets)();
    RendererData Data;
};

void Renderer::FUN_141d0a8f0(unsigned int auiIndex, unsigned int auiWidth, unsigned int auiHeight, bool abFullscreen, bool abBorderless)
{
    WindowSizeChanged(auiIndex);
    Data.windowDimensions[auiIndex].height = auiHeight;
    Data.windowDimensions[auiIndex].width = auiWidth;
    Data.fullscreen = abFullscreen;
    Data.borderless = abBorderless;
    ResetWindow(auiIndex);
}

}
}   // namespace f4m_141d0a8f0

// @f4 0x141d0a960
namespace f4m_141d0a960 {
// name: caller strings iLocation X/Y:Display

// src: reasoned name (stores a new cell/coordinate pair unless already set or unchanged)
void SetPendingWindowLocation_141d0a960(void* self, uint32_t x, uint32_t y)
{
    if (*(uint8_t*)((char*)self + 0x40) != 0)
        return;
    if (x == *(uint32_t*)((char*)self + 0x78) && y == *(uint32_t*)((char*)self + 0x7c))
        return;
    *(uint8_t*)((char*)self + 0x44) = 1;
    *(uint32_t*)((char*)self + 0x48) = x;
    *(uint32_t*)((char*)self + 0x4c) = y;
}
}   // namespace f4m_141d0a960

// @f4 0x141d0a990
namespace f4m_141d0a990 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050(uint64_t unknown, uint64_t value);
};

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t active;
    uint8_t unknown041[0x27];
    void* handle;
    uint8_t unknown070[0x10];
    Interface* target;
};

extern void (*DAT_142c18200)(HWND window, int command);

void FUN_141d0a990(Object* object, bool flag)
{
    if (object->active == 0)
        return;

    Interface* target = object->target;
    if (target == NULL)
        return;

    if (flag)
        return;

    target->unknown050(0, 0);
    DAT_142c18200((HWND)object->handle, 0xb);
}
}   // namespace f4m_141d0a990

// @f4 0x141d0a9e0
namespace f4m_141d0a9e0 {
struct Resource;
struct ResourceMethods {
  void *query, *addRef;
  unsigned long (*release)(Resource *);
};
struct Resource { ResourceMethods *methods; void release() { methods->release(this); } };
struct Context;
struct ContextMethods {
  void *deviceMethods[33];
  void (*setTargets)(Context *, unsigned, Resource **, Resource *);
};
struct Context { ContextMethods *methods; };
struct Pipeline {
  char state[0x14];
  unsigned dirtyTextures, dirtySamplers;
  char resources[0x360-0x1c];
  unsigned addressModes[16], filters[16];
  Resource *textures[16];
};
struct RenderState { char deviceData[0x1b70]; Pipeline pipeline; };
extern __declspec(thread) Context *DAT_146a8cb18;
extern __declspec(thread) RenderState *DAT_146a8cb20;
extern RenderState *DAT_1461ddc68;
struct RenderWindow {
  void *window;
  char clientData[16];
  Resource *swapChain;
  char presentationData[16];
  Resource *backBuffer, *target;
  void *targetData;
  Resource *view;

};
struct Renderer {
  char rendererData[0x68];
  RenderWindow windows[32];
  Resource *color, *depth, *colorView, *depthView, *depthTexture, *boundView;
};
extern int DAT_14384fd30;
extern void FUN_141d32d80(int *);
extern void FUN_141d16c00(bool,unsigned);
extern "C" __declspec(dllimport) int DestroyWindow(void *);
void FUN_141d0a9e0(Renderer *renderer, unsigned index) {
  if (!renderer->windows[index].swapChain) return;
  DAT_146a8cb18->methods->setTargets(DAT_146a8cb18, 0, 0, 0);
  renderer->windows[index].backBuffer->release();
  renderer->windows[index].target->release();
  renderer->windows[index].view->release();
  renderer->windows[index].backBuffer = 0;
  renderer->windows[index].target = 0;
  renderer->windows[index].view = 0;
  renderer->colorView = 0;
  renderer->depthView = 0;
  renderer->boundView = 0;
  for (unsigned slot = 0; slot < 16; ++slot) {
    Pipeline &samplers = DAT_146a8cb20 ? DAT_146a8cb20->pipeline : DAT_1461ddc68->pipeline;
    if (samplers.addressModes[slot] != 0) {
      samplers.addressModes[slot] = 0;
      samplers.dirtySamplers |= 1u << slot;
    }
    if (samplers.filters[slot] != 3) {
      samplers.filters[slot] = 3;
      samplers.dirtySamplers |= 1u << slot;
    }
    Pipeline &resources = DAT_146a8cb20 ? DAT_146a8cb20->pipeline : DAT_1461ddc68->pipeline;
    if (resources.textures[slot]) {
      resources.textures[slot] = 0;
      resources.dirtyTextures |= 1u << slot;
    }
  }
  FUN_141d16c00(true,0);
  if (!index) {
    if (renderer->colorView) {
      renderer->colorView->release();
      if (renderer->depthView) renderer->depthView->release();
      if (renderer->color) renderer->color->release();
      renderer->colorView = 0; renderer->depthView = 0; renderer->color = 0;
      if (renderer->depth) {
        renderer->depth->release();
        if (renderer->depthTexture) renderer->depthTexture->release();
        renderer->depth = 0; renderer->depthTexture = 0;
      }
    }
    FUN_141d32d80(&DAT_14384fd30);
  }
  renderer->windows[index].swapChain->release();
  renderer->windows[index].swapChain = 0;
  DestroyWindow(renderer->windows[index].window);
}
}   // namespace f4m_141d0a9e0

// @f4 0x141d0ac00
namespace f4m_141d0ac00 {
struct __declspec(align(16)) NiPoint3A { float x, y, z; };

class BSD3DResourceCreator;

namespace BSGraphics
{
    struct ViewData
    {
        struct { float left, right, top, bottom; } viewPort;
        struct { float minDepth, maxDepth; } viewDepthRange;
        __m128 viewUp, viewRight, viewDir;
        __m128 viewMat[4], projMat[4], viewProjMat[4], viewProjUnjittered[4];
        __m128 currentViewProjUnjittered[4], previousViewProjUnjittered[4], inv1stPersonProjMat[4];
    };
    class DomainShader;
    class HullShader;
    class PixelShader;
    class VertexShader;
    enum AlphaBlendAlphaToCoverage : int;
    enum AlphaBlendMode : int;
    enum AlphaBlendWriteMode : int;
    enum DepthStencilDepthMode : int;
    enum DepthStencilExtraMode : int;
    enum DepthStencilStencilMode : int;
    enum RasterStateCullMode : int;
    enum RasterStateDepthBiasMode : int;
    enum RasterStateFillMode : int;
    enum RasterStateScissorMode : int;
    enum SetRenderTargetMode : int;
    enum TextureAddressMode : int;
    enum TextureFilterMode : int;
    struct __declspec(align(16)) RendererShadowState
    {
        void Invalidate();
        int uiDirty;
        int uiVSTextureDirty;
        int uiVSTextureStateDirty;
        int uiDSTextureDirty;
        int uiDSTextureStateDirty;
        int uiPSTextureDirty;
        int uiPSTextureStateDirty;
        int uiCSTextureDirty;
        int uiCSTextureStateDirty;
        int uiCSUAVDirty;
        bool bReadOnlyDepth;
        bool bReadOnlyStencil;
        bool UsesVertexIndexBuffer;
        int iRenderTargets[8];
        int iDepthStencil;
        int iDepthStencilSlice;
        int iCubeMapRenderTarget;
        int iCubeMapRenderTargetView;
        SetRenderTargetMode eSetRenderTargetMode[8];
        SetRenderTargetMode eSetDepthStencilMode;
        SetRenderTargetMode eSetCubeMapRenderTargetMode;
        int CurrentRenderTargetIndex;
        int CurrentDepthStencilTargetIndex;
        int CurrentCubeMapRenderTargetIndex;
        D3D11_VIEWPORT ViewPort;
        DepthStencilDepthMode eDepthStencilDepthMode;
        DepthStencilStencilMode eDepthStencilStencilMode;
        DepthStencilExtraMode eDepthStencilExMode;
        unsigned int uiStencilRef;
        RasterStateFillMode eRasterStateFillMode;
        RasterStateCullMode eRasterStateCullMode;
        RasterStateDepthBiasMode eRasterStateDepthBiasMode;
        RasterStateScissorMode eRasterStateScissorMode;
        AlphaBlendMode eAlphaBlendMode;
        AlphaBlendAlphaToCoverage eAlphaBlendAlphaToCoverage;
        AlphaBlendWriteMode eAlphaBlendWriteMode;
        bool bAlphaTestEnabled;
        float fAlphaTestRef;
        TextureAddressMode eVSTextureAddressMode[16];
        TextureFilterMode eVSTextureFilterMode[16];
        ID3D11ShaderResourceView* pVSTexture[16];
        unsigned int uiVSTextureMinLodMode[16];
        TextureAddressMode eDSTextureAddressMode[16];
        TextureFilterMode eDSTextureFilterMode[16];
        ID3D11ShaderResourceView* pDSTexture[16];
        unsigned int uiDSTextureMinLodMode[16];
        TextureAddressMode ePSTextureAddressMode[16];
        TextureFilterMode ePSTextureFilterMode[16];
        ID3D11ShaderResourceView* pPSTexture[16];
        unsigned int uiPSTextureMinLodMode[16];
        TextureAddressMode eCSTextureAddressMode[16];
        TextureFilterMode eCSTextureFilterMode[16];
        ID3D11ShaderResourceView* pCSTexture[16];
        unsigned int uiCSTextureMinLodMode[16];
        ID3D11UnorderedAccessView* pCSUAV[8];
        ID3D11Buffer* pVertexConstantBuffer[3];
        ID3D11Buffer* pPixelConstantBuffer[3];
        ID3D11Buffer* pDomainConstantBuffer[3];
        ID3D11Buffer* pHullConstantBuffer[3];
        unsigned __int64 uiVertexDesc;
        VertexShader* pCurrentVertexShader;
        DomainShader* pCurrentDomainShader;
        HullShader* pCurrentHullShader;
        PixelShader* pCurrentPixelShader;
        D3D_PRIMITIVE_TOPOLOGY eTopology;
        NiPoint3A PosAdjust;
        NiPoint3A PreviousPosAdjust;
        ViewData CameraData;
        float ClearColor[4];
        float PreviousClearColor[4];
        unsigned char ClearStencil;
    };

    struct ConstantGroup
    {
        ID3D11Buffer* buffer;
        float* data;
        bool dataIsCPUWorkBuffer;
    };

    template<unsigned int Techniques, unsigned int Materials, unsigned int Geometries>
    struct StageBuffers
    {
        ID3D11Buffer* technique[Techniques];
        ID3D11Buffer* material[Materials];
        ID3D11Buffer* geometry[Geometries];
    };

    class Context
    {
    public:
        ID3D11DeviceContext* deferredContext;
        ID3D11Buffer* shaderConstantBuffer[541];
        StageBuffers<20, 10, 28> vertexBuffers;
        StageBuffers<20, 10, 20> hullBuffers, domainBuffers;
        StageBuffers<36, 20, 40> pixelBuffers;
        StageBuffers<20, 20, 34> computeBuffers;
        ID3D11Buffer* alphaTestConstantBuffer;
        ID3D11Buffer* perFrameConstantBuffer;
        ID3D11Buffer* computeConstantBuffer;
        ID3D11Buffer* instanceTransformConstantBuffer;
        ConstantGroup miscConstantGroup;
        RendererShadowState shadowState;
        RendererShadowState lastDrawCallShadowState;
    };
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };


    class Renderer
    {
    public:
        void UpdateViewPort(RendererShadowState&, unsigned int, unsigned int, bool);
        void UpdatePendingBufferStatus();
        void WindowSizeChanged(unsigned int);
        void ResetWindow(unsigned int);
        void SetPerFrameConstants();
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}


class BSD3DResourceCreator
{
public:
    void FrameUpdate(ID3D11DeviceContext*);
};
namespace BSGraphics
{
    class RenderTargetManager
    {
    public:
        void DestroyRenderTargets();
    };
}
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern __declspec(thread) BSGraphics::Context* DAT_146a8cb20;
extern ID3D11DeviceContext* DAT_1461ddc60;
extern BSGraphics::Context* DAT_1461ddc68;
extern unsigned int DAT_146541f88, DAT_14609bfa4;
extern bool DAT_146541f90;
extern BSGraphics::RendererWindow* DAT_14609bf90;
extern unsigned int DAT_14609dbd8, DAT_14609dbdc, DAT_14609dbe0, DAT_14609dbe4, DAT_14609dbe8, DAT_14609dbec;


namespace BSGraphics { void CreateSwapChainRenderTarget(unsigned int); }
extern void (*DAT_143850ce8)();

// src: PC_PDB_2019 0x141d0ac00
void BSGraphics::Renderer::WindowSizeChanged(unsigned int auiIndex)
{
    if (!Data.renderWindow[auiIndex].swapChain)
        return;

    RECT rect;
    GetWindowRect(Data.renderWindow[auiIndex].window, &rect);
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    BOOL bfullscreen;
    Data.renderWindow[auiIndex].swapChain->GetFullscreenState(&bfullscreen, 0);
    if (height > 0 && (bfullscreen != Data.fullScreen || width != Data.renderWindow[auiIndex].width ||
                       height != Data.renderWindow[auiIndex].height)) {
        DAT_146a8cb18->ClearState();
        DAT_146a8cb18->Flush();
        RendererShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
        state.Invalidate();
        (DAT_146a8cb20 ? DAT_146a8cb20->lastDrawCallShadowState : DAT_1461ddc68->lastDrawCallShadowState).Invalidate();

        Data.renderWindow[auiIndex].swapChainRenderTarget.rtView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.srView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.uaView->Release();
        Data.renderWindow[auiIndex].swapChainRenderTarget.rtView = 0;
        Data.renderWindow[auiIndex].swapChainRenderTarget.srView = 0;
        Data.renderWindow[auiIndex].swapChainRenderTarget.uaView = 0;
        Data.renderTargets[0].rtView = 0;
        Data.renderTargets[0].srView = 0;
        Data.renderTargets[0].uaView = 0;
        DAT_14384fd30.DestroyRenderTargets();
        DAT_146a8cb18->Flush();
        Data.renderWindow[auiIndex].swapChain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH);
        CreateSwapChainRenderTarget(auiIndex);
        DAT_14384fd30.DestroyRenderTargets();
        if (DAT_143850ce8)
            DAT_143850ce8();

        Data.renderTargets[0].rtView = Data.renderWindow[auiIndex].swapChainRenderTarget.rtView;
        Data.renderTargets[0].srView = Data.renderWindow[auiIndex].swapChainRenderTarget.srView;
        Data.renderTargets[0].uaView = Data.renderWindow[auiIndex].swapChainRenderTarget.uaView;
        UpdateViewPort(state, 0, 0, false);
        state.Invalidate();
        (DAT_146a8cb20 ? DAT_146a8cb20->lastDrawCallShadowState : DAT_1461ddc68->lastDrawCallShadowState).Invalidate();
        Data.fullScreen = bfullscreen;
        Data.renderWindow[auiIndex].width = width;
        Data.renderWindow[auiIndex].height = height;
    }
}
}   // namespace f4m_141d0ac00
