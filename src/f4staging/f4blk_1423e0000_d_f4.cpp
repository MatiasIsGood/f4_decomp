// src/f4staging/f4blk_1423e0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ed5a0
#pragma push_macro("GFX_TEXT_GUTTER")
namespace f4m_1423ed5a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::CalcCursorRectInLineBuffer
// src: PC_PDB_2019 0x1423ed5a0

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;
#define GFX_TEXT_GUTTER 40.0f

template <typename T> T PixelsToFixp(T x) { return T((x) * T(20.)); }

struct RectF
{
    float x1, y1, x2, y2;
    float Width() const { return x2 - x1; }
    void  SetWidth(float w) { x2 = x1 + w; }
    RectF& Offset(float x, float y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
};

class Font
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const;
    static bool IsMissingGlyph(unsigned glyphIndex) { return (glyphIndex & 0xFFFF) == 0xFFFF; }
    float GetDescent() const { return Descent; }
    float GetAscent()  const { return Ascent;  }
private:
    char  pad[8];
    float Ascent;
    float Descent;
};

class FontHandle
{
public:
    Font* GetFont() const { return pFont; }
    void  FUN_14210ec90() const;
private:
    char  pad[48];
    Font* pFont;
};

struct ImageDesc
{
    char  pad[24];
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    void  FUN_14210ecb0() const;
    float GetScreenWidth()  const { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
    float GetBaseLineX() const { return BaseLineX; }
    float GetBaseLineY() const { return BaseLineY; }
};

class Highlighter;

struct HighlightInfo
{
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    unsigned char Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc
{
    UPInt         StartPos;
    UPInt         Length;
    __int64       Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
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

class GlyphEntry
{
    unsigned short Index;
    unsigned short Advance;
    unsigned short LenAndFontSize;
    unsigned short Flags;
public:
    unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
    float GetFontSize() const
    {
        unsigned fsz = LenAndFontSize & 0xFFF;
        if (!(Flags & 0x0010))
            return float(fsz);
        return float(fsz)/16.f;
    }
    unsigned GetLength() const   { return (LenAndFontSize >> 12) & 0xF; }
    bool IsComposStrGlyph() const  { return (Flags & 0x0004) != 0; }
    bool HasFmtImage() const    { return (Flags & 0x0800) != 0; }
    bool IsNewLineChar() const  { return (Flags & 0x0100) != 0; }
    bool IsNegAdvance() const { return (Flags & 0x0040) != 0; }
    int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
};

union FormatDataEntry
{
    FontHandle* pFont;
    ImageDesc*  pImage;
    unsigned    ColorV;
};

class GlyphIterator
{
    GlyphEntry*             pGlyphs;
    GlyphEntry*             pEndGlyphs;
    FormatDataEntry*        pNextFormatData;
    HighlighterPosIterator  HighlighterIter;
    unsigned                ColorV, OrigColor, UnderlineColor, SelectionColor;
    FontHandle*             pFontHandle;
    ImageDesc*              pImage;
    unsigned                UnderlineStyle;
    unsigned                Delta;
public:
    void FUN_1423ebe20();
    void FUN_1423e94d0();
    GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
        ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), pFontHandle(0), pImage(0), UnderlineStyle(0),
        Delta(0)
    {
        pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
        pEndGlyphs      = pGlyphs + glyphsCount;
        pNextFormatData = pfmtData;
        FUN_1423ebe20();
    }
    ~GlyphIterator()
    {
        if (pImage) pImage->FUN_14210ecb0();
        if (pFontHandle) pFontHandle->FUN_14210ec90();
    }
    bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
    Font*        GetFont()  const { return (pFontHandle) ? pFontHandle->GetFont() : 0; }
    GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    ImageDesc*   GetImage() const { return pImage; }
    void         operator++() { FUN_1423e94d0(); }
};

struct LineData32
{
    unsigned          GlyphsCount;
    unsigned          TextPos;
    int               OffsetX, OffsetY;
    unsigned          Width, Height;
    unsigned          ParagraphId;
    unsigned          TextLength;
    unsigned short    ParagraphModId;
    unsigned short    BaseLineOffset;
    short             Leading;
    unsigned GetTextPos() const { return TextPos; }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 38); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetY() const { return OffsetY; }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

struct LineData8
{
    unsigned        ParagraphId;
    unsigned        TextPosAndLength;
    int             OffsetX, OffsetY;
    unsigned short  Width, Height;
    unsigned short  ParagraphModId;
    unsigned short  BaseLineOffset;
    unsigned char   GlyphsCount;
    signed char     Leading;
    unsigned GetTextPos() const
    {
        unsigned v = TextPosAndLength & 0xFFFFFFu;
        return (v == 0xFFFFFFu) ? ~0u : v;
    }
    unsigned GetNumGlyphs() const { return GlyphsCount; }
    GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((unsigned char*)this) + 26); }
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int  GetOffsetY() const { return OffsetY; }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

class Line
{
public:
    enum Alignment { Align_Left, Align_Right, Align_Center, Align_Justify };
private:
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
    unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
    GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
    FormatDataEntry* FUN_1423eacb0() const;
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    Alignment GetAlignment() const { return (Alignment)((MemSize >> 27) & 3); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
    GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), FUN_1423eacb0()); }
};

