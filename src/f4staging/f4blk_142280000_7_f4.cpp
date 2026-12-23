// src/f4staging/f4blk_142280000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422872d0
namespace f4m_1422872d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, ParagraphFormatter::Format
// src: PC_PDB_2019 0x1422872d0

extern "C" float floorf(float);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;
typedef short            SInt16;
typedef unsigned char    UInt8;
typedef unsigned int     UInt32;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(size_t size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
};

}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
extern const unsigned short DAT_142eb5e00[];   // UnicodeSpaceBits
extern const unsigned short DAT_142eb62e0[];   // UnicodeNonSpacingMarksBits

namespace Scaleform {

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0) return 0;
    if (offset == 1) return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}
inline int SFiswspace (wchar_t charCode) { return UnicodeCharIs(DAT_142eb5e00,  charCode); }
inline int SFisNonSpacingMark(wchar_t charCode) { return UnicodeCharIs(DAT_142eb62e0, charCode); }

namespace Alg {
template <typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
template <typename T> inline int IRound(const T a) { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    // union and GetData copied from GFx 4.3.28 Kernel/SF_String.h:120-137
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
    String();
    String(const String& src);
    ~String()
    {
        DataDesc* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            DAT_146577eb0->Free(d);
    }
    operator const char*() const        { return GetData()->Data; }
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt GetLength() const;
};

class StringBuffer
{
public:
    char*       pData;
    UPInt       Size;
    UPInt       BufferSize;
    UPInt       GrowSize;
    bool        LengthIsSize;
    MemoryHeap* pHeap;
    StringBuffer(MemoryHeap* pheap);
    ~StringBuffer();
    const char* ToCStr() const { return (pData == 0) ? "" : pData; }
};

class Log
{
public:
    void LogError(const char* pfmt, ...);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    int RefCount;
    void AddRef();
    void Release();
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl() {}
    mutable int RefCount;
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(C& robj) : pObject(&robj) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

template <class T> class Point
{
public:
    T x;
    T y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

template<typename T> class Matrix2x4Data
{
public:
    __declspec(align(16)) T M[2][4];
};

template<typename T> class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;
    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }
    inline Point<T> Transform(const Point<T>& p) const
    {
        Point<T> pt;
        Transform(&pt, p);
        return pt;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class RectData
{
public:
    T x1, y1, x2, y2;
};
template<> class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
};
typedef Rect<float> RectF;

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
    virtual void   f08() = 0;
    virtual void   f09() = 0;
    virtual void   f10() = 0;
    virtual void   f11() = 0;
    virtual void   f12() = 0;
    virtual void   f13() = 0;
    virtual void   f14() = 0;
    virtual void   f15() = 0;
    virtual void   f16() = 0;
    virtual void   f17() = 0;
    virtual unsigned GetGlyphShapeCount() const = 0;
    virtual void   f19() = 0;
    virtual String GetCharRanges() const = 0;
};

namespace Text {

template <typename T> inline T PixelsToFixp(T x) { return T(x * 20); }
template <typename T> inline T FixpToPixels(T x) { return T(x / 20); }

class FontHandle : public RefCountVImpl
{
    char  Pad[0x18];
    float FontScaleFactor;
    Font* pFont;
public:
    Font* GetFont() const { return pFont; }
    float GetFontScaleFactor() const { return FontScaleFactor; }
};

struct ImageDesc : public RefCountNTSImpl
{
    char      Pad[0x10];
    float     ScreenWidth;
    float     ScreenHeight;
    char      Pad2[0x8];
    Matrix2F  Matrix;
    float GetScreenWidth() const  { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
};

struct HTMLImageTagDesc : public ImageDesc {};

class TextFormat
{
    char                Pad[0x20];
public:
    String              Url;
private:
    char                Pad28[0x18];
    UInt32              ColorV;
    SInt16              LetterSpacing;
    UInt16              FontSizeV;
    UInt8               FormatFlags;
    UInt16              PresentMask;
public:
    enum
    {
        Format_Bold =       0x1,
        Format_Italic =     0x2,
        Format_Underline =  0x4,
        Format_Kerning =    0x8
    };
    enum
    {
        PresentMask_LetterSpacing = 2,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_SingleFontName= 0x1000
    };
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }
    UInt32 GetColor32() const     { return ColorV; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    SInt16 GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
    const String& GetFontList() const;
    bool IsSingleFontNameSet() const { return (PresentMask & PresentMask_SingleFontName) != 0; }
    bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    HTMLImageTagDesc* GetImageDesc() const;
    float GetFontSize() const { return FontSizeV * 0.05f; }
    bool IsUrlSet() const { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() != 0; }
};

class ParagraphFormat
{
    void*     pAllocator;
    unsigned  RefCount;
    unsigned* pTabStops;
    UInt16    BlockIndent;
    SInt16    Indent;
    SInt16    Leading;
    UInt16    LeftMargin;
    UInt16    RightMargin;
    UInt16    PresentMask;
    enum
    {
        PresentMask_Bullet = 0x80,
        Mask_Bullet        = 0x8000
    };
public:
    bool IsBulletSet() const { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const    { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    unsigned GetBlockIndent() const { return BlockIndent; }
    int      GetIndent() const { return Indent; }
    unsigned GetLeftMargin() const { return LeftMargin; }
    unsigned GetRightMargin() const { return RightMargin; }
    const unsigned* GetTabStops(unsigned* pnum) const;
};

class Paragraph
{
public:
    struct CharacterInfo
    {
        TextFormat*  pFormat;
        UPInt        Index;
        wchar_t      Character;
    };
    class CharactersIterator
    {
    public:
        CharacterInfo   PlaceHolder;
        const void*     pFormatInfo;
        void*           FormatIterator[2];
        const struct TextBuffer { void* pText; UPInt Size; }* pText;
        UPInt           CurTextIndex;
        bool IsFinished() const { return pText == 0 || CurTextIndex >= pText->Size; }
        CharacterInfo& operator*();
        CharacterInfo* operator->() { return &operator*(); }
        const wchar_t* GetRemainingTextPtr(UPInt* plen) const;
    };
    char     Pad[0x38];
    UPInt    StartIndex;
    UPInt GetStartIndex() const { return StartIndex; }
};

class TextAllocator
{
public:
    void FreeText(wchar_t* pstr) { DAT_146577eb0->Free(pstr); }
};

class StyledText
{
public:
    char  Pad[0x40];
    UInt8 RTFlags;
    enum { RTFlags_NewLine0D = 2 };
    TextAllocator* FUN_14227a8c0() const;
    TextAllocator* GetAllocator() const { return FUN_14227a8c0(); }
    unsigned char NewLineChar() const { return (RTFlags & RTFlags_NewLine0D) ? '\r' : '\n'; }
};

class FontManagerBase
{
public:
    struct FontSearchPathInfo
    {
        FontSearchPathInfo(int indent = 0) : Indent(indent), Info(DAT_146577eb0) {}
        int             Indent;
        StringBuffer    Info;
    };
    virtual ~FontManagerBase() {}
    virtual FontHandle* CreateFontHandle(const char* pfontName, unsigned matchFontFlags,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0) = 0;
    FontHandle* CreateFontHandle(const char* pfontName, bool bold, bool italic, bool device,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = 0)
    {
        unsigned matchFontFlags = ((bold) ? 2 : 0) |
            ((italic) ? 1 : 0) |
            ((device) ? 0x10 : 0);
        return CreateFontHandle(pfontName, matchFontFlags, allowListOfFonts, searchInfo);
    }
};

class DocView;

class DocumentListener
{
public:
    virtual ~DocumentListener() {}
    virtual void l01(); virtual void l02(); virtual void l03(); virtual void l04();
    virtual void l05(); virtual void l06(); virtual void l07(); virtual void l08();
    virtual void l09(); virtual void l10(); virtual void l11(); virtual void l12();
    virtual void l13();
    virtual String GetCharacterPath();
};

class DocView
{
public:
    struct FindFontInfo
    {
        void*               pFontCache;
        const TextFormat*   pCurrentFormat;
        const TextFormat*   pPrevFormat;
        Ptr<FontHandle>     pCurrentFont;
    };
    class ImageSubstitutor
    {
    public:
        ImageDesc* FindImageDesc(const wchar_t* pstr, UPInt maxlen, UPInt* ptextLen);
    };
    enum
    {
        Flags_WordWrap      = 0x8,
        Flags_UseDeviceFont = 0x20
    };
    enum
    {
        RTFlags_HasFontScaleFactor  = 0x4,
        RTFlags_FontErrorDetected   = 0x10,
        RTFlags_HasBidirectionalText= 0x40
    };

    char                Pad0[0x10];
    StyledText*         pDocument;
    FontManagerBase*    pFontManager;
    DocumentListener*   pDocumentListener;
    char                Pad28[8];
    ImageSubstitutor*   pImageSubstitutor;
    char                Pad38[0x142 - 0x38];
    UInt16              FontScaleFactor;
    char                Pad144[4];
    UInt8               Flags;
    char                Pad149[2];
    UInt8               RTFlags;

    void ClearBidirectionalTextRTFlag()   { RTFlags &= (~RTFlags_HasBidirectionalText); }
    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    bool HasFontScaleFactor() const { return (RTFlags & RTFlags_HasFontScaleFactor) != 0; }
    float GetFontScaleFactor() const { return FontScaleFactor * 0.05f; }
    bool DoesUseDeviceFont() const{ return (Flags & Flags_UseDeviceFont) != 0; }
    unsigned char NewLineChar() const { return pDocument->NewLineChar(); }
    FontManagerBase* GetFontManager() const { return pFontManager; }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    TextAllocator* GetAllocator() { return pDocument->GetAllocator(); }
protected:
    FontHandle* FindFont(FindFontInfo* pfontInfo, bool quietMode);
    friend class ParagraphFormatter;
};

class CompositionStringBase : public RefCountVImpl
{
public:
    virtual UPInt GetPosition() const =0;
    virtual UPInt GetLength() const   =0;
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
            Shift_FontSize  = 0
        };
        enum
        {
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
    public:
        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }
        void SetIndex(unsigned index)
        {
            Index = (UInt16)index;
        }
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        // The game departs from 4.3.28 here (Text_LineBuffer.h:152 has one statement and an unsigned len):
        // the listing loads the length as a 16-bit value and clears then sets the field in two steps.
        void SetLength(UInt16 len)
        {
            LenAndFontSize &= ~(Mask_Length << Shift_Length);
            LenAndFontSize |= (len & Mask_Length) << Shift_Length;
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
                Advance = (UInt16)(v < 0 ? -v : v);
                SetNegAdvance();
            }
        }
        void SetNextFormat()    { Flags |= Flags_NextFormat; }
        void SetFmtHasFont()    { Flags |= Flags_FmtHasFont; }
        void SetFmtHasColor()   { Flags |= Flags_FmtHasColor; }
        void SetFmtHasImage()   { Flags |= Flags_FmtHasImage; }
        void SetComposStrGlyph()       { Flags |= Flags_ComposStrGlyph; }
        void SetUnderline()      { Flags |= Flags_Underline; }
        void ClearUnderline()    { Flags &= ~Flags_Underline; }
        void SetInvisibleChar()       { Flags |= Flags_InvisibleChar; }
        void SetNewLineChar()       { Flags |= Flags_NewLineChar; }
        void SetUrl()      { Flags |= Flags_Url; }
        void ClearUrl()    { Flags &= ~Flags_Url; }
        void SetSpaceChar()       { Flags |= Flags_SpaceChar; }
    };

    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };

