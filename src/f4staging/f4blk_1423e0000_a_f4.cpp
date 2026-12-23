// src/f4staging/f4blk_1423e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423ea600
namespace f4m_1423ea600 {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void AddRef();
        void Release();
    };

    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;

        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* GetPtr() const { return pObject; }
    };

    namespace Render
    {
        class Font;

        namespace Text
        {
            class FontManagerBase;

            class FontHandle : public RefCountVImpl
            {
            public:
                uint64_t RefCountData;
                FontManagerBase* pFontManager;
                uint32_t OverridenFontFlags;
                uint32_t Reserved;
                uint64_t FontName;
                float FontScaleFactor;
                uint32_t AlignmentPad;
                Ptr<Font> pFont;
            };

            class ImageDesc : public RefCountNTSImpl
            {
            };

            class Highlighter;

            struct HighlightInfo
            {
                uint32_t BackgroundColor;
                uint32_t TextColor;
                uint32_t UnderlineColor;
                uint8_t Flags;

                HighlightInfo()
                    : BackgroundColor(0), TextColor(0), UnderlineColor(0), Flags(0)
                {
                }
            };

            struct HighlightDesc
            {
                size_t StartPos;
                size_t Length;
                size_t Offset;
                size_t AdjStartPos;
                size_t GlyphNum;
                uint32_t Id;
                HighlightInfo Info;

                HighlightDesc()
                    : StartPos(static_cast<size_t>(-1))
                    , Length(0)
                    , Offset(static_cast<size_t>(-1))
                    , AdjStartPos(0)
                    , GlyphNum(0)
                    , Id(0)
                {
                }
            };

            class HighlighterPosIterator
            {
            public:
                const Highlighter* pManager;
                size_t CurTextPos;
                size_t NumGlyphs;
                HighlightDesc CurDesc;

                HighlighterPosIterator()
                {
                    NumGlyphs = 0;
                    CurTextPos = 0;
                }

                void operator+=(size_t p);
            };

            extern "C" bool FUN_1423e87a0(const HighlighterPosIterator* self);

            class LineBuffer
            {
            public:
                struct GlyphEntry
                {
                    uint16_t Index;
                    uint16_t Advance;
                    uint16_t LenAndFontSize;
                    uint16_t Flags;

                    uint32_t GetLength() const { return (LenAndFontSize & 0xf000) >> 12; }
                    bool IsFmtHasFont() const { return ((Flags >> 13) & 1) != 0; }
                };

                union FormatDataEntry
                {
                    FontHandle* pFont;
                    ImageDesc* pImage;
                    uint32_t Color;
                };

                struct LineData8
                {
                    uint32_t TextPos;
                    int32_t OffsetX;
                    int32_t OffsetY;
                    uint32_t Width;
                    uint32_t Height;
                    uint32_t BaseLineAndLeading;
                    uint8_t GlyphsCount;
                    uint8_t FormatDataCount;
                    GlyphEntry Glyphs[1];
                };

                struct LineData32
                {
                    uint32_t GlyphsCount;
                    uint32_t TextPos;
                    int32_t OffsetX;
                    int32_t OffsetY;
                    uint32_t Width;
                    uint32_t Height;
                    uint32_t BaseLine;
                    uint32_t Leading;
                    uint16_t TextLength;
                    uint16_t FormatDataCount;
                    uint16_t Flags;
                    GlyphEntry Glyphs[1];
                };

                struct Line
                {
                    uint32_t MemSize;
                    union
                    {
                        LineData8 Data8;
                        LineData32 Data32;
                    };

                    bool IsData8() const { return ((MemSize >> 31) & 1) != 0; }

                    uint32_t GetNumGlyphs() const
                    {
                        return IsData8() ? static_cast<uint32_t>(Data8.GlyphsCount) : Data32.GlyphsCount;
                    }

                    GlyphEntry* GetGlyphs() const
                    {
                        return IsData8()
                            ? const_cast<GlyphEntry*>(Data8.Glyphs)
                            : const_cast<GlyphEntry*>(Data32.Glyphs);
                    }

                    FormatDataEntry* GetFormatData() const
                    {
                        uint8_t* p = reinterpret_cast<uint8_t*>(GetGlyphs() + GetNumGlyphs());
                        size_t delta = ((reinterpret_cast<uintptr_t>(p) + 7) & ~static_cast<uintptr_t>(7))
                                     - reinterpret_cast<uintptr_t>(p);
                        return reinterpret_cast<FormatDataEntry*>(p + delta);
                    }
                };

                class GlyphIterator
                {
                    GlyphEntry* pGlyphs;
                    GlyphEntry* pEndGlyphs;
                    FormatDataEntry* pNextFormatData;
                    HighlighterPosIterator HighlighterIter;
                    uint32_t ColorV;
                    uint32_t OrigColor;
                    uint32_t UnderlineColor;
                    uint32_t SelectionColor;
                    Ptr<FontHandle> pFontHandle;
                    Ptr<ImageDesc> pImage;
                    uint32_t UnderlineStyle;
                    uint32_t Delta;

                    void UpdateDesc();

                public:
                    GlyphIterator(GlyphEntry* pglyphs, uint32_t numGlyphs, FormatDataEntry* pfmtData)
                        : ColorV(0)
                        , OrigColor(0)
                        , UnderlineColor(0)
                        , SelectionColor(0)
                        , UnderlineStyle(0)
                        , Delta(0)
                    {
                        pGlyphs = pglyphs;
                        pEndGlyphs = pglyphs + numGlyphs;
                        pNextFormatData = pfmtData;
                        UpdateDesc();
                    }

                    bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
                    const GlyphEntry& GetGlyph() const { return *pGlyphs; }
                    FontHandle* GetFont() const { return pFontHandle.GetPtr(); }

                    void operator++()
                    {
                        if (!Delta)
                            Delta = pGlyphs->GetLength();
                        ++pGlyphs;
                        if (pGlyphs->GetLength() > 0 && Delta)
                        {
                            if (!FUN_1423e87a0(&HighlighterIter))
                            {
                                HighlighterIter += Delta;
                                Delta = 0;
                            }
                        }
                        UpdateDesc();
                    }
                };

                Line** LinesData;
                size_t LinesSize;
                size_t LinesCap;
                uint64_t LinesPolicy;
                uint64_t GeomVisibleRect0;
                uint64_t GeomVisibleRect1;
                uint64_t GeomTranslation;
                uint64_t GeomDimensions;
                uint64_t GeomScroll;
                uint64_t GeomFlags;
                uint32_t LineAllocator;
                uint32_t LastHScrollOffset;

                FontHandle* FindFirstFontInfo() const;
            };
        }
    }
}

// src: PC_PDB_2019 0x1423ea600
Scaleform::Render::Text::FontHandle* Scaleform::Render::Text::LineBuffer::FindFirstFontInfo() const
{
    for (size_t i = 0, n = LinesSize; i < n; ++i)
    {
        const Line* pline = LinesData[i];
        GlyphIterator git(pline->GetGlyphs(), pline->GetNumGlyphs(), pline->GetFormatData());
        for (; !git.IsFinished(); ++git)
        {
            const GlyphEntry& ge = git.GetGlyph();
            if (ge.IsFmtHasFont())
                return git.GetFont();
        }
    }
    return 0;
}
}   // namespace f4m_1423ea600
