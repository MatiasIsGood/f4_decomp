// src/f4staging/f4blk_142280000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422861a0
#pragma push_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma push_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma push_macro("GFX_TEXT_GUTTER")
#pragma push_macro("SF_MAX_FLOAT")
namespace f4m_1422861a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::Format
// src: PC_PDB_2019 0x1422861a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef unsigned short   UInt16;
typedef short            SInt16;
typedef unsigned char    UInt8;
typedef signed char      SInt8;
typedef unsigned char    UByte;

#define SF_MAX_FLOAT 3.402823466e+38f

namespace Alg {
template <typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> inline int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void* Alloc(UPInt size, UPInt info) = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* DAT_146577eb0;

class Log;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template<class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template<class C>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
    void  Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
    void  Free() { Clear(); }
};

template<class C, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    ~HashSetBase()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
};

template<class C, class U>
class HashIdentityDH
{
public:
    HashSetBase<HashNode<C, U>, AllocatorDH, HashsetNodeEntry<HashNode<C, U> > > mHash;
};

template<class T>
class ArrayLH
{
public:
    struct DataType
    {
        T*    Data;
        UPInt Size;
        UPInt Capacity;
    } Data;
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }

    class Iterator
    {
        ArrayLH<T>* pArray;
        SPInt       CurIndex;
    public:
        Iterator(ArrayLH<T>* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}
        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        T& operator*() const { return (*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    };
    Iterator Begin() { return Iterator(this); }
};

namespace Render {

namespace Text {
template <typename T> inline T PixelsToFixp(T x) { return T((x) * T(20.)); }
}
#define GFX_TEXT_GUTTER         Render::Text::PixelsToFixp(2.f)
#define GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE PixelsToFixp(6)
#define GFX_EDIT_HSCROLL_DELTA PixelsToFixp(60)

template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline T Width() const  { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline void SetWidth(T width)   { x2 = (x1 + width); }
    inline void SetHeight(T height) { y2 = (y1 + height); }
    inline Rect<T>& Contract(T l, T t, T r, T b) { x1 += l; x2 -= r; y1 += t; y2 -= b; return *this; }
    inline Rect<T>& Contract(T val) { return Contract(val, val, val, val); }
    inline const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator != (const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};

typedef Rect<float> RectF;

class Font
{
public:
    enum FontFlags { FF_PixelAligned = 0x8000 };
    virtual ~Font() {}
    bool IsPixelAligned() const { return (Flags & FF_PixelAligned) != 0; }
    void*    Pad08;
    void*    Pad10;
    UInt32   Pad18;
    unsigned Flags;
};

namespace Text {

class TextFormat;
class CompositionStringBase;

class FontHandle : public RefCountVImpl
{
public:
    void*    Pad10;
    void*    Pad18;
    void*    Pad20;
    void*    Pad28;
    Font*    pFont;
    Font* GetFont() const { return pFont; }
};

class Paragraph
{
public:
    void*   pVtbl;
    void*   Pad08;
    void*   Pad10;
    void*   Pad18;
    void*   Pad20;
    void*   Pad28;
    void*   Pad30;
    UPInt   StartIndex;
    UInt32  UniqueId;
    UInt16  ModCounter;
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const;
    UInt32 GetId() const        { return UniqueId; }
    UInt16 GetModCounter() const{ return ModCounter; }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    operator Paragraph*() const { return pPara; }
};

class StyledText
{
public:
    virtual ~StyledText() {}
    int RefCount;
    void* pTextAllocator;
    typedef ArrayLH<ParagraphPtrWrapper> ParagraphArrayType;
    typedef ParagraphArrayType::Iterator ParagraphsIterator;
    ParagraphArrayType Paragraphs;
    ParagraphsIterator GetParagraphIterator() { return Paragraphs.Begin(); }
};

class Highlighter
{
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase() {}
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos) = 0;
    virtual UPInt TextPos2GlyphPos(UPInt textPos) = 0;
    virtual UPInt GlyphPos2TextPos(UPInt glyphPos) = 0;
    virtual CompositionStringBase* GetCompositionString() = 0;
    int RefCount;
};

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
    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
    void SetNoClipping()            { Flags |= Flag_NoClipping; }
    void ClearNoClipping()          { Flags &= ~Flag_NoClipping; }
};

class LineBuffer
{
public:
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

        unsigned GetTextPos() const         { return TextPos; }
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        unsigned GetTextLength() const { return TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x)  { OffsetX = x; }
        void SetOffsetY(int y)  { OffsetY = y; }
        unsigned GetParagraphId() const        { return ParagraphId; }
        UInt16   GetParagraphModId() const     { return ParagraphModId; }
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
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
        int   GetLeading() const       { return int(Leading); }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int x) { OffsetX = x; }
        void SetOffsetY(int y) { OffsetY = y; }
        unsigned GetParagraphId() const         { return ParagraphId; }
        UInt16   GetParagraphModId() const      { return ParagraphModId; }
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
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        Alignment GetAlignment() const { return (Alignment)((MemSize >> Shift_Alignment) & Mask_Alignment);}
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        unsigned GetTextLength() const   { return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength(); }
        int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        void SetOffsetX(int x) { (IsData8()) ? Data8.SetOffsetX(x) : Data32.SetOffsetX(x); }
        void SetOffsetY(int y) { (IsData8()) ? Data8.SetOffsetY(y) : Data32.SetOffsetY(y); }
        unsigned GetParagraphId() const       { return (IsData8()) ? Data8.GetParagraphId() : Data32.GetParagraphId(); }
        UInt16   GetParagraphModId() const    { return (IsData8()) ? Data8.GetParagraphModId() : Data32.GetParagraphModId(); }
    };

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
        Iterator(const Iterator& it):
            pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
            StaticText(it.StaticText) {}

        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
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
        void Remove(unsigned num = 1)
        {
            if(!IsFinished())
            {
                pLineBuffer->RemoveLines(CurrentPos, num);
            }
        }
        Iterator operator+(unsigned delta) const
        {
            return Iterator(*pLineBuffer, CurrentPos + delta, YOffset);
        }
        unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    };

    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }

    Iterator Begin()                        { return Iterator(*this); }

    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    void     RemoveLines(unsigned lineIdx, unsigned num);
    void        SetFirstVisibleLine(unsigned line);
    unsigned    GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    void        SetHScrollOffset(unsigned offset);
    unsigned    GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache()          { Geom.InvalidateCache(); }
    bool IsStaticText() const       { return Geom.IsStaticText(); }
    void Scale(float scaleFactor);
    int  GetMinLineHeight() const;
    FontHandle* FindFirstFontInfo() const;
    void CheckIntegrity() const {}

    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;

    class TextLineAllocator
    {
    public:
        void FreeLine(Line* ptr);
    } LineAllocator;

    unsigned                LastHScrollOffset;
};