    class Line;

    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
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
        void AddFont(FontHandle* pfont)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasFont();
            pNextFormatData[FormatDataIndex++].pFont = pfont;
            pfont->AddRef();
        }
        void AddColor(UInt32 color)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex++].ColorV = color;
        }
        void AddImage(ImageDesc* pimage)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasImage();
            pNextFormatData[FormatDataIndex++].pImage = pimage;
            pimage->AddRef();
        }
        unsigned GetGlyphIndex() const { return GlyphIndex; }
    };
};

class RightToLeftIterator
{
public:
    const Paragraph*    pParagraph;
    const wchar_t*      ParaText;
    const unsigned*     IndexMap;
    const bool*         MirroredBits;
    unsigned            ParaLen;
    int                 Index;
    unsigned            VIndex;
    Paragraph::CharacterInfo PlaceHolder;
    bool IsFinished() const { return Index < 0; }
    const wchar_t* GetRemainingTextPtr(UPInt * plen) const
    {
        *plen = 0;
        return 0;
    }
};

class WordWrapHelper
{
public:
    enum { WWT_All = 7 };
    static bool IsLineBreakOpportunityAt(unsigned wwMode, wchar_t prevChar, wchar_t curChar);
    static bool IsWhiteSpaceChar(wchar_t c)
    {
        return SFiswspace(c) != 0;
    }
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

