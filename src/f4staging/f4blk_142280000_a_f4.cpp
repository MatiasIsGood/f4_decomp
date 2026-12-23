// src/f4staging/f4blk_142280000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14228a8e0
#pragma push_macro("SF_INLINE")
namespace f4m_14228a8e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::HandleCustomWordWrap
// src: PC_PDB_2019 0x14228a8e0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef unsigned int     UInt32;

#define SF_INLINE __forceinline

namespace Alg {
template <typename T> SF_INLINE const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> SF_INLINE const T Abs(const T v) { return (v >= 0) ? v : -v; }
template <typename T> SF_INLINE int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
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

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void FUN_14210ec90();
    void Release() { FUN_14210ec90(); }
};

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T> struct Rect
{
    T x1, y1, x2, y2;
};

struct __declspec(align(16)) RectF
{
    float x1, y1, x2, y2;
};

namespace Render {

class Font
{
public:
    virtual ~Font() {}
    virtual const char* GetName() const = 0;
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
};

namespace Text {

class FontHandle : public RefCountVImpl
{
    char  Pad[0x28];
    Font* pFont;
public:
    Font* GetFont() const { return pFont; }
};

class CompositionStringBase : public RefCountVImpl {};

class TextFormat
{
    void*    Pad0;
    unsigned RefCount;
public:
    ~TextFormat();
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }
};

class TextAllocator
{
    char        Pad[0x30];
    MemoryHeap* pHeap;
public:
    void* AllocRaw(UPInt numBytes)
    {
        return pHeap->Alloc(numBytes, 0);
    }
    void FreeRaw(void* pstr)
    {
        DAT_146577eb0->Free(pstr);
    }
};

class StyledText
{
public:
    TextAllocator* FUN_14227a8c0() const;
    TextAllocator* GetAllocator() const { return FUN_14227a8c0(); }
};

class ParagraphFormat
{
public:
    enum AlignType
    {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };
private:
    void*     pAllocator;
    unsigned  RefCount;
    unsigned* pTabStops;
    UInt16    BlockIndent;
    short     Indent;
    short     Leading;
    UInt16    LeftMargin;
    UInt16    RightMargin;
    enum
    {
        Mask_Align            = 0x600,
        Shift_Align           = 9
    };
    UInt16 PresentMask;
public:
    AlignType GetAlignment() const     { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
};

class Paragraph
{
    char     Pad[0x38];
    UPInt    StartIndex;
public:
    UPInt GetStartIndex() const { return StartIndex; }
};

class DocView;

struct LineFormatDesc
{
    const wchar_t*  pParaText;
    UPInt           ParaTextLen;
    float*          pWidths;
    UPInt           LineStartPos;
    UPInt           NumCharsInLine;
    float           VisibleRectWidth;
    float           CurrentLineWidth;
    float           LineWidthBeforeWordWrap;
    float           DashSymbolWidth;
    enum
    {
        Align_Left      = 0,
        Align_Right     = 1,
        Align_Center    = 2,
        Align_Justify   = 3
    };
    UInt8           Alignment;
    UPInt           ProposedWordWrapPoint;
    bool            UseHyphenation;
};

class DocumentListener
{
public:
    virtual ~DocumentListener() {}
    virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& desc) = 0;
};

class DocView
{
    char                Pad0[0x10];
public:
    StyledText*         pDocument;
private:
    char                Pad1[8];
public:
    DocumentListener*   pDocumentListener;
    TextAllocator* GetAllocator() { return pDocument->GetAllocator(); }
};

class LineBuffer
{
public:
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
            Flags_NegAdvance = 0x0040,
            Flags_FractionalFontSize = 0x0010
        };
        UInt16  Flags;

        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }
        void SetIndex(unsigned index)
        {
            Index = (UInt16)index;
        }
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        void SetLength(unsigned len)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_Length << Shift_Length))) |
                 ((len & Mask_Length) << Shift_Length));
        }
        void SetFontSize(unsigned fs)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_FontSize << Shift_FontSize))) |
                 ((fs & Mask_FontSize) << Shift_FontSize));
        }
        void SetFontSize(float fs)
        {
            if (fs < 256.f)
            {
                unsigned fxpSize = (unsigned)(fs * 16.f);
                if (fxpSize & 0xF)
                {
                    Flags |= Flags_FractionalFontSize;
                    SetFontSize((unsigned)fxpSize);
                    return;
                }
            }
            Flags &= ~Flags_FractionalFontSize;
            SetFontSize((unsigned)fs);
        }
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

    class Line
    {
        UInt32 MemSize;
        union
        {
            struct
            {
                UInt32 GlyphsCount;
                UInt32 TextPos;
            } Data32;
            struct
            {
                UInt32 ParagraphId;
                UInt32 TextPosAndLength;
            } Data8;
        };
        enum { Flags_Data8 = 0x80000000u, Mask_TextPos = 0xFFFFFFu };
        bool IsData8() const { return (MemSize & Flags_Data8) != 0; }
    public:
        unsigned GetTextPos() const
        {
            if (IsData8())
            {
                unsigned v = Data8.TextPosAndLength & Mask_TextPos;
                return (v == Mask_TextPos) ? ~0u : v;
            }
            return Data32.TextPos;
        }
    };

    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        void*               pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
        bool IsFinished() const { return !pGlyphs || GlyphIndex >= GlyphsCount; }
        void operator++()
        {
            if (!IsFinished())
            {
                ++GlyphIndex;
            }
        }
        GlyphEntry& GetGlyph()
        {
            GlyphEntry& pg = pGlyphs[GlyphIndex];
            pg.Init();
            return pg;
        }
        void ResetTo(const GlyphInserter& savedPos);
        GlyphEntry* GetReadyGlyphs(unsigned* pnumGlyphs)
        {
            *pnumGlyphs = GlyphIndex;
            return pGlyphs;
        }
    };
};

