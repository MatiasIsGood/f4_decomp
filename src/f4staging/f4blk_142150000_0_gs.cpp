// src/f4staging/f4blk_142150000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11_1.h>
#include <math.h>

// @f4 0x142150780
namespace f4m_142150780 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Shader.h:785 (StaticShaderManager::SetFilterFill) via Src/Render/D3D1x/D3D1x_HAL.cpp, preprocessed text
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
//      reduced by tools/sfreduce-style delta reduction (library text, Shipping x64; GFX_MAX_KEYBOARD_SUPPORTED 1 / one mouse config).
// src: PC_PDB_2019 0x142150780 (module D3D1x_HAL.obj)
// Game changes versus 4.3.28 (found by diffing the game listing against the SDK build, ready/scaleform_oracle size_differs 2810 vs 2741):
//  1. D3D1x Uniform enum has no SU_gradtex (25 uniforms: UniformSet[] is 25 bytes, every SU_ id after it is one lower);
//  2. no gradient glow/bevel: ShaderDesc has no SGrad/SGrad2 shaders (shadow range ends at start+0x10201, not +0x19801) and the
//     GradientFilter branch is gone; SetUniform(SU_scolor) is unconditional and comes before SetUniform(SU_offset);
//  3. the srctex block is also skipped when shaders[pass] has bit 14 or bit 10 set (inferred from bt ecx,0xe / bt ecx,0xa);
//  4. ShaderInterfaceBase has one out-of-line SetUniform (body = the SDK's SetUniform0, Render_Shader.h:104) and no batch-uniform
//     wrapper, so every uniform store is a call to ?SetUniform@ and the SDK's inline SetUniform wrapper is absent.
// Checker: MATCH under the pack's own set /O2 /GS /MD /EHsc /GR (the unit flags set is not needed).
// Library devices (all copied from the SDK text, none invented): ListNode and Color unions (SF_List.h:37-44, Render_Color.h:154-158);
//  RefCountImplCore volatile RefCount (SF_RefCount.h:70); __forceinline = SF_INLINE on Ptr::operator-> / operator C* (SF_RefCount.h:528,530)
//  and Alg::Max (SF_Alg.h:40); __declspec(align(16)) on Matrix2x4Data<float>::M = SF_SIMD_ALIGN (Render_Matrix2x4.h:1157).
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
protected:
public:
protected:
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
public:
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    __forceinline C* operator -> ()  const        { return pObject; }
    __forceinline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
    inline void            GetRGBAFloat (float *pr, float *pg, float *pb, float *pa) const;
    inline void            GetRGBAFloat (float *prgba) const;
    inline void            GetAlphaFloat(float *pa) const;
    inline UByte           GetAlpha() const        ;
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
};
inline void        Color::GetRGBAFloat(float *pr, float *pg, float *pb, float *pa) const
{
    GetRGBFloat(pr, pg, pb);
    GetAlphaFloat(pa);
}
inline void        Color::GetRGBAFloat(float *prgba) const
{
    GetRGBAFloat(&prgba[0], &prgba[1], &prgba[2], &prgba[3]);
}
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
    *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
    *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
    *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
inline void        Color::GetAlphaFloat(float *pa) const
{
    *pa = GetAlpha()==0 ? 0 : GetAlpha() / float(255);
}
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
     void     SetIdentity();
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
private:
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
class RenderTargetData;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
typedef Rect<UInt32> ImageRect;
class Palette
{
protected:
public:
};
class ImageData
{
public:
private:
public:
};
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    inline  ImageSize       GetSize() const              { return ImgSize; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
public:
    ImageBase*               pImage;
    ImageSize                ImgSize;
};
class ImageUpdate;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const
    ;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
