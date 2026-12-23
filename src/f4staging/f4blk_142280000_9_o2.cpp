// src/f4staging/f4blk_142280000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422896b0
namespace f4m_1422896b0 {
struct Container_1422896b0
{
    uint64_t unk00;
    uint64_t unk08;
    void* data;
};

struct Object_1422896b0
{
    uint64_t unk00;
    int32_t count;
};

struct LookupResult_1422896b0
{
    Object_1422896b0* entry;
    int64_t index;
};

void FUN_14227ca50(void* data, LookupResult_1422896b0* result, void* key, int64_t* outOffset);

int64_t FUN_1422896b0(Container_1422896b0* self, void* key)
{
    LookupResult_1422896b0 result;
    int64_t offset = -1;

    FUN_14227ca50(self->data, &result, key, &offset);

    if (result.entry == 0 || result.index < 0 || result.index >= (int64_t)result.entry->count)
        return -1;

    return (int64_t)key - offset;
}
}   // namespace f4m_1422896b0

// @f4 0x142289840
namespace f4m_142289840 {
struct Object_142289840
{
    char unk00[0x90];
    uint32_t value;          
    char unk94[0x14b - 0x94];
    uint8_t flags;           
};

void FUN_1422861a0(Object_142289840* object);

uint32_t FUN_142289840(Object_142289840* object)
{
    if ((object->flags & 3) != 0)
    {
        FUN_1422861a0(object);
        object->flags &= 0xfc;
    }
    return object->value;
}
}   // namespace f4m_142289840

// @f4 0x142289900
namespace f4m_142289900 {
struct Value_142289900
{
    uint32_t flags;      
    uint8_t unk04[0x16 - 0x04];
    uint16_t shortValue; 
    uint32_t longValue;  
};

uint32_t FUN_142289900(const Value_142289900* value)
{
    if ((uint8_t)(value->flags >> 31) & 1)
        return value->shortValue;
    return value->longValue;
}
}   // namespace f4m_142289900

// @f4 0x142289920
namespace f4m_142289920 {
// src: PC_PDB_2019 0x142289920
namespace Scaleform {
namespace Render {
namespace Text {
namespace LineBuffer {
class LineData32 {
public:
    int GetHeight() const;
};
}
}
}
}

int Scaleform::Render::Text::LineBuffer::LineData32::GetHeight() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x14);
}
}   // namespace f4m_142289920

// @f4 0x142289930
namespace f4m_142289930 {
// Object whose 16-bit field at offset 0x12 this getter reads. Only the
// fields up to the accessed offset are laid out here.
class Unk141c1a170 {
public:
    unsigned short FUN_142289930() const;

    void* unk00;
    unsigned int unk08;
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
};

static_assert(offsetof(Unk141c1a170, unk12) == 0x12, "field offset");

// Returns the 16-bit field at offset 0x12, zero-extended.
unsigned short Unk141c1a170::FUN_142289930() const
{
    return unk12;
}
}   // namespace f4m_142289930

// @f4 0x142289940
namespace f4m_142289940 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14227aa20(void*, void*);

void* FUN_142289940(Object* apArg1, void* apArg2)
{
    FUN_14227aa20(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace f4m_142289940

// @f4 0x142289a40
namespace f4m_142289a40 {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer
{
public:
    class Line;

    class Iterator
    {
    public:
        Iterator() throw() : pLineBuffer(0), pLine(0), Index(0) {}
        bool IsFinished() const { return !pLineBuffer || Index >= pLineBuffer->LinesSize; }
        unsigned GetIndex() const { return Index; }
        LineBuffer* pLineBuffer;
        Line* pLine;
        unsigned Index;
    };

    Iterator FindLineAtYOffset(float yoffset) throw();
    unsigned GetVScrollOffsetInFixp() const throw();

    Line** LinesData;       // 0x00
    uint64_t LinesSize;     // 0x08
};

class DocView
{
public:
    unsigned int GetLineIndexAtPoint(float x, float y);
    void Format() throw();

    char pad00[0x50];
    LineBuffer mLineBuffer;         // 0x50
    char pad60[0x14b - 0x50 - sizeof(LineBuffer)];
    unsigned char RTFlags;          // 0x14b
};

// src: PC_PDB_2019 0x142289a40
unsigned int DocView::GetLineIndexAtPoint(float x, float y)
{
    if (RTFlags & 3)
    {
        Format();
        RTFlags &= 0xfc;
    }
    LineBuffer::Iterator it = mLineBuffer.FindLineAtYOffset(y + (float)mLineBuffer.GetVScrollOffsetInFixp());
    if (!it.IsFinished())
    {
        int idx = (int)it.GetIndex();
        if (idx >= 0)
            return idx;
    }
    return ~0u;
}

}
}
}
}   // namespace f4m_142289a40