    GFxLineCursor& operator=(const GFxLineCursor& o);
    const Paragraph::CharacterInfo& operator*();
    void operator+=(unsigned n);
    void TrackFontParams(Font* pfont, float scale);

    bool IsRightToLeft() const { return RightToLeft; }
    bool IsFinished() const
    {
        return (!RightToLeft) ? CharIter.IsFinished() : RLCharIter.IsFinished();
    }
    bool IsInsideComposStr() const
    {
        if (pComposStr && pComposStr->GetLength() > 0)
        {
            UPInt curTextPos = const_cast<Paragraph::CharactersIterator&>(CharIter)->Index + pParagraph->GetStartIndex();
            if (curTextPos >= pComposStr->GetPosition())
            {
                if (ComposStrCurPos < pComposStr->GetLength())
                {
                    return true;
                }
            }
        }
        return false;
    }
    float GetPrevGlyphAdvanceAdj(wchar_t c) const
    {
        if (pPrevGrec)
        {
            return pLastFont->GetFont()->GetKerningAdjustment(LastCharCode, c);
        }
        return 0;
    }
    const wchar_t* GetRemainingTextPtr(UPInt* remlen) const
    {
        if (IsRightToLeft())
            return RLCharIter.GetRemainingTextPtr(remlen);
        return CharIter.GetRemainingTextPtr(remlen);
    }
};

