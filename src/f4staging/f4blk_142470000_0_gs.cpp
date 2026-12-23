// src/f4staging/f4blk_142470000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424700a0
namespace f4m_1424700a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace Scaleform {
namespace Render {

struct VertexFormat;

template <class T> class Matrix2x4 {
    T M[2][4];
};

extern "C" const VertexFormat DAT_143872f80;
extern "C" const Matrix2x4<float> DAT_1436d4300;

struct VectorVertex {
    int16_t X, Y;
    uint32_t Color;
    uint16_t Factors;
};

class VertexOutput {
public:
    struct Fill {
        unsigned VertexCount, IndexCount;
        const VertexFormat* pFormat;
        const void* pFillData;
        const void* pMeshData;
    };

    virtual ~VertexOutput();
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2x4<float>& vertexMatrix);
    virtual void EndOutput();
    virtual void SetVertices(unsigned fillIndex, unsigned offset, void* vertices, unsigned count);
    virtual void SetIndices(unsigned fillIndex, unsigned offset, uint16_t* indices, unsigned count);
};

class TextMeshProvider {
    bool generateNullVectorMesh_1424700a0(VertexOutput* output);
};

// src: PC_PDB_2019 0x1424700a0
bool TextMeshProvider::generateNullVectorMesh_1424700a0(VertexOutput* output)
{
    VectorVertex vertex = {0, 0, 0, 0};
    uint16_t indices[3];
    indices[0] = indices[1] = indices[2] = 0;
    VertexOutput::Fill fill = {1, 3, &DAT_143872f80, nullptr, nullptr};
    if (!output->BeginOutput(&fill, 1, DAT_1436d4300))
        return false;
    output->SetVertices(0, 0, &vertex, 1);
    output->SetIndices(0, 0, indices, 3);
    output->EndOutput();
    return true;
}

}
}
}   // namespace f4m_1424700a0

// @f4 0x142470180
namespace f4m_142470180 {
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:843

namespace Scaleform { namespace Render {

typedef uint16_t UInt16;
typedef uint32_t UInt32;

struct VertexFormat;

template<class T> class Point {
public:
    T x, y;
    Point(T px, T py) : x(px), y(py) {}
};
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template <class T> class RectData { public: T x1, y1, x2, y2; };
template<> class RectData<float> { public: __declspec(align(16)) float x1; float y1, x2, y2; };

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, tl.x + sz.Width, tl.y + sz.Height); }
    inline void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }
    inline bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline bool Intersects(const Rect<T>& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline Rect<T>& Intersect(T left, T top, T right, T bottom)
    {
        Rect<T> r(left, top, right, bottom);
        if (!Intersects(r))
        {
            Clear();
            return *this;
        }
        x1 = (x1 > r.x1) ? x1 : r.x1;
        x2 = (x2 > r.x2) ? r.x2 : x2;
        y1 = (y1 > r.y1) ? y1 : r.y1;
        y2 = (y2 > r.y2) ? r.y2 : y2;
        return *this;
    }
    inline Rect<T>& Intersect(const Rect<T>& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};

typedef Rect<float> RectF;

class Matrix2F
{
public:
    float M[2][4];
};

extern const Matrix2F DAT_1436d4300;
extern const VertexFormat DAT_1438a2ee0;
extern const VertexFormat DAT_1438a3020;

enum ImageFormat
{
    Image_None = 0,
    Image_A8 = 9
};

class Image
{
public:
    virtual ~Image();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual ImageFormat GetFormat() const = 0;
};

struct TextureGlyph
{
    uint8_t pad_00[0x10];
    Image* pImage;
    uint8_t pad_18[0x08];
    RectF UvBounds;
};

struct GlyphTextureEnt
{
    float Coord[4];
    const TextureGlyph* pGlyph;
};

struct TextMeshEntry
{
    UInt16 LayerType;
    UInt16 TextureId;
    UInt32 mColor;
    void* pFill;
    GlyphTextureEnt PackedData;
};

struct TextMeshLayer
{
    int Type;
    unsigned Start;
    unsigned Count;
};

struct RasterGlyphVertex
{
    float x, y;
    UInt32 Clr;
    float u, v;

    RasterGlyphVertex() {}
    void Set(float x_, float y_, float u_, float v_, UInt32 color)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
        Clr = color;
    }
};

