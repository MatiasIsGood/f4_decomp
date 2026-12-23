// src/f4staging/f4blk_142280000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14228d020
namespace f4m_14228d020 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

void FUN_14228d020(uint8_t* object)
{
    uint8_t flags = object[0x148];
    if ((flags & 1) == 0)
    {
        object[0x148] = flags | 1;
        object[0x14b] |= 2;
    }
}
}   // namespace f4m_14228d020

// @f4 0x14228d040
namespace f4m_14228d040 {
struct Object_14228d040 {
    char pad00[0x148];
    uint8_t flags148;   
    char pad149[0x14b - 0x149];
    uint8_t flags14b;   
};

void FUN_14228d040(Object_14228d040* object)
{
    if ((object->flags148 & 2) == 0) {
        object->flags148 |= 2;
        object->flags14b |= 2;
    }
}
}   // namespace f4m_14228d040

// @f4 0x14228d060
namespace f4m_14228d060 {
struct FlaggedValue_14228d060
{
    uint32_t value;      
    uint32_t unk04;
    uint32_t unk08;
    uint8_t flags;       
};

void FUN_14228d060(FlaggedValue_14228d060* target, const uint32_t* source)
{
    target->flags |= 8;
    target->value = *source;
}
}   // namespace f4m_14228d060

// @f4 0x14228d070
namespace f4m_14228d070 {
// src: PC_PDB_2019 0x14228d070
namespace Scaleform {
namespace Render {
namespace Text {

struct LineData8 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint16_t field14;
    uint16_t BaseLine;
};

struct LineData32 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1c;
    uint16_t field20;
    uint16_t BaseLine;
};

class LineBuffer {
public:
    class Line {
    public:
        unsigned long MemSize;
        union {
            LineData8 Data8;
            LineData32 Data32;
        };
        uint32_t tail;

        void SetBaseLineOffset(float baseLine);
    };
};

void LineBuffer::Line::SetBaseLineOffset(float baseLine)
{
    // The high bit of MemSize selects which of the two line layouts is in use.
    if (static_cast<unsigned char>(MemSize >> 31) & 1) {
        Data8.BaseLine = static_cast<short>(static_cast<int64_t>(baseLine));
    } else {
        Data32.BaseLine = static_cast<short>(static_cast<int64_t>(baseLine));
    }
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14228d070

// @f4 0x14228d090
namespace f4m_14228d090 {
// Per-line data of a text line rendered with 32-bit glyphs.
struct LineData32 // src: PDB 1.10.155
{
    unsigned int GlyphsCount;
    unsigned int TextPos;
    int OffsetX;
    int OffsetY;
    unsigned int Width;
    unsigned int Height;
    unsigned int ParagraphId;
    unsigned int TextLength;
    unsigned __int16 ParagraphModId;
    unsigned __int16 BaseLineOffset;
    __int16 Leading;
};

// LineBuffer::LineData32::SetBaseLineOffset
void FUN_14228d090(LineData32* line, float baseLine) // src: PDB 1.10.155
{
    line->BaseLineOffset = (unsigned __int16)(__int64)baseLine;
}
}   // namespace f4m_14228d090

// @f4 0x14228d0a0
namespace f4m_14228d0a0 {
struct FloatHolder_14228d0a0
{
    uint8_t unk00[0x16];
    uint16_t value;     
};

void FUN_14228d0a0(FloatHolder_14228d0a0* holder, float value)
{
    holder->value = (uint16_t)(int64_t)value;
}
}   // namespace f4m_14228d0a0

// @f4 0x14228d0b0
namespace f4m_14228d0b0 {
// Owner class unknown (Scaleform code region); only the flag byte at 0x14b is used.
class Obj14228d0b0
{
public:
    void FUN_14228d0b0();

    char          Unknown000[0x14b];
    unsigned char Flags;         // offset 0x14b
};

// Sets bit 6 (0x40) of the flag byte.
void Obj14228d0b0::FUN_14228d0b0()
{
    Flags |= 0x40;
}
}   // namespace f4m_14228d0b0

// @f4 0x14228d0c0
namespace f4m_14228d0c0 {
namespace Scaleform { namespace Render {

struct FontCacheHandle;

struct GlyphParam
{
    FontCacheHandle* pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    void SetBitmapFont(bool f);
};

// src: PC_PDB_2019 0x14228d0c0
void GlyphParam::SetBitmapFont(bool f)
{
    if (f)
    {
        struct { unsigned short bits : 16; } v;
        v.bits = Flags;
        v.bits = (unsigned short)(v.bits & 0xfff9);
        v.bits = (unsigned short)(v.bits | 0x101);
        Flags = (unsigned short)v.bits;
    }
    else
    {
        Flags &= 0xfeff;
    }
}

}}
}   // namespace f4m_14228d0c0

// @f4 0x14228d0f0
namespace f4m_14228d0f0 {
namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    enum
    {
        RTFlags_BitmapFont = 0x20
    };

    void SetBitmapFontFlag();

    char RefCountBaseAndState[328];
    unsigned char Flags;
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
};

// src: PC_PDB_2019 0x14228d0f0
// Marks the view as using a bitmap font in its run-time flags.
void DocView::SetBitmapFontFlag()
{
    RTFlags |= RTFlags_BitmapFont;
}

} } }
}   // namespace f4m_14228d0f0