class LineBuffer
{
public:
    Line& operator [] (UPInt index) const { return *Lines[index]; }
    Line** Lines;
    UPInt  LinesSize;
};

class DocView
{
public:
    bool ForceReformat();
    unsigned GetLineIndexOfChar(UPInt charIndex);
    const LineBuffer& GetLineBuffer() const { return mLineBuffer; }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
};

} } }

namespace Scaleform { namespace GFx { namespace Text {

using namespace Scaleform::Render::Text;

template<class T> class Ptr
{
public:
    T* operator -> () const { return pObject; }
    T* pObject;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    char pad[8];
};

class EditorKit : public EditorKitBase
{
public:
    bool CalcCursorRectInLineBuffer(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex,
                                    bool avoidComposStr, Line::Alignment* plineAlignment);
private:
    Ptr<DocView> pDocView;
};

bool EditorKit::CalcCursorRectInLineBuffer
(UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 Line::Alignment* plineAlignment)
{
    pDocView->ForceReformat();
    unsigned lineIndex = pDocView->GetLineIndexOfChar(charIndex);

    if (lineIndex != ~0u)
    {
        const Line& line = pDocView->GetLineBuffer()[lineIndex];
        if (plineAlignment)
            *plineAlignment = line.GetAlignment();

        UPInt posInLine = charIndex - line.GetTextPos();
        int   xoffset = 0;

        GlyphIterator git = line.Begin();
        unsigned nGlyph = 0;

        for(;!git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            if (ge.GetLength() != 0 || ge.IsNewLineChar())
                break;
            xoffset += ge.GetAdvance();
            ++nGlyph;
        }
        for(unsigned i = 0;i < posInLine && !git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            xoffset += ge.GetAdvance();

            if (!avoidComposStr || !ge.IsComposStrGlyph())
                i += ge.GetLength();
            ++nGlyph;
        }
        float w = 0;
        if (!git.IsFinished())
        {
            w = float(git.GetGlyph().GetAdvance());
        }
        pcursorRect->x1 = line.GetOffsetX() + float(xoffset);
        pcursorRect->y1  = float(line.GetOffsetY());
        pcursorRect->x2  = pcursorRect->x1 + w;
        pcursorRect->y2 = pcursorRect->y1  + line.GetHeight();
        if (plineIndex)
            *plineIndex = lineIndex;
        if (pglyphIndex)
            *pglyphIndex = nGlyph;
        return true;
    }
    return false;
}

} } }
}   // namespace f4m_1423ed5a0
#pragma pop_macro("GFX_TEXT_GUTTER")
