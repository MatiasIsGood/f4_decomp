// src/f4staging/f4blk_142300000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423016b0
namespace f4m_1423016b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::Visit
// src: PC_PDB_2019 0x1423016b0

extern "C" float atan2f(float, float);
extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform {

typedef size_t       UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

class RefCountNTSImpl {
public:
    void Release() const;
};
class RefCountVImpl {
public:
    void Release();
};

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T c[4];
    enum NoInitType { NoInit };
    Rect() { c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0; }
    Rect(NoInitType) {}
    Rect(const Rect<T>& r) { c[0] = r.c[0]; c[1] = r.c[1]; c[2] = r.c[2]; c[3] = r.c[3]; }
    Rect<T>& operator=(const Rect<T>& r) { c[0] = r.c[0]; c[1] = r.c[1]; c[2] = r.c[2]; c[3] = r.c[3]; return *this; }
};
typedef Rect<float> RectF;

template<class T> class Matrix2x4;
template<class T> class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    Matrix2x4& operator=(const Matrix2x4& m) { SetMatrix(m); return *this; }
    Matrix2x4& Append(const Matrix2x4& m);
    T GetRotation() const { return (T)atan2f(M[1][0], M[0][0]); }
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Matrix2x4& AppendRotation(T radians) { return Append(Rotation(radians)); }
    Matrix2x4& AppendTranslation(T dx, T dy) { M[0][3] += dx; M[1][3] += dy; return *this; }
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> d(Rect<T>::NoInit);
        EncloseTransform(&d, r);
        return d;
    }
    static Matrix2x4 Rotation(T radians)
    {
        Matrix2x4 m;
        T c = cosf(radians);
        T s = sinf(radians);
        m.M[0][0] = c;  m.M[0][1] = -s; m.M[0][2] = 0; m.M[0][3] = 0;
        m.M[1][0] = s;  m.M[1][1] = c;  m.M[1][2] = 0; m.M[1][3] = 0;
        return m;
    }
};
typedef Matrix2x4<float> Matrix2F;

class Font {
public:
    virtual ~Font();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool GetGlyphBounds(unsigned glyphIndex, RectF* prect) const;   // +0x38
};

namespace Text {

class Highlighter;

struct HighlightInfo {
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    UByte    Flags;
    HighlightInfo() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pManager;
    UPInt              CurAdjStartPos;
    UPInt              NumGlyphs;
    HighlightDesc      CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};

class FontHandle : public RefCountVImpl {
public:
    char    pad[0x30];
    Font*   pFont;
    Font* GetFont() const { return pFont; }
};
class ImageDesc : public RefCountNTSImpl {
};

class LineBuffer
{
public:
    class GlyphEntry
    {
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;
        UInt16 Flags;
    public:
        unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
        float GetFontSize() const
        {
            unsigned fsz = LenAndFontSize & 0xFFF;
            if (!(Flags & 0x10))
                return float(fsz);
            return float(fsz) / 16.f;
        }
        bool IsNegAdvance() const { return (Flags & 0x40) != 0; }
        int GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    union FormatDataEntry
    {
        void*    pFont;
        unsigned ColorV;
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
        unsigned                UnderlineStyle;
        unsigned                Delta;

        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(0),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }

        bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void         operator++();
        Font*        GetFont() const { return (pFontHandle) ? pFontHandle->GetFont() : 0; }
        Color        GetColor() const { return Color(ColorV); }
        GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    };

    struct LineData32
    {
        UInt32 GlyphsCount;
        UInt32 TextPos;
        int    OffsetX, OffsetY;
        UInt32 Width, Height;
        UInt32 ParagraphId;
        UInt32 TextLength;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        short  Leading;
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        int GetLeading() const { return int(Leading); }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize() { return 38; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
    };
    struct LineData8
    {
        UInt32 ParagraphId;
        UInt32 TextPosAndLength;
        int    OffsetX, OffsetY;
        UInt16 Width, Height;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        UByte  GlyphsCount;
        signed char Leading;
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        int GetLeading() const { return int(Leading); }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize() { return 26; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
    };

