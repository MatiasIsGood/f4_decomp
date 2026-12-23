// src/f4staging/f4blk_142810000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142819450
namespace f4m_142819450 {
extern "C" {
extern unsigned __int64 DAT_146722bd0;
extern unsigned __int64 DAT_146722bf0;
extern unsigned DAT_146722c00;
extern unsigned __int64 DAT_146722c18;
void FUN_140127a00(unsigned __int64 p);
void FUN_141b111f0(void* p);
}

struct LensFlareRefObject {
    void* vtable;
    volatile long refCount;
};

// Releases the array, sprite handle and solar render data of the lens flare shader.
// BSImagespaceShaderLensFlare::ShutdownLensFlare  // src: PDB 1.10.155
void FUN_142819450()
{
    unsigned __int64* pBuffer = (unsigned __int64*)DAT_146722bf0;
    if (pBuffer != nullptr)
    {
        unsigned int count = DAT_146722c00;
        if (count != 0)
        {
            long long iSize = count;
            do
            {
                LensFlareRefObject* item = (LensFlareRefObject*)*pBuffer;
                if (item != nullptr)
                {
                    unsigned int newRefCount = _InterlockedDecrement(&item->refCount);
                    if (newRefCount == 0)
                        ((void (**)(LensFlareRefObject*))item->vtable)[1](item);
                }
                ++pBuffer;
            } while (--iSize != 0);
        }
        FUN_141b111f0(&DAT_146722bf0);
        DAT_146722c00 = 0;
    }

    if (DAT_146722c18 != 0)
    {
        LensFlareRefObject* sprite = (LensFlareRefObject*)DAT_146722c18;
        DAT_146722c18 = 0;
        unsigned int newRefCount = _InterlockedDecrement(&sprite->refCount);
        if (newRefCount == 0)
            ((void (**)(LensFlareRefObject*))sprite->vtable)[1](sprite);
    }

    if (DAT_146722bd0 != 0)
    {
        FUN_140127a00(DAT_146722bd0);
        DAT_146722bd0 = 0;
    }
}
}   // namespace f4m_142819450

// @f4 0x142819510
namespace f4m_142819510 {
extern "C" void FUN_1428cf2d0(void* self, int a, void* b, int c);

extern "C" void FUN_142819510(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1428cf2d0(p + 0x118, 0, p + 0x2D0, 0);
    FUN_1428cf2d0(p + 0x118, 2, p + 0x320, 0);
}
}   // namespace f4m_142819510

// @f4 0x142819de0
namespace f4m_142819de0 {
// src: PC_PDB_2019 0x142819de0
// BSImagespaceShaderLensFlare::RenderLensFlareSprite

struct NiCamera;
struct BSLensFlareSpriteData;

struct NiTexture
{
    void* vtable;
    volatile long refCount; // +0x08
};

template <class T>
struct NiPointer
{
    T* m_pObject;

    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            _InterlockedIncrement(&object->refCount);
        m_pObject = object;
    }
};

struct BSLensFlareSpriteRenderData
{
    void* vtable;
    void* spriteDataOwner;
    uint8_t spriteData; // +0x10, start of BSLensFlareSpriteData

    NiPointer<NiTexture>& FUN_14281a770(); // GetLoadedTexture

