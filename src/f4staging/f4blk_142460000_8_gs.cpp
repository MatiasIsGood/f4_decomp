// src/f4staging/f4blk_142460000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424686a0
namespace f4m_1424686a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Font.cpp, Font::calcLowerUpperTop
// src: PC_PDB_2019 0x1424686a0

extern const unsigned char DAT_142eea0d8[10];
extern const unsigned char DAT_142eea0e4[6];
extern const char DAT_142c4bb83[];
extern const char DAT_142eea0f0[];
extern const char DAT_142eea0f8[];
extern const char DAT_14302b3a0[];

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};

template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
};
typedef Rect<float> RectF;

class GlyphCache;
}}
extern "C" void FUN_1424354c0(Scaleform::Render::GlyphCache* self, const char* fmt, ...);
namespace Scaleform { namespace Render {


class Font
{
public:
    enum FontFlags
    {
        FF_Italic = 0x0001,
        FF_Bold   = 0x0002
    };

    virtual ~Font();
    virtual const char* GetName() const = 0;
    virtual int GetGlyphIndex(UInt16 code) = 0;
    virtual float v03();
    virtual float v04();
    virtual float v05();
    virtual float v06();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;

    bool IsItalic() const { return (Flags & FF_Italic) != 0; }
    bool IsBold() const   { return (Flags & FF_Bold) != 0; }

    void calcLowerUpperTop(GlyphCache* log);

protected:
    UInt16 calcTopBound(UInt16 code);

    unsigned RefCount;
    unsigned pad0;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    SInt16 LowerCaseTop;
    SInt16 UpperCaseTop;
};

void Font::calcLowerUpperTop(GlyphCache* log)
{
    SInt16 lowerCaseTop = 0;
    SInt16 upperCaseTop = 0;
    if (LowerCaseTop == 0 && UpperCaseTop == 0)
    {
        UByte upperCaseCandidates[10];
        UByte lowerCaseCandidates[6];
        memcpy(upperCaseCandidates, DAT_142eea0d8, sizeof(upperCaseCandidates));
        memcpy(lowerCaseCandidates, DAT_142eea0e4, sizeof(lowerCaseCandidates));

        const UByte* p;
        for (p = upperCaseCandidates; *p; ++p)
        {
            upperCaseTop = calcTopBound(*p);
            if (upperCaseTop)
                break;
        }

        if (upperCaseTop)
        {
            for (p = lowerCaseCandidates; *p; ++p)
            {
                RectF bounds;
                int idx = GetGlyphIndex(*p);
                if (idx != -1)
                {
                    GetGlyphBounds(idx, &bounds);
                    lowerCaseTop = UInt16(-bounds.y1);
                }
                else
                    lowerCaseTop = 0;
                if (lowerCaseTop)
                    break;
            }
        }
    }
    if (lowerCaseTop && upperCaseTop)
    {
        LowerCaseTop = lowerCaseTop;
        UpperCaseTop = upperCaseTop;
    }
    else
    {
        if (log)
            FUN_1424354c0(log, DAT_14302b3a0,
                            GetName(),
                            IsBold() ? DAT_142eea0f8 : DAT_142c4bb83,
                            IsItalic() ? DAT_142eea0f0 : DAT_142c4bb83);
        LowerCaseTop = -1;
        UpperCaseTop = -1;
    }
}

}}
}   // namespace f4m_1424686a0

// @f4 0x142468830
namespace f4m_142468830 {
// Scaleform::Render::Font::calcTopBound: the height of a glyph above the baseline (the negated top of its bounds),
// 0 for a character the font does not have.
// src: symbol map (?calcTopBound@Font@Render@Scaleform@@IEAAGG@Z)

namespace Scaleform
{
namespace Render
{
    // A glyph's bounds (left, top, right, bottom), kept as one aligned array.
    class __declspec(align(16)) GlyphBounds142468830
    {
    public:
        GlyphBounds142468830() { v[0] = 0; v[1] = 0; v[2] = 0; v[3] = 0; }

        float v[4];
    };


    class Font
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual int GetGlyphIndex(unsigned short code);
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual GlyphBounds142468830& GetGlyphBounds(unsigned glyphIndex, GlyphBounds142468830* prect);

    protected:
        unsigned short calcTopBound(unsigned short code);
    };

    unsigned short Font::calcTopBound(unsigned short code)
    {
        GlyphBounds142468830 bounds;
        int glyphIndex = GetGlyphIndex(code);
        if (glyphIndex != -1)
        {
            GetGlyphBounds(glyphIndex, &bounds);
            return (unsigned short)(unsigned)(-bounds.v[1]);
        }
        return 0;
    }
}
}
}   // namespace f4m_142468830

// @f4 0x142468900
namespace f4m_142468900 {
namespace Scaleform {
namespace Alg {

struct TmpTextMeshEntry_142468900 {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template <class T, int PageSh>
struct ArrayPaged_142468900 {
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    T** Pages;

    T& operator[](size_t i) {
        return Pages[i >> PageShift][i & PageMask];
    }
};

struct CmpEntries_142468900 {
    bool operator()(const TmpTextMeshEntry_142468900& a, const TmpTextMeshEntry_142468900& b) const {
        if (a.unk00 != b.unk00) return a.unk00 < b.unk00;
        if (a.unk10 != b.unk10) return a.unk10 < b.unk10;
        return a.unk04 < b.unk04;
    }
};

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x142468900
void QuickSortSliced_142468900(
    ArrayPaged_142468900<TmpTextMeshEntry_142468900, 6>& arr,
    size_t start,
    size_t end,
    CmpEntries_142468900 less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_142468900
