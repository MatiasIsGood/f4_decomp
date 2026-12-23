// src/f4staging/f4blk_142460000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14246e2c0
namespace f4m_14246e2c0 {
namespace Scaleform {
namespace Render {

enum TextLayerType
{
    TextLayer_Background
};

class LinearHeap
{
public:
    void* pPageHeap;
    void* pPages;
    uint64_t NumPages;
    uint64_t MaxPages;
    void* pLastPage;
};

template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum { PageShift = PageSh, PageSize = 1 << PageSh, PageMask = PageSize - 1 };

    T& operator[](uint64_t i) { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& v)
    {
        uint64_t pageIdx = Size >> PageShift;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & PageMask] = v;
        ++Size;
    }

private:
    void allocPage(uint64_t pageIdx);

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
};

struct TmpTextMeshEntry
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    void* pFill;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TmpTextMeshLayer
{
    TextLayerType Type;
    unsigned Start;
    unsigned Count;
    void* pFill;
};

struct TmpTextStorage
{
    LinearHeap LHeap;
    ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
};

class TextMeshProvider
{
    void addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count);
};

template <class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

// src: PC_PDB_2019 0x14246e2c0
void TextMeshProvider::addLayer(TmpTextStorage& storage, TextLayerType type, unsigned start, unsigned count)
{
    do
    {
        unsigned layerCount = Min(count, 0x3FFEu);
        TmpTextMeshLayer layer;
        layer.Type = type;
        layer.Start = start;
        layer.Count = layerCount;
        layer.pFill = storage.Entries[start].pFill;
        storage.Layers.PushBack(layer);
        count -= layerCount;
        start += layerCount;
    } while (count);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14246e2c0

// @f4 0x14246e690
namespace f4m_14246e690 {
// Queued mask layer element, 0x30 bytes, written through the page allocator.
namespace Scaleform
{
namespace Render
{
struct Rect
{
    float x1;
    float y1;
    float x2;
    float y2;
};

struct GlyphNode;

struct PrimitiveFill
{
    char pad00[8];
    int RefCount;           // 0x08
};

struct GlyphCache;

struct TmpTextMeshEntry
{
    unsigned __int16 LayerType;     // 0x00
    unsigned __int16 TextureId;     // 0x02
    unsigned int EntryIdx;          // 0x04
    unsigned int mColor;            // 0x08
    unsigned int pad0c;             // 0x0c
    PrimitiveFill* pFill;           // 0x10
    float Coord[4];                 // 0x18
    const GlyphNode* pGlyph;        // 0x28
};

// Page container: element count, page count and the page table.
struct ArrayPagedEntries
{
    char pad00[8];
    unsigned __int64 Size;          // 0x08
    unsigned __int64 NumPages;      // 0x10
    char pad18[8];
    TmpTextMeshEntry** Pages;       // 0x20
};

struct TmpTextStorage
{
    char pad00[0x28];
    ArrayPagedEntries Entries;      // 0x28
};

enum TextLayerType
{
    TextLayer_Mask = 11
};

class TextMeshProvider
{
public:
    char pad00[0x18];
    GlyphCache* pCache;             // 0x18
    char pad20[0xb0 - 0x20];
    Rect ClipBox;                   // 0xb0

    void addMask  // src: PC_PDB_2019 0x14246e690
    (TmpTextStorage& storage);
};

PrimitiveFill* FUN_142434db0  // src: PDB 1.10.155 GlyphCache::GetFill
(GlyphCache* pCache, int layerType, int flags);
void FUN_14246f130  // src: PDB 1.10.155 ArrayPaged<...>::allocPage
(ArrayPagedEntries* entries, unsigned __int64 page);

void TextMeshProvider::addMask  // src: PC_PDB_2019 0x14246e690
(TmpTextStorage& storage)
{
    TextMeshProvider* pThis = this;
    GlyphCache* cache = pThis->pCache;
    TmpTextMeshEntry element;

    element.LayerType = TextLayer_Mask;
    element.TextureId = 0;
    element.EntryIdx = (unsigned int)storage.Entries.Size;
    element.mColor = 0;
    PrimitiveFill* pFill = FUN_142434db0(cache, TextLayer_Mask, 0);
    ++pFill->RefCount;
    element.pFill = pFill;
    element.Coord[0] = pThis->ClipBox.x1;
    element.Coord[1] = pThis->ClipBox.y1;
    element.Coord[2] = pThis->ClipBox.x2;
    element.Coord[3] = pThis->ClipBox.y2;

    unsigned __int64 page = storage.Entries.Size >> 6;
    if (page >= storage.Entries.NumPages)
        FUN_14246f130(&storage.Entries, page);

    storage.Entries.Pages[page][storage.Entries.Size & 0x3f] = element;
    ++storage.Entries.Size;
}
}
}
}   // namespace f4m_14246e690

// @f4 0x14246e780
namespace f4m_14246e780 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::addRasterGlyph
// src: PC_PDB_2019 0x14246e780

extern "C" float floorf(float);

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount;
    void AddRef() const { ++RefCount; }
};