    class Line
    {
        UInt32 MemSize;
        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };
    public:
        bool IsData8() const { return (MemSize & 0x80000000u) != 0; }
        int GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        int GetLeading() const { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        unsigned GetNumGlyphs() const { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };

    class Iterator
    {
        friend class LineBuffer;
        LineBuffer* pLineBuffer;
        const Highlighter* pHighlight;
        unsigned    CurrentPos;
        float       YOffset;
        bool        StaticText;
        Iterator(LineBuffer& lb) :
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->LinesSize)
                ++CurrentPos;
            return *this;
        }
        Line& operator*() const { return *pLineBuffer->pLines[CurrentPos]; }
    };

    Line**  pLines;
    UPInt   LinesSize;

    Iterator Begin() { return Iterator(*this); }
};

} // Text
} // Render

namespace GFx {

class StaticTextCharacter
{
public:
    virtual ~StaticTextCharacter();
    virtual void v1();
    virtual const Render::Matrix2F& GetMatrix() const;   // +0x10
    char pad[0xb8];
    Render::Text::LineBuffer TextGlyphRecords;           // +0xc0
};

class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        StaticTextCharacter* pChar;
        UPInt                CharCount;
    };

    class GlyphVisitor
    {
    public:
        virtual ~GlyphVisitor();
        virtual void OnVisit();
        Render::Matrix2F                   Matrix;
        Render::RectF                      Corners;
        Render::Text::LineBuffer::GlyphEntry* pGlyph;
        Render::Font*                      pFont;
        UPInt                              RunIdx;
        float                              Height;
        Color                              ColorValue;
        bool                               bSelected;
    };

    CharRef* pRefs;
    UPInt    RefCount;

    bool IsSelected(UPInt start, UPInt end) const;
    void Visit(GlyphVisitor* pvisitor, UPInt start, UPInt end) const;
};

void StaticTextSnapshotData::Visit(GlyphVisitor* pvisitor, UPInt start, UPInt end) const
{
    using namespace Render;
    using namespace Render::Text;
    if (!pvisitor) return;
    UPInt glyphIdx = 0;
    for (UPInt i = 0, n = RefCount; i < n; ++i)
    {
        float glyphX = 0;
        float glyphY = 0;
        StaticTextCharacter* pstchar = pRefs[i].pChar;
        float charX = 0, charY = 0;
        const Matrix2F& matChar = pstchar->GetMatrix();
        matChar.Transform(&charX, &charY);
        for (LineBuffer::Iterator iter = pstchar->TextGlyphRecords.Begin(); !iter.IsFinished(); ++iter)
        {
            LineBuffer::Line& line = (*iter);
            UPInt runIdx = 0;
            float xoff = (float)line.GetOffsetX();
            if (xoff < glyphX)
                glyphX = xoff;
            glyphY = float(line.GetOffsetY() + line.GetLeading());
            LineBuffer::GlyphIterator glyphIt = line.Begin();
            Font* pfont = glyphIt.GetFont();
            pvisitor->pFont = pfont;
            pvisitor->ColorValue = glyphIt.GetColor();
            for (; !glyphIt.IsFinished(); ++glyphIt)
            {
                LineBuffer::GlyphEntry& glyph = glyphIt.GetGlyph();
                if (glyphIdx >= start && glyphIdx < end)
                {
                    pvisitor->RunIdx = runIdx;
                    pvisitor->Height = glyph.GetFontSize();
                    Matrix2F mat;
                    mat.AppendRotation(matChar.GetRotation());
                    mat.AppendTranslation(charX + glyphX, charY + glyphY);
                    pvisitor->Matrix = mat;
                    RectF corners;
                    pfont->GetGlyphBounds(glyph.GetIndex(), &corners);
                    pvisitor->Corners = mat.EncloseTransform(corners);
                    pvisitor->bSelected = IsSelected(glyphIdx, glyphIdx + 1);
                    pvisitor->OnVisit();

                    ++runIdx;
                }
                glyphX += glyph.GetAdvance();
                ++glyphIdx;
            }
        }
    }
}

}}
}   // namespace f4m_1423016b0