template <class T>
struct CachedPrimValue
{
    T       Value;
    UInt16  FormatCounter;
};

class DocView;

class GFxLineCursor
{
public:
    void*       pPrevGrec;
    void*       pLastFont;
    unsigned    LastCharCode;
    unsigned    LastGlyphIndex;
    float       LastAdvance;
    int         LastGlyphWidth;
    int         FirstGlyphWidth;
    UInt32      LastColor;
    void*       pComposStr;
    UPInt       ComposStrPosition;
    UPInt       ComposStrLength;
    UPInt       ComposStrCurPos;
    DocView*    pDocView;
    const Paragraph* pParagraph;
    int         LineWidth;
    int         LineWidthWithoutTrailingSpaces;
    unsigned    LineLength;
    float       MaxFontAscent;
    float       MaxFontDescent;
    float       MaxFontLeading;
    UPInt       CharIterData[13];
    UPInt       CharInfoHolderData[3];
    int         Indent;
    int         LeftMargin;
    int         RightMargin;
    UPInt       GlyphInsData[3];
    unsigned    NumOfSpaces;
    unsigned    NumOfTrailingSpaces;
    float       FontScaleFactor;
    UPInt       RLCharIterData[5];
    bool        RightToLeft;
    bool        LastKerning;
    bool        LineHasNewLine;
    UPInt       NumChars;