namespace Render {

class LinearHeap;

template<class T> struct Point { T x, y; };

template<class T> class Rect {
public:
    T x1, y1, x2, y2;
};
typedef Rect<float> RectF;

template<class T> class Matrix2x4 {
public:
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

class Font {
public:
    enum { FF_RasterOnly = 0x0080 };
    char pad[0x1c];
    UInt32 Flags;
    bool IsRasterOnly() const { return (Flags & FF_RasterOnly) != 0; }
};

enum TextLayerType { TextLayer_Shadow = 2 };

struct GlyphRect { UInt16 x, y, w, h; };

struct GlyphParam
{
    void*   pFont;
    UInt16  GlyphIndex;
    UInt16  FontSize;
    UInt16  Flags;
    UInt16  BlurX;
    UInt16  BlurY;
    UInt16  BlurStrength;
    enum FlagsType { OptRead = 0x0001, Stretch = 0x0004 };
    float GetFontSize() const { return float(FontSize) / 16.0f; }
    bool  IsOptRead() const { return (Flags & OptRead) != 0; }
    float GetStretch() const { return (Flags & Stretch) ? 2.5f : 1.0f; }
};

struct GlyphSlot
{
    enum { Mask = 0x8000 };
    char   pad[0x40];
    UInt16 TextureId;
};

struct GlyphNode
{
    GlyphParam  Param;
    GlyphSlot*  pSlot;
    GlyphNode*  pNext;
    GlyphNode*  pNex2;
    GlyphRect   mRect;
    Point<short> Origin;
    float       Scale;
};

class PrimitiveFill : public RefCountNTSImpl {};

class GlyphCache
{
public:
    UInt16 GetTextureId(const GlyphNode* node) const { return UInt16(node->pSlot->TextureId & ~GlyphSlot::Mask); }
    PrimitiveFill* FUN_142434db0(TextLayerType type, unsigned textureId);
};

struct TextFieldParam
{
    char  pad[0x34];
    float ShadowOffsetX;
    float ShadowOffsetY;
    char  pad2[0x40 - 0x3c];
};

struct GlyphRunData
{
    TextFieldParam Param;
    RectF   Bounds;
    Font*   pFont;
    char    pad0[0x7c - 0x58];
    float   NewLineX;
    float   NewLineY;
    char    pad1[0xa0 - 0x84];
    Matrix2x4<float> DirMtx;
    Matrix2x4<float> InvMtx;
    float   HeightRatio;
};

struct GlyphRasterEnt
{
    float      Coord[4];
    GlyphNode* pGlyph;
};

union TextEntryUnion
{
    GlyphRasterEnt RasterData;
};

struct TmpTextMeshEntry
{
    UInt16         LayerType;
    UInt16         TextureId;
    unsigned       EntryIdx;
    UInt32         mColor;
    PrimitiveFill* pFill;
    TextEntryUnion EntryData;
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const { return Size; }

private:
    void FUN_14246f130(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages)
            FUN_14246f130(nb);
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TmpTextStorage
{
    char pad[0x28];
    ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};

class TextMeshProvider
{
public:
    void* vt;
    char  pad0[0x18 - 8];
    GlyphCache* pCache;
    char  pad1[0xa0 - 0x20];
    float HeightRatio;

    float snapX(const GlyphRunData& data) const;
    void addRasterGlyph(TmpTextStorage& storage, TextLayerType type, GlyphRunData& data,
                        UInt32 color, GlyphNode* node, float screenSize, bool snap, float stretch);
};

float TextMeshProvider::snapX(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    data.DirMtx.Transform(&x, &y);
    x = floorf(x + 0.5f);
    data.InvMtx.Transform(&x, &y);
    return x;
}

void TextMeshProvider::addRasterGlyph(TmpTextStorage& storage, TextLayerType type, GlyphRunData& data,
                                      UInt32 color, GlyphNode* node, float screenSize, bool snap, float stretch)
{
    float data_NewLineX = data.NewLineX;
    if (snap &&
        (data.pFont->IsRasterOnly() ||
        (node->Param.IsOptRead() && node->Param.GetStretch() <= 1)))
    {
        data_NewLineX = snapX(data);
    }

    UInt16 textureId = pCache->GetTextureId(node);
    const GlyphRect& r = node->mRect;

    if (r.w > 1 && r.h > 1)
    {
        RectF rect;
        rect.x1 = (float(node->Origin.x) / 16.0f) + 1.0f;
        rect.y1 = (float(node->Origin.y) / 16.0f) + 1.0f;
        rect.x2 = rect.x1 + r.w - 2.0f;
        rect.y2 = rect.y1 + r.h - 2.0f;

        float size = node->Param.GetFontSize();
        if (size < 1e-5f)
            size = 1e-5f;
        float k = (node->Scale * screenSize / size) / data.HeightRatio;

        rect.x1 *= k / stretch;
        rect.y1 *= k;
        rect.x2 *= k / stretch;
        rect.y2 *= k;

        float offsetX = 0;
        float offsetY = 0;
        if (type == TextLayer_Shadow)
        {
            offsetX = data.Param.ShadowOffsetX;
            offsetY = data.Param.ShadowOffsetY;
        }

        rect.x1 += data_NewLineX + offsetX;
        rect.y1 += data.NewLineY + offsetY;
        rect.x2 += data_NewLineX + offsetX;
        rect.y2 += data.NewLineY + offsetY;

        TmpTextMeshEntry e;
        e.LayerType = (UInt16)type;
        e.TextureId = textureId;
        e.EntryIdx  = (unsigned)storage.Entries.GetSize();
        e.mColor    = color;
        e.pFill     = pCache->FUN_142434db0(type, textureId);
        e.pFill->AddRef();
        e.EntryData.RasterData.Coord[0] = rect.x1;
        e.EntryData.RasterData.Coord[1] = rect.y1;
        e.EntryData.RasterData.Coord[2] = rect.x2;
        e.EntryData.RasterData.Coord[3] = rect.y2;
        e.EntryData.RasterData.pGlyph = node;
        storage.Entries.PushBack(e);
    }
}

}}
}   // namespace f4m_14246e780

