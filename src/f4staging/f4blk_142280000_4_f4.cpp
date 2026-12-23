// src/f4staging/f4blk_142280000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142284400
namespace f4m_142284400 {
// src: PC_PDB_2019 0x142284400 (function name)
// src: PDB 1.10.155 (class, struct and member names of the stand-in types; layouts)
// Written after the Scaleform GFx 4.3 source (ParagraphFormatter::CheckWordWrap), in our own words.
namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (class: only the flags byte the formatter reads)
            class DocView
            {
            public:
                // src: PDB 1.10.155 (enum, the document flags)
                enum
                {
                    Flags_WordWrap = 0x8
                };

                bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }

                unsigned char unknownField000[0x148];
                unsigned char Flags;                            // +0x148
            };

            // src: PDB 1.10.155 (class: the paragraph's start index)
            class Paragraph
            {
            public:
                // src: PDB 1.10.155 (struct)
                struct TextBuffer
                {
                    wchar_t* pText;
                    unsigned __int64 Size;
                    unsigned __int64 Allocated;
                };

                // src: PDB 1.10.155 (struct)
                struct CharacterInfo
                {
                    void* pFormat;                              // +0x0
                    unsigned __int64 Index;                     // +0x8
                    wchar_t Character;                          // +0x10
                };

                unsigned __int64 GetStartIndex() const { return StartIndex; }

                unsigned char unknownField000[0x38];
                unsigned __int64 StartIndex;                    // +0x38
            };

            // src: PDB 1.10.155 (class, the glyph and line records of a text line)
            class LineBuffer
            {
            public:
                // src: PDB 1.10.155 (class: one glyph record, eight bytes)
                class GlyphEntry
                {
                public:
                    // src: PDB 1.10.155 (enum, the record's flag bits)
                    enum
                    {
                        Flags_WordWrapSeparator = 0x0008
                    };

                    void SetWordWrapSeparator() { Flags |= Flags_WordWrapSeparator; }

                    unsigned short Index;
                    unsigned short Advance;
                    unsigned short LenAndFontSize;
                    unsigned short Flags;
                };

                class FormatDataEntry;

                // src: PDB 1.10.155 (class: the cursor that writes glyphs into a line)
                class GlyphInserter
                {
                public:
                    GlyphInserter() {}

                    GlyphInserter(const GlyphInserter& src)
                        : pGlyphs(src.pGlyphs), pNextFormatData(src.pNextFormatData), GlyphIndex(src.GlyphIndex),
                          GlyphsCount(src.GlyphsCount), FormatDataIndex(src.FormatDataIndex)
                    {
                    }

                    void ResetTo(const GlyphInserter& src);

                    GlyphEntry* pGlyphs;                        // +0x0
                    FormatDataEntry* pNextFormatData;           // +0x8
                    unsigned GlyphIndex;                        // +0x10
                    unsigned GlyphsCount;                       // +0x14
                    unsigned FormatDataIndex;                   // +0x18
                };

                // src: PDB 1.10.155 (class: a line record, in the short or the long form)
                class Line
                {
                public:
                    // src: PDB 1.10.155 (enum, the memory-size word's form flag)
                    enum
                    {
                        Shift_Data8 = 31
                    };

                    // src: PDB 1.10.155 (enum, the packed text position)
                    enum
                    {
                        Mask_TextPos = 0xFFFFFFu
                    };

                    bool IsData8() const { return ((MemSize >> Shift_Data8) & 1) != 0; }

                    void SetTextPos(unsigned pos)
                    {
                        if (IsData8())
                            TextPosAndLength = (TextPosAndLength & ~Mask_TextPos) | (pos & Mask_TextPos);
                        else
                            TextPosAndLength = pos;
                    }

                    unsigned long MemSize;                      // +0x0
                    unsigned long ParagraphId;                  // +0x4
                    unsigned long TextPosAndLength;             // +0x8 (the short form's packed field; the long form's text position)
                };
            };

            // src: PDB 1.10.155 (class: the cursor over the characters of a paragraph while it is laid out)
            class GFxLineCursor
            {
            public:
                GFxLineCursor();
                GFxLineCursor& operator=(const GFxLineCursor& src);
                ~GFxLineCursor();
                const Paragraph::CharacterInfo& operator*();

                bool IsFinished() const
                {
                    return !RightToLeft ? (!pCharText || CharTextIndex >= pCharText->Size) : (RLIndex < 0);
                }

                void Reset()
                {
                    pPrevGrec = 0;
                    MaxFontAscent = MaxFontDescent = MaxFontLeading = 0;
                    LastAdvance = 0;
                    LastKerning = LineHasNewLine = false;
                    LineWidthWithoutTrailingSpaces = 0;
                    LineLength = 0;
                    NumOfSpaces = NumOfTrailingSpaces = 0;
                    NumChars = 0;
                    LastCharCode = 0;
                }

                LineBuffer::GlyphEntry* pPrevGrec;              // +0x0
                void* pLastFont;                                // +0x8
                unsigned LastCharCode;                          // +0x10
                unsigned LastGlyphIndex;                        // +0x14
                float LastAdvance;                              // +0x18
                int LastGlyphWidth;                             // +0x1c
                int FirstGlyphWidth;                            // +0x20
                unsigned long LastColor;                        // +0x24
                void* pComposStr;                               // +0x28
                unsigned __int64 ComposStrPosition;             // +0x30
                unsigned __int64 ComposStrLength;               // +0x38
                unsigned __int64 ComposStrCurPos;               // +0x40
                DocView* pDocView;                              // +0x48
                const Paragraph* pParagraph;                    // +0x50
                int LineWidth;                                  // +0x58
                int LineWidthWithoutTrailingSpaces;             // +0x5c
                unsigned LineLength;                            // +0x60
                float MaxFontAscent;                            // +0x64
                float MaxFontDescent;                           // +0x68
                float MaxFontLeading;                           // +0x6c
                Paragraph::CharacterInfo CharIterHolder;        // +0x70 (the character iterator's placeholder)
                const void* pCharRangesA;                       // +0x88
                void* pCharRangesB;                             // +0x90
                unsigned __int64 unknownField098;
                const Paragraph::TextBuffer* pCharText;         // +0xa0
                unsigned __int64 CharTextIndex;                 // +0xa8
                Paragraph::CharacterInfo CharInfoHolder;        // +0xb0
                int Indent;                                     // +0xc8
                int LeftMargin;                                 // +0xcc
                int RightMargin;                                // +0xd0
                LineBuffer::GlyphInserter GlyphIns;             // +0xd8
                unsigned NumOfSpaces;                           // +0xf8
                unsigned NumOfTrailingSpaces;                   // +0xfc
                float FontScaleFactor;                          // +0x100
                const Paragraph* pRLParagraph;                  // +0x108 (the right-to-left iterator)
                const wchar_t* RLParaText;                      // +0x110
                const unsigned* RLIndexMap;                     // +0x118
                const bool* RLMirroredBits;                     // +0x120
                unsigned RLParaLen;                             // +0x128
                int RLIndex;                                    // +0x12c
                unsigned RLVIndex;                              // +0x130
                Paragraph::CharacterInfo RLPlaceHolder;         // +0x138
                bool RightToLeft;                               // +0x150
                bool LastKerning;                               // +0x151
                bool LineHasNewLine;                            // +0x152
                unsigned __int64 NumChars;                      // +0x158
            };
            class ParagraphFormatter
            {
            public:
                bool CheckWordWrap();
                bool HandleCustomWordWrap();
                void FinalizeLine();

                DocView* pDocView;                              // +0x0
                const Paragraph* pParagraph;                    // +0x8
                void* pParaFormat;                              // +0x10
                LineBuffer::Line* pTempLine;                    // +0x18
                GFxLineCursor LineCursor;                       // +0x20
                unsigned char unknownField180[0x470 - 0x180];
                GFxLineCursor WordWrapPoint;                    // +0x470
                float TextRectWidth;                            // +0x5d0
                unsigned TabStopsNum;                           // +0x5d4
                unsigned TabStopsIndex;                         // +0x5d8
                unsigned DeltaText;                             // +0x5dc
                int Pass;                                       // +0x5e0
                bool HyphenationRequested;                      // +0x5e4
                unsigned RequestedWordWrapPos;                  // +0x5e8
                unsigned char unknownField5ec[0x844 - 0x5ec];
                int AdjLineWidth;                               // +0x844
                int NewLineWidth;                               // +0x848
                float FontSize;                                 // +0x84c
                bool isSpace;                                   // +0x850
            };

            bool ParagraphFormatter::CheckWordWrap()
            {
                if ((Pass == 1 && (pDocView->IsWordWrap() && !isSpace
                                   && NewLineWidth + AdjLineWidth + LineCursor.LeftMargin + LineCursor.Indent
                                          > TextRectWidth - LineCursor.RightMargin))
                    || (Pass == 2 && LineCursor.NumChars == RequestedWordWrapPos))
                {
                    if (HandleCustomWordWrap())
                        return true;

                    NewLineWidth = 0;

                    unsigned __int64 newTextPos;
                    bool wordWrap = false;

                    if (!WordWrapPoint.IsFinished())
                    {
                        LineBuffer::GlyphInserter ins = WordWrapPoint.GlyphIns;
                        LineCursor.GlyphIns.ResetTo(ins);

                        LineCursor = WordWrapPoint;
                        isSpace = false;
                        wordWrap = true;
                        DeltaText = 0;
                    }
                    WordWrapPoint = GFxLineCursor();
                    newTextPos = pParagraph->GetStartIndex() + (*LineCursor).Index;

                    if (LineCursor.pPrevGrec)
                        LineCursor.pPrevGrec->SetWordWrapSeparator();
                    LineCursor.LastAdvance = 0;
                    LineCursor.LastGlyphWidth = 0;
                    LineCursor.pPrevGrec = 0;

                    FinalizeLine();

                    LineCursor.Reset();
                    TabStopsIndex = 0;

                    pTempLine->SetTextPos((unsigned)newTextPos);

                    if (wordWrap)
                    {
                        LineCursor.LineWidth = 0;
                        return true;
                    }
                }
                return false;
            }
        }
    }
}
}   // namespace f4m_142284400