// @f4 0x142289ac0
namespace f4m_142289ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace Render { namespace Text {

struct Line
{
    uint8_t unknown000[8];
    uint64_t count;
};

class LineBuffer
{
public:
    class Iterator
    {
    public:
        Line* line;
        uint8_t unknown008[8];
        uint32_t index;
        uint8_t unknown014[0xc];
    };
    Iterator FindLineByTextPos(uint64_t textPos);
    uint8_t unknown000[0x50];
};

class DocView
{
public:
    void Format();
    uint8_t unknown000[0x50];
    LineBuffer lineBuffer;
    uint8_t unknown0a0[0xab];
    uint8_t flags014b;
};

}}}

uint32_t FUN_142289ac0(Scaleform::Render::Text::DocView* object, uint64_t charPos)
{
    if ((object->flags014b & 3) != 0)
    {
        object->Format();
        object->flags014b &= 0xfc;
    }
    Scaleform::Render::Text::LineBuffer::Iterator result = object->lineBuffer.FindLineByTextPos(charPos);
    if (result.line != NULL)
    {
        uint32_t index = result.index;
        if ((uint64_t)index < result.line->count)
        {
            if ((int32_t)index >= 0)
                return index;
        }
    }
    return 0xffffffff;
}
}   // namespace f4m_142289ac0

// @f4 0x142289b20
namespace f4m_142289b20 {
namespace Scaleform {
namespace Render {
namespace Text {

class LineBuffer {
public:
    struct Line {
        uint32_t sizeAndFlags;
        union {
            struct { uint8_t pad[7]; uint8_t length; } shortLine;
            struct { uint8_t pad[28]; uint32_t length; } longLine;
        };
        enum { Compact = 1 };
        uint8_t HeaderFlags() const { return static_cast<uint8_t>(sizeAndFlags >> 31); }
        bool HasNewLine() const;
        unsigned int GetLength() const {
            return (HeaderFlags() & Compact) ? shortLine.length : longLine.length;
        }
    };
    Line** lines;
    size_t count;
    uint8_t bufferPadding[0x34];
    uint8_t geometryFlags;

    class Iterator {
    public:
        Iterator(LineBuffer* owner, unsigned int lineIndex)
            : buffer(owner), context(0), index(lineIndex), offset(0),
              isStatic(owner && (owner->geometryFlags & 4) != 0)
        {}
        bool IsFinished() const
        {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        Line* operator->() const { return buffer->lines[index]; }
        LineBuffer* buffer;
        const void* context;
        unsigned int index;
        int offset;
        bool isStatic;
    };
    Iterator GetLine(unsigned int n)
    {
        Iterator it(this, n);
        return Iterator(it);
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    uint8_t pad98[0x14b - 0x98];
    uint8_t RTFlags;
    void Format();
    unsigned __int64 GetLineLength(unsigned int lineIndex, bool* phasNewLine);
};

// src: PC_PDB_2019 0x142289b20
unsigned __int64 DocView::GetLineLength(unsigned int lineIndex, bool* phasNewLine)
{
    if (RTFlags & 3) {
        Format();
        RTFlags &= ~3;
    }
    LineBuffer::Iterator it = mLineBuffer.GetLine(lineIndex);
    if (!it.IsFinished()) {
        if (phasNewLine)
            *phasNewLine = it->HasNewLine();
        return it->GetLength();
    }
    if (phasNewLine)
        *phasNewLine = false;
    return static_cast<size_t>(-1);
}
}}}
}   // namespace f4m_142289b20

// @f4 0x142289bb0
namespace f4m_142289bb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetLineMetrics
// src: PC_PDB_2019 0x142289bb0

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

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
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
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
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    float GetAscent() const  { return GetBaseLineOffset(); }
    float GetDescent() const { return GetHeight() - GetBaseLineOffset(); }
    int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
    int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
};

class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
    LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
public:
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    inline bool IsFinished() const;
    inline Line& operator*() const;
};