struct ImageGlyphVertex
{
    float x, y;
    float u, v;

    void Set(float x_, float y_, float u_, float v_)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
    }
};

class VertexOutput
{
public:
    struct Fill
    {
        unsigned VertexCount;
        unsigned IndexCount;
        const VertexFormat* pFormat;
        unsigned FillIndex0, FillIndex1;
        unsigned MergeFlags;
        unsigned MeshIndex;
    };

    virtual ~VertexOutput() {}
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount,
                             const Matrix2F& vertexMatrix = DAT_1436d4300) = 0;
    virtual void EndOutput() = 0;
    virtual void SetVertices(unsigned fillIndex, unsigned vertexOffset,
                             void* pvertices, unsigned vertexCount) = 0;
    virtual void SetIndices(unsigned fillIndex, unsigned indexOffset,
                            UInt16* pindices, unsigned indexCount) = 0;
};

template <class T>
struct ArrayDH
{
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    const T& operator[](size_t i) const { return Data[i]; }
};

class TextMeshProvider
{
private:
    enum { BF_Clip = 8 };
    bool clipGlyphRect(RectF& chr, RectF& tex) const;
    bool generateNullVectorMesh(VertexOutput* verOut);

public:
    bool generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer);

    uint8_t pad_00[0x20];
    unsigned Flags;
    uint8_t pad_24[0x24];
    ArrayDH<TextMeshEntry> Entries;
    uint8_t pad_60[0x50];
    RectF ClipBox;
};

// @f4-second-body 0x14246f4f0
bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }
        if (clippedChr != chr)
        {
            RectF clippedTex = tex;
            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();
            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();
            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();
            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();
            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}

bool TextMeshProvider::generatePackedMesh(VertexOutput* verOut, const TextMeshLayer& layer)
{
    enum { GlyphChunkSize = 64 };

    RasterGlyphVertex verA8[GlyphChunkSize * 4];
    ImageGlyphVertex  verC32[GlyphChunkSize * 4];
    UInt16 indices[GlyphChunkSize * 6];

    unsigned totalGlyphs = layer.Count;
    VertexOutput::Fill vfillA8 = { 4 * totalGlyphs, 6 * totalGlyphs, &DAT_1438a2ee0, 0, 0, 0 };
    VertexOutput::Fill vfillC32 = { 4 * totalGlyphs, 6 * totalGlyphs, &DAT_1438a3020, 0, 0, 0 };

    bool a8 = Entries[layer.Start].PackedData.pGlyph->pImage->GetFormat() == Image_A8;

    if (!verOut->BeginOutput(a8 ? &vfillA8 : &vfillC32, 1))
        return false;

    unsigned i = 0;
    unsigned glyphCount = 0;
    unsigned glyphOffset = 0;
    for (i = 0; i < totalGlyphs; ++i)
    {
        if (glyphCount >= GlyphChunkSize)
        {
            verOut->SetVertices(0, glyphOffset * 4, a8 ? (void*)verA8 : (void*)verC32, GlyphChunkSize * 4);
            verOut->SetIndices(0, glyphOffset * 6, indices, GlyphChunkSize * 6);
            glyphCount = 0;
            glyphOffset += GlyphChunkSize;
        }
        const TextMeshEntry& ent = Entries[i + layer.Start];
        const GlyphTextureEnt& pak = ent.PackedData;
        RectF tex = pak.pGlyph->UvBounds;
        UInt32 c = ent.mColor;

        unsigned verIdx = glyphCount * 4;
        unsigned indIdx = glyphCount * 6;
        unsigned idx = i * 4;
        RectF chr(pak.Coord[0], pak.Coord[1], pak.Coord[2], pak.Coord[3]);

        clipGlyphRect(chr, tex);

        if (a8)
        {
            verA8[verIdx + 0].Set(chr.x1, chr.y1, tex.x1, tex.y1, c);
            verA8[verIdx + 1].Set(chr.x2, chr.y1, tex.x2, tex.y1, c);
            verA8[verIdx + 2].Set(chr.x2, chr.y2, tex.x2, tex.y2, c);
            verA8[verIdx + 3].Set(chr.x1, chr.y2, tex.x1, tex.y2, c);
        }
        else
        {
            verC32[verIdx + 0].Set(chr.x1, chr.y1, tex.x1, tex.y1);
            verC32[verIdx + 1].Set(chr.x2, chr.y1, tex.x2, tex.y1);
            verC32[verIdx + 2].Set(chr.x2, chr.y2, tex.x2, tex.y2);
            verC32[verIdx + 3].Set(chr.x1, chr.y2, tex.x1, tex.y2);
        }
        indices[indIdx + 0] = UInt16(idx + 0);
        indices[indIdx + 1] = UInt16(idx + 1);
        indices[indIdx + 2] = UInt16(idx + 2);
        indices[indIdx + 3] = UInt16(idx + 2);
        indices[indIdx + 4] = UInt16(idx + 3);
        indices[indIdx + 5] = UInt16(idx + 0);
        ++glyphCount;
    }

    if (glyphCount)
    {
        verOut->SetVertices(0, glyphOffset * 4, a8 ? (void*)verA8 : (void*)verC32, glyphCount * 4);
        verOut->SetIndices(0, glyphOffset * 6, indices, glyphCount * 6);
    }
    else
    {
        generateNullVectorMesh(verOut);
    }

    verOut->EndOutput();
    return true;
}

}}
}   // namespace f4m_142470180