// @f4 0x142284ab0
namespace f4m_142284ab0 {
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

namespace Render {
namespace Text {
class __declspec(align(8)) Highlighter {
public:
    Highlighter();
    uint8_t pad00[0x30];
    bool Valid;
    char HasUnderline;
};

class DocView {
public:
    struct HighlightDescLoc {
        Highlighter HighlightManager;
        float HScrollOffset;
        float VScrollOffset;
        uint16_t FormatCounter;

        HighlightDescLoc() {
            HScrollOffset = -1.0f;
            FormatCounter = 0;
            VScrollOffset = -1.0f;
        }
    };
    uint8_t pad00[0x28];
    HighlightDescLoc* pHighlight;
    Highlighter* CreateHighlighterManager();
};
}
}
}

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x142284ab0
Scaleform::Render::Text::Highlighter* Scaleform::Render::Text::DocView::CreateHighlighterManager()
{
    if (!pHighlight) {
        AllocInfo info(0x4a);
        void* mem = DAT_146577eb0->AllocAutoHeap(this, sizeof(HighlightDescLoc), info);
        pHighlight = mem ? new (mem) HighlightDescLoc() : 0;
    }
    // HighlightManager is the first member of this standard-layout descriptor.
    return reinterpret_cast<Highlighter*>(pHighlight);
}
}   // namespace f4m_142284ab0

