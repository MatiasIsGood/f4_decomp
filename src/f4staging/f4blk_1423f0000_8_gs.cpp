// src/f4staging/f4blk_1423f0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1423f81d0
namespace f4m_1423f81d0 {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1423f81d0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f81d0

// @f4 0x1423f8850
namespace f4m_1423f8850 {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_Merge;

// src: PC_PDB_2019 0x1423f8850
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f8850

// @f4 0x1423f8ed0
namespace f4m_1423f8ed0 {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_PaletteMap;

// src: PC_PDB_2019 0x1423f8ed0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423f8ed0
