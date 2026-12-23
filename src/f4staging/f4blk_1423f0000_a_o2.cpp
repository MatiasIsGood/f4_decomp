// src/f4staging/f4blk_1423f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1423fa310
namespace f4m_1423fa310 {
struct RenderImage;
struct TextureImage;
struct TextureManager;

struct RenderImageDispatch
{
    std::aligned_storage<0x1e8, 8>::type imageMethods;
    TextureManager* (*GetTextureManager)(RenderImage* image);
};

struct RenderImage
{
    const RenderImageDispatch* dispatch;
};

struct TextureImageRef
{
    const void* dispatch;
    TextureImage* image;
};

struct RenderImageRef
{
    const void* dispatch;
    RenderImage* image;
};

bool FUN_1422dc4d0(TextureImage* destination, RenderImage* source, TextureManager* manager);

bool FUN_1423fa310(TextureImageRef* destination, RenderImageRef* source)
{
    TextureManager* manager = source->image->dispatch->GetTextureManager(source->image);
    return FUN_1422dc4d0(destination->image, source->image, manager);
}
}   // namespace f4m_1423fa310

// @f4 0x1423fa350
namespace f4m_1423fa350 {
// src: PC_PDB_2019 0x1423fa350
// Scaleform::Render::DICommand_Draw::ExecuteHW (Render_DrawableImage_HW.cpp): draws a tree root into a drawable image,
// suspending the HAL display that is in progress and restoring it with the old viewport afterwards.

namespace Scaleform
{
namespace Render
{
    class TreeRoot;
    class DrawableImage;

    class Color
    {
    public:
        Color(unsigned int auiRaw) : Raw(auiRaw) {}
        Color(const Color& arColor) : Raw(arColor.Raw) {}

        unsigned int Raw;
    };

    class Viewport
    {
    public:
        Viewport(const Viewport& src) :
            BufferWidth(src.BufferWidth), BufferHeight(src.BufferHeight), Left(src.Left), Top(src.Top),
            Width(src.Width), Height(src.Height), Flags(src.Flags)
        {
            ScissorLeft = src.ScissorLeft;
            ScissorTop = src.ScissorTop;
            ScissorWidth = src.ScissorWidth;
            ScissorHeight = src.ScissorHeight;
        }

        int BufferWidth;
        int BufferHeight;
        int Left;
        int Top;
        int Width;
        int Height;
        int ScissorLeft;
        int ScissorTop;
        int ScissorWidth;
        int ScissorHeight;
        unsigned int Flags;
    };

    enum BlendMode
    {
        Blend_None = 0,
        Blend_Normal = 1
    };

    enum HALStateFlags
    {
        HS_InDisplay = 0x08
    };

    namespace ContextImpl
    {
        class RenderNotify;
    }

    class Renderer2D
    {
    public:
        ContextImpl::RenderNotify* GetContextNotify() const;
        void FUN_142142230(TreeRoot* apRoot);  // Renderer2D::Display(TreeRoot*)
    };

    class HAL
    {
    public:
        virtual ~HAL();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
        virtual void PopRenderTarget(unsigned int auiFlags);

        void BeginDisplay(Color aBackgroundColor, const Viewport& arViewport);
        void EndDisplay();
        void applyBlendMode(BlendMode aMode, bool abSourceAc, bool abForceAc);

        unsigned char Pad08[8];
        unsigned int HALState;
        unsigned char Pad14[0x2f0 - 0x14];
        Viewport VP;
    };

    class DrawableImageContext
    {
    public:
        virtual ~DrawableImageContext();
        virtual void OnCapture(ContextImpl::RenderNotify* apNotify);

        void AddTreeRootToKillList(TreeRoot* apRoot);
    };

    struct DICommandContext
    {
        Renderer2D* pR2D;
        HAL* pHAL;
    };

    class DICommand_Draw
    {
    public:
        virtual void ExecuteHW(DICommandContext& context) const;

        DrawableImage* pImage;
        TreeRoot* pRoot;
    };

    class DrawableImage
    {
    public:
        unsigned char Pad00[0xb0];
        DrawableImageContext* pContext;
    };

    void DICommand_Draw::ExecuteHW(DICommandContext& context) const
    {
        DrawableImageContext* dicontext = pImage->pContext;
        dicontext->OnCapture(context.pR2D->GetContextNotify());

        Viewport oldVP = context.pHAL->VP;
        bool inDisplay = false;
        if (context.pHAL->HALState & HS_InDisplay)
        {
            inDisplay = true;
            context.pHAL->EndDisplay();
        }
        context.pHAL->PopRenderTarget(3);
        context.pHAL->applyBlendMode(Blend_Normal, true, true);
        context.pR2D->FUN_142142230(pRoot);
        if (inDisplay)
            context.pHAL->BeginDisplay(Color(0), oldVP);
        dicontext->AddTreeRootToKillList(pRoot);
    }
}
}
}   // namespace f4m_1423fa350

// @f4 0x1423faa60
namespace f4m_1423faa60 {
struct Cls_1423faa60 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
};

struct Cls_1423faa60_arg2 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void* FUN_1423faa60(Cls_1423faa60* self, Cls_1423faa60_arg2* arg2, void** out, void* r9)
{
    void* v1 = self->unk10;
    void** vtbl1 = *reinterpret_cast<void***>(v1);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl1[0x1a])(v1);
    void** vtbl2 = *reinterpret_cast<void***>(r);
    void* res1 = reinterpret_cast<void*(*)(void*)>(vtbl2[3])(r);
    *out = res1;

    void* v2 = self->unk30;
    void** vtbl3 = *reinterpret_cast<void***>(v2);
    void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl3[0x1a])(v2);
    void** vtbl4 = *reinterpret_cast<void***>(r2);
    void* res2 = reinterpret_cast<void*(*)(void*)>(vtbl4[3])(r2);
    out[1] = res2;

    void* v3 = arg2->unk08;
    void** vtbl5 = *reinterpret_cast<void***>(v3);
    return reinterpret_cast<void*(*)(void*, void**, void*)>(vtbl5[0x35])(v3, out, r9);
}
}   // namespace f4m_1423faa60