// @f4 0x142284df0
namespace f4m_142284df0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142284df0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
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
    typedef ArrayBase<ArrayData>                SelfType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;
    public:
        ValueType& operator*() const    { ((void)0); return  (*pArray)[CurIndex]; }
        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }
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
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}}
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
    ParagraphFormat(const ParagraphFormat& src, Allocator* allocator = 0) :
        pAllocator(allocator),
        RefCount(1), pTabStops(0),
        BlockIndent(src.BlockIndent), Indent(src.Indent), Leading(src.Leading),
        LeftMargin(src.LeftMargin), RightMargin(src.RightMargin),
        PresentMask(src.PresentMask)
    {
        CopyTabStops(src.pTabStops);
    }
    ~ParagraphFormat();
    void SetBullet(bool bullet = true)
    {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    bool IsBulletSet() const           { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const              { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    void SetBlockIndent(unsigned value)    { ((void)0); BlockIndent = (UInt16)value; PresentMask |= PresentMask_BlockIndent; }
    unsigned GetBlockIndent() const        { return BlockIndent; }
    void SetIndent(int value)     { ((void)0); Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    int  GetIndent() const        { return Indent; }
protected:
    void CopyTabStops(const unsigned* psrcTabStops);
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
    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    };
public:
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    const ParagraphFormat* GetFormat() const { return pFormat.GetPtr(); }
private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
};
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
    friend class DocView;
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        operator Paragraph*()                { return pPara; }
    };
    struct HTMLImageTagInfo : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;
public:
    UPInt GetLength() const;
    enum NewLinePolicy
    {
        NLP_CompressCRLF,
        NLP_ReplaceCRLF,
        NLP_IgnoreCRLF
    };
    UPInt InsertString(const wchar_t* pstr, UPInt pos, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF),
        NewLinePolicy newLinePolicy = NLP_ReplaceCRLF);
    UPInt InsertStyledText(const StyledText& text, UPInt pos, UPInt length = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF));
    void Remove(UPInt startPos, UPInt length);