// @f4 0x14228d100
namespace f4m_14228d100 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228d100
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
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
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;
    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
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
        int   GetNonNegLeading() const { return Leading > 0 ? int(Leading) : 0; }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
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
        int   GetNonNegLeading() const { return Leading > 0 ? int(Leading) : 0; }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetY() const { return OffsetY; }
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
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        int   GetNonNegLeading() const { return (IsData8()) ? Data8.GetNonNegLeading() : Data32.GetNonNegLeading(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    };
public:
    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    class Iterator
    {
        friend class LineBuffer;
        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;
        Iterator(LineBuffer& lb):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(lb.IsStaticText()) {}
        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Iterator& operator--()
        {
            if ((int)CurrentPos >= 0)
                --CurrentPos;
            return *this;
        }
        Line& operator*() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
        Iterator operator+(unsigned delta) const
        {
            return Iterator(*pLineBuffer, CurrentPos + delta, YOffset);
        }
    };
    Iterator Begin()                        { return Iterator(*this); }
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    bool IsStaticText() const       { return Geom.IsStaticText(); }
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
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
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    bool     SetVScrollOffset(unsigned vscroll);
    unsigned  GetMaxVScroll();
    bool     SetBottomVScroll(unsigned newBottomMostLine);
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
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
// @f4-second-body 0x14228dcf0
bool    DocView::SetVScrollOffset(unsigned vscroll)
{
    bool rv = false;
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetFirstVisibleLineIndex() != vscroll)
    {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnVScroll(*this, vscroll);
        }
        rv = true;
    }
    return rv;
}
bool DocView::SetBottomVScroll(unsigned newBottomMostLine)
{
    if (newBottomMostLine >= mLineBuffer.GetSize())
        newBottomMostLine = mLineBuffer.GetSize() - 1;
    SPInt l = newBottomMostLine;
    LineBuffer::Iterator linesIt = mLineBuffer.Begin() + newBottomMostLine;
    if (!linesIt.IsFinished())
    {
        const LineBuffer::Line& bottomLine = *linesIt;
        const RectF& textRect = GetTextRect();
        int lineH = bottomLine.GetHeight() + bottomLine.GetNonNegLeading();
        float top = textRect.y1 + (bottomLine.GetOffsetY() + lineH - textRect.y2);
        unsigned topMostLine = newBottomMostLine;
        for(; l >= 0 && !linesIt.IsFinished(); --linesIt)
        {
            const LineBuffer::Line& line = *linesIt;
            if (line.GetOffsetY() < top)
                break;
            topMostLine = (unsigned)l;
            --l;
        }
        return SetVScrollOffset(topMostLine);
    }
    return false;
}
}}}
}   // namespace f4m_14228d100