class LineBuffer
{
public:
    Line** Lines;
    UPInt  LinesSize;
    char   pad[80];
    LineBufferIterator Begin();
    Line& operator[](unsigned i) { return *Lines[i]; }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(false) {}
inline LineBufferIterator LineBuffer::Begin() { return LineBufferIterator(*this, 0); }
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return (*pLineBuffer)[CurrentPos];
}

class DocView
{
public:
    struct LineMetrics
    {
        unsigned Width, Height, Ascent, Descent;
        int FirstCharXOff, Leading;
    };
    bool GetLineMetrics(unsigned lineIndex, LineMetrics* pmetrics);
    void FUN_1422861a0();
    void ForceReformat() { if (RTFlags & 3) { FUN_1422861a0(); RTFlags &= ~3; } }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
    char        pad2[331 - 80 - sizeof(LineBuffer)];
    unsigned char RTFlags;
};

bool DocView::GetLineMetrics(unsigned lineIndex, LineMetrics* pmetrics)
{
    if (!pmetrics)
        return false;
    ForceReformat();
    LineBufferIterator it = mLineBuffer.Begin() + lineIndex;
    if (!it.IsFinished())
    {
        Line& line = *it;
        pmetrics->Ascent        = (unsigned)line.GetAscent();
        pmetrics->Descent       = (unsigned)line.GetDescent();
        pmetrics->Width         = (unsigned)line.GetWidth();
        pmetrics->Height        = (unsigned)line.GetHeight();
        pmetrics->Leading       = line.GetLeading();
        pmetrics->FirstCharXOff = (int)line.GetOffsetX();
        return true;
    }
    return false;
}

}}}
}   // namespace f4m_142289bb0

// @f4 0x142289ce0
namespace f4m_142289ce0 {
namespace Scaleform { namespace Render { namespace Text {
class LineBuffer {
public:
    class Line {
    public:
        bool IsData8() const { return ((Flags >> 31) & 1) != 0; }
        unsigned GetTextPos() const {
            if (IsData8()) {
                unsigned pos = TextPos & 0xffffff;
                return (pos == 0xffffff) ? ~0u : pos;
            }
            return TextPos;
        }
        unsigned Flags;
        unsigned pad04;
        unsigned TextPos;   // 08
    };
    size_t GetSize() const { return Size; }
    const Line* operator[](unsigned i) const { return Lines[i]; }
    Line** Lines;
    size_t Size;
};
class DocView {
public:
    void Format();
    size_t GetLineOffset(unsigned lineIndex);
    bool IsReformatReq() const { return (RTFlags & 3) != 0; }
    void ClearReformatReq() { RTFlags &= ~3; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    LineBuffer mLineBuffer;   // 50
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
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
    uint16_t unk148;
    uint8_t unk14a;
    uint8_t RTFlags;          // 14b
};
}}}

using namespace Scaleform::Render::Text;

// src: PC_PDB_2019 0x142289ce0
size_t DocView::GetLineOffset(unsigned lineIndex) {
    if (IsReformatReq()) {
        Format();
        ClearReformatReq();
    }
    const LineBuffer* plines = &mLineBuffer;
    if (plines && lineIndex < plines->GetSize() && static_cast<int>(lineIndex) >= 0)
        return (*plines)[lineIndex]->GetTextPos();
    return ~static_cast<size_t>(0);
}
}   // namespace f4m_142289ce0

// @f4 0x142289d90
namespace f4m_142289d90 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetLineText
// src: PC_PDB_2019 0x142289d90

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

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
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
    unsigned GetTextPos() const { return TextPos; }
    unsigned GetTextLength() const { return TextLength; }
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
    float GetBaseLineOffset() const { return float(BaseLineOffset); }
    int   GetLeading() const       { return int(Leading); }
    int  GetWidth() const  { return int(Width);  }
    int  GetHeight() const { return int(Height); }
    int  GetOffsetX() const { return OffsetX; }
    unsigned GetTextPos() const
    {
        unsigned v = TextPosAndLength & 0xFFFFFFu;
        return (v == 0xFFFFFFu) ? ~0u : v;
    }
    unsigned GetTextLength() const { return (TextPosAndLength >> 24) & 0xFF; }
};

