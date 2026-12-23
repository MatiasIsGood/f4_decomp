// src/f4staging/f4blk_142300000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14230abd0
namespace f4m_14230abd0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        // src: Scaleform SDK (RectData<T>: the four edges)
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        // src: Scaleform SDK (Rect<T>)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() {}
            explicit Rect(T val) { SetRect(val, val, val, val); }

            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            void SetRectWH(T x, T y, T w, T h)
            {
                this->x1 = x;
                this->y1 = y;
                this->x2 = x + w;
                this->y2 = y + h;
            }
            void SetWidth(T w) { this->x2 = this->x1 + w; }
            void SetHeight(T h) { this->y2 = this->y1 + h; }
            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            bool IsNormal() const { return this->x2 >= this->x1 && this->y2 >= this->y1; }
        };

        // src: Scaleform SDK (Render::Font; only the virtuals used here)
        class Font
        {
        public:
            virtual ~Font();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual float GetGlyphWidth(unsigned glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned glyphIndex, Rect<float>* prect) const = 0;
        };
    }

    namespace GFx
    {
        // src: Scaleform SDK (ShapeDataBase)
        class ShapeDataBase
        {
        public:
            void ComputeBound(Render::Rect<float>* pbound) const;
        };

        // src: Scaleform SDK (FontData; only the parts used here)
        class FontData : public Render::Font
        {
        public:
            // src: Scaleform SDK (FontData::AdvanceEntry: advance plus the glyph box in twips)
            struct AdvanceEntry
            {
                float Advance;           // 00
                short Left;              // 04
                short Top;               // 06
                unsigned short Width;    // 08
                unsigned short Height;   // 0a
            };

            virtual float GetGlyphWidth(unsigned glyphIndex) const;
            virtual float GetGlyphHeight(unsigned glyphIndex) const;
            virtual Render::Rect<float>& GetGlyphBounds(unsigned glyphIndex, Render::Rect<float>* prect) const;

            char pad08[0x48 - 0x08];
            ShapeDataBase** pGlyphs;             // 48 ArrayLH<Ptr<ShapeDataBase>> data
            UPInt GlyphsSize;                    // 50
            char pad58[0x68 - 0x58];
            AdvanceEntry* pAdvanceTable;         // 68 ArrayLH<AdvanceEntry> data
            UPInt AdvanceTableSize;              // 70
        };
    }
}

using namespace Scaleform;

// Twips per pixel (20.0f).
extern const float DAT_142c5b754;

// src: PC_PDB_2019 0x14230abd0 (Scaleform/GFx/GFx_FontResource.cpp)
// The glyph's bounds: from the advance table when present (in twips), else from its shape.
Render::Rect<float>& GFx::FontData::GetGlyphBounds(unsigned glyphIndex, Render::Rect<float>* prect) const
{
    if ((glyphIndex & 0xFFFF) == 0xFFFF)
    {
        prect->x1 = prect->y1 = 0;
        prect->SetWidth(GetGlyphWidth(glyphIndex));
        prect->SetHeight(GetGlyphHeight(glyphIndex));
    }
    else if (glyphIndex < AdvanceTableSize)
    {
        const float fTwips = DAT_142c5b754;
        const AdvanceEntry& e = pAdvanceTable[glyphIndex];
        float w = float(e.Width) / fTwips;
        if (w == 0)
            w = e.Advance;
        float h = float(e.Height) / fTwips;
        prect->x1 = float(e.Left) / fTwips;
        prect->y1 = float(e.Top) / fTwips;
        prect->SetWidth(w);
        prect->SetHeight(h);
    }
    else
    {
        prect->SetRectWH(0, 0, 0, 0);
        if (glyphIndex < GlyphsSize)
        {
            ShapeDataBase* pshape = pGlyphs[glyphIndex];
            if (pshape)
            {
                // The game zeroes the 16-byte bounds with one aligned SSE store.
                __declspec(align(16)) Render::Rect<float> bounds;
                _mm_store_ps(&bounds.x1, _mm_setzero_ps());
                pshape->ComputeBound(&bounds);
                if (bounds.IsNormal())
                    prect->SetRectWH(bounds.x1, bounds.y1, bounds.Width(), bounds.Height());
            }
        }
    }
    return *prect;
}
}   // namespace f4m_14230abd0