// @f4 0x14228d2c0
namespace f4m_14228d2c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228d2c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned __int64    UInt64;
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
    inline C* operator -> ()  const        { return pObject; }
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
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
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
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
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    bool GetTextAndParagraphFormat(const TextFormat** ppdestTextFmt, const ParagraphFormat** pdestParaFmt, UPInt pos);
    void SetDefaultTextFormat(const TextFormat* pdefaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat* pdefaultParagraphFmt);
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    void SetDefaultTextFormat(const TextFormat* pdefaultTextFmt)
    { pDocument->SetDefaultTextFormat(pdefaultTextFmt); }
    void SetDefaultParagraphFormat(const ParagraphFormat* pdefaultParagraphFmt)
    { pDocument->SetDefaultParagraphFormat(pdefaultParagraphFmt); }
    UPInt GetFirstCharInParagraph(UPInt indexOfChar);
public:
    void  SetDefaultTextAndParaFormat(UPInt cursorPos);
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
UPInt DocView::GetFirstCharInParagraph(UPInt indexOfChar)
{
    UPInt indexInPara = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
    StyledText::ParagraphsIterator pit = pDocument->GetParagraphByIndex(indexOfChar, &indexInPara);
    if (!pit.IsFinished())
    {
        return indexOfChar - indexInPara;
    }
    return Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
}
void DocView::SetDefaultTextAndParaFormat(UPInt cursorPos)
{
    const ParagraphFormat* pparaFmt = 0;
    const TextFormat* ptextFmt = 0;
    UPInt indexInPara = GetFirstCharInParagraph(cursorPos);
    if (indexInPara != Scaleform::UInt64(0xFFFFFFFFFFFFFFFF))
    {
        bool res;
        if (indexInPara != cursorPos)
            res = pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, cursorPos - 1);
        else
            res = pDocument->GetTextAndParagraphFormat(&ptextFmt, &pparaFmt, cursorPos);
        if (res)
        {
            SetDefaultParagraphFormat(pparaFmt);
            SetDefaultTextFormat(ptextFmt);
        }
    }
}
}}}
}   // namespace f4m_14228d2c0

// @f4 0x14228d3c0
namespace f4m_14228d3c0 {
struct RefCounted_14228d3c0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;   
};

struct Holder_14228d3c0
{
    char unk00[0x20];
    RefCounted_14228d3c0* object;   
};
void FUN_14210ecb0(void*);

void FUN_14228d3c0(Holder_14228d3c0* holder, RefCounted_14228d3c0* object)
{
    if (object != 0)
        ++object->refCount;

    RefCounted_14228d3c0* previous = holder->object;
    if (previous != 0)
        FUN_14210ecb0((void*)previous);

    holder->object = object;
}
}   // namespace f4m_14228d3c0

// @f4 0x14228d530
namespace f4m_14228d530 {
struct Object_142289840;

struct Listener_14228d530
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18(void* owner, uint32_t value);
};

struct Object_14228d530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Listener_14228d530* listener;   
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;                 
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t value;                 
    uint32_t unk94;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint8_t unk148;
    uint8_t unk149;
    uint8_t unk14a;
    uint8_t flags;                  
};
void FUN_1422861a0(Object_142289840*);
uint32_t FUN_142289f00(Object_14228d530* object);
void FUN_1423ebdd0(void* target, uint32_t value);

bool FUN_14228d530(Object_14228d530* object, uint32_t value)
{
    if ((object->flags & 3) != 0)
    {
        FUN_1422861a0((Object_142289840*)object);
        object->flags &= 0xfc;
    }

    uint32_t maxValue = FUN_142289f00(object);
    if (value > maxValue)
        value = maxValue;

    if (object->value != value)
    {
        FUN_1423ebdd0(&object->unk50, value);

        Listener_14228d530* listener = object->listener;
        if (listener != 0)
            listener->unk18(object, value);

        return true;
    }

    return false;
}
}   // namespace f4m_14228d530