protected:
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0)
    ;
    virtual bool            Unmap() ;
    virtual bool    Update()
    ;
    virtual bool   Update(ImageUpdate* pupdate)
    ;
    virtual Texture*        GetTexture(TextureManager* pmanager)
    ;
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill ((UByte)(wrap|sample)) { }
    ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
};
}}
namespace Scaleform { namespace Render {
enum FilterType
{
    Filter_Blur             = 0,
    Filter_Shadow           = 1,
    Filter_Glow             = 2,
    Filter_Bevel            = 3,
    Filter_GradientGlow     = 4,
    Filter_GradientBevel    = 5,
    Filter_Blur_End         = Filter_GradientBevel,
    Filter_ColorMatrix      = 8,
    Filter_Convolution      = 9,
    Filter_DisplacementMap  = 10,
    Filter_CacheAsBitmap,
};
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform { namespace Render {
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform { namespace Render {
enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil
};
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
    friend class RenderBufferManager;
public:
protected:
    const RenderBufferType Type;
    RenderBufferManager*   pManager;
    RenderTargetData*               pRenderTargetData;
    ImageSize              BufferSize;
};
class RenderTarget : public RenderBuffer
{
public:
    const Rect<int>& GetRect() const { return ViewRect; }
    virtual Texture*    GetTexture() const  ;
protected:
    Rect<int>       ViewRect;
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum ChannelBits
    {
        Channel_Red     = 1,
        Channel_Green   = 2,
        Channel_Blue    = 4,
        Channel_Alpha   = 8,
        Channel_RGB     = Channel_Red | Channel_Green | Channel_Blue
    };
protected:
private:
};
}}
namespace Scaleform { namespace Render {
class Filter : public RefCountBase<Filter, Stat_Default_Mem>
{
public:
    FilterType GetFilterType() const { return Type; }
protected:
    FilterType Type;
};
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
protected:
    BlurFilterParams Params;
};
class BlurFilter : public BlurFilterImpl
{
public:
};
class ColorMatrixFilter : public Filter
{
public:
    static const unsigned ColorMatrixEntries = 20;
    float& operator [] (unsigned i)
    {
        ((void)0);
        ((void)0);
        return MatrixData[i];
    }
protected:
    float MatrixData[ColorMatrixEntries];
};
class DisplacementMapFilter : public Filter
{
public:
    enum DisplacementMode
    {
        DisplacementMode_Wrap,
        DisplacementMode_Clamp,
        DisplacementMode_Ignore,
        DisplacementMode_Color,
        DisplacementMode_Count
    };
    Ptr<Image>                  DisplacementMap;
    PointF                      MapPoint;
    DrawableImage::ChannelBits  ComponentX;
    DrawableImage::ChannelBits  ComponentY;
    DisplacementMode            Mode;
    float                       ScaleX, ScaleY;
    Color                       ColorValue;
};
}}
namespace Scaleform { namespace Render {
enum FilterTargets
{
    Target_Source,
    Target_Destination,
    Target_Original,
    Target_Alpha = Target_Original,
    Target_Count
};
}}
namespace Scaleform { namespace Render {
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
protected:
public:
protected:
public:
public:
protected:
public:
protected:
public:
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct Uniform
{
    enum UniformType
    {
        SU_alphatex,
        SU_boundColor,
        SU_compx,
        SU_compy,
        SU_cxadd,
        SU_cxmul,
        SU_cxmul1,
        SU_dsttex,
        SU_fsize,
        SU_mapScale,
        SU_maptex,
        SU_mipLevels,
        SU_mvp,
        SU_offset,
        SU_scale,
        SU_scolor,
        SU_scolor2,
        SU_srctex,
        SU_srctexscale,
        SU_tex,
        SU_texgen,
        SU_texscale,
        SU_textureDims,
        SU_vfmuniforms,
        SU_vfuniforms,
        SU_Count,
        SU_VertexSize = 1036,
        SU_FragSize = 52,
        SU_GeometrySize = 0,
        SU_HullSize = 0,
        SU_DomainSize = 0,
        SU_ComputeSize = 0,
        SU_TotalSize = SU_VertexSize + SU_FragSize + SU_GeometrySize + SU_HullSize + SU_DomainSize + SU_ComputeSize,
    };
};
struct UniformVar
{
    short         ShadowOffset;
    unsigned char ElementSize;
    short         Size;
};
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Box1Blur = 524288,
        ST_Box1BlurMul,
        ST_start_shadows = 655360,
        ST_end_shadows = 655360 + 0x10201, // game: no SGrad shaders (see header)
    };
};
struct VertexShaderDesc
{
    const UniformVar*          Uniforms;
};
struct FragShaderDesc
{
    const UniformVar*          Uniforms;
};
}}}
namespace Scaleform { namespace Render {
template<typename Uniforms, typename Shader>
class ShaderInterfaceBase
{
protected:
    float    UniformData[Uniforms::SU_TotalSize];
    bool     UniformSet[Uniforms::SU_Count];
    Texture* Textures[4];
    bool     PrimitiveOpen;
public:
    void BeginPrimitive()
    {
        ((void)0);
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
    	memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
    void SetUniform(const Shader& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
    {
        if (sd->pVDesc->Uniforms[var].Size)
        {
    	    memcpy(UniformData + sd->pVDesc->Uniforms[var].ShadowOffset +
                   sd->pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
        if (sd->pFDesc->Uniforms[var].Size)
        {
            memcpy(UniformData + sd->pFDesc->Uniforms[var].ShadowOffset +
                   sd->pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
        }
	    UniformSet[var] = 1;
    }
    void SetMatrix(const Shader& sd, unsigned var, const Matrix2F &m, unsigned index = 0, unsigned batch = 0)
    {
        const float *rows = &m.M[0][0];
	    SetUniform(sd, var, rows, 8, index*2, batch);
    }
    void SetCxform(const Shader& sd, const Cxform & cx, unsigned index = 0, unsigned batch = 0)
    ;
};
template<typename ShaderDesc, typename VShaderDesc,
         class Uniforms, class ShaderInterface, class NativeTexture>
class StaticShaderManager
{
public:
    typedef typename ShaderDesc::ShaderType         ShaderType;
    typedef typename ShaderInterface::Shader        Shader;
protected:
public:
    bool SetFilterFill(const Matrix2F& mvp, const Cxform & cx, const Filter* filter, Ptr<RenderTarget> * targets,
                       unsigned* shaders, unsigned pass, unsigned passCount, const VertexFormat* pvf,
                       ShaderInterface* psi)
    {
        if ( !psi->SetStaticShader( (ShaderType)shaders[pass], pvf ) )
            return false;
        psi->BeginPrimitive();
        const Shader& pso = psi->GetCurrentShaders();
        psi->SetMatrix(pso, Uniforms::SU_mvp, mvp );
        bool shadowPass = shaders[pass] >= ShaderDesc::ST_start_shadows && shaders[pass] <= ShaderDesc::ST_end_shadows;
        NativeTexture* ptexture = (NativeTexture*)targets[Target_Source]->GetTexture();
        psi->SetTexture(pso, Uniforms::SU_tex, ptexture, ImageFillMode(Wrap_Clamp, Sample_Linear));
        Matrix2F texgen;
        const Rect<int>& srect = targets[Target_Source]->GetRect();
        texgen.AppendTranslation((float)srect.x1, (float)srect.y1);
        texgen.AppendScaling((float)srect.Width() / ptexture->GetSize().Width, (float)srect.Height() / ptexture->GetSize().Height);
        psi->SetUniform(pso, Uniforms::SU_texgen, &(texgen.M[0][0]), 8);
        if ( filter->GetFilterType() <= Filter_Blur_End )
        {
            BlurFilter* blurFilter = (BlurFilter*)filter;
            const BlurFilterParams& params = blurFilter->GetParams();
            psi->SetCxform(pso, cx);
            float texscale[2];
            texscale[0] = 1.0f / ptexture->GetSize().Width;
            texscale[1] = 1.0f / ptexture->GetSize().Height;
            float fsize[4];
            float blurx = Alg::Max( 1.0f, floorf(TwipsToPixels(params.BlurX)));
            float blury = Alg::Max( 1.0f, floorf(TwipsToPixels(params.BlurY)));
            if ( shaders[pass] == ShaderDesc::ST_Box1Blur || shaders[pass] == ShaderDesc::ST_Box1BlurMul)
            {
                if ( (pass & 1) == 0 )
                {
                    fsize[0] = (blurx-1)*0.5f;
                    fsize[1] = 0;
                    fsize[3] = 1.0f / (blurx);
                    texscale[1] = 0;
                }
                else
                {
                    fsize[0] = (blury-1)*0.5f;
                    fsize[1] = 0;
                    fsize[3] = 1.0f / (blury);
                    texscale[0] = 0;
                }
            }
            else if ( pass == passCount-1 && pass != 0)
            {
                fsize[0] = 0.0f;
                fsize[1] = (blury-1)*0.5f;
                fsize[3] = 1.0f / (blury);
            }
            else
            {
                fsize[0] = (blurx-1)*0.5f;
                fsize[1] = (blury-1)*0.5f;
                fsize[3] = 1.0f / (blurx * blury);
            }
            fsize[2] = (pass == passCount-1) ? params.Strength : 1.0f;
            fsize[0] = Alg::Max<float>((float)(double(1.0e-12)), fsize[0]);
            fsize[1] = Alg::Max<float>((float)(double(1.0e-12)), fsize[1]);
            psi->SetUniform(pso, Uniforms::SU_fsize, fsize, 4 );
            psi->SetUniform(pso, Uniforms::SU_texscale, texscale, 2 );
            if ( shadowPass )
            {
                float scolors[2][4];
                float srctexscale[2];
                float offset[2];
                params.Colors[0].GetRGBAFloat(scolors[0]);
                params.Colors[1].GetRGBAFloat(scolors[1]);
                offset[0] = -TwipsToPixels(params.Offset.x);
                offset[1] = -TwipsToPixels(params.Offset.y);
                if ( !(shaders[pass] & 0x4000) && !(shaders[pass] & 0x400) && targets[Target_Original] )
                {
                    NativeTexture* psrctex = (NativeTexture*)targets[Target_Original]->GetTexture();
                    srctexscale[0] = 1.0f / (psrctex->GetSize().Width * texscale[0] );
                    srctexscale[1] = 1.0f / (psrctex->GetSize().Height * texscale[1] );
                    psi->SetUniform(pso, Uniforms::SU_srctexscale, srctexscale, 2 );
                    psi->SetTexture(pso, Uniforms::SU_srctex, psrctex, ImageFillMode(Wrap_Clamp, Sample_Linear));
                }
                psi->SetUniform(pso, Uniforms::SU_scolor, scolors[0], 4 );
                psi->SetUniform(pso, Uniforms::SU_offset, offset, 2 );
                if (filter->GetFilterType() == Filter_Bevel)
                    psi->SetUniform(pso, Uniforms::SU_scolor2, scolors[1], 4 );
            }
        }
        else if (filter->GetFilterType() == Filter_ColorMatrix)
        {
            ColorMatrixFilter& matrixFilter = *(ColorMatrixFilter*)filter;
            float matrixData[ColorMatrixFilter::ColorMatrixEntries];
            memcpy(matrixData, &matrixFilter[0], sizeof(matrixData));
            typedef char assertion_failed___FILE___911[2*!!(ColorMatrixFilter::ColorMatrixEntries == 20)-1] ;;
            for (unsigned i = 0; i < 5; i++)
            {
                matrixData[i*4+0] = matrixData[i*4+0] * cx.M[0][0] * cx.M[0][3];
                matrixData[i*4+1] = matrixData[i*4+1] * cx.M[0][1] * cx.M[0][3];
                matrixData[i*4+2] = matrixData[i*4+2] * cx.M[0][2] * cx.M[0][3];
                matrixData[i*4+3] = matrixData[i*4+3] * cx.M[0][3];
            }
            matrixData[16] = (matrixData[16] + cx.M[1][0] * 1.f/255.f) * cx.M[0][3];
            matrixData[17] = (matrixData[17] + cx.M[1][1] * 1.f/255.f) * cx.M[0][3];
            matrixData[18] = (matrixData[18] + cx.M[1][2] * 1.f/255.f) * cx.M[0][3];
            matrixData[19] = (matrixData[19] + cx.M[1][3] * 1.f/255.f) * cx.M[0][3];
            psi->SetUniform(pso, Uniforms::SU_cxadd, &(matrixData[16]), 4 );
            psi->SetUniform(pso, Uniforms::SU_cxmul, &(matrixData[0]), 16 );
        }
        else if (filter->GetFilterType() == Filter_DisplacementMap)
        {
            const DisplacementMapFilter* dmFilter = reinterpret_cast<const DisplacementMapFilter*>(filter);
            ImageFillMode fillMode(Wrap_Clamp, Sample_Linear);
            if (dmFilter->Mode == DisplacementMapFilter::DisplacementMode_Wrap)
                fillMode = ImageFillMode(Wrap_Repeat, Sample_Linear);
            NativeTexture* pmaptex = (NativeTexture*)dmFilter->DisplacementMap->GetTexture(0);
            psi->SetTexture(pso, Uniforms::SU_maptex, pmaptex, fillMode);
            float compx[4], compy[4], mapScale[4], scale[2];
            memset(compx, 0, sizeof(compx));
            memset(compy, 0, sizeof(compy));
            memset(mapScale, 0, sizeof(mapScale));
            memset(scale, 0, sizeof(scale));
            switch(dmFilter->ComponentX)
            {
            default: ((void)0);
            case DrawableImage::Channel_Red:    compx[0] = 1; break;
            case DrawableImage::Channel_Green:  compx[1] = 1; break;
            case DrawableImage::Channel_Blue:   compx[2] = 1; break;
            case DrawableImage::Channel_Alpha:  compx[3] = 1; break;
            }
            switch(dmFilter->ComponentY)
            {
            default: ((void)0);
            case DrawableImage::Channel_Red:    compy[0] = 1; break;
            case DrawableImage::Channel_Green:  compy[1] = 1; break;
            case DrawableImage::Channel_Blue:   compy[2] = 1; break;
            case DrawableImage::Channel_Alpha:  compy[3] = 1; break;
            }
            mapScale[0] = ((float)ptexture->GetSize().Width / pmaptex->GetSize().Width);
            mapScale[1] = ((float)ptexture->GetSize().Height / pmaptex->GetSize().Height);
            mapScale[2] = dmFilter->MapPoint.x / pmaptex->GetSize().Width;
            mapScale[3] = dmFilter->MapPoint.y / pmaptex->GetSize().Height;
            scale[0] = dmFilter->ScaleX / ptexture->GetSize().Width;
            scale[1] = dmFilter->ScaleY / ptexture->GetSize().Height;
            psi->SetUniform(pso, Uniforms::SU_compx, compx, 4);
            psi->SetUniform(pso, Uniforms::SU_compy, compy, 4);
            psi->SetUniform(pso, Uniforms::SU_mapScale, mapScale, 4);
            psi->SetUniform(pso, Uniforms::SU_scale, scale, 2);
            if (dmFilter->Mode == DisplacementMapFilter::DisplacementMode_Color)
            {
                float boundColor[4];
                dmFilter->ColorValue.GetRGBAFloat(boundColor);
                psi->SetUniform(pso, Uniforms::SU_boundColor, boundColor, 4);
            }
        }
        psi->Finish(1);
        return true;
    }
};
}}
namespace Scaleform { namespace Render { namespace D3D1x {
struct VertexShader
{
};
struct FragShader
{
};
struct ShaderPair
{
    const VertexShader*     pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader*       pFS;
    const FragShaderDesc*   pFDesc;
    const VertexFormat*     pVFormat;
    const ShaderPair* operator->() const ;
};
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair>
{
    HAL*                            pHal;
    ShaderPair                      CurShaders;
public:
    typedef const ShaderPair Shader;
    const Shader&       GetCurrentShaders() const { return CurShaders; }
    bool                SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
    void                SetTexture(Shader, unsigned stage, Render::Texture* ptexture, ImageFillMode fm, unsigned index = 0);
    void                Finish(unsigned meshCount);
};
}}}
namespace Scaleform { namespace Render { namespace D3D1x {
class Texture : public Render::Texture
{
public:
protected:
};
}}}
namespace Scaleform { namespace Render {
template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::SetFilterFill(const Matrix2F& mvp, const Cxform & cx, const Filter* filter, Ptr<RenderTarget> * targets,
                       unsigned* shaders, unsigned pass, unsigned passCount, const VertexFormat* pvf,
                       D3D1x::ShaderInterface* psi);
}}
}   // namespace f4m_142150780