public:
    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
protected:
    Allocator* GetAllocator() const;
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
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct InsertCharCommand
    {
        UPInt   PosAt;
        wchar_t CharCode;
    };
    struct InsertPlainTextCommand
    {
        UPInt           PosAt;
        const wchar_t*  pStr;
        UPInt           Length;
    };
    struct InsertStyledTextCommand
    {
        UPInt               PosAt;
        const StyledText*   pText;
    };
    struct DeleteCharCommand
    {
        UPInt   PosAt;
    };
    struct DeleteTextCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
    };
    struct ReplaceTextByCharCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        wchar_t CharCode;
    };
    struct ReplaceTextByPlainTextCommand
    {
        UPInt           BeginPos;
        UPInt           EndPos;
        const wchar_t*  pStr;
        UPInt           Length;
    };
    struct ReplaceTextByStyledTextCommand
    {
        UPInt               BeginPos;
        UPInt               EndPos;
        const StyledText*   pText;
    };
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
public:
    enum ViewNotificationMasks
    {
        ViewNotify_SignificantMask          = 0x100,
        ViewNotify_FormatChange             = 0x1,
        ViewNotify_TextChange               = 0x2,
        ViewNotify_ScrollingParamsChange    = 0x4,
        ViewNotify_SignificantFormatChange  = ViewNotify_SignificantMask | ViewNotify_FormatChange,
        ViewNotify_SignificantTextChange    = ViewNotify_SignificantMask | ViewNotify_TextChange,
    };
    UPInt   GetLength() const { return pDocument->GetLength(); }
    void  RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->Remove(startPos, len);
    }
    UPInt EditCommand(CommandType cmdId, const void* command);
    virtual void OnDocumentChanged(unsigned notifyMask);
    bool IsMultiline() const{ return (Flags & Flags_Multiline) != 0; }
    UPInt GetMaxLength() const       { return MaxLength; }
    bool  HasMaxLength() const       { return MaxLength != 0; }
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
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
UPInt DocView::EditCommand(DocView::CommandType cmdId, const void* command)
{
    UPInt res = 0;
    switch(cmdId)
    {
    case Cmd_InsertChar:
        {
            const InsertCharCommand& cmd = *reinterpret_cast<const InsertCharCommand*>(command);
            if (!HasMaxLength() || GetLength() + 1 <= GetMaxLength())
            {
                res = pDocument->InsertString(&cmd.CharCode, cmd.PosAt, 1);
                OnDocumentChanged(ViewNotify_TextChange);
            }
            break;
        }
    case Cmd_InsertPlainText:
        {
            const InsertPlainTextCommand& cmd = *reinterpret_cast<const InsertPlainTextCommand*>(command);
            UPInt len    = cmd.Length;
            UPInt curLen = GetLength();
            if (HasMaxLength() && curLen + len > GetMaxLength())
                len = GetMaxLength() - curLen;
            res = pDocument->InsertString(cmd.pStr, cmd.PosAt, len,
                (!IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_InsertStyledText:
        {
            const InsertStyledTextCommand& cmd = *reinterpret_cast<const InsertStyledTextCommand*>(command);
            UPInt len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt curSrcLen = cmd.pText->GetLength();
                if (curDstLen + curSrcLen > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertStyledText(*cmd.pText, cmd.PosAt, len);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_ReplaceTextByChar:
        {
            const ReplaceTextByCharCommand& cmd = *reinterpret_cast<const ReplaceTextByCharCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = 1;
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + 1 > GetMaxLength())
                    len = 0;
            }
            if (len > 0)
            {
                res = pDocument->InsertString(&cmd.CharCode, stPos, 1, (
                    !IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
                RemoveText(stPos + 1, endPos + 1);
                OnDocumentChanged(ViewNotify_TextChange);
            }
            break;
        }
    case Cmd_ReplaceTextByPlainText:
        {
            const ReplaceTextByPlainTextCommand& cmd = *reinterpret_cast<const ReplaceTextByPlainTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = cmd.Length;
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + cmd.Length > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertString(cmd.pStr, stPos, len,
                (!IsMultiline()) ? StyledText::NLP_IgnoreCRLF : StyledText::NLP_CompressCRLF);
            RemoveText(stPos + res, endPos + res);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_ReplaceTextByStyledText:
        {
            const ReplaceTextByStyledTextCommand& cmd = *reinterpret_cast<const ReplaceTextByStyledTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            UPInt len = Scaleform::UInt64(0xFFFFFFFFFFFFFFFF);
            if (HasMaxLength())
            {
                UPInt curDstLen = GetLength();
                UPInt ep = Alg::Clamp(endPos, UPInt(0), curDstLen),
                      sp = Alg::Clamp(stPos, UPInt(0), curDstLen);
                curDstLen -= (ep - sp);
                if (curDstLen + cmd.pText->GetLength() > GetMaxLength())
                    len = GetMaxLength() - curDstLen;
            }
            res = pDocument->InsertStyledText(*cmd.pText, stPos, len);
            RemoveText(stPos + res, endPos + res);
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_BackspaceChar:
        {
            res = 1;
            bool doNotify = false;
            const DeleteCharCommand& cmd = *reinterpret_cast<const DeleteCharCommand*>(command);
            UPInt indexInPara = 0;
            StyledText::ParagraphsIterator paraIter =
                pDocument->GetParagraphByIndex(cmd.PosAt, &indexInPara);
            if (!paraIter.IsFinished() && indexInPara == 0)
            {
                Paragraph* ppara = *paraIter;
                const ParagraphFormat* pparaFmt = ppara->GetFormat();
                if (pparaFmt)
                {
                    if (pparaFmt->IsBullet())
                    {
                        ParagraphFormat newFmt = *pparaFmt;
                        newFmt.SetBullet(false);
                        ppara->SetFormat(pDocument->GetAllocator(), newFmt);
                        doNotify = true;
                        res = 0;
                    }
                    else if (pparaFmt->GetIndent() != 0 || pparaFmt->GetBlockIndent() != 0)
                    {
                        ParagraphFormat newFmt = *pparaFmt;
                        newFmt.SetIndent(0);
                        newFmt.SetBlockIndent(0);
                        ppara->SetFormat(pDocument->GetAllocator(), newFmt);
                        doNotify = true;
                        res = 0;
                    }
                }
            }
            if (res == 1 && cmd.PosAt > 0)
            {
                RemoveText(cmd.PosAt - 1, cmd.PosAt);
            }
            else
                res = 0;
            if (doNotify)
                OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_DeleteChar:
        {
            const DeleteCharCommand& cmd = *reinterpret_cast<const DeleteCharCommand*>(command);
            RemoveText(cmd.PosAt, cmd.PosAt + 1);
            res = 1;
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    case Cmd_DeleteText:
        {
            const DeleteTextCommand& cmd = *reinterpret_cast<const DeleteTextCommand*>(command);
            UPInt stPos, endPos;
            if (cmd.BeginPos > cmd.EndPos)
            {
                stPos = cmd.EndPos;
                endPos= cmd.BeginPos;
            }
            else
            {
                stPos = cmd.BeginPos;
                endPos= cmd.EndPos;
            }
            RemoveText(stPos, endPos);
            res = endPos - stPos;
            OnDocumentChanged(ViewNotify_TextChange);
            break;
        }
    default: break;
    }
    return res;
}
}}}
}   // namespace f4m_142284df0