// @f4 0x14228d790
namespace f4m_14228d790 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_142280350(void*);

void FUN_14228d790(Object* apArg1)
{
    FUN_142280350(apArg1->m10);
    apArg1->vf1(1);
}
}   // namespace f4m_14228d790

// @f4 0x14228d860
namespace f4m_14228d860 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object5* m28;
    uint8_t pad30[0x8];
    void* m38;
    void* m40;
    uint8_t pad48[0x103];
    unsigned char m14b;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual Object3* vf14(void*, int, void*);
};

struct Object3
{
    uint8_t pad0[0x38];
    unsigned int m38;
    unsigned int m3c;
    unsigned short m40;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned short m30;
};

extern Object2* DAT_146577eb0;
Object4* FUN_14228a540(Object*);
Object3* FUN_1423e76e0(Object3*);

void FUN_14228d860(Object* apArg1, void* apArg2, void* apArg3, bool highlightSelection)
{
    int tmp;
    apArg1->m38 = apArg2;
    apArg1->m40 = apArg3;
    if (highlightSelection)
    {
        if (apArg1->m28 == 0)
        {
            tmp = 0x4a;
            Object3* result = DAT_146577eb0->vf14(apArg1, 0 + 0x48, &tmp);
            Object3* value4;
            if (result != 0)
            {
                FUN_1423e76e0(result);
                result->m38 = 0xbf800000;
                result->m3c = 0xbf800000;
                result->m40 = 0;
                value4 = result;
            }
            else
            {
                value4 = 0;
            }
            apArg1->m28 = (Object5*)value4;
        }
        if (apArg3 < apArg2)
        {
            void* value = apArg3;
            apArg3 = apArg2;
            apArg2 = value;
        }
        if ((apArg1->m14b & 0x40) == 0)
        {
            if (apArg1->m28 == 0)
            {
                tmp = 0x4a;
                Object3* result3 = DAT_146577eb0->vf14(apArg1, 0x48, &tmp);
                Object3* value10;
                if (result3 != 0)
                {
                    FUN_1423e76e0(result3);
                    result3->m38 = 0xbf800000;
                    result3->m3c = 0xbf800000;
                    result3->m40 = 0;
                    value10 = result3;
                }
                else
                {
                    value10 = 0;
                }
                apArg1->m28 = (Object5*)value10;
            }
            Object4* result5 = FUN_14228a540(apArg1);
            uint64_t length = (uint8_t*)apArg3 - (uint8_t*)apArg2;
            if (result5->m0 != apArg2 || result5->m8 != (void*)length)
            {
                result5->m0 = apArg2;
                result5->m8 = (void*)length;
                apArg1->m28->m30 = 0;
            }
        }
    }
}
}   // namespace f4m_14228d860

