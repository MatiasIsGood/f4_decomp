// src/f4staging/f4blk_142310000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142313670
namespace f4m_142313670 {
extern const char DAT_142eea100[];

namespace Scaleform {

class Log {
public:
    void LogWarning(const char* pfmt, ...);
};

namespace Render {

template <class T>
struct __declspec(align(16)) Rect {
    T x1;
    T y1;
    T x2;
    T y2;
};

typedef Rect<float> RectF;

class Font {
public:
    virtual ~Font();
    virtual const char* GetName() const;
    virtual int GetGlyphIndex(uint16_t code) const;
    virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
    virtual const void* GetPermanentFontData() const;
    virtual void GetGlyphShape(unsigned int glyphIndex, unsigned int glyphSize);
    virtual RectF& GetGlyphBounds(unsigned int glyphIndex, RectF* prect) const;

    uint64_t m_refCountAndPad08;
    uint64_t m_unk10;
    uint32_t m_unk18;
    uint32_t Flags;

    bool IsItalic() const { return (Flags & 1) != 0; }
    bool IsBold() const { return (Flags & 2) != 0; }
};

} // namespace Render

namespace GFx {

class FontResource {
private:
    void calcLowerUpperTop(Log* log);
    uint16_t calcTopBound(uint16_t code);

    uint64_t m_vtable;
    uint64_t m_refCountAndLib;
    uint64_t m_unk10;
    Render::Font* pFont;
    void* pBinding;
    uint64_t m_fontKey0;
    uint64_t m_fontKey1;
    int16_t LowerCaseTop;
    int16_t UpperCaseTop;
};

// src: PC_PDB_2019 0x142313670
void FontResource::calcLowerUpperTop(Log* log)
{
    if (pFont && LowerCaseTop == 0 && UpperCaseTop == 0) {
        char upperCaseCandidates[] = "HEFTUVWXZ";
        char lowerCaseCandidates[] = "zxvwy";

        for (char* p = upperCaseCandidates; *p; ++p) {
            uint16_t upperTop = calcTopBound(static_cast<unsigned char>(*p));
            if (upperTop != 0) {
                for (char* q = lowerCaseCandidates; *q; ++q) {
                    Render::RectF bounds = { 0.0f, 0.0f, 0.0f, 0.0f };
                    int glyphIndex = pFont->GetGlyphIndex(static_cast<unsigned char>(*q));
                    if (glyphIndex != -1) {
                        pFont->GetGlyphBounds(static_cast<unsigned int>(glyphIndex), &bounds);
                        uint16_t lowerTop = static_cast<uint16_t>(static_cast<uint32_t>(-bounds.y1));
                        if (lowerTop != 0) {
                            UpperCaseTop = static_cast<int16_t>(upperTop);
                            LowerCaseTop = static_cast<int16_t>(lowerTop);
                            return;
                        }
                    }
                }
                break;
            }
        }
    }

    if (log) {
        log->LogWarning(
            DAT_142eea100,
            pFont->GetName(),
            pFont->IsBold() ? " Bold" : "",
            pFont->IsItalic() ? " Italic" : "");
    }
    UpperCaseTop = -1;
    LowerCaseTop = -1;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142313670

// @f4 0x142313810
namespace f4m_142313810 {
namespace Scaleform {
template <class T> struct __declspec(align(16)) Rect {
    T Coords[4];
    Rect() { Coords[0] = 0; Coords[1] = 0; Coords[2] = 0; Coords[3] = 0; }
    
};
namespace Render {
struct Font {
    virtual void slot0();
    virtual void slot1();
    virtual int GetGlyphIndex(unsigned short code);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect);
};
}
namespace GFx {
struct FontResource {
    char base[24];
    Render::Font* pFont;
    unsigned short calcTopBound(unsigned short code);
};

// src: PC_PDB_2019 0x142313810
unsigned short FontResource::calcTopBound(unsigned short code)
{
    Rect<float> bounds;
    int glyphIndex = pFont->GetGlyphIndex(code);
    if (glyphIndex != -1) {
        pFont->GetGlyphBounds(glyphIndex, &bounds);
        return (unsigned short)-bounds.Coords[1];
    }
    return 0;
}
}
}
}   // namespace f4m_142313810