class Line
{
    unsigned MemSize;
    union
    {
        LineData32  Data32;
        LineData8   Data8;
    };
public:
    inline bool IsData8() const  { return (MemSize & 0x80000000u) != 0; }
    float GetBaseLineOffset() const         { return (IsData8()) ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
    float GetAscent() const  { return GetBaseLineOffset(); }
    float GetDescent() const { return GetHeight() - GetBaseLineOffset(); }
    int   GetLeading() const       { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
    int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
    int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
    int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
    unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
    unsigned GetTextLength() const   { return (IsData8()) ? Data8.GetTextLength() : Data32.GetTextLength(); }
};

class LineBuffer;
typedef long long SPInt;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
    LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
public:
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    inline bool IsFinished() const;
    inline Line& operator*() const;
    inline Line* operator->() const;
};

class LineBuffer
{
public:
    Line** Lines;
    UPInt  LinesSize;
    char   pad[80];
    LineBufferIterator Begin();
    Line& operator[](unsigned i) { return *Lines[i]; }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(false) {}
inline LineBufferIterator LineBuffer::Begin() { return LineBufferIterator(*this, 0); }
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
}
inline Line& LineBufferIterator::operator*() const
{
    return (*pLineBuffer)[CurrentPos];
}
inline Line* LineBufferIterator::operator->() const
{
    return &(*pLineBuffer)[CurrentPos];
}


class Paragraph
{
public:
    wchar_t* pText;
    UPInt    Size;
    UPInt    Allocated;
    const wchar_t* GetText() const { return pText; }
};

class ParagraphPtrWrapper
{
    mutable Paragraph* pPara;
public:
    ParagraphPtrWrapper() : pPara(0) {}
    Paragraph* GetPtr() { return pPara; }
};

class ParagraphArray
{
public:
    ParagraphPtrWrapper* pData;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
    ParagraphPtrWrapper& operator[](UPInt i) { return pData[i]; }
};

class ParagraphsIterator
{
public:
    ParagraphArray* pArray;
    SPInt           CurIndex;
    ParagraphsIterator() : pArray(0), CurIndex(-1) {}
    bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
    ParagraphPtrWrapper& operator*() const { return (*pArray)[CurIndex]; }
    ParagraphPtrWrapper* operator->() const { return &(*pArray)[CurIndex]; }
};

class StyledText
{
public:
    ParagraphsIterator FUN_14227ca50(UPInt index, UPInt* pindexInParagraph);
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0) { return FUN_14227ca50(index, pindexInParagraph); }
};

class DocView
{
public:
    const wchar_t* GetLineText(unsigned lineIndex, UPInt* plen);
    void FUN_1422861a0();
    void ForceReformat() { if (RTFlags & 3) { FUN_1422861a0(); RTFlags &= ~3; } }
private:
    char        pad0[16];
    StyledText* pDocument;
    char        pad1[80 - 24];
    LineBuffer  mLineBuffer;
    char        pad2[331 - 80 - sizeof(LineBuffer)];
    unsigned char RTFlags;
};

const wchar_t* DocView::GetLineText(unsigned lineIndex, UPInt* plen)
{
    if (!plen)
        return 0;
    ForceReformat();
    LineBufferIterator it = mLineBuffer.Begin() + lineIndex;
    if (!it.IsFinished())
    {
        unsigned pos = it->GetTextPos();
        UPInt indexInPara = 0;
        ParagraphsIterator pit = pDocument->GetParagraphByIndex(pos, &indexInPara);
        if (!pit.IsFinished())
        {
            *plen = it->GetTextLength();
            return pit->GetPtr()->GetText() + indexInPara;
        }
    }
    return 0;
}

}}}
}   // namespace f4m_142289d90

// @f4 0x142289ea0
namespace f4m_142289ea0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{
namespace Text
{

class DocView
{
public:
    void Format(void);
    unsigned int FUN_142289ea0(void);

    uint8_t unknown000[0x58];
    uint32_t linesCount058;
    uint8_t unknown05c[0x14b - 0x5c];
    uint8_t flags014b;
};

}
}
}

unsigned int Scaleform::Render::Text::DocView::FUN_142289ea0(void)
{
    if ((flags014b & 3) != 0)
    {
        Format();
        flags014b &= 0xfc;
    }
    return linesCount058;
}
}   // namespace f4m_142289ea0