// @f4 0x14228d990
namespace f4m_14228d990 {
extern "C" void* FUN_1423e76e0(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { BackgroundColorFlag = 8 };

    Color GetBackgroundColor() const
    {
        return (Flags & BackgroundColorFlag) ? BackgroundColor : Color(0, 0, 0, 0);
    }
    void SetBackgroundColor(unsigned long value)
    {
        Flags |= BackgroundColorFlag;
        BackgroundColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { FUN_1423e76e0(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionBackgroundColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x14228d990
void Scaleform::Render::Text::DocView::SetSelectionBackgroundColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)DAT_146577eb0->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            FUN_1423e76e0(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetBackgroundColor().ToColor32() != color)
    {
        info.SetBackgroundColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace f4m_14228d990

// @f4 0x14228da60
namespace f4m_14228da60 {
extern "C" void* FUN_1423e76e0(void* p);

namespace Scaleform
{
struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, const AllocInfo& info);
};

namespace Render
{
struct Color
{
    struct Rgb32
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    };

    union
    {
        Rgb32 Channels;
        uint32_t Raw;
    };

    Color& operator=(const Color& other)
    {
        Raw = other.Raw;
        return *this;
    }
    explicit Color(uint32_t packed) : Raw(packed) {}
    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    uint32_t ToColor32() const { return Raw; }
};

namespace Text
{
struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    uint8_t Flags;
    enum { TextColorFlag = 0x10 };

    Color GetTextColor() const
    {
        return (Flags & TextColorFlag) ? TextColor : Color(0, 0, 0, 0);
    }
    void SetTextColor(unsigned long value)
    {
        Flags |= TextColorFlag;
        TextColor = Color(value);
    }
};

struct HighlightDesc
{
    uint8_t pad00[0x2c];
    HighlightInfo Info;
};

struct __declspec(align(8)) Highlighter
{
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
    uint8_t pad32[6];

    Highlighter() { FUN_1423e76e0(this); }
    void Invalidate()
    {
        Valid = false;
        HasUnderline = 0;
    }
};

class DocView
{
public:
    struct __declspec(align(8)) HighlightDescLoc
    {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc()
        {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };

protected:
    HighlightDesc* GetSelectionHighlighterDesc() const;

public:
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    uint8_t pad30[0x11b];
    uint8_t RTFlags;

    void SetSelectionTextColor(unsigned long color);
};
}
}
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x14228da60
void Scaleform::Render::Text::DocView::SetSelectionTextColor(unsigned long color)
{
    if ((RTFlags & 0x40) != 0)
        return;

    if (pHighlight == 0)
    {
        AllocInfo info(0x4a);
        HighlightDescLoc* mem = (HighlightDescLoc*)DAT_146577eb0->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        HighlightDescLoc* highlight;
        if (mem != 0)
        {
            FUN_1423e76e0(mem);
            mem->HScrollOffset = -1.0f;
            mem->FormatCounter = 0;
            mem->VScrollOffset = -1.0f;
            highlight = mem;
        }
        else
        {
            highlight = 0;
        }
        pHighlight = highlight;
    }

    HighlightDesc* desc = GetSelectionHighlighterDesc();
    HighlightInfo& info = desc->Info;
    if (info.GetTextColor().ToColor32() != color)
    {
        info.SetTextColor(color);
        pHighlight->HighlightManager.Invalidate();
    }
}
}   // namespace f4m_14228da60

// @f4 0x14228db60
namespace f4m_14228db60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_142280ca0(void*);

void FUN_14228db60(Object* apArg1)
{
    FUN_142280ca0(apArg1->m10);
    apArg1->vf1(0x106);
}
}   // namespace f4m_14228db60

// @f4 0x14228db90
namespace f4m_14228db90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_142280d00(void*);

void FUN_14228db90(Object* apArg1)
{
    FUN_142280d00(apArg1->m10);
    apArg1->vf1(0x106);
}
}   // namespace f4m_14228db90

// @f4 0x14228dbf0
namespace f4m_14228dbf0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_142281170(uint64_t);

void FUN_14228dbf0(int64_t *argument1)
{
  *(uint8_t *)((int64_t)argument1 + 0x14b) = *(uint8_t *)((int64_t)argument1 + 0x14b) & 0xef;
  FUN_142281170((uint64_t)(argument1[2]));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1), (uint64_t)(1));
  return;
}
}   // namespace f4m_14228dbf0