    ~GFxLineCursor();
};

class DocView
{
public:
    class DocumentText : public StyledText {};
    class DocumentListener
    {
    protected:
        enum
        {
            Mask_OnLineFormat       = 0x01,
            Mask_OnScroll           = 0x02,
            Mask_OnMaxScrollChanged = 0x04,
            Mask_OnViewChanged      = 0x08,
            Mask_BidirectionalText  = 0x10
        };
        int             RefCount;
        int             RefCountPad;
        UInt8           HandlersMask;
    public:
        bool DoesHandleOnMaxScrollChanged() const { return (HandlersMask & Mask_OnMaxScrollChanged) != 0; }
        bool DoesHandleOnViewChanged() const { return (HandlersMask & Mask_OnViewChanged) != 0; }

        virtual ~DocumentListener() {}
        virtual bool    View_OnLineFormat(DocView&, void*) { return false; }
        virtual bool    View_PrepareBidiText(DocView&, const wchar_t*, UPInt, wchar_t*, unsigned*, bool*) { return false; }
        virtual void    View_OnHScroll(DocView& , unsigned) { }
        virtual void    View_OnVScroll(DocView& , unsigned) { }
        virtual void    View_OnMaxScrollChanged(DocView&) {  }
        virtual void    View_OnChanged(DocView&)                  {}
    };
    struct HighlightDescLoc
    {
        Highlighter         HighlightManager;
    };
    class ImageSubstitutor;
    typedef HashIdentityDH<const TextFormat*, Ptr<FontHandle> > FontCache;
    struct FindFontInfo
    {
        FontCache*          pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        void*               pReserved;
        Ptr<FontHandle>     pCurrentFont;
    };

    enum ViewAlignment
    {
        Align_Left   = 0,
        Align_Right  = 1,
        Align_Center = 2
    };
    enum ViewVAlignment
    {
        VAlign_None   = 0,
        VAlign_Top    = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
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
    enum UseType { UseInternally, UseExternally };
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8
    };
    enum
    {
        RTFlags_ReformatReq         = 0x1,
        RTFlags_CompleteReformatReq = 0x2,
        RTFlags_BitmapFontUsed      = 0x20
    };

    void*                       pVtbl;
    int                         RefCount;
    Ptr<DocumentText>           pDocument;
    Ptr<FontHandle>             pFontManager;
    Ptr<DocumentListener>       pDocumentListener;
    HighlightDescLoc*           pHighlight;
    ImageSubstitutor*           pImageSubstitutor;
    UPInt                       BeginSelection;
    UPInt                       EndSelection;
    LineBuffer                  mLineBuffer;
    RectF                       ViewRect;
    UInt32                      TextWidth;
    UInt32                      TextHeight;
    UInt32                      MaxLength;
    CachedPrimValue<unsigned>   MaxVScroll;
    Ptr<EditorKitBase>          pEditorKit;
    void*                       Filter[10];
    Ptr<Log>                    pLog;
    UInt32                      BorderColor;
    UInt32                      BackgroundColor;
    UInt16                      FormatCounter;
    UInt16                      FontScaleFactor;
    float                       Outline;
    UInt8                       Flags;
    UInt8                       AlignProps;
    UInt8                       FlagsEx;
    UInt8                       RTFlags;

    void Format();