class ParagraphFormatter
{
public:
    DocView*                    pDocView;
    const Paragraph*            pParagraph;
    const ParagraphFormat*      pParaFormat;
    LineBuffer::Line*           pTempLine;
    GFxLineCursor               LineCursor;
    char                        FontCache[0x10];
    DocView::FindFontInfo       FindFontInfo;
    GFxLineCursor               StartPoint;
    GFxLineCursor               HalfPoint;
    GFxLineCursor               WordWrapPoint;
    float                       TextRectWidth;
    unsigned                    TabStopsNum;
    unsigned                    TabStopsIndex;
    unsigned                    DeltaText;
    int                         Pass;
    bool                        HyphenationRequested;
    unsigned                    RequestedWordWrapPos;
    bool                        HasLineFormatHandler;
    wchar_t                     TextBufForCustomFormat[256];
    wchar_t*                    pTextBufForCustomFormat;
    UPInt                       TextBufLen;
    unsigned                    NewLen;
    unsigned                    NewSize;
    wchar_t*                    NewParaText;
    unsigned*                   IndexMap;
    bool*                       MirroredBits;
    Font*                       pFont;
    Ptr<FontHandle>             pFontHandle;
    float                       Scale;
    int                         GlyphIndex;
    float                       GlyphAdvance;
    int                         LastAdvance;
    int                         GlyphWidth;
    int                         AdjLineWidth;
    int                         NewLineWidth;
    float                       FontSize;
    bool                        isSpace;
    bool                        isNbsp;
    void*                       pLinesIter;
    UInt8                       TempLineBuff[1024];
    LineBuffer::Line*           pDynLine;
    int                         NextOffsetY;
    int                         ParaYOffset;
    Log*                        pLog;

    void  InitParagraph(const Paragraph& paragraph);
    float GetActualFontSize()
    {
        float fontSize = FindFontInfo.pCurrentFormat->GetFontSize();
        if (FindFontInfo.pCurrentFont->GetFontScaleFactor() != 1.0f)
        {
            fontSize *= FindFontInfo.pCurrentFont->GetFontScaleFactor();
        }
        if (pDocView->HasFontScaleFactor())
            fontSize *= pDocView->GetFontScaleFactor();
        return fontSize;
    }
    bool  CheckWordWrap();
    void  FinalizeLine();
    void  Format(const Paragraph& paragraph);
};