struct CharacterInfo
{
    Ptr<TextFormat>     pFormat;
    UPInt               Index;
    wchar_t             Character;
};

class CharactersIterator
{
    CharacterInfo   PlaceHolder;
    const void*     pFormatInfo;
    void*           FormatIterator[2];
    const struct TextBuffer { void* pText; UPInt Size; }* pText;
    UPInt           CurTextIndex;
public:
    bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->Size; }
};

class RightToLeftIterator
{
    const Paragraph*    pParagraph;
    const wchar_t*      ParaText;
    const unsigned*     IndexMap;
    const bool*         MirroredBits;
    unsigned            ParaLen;
    int                 Index;
    unsigned            VIndex;
    CharacterInfo       PlaceHolder;
public:
    bool IsFinished() const { return Index < 0; }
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
    CharactersIterator          CharIter;
    CharacterInfo               CharInfoHolder;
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

    ~GFxLineCursor() {}
    GFxLineCursor& operator=(const GFxLineCursor& o);

    bool IsFinished() const
    {
        return (!RightToLeft) ? CharIter.IsFinished() : RLCharIter.IsFinished();
    }
};

GFxLineCursor FUN_142282340();

class ParagraphFormatter
{
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    const ParagraphFormat*      pParaFormat;
    LineBuffer::Line*           pTempLine;
    GFxLineCursor               LineCursor;
    char                        Pad1[0x1b0 - 0x180];
    GFxLineCursor               StartPoint;
    GFxLineCursor               HalfPoint;
    GFxLineCursor               WordWrapPoint;
    float                       TextRectWidth;
    char                        Pad2[0x5dc - 0x5d4];
    unsigned                    DeltaText;
    int                         Pass;
    bool                        HyphenationRequested;
    unsigned                    RequestedWordWrapPos;
    bool                        HasLineFormatHandler;
    char                        Pad3[0x7f0 - 0x5ed];
    wchar_t*                    pTextBufForCustomFormat;
    UPInt                       TextBufLen;
    char                        Pad4[0x820 - 0x800];
    Font*                       pFont;
    char                        Pad5[0x830 - 0x828];
    float                       Scale;
    char                        Pad6[0x848 - 0x834];
    int                         NewLineWidth;
    float                       FontSize;
public:
    bool HandleCustomWordWrap();
};