    StyledText* GetStyledText() const { return pDocument; }
    void ClearReformatReq()   { RTFlags &= (~(RTFlags_ReformatReq | RTFlags_CompleteReformatReq)); }
    bool IsCompleteReformatReq() const{ return (RTFlags & RTFlags_CompleteReformatReq) != 0; }
    bool IsReformatReq() const{ return (RTFlags & (RTFlags_ReformatReq | RTFlags_CompleteReformatReq)) != 0; }
    void SetCompleteReformatReq()   { RTFlags |= RTFlags_CompleteReformatReq; }
    void SetBitmapFontFlag()     { RTFlags |= RTFlags_BitmapFontUsed; }
    void ClearBitmapFontFlag()   { RTFlags &= (~RTFlags_BitmapFontUsed); }
    bool IsAutoSizeX() const{ return (Flags & Flags_AutoSizeX) != 0; }
    bool IsAutoSizeY() const{ return (Flags & Flags_AutoSizeY) != 0; }
    bool IsMultiline() const{ return (Flags & Flags_Multiline) != 0; }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    ViewAlignment GetAlignment() const { return ViewAlignment((AlignProps >> Align_Shift) & Align_Mask); }
    ViewVAlignment GetVAlignment() const { return ViewVAlignment((AlignProps >> VAlign_Shift) & VAlign_Mask); }
    ViewTextAutoSize GetTextAutoSize() const { return ViewTextAutoSize((AlignProps >> TAS_Shift) & TAS_Mask); }
    const RectF& GetTextRect() const { return mLineBuffer.Geom.VisibleRect; }
    EditorKitBase* GetEditorKit()             { return pEditorKit; }
    const EditorKitBase* GetEditorKit() const { return pEditorKit; }
    bool HasEditorKit() const                 { return (pEditorKit.GetPtr() != 0); }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool IsReadOnly() const
    {
        return !HasEditorKit() || GetEditorKit()->IsReadOnly();
    }
    UPInt TextPos2GlyphOffset(UPInt textPos)
    {
        if (pEditorKit)
            return pEditorKit->TextPos2GlyphOffset(textPos);
        return textPos;
    }
    unsigned GetMaxHScrollValue() const;
    unsigned GetMaxVScrollValue() const { return MaxVScroll.Value; }
    unsigned GetHScrollOffsetValue() const { return mLineBuffer.GetHScrollOffset(); }
    unsigned GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
    unsigned GetMaxHScroll();

    unsigned GetMaxVScroll();
    unsigned GetBottomVScroll();
    bool SetHScrollOffset(unsigned hscroll);
    bool SetVScrollOffset(unsigned vscroll);
    void SetViewRect(const RectF& rect, UseType ut)
    {
        if (rect != ViewRect)
        {
            ViewRect = rect;
            RectF textRect = ViewRect;
            textRect.Contract(GFX_TEXT_GUTTER);
            mLineBuffer.SetVisibleRect(textRect);
            if (ut == UseExternally)
            {
                SetCompleteReformatReq();
            }
        }
    }
};

class ParagraphFormatter
{
    DocView*                        pDocView;
    const Paragraph*                pParagraph;
    const void*                     pParaFormat;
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
    bool                            HasLineFormatHandler;

    wchar_t                         TextBufForCustomFormat[256];
    wchar_t*                        pTextBufForCustomFormat;
    UPInt                           TextBufLen;

    unsigned                        NewLen;
    unsigned                        NewSize;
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
    bool                            isNbsp;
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
    bool                            ForceVerticalCenterAutoSize;

    ParagraphFormatter(DocView*, Log* plog);
    ~ParagraphFormatter()
    {
        if (pDynLine)
            pDocView->mLineBuffer.LineAllocator.FreeLine(pDynLine);
        AllocatorDH::Free(NewParaText);
        AllocatorDH::Free(IndexMap);
        AllocatorDH::Free(MirroredBits);
    }
    void Format(const Paragraph& paragraph);
};