// @f4 0x142289ed0
namespace f4m_142289ed0 {
extern void FUN_1422861a0(void);
extern void FUN_142289f00(uint64_t);

void FUN_142289ed0(int64_t argument1)
{
  if ((*(uint8_t *)(argument1 + 0x14b) & 3) != 0) {
    FUN_1422861a0();
    *(uint8_t *)(argument1 + 0x14b) = *(uint8_t *)(argument1 + 0x14b) & 0xfc;
  }
  FUN_142289f00((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142289ed0

// @f4 0x142289f00
namespace f4m_142289f00 {
namespace Scaleform {
namespace Render {
namespace Text {

class EditorKitBase {
public:
    virtual ~EditorKitBase();
    virtual void Reserved1();
    virtual bool IsReadOnly() const = 0;
};

struct RectF {
    float x1;
    float y1;
    float x2;
    float y2;
};

class DocView {
public:
    uint8_t pad00[0x80];
    RectF visibleRect;
    uint8_t pad90[0x30];
    unsigned int TextWidth;
    uint8_t padC4[0x14];
    EditorKitBase* pEditorKit;
    uint8_t padE0[0x68];
    unsigned char Flags;

    unsigned int GetMaxHScrollValue() const;
};

// src: PC_PDB_2019 0x142289f00
unsigned int DocView::GetMaxHScrollValue() const {
    if (Flags & 8) {
        return 0;
    }

    int extra = (pEditorKit && !pEditorKit->IsReadOnly()) ? 1200 : 0;
    float textWidth = (TextWidth != 0) ? static_cast<float>(TextWidth) : 0.0f;
    float maxHScroll = textWidth - (visibleRect.x2 - visibleRect.x1) + static_cast<float>(extra);
    return static_cast<unsigned int>((maxHScroll < 0.0f) ? 0.0f : maxHScroll);
}

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142289f00

// @f4 0x142289fa0
#pragma push_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma push_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma push_macro("GFX_TEXT_GUTTER")
#pragma push_macro("SF_MAX_FLOAT")
namespace f4m_142289fa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetMaxVScroll
// src: PC_PDB_2019 0x142289fa0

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
        Line* GetPtr() const
        {
            return &(*pLineBuffer)[CurrentPos];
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
    Iterator Last()                         { return Iterator(*this, (unsigned)Lines.GetSize() - 1); }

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
    mutable T       Value;
    mutable UInt16  FormatCounter;

    void SetValue(T v, UInt16 counter)
    {
        Value = v; FormatCounter = counter;
    }
    operator T() const { return Value; }
    bool IsValid(UInt16 fmtCnt)
    {
        return FormatCounter == fmtCnt;
    }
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

unsigned DocView::GetMaxVScroll()
{
    if (IsReformatReq())
    {
        Format();
        ClearReformatReq();
    }
    if (!MaxVScroll.IsValid(FormatCounter))
    {
        if (mLineBuffer.GetSize() == 0)
            MaxVScroll.SetValue(0, FormatCounter);
        else
        {
            unsigned l = 0;
            LineBuffer::Iterator linesIt = mLineBuffer.Last();
            const RectF& textRect = GetTextRect();

            const LineBuffer::Line* pbottomLine = linesIt.GetPtr();
            if (IsReadOnly() && pbottomLine->GetTextLength() == 0)
            {
                --linesIt;
                ++l;
            }
            if (!linesIt.IsFinished())
            {
                pbottomLine = linesIt.GetPtr();
                int   lineH = pbottomLine->GetHeight();
                float top = textRect.y1 + (pbottomLine->GetOffsetY() + lineH - textRect.y2);

                for(; !linesIt.IsFinished(); --linesIt, ++l)
                {
                    const LineBuffer::Line& line = *linesIt;

                    if (l > 0 && line.GetOffsetY() < top)
                        break;
                }
                MaxVScroll.SetValue(mLineBuffer.GetSize() - l, FormatCounter);
            }
            else
                MaxVScroll.SetValue(0, FormatCounter);
        }
    }
    return MaxVScroll;
}

}}} // Scaleform::Render::Text
}   // namespace f4m_142289fa0
#pragma pop_macro("GFX_EDIT_HSCROLL_DELTA")
#pragma pop_macro("GFX_MIN_LINE_HEIGHT_FOR_AUTOSIZE")
#pragma pop_macro("GFX_TEXT_GUTTER")
#pragma pop_macro("SF_MAX_FLOAT")