bool ParagraphFormatter::HandleCustomWordWrap()
{
    if (!LineCursor.pLastFont)
        return false;

    if (Pass == 1 && HasLineFormatHandler)
    {
        float lwBeforeWW;
        Font* pfont;
        UPInt wordWrapPos;
        if (WordWrapPoint.IsFinished())
        {
            lwBeforeWW  = (float)LineCursor.LineWidth;
            pfont       = LineCursor.pLastFont->GetFont();
            wordWrapPos = LineCursor.NumChars;
        }
        else
        {
            lwBeforeWW  = (float)WordWrapPoint.LineWidth;
            pfont       = WordWrapPoint.pLastFont->GetFont();
            wordWrapPos = WordWrapPoint.NumChars;
        }
        LineFormatDesc desc;
        desc.pParaText      = pTextBufForCustomFormat;
        desc.ParaTextLen    = TextBufLen;
        desc.LineStartPos   = pTempLine->GetTextPos() - pParagraph->GetStartIndex();
        desc.NumCharsInLine = LineCursor.NumChars;
        switch(pParaFormat->GetAlignment())
        {
        case ParagraphFormat::Align_Left:
            desc.Alignment = LineFormatDesc::Align_Left;
            break;
        case ParagraphFormat::Align_Right:
            desc.Alignment = LineFormatDesc::Align_Right;
            break;
        case ParagraphFormat::Align_Center:
            desc.Alignment = LineFormatDesc::Align_Center;
            break;
        case ParagraphFormat::Align_Justify:
            desc.Alignment = LineFormatDesc::Align_Justify;
            break;
        default:;
        }

        desc.VisibleRectWidth = (float)TextRectWidth;
        desc.CurrentLineWidth = (float)LineCursor.LineWidth;
        desc.LineWidthBeforeWordWrap = lwBeforeWW;
        int dashGlyphIndex    = pfont->GetGlyphIndex('-');
        if (dashGlyphIndex > 0)
            desc.DashSymbolWidth  = pfont->GetGlyphWidth(dashGlyphIndex);

        desc.ProposedWordWrapPoint  = wordWrapPos;
        float widths[256], *pwidths = widths;
        if (desc.NumCharsInLine + 1 > sizeof(widths)/sizeof(widths[0]))
        {
            pwidths = (float*)pDocView->GetAllocator()->AllocRaw(sizeof(float)*(desc.NumCharsInLine + 1));
        }
        unsigned i = 0;
        unsigned numGlyphs;
        LineBuffer::GlyphEntry* pglyphs = LineCursor.GlyphIns.GetReadyGlyphs(&numGlyphs);
        float deltaW = 0;
        for (; i < numGlyphs; ++i)
        {
            if (pglyphs[i].GetLength() == 0)
                deltaW += pglyphs[i].GetAdvance();
            else
                break;
        }
        desc.pWidths                    = pwidths;
        desc.VisibleRectWidth           -= deltaW;
        desc.CurrentLineWidth           -= deltaW;
        desc.LineWidthBeforeWordWrap    -= deltaW;
        float curW = 0;
        UPInt p;
        for (p = 0; i < numGlyphs; ++i)
        {
            pwidths[p] = curW;
            curW += (float)pglyphs[i].GetAdvance();
            unsigned l = pglyphs[i].GetLength();
            if (l > 1)
            {
                for (unsigned j = 0; j < l; ++j)
                {
                    pTextBufForCustomFormat[p + j] = 160;
                    pwidths[p + j] = 0;
                }
            }
            p += l;
        }
        pwidths[p] = curW;
        desc.UseHyphenation = false;
        bool handlerSucceeded = pDocView->pDocumentListener->View_OnLineFormat(*(DocView*)pDocView, desc);
        if (handlerSucceeded)
        {
            HyphenationRequested = desc.UseHyphenation;

            if (desc.ProposedWordWrapPoint == 0)
                desc.ProposedWordWrapPoint = 1;

            if (desc.ProposedWordWrapPoint != wordWrapPos)
            {
                if (!WordWrapPoint.IsFinished() && desc.ProposedWordWrapPoint > WordWrapPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(WordWrapPoint.GlyphIns);
                    LineCursor = WordWrapPoint;
                }
                else if (!HalfPoint.IsFinished() && desc.ProposedWordWrapPoint > HalfPoint.NumChars)
                {
                    LineCursor.GlyphIns.ResetTo(HalfPoint.GlyphIns);
                    LineCursor = HalfPoint;
                }
                else
                {
                    LineCursor.GlyphIns.ResetTo(StartPoint.GlyphIns);
                    LineCursor = StartPoint;
                }
                Pass = 2;
                RequestedWordWrapPos = (unsigned)desc.ProposedWordWrapPoint;
                DeltaText = 0;
            }
        }
        if (pwidths != widths)
            pDocView->GetAllocator()->FreeRaw(pwidths);
        StartPoint = HalfPoint = FUN_142282340();

        if (handlerSucceeded && Pass == 2)
            return true;
    }
    else if (Pass == 2)
    {
        WordWrapPoint = FUN_142282340();
        Pass = 1;
    }

    if (HyphenationRequested)
    {
        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();
        int lastAdvance = Alg::IRound(LineCursor.LastAdvance);
        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(lastAdvance);
        }
        int dashGlyphIndex = LineCursor.pLastFont->GetFont()->GetGlyphIndex('-');
        grec.SetIndex(dashGlyphIndex);
        grec.SetLength(0);
        grec.SetFontSize(FontSize);
        LineCursor.LineWidth        = NewLineWidth;
        float dashGlyphAdvance = LineCursor.pLastFont->GetFont()->GetAdvance(dashGlyphIndex) * Scale;
        RectF dashGlyphBounds = {0, 0, 0, 0};
        int   dashGlyphWidth   = Alg::IRound(Alg::Max(
                pFont->GetGlyphBounds(dashGlyphIndex, &dashGlyphBounds).x2 * Scale + 20, dashGlyphAdvance));
        LineCursor.LastAdvance      = (float)dashGlyphWidth;
        LineCursor.LastGlyphWidth   = dashGlyphWidth;
        LineCursor.LastGlyphIndex   = dashGlyphIndex;
        LineCursor.NumOfTrailingSpaces = 0;
        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + dashGlyphWidth;
        HyphenationRequested = false;
        LineCursor.pPrevGrec = &grec;
        ++LineCursor.GlyphIns;
    }
    return false;
}

}}}
}   // namespace f4m_14228a8e0
#pragma pop_macro("SF_INLINE")
