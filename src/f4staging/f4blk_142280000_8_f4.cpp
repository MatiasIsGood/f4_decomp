// src/f4staging/f4blk_142280000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1422888d0
namespace f4m_1422888d0 {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineByTextPos(size_t);
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  char viewData[235];
  unsigned char RTFlags;

public:
  void Format();
  bool GetCharBoundaries(Rect<float> *, size_t);
};
// src: PC_PDB_2019 0x1422888d0
bool DocView::GetCharBoundaries(Rect<float> *pCharRect, size_t indexOfChar) {
  if (!pCharRect || indexOfChar >= pDocument->GetLength())
    return false;
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  LineBuffer::Iterator it = mLineBuffer.FindLineByTextPos(indexOfChar);
  bool found = false;
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    indexOfChar -= line->textPos();
    unsigned count =
        line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
    LineBuffer::GlyphEntry *glyphs = reinterpret_cast<LineBuffer::GlyphEntry *>(
        line->small() ? line->Data8.glyphs : line->Data32.glyphs);
    LineBuffer::FormatDataEntry *data = line->GetFormatData();
    LineBuffer::GlyphIterator git;
    git.init(glyphs, count, data);
    int x = 0;
    for (unsigned i = 0; git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false;
         ++git, ++i) {
      if (i == indexOfChar) {
        if (!(static_cast<unsigned char>(git.pGlyphs->Flags >> 8) & 1)) {
          found = true;
          pCharRect->SetRect(0, 0, 0, 0);
          pCharRect->x2 += float(git.pGlyphs->advance());
          pCharRect->y1 = 40.0f;
          pCharRect->y2 =
              float(line->small() ? line->Data8.Height : line->Data32.Height);
          pCharRect->Offset(float(x) + 40.0f, float(line->offsetY()));
        }
        break;
      }
      x += git.pGlyphs->advance();
    }
  }
  return found;
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422888d0

// @f4 0x142288bb0
namespace f4m_142288bb0 {
namespace Scaleform {
class RefCountNTSImpl {
public:
  void Release() const;
};
class RefCountVImpl {
public:
  void Release();
};
template <class T> struct Ptr {
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
};
namespace Render {
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
  void SetRect(T x, T y, T w, T h) {
    x1 = x;
    y1 = y;
    x2 = x + w;
    y2 = y + h;
  }
  void Offset(T x, T y) {
    x1 += x;
    x2 += x;
    y1 += y;
    y2 += y;
  }
};
namespace Text {
class StyledText {
public:
  size_t GetLength() const;
};
struct HighlightDesc {
  size_t StartPos, Length;
  __int64 Offset;
  size_t AdjStartPos, GlyphNum;
  unsigned Id;
  struct Info {
    unsigned BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
  } info;
  HighlightDesc()
      : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0),
        Id(0) {
    info.BackgroundColor = info.TextColor = info.UnderlineColor = 0;
    info.Flags = 0;
  }
};
struct HighlighterPosIterator {
  void *pManager;
  size_t CurAdjStartPos, NumGlyphs;
  HighlightDesc CurDesc;
  HighlighterPosIterator() {
    NumGlyphs = 0;
    CurAdjStartPos = 0;
  }
};
class LineBuffer {
public:
  class GlyphEntry {
  public:
    unsigned short Index, Advance, LenAndFontSize, Flags;
    int advance() const {
      return (static_cast<unsigned char>(Flags >> 6) & 1) ? -int(Advance)
                                                          : int(Advance);
    }
  };
  union FormatDataEntry;
  struct LineData32 {
    unsigned GlyphsCount, TextPos;
    int OffsetX, OffsetY, Width, Height;
    char paragraph[14];
    unsigned char glyphs[1];
  };
  struct LineData8 {
    unsigned ParagraphId, TextPosAndLength;
    int OffsetX, OffsetY;
    unsigned short Width, Height, ParagraphModId, BaseLineOffset;
    unsigned char GlyphsCount, Leading, glyphs[1];
  };
  class Line {
  public:
    unsigned long MemSize;
    union {
      LineData32 Data32;
      LineData8 Data8;
    };
    FormatDataEntry *GetFormatData() const;
    bool small() const { return static_cast<unsigned char>(MemSize >> 31) & 1; }
    unsigned textPos() const {
      if (small()) {
        unsigned p = Data8.TextPosAndLength & 0xffffff;
        return p == 0xffffff ? ~0u : p;
      }
      return Data32.TextPos;
    }
    int offsetY() const { return small() ? Data8.OffsetY : Data32.OffsetY; }
  };
  class GlyphIterator {
  public:
    GlyphEntry *pGlyphs, *pEndGlyphs;
    FormatDataEntry *pNextFormatData;
    HighlighterPosIterator HighlighterIter;
    unsigned ColorV, OrigColor, UnderlineColor, SelectionColor;
    Ptr<RefCountVImpl> pFontHandle;
    Ptr<RefCountNTSImpl> pImage;
    unsigned UnderlineStyle, Delta;