// @f4 0x14228dcf0
namespace f4m_14228dcf0 {
namespace Scaleform { namespace Render { namespace Text {
class DocView;
class DocumentListener {
public:
    virtual ~DocumentListener();
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void View_OnVScroll(DocView& view, unsigned newScroll);
};
class LineBuffer {
public:
    unsigned GetVScrollOffset() const { return FirstVisibleLinePos; }
    void SetFirstVisibleLine(unsigned line);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    unsigned FirstVisibleLinePos;   // 20
};
class DocView {
public:
    unsigned GetMaxVScroll();
    bool SetVScrollOffset(unsigned vscroll);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    DocumentListener* pDocumentListener;   // 20
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    LineBuffer mLineBuffer;                // 50
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x14228dcf0
bool DocView::SetVScrollOffset(unsigned vscroll) {
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetVScrollOffset() != vscroll) {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (pDocumentListener)
            pDocumentListener->View_OnVScroll(*this, vscroll);
        return true;
    }
    return false;
}
}   // namespace f4m_14228dcf0

// @f4 0x14228dd60
namespace f4m_14228dd60 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14228dd60
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
    inline C* GetPtr() const               { return pObject; }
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    class Iterator
    {
    };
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
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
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
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline Rect<T>& Contract(T l, T t, T r, T b)  { x1+=l; x2-=r; y1+=t; y2-=b; return *this; }
    inline Rect<T>& Contract(T val)               { return Contract(val,val,val,val); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
    inline bool operator != (const Rect<T> &r) const       { return ((x1!=r.x1)||(x2!=r.x2)||(y1!=r.y1)||(y2!=r.y2) ); }
};
typedef Point<float> PointF;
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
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
protected:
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
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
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
public:
    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }
private:
    Ptr<ParagraphFormat>    pFormat;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        const Paragraph* GetPtr() const { return pPara; }
    };
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
public:
    const Paragraph* GetParagraph(unsigned paragraphIndex) const
    {
        return (paragraphIndex < GetParagraphsCount()) ? Paragraphs[paragraphIndex].GetPtr() : 0;
    }
    unsigned GetParagraphsCount() const { return (unsigned)Paragraphs.GetSize(); }
protected:
    ParagraphArrayType      Paragraphs;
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
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;
    void InvalidateCache()          { Flags |= Flag_InvalidCache; }
    bool IsNoClipping() const       { return (Flags & Flag_NoClipping) != 0; }
};
class LineBuffer
{
public:
    class Line
    {
    };
public:
    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache()          { Geom.InvalidateCache(); }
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
    };
    enum ViewAlignment
    {
        Align_Left   = 0,
        Align_Right  = 1,
        Align_Center = 2,
    };
    enum ViewVAlignment
    {
        VAlign_None   = 0,
        VAlign_Top    = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3,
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
protected:
    enum UseType { UseInternally, UseExternally };
    void SetViewRect(const RectF& rect, UseType ut);
    bool ContainsNonLeftAlignment() const;
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    void SetCompleteReformatReq()   { RTFlags |= RTFlags_CompleteReformatReq; }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0 ; }
    bool     SetHScrollOffset(unsigned hscroll);
    bool     SetVScrollOffset(unsigned vscroll);
    unsigned  GetMaxHScroll();
    unsigned  GetMaxVScroll();
    ViewAlignment GetAlignment() const { return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask); }
    ViewVAlignment GetVAlignment() const { return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
public:
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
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
// @f4-second-body 0x142284980
bool DocView::ContainsNonLeftAlignment() const
{
    for (unsigned i = 0, n = pDocument->GetParagraphsCount(); i < n; ++i)
    {
        const Paragraph* ppara = pDocument->GetParagraph(i);
        if (ppara->GetFormat()->GetAlignment() != ParagraphFormat::Align_Left)
            return true;
    }
    return false;
}
void DocView::SetViewRect(const RectF& rect, UseType ut)
{
    if (rect != ViewRect)
    {
        unsigned oldW = (unsigned)ViewRect.Width();
        unsigned oldH = (unsigned)ViewRect.Height();
        ViewRect = rect;
        RectF textRect = ViewRect;
        textRect.Contract(Render::Text::PixelsToFixp(2.f));
        mLineBuffer.SetVisibleRect(textRect);
        if (ut == UseExternally)
        {
            unsigned newW = (unsigned)ViewRect.Width();
            unsigned newH = (unsigned)ViewRect.Height();
            if (GetTextAutoSize() != TAS_None ||
                (oldW != newW && (IsWordWrap() ||
                    (newW < oldW && mLineBuffer.Geom.IsNoClipping()) ||
                    GetAlignment() != Align_Left || ContainsNonLeftAlignment())) ||
                (newH < oldH && mLineBuffer.Geom.IsNoClipping()) ||
                (GetVAlignment() != VAlign_None && GetVAlignment() != VAlign_Top)
                )
            {
                SetCompleteReformatReq();
            }
            else
            {
                ++FormatCounter;
                unsigned maxHScroll = GetMaxHScroll();
                if(GetHScrollOffsetValue() > maxHScroll)
                {
                    SetHScrollOffset(maxHScroll);
                }
                unsigned maxVScroll = GetMaxVScroll();
                if(GetVScrollOffsetValue() > maxVScroll)
                {
                    SetVScrollOffset(maxVScroll);
                }
                mLineBuffer.InvalidateCache();
            }
        }
    }
}
// @f4-second-body 0x14228dcf0
bool    DocView::SetVScrollOffset(unsigned vscroll)
{
    bool rv = false;
    unsigned maxVScroll = GetMaxVScroll();
    if (vscroll > maxVScroll)
        vscroll = maxVScroll;
    if (mLineBuffer.GetFirstVisibleLineIndex() != vscroll)
    {
        mLineBuffer.SetFirstVisibleLine(vscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnVScroll(*this, vscroll);
        }
        rv = true;
    }
    return rv;
}
}}}
}   // namespace f4m_14228dd60

