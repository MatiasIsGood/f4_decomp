// src/f4staging/f4blk_142280000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142285460
namespace f4m_142285460 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142285460
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
};
}
namespace Scaleform {
struct AllocInfo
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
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
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
template<class ArrayData> class ArrayBase
{
public:
    UPInt   GetSize()       const       { return Data.Size;  }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
public:
    typedef Array                                   RangeArrayType;
    RangeArrayType Ranges;
    class ConstIterator
    {
        const RangeDataArray<T, Array>* pArray;
        SPInt                           Index;
    };
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
template <typename T>   inline const T Abs(const T v)
    { return (v>=0) ? v : -v; }
}}
namespace Scaleform {
class String
{
};
class StringDH : public String
{
};
}
namespace Scaleform { namespace Render {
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
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
}}
namespace Scaleform {
template<class C>
class IdentityHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedDH
    : public HashDH<C, U, HashF, StatId, HashNode<C,U,HashF>,
    HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityDH
    : public HashUncachedDH<C, U, HashF, SID>
{
};
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    enum AlignType
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Justify   = 2,
        Align_Center    = 3
    };
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,
        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16 PresentMask;
public:
    bool IsAlignmentSet() const        { return (PresentMask & PresentMask_Alignment) != 0; }
    bool IsRightAlignment() const      { return IsAlignmentSet() && GetAlignment() == Align_Right; }
    bool IsCenterAlignment() const     { return IsAlignmentSet() && GetAlignment() == Align_Center; }
    bool IsJustifyAlignment() const    { return IsAlignmentSet() && GetAlignment() == Align_Justify; }
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
    int  GetLeading() const        { return Leading; }
    bool IsLeadingSet() const      { return (PresentMask & PresentMask_Leading) != 0; }
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Paragraph : public NewOverrideBase<StatRender_Text_Mem>
{
    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    struct CharacterInfo
    {
        Ptr<TextFormat>     pFormat;
        UPInt               Index;
        wchar_t             Character;
    };
    class CharactersIterator
    {
        CharacterInfo                       PlaceHolder;
        const TextFormatArrayType*          pFormatInfo;
        TextFormatArrayType::ConstIterator  FormatIterator;
        const TextBuffer*                   pText;
        UPInt                               CurTextIndex;
    };
public:
    UInt32 GetId() const        { return UniqueId; }
    UInt16 GetModCounter() const{ return ModCounter; }
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render {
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
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
};
class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};
class LineBuffer
{
public:
    enum LineType
    {
        Line8,
        Line32
    };
    class GlyphEntry
    {
    protected:
        UInt16  Index;
        UInt16  Advance;
        UInt16  LenAndFontSize;
        enum
        {
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_Underline     = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar   = 0x0100,
            Flags_Url           = 0x0080,
            Flags_NegAdvance    = 0x0040,
            Flags_FractionalFontSize = 0x0010,
            Flags_WordWrapSeparator  = 0x0008,
            Flags_ComposStrGlyph = 0x0004,
            Flags_SpaceChar      = 0x0002
        };
        UInt16  Flags;
        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        bool IsSpaceChar() const  { return (Flags & Flags_SpaceChar) != 0; }
        void SetAdvance(int v)
        {
            if (v >= 0)
            {
                Advance = (UInt16)v;
                ClearNegAdvance();
            }
            else
            {
                Advance = (UInt16)Alg::Abs(v);
                SetNegAdvance();
            }
        }
        int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphIterator
    {
        GlyphEntry*             pGlyphs;
        GlyphEntry*             pEndGlyphs;
        FormatDataEntry*        pNextFormatData;
        HighlighterPosIterator  HighlighterIter;
        UInt32                  ColorV, OrigColor, UnderlineColor, SelectionColor;
        Ptr<FontHandle>         pFontHandle;
        Ptr<ImageDesc>          pImage;
        HighlightInfo::UnderlineStyle UnderlineStyle;
        unsigned                Delta;
        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(HighlightInfo::Underline_None),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }
        bool                IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void                operator++();
        GlyphEntry&         GetGlyph() const { return *pGlyphs; }
    };
    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
        void Reset()
        {
            GlyphIndex = FormatDataIndex = 0;
        }
        unsigned GetFormatDataElementsCount() const { return FormatDataIndex; }
        unsigned GetGlyphIndex() const { return GlyphIndex; }
    };
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const         { return TextPos; }
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void SetTextLength(unsigned len)
        {
            TextLength = (UInt32)len;
        }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        void  SetLeading(int leading) { ((void)0); Leading = (SInt16)leading; }
        void SetDimensions(int w, int h)
        {
            Width = UInt32(w);
            Height = UInt32(h);
        }
        void    SetOffset(int x, int y) { OffsetX = x; OffsetY = y; }
        void SetOffsetX(int x)  { OffsetX = x; }
        void     SetParagraphId(unsigned id)   { ParagraphId = id; }
        void     SetParagraphModId(UInt16 id)  { ParagraphModId = id; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        SInt8   Leading;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const
        {
            unsigned v = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (v == Mask_TextPos) ? ~0u : v;
        }
        void SetTextPos(unsigned tp)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(Mask_TextPos << Shift_TextPos))) |
                ((tp & Mask_TextPos) << Shift_TextPos);
        }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void SetTextLength(unsigned len)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(unsigned(Mask_TextLength) << Shift_TextLength))) |
                ((len & Mask_TextLength) << Shift_TextLength);
        }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        void  SetLeading(int leading) { ((void)0); Leading = (SInt8)leading; }
        void SetDimensions(int w, int h)
        {
            Width = UInt16(w);
            Height = UInt16(h);
        }
        void SetOffset(int x, int y)
        {
            OffsetX = x; OffsetY = y;
        }
        void SetOffsetX(int x) { OffsetX = x; }
        void     SetParagraphId(unsigned id)    { ParagraphId = id; }
        void     SetParagraphModId(UInt16 id)   { ParagraphModId = id; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        enum Alignment
        {
            Align_Left   = 0,
            Align_Right  = 1,
            Align_Center = 2
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        void SetRightToLeft() { MemSize |= Flags_RightToLeft; }
        void SetAlignment(Alignment a)
        {
            MemSize =
                (MemSize & (~(Mask_Alignment << Shift_Alignment))) |
                ((a & Mask_Alignment) << Shift_Alignment);
        }
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        void SetTextLength(unsigned len) { (IsData8()) ? Data8.SetTextLength(len) : Data32.SetTextLength(len); }
        void  SetBaseLineOffset(float baseLine) { (IsData8()) ? Data8.SetBaseLineOffset(baseLine) : Data32.SetBaseLineOffset(baseLine); }
        void  SetLeading(int leading) { (IsData8()) ? Data8.SetLeading(leading) : Data32.SetLeading(leading); }
        void SetDimensions(int w, int h)   { (IsData8()) ? Data8.SetDimensions(w, h) : Data32.SetDimensions(w, h); }
        void SetOffset(int x, int y) { (IsData8()) ? Data8.SetOffset(x, y) : Data32.SetOffset(x, y); }
        void SetOffsetX(int x) { (IsData8()) ? Data8.SetOffsetX(x) : Data32.SetOffsetX(x); }
        void     SetParagraphId(unsigned id)  { (IsData8()) ? Data8.SetParagraphId(id) : Data32.SetParagraphId(id); }
        void     SetParagraphModId(UInt16 id) { (IsData8()) ? Data8.SetParagraphModId(id) : Data32.SetParagraphModId(id); }
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };
public:
    class Iterator
    {
        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
    public:
        Line* InsertNewLine(unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType)
        {
            unsigned pos = GetIndex();
            if (pos == ~0u)
                pos = (unsigned)pLineBuffer->Lines.GetSize();
            Line* pline = pLineBuffer->InsertNewLine(pos, glyphCount, formatDataElementsCount, lineType);
            ++CurrentPos;
            return pline;
        }
        unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    };
    Line*           InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType);
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, StatRender_Text_Mem> FontCache;
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    enum ViewTextAutoSize
    {
        TAS_None   = 0,
        TAS_Shrink = 1,
        TAS_Fit    = 2
    };
    enum
    {
        Align_Mask   = 0x3,
        Align_Shift  = 0,
        VAlign_Mask   = 0x3,
        VAlign_Shift  = 2,
        TAS_Mask  = 0x3,
        TAS_Shift = 4
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
public:
    bool IsAutoSizeX() const{ return (Flags & Flags_AutoSizeX); }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0 ; }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
    UInt8                   AlignProps;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class RightToLeftIterator
{
    typedef Paragraph::CharacterInfo CharacterInfo;
protected:
    const Paragraph*            pParagraph;
    const wchar_t*              ParaText;
    const unsigned*             IndexMap;
    const bool*                 MirroredBits;
    unsigned                    ParaLen;
    int                         Index;
    unsigned                    VIndex;
    CharacterInfo               PlaceHolder;
};
class GFxLineCursor
{
public:
    LineBuffer::GlyphEntry*     pPrevGrec;
    Ptr<FontHandle>             pLastFont;
    unsigned                    LastCharCode;
    unsigned                    LastGlyphIndex;
    float                       LastAdvance;
    int                         LastGlyphWidth;
    int                         FirstGlyphWidth;
    UInt32                      LastColor;
    Ptr<CompositionStringBase>  pComposStr;
    UPInt                       ComposStrPosition;
    UPInt                       ComposStrLength;
    UPInt                       ComposStrCurPos;
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    int                         LineWidth;
    int                         LineWidthWithoutTrailingSpaces;
    unsigned                    LineLength;
    float                       MaxFontAscent;
    float                       MaxFontDescent;
    float                       MaxFontLeading;
    Paragraph::CharactersIterator CharIter;
    Paragraph::CharacterInfo    CharInfoHolder;
    int                         Indent;
    int                         LeftMargin;
    int                         RightMargin;
    LineBuffer::GlyphInserter   GlyphIns;
    unsigned                    NumOfSpaces;
    unsigned                    NumOfTrailingSpaces;
    float                       FontScaleFactor;
    RightToLeftIterator         RLCharIter;
    bool                        RightToLeft;
    bool                        LastKerning;
    bool                        LineHasNewLine;
    UPInt                       NumChars;
    inline bool IsRightToLeft() const { return RightToLeft; }
};
class ParagraphFormatter
{
    DocView*                        pDocView;
    const Paragraph*                pParagraph;
    const ParagraphFormat*          pParaFormat;
    LineBuffer::Line*               pTempLine;
    GFxLineCursor                   LineCursor;
    DocView::FontCache              FontCache;
    DocView::FindFontInfo           FindFontInfo;
    GFxLineCursor                   StartPoint, HalfPoint, WordWrapPoint;
    float                           TextRectWidth;
    unsigned                        TabStopsNum, TabStopsIndex;
    unsigned                        DeltaText;
    int                             Pass;
    bool                            HyphenationRequested;
    unsigned                        RequestedWordWrapPos;
    wchar_t                         TextBufForCustomFormat[256];
    wchar_t*                        pTextBufForCustomFormat;
    UPInt                           TextBufLen;
    unsigned                        NewLen;
    wchar_t*                        NewParaText;
    unsigned*                       IndexMap;
    bool*                           MirroredBits;
    Font*                           pFont;
    Ptr<FontHandle>                 pFontHandle;
    float                           Scale;
    int                             GlyphIndex;
    float                           GlyphAdvance;
    int                             LastAdvance;
    int                             GlyphWidth;
    int                             AdjLineWidth;
    int                             NewLineWidth;
    float                           FontSize;
    bool                            isSpace;
public:
    LineBuffer::Iterator*           pLinesIter;
    UByte                           TempLineBuff[1024];
    LineBuffer::Line*               pDynLine;
    int                             NextOffsetY;
    int                             ParaYOffset;
    Log*                            pLog;
    int                             ParaWidth;
    int                             ParaHeight;
    unsigned                        ParaLines;
    bool                            NeedRecenterLines;
    void FinalizeLine();
    void TreatBidirectionalTextInLine();
};
void ParagraphFormatter::FinalizeLine()
{
    int lastAdvance = Alg::IRound(LineCursor.LastAdvance);
    if (LineCursor.pPrevGrec)
    {
        LineCursor.pPrevGrec->SetAdvance(lastAdvance);
    }
    if (LineCursor.pLastFont)
        LineCursor.LineWidth += LineCursor.LastGlyphWidth;
    else
        LineCursor.LineWidth += lastAdvance;
    if (pParaFormat->IsRightAlignment() || pParaFormat->IsCenterAlignment())
    {
        LineCursor.LineWidth                        += LineCursor.RightMargin;
        LineCursor.LineWidthWithoutTrailingSpaces   += LineCursor.RightMargin;
    }
    float fleading   = (pParaFormat->IsLeadingSet()) ? PixelsToFixp<float>(float(pParaFormat->GetLeading())) : LineCursor.MaxFontLeading;
    int   lineHeight = Alg::IRound(LineCursor.MaxFontAscent + LineCursor.MaxFontDescent);
    int   leading = Alg::IRound(fleading);
    LineCursor.LineWidth                      = Alg::Max(0, LineCursor.LineWidth);
    LineCursor.LineWidthWithoutTrailingSpaces = Alg::Max(0, LineCursor.LineWidthWithoutTrailingSpaces);
    if (LineCursor.IsRightToLeft())
        TreatBidirectionalTextInLine();
    LineBuffer::Line* pcurLine;
    unsigned glyphsCount         = LineCursor.GlyphIns.GetGlyphIndex();
    unsigned formatDataElemCount = LineCursor.GlyphIns.GetFormatDataElementsCount();
    if (pDocView->GetTextAutoSize() == DocView::TAS_None &&
        LineCursor.LineLength <= 255 && glyphsCount <= 255 && (leading >= -128 && leading <= 127) &&
        (lineHeight >= 0 && lineHeight < 65536) &&
        (LineCursor.LineWidth >= 0 && LineCursor.LineWidth < 65536))
    {
        pcurLine = pLinesIter->InsertNewLine(glyphsCount, formatDataElemCount, LineBuffer::Line8);
    }
    else
    {
        pcurLine = pLinesIter->InsertNewLine(glyphsCount, formatDataElemCount, LineBuffer::Line32);
    }
    pcurLine->SetParagraphId(LineCursor.pParagraph->GetId());
    pcurLine->SetParagraphModId(LineCursor.pParagraph->GetModCounter());
    if (LineCursor.IsRightToLeft())
        pcurLine->SetRightToLeft();
    memcpy(pcurLine->GetGlyphs(), pTempLine->GetGlyphs(),
        glyphsCount*sizeof(LineBuffer::GlyphEntry));
    memcpy(pcurLine->GetFormatData(), pTempLine->GetFormatData(),
        formatDataElemCount*sizeof(LineBuffer::FormatDataEntry));
    pcurLine->SetTextPos(pTempLine->GetTextPos());
    pcurLine->SetTextLength(LineCursor.LineLength);
    pcurLine->SetBaseLineOffset(LineCursor.MaxFontAscent);
    if (!LineCursor.LineHasNewLine && pDocView->IsWordWrap() &&
        LineCursor.NumOfSpaces - LineCursor.NumOfTrailingSpaces > 0 && pParaFormat->IsJustifyAlignment())
    {
        int deltaW = (int(TextRectWidth - 30) - LineCursor.RightMargin) -
                     (LineCursor.LineWidthWithoutTrailingSpaces + LineCursor.Indent + LineCursor.LeftMargin);
        if (deltaW > 0)
        {
            int advDelta = deltaW / (LineCursor.NumOfSpaces - LineCursor.NumOfTrailingSpaces);
            LineBuffer::GlyphIterator git = pcurLine->Begin();
            for(; !git.IsFinished(); ++git)
            {
                LineBuffer::GlyphEntry& ge = git.GetGlyph();
                if (ge.IsSpaceChar())
                    ge.SetAdvance(ge.GetAdvance() + advDelta);
            }
            LineCursor.LineWidth += deltaW;
        }
    }
    int lineOffsetX = LineCursor.Indent + LineCursor.LeftMargin;
    pcurLine->SetOffset(lineOffsetX, NextOffsetY);
    pcurLine->SetLeading(leading);
    ParagraphFormat::AlignType align = pParaFormat->GetAlignment();
    switch(align)
    {
    case ParagraphFormat::Align_Right:
        pcurLine->SetAlignment(LineBuffer::Line::Align_Right);
        pcurLine->SetDimensions(LineCursor.LineWidthWithoutTrailingSpaces, lineHeight);
        if (LineCursor.IsRightToLeft())
            pcurLine->SetOffsetX(Alg::IRound(TextRectWidth) - LineCursor.LineWidthWithoutTrailingSpaces);
        else
            pcurLine->SetOffsetX(Alg::Max(0, Alg::IRound(TextRectWidth) - LineCursor.LineWidthWithoutTrailingSpaces));
        if (pDocView->IsAutoSizeX() || pDocView->GetTextAutoSize() != DocView::TAS_None)
        {
            NeedRecenterLines = true;
        }
        break;
    case ParagraphFormat::Align_Center:
        {
            pcurLine->SetAlignment(LineBuffer::Line::Align_Center);
            pcurLine->SetDimensions(LineCursor.LineWidthWithoutTrailingSpaces, lineHeight);
            float adjTextRect = TextRectWidth  - float(LineCursor.LeftMargin);
            pcurLine->SetOffsetX (Alg::Max(0, Alg::IRound(adjTextRect / 2 -
                LineCursor.LineWidthWithoutTrailingSpaces / 2) + LineCursor.LeftMargin));
            if (pDocView->IsAutoSizeX() || pDocView->GetTextAutoSize() != DocView::TAS_None)
            {
                NeedRecenterLines = true;
            }
            break;
        }
    default:
        pcurLine->SetAlignment(LineBuffer::Line::Align_Left);
        pcurLine->SetDimensions(LineCursor.LineWidth, lineHeight);
        break;
    }
    ParaWidth    = Alg::Max(ParaWidth, lineOffsetX + LineCursor.LineWidth);
    ParaHeight   = NextOffsetY + lineHeight - ParaYOffset;
    NextOffsetY  += Alg::IRound(lineHeight + leading);
    LineCursor.Indent   = 0;
    LineCursor.GlyphIns.Reset();
    LineCursor.LastColor = 0;
    LineCursor.pLastFont = 0;
}
}}}
}   // namespace f4m_142285460

