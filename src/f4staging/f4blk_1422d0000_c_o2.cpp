// src/f4staging/f4blk_1422d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422dc0f0
namespace f4m_1422dc0f0 {
struct Owner_1422dc0f0
{
    uint8_t unk00[0xb8];
    void* unkB8;
};

struct Handler_1422dc0f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

void FUN_1422dc0f0(Owner_1422dc0f0* owner, int mode)
{
    if (mode == 1)
    {
        Handler_1422dc0f0* handler = (Handler_1422dc0f0*)owner->unkB8;
        if (handler != 0)
            handler->unk10();
        owner->unkB8 = 0;
    }
}
}   // namespace f4m_1422dc0f0

// @f4 0x1422dc4d0
namespace f4m_1422dc4d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::createTextureFromManager
//      Kernel/SF_Alg.h (Max, UpperPowerOfTwo)
// src: PC_PDB_2019 0x1422dc4d0

namespace Scaleform {

typedef unsigned int   UInt32;
typedef unsigned short UInt16;

namespace Alg
{
    template<typename T> inline const T Max(const T a, const T b) { return (a < b) ? b : a; }
    template<typename T> inline const T UpperPowerOfTwo(T val)
    {
        T n(1);
        while (n < val)
            n *= T(2);
        return n;
    }
    template<> inline const UInt32 UpperPowerOfTwo(UInt32 val)
    {
        val--;
        val |= val >> 1;
        val |= val >> 2;
        val |= val >> 4;
        val |= val >> 8;
        val |= val >> 16;
        val++;
        return val;
    }
}

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
};

namespace Render {

typedef int ImageFormat;

enum ImageUse
{
    ImageUse_RenderTarget    = 0x0080,
    ImageUse_MapRenderThread = 0x0400
};

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    void SetWidth(T w) { Width = w; }
    void SetHeight(T h) { Height = h; }
};
typedef Size<UInt32> ImageSize;

class RenderTarget { public: virtual void r0(); virtual void r1(); virtual void Release(); };
class Image;
class ImageBase;
class Texture;

class TextureManager
{
public:
    virtual void t0();
    virtual Texture* CreateTexture(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                                   unsigned use, ImageBase* pimage, Image* image = 0);
    virtual void t2(); virtual void t3();
    virtual bool IsNonPow2Supported(ImageFormat format, UInt16 use);
    virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9();
    virtual void t10(); virtual void t11(); virtual void t12();
    virtual ImageFormat GetDrawableImageFormat();
};

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
};

class ImageBase { public: virtual ~ImageBase(); };

class Image : public ImageBase
{
public:
    char pad[0x20];
    void initTexture_NoAddRef(Texture* ptexture);
};

class DrawableImage : public Image
{
public:
    char        listNode[16];
    ImageFormat Format;
    ImageSize   ISize;
    char        pad1[0xa8 - 0x44];
    Ptr<ImageBase>   pDelegateImage;
    char        pad2[8];
    Ptr<RenderTarget> pRT;
    char        pad3[16];
    bool createTextureFromManager(HAL* phal, TextureManager* tmanager);
};

bool DrawableImage::createTextureFromManager(HAL* phal, TextureManager* tmanager)
{
    ImageSize texSize = ImageSize(Alg::Max<unsigned>(ISize.Width, 1u), Alg::Max<unsigned>(ISize.Height, 1u));

    bool forcePOT = !tmanager->IsNonPow2Supported(tmanager->GetDrawableImageFormat(), ImageUse_RenderTarget|ImageUse_MapRenderThread);

    if (forcePOT)
    {
        texSize.SetWidth(Alg::UpperPowerOfTwo(texSize.Width));
        texSize.SetHeight(Alg::UpperPowerOfTwo(texSize.Height));
    }

    Texture* texture =
        tmanager->CreateTexture(Format, 1, texSize,
                                ImageUse_RenderTarget|ImageUse_MapRenderThread,
                                pDelegateImage ? pDelegateImage.GetPtr() : this);
    if (!texture)
        return false;
    initTexture_NoAddRef(texture);

    pRT = *phal->CreateRenderTarget(texture, false);
    if (!pRT)
        return false;

    return true;
}

}}
}   // namespace f4m_1422dc4d0

// @f4 0x1422dcad0
namespace f4m_1422dcad0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x67];
    Object2* mc0; // +0xc0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned char ma; // +0xa
};

unsigned char FUN_1423270f0(void*, int);
void FUN_1423271e0(void*);
void FUN_1423274e0(void*, int);

void* FUN_1422dcad0(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        if (apArg1->mc0->ma != 0)
        {
            if (apArg1->mc0->m0 != 0)
            {
                if ((FUN_1423270f0(apArg1->mc0->m0, 1)) != 0)
                {
                    if (apArg1->mc0->ma != 0)
                    {
                        if (apArg1->mc0->m0 != 0)
                        {
                            FUN_1423274e0(apArg1->mc0->m0, 1);
                        }
                    }
                }
            }
        }
    }
    if (apArg1->mc0 != 0)
    {
        FUN_1423271e0(apArg1->mc0);
    }
    apArg1->mc0 = 0;
    return &apArg1->m58;
}
}   // namespace f4m_1422dcad0

// @f4 0x1422dcdd0
namespace f4m_1422dcdd0 {
// src: PC_PDB_2019 0x1422dcdd0
// Scaleform::Render::DrawableImage::isMapped
// Tells whether the image currently holds mapped system memory.

namespace Scaleform
{
namespace Render
{
    class DrawableImage
    {
    protected:
        bool isMapped() const;

    private:
        // The Render::Image base and the DrawableImage list node that precede the
        // state word in the object; this accessor reads only the state word.
        unsigned char m_inheritedState[0x44];
        volatile unsigned int DrawableImageState;   // 0x44
    };
}
}

bool Scaleform::Render::DrawableImage::isMapped() const
{
    return (DrawableImageState & 3) != 0;
}
}   // namespace f4m_1422dcdd0