// @f4 0x142470640
namespace f4m_142470640 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142470640
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
template<class T>
class AtomicValueBase
{
};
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline bool IsEmpty() const    ;
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& Intersect(const Rect<T> &r)      ;
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    DAT_1436d4300;
};
typedef Matrix2x4<float> Matrix2F;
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
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class RenderNotify
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::DAT_1436d4300) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct TextNotifier;
struct GlyphRasterEnt
{
    float            Coord[4];
    const GlyphNode* pGlyph;
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TextMeshEntry
{
    UInt16              LayerType;
    UInt32              mColor;
    Ptr<PrimitiveFill>  pFill;
    TextEntryUnion      EntryData;
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    enum BatchFlags
    {
        BF_Valid           = 0x0001,
        BF_InUseList       = 0x0002,
        BF_InPinList       = 0x0004,
        BF_Clip            = 0x0008,
        BF_Creating        = 0x0010,
        BF_Created         = 0x0020,
        BF_HasVectorGlyphs = 0x0040,
        BF_HasUnderlines   = 0x0080,
        BF_HasMask         = 0x0100,
        BF_DistField       = 0x0200,
    };
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool clipGlyphRect(RectF& chr, RectF& tex) const;
    bool generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer);
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    RectF                ClipBox;
};
}}
namespace Scaleform { namespace Render {
struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    bool     FenceWaitOnFullCache;
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
class HALNotify : public ListNode<HALNotify>
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphSlot;
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
struct RasterGlyphVertex
{
    float   x,y;
    UInt32  Clr;
    float   u,v;
    void    Set(float x_, float y_, float u_, float v_, UInt32 color)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
        Clr = color;
    }
    static VertexFormat  DAT_1438a2ee0;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    float GetScaleU() const { return ScaleU; }
    float GetScaleV() const { return ScaleV; }
private:
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14246f4f0
bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }
        if (clippedChr != chr)
        {
            RectF clippedTex = tex;
            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();
            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();
            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();
            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();
            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}
bool TextMeshProvider::generateRasterMesh(VertexOutput* verOut, const TextMeshLayer& layer)
{
    enum { GlyphChunkSize = 64 };
    RasterGlyphVertex vertices[GlyphChunkSize * 4];
    UInt16 indices[GlyphChunkSize * 6];
    unsigned totalGlyphs = layer.Count;
    VertexOutput::Fill vfill = { 4 * totalGlyphs, 6 * totalGlyphs, &RasterGlyphVertex::DAT_1438a2ee0, 0, 0, 0 };
    float scaleU = pCache->GetScaleU();
    float scaleV = pCache->GetScaleV();
    if (!verOut->BeginOutput(&vfill, 1))
        return false;
    unsigned i = 0;
    unsigned glyphCount = 0;
    unsigned glyphOffset = 0;
    for(i = 0; i < totalGlyphs; ++i)
    {
        if(glyphCount >= GlyphChunkSize)
        {
            verOut->SetVertices(0, glyphOffset*4, vertices, GlyphChunkSize * 4);
            verOut->SetIndices(0, glyphOffset*6, indices, GlyphChunkSize * 6);
            glyphCount = 0;
            glyphOffset += GlyphChunkSize;
        }
        const TextMeshEntry& ent = Entries[i+layer.Start];
        const GlyphRasterEnt& ras = ent.EntryData.RasterData;
        const GlyphRect& r = ras.pGlyph->mRect;
        UInt32 c = ent.mColor;
        unsigned verIdx = glyphCount*4;
        unsigned indIdx = glyphCount*6;
        unsigned idx = i*4;
        RectF chr(ras.Coord[0], ras.Coord[1], ras.Coord[2], ras.Coord[3]);
        float texX1 = (r.x + 1) * scaleU;
        float texY1 = (r.y + 1) * scaleV;
        float texX2 = texX1 + (r.w - 2) * scaleU;
        float texY2 = texY1 + (r.h - 2) * scaleV;
        RectF tex(texX1, texY1, texX2, texY2);
        clipGlyphRect(chr, tex);
        vertices[verIdx+0].Set(chr.x1, chr.y1, tex.x1, tex.y1, c);
        vertices[verIdx+1].Set(chr.x2, chr.y1, tex.x2, tex.y1, c);
        vertices[verIdx+2].Set(chr.x2, chr.y2, tex.x2, tex.y2, c);
        vertices[verIdx+3].Set(chr.x1, chr.y2, tex.x1, tex.y2, c);
        indices[indIdx+0] = UInt16(idx+0);
        indices[indIdx+1] = UInt16(idx+1);
        indices[indIdx+2] = UInt16(idx+2);
        indices[indIdx+3] = UInt16(idx+2);
        indices[indIdx+4] = UInt16(idx+3);
        indices[indIdx+5] = UInt16(idx+0);
        ++glyphCount;
    }
    if(glyphCount)
    {
        verOut->SetVertices(0, glyphOffset*4, vertices, glyphCount * 4);
        verOut->SetIndices(0, glyphOffset*6, indices, glyphCount * 6);
    }
    else
    {
        return generateNullVectorMesh(verOut);
    }
    verOut->EndOutput();
    return true;
}
}}
}   // namespace f4m_142470640