void DocView::Format()
{
    RectF _textRect = ViewRect;
    _textRect.Contract(GFX_TEXT_GUTTER);
    mLineBuffer.SetVisibleRect(_textRect);

    StyledText* pstyledText = GetStyledText();
    if (!pstyledText)
        return;

    unsigned oldMaxHScroll = GetMaxHScrollValue();
    unsigned oldMaxVScroll = GetMaxVScrollValue();

    if (GetTextAutoSize() != TAS_None)
        SetCompleteReformatReq();

    StyledText::ParagraphsIterator paraIter = pstyledText->GetParagraphIterator();
    LineBuffer::Iterator linesIt = mLineBuffer.Begin();

    ParagraphFormatter formatter(this, pLog);
    int textWidth = 0, textHeight = 0;

    while(!paraIter.IsFinished())
    {
        const Paragraph* ppara = *paraIter;
        if (!linesIt.IsFinished())
        {
            LineBuffer::Line& curLine = *linesIt;

            if (!IsCompleteReformatReq() &&
                ppara->GetId() == curLine.GetParagraphId() &&
                ppara->GetModCounter() == curLine.GetParagraphModId())
            {
                UPInt pos = TextPos2GlyphOffset(ppara->GetStartIndex());
                for(; !linesIt.IsFinished(); ++linesIt)
                {
                    LineBuffer::Line& curLine = *linesIt;
                    if (ppara->GetId() != curLine.GetParagraphId())
                        break;
                    curLine.SetTextPos((unsigned)pos);
                    int oldX = (int)curLine.GetOffsetX();
                    int oldY = (int)curLine.GetOffsetY();

                    pos += curLine.GetTextLength();
                    curLine.SetOffsetY(formatter.NextOffsetY);

                    textWidth  =  Alg::Max(textWidth, curLine.GetWidth());
                    if (ppara->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
                        textHeight =  int(formatter.NextOffsetY + curLine.GetHeight());

                    formatter.NextOffsetY += curLine.GetHeight() + curLine.GetLeading();

                    if (IsAutoSizeX())
                    {
                        switch(curLine.GetAlignment())
                        {
                        case LineBuffer::Line::Align_Right:
                            curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width()) - curLine.GetWidth()));
                            formatter.NeedRecenterLines = true;
                            break;
                        case LineBuffer::Line::Align_Center:
                            curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width() / 2) - curLine.GetWidth() / 2));
                            formatter.NeedRecenterLines = true;
                            break;

                        default: break;
                        }
                    }
                    if (oldX != (int)curLine.GetOffsetX() || oldY != (int)curLine.GetOffsetY())
                        mLineBuffer.InvalidateCache();
                }
                ++paraIter;
                continue;
            }
            else
            {
                bool paraWasRemoved = (curLine.GetTextPos() == ~0u);
                if (paraWasRemoved)
                {
                    unsigned l = 0;
                    UInt32 paraId = curLine.GetParagraphId();
                    for(LineBuffer::Iterator it = linesIt; !it.IsFinished(); ++l, ++it)
                    {
                        LineBuffer::Line& curLine = *it;
                        if (curLine.GetParagraphId() != paraId)
                            break;
                    }
                    if (l > 0)
                    {
                        linesIt.Remove(l);
                        mLineBuffer.InvalidateCache();
                    }
                    continue;
                }
                else if ((ppara->GetId() == curLine.GetParagraphId() && ppara->GetModCounter() != curLine.GetParagraphModId()))
                {
                    unsigned l = 0;
                    for(LineBuffer::Iterator it = linesIt; !it.IsFinished(); ++l, ++it)
                    {
                        LineBuffer::Line& curLine = *it;
                        if (curLine.GetParagraphId() != ppara->GetId())
                            break;
                    }
                    linesIt.Remove(l);
                    mLineBuffer.InvalidateCache();
                }
            }
        }

        formatter.pLinesIter     = &linesIt;
        formatter.ParaYOffset    = formatter.NextOffsetY;
        formatter.Format(*ppara);
        mLineBuffer.InvalidateCache();

        textWidth  =  Alg::Max(textWidth, formatter.ParaWidth);

        if (ppara->GetLength() != 0 || (HasEditorKit() && !GetEditorKit()->IsReadOnly()))
            textHeight = int(formatter.ParaYOffset + formatter.ParaHeight);

        ++paraIter;
    }
    if (!linesIt.IsFinished())
    {
        linesIt.Remove(mLineBuffer.GetSize() - linesIt.GetIndex());
        mLineBuffer.InvalidateCache();
    }

    TextWidth = (UInt32)textWidth;
    TextHeight = (UInt32)textHeight;

    ++FormatCounter;

    ClearReformatReq();

    bool valignApplied = false;
    ViewVAlignment valign = GetVAlignment();
    if (IsAutoSizeX() || IsAutoSizeY() || formatter.ForceVerticalCenterAutoSize)
    {
        RectF newViewRect = ViewRect;
        if (IsAutoSizeX())
        {
            float newW = TextWidth + GFX_TEXT_GUTTER*2;

            switch(GetAlignment())
            {
            case Align_Center:
                newViewRect.x1 += newViewRect.Width()/2 - newW/2;
                break;
            case Align_Right:
                newViewRect.x1 = newViewRect.x2 - newW;
                break;

            default: break;
            }
            newViewRect.SetWidth(newW);
        }

        if (IsAutoSizeY() || formatter.ForceVerticalCenterAutoSize)
        {
            float newH = TextHeight + GFX_TEXT_GUTTER*2;
            if ((valign == VAlign_None && formatter.ForceVerticalCenterAutoSize) || valign == VAlign_Center)
            {
                newViewRect.y1 += newViewRect.Height()/2 - newH/2;
            }
            else if (valign == VAlign_Bottom)
            {
                newViewRect.y1 = newViewRect.y2 - newH;
            }
            newViewRect.SetHeight(newH);
            valignApplied = true;
        }

        if (newViewRect != ViewRect)
        {
            SetViewRect(newViewRect, UseInternally);
        }
    }

    ViewTextAutoSize tas;
    if ((tas = GetTextAutoSize()) != TAS_None)
    {
        RectF maxTextRect = ViewRect;
        maxTextRect.Contract(GFX_TEXT_GUTTER);

        if (!IsMultiline() && valign == VAlign_None)
        {
            valign = VAlign_Center;
        }
        float scale = 1.f;
        float hscale = 1.f, vscale = 1.f;
        if (tas == TAS_Shrink)
        {
            if (textWidth > maxTextRect.Width())
            {
                hscale = maxTextRect.Width()/textWidth;
            }
            if (textHeight > maxTextRect.Height())
            {
                vscale = maxTextRect.Height()/textHeight;
            }
            scale = Alg::Min(vscale, hscale);
        }
        else if (tas == TAS_Fit)
        {
            hscale = vscale = SF_MAX_FLOAT;
            if (textWidth >= 20)
                hscale = maxTextRect.Width()/textWidth;
            if (textHeight >= 20)
                vscale = maxTextRect.Height()/textHeight;
            scale = Alg::Min(vscale, hscale);
            if (scale == SF_MAX_FLOAT)
                scale = 1.0f;
        }
        if (scale != 1.f)
        {
            int minLineH = mLineBuffer.GetMinLineHeight();
            if (minLineH > 0)
            {
                float fmlh = float(minLineH);
                if (fmlh*scale < GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE)
                    scale = GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE/fmlh;
            }
            TextWidth  = (UInt32)(textWidth  * scale);
            TextHeight = (UInt32)(textHeight * scale);
            mLineBuffer.Scale(scale);
        }
    }

    bool needOnScroller = false;
    unsigned maxVScroll = GetMaxVScroll();
    if(GetVScrollOffsetValue() > maxVScroll)
    {
        SetVScrollOffset(maxVScroll);
    }
    else if (maxVScroll != oldMaxVScroll)
    {
        needOnScroller = true;
    }

    if (!valignApplied && valign != VAlign_None && !IsAutoSizeY())
    {
        RectF maxTextRect = ViewRect;
        maxTextRect.Contract(GFX_TEXT_GUTTER);

        RectF newTextRect = GetTextRect();
        float textHeight = float(TextHeight);
        if (textHeight < maxTextRect.Height())
        {
            switch(valign)
            {
            case VAlign_Top:
                newTextRect = maxTextRect;
                break;
            case VAlign_Center:
                newTextRect.y1 = maxTextRect.y1 + (maxTextRect.Height()/2 - textHeight/2);
                break;
            case VAlign_Bottom:
                newTextRect.y1 = maxTextRect.y2 - textHeight;
                break;
            default: break;
            }
            mLineBuffer.SetVisibleRect(newTextRect);
        }
        else
        {
            newTextRect = maxTextRect;
            if (valign == VAlign_Center || valign == VAlign_Bottom)
            {
                float visTextHeight = 0;
                LineBuffer::Iterator linesIt = mLineBuffer.Begin() + GetBottomVScroll();
                for(int i = 0; !linesIt.IsFinished(); --linesIt, ++i)
                {
                    LineBuffer::Line& curLine = *linesIt;
                    int lh = curLine.GetHeight();
                    if (i != 0)
                        lh += curLine.GetLeading();
                    if (visTextHeight + float(lh) <= maxTextRect.Height())
                        visTextHeight += lh;
                    else
                        break;
                }
                if (valign == VAlign_Bottom)
                    newTextRect.y1 = maxTextRect.y2 - visTextHeight;
                else
                    newTextRect.y1 = maxTextRect.y1 + (maxTextRect.Height()/2 - visTextHeight/2);
            }
            mLineBuffer.SetVisibleRect(newTextRect);
        }
    }
    if (formatter.NeedRecenterLines)
    {
        LineBuffer::Iterator linesIt = mLineBuffer.Begin();
        for(; !linesIt.IsFinished(); ++linesIt)
        {
            LineBuffer::Line& curLine = *linesIt;
            switch(curLine.GetAlignment())
            {
            case LineBuffer::Line::Align_Right:
                curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width()) - curLine.GetWidth()));
                break;
            case LineBuffer::Line::Align_Center:
                curLine.SetOffsetX(Alg::Max(0, Alg::IRound(GetTextRect().Width() / 2) - curLine.GetWidth() / 2));
                break;

            default: break;
            }
        }
    }

    unsigned maxHScroll = GetMaxHScroll();
    if(GetHScrollOffsetValue() > maxHScroll)
    {
        SetHScrollOffset(maxHScroll);
    }
    else if (maxHScroll != oldMaxHScroll)
    {
        needOnScroller = true;
    }
    if (pDocumentListener)
    {
        if (needOnScroller && pDocumentListener->DoesHandleOnMaxScrollChanged())
            pDocumentListener->View_OnMaxScrollChanged(*this);
        if (pDocumentListener->DoesHandleOnViewChanged())
            pDocumentListener->View_OnChanged(*this);
    }

    if (IsReadOnly() &&
        TextWidth <= ViewRect.Width() && TextHeight <= ViewRect.Height() &&
        GetHScrollOffsetValue() == 0)
    {
        mLineBuffer.Geom.SetNoClipping();
    }
    else
        mLineBuffer.Geom.ClearNoClipping();

    mLineBuffer.CheckIntegrity();

    if (pHighlight)
    {
        pHighlight->HighlightManager.UpdateGlyphIndices
            ((HasEditorKit()) ? GetEditorKit()->GetCompositionString() : 0);
    }

    ClearBitmapFontFlag();
    if (mLineBuffer.Lines.GetSize() > 0 && mLineBuffer.Lines[0]->GetNumGlyphs() > 0)
    {
        FontHandle* pfont;
        if ((pfont = mLineBuffer.FindFirstFontInfo()) != 0)
        {
            if (pfont->GetFont()->IsPixelAligned())
            {
                SetBitmapFontFlag();
            }
        }
    }
}