// @f4 0x142285bc0
namespace f4m_142285bc0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142285bc0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    FUN_14210ebf0() = 0;
    virtual void    FUN_14210ec90() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ebf0();
     void    FUN_14210ec90();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->FUN_14210ebf0();
        if (pObject) pObject->FUN_14210ec90();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->FUN_14210ebf0();
        if (pObject) pObject->FUN_14210ec90();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->FUN_14210ec90();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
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
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    FUN_14210ec90()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String();
    String(const String& src);
    ~String()
    {
        GetData()->FUN_14210ec90();
    }
    operator const char*() const        { return GetData()->Data; }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
class StringBuffer
{
    char*           pData;
    UPInt           Size;
    UPInt           BufferSize;
    UPInt           GrowSize;
    mutable bool    LengthIsSize;
    MemoryHeap*    pHeap;
public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    const char* ToCStr() const          { return (pData) ? pData : ""; }
};
}
namespace Scaleform { namespace Render {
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
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
template<class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const
    { return (UPInt) data; }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    bool    IsEmpty() const             { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { return HashF()(Value) & maskValue; }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Set(const C& key, const U& value);
    inline U*  Get(const C& key)
    {
        HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedDH
    : public HashDH<C, U, HashF, StatId, HashNode<C,U,HashF>,
    HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
template<class C, class U, int SID = Stat_Default_Mem, class HashF = IdentityHash<C> >
class HashIdentityDH
    : public HashUncachedDH<C, U, HashF, SID>
{
};
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
public:
    struct FontSearchPathInfo
    {
        FontSearchPathInfo(int indent = 0) : Indent(indent) {}
        int             Indent;
        StringBuffer    Info;
    };
    virtual FontHandle*         CreateFontHandle(const char* pfontName, unsigned matchFontFlags,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0) =0;
    virtual FontHandle*         GetEmptyFont() =0;
    FontHandle*                 CreateFontHandle(const char* pfontName, bool bold, bool italic, bool device,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0)
    {
        unsigned matchFontFlags = ((bold) ? Font::FF_Bold : 0) |
            ((italic) ? Font::FF_Italic : 0) |
            ((device) ? Font::FF_DeviceFont : 0);
        return CreateFontHandle(pfontName, matchFontFlags, allowListOfFonts, searchInfo);
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
struct HTMLImageTagDesc : public ImageDesc
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
    mutable unsigned                RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    enum
    {
        Format_Bold =       0x1,
        Format_Italic =     0x2,
        Format_Underline =  0x4,
        Format_Kerning =    0x8
    };
    UInt8       FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName= 0x1000
    };
    UInt16       PresentMask;
public:
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
    const String& GetFontList() const;
    FontHandle* GetFontHandle() const ;
    bool IsFontListSet() const  { return (PresentMask & PresentMask_FontList) != 0; }
    bool IsSingleFontNameSet() const { return (PresentMask & PresentMask_SingleFontName) != 0; }
    bool IsFontHandleSet() const{ return (PresentMask & PresentMask_FontHandle) != 0; }
    bool IsFontSame(const TextFormat& fmt) const;
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
    };
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
};
}}}
namespace Scaleform { namespace Render {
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
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};
class LineBuffer
{
public:
    class Line
    {
    };
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle>, StatRender_Text_Mem> FontCache;
public:
    struct LineFormatDesc
    {
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    public:
        virtual bool    View_OnLineFormat(DocView&, LineFormatDesc&) ;
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t* paraText, UPInt textLen,
                                             wchar_t* newParaText, unsigned* indexMap, bool* mirroredBits);
        virtual void    View_OnHScroll(DocView& , unsigned newScroll) ;
        virtual void    View_OnVScroll(DocView& , unsigned newScroll) ;
        virtual void    View_OnMaxScrollChanged(DocView&) ;
        virtual void    View_OnChanged(DocView&)                  ;
        virtual unsigned Editor_OnKey(EditorKitBase& , unsigned keyCode) ;
        virtual wchar_t  Editor_OnCharacter(EditorKitBase& , wchar_t srcChar) ;
        virtual void     Editor_OnChanged(EditorKitBase& ) ;
        virtual void     Editor_OnCursorMoved(EditorKitBase& ) ;
        virtual void     Editor_OnCursorBlink(EditorKitBase&, bool cursorState) ;
        virtual bool     Editor_OnInsertingText(EditorKitBase&, UPInt pos, UPInt len, const wchar_t*) ;
        virtual bool     Editor_OnRemovingText(EditorKitBase&, UPInt pos, UPInt len) ;
        virtual String GetCharacterPath() ;
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
protected:
    FontHandle* FindFont(FindFontInfo* pfontInfo, bool quietMode);
public:
    FontManagerBase* GetFontManager() const { return pFontManager; }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool DoesUseDeviceFont() const{ return (Flags & Flags_UseDeviceFont) != 0; }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
    UInt8                   AlignProps;
    UInt8                           FlagsEx;
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_CompressCRLF        = 0x8,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_BitmapFontUsed      = 0x20,
        RTFlags_HasBidirectionalText= 0x40
    };
    UInt8                           RTFlags;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
FontHandle* DocView::FindFont(FindFontInfo* pfontInfo, bool quietMode)
{
    if (!pfontInfo->pCurrentFont || !pfontInfo->pPrevFormat ||
        (!pfontInfo->pCurrentFormat->IsFontSame(*pfontInfo->pPrevFormat)))
    {
        Ptr<FontHandle>* ppcurrentFont = (pfontInfo->pFontCache) ?
            pfontInfo->pFontCache->Get(pfontInfo->pCurrentFormat) : 0;
        if (ppcurrentFont)
            pfontInfo->pCurrentFont = *ppcurrentFont;
        else
        {
            if (pfontInfo->pCurrentFormat->IsFontHandleSet())
            {
                pfontInfo->pCurrentFont = pfontInfo->pCurrentFormat->GetFontHandle();
            }
            else
            {
                FontManagerBase* pfontMgr   = GetFontManager();
                if (pfontInfo->pCurrentFormat->IsFontListSet())
                {
                    pfontInfo->pCurrentFont = *pfontMgr->CreateFontHandle
                        (pfontInfo->pCurrentFormat->GetFontList(),
                        pfontInfo->pCurrentFormat->IsBold(),
                        pfontInfo->pCurrentFormat->IsItalic(),
                        DoesUseDeviceFont(), !pfontInfo->pCurrentFormat->IsSingleFontNameSet());
                }
                if (!pfontInfo->pCurrentFont)
                {
                    if (!quietMode && !(RTFlags & RTFlags_FontErrorDetected) && pLog )
                    {
                        FontManagerBase::FontSearchPathInfo searchInfo(1);
                        Ptr<FontHandle> h = *pfontMgr->CreateFontHandle(pfontInfo->pCurrentFormat->GetFontList(),
                            pfontInfo->pCurrentFormat->IsBold(),
                            pfontInfo->pCurrentFormat->IsItalic(),
                            DoesUseDeviceFont(), !pfontInfo->pCurrentFormat->IsSingleFontNameSet(), &searchInfo);
                        String charPath = GetDocumentListener()? GetDocumentListener()->GetCharacterPath(): String();
                        pLog->LogError("Missing font \"%s\" in \"%s\". Search log:\n%s",
                            pfontInfo->pCurrentFormat->GetFontList().ToCStr(), charPath.ToCStr(), searchInfo.Info.ToCStr());
                        RTFlags |= RTFlags_FontErrorDetected;
                    }
                    pfontInfo->pCurrentFont = *pfontMgr->GetEmptyFont();
                }
            }
            if (pfontInfo->pFontCache)
            {
                pfontInfo->pFontCache->Set(pfontInfo->pCurrentFormat, pfontInfo->pCurrentFont);
            }
        }
    }
    pfontInfo->pPrevFormat = pfontInfo->pCurrentFormat;
    return pfontInfo->pCurrentFont;
}
}}}
}   // namespace f4m_142285bc0