// @f4 0x142470a30
namespace f4m_142470a30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142470a30
extern "C" float floorf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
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
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:90 (Identity at 0x1436d4300)
    static Matrix2x4    DAT_1436d4300;
    inline Matrix2x4();
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4    GetInverse() const;
    inline void			Transform(T* x, T* y) const;
};
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:389
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:511
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::GetInverse() const
{
    Matrix2x4<T> m;
    m.SetInverse( *this );
    return m;
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:535
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
// src: Scaleform GFx 4.3.28 Src/Render/Render_Matrix2x4.h:726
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
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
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
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class HAL;
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::MatrixPool;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
    };
};
class MatrixPool : public RefCountBase<MatrixPool, StatRender_MatrixPool_Mem>,
                   public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
struct VertexXY16iCF32
{
    SInt16  x,y;
    UInt32  Color;
    UInt8   Factors[4];
    static VertexFormat  DAT_143872f80;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2);
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon);
}}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class VertexOutput
{
public:
    virtual ~VertexOutput() ;
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0, FillIndex1;
        unsigned            MergeFlags;
        unsigned            MeshIndex;
    };
    virtual bool    BeginOutput(const Fill* fills, unsigned fillCount,
                                const Matrix2F& vertexMatrix = Matrix2F::DAT_1436d4300) = 0;
    virtual void    EndOutput() = 0;
    virtual void    SetVertices(unsigned fillIndex, unsigned vertexOffset,
                                void* pvertices, unsigned vertexCount) = 0;
    virtual void    SetIndices(unsigned fillIndex, unsigned indexOffset,
                               UInt16* pindices, unsigned indexCount) = 0;
};
enum MeshGenFlags
{
    Mesh_EdgeAA       = 0x0001,
    Mesh_Mask         = 0x0002,
    Mesh_Scale9       = 0x0008,
};
}}
namespace Scaleform { namespace Render {
// src: Scaleform GFx 4.3.28 Src/Render/Render_TessDefs.h:27-65
enum TessStyleFlags
{
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020
};
inline unsigned TessGetAlpha(unsigned flags)         { return (flags     ) & 3; }
inline unsigned TessGetFactor(unsigned flags)        { return (flags >> 2) & 3; }
inline unsigned TessGetUsedStyle(unsigned flags)     { return (flags & TessStyleUseColor2) >> 5; }
inline unsigned TessStyleMixesColors(unsigned flags) { return (flags & TessStyleMixColors); }
struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};
struct VertexBasic
{
};
struct PathBasic
{
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const = 0;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const = 0;
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshKeySetHandle
{
    friend class MeshKeyManager;
};
}}
namespace Scaleform { namespace Render {
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
private:
    struct VertexCountType
    {
        unsigned VStart;
        unsigned IStart;
        VertexCountType() : VStart(0), IStart(0) {}
    };
    void setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut, const Matrix2F& mtx, const float* coord,
                           UInt32 fillColor, UInt32 borderColor, unsigned meshGenFlags);
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
enum HALNotifyType
{
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual void OnHALEvent(HALNotifyType type) = 0;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool) ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        FinalizePath(unsigned closeFlag, unsigned, bool, bool);
    virtual void        ClosePath() ;
    virtual void        Transform(const Matrix2F&) ;
    virtual Matrix2F    StretchTo(float, float, float, float) ;
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount() const ;
    virtual unsigned    GetMeshVertexCount(unsigned) const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned, TessMesh*) const ;
    virtual unsigned    GetVertices(TessMesh*, TessVertex*, unsigned) const ;
    virtual void        GetTrianglesI16(unsigned, UInt16*, unsigned, unsigned) const ;
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
    };
    struct OuterEdgeType
    {
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
    };