inline bool DocView::SetHScrollOffset(unsigned hscroll)
{
    bool rv = false;
    unsigned maxHScroll = GetMaxHScroll();
    if (hscroll > maxHScroll)
        hscroll = maxHScroll;
    if (mLineBuffer.GetHScrollOffset() != hscroll)
    {
        mLineBuffer.SetHScrollOffset(hscroll);
        if (GetDocumentListener())
        {
            GetDocumentListener()->View_OnHScroll(*this, hscroll);
        }
        rv = true;
    }
    return rv;
}
inline bool DocView::SetVScrollOffset(unsigned vscroll)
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

inline unsigned DocView::GetMaxHScrollValue() const
{
    if (IsWordWrap())
        return 0;
    int editorDelta = (!IsReadOnly()) ? GFX_EDIT_HSCROLL_DELTA : 0;
    unsigned v = unsigned(Alg::Max(0.f, ((TextWidth > 0) ? float(TextWidth) : 0) -
        GetTextRect().Width() + editorDelta));
    return v;
}

inline unsigned DocView::GetMaxHScroll()
{
    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    return GetMaxHScrollValue();
}

}}} // Scaleform::Render::Text
}   // namespace f4m_1422861a0
#pragma pop_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma pop_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma pop_macro("GFX_TEXT_GUTTER")
#pragma pop_macro("SF_MAX_FLOAT")
