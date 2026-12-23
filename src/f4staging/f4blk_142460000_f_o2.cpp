// src/f4staging/f4blk_142460000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14246f020
namespace f4m_14246f020 {
// src: PC_PDB_2019 0x14246f020
namespace Scaleform { namespace Render {
class Font;
class FontCacheHandle {
public:
    void* previous;
    void* next;
    void* manager;
    Font* pFont;
};
class GlyphCache;
struct PrimitiveFill { void* vtable; unsigned references; };
struct TmpTextMeshEntry {
    unsigned short type, textureId;
    unsigned index;
    unsigned long color;
    PrimitiveFill* fill;
    Font* font;
    unsigned short glyph, flags;
    float fontSize, x, y;
};
struct EntryPages { void* heap; size_t size, pageCount, capacity; TmpTextMeshEntry** pages; };
struct TmpTextStorage { void* linearHeap[5]; EntryPages entries; };
class TextMeshProvider {
public:
    void* base[3];
    GlyphCache* pCache;
    void addVectorGlyph(TmpTextStorage&,unsigned long,FontCacheHandle*,unsigned short,unsigned short,float,float,float);
};
}}
using namespace Scaleform::Render;
PrimitiveFill* FUN_142434db0(GlyphCache*,unsigned,unsigned);
void FUN_14210ebf0(Font*);
void FUN_14246f130(EntryPages*,size_t);
void TextMeshProvider::addVectorGlyph(TmpTextStorage& storage,unsigned long color,FontCacheHandle* font,
    unsigned short glyphIndex,unsigned short flags,float fontSize,float x,float y) {
    GlyphCache* cache = pCache;
    TmpTextMeshEntry e;
    e.type = 8;
    e.textureId = 0;
    e.index = static_cast<unsigned>(storage.entries.size);
    e.color = color;
    e.fill = FUN_142434db0(cache,e.type,0);
    ++e.fill->references;
    FUN_14210ebf0(font->pFont);
    e.font = font->pFont;
    e.glyph = glyphIndex;
    e.flags = flags;
    e.fontSize = fontSize;
    e.x = x;
    e.y = y;
    EntryPages& entries = storage.entries;
    size_t page = entries.size >> 6;
    if (page >= entries.pageCount) FUN_14246f130(&entries,page);
    memcpy(&entries.pages[page][entries.size & 63],&e,sizeof(e));
    ++entries.size;
}
}   // namespace f4m_14246f020

// @f4 0x14246f130
namespace f4m_14246f130 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_14246f130 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_14246f130(HashTbl_14246f130* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x20);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0xc00);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_14246f130

// @f4 0x14246f1d0
namespace f4m_14246f1d0 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_14246f1d0 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_14246f1d0(HashTbl_14246f1d0* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x20);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x180);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_14246f1d0

// @f4 0x14246f4f0
namespace f4m_14246f4f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::clipGlyphRect
// src: PC_PDB_2019 0x14246f4f0

namespace Scaleform { namespace Render {

template<class T> class Point {
public:
    T x, y;
    Point(T px, T py) : x(px), y(py) {}
};
template<class T> class Size {
public:
    T Width, Height;
    Size(T w, T h) : Width(w), Height(h) {}
};

template<class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, tl.x + sz.Width, tl.y + sz.Height); }
    inline void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }
    inline bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }

    inline bool Intersects(const Rect<T>& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline Rect<T>& Intersect(T left, T top, T right, T bottom)
    {
        Rect<T> r(left, top, right, bottom);
        if (!Intersects(r))
        {
            Clear();
            return *this;
        }
        x1 = (x1 > r.x1) ? x1 : r.x1;
        x2 = (x2 > r.x2) ? r.x2 : x2;
        y1 = (y1 > r.y1) ? y1 : r.y1;
        y2 = (y2 > r.y2) ? r.y2 : y2;
        return *this;
    }
    inline Rect<T>& Intersect(const Rect<T>& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }

    inline const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline bool operator!=(const Rect<T>& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};
typedef Rect<float> RectF;

class TextMeshProvider {
public:
    enum { BF_Clip = 8 };
private:
    char pad0[0x20];
    unsigned Flags;
    char pad1[0xb0 - 0x24];
    RectF ClipBox;
    char pad2[0xf0 - 0xc0];

    bool clipGlyphRect(RectF& chr, RectF& tex) const;
};

bool TextMeshProvider::clipGlyphRect(RectF& chr, RectF& tex) const
{
    if (Flags & BF_Clip)
    {
        RectF clippedChr = chr;
        clippedChr.Intersect(ClipBox);
        if (clippedChr.IsEmpty())
        {
            chr = ClipBox;
            chr.x2 = chr.x1; chr.y2 = chr.y1;
            tex.x2 = tex.x1; tex.y2 = tex.y1;
            return false;
        }

        if (clippedChr != chr)
        {
            RectF clippedTex = tex;

            if (chr.x1 != clippedChr.x1)
                clippedTex.x1 = tex.x1 + (clippedChr.x1 - chr.x1) * tex.Width() / chr.Width();

            if (chr.y1 != clippedChr.y1)
                clippedTex.y1 = tex.y1 + (clippedChr.y1 - chr.y1) * tex.Height() / chr.Height();

            if (chr.x2 != clippedChr.x2)
                clippedTex.x2 = tex.x2 - (chr.x2 - clippedChr.x2) * tex.Width() / chr.Width();

            if (chr.y2 != clippedChr.y2)
                clippedTex.y2 = tex.y2 - (chr.y2 - clippedChr.y2) * tex.Height() / chr.Height();

            chr = clippedChr;
            tex = clippedTex;
        }
    }
    return true;
}

}}
}   // namespace f4m_14246f4f0

// @f4 0x14246fa90
namespace f4m_14246fa90 {
// FUN_14246fa90: looks up a slot in a hash table.
// rcx = table with size at +8, capacity at +0x10, data at +0x20.
// Computes index = size >> 6, reserves if needed, returns slot address.
// src: reasoned from the hash table lookup pattern (shift, mask, stride).

struct LumHashSlot {
    uint8_t data[0x30];
};

struct LumHashTable {
    uint8_t pad[8];
    uint64_t size;
    uint64_t capacity;
    uint8_t pad2[8];
    LumHashSlot** slots;
};

void* FUN_14246f130(LumHashTable* table, uint64_t index);

void* FUN_14246fa90(LumHashTable* table)
{
    uint64_t index = table->size >> 6;
    if (index >= table->capacity) {
        FUN_14246f130(table, index);
    }
    uint64_t mask = table->size & 0x3f;
    LumHashSlot** slots = table->slots;
    return (char*)slots[index] + mask * 3 * 16;
}
}   // namespace f4m_14246fa90

// @f4 0x14246fae0
namespace f4m_14246fae0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_14246f1d0(Object* object, uint64_t blockIndex);

Element* FUN_14246fae0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_14246f1d0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14246fae0