    const BSLensFlareSpriteData& GetSpriteData() const
    {
        return reinterpret_cast<const BSLensFlareSpriteData&>(spriteData);
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SpriteArray
{
    HeapAllocator<T> allocator; // +0x08 of the render data
    uint32_t size;              // +0x18

    struct iterator
    {
        T* current;
        iterator(T* p = 0) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin()
    {
        T* p = 0;
        if (size) p = allocator.data;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size) p = allocator.data + size;
        return iterator(p);
    }
};

struct BSLensFlareRenderData
{
    void* vtable;
    SpriteArray<BSLensFlareSpriteRenderData*> sprites; // +0x08
};

struct BSLight
{
    uint8_t lightData[0x168];
    uint32_t LensFlareFrameCount;     // +0x168
    uint32_t LensFlareIndex;          // +0x16c
    uint8_t flagsAndShape[0x18];
    BSLensFlareRenderData* pLensFlare; // +0x188
};

struct ImageSpaceEffectParamSink
{
    virtual void v0();
    virtual void Render(void* geometry, void* params); // +0x08
};

extern BSLensFlareRenderData* DAT_146722bd0; // lens flare used when no light is given
extern uint32_t DAT_146722bdc;               // its frame count
extern uint32_t DAT_146722be4;               // its index
extern void* DAT_146722c18;

struct BSImagespaceShaderLensFlare
{
    uint8_t shaderData[0x118];
    ImageSpaceEffectParamSink renderer; // +0x118
    uint8_t moreShaderData[0x120];
    uint8_t Param;                      // +0x240

    bool FUN_142819560(const NiCamera& camera, const BSLight* light); // SetupLensFlare
    void FUN_142819b10(const BSLensFlareSpriteData& sprite, NiPointer<NiTexture> texture, bool defaultFlare,
                       uint32_t frameCount, uint32_t index); // SetupLensFlareSprite
    static void FUN_142819de0(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader, const BSLight* apLight);
};

void BSImagespaceShaderLensFlare::FUN_142819de0(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader,
                                               const BSLight* apLight)
{
    if (!pshader->FUN_142819560(arCamera, apLight))
        return;
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : DAT_146722bd0;
    if (!lensFlare)
        return;
    for (SpriteArray<BSLensFlareSpriteRenderData*>::iterator it = lensFlare->sprites.begin(), end = lensFlare->sprites.end(); it != end; ++it)
    {
        SpriteArray<BSLensFlareSpriteRenderData*>::iterator& spriteIter = it;
        BSLensFlareSpriteRenderData*& sprite = *spriteIter;
        if (!sprite->FUN_14281a770().m_pObject)
            continue;
        uint32_t frameCount;
        uint32_t index;
        if (apLight)
        {
            index = apLight->LensFlareIndex;
            frameCount = apLight->LensFlareFrameCount;
        }
        else
        {
            index = DAT_146722be4;
            frameCount = DAT_146722bdc;
        }
        pshader->FUN_142819b10(sprite->GetSpriteData(), sprite->FUN_14281a770(),
                               lensFlare == DAT_146722bd0, frameCount, index);
        pshader->renderer.Render(DAT_146722c18, &pshader->Param);
    }
}
}   // namespace f4m_142819de0

// @f4 0x142819f40
namespace f4m_142819f40 {
// Per-thread graphics state pointer (TLS offset 0xB20).  src: reasoned name
extern "C" __declspec(thread) void* g_146a8cb20;

// The process-wide state used when the calling thread has no state of its own.
// src: reasoned name
extern "C" void* DAT_1461ddc68;

// Read by the render-mode selection below.  src: reasoned name
extern "C" uint8_t DAT_1438c7a10;

// The settings block this routine refreshes.  src: reasoned name
struct RenderState
{
    uint32_t m_uFlags;         // 0x00
    uint8_t m_auGap04[0xb8];   // 0x04
    uint32_t m_uFieldBC;       // 0xbc
    uint32_t m_uGapC0;         // 0xc0
    uint32_t m_uGapC4;         // 0xc4
    uint32_t m_uFieldC8;       // 0xc8
    uint32_t m_uGapCC;         // 0xcc
    uint32_t m_uFieldD0;       // 0xd0
};

// The settings block of the calling thread, or of the process when the thread
// has none.  src: reasoned name
__forceinline RenderState* GetRenderState()
{
    void* base = g_146a8cb20;
    if (base != NULL)
        return (RenderState*)((char*)base + 0x1b70);
    return (RenderState*)((char*)DAT_1461ddc68 + 0x1b70);
}

// Brings the per-thread settings block up to date with the current mode.
// src: reasoned name
void RefreshRenderState()
{
    RenderState* state = GetRenderState();
    if (state->m_uFieldD0 != 1)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldD0 = 1;
    }

    state = GetRenderState();
    if (state->m_uFieldBC != 0)
    {
        state->m_uFlags |= 8;
        state->m_uFieldBC = 0;
    }

    uint32_t mode = DAT_1438c7a10 != 0 ? 5 : 0;

    state = GetRenderState();
    if (state->m_uFieldC8 != mode)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldC8 = mode;
    }
}
}   // namespace f4m_142819f40