// @f4 0x14228dfb0
namespace f4m_14228dfb0 {
namespace Scaleform
{
	namespace Render
	{
		namespace Text
		{
			class DocView
			{
			public:
				enum { Flags_WordWrap = 0x08 };
				enum { RTFlags_ReformatReq = 0x02 };

				void SetWordWrap();
				bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
				void SetReformatReq() { RTFlags |= RTFlags_ReformatReq; }

				uint8_t unk000[0x148];
				uint8_t Flags;     // 148
				uint8_t unk149[2];
				uint8_t RTFlags;   // 14B
			};

			// src: PC_PDB_2019 0x14228dfb0
			void DocView::SetWordWrap()
			{
				if (!IsWordWrap()) {
					Flags |= Flags_WordWrap;
					SetReformatReq();
				}
			}
		}
	}
}
}   // namespace f4m_14228dfb0

// @f4 0x14228dfd0
namespace f4m_14228dfd0 {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer { public: class GlyphEntry { public: unsigned int field00; unsigned short field04; unsigned short flags; void SetWordWrapSeparator(); }; };
// src: PC_PDB_2019 0x14228dfd0
void LineBuffer::GlyphEntry::SetWordWrapSeparator() { flags |= 8; }
} } }
}   // namespace f4m_14228dfd0

// @f4 0x14228dfe0
namespace f4m_14228dfe0 {
namespace Scaleform {
namespace Render {
namespace Text {

struct ImageSubstCmp {
    static int StrCompare(const wchar_t* dst, unsigned __int64 dstlen, const wchar_t* src,
                          unsigned __int64 srclen, bool insertion);
};

}
}
}

// src: PC_PDB_2019 0x14228dfe0
int Scaleform::Render::Text::ImageSubstCmp::StrCompare(const wchar_t* dst, unsigned __int64 dstlen,
                                                       const wchar_t* src, unsigned __int64 srclen,
                                                       bool insertion)
{
    if (dstlen != 0)
    {
        int dstDiff = (int)dstlen;
        int srcDiff = (int)srclen;
        int a = 0, b = 0;

        do
        {
            a = *dst++;
            b = *src++;
            if (--dstlen == 0 || a == 0)
                break;
            if (a != b)
                return a - b;
        } while (--srclen != 0);

        if (a != b)
            return a - b;
        if (srclen == 0 || (insertion && dstlen == 0))
            return a - b;
        return dstDiff - srcDiff;
    }
    return -(int)srclen;
}
}   // namespace f4m_14228dfe0