  private:
    void UpdateDesc();

  public:
    void operator++();
    GlyphIterator()
        : ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0),
          UnderlineStyle(0), Delta(0) {}
    void init(GlyphEntry *glyphs, unsigned count, FormatDataEntry *data) {
      pGlyphs = glyphs;
      pEndGlyphs = glyphs + count;
      pNextFormatData = data;
      UpdateDesc();
    }
  };
  Line **lines;
  size_t size;
  class Iterator {
  public:
    LineBuffer *pLineBuffer;
    void *pHighlight;
    unsigned CurrentPos;
    float YOffset;
    bool StaticText;
  };
  Iterator FindLineAtYOffset(float);
  unsigned GetVScrollOffsetInFixp() const;
  char geometry[32];
  Rect<float> VisibleRect;
  char scrollState[32];
};
class DocView {
  char reference[16];
  StyledText *pDocument;
  char selection[56];
  LineBuffer mLineBuffer;
  Rect<float> ViewRect;
  char viewData[139];
  unsigned char RTFlags;

public:
  void Format();
  size_t GetCharIndexAtPoint(float x, float y);
};

// src: PC_PDB_2019 0x142288bb0
size_t DocView::GetCharIndexAtPoint(float x, float y) {
  if (RTFlags & 3) {
    Format();
    RTFlags &= ~3;
  }
  x -= mLineBuffer.VisibleRect.x1 - ViewRect.x1;
  y -= mLineBuffer.VisibleRect.y1 - ViewRect.y1;
  LineBuffer::Iterator it =
      mLineBuffer.FindLineAtYOffset(y + mLineBuffer.GetVScrollOffsetInFixp());
  if (it.pLineBuffer && it.CurrentPos < it.pLineBuffer->size &&
      int(it.CurrentPos) >= 0) {
    LineBuffer::Line *line = it.pLineBuffer->lines[it.CurrentPos];
    float left =
        float(line->small() ? line->Data8.OffsetX : line->Data32.OffsetX);
    if (x >= left && x <= left + float(line->small() ? int(line->Data8.Width)
                                                     : line->Data32.Width)) {
      int advance = 0;
      x -= left;
      unsigned count =
          line->small() ? line->Data8.GlyphsCount : line->Data32.GlyphsCount;
      LineBuffer::GlyphEntry *glyphs =
          reinterpret_cast<LineBuffer::GlyphEntry *>(
              line->small() ? line->Data8.glyphs : line->Data32.glyphs);
      LineBuffer::FormatDataEntry *data = line->GetFormatData();
      LineBuffer::GlyphIterator git;
      git.init(glyphs, count, data);
      unsigned index = 0;
      while (git.pGlyphs ? git.pGlyphs < git.pEndGlyphs : false) {
        advance += git.pGlyphs->advance();
        if (float(advance) > x)
          break;
        index += git.pGlyphs->LenAndFontSize >> 12;
        ++git;
      }
      return index + line->textPos();
    }
  }
  return size_t(-1);
}
} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142288bb0

// @f4 0x142288fd0
namespace f4m_142288fd0 {
namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template<class T, int Stat> class RefCountBase : public RefCountVImpl {};
template<class T> struct Ptr {
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
};

namespace Render {
// Layout guess: the 16-byte alignment places Geom.HScrollOffset at its real offset.
template<class T> struct __declspec(align(16)) Rect {
    T x1, y1, x2, y2;
};
namespace Text {
class Highlighter;
class FontManagerBase;
class FontHandle : public RefCountVImpl {};
struct ImageDesc : RefCountNTSImpl {};

struct HighlightDesc {
    uint64_t StartPos, Length, Offset, AdjStartPos, GlyphNum;
    unsigned Id, BackgroundColor, TextColor, UnderlineColor;
    unsigned char Flags;
    HighlightDesc() : StartPos(-1), Length(0), Offset(-1), AdjStartPos(0),
        GlyphNum(0), Id(0), BackgroundColor(0), TextColor(0), UnderlineColor(0), Flags(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pHighlighter;
    uint64_t CurPos, EndPos;
    HighlightDesc CurDesc;
public:
    HighlighterPosIterator() {
        EndPos = 0;
        CurPos = 0;
    }
};

class LineBuffer {
public:
    class GlyphEntry {
    public:
        unsigned short GlyphIndex, Advance, FontSizeAndLength, Flags;
        bool HasNegativeAdvance() const { return ((Flags >> 6) & 1) != 0; }
        bool IsNewLine() const { return ((Flags >> 8) & 1) != 0; }
        int GetAdvance() const {
            return HasNegativeAdvance() ? -int(Advance) : int(Advance);
        }
    };
    union FormatDataEntry;
    class GlyphIterator {
        void UpdateDesc();
    public:
        const GlyphEntry* pGlyph;
        const GlyphEntry* pEnd;
        FormatDataEntry* pFormat;
        HighlighterPosIterator Highlight;
        unsigned Color, OriginalColor, UnderlineColor, BackgroundColor;
        Ptr<FontHandle> pFont;
        Ptr<ImageDesc> pImage;
        unsigned UnderlineStyle, Delta;