void ParagraphFormatter::Format(const Paragraph& paragraph)
{
    pDocView->ClearBidirectionalTextRTFlag();
    InitParagraph(paragraph);

    LineCursor.LeftMargin = 0;
    if (pParaFormat->IsBullet())
    {
        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();

        const Paragraph::CharacterInfo& chInfo = *LineCursor;
        FindFontInfo.pCurrentFormat = chInfo.pFormat;
        if (FindFontInfo.pCurrentFormat)
        {
            Ptr<FontHandle> pfontHandle = pDocView->FindFont(&FindFontInfo, false);

            int glyphIndex = pfontHandle->GetFont()->GetGlyphIndex(0x2022);
            grec.SetIndex(glyphIndex);
            grec.SetAdvance(PixelsToFixp<int>(15));
            float fontSize = GetActualFontSize()*2/3;
            grec.SetFontSize(fontSize);
            grec.SetLength(0);

            UInt32 color = FindFontInfo.pCurrentFormat->GetColor32();
            LineCursor.GlyphIns.AddFont(pfontHandle);
            LineCursor.GlyphIns.AddColor(color);
            ++LineCursor.GlyphIns;

            LineCursor.pLastFont    = pfontHandle;
            LineCursor.LastColor    = color;
        }
        LineCursor.LeftMargin   = PixelsToFixp<int>(20) + PixelsToFixp<int>(15);
        LineCursor.LineWidth    = LineCursor.LeftMargin;
        LineCursor.Indent       = -PixelsToFixp<int>(15);
    }
    else
        LineCursor.Indent  = PixelsToFixp<int>(pParaFormat->GetIndent());
    LineCursor.LeftMargin  += PixelsToFixp<int>(pParaFormat->GetLeftMargin() + pParaFormat->GetBlockIndent());
    LineCursor.RightMargin = PixelsToFixp<int>(pParaFormat->GetRightMargin());
    const unsigned* const ptabStops = pParaFormat->GetTabStops(&TabStopsNum);

    Ptr<ImageDesc> pimgDesc;
    for(;!LineCursor.IsFinished(); LineCursor += DeltaText)
    {
        const Paragraph::CharacterInfo& chInfo = *LineCursor;

        if (Pass == 1 && pDocView->IsWordWrap() && !pimgDesc)
        {
            wchar_t lastChar = (wchar_t)LineCursor.LastCharCode;
            if (WordWrapHelper::IsLineBreakOpportunityAt(WordWrapHelper::WWT_All, lastChar, chInfo.Character))
            {
                WordWrapPoint = LineCursor;
            }
        }

        if (Pass == 1 && HasLineFormatHandler)
        {
            float w = TextRectWidth;
            if (LineCursor.LineWidth == 0 && !StartPoint.pDocView)
                StartPoint = LineCursor;
            if (LineCursor.LineWidth > w/2)
            {
                if (!HalfPoint.pDocView)
                    HalfPoint = LineCursor;
            }
        }

        DeltaText = 1;

        pimgDesc = 0;
        if (pDocView->pImageSubstitutor)
        {
            UPInt  remlen;
            const wchar_t* premainingStr = LineCursor.GetRemainingTextPtr(&remlen);
            UPInt  textLen;
            pimgDesc = pDocView->pImageSubstitutor->FindImageDesc(premainingStr, remlen, &textLen);
            if (pimgDesc)
            {
                DeltaText = (unsigned)textLen;
            }
        }

        if (!pimgDesc)
        {
            if (chInfo.pFormat && chInfo.pFormat->IsImageDescSet() && chInfo.Character != 0)
            {
                pimgDesc = chInfo.pFormat->GetImageDesc();
            }
        }

        pFont = 0;
        Scale = 1.f;
        FontSize = -1;
        if (!pimgDesc)
        {
            isNbsp  = (chInfo.Character == 0xA0);
            isSpace = (chInfo.Character == 0 || (!isNbsp && WordWrapHelper::IsWhiteSpaceChar(chInfo.Character)));

            if (FindFontInfo.pCurrentFont && FindFontInfo.pCurrentFormat == chInfo.pFormat)
            {
                pFontHandle = FindFontInfo.pCurrentFont;
            }
            else
            {
                FindFontInfo.pCurrentFormat = chInfo.pFormat;
                bool quietMode = (chInfo.Character == 0);

                pFontHandle = pDocView->FindFont(&FindFontInfo, quietMode);
                if (!pFontHandle)
                    continue;
            }
            pFont = pFontHandle->GetFont();
            FontSize = GetActualFontSize();
            Scale = PixelsToFixp(FontSize) / 1024.0f;
            if (chInfo.Character == pDocView->NewLineChar() || chInfo.Character == '\0')
            {
                GlyphIndex = pFont->GetGlyphIndex(' ');
                GlyphAdvance = pFont->GetAdvance(GlyphIndex) / 2 * Scale;
            }
            else if (chInfo.Character != '\t')
            {
                GlyphIndex = pFont->GetGlyphIndex((UInt16)chInfo.Character);
                if (GlyphIndex == -1)
                {
                    if (isNbsp)
                    {
                        GlyphIndex = pFont->GetGlyphIndex(' ');
                    }
                    if (GlyphIndex == -1)
                    {
                        if (pLog && !(pDocView->RTFlags & DocView::RTFlags_FontErrorDetected))
                        {
                            FontManagerBase::FontSearchPathInfo searchInfo(1);
                            Ptr<FontHandle> h = *pDocView->GetFontManager()->
                                CreateFontHandle(FindFontInfo.pCurrentFormat->GetFontList(),
                                FindFontInfo.pCurrentFormat->IsBold(),
                                FindFontInfo.pCurrentFormat->IsItalic(),
                                pDocView->DoesUseDeviceFont(), !FindFontInfo.pCurrentFormat->IsSingleFontNameSet(), &searchInfo);

                            String charPath   = pDocView->GetDocumentListener()? pDocView->GetDocumentListener()->GetCharacterPath(): String();
                            String charRanges = pFont->GetCharRanges();
                            unsigned glyphsCount   = pFont->GetGlyphShapeCount();
                            pLog->LogError("Missing \"%s\" glyph \'%c\' (0x%x) in \"%s\".\n"
                                "Font has %u glyphs, ranges %s.\nSearch log: \n%s",
                                FindFontInfo.pCurrentFormat->GetFontList().ToCStr(), (char)chInfo.Character, chInfo.Character,
                                charPath.ToCStr(), glyphsCount,
                                charRanges.ToCStr(), searchInfo.Info.ToCStr());
                            pDocView->RTFlags |= DocView::RTFlags_FontErrorDetected;
                        }
                    }
                }

                GlyphAdvance = pFont->GetAdvance(GlyphIndex) * Scale;

                if (SFisNonSpacingMark(chInfo.Character))
                {
                    GlyphAdvance = 0;
                }
            }
            else
            {
                GlyphIndex   = -1;
                GlyphAdvance = 0;
            }

            if (LineCursor.pPrevGrec && !LineCursor.IsRightToLeft())
            {
                float prevGlyphAdvanceAdj = 0;
                if (LineCursor.LastKerning)
                    prevGlyphAdvanceAdj = LineCursor.GetPrevGlyphAdvanceAdj(chInfo.Character) * Scale;

                LastAdvance = Alg::IRound(LineCursor.LastAdvance + prevGlyphAdvanceAdj);
            }
            else
            {
                LastAdvance = Alg::IRound(LineCursor.LastAdvance);
            }
            GlyphWidth   = Alg::IRound(GlyphAdvance);
            AdjLineWidth = (isSpace) ? 0 : GlyphWidth;
        }
        else
        {
            FindFontInfo.pCurrentFormat = chInfo.pFormat;
            GlyphWidth      = Alg::IRound(pimgDesc->GetScreenWidth());
            GlyphAdvance    = GlyphWidth + 40.f;
            LastAdvance     = Alg::IRound(LineCursor.LastAdvance);
            AdjLineWidth    = GlyphWidth;
            GlyphIndex      = ~0u;
            isSpace         = false;
            isNbsp          = false;
        }

        NewLineWidth = LineCursor.LineWidth + LastAdvance;

        if (LineCursor.pPrevGrec)
        {
            LineCursor.pPrevGrec->SetAdvance(LastAdvance);
        }

        if (CheckWordWrap())
            continue;

        LineBuffer::GlyphEntry& grec = LineCursor.GlyphIns.GetGlyph();
        grec.SetIndex(GlyphIndex);
        if (LineCursor.IsInsideComposStr())
            grec.SetComposStrGlyph();

        if (pimgDesc)
        {
            LineCursor.GlyphIns.AddImage(pimgDesc);
            grec.SetLength(DeltaText);
            LineCursor.LastKerning = false;

            Render::PointF p(0,0);
            p = pimgDesc->Matrix.Transform(p);
            LineCursor.MaxFontAscent  = Alg::Max(LineCursor.MaxFontAscent,  -p.y);
            LineCursor.MaxFontDescent = Alg::Max(LineCursor.MaxFontDescent, pimgDesc->GetScreenHeight() - -p.y);

            LineCursor.NumOfTrailingSpaces = 0;
            LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;

            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grec.SetUrl();
            else
                grec.ClearUrl();
        }
        else
        {
            UInt32 color  = FindFontInfo.pCurrentFormat->GetColor32();
            grec.SetFontSize(FontSize);

            if (pFontHandle != LineCursor.pLastFont)
                LineCursor.GlyphIns.AddFont(pFontHandle);
            if (color != LineCursor.LastColor)
                LineCursor.GlyphIns.AddColor(color);

            if (chInfo.Character == pDocView->NewLineChar() || chInfo.Character == '\0')
            {
                if (chInfo.Character == '\0')
                    grec.SetLength(0);
                else
                    grec.SetLength(1);
                grec.SetInvisibleChar();
                grec.SetNewLineChar();
                GlyphWidth = 0;
                LineCursor.LineHasNewLine = true;

                if (chInfo.Index == 0)
                    LineCursor.TrackFontParams(pFont, Scale);
            }
            else
            {
                if (isSpace || isNbsp)
                {
                    grec.SetSpaceChar();
                    if (GlyphIndex < 0)
                        grec.SetInvisibleChar();
                    else
                    {
                        RectF bnd;
                        pFont->GetGlyphBounds(GlyphIndex, &bnd);
                        if (bnd.IsEmpty())
                            grec.SetInvisibleChar();
                    }
                    ++LineCursor.NumOfSpaces;
                    if (isSpace)
                        ++LineCursor.NumOfTrailingSpaces;
                    else
                    {
                        LineCursor.NumOfTrailingSpaces = 0;
                        LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                    }
                }
                else
                {
                    LineCursor.NumOfTrailingSpaces = 0;
                    LineCursor.LineWidthWithoutTrailingSpaces = NewLineWidth + AdjLineWidth;
                }
                grec.SetLength(1);

                LineCursor.TrackFontParams(pFont, Scale);
            }
            if (FindFontInfo.pCurrentFormat->IsUnderline())
                grec.SetUnderline();
            else
                grec.ClearUnderline();
            if (FindFontInfo.pCurrentFormat->IsUrlSet())
                grec.SetUrl();
            else
                grec.ClearUrl();

            LineCursor.pLastFont        = pFontHandle;
            LineCursor.LastColor        = color;
            LineCursor.LastKerning      = FindFontInfo.pCurrentFormat->IsKerning();
        }

        if (chInfo.Character == '\t')
        {
            if (TabStopsIndex < TabStopsNum)
            {
                int nextTabStopPos = PixelsToFixp<int>(ptabStops[TabStopsIndex]);
                ++TabStopsIndex;
                if (nextTabStopPos > NewLineWidth)
                {
                    GlyphAdvance = float(nextTabStopPos - NewLineWidth);
                }
            }
            else
            {
                float tabStopSize = PixelsToFixp(floorf((FontSize*2 + 8)/8)*8);
                float nextTabStopPos = floorf((NewLineWidth + tabStopSize)/tabStopSize)*tabStopSize;
                GlyphAdvance = nextTabStopPos - NewLineWidth;
            }
        }

        LineCursor.LineLength += grec.GetLength();

        LineCursor.pPrevGrec        = &grec;
        LineCursor.LastCharCode     = chInfo.Character;
        LineCursor.LineWidth        = NewLineWidth;

        LineCursor.LastGlyphIndex   = GlyphIndex;
        LineCursor.LastAdvance      = GlyphAdvance;
        if (FindFontInfo.pCurrentFormat->IsLetterSpacingSet())
            LineCursor.LastAdvance  += PixelsToFixp((float)FindFontInfo.pCurrentFormat->GetLetterSpacing());
        LineCursor.LastGlyphWidth   = GlyphWidth;

        if (LineCursor.GlyphIns.GetGlyphIndex() == 0)
            LineCursor.FirstGlyphWidth   = GlyphWidth;

        ++LineCursor.GlyphIns;
    }

    if (pTempLine)
    {
        FinalizeLine();
    }
    if (pTextBufForCustomFormat && pTextBufForCustomFormat != TextBufForCustomFormat)
        pDocView->GetAllocator()->FreeText(pTextBufForCustomFormat);
}

}}}
}   // namespace f4m_1422872d0