// @f4 0x14246ea80
namespace f4m_14246ea80 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246ea80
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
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
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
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
};
typedef Rect<float>  RectF;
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
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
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
class TextureManager;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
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
}}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render {
class VertexOutput;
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
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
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
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
    float   Coord[4];
    UInt32  BorderColor;
};
struct SelectionEnt
{
    float   Coord[4];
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
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect);
    GlyphCache*                 pCache;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    PrimitiveFill* FUN_142434db0(TextLayerType type, unsigned textureId);
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Selection;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->FUN_142434db0(TextLayer_Selection, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
}}
}   // namespace f4m_14246ea80

// @f4 0x14246ef30
namespace f4m_14246ef30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246ef30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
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
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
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
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class VertexOutput;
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
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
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
struct GlyphRasterEnt
{
};
struct GlyphTextureEnt
{
};
struct GlyphVectorEnt
{
};
struct BackgroundEnt
{
    float   Coord[4];
    UInt32  BorderColor;
};
struct SelectionEnt
{
};
struct UnderlineEnt
{
    unsigned Style;
    float    x,y;
    float    Len;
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
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextMeshLayer
{
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    virtual bool        GetData(MeshBase *mesh, VertexOutput* out, unsigned meshGenFlags);
private:
    void addUnderline(TmpTextStorage& storage, UInt32 color, TextUnderlineStyle style, float x, float y, float len);
    GlyphCache*                 pCache;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphSlot;
class GlyphQueue
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    PrimitiveFill* FUN_142434db0(TextLayerType type, unsigned textureId);
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::addUnderline(TmpTextStorage& storage, UInt32 color, TextUnderlineStyle style, float x, float y, float len)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Underline;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->FUN_142434db0(TextLayer_Underline, 0);
    e.pFill->AddRef();
    e.EntryData.UnderlineData.Style = style;
    e.EntryData.UnderlineData.x     = x;
    e.EntryData.UnderlineData.y     = y;
    e.EntryData.UnderlineData.Len   = len;
    storage.Entries.PushBack(e);
}
}}
}   // namespace f4m_14246ef30