        GlyphIterator(void* glyphs, unsigned count, FormatDataEntry* format)
            : Color(0), OriginalColor(0), UnderlineColor(0), BackgroundColor(0),
              UnderlineStyle(0), Delta(0) {
            pGlyph = static_cast<GlyphEntry*>(glyphs);
            pEnd = pGlyph + count;
            pFormat = format;
            UpdateDesc();
        }
        bool IsFinished() const { return !pGlyph || pGlyph >= pEnd; }
        void operator++();
    };

    // Line header member names are inferred from their accessors.
    // Both line formats end in a variable-length run of glyph entries.
    struct LineData8 {
        unsigned ParagraphId, TextPosAndLength;
        int OffsetX, OffsetY;
        unsigned short Width, Height, ParagraphModId, BaseLineOffset;
        unsigned char NumGlyphs;
        signed char Leading;
        GlyphEntry Glyphs[1];
    };
    struct LineData32 {
        unsigned NumGlyphs, TextPos;
        int OffsetX, OffsetY, Width, Height;
        unsigned ParagraphId, TextLength;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        short Leading;
        GlyphEntry Glyphs[1];
    };
    class Line {
    public:
        unsigned MemSize;
        union { LineData8 Data8; LineData32 Data32; };
        bool IsData8() const { return ((MemSize >> 31) & 1) != 0; }
        FormatDataEntry* GetFormatData() const;
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.NumGlyphs : Data32.NumGlyphs; }
        GlyphIterator Begin() const {
            unsigned count = GetNumGlyphs();
            const GlyphEntry* glyphs = IsData8() ? Data8.Glyphs : Data32.Glyphs;
            return GlyphIterator(const_cast<GlyphEntry*>(glyphs), count, GetFormatData());
        }
        unsigned GetTextPos() const {
            if (!IsData8()) return Data32.TextPos;
            unsigned pos = Data8.TextPosAndLength & 0xffffff;
            return pos == 0xffffff ? ~0u : pos;
        }
    };
    Line** Lines;
    size_t Size, Capacity;
    struct {
        unsigned FirstVisibleLine;
        Rect<float> VisibleRect;
        unsigned HScrollOffset;
    } Geom;
};

class DocView : public RefCountBase<DocView,74> {
    class DocumentText;
    class DocumentListener;
    class HighlightDescLoc;
    class ImageSubstitutor;
    Ptr<DocumentText> pDocument;
    Ptr<FontManagerBase> pFontManager;
    Ptr<DocumentListener> pDocumentListener;
    HighlightDescLoc* pHighlight;
    ImageSubstitutor* pImageSubstitutor;
    uint64_t BeginSelection, EndSelection;
    LineBuffer mLineBuffer;
protected:
    unsigned __int64 GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX);
};

// src: PC_PDB_2019 0x142288fd0
unsigned __int64 DocView::GetCursorPosInLineByOffset(unsigned lineIndex, float relativeOffsetX) {
    if (lineIndex >= unsigned(mLineBuffer.Size))
        return ~uint64_t(0);
    const LineBuffer::Line* line = mLineBuffer.Lines[lineIndex];
    relativeOffsetX -= float(line->IsData8() ? line->Data8.OffsetX : line->Data32.OffsetX);
    relativeOffsetX += float(mLineBuffer.Geom.HScrollOffset);

    int x = 0;
    LineBuffer::GlyphIterator git = line->Begin();
    unsigned pos = 0;
    for (; !git.IsFinished(); ++git) {
        const LineBuffer::GlyphEntry& glyph = *git.pGlyph;
        unsigned advance = glyph.GetAdvance();
        if (float(x + advance) > relativeOffsetX) {
            if (relativeOffsetX - float(x) > float(advance / 2))
                pos += glyph.FontSizeAndLength >> 12;
            break;
        }
        x += advance;
        if (!glyph.IsNewLine())
            pos += glyph.FontSizeAndLength >> 12;
    }
    return line->GetTextPos() + pos;
}
}}}
}   // namespace f4m_142288fd0