public:
    void        SetFillRule(FillRuleType f);
    void        SetToleranceParam(const ToleranceParams& param);
    void        SetEdgeAAWidth(CoordType w);
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex);
    void        Tessellate(bool autoSplitMeshes=false);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetMeshCount() const                        ;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
    unsigned            GetVertexCount()  const ;
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        InvasiveMerge;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
    int                                         FakeVar;
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
    CoordType                       MinX;
    CoordType                       MinY;
    CoordType                       MaxX;
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
    };
    struct SrcEdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct HorizontalEdgeType
    {
    };
    struct FanEdgeType
    {
    };
public:
    virtual void Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const ;
    virtual unsigned    GetMeshCount()   const ;
    virtual unsigned    GetMeshVertexCount(unsigned)  const ;
    virtual unsigned    GetMeshTriangleCount(unsigned) const ;
    virtual void        GetMesh(unsigned meshIdx, TessMesh* mesh) const;
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const;
    virtual void        GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};
}}
namespace Scaleform { namespace Render {
struct MeshGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    LinearHeap      Heap3;
    LinearHeap      Heap4;
    Tessellator     mTess;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    Hairliner       mHairliner;
    StrokerAA       mStrokerAA;
    void Clear();
};
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
    MeshGenerator           MeshGen;
    StrokeGenerator         StrokeGen;
    ToleranceParams         Tolerances;
public:
    MeshGenerator*          GetMeshGen()          { return &MeshGen; }
    const ToleranceParams&  GetToleranceParams() const { return Tolerances; }
};
// src: Scaleform GFx 4.3.28 Src/Render/Renderer2DImpl.h:136 (Factors[4] at 0x142eead34)
extern const UInt8 DAT_142eead34[4];
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x142471fb0
void TextMeshProvider::setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount)
{
    enum { ChunkSize = 64 };
    TessVertex tessVer[ChunkSize];
    VertexXY16iCF32 vertices[ChunkSize];
    UInt16 tri[ChunkSize * 3];
    TessMesh tessMesh;
    tess->GetMesh(0, &tessMesh);
    unsigned retVer;
    while((retVer = tess->GetVertices(&tessMesh, tessVer, ChunkSize)) > 0)
    {
        unsigned j;
        for(j = 0; j < retVer; ++j)
        {
            const TessVertex& tv = tessVer[j];
            VertexXY16iCF32&  mv = vertices[j];
            mv.x = (SInt16)floorf((tv.x < 0) ? tv.x-0.5f : tv.x+0.5f);
            mv.y = (SInt16)floorf((tv.y < 0) ? tv.y-0.5f : tv.y+0.5f);
            UInt32 c1, c2;
            if (TessStyleMixesColors(tv.Flags))
            {
                c1 = colors[tv.Styles[0]-1];
                c2 = colors[tv.Styles[1]-1];
                mv.Color = ((c1 & 0xFEFEFEFE) >> 1) | ((c2 & 0xFEFEFEFE) >> 1);
            }
            else
            {
                mv.Color = colors[tv.Styles[TessGetUsedStyle(tv.Flags)]-1];
            }
            mv.Factors[0] = DAT_142eead34[TessGetAlpha(tv.Flags)];
            mv.Factors[1] = DAT_142eead34[TessGetFactor(tv.Flags)];
        }
        verOut->SetVertices(0, verCount.VStart, vertices, retVer);
        verCount.VStart += retVer;
    }
    unsigned start = 0;
    unsigned nTri = tess->GetMeshTriangleCount(0);
    while (start < nTri)
    {
        unsigned retTri = ChunkSize;
        if (start + retTri > nTri)
        {
            retTri = nTri - start;
            if (retTri == 0) break;
        }
        tess->GetTrianglesI16(0, tri, start, retTri);
        verOut->SetIndices(0, verCount.IStart*3, tri, retTri*3);
        start += retTri;
        verCount.IStart += retTri;
    }
}
struct CornerVertex
{
    float x, y;
    CornerVertex(float x_, float y_) : x(x_), y(y_) {}
};
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:627 (calcMiter<CornerVertex> at 0x142469040)
// src: Scaleform GFx 4.3.28 Src/Render/Render_TextMeshProvider.cpp:627 (static calcMiter<CornerVertex>; the game keeps it out of line at 0x142469040 and the symbol map has no name for it)
void FUN_142469040(const CornerVertex v0, const CornerVertex v1, const CornerVertex v2, float width, float* x, float* y);
bool TextMeshProvider::generateRectangle(Renderer2DImpl* ren, VertexOutput* verOut,
                                         const Matrix2F& mtx, const float* coord,
                                         UInt32 fillColor, UInt32 borderColor,
                                         unsigned meshGenFlags)
{
    UInt32 colors[2] = { fillColor, borderColor };
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();
    gen->mTess.SetFillRule(Tessellator::FillNonZero);
    gen->mTess.SetToleranceParam(ren->GetToleranceParams());
    const ToleranceParams param = ren->GetToleranceParams();
    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);
    gen->mTess.SetEdgeAAWidth(edgeAA ? param.EdgeAAScale * 0.5f : 0.0f);
    float coordTr[8] =
    {
        coord[0], coord[1],
        coord[2], coord[1],
        coord[2], coord[3],
        coord[0], coord[3]
    };
    mtx.Transform(coordTr+0, coordTr+1);
    mtx.Transform(coordTr+2, coordTr+3);
    mtx.Transform(coordTr+4, coordTr+5);
    mtx.Transform(coordTr+6, coordTr+7);
    if (fillColor)
    {
        gen->mTess.AddVertex(coordTr[0], coordTr[1]);
        gen->mTess.AddVertex(coordTr[2], coordTr[3]);
        gen->mTess.AddVertex(coordTr[4], coordTr[5]);
        gen->mTess.AddVertex(coordTr[6], coordTr[7]);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 1, false, false);
    }
    if (borderColor)
    {
        gen->mTess.AddVertex(coordTr[0], coordTr[1]);
        gen->mTess.AddVertex(coordTr[2], coordTr[3]);
        gen->mTess.AddVertex(coordTr[4], coordTr[5]);
        gen->mTess.AddVertex(coordTr[6], coordTr[7]);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 2, false, false);
        float x, y;
        CornerVertex v1(coordTr[0], coordTr[1]);
        CornerVertex v2(coordTr[2], coordTr[3]);
        CornerVertex v3(coordTr[4], coordTr[5]);
        CornerVertex v4(coordTr[6], coordTr[7]);
        FUN_142469040(v2, v1, v4, 1, &x, &y); gen->mTess.AddVertex(x, y);
        FUN_142469040(v1, v4, v3, 1, &x, &y); gen->mTess.AddVertex(x, y);
        FUN_142469040(v4, v3, v2, 1, &x, &y); gen->mTess.AddVertex(x, y);
        FUN_142469040(v3, v2, v1, 1, &x, &y); gen->mTess.AddVertex(x, y);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, 2, false, false);
    }
    gen->mTess.Tessellate(false);
    gen->mTess.Transform(mtx.GetInverse());
    Matrix m16i = gen->mTess.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);
    VertexOutput::Fill vfill = { gen->mTess.GetMeshVertexCount(0),
                                 gen->mTess.GetMeshTriangleCount(0) * 3,
                                 &VertexXY16iCF32::DAT_143872f80, 0, 0, 0 };
    if (vfill.VertexCount == 0)
        return generateNullVectorMesh(verOut);
    bool ret = verOut->BeginOutput(&vfill, 1, m16i);
    if (ret)
    {
        VertexCountType verCount;
        setMeshData(&gen->mTess, verOut, colors, verCount);
        verOut->EndOutput();
    }
    gen->Clear();
    return ret;
}
// @f4-second-body 0x14246ffc0
bool TextMeshProvider::generateNullVectorMesh(VertexOutput* verOut)
{
    VertexXY16iCF32 ver[1];
    UInt16          tri[3];
    ver[0].x = 0;
    ver[0].y = 0;
    ver[0].Color = 0;
    ver[0].Factors[0] = 0;
    ver[0].Factors[1] = 0;
    tri[0] = tri[1] = tri[2] = 0;
    VertexOutput::Fill vfill;
    vfill.VertexCount = 1;
    vfill.IndexCount  = 3;
    vfill.pFormat     = &VertexXY16iCF32::DAT_143872f80;
    vfill.FillIndex0  = 0;
    vfill.FillIndex1  = 0;
    vfill.MergeFlags  = 0;
    vfill.MeshIndex   = 0;
    if (!verOut->BeginOutput(&vfill, 1))
        return false;
    verOut->SetVertices(0, 0, ver, 1);
    verOut->SetIndices(0, 0, tri, 3);
    verOut->EndOutput();
    return true;
}
}}
}   // namespace f4m_142470a30
