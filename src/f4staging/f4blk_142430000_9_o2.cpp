// src/f4staging/f4blk_142430000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142439520
namespace f4m_142439520 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142439520(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = DAT_146577eb0;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x1fc0);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_142439520

// @f4 0x142439560
namespace f4m_142439560 {
extern "C" void* DAT_146577eb0;

extern "C" void FUN_142439560(void* self)
{
    void* node = *static_cast<void**>(self);
    if (node != nullptr) {
        do {
            void* obj = DAT_146577eb0;
            void* next = *reinterpret_cast<void**>(static_cast<uint8_t*>(node) + 0x3398);
            void** vtable = *static_cast<void***>(obj);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[0x60 / 8]);
            fn(obj, node);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace f4m_142439560

// @f4 0x1424395a0
namespace f4m_1424395a0 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_1424395a0(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = DAT_146577eb0;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_1424395a0

// @f4 0x142439850
namespace f4m_142439850 {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD
{
};

template<class T, class Allocator, class SizePolicy>
class ArrayData
{
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {

class FontCacheHandle;
struct GlyphSlot;
struct TextNotifier;

struct GlyphParam
{
    FontCacheHandle* pFont;
    UInt16 GlyphIndex;
    UInt16 FontSize;
    UInt16 Flags;
    UInt16 BlurX;
    UInt16 BlurY;
    UInt16 BlurStrength;
};

struct GlyphRect
{
    SInt16 x, y, w, h;
};

template<class T>
struct Point
{
    T x, y;
};

struct GlyphNode
{
    GlyphParam Param;
    GlyphSlot* pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    GlyphRect mRect;
    Point<SInt16> Origin;
    float Scale;
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
};

struct GlyphRaster
{
    void* pVTable;
    int RefCount;
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> Raster;
    unsigned Width;
    unsigned Height;
    int OriginX;
    int OriginY;
};

struct GlyphRunData
{
    char Pad0[0xe8];
    const ShapeDataInterface* pShape;
    const GlyphRaster* pRaster;
    char Pad1[0x08];
};

class TextMeshProvider
{
public:
    void AddNotifier(TextNotifier* notifier);
};

class GlyphQueue
{
public:
    GlyphNode* AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm);

    char Pad[0x148];
};

class GlyphCache
{
public:
    enum RasResult
    {
        Res_Success,
        Res_NoTextures,
        Res_ShapeIsEmpty,
        Res_ShapeIsTooBig,
        Res_ShapeTooComplex,
        Res_CacheFull
    };

    void FUN_1424354c0(const char* fmt, ...);

private:
    bool updateTextureGlyph(const GlyphNode* node);
    GlyphNode* getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp);

public:

    char Pad0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char Pad1[0x1098 - 0x8c];
    GlyphQueue Queue;
    char Pad2[0x13b0 - 0x11e0];
    RasResult Result;
    char Pad3[0x1aa8 - 0x13b4];
    ArrayData<UByte, AllocatorLH_POD<UByte, 2>, ArrayDefaultPolicy> RasterData;
    char Pad4[0x1af0 - 0x1ac0];
    unsigned RasterPitch;
    char Pad5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool RasterCacheWarning;
    bool RasterTooBigWarning;
};

// src: PC_PDB_2019 0x142439850
GlyphNode* GlyphCache::getPrerasterizedGlyph(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp)
{
    const GlyphRaster* ras = data.pRaster;
    if (ras->Height + SlotPadding * 2 >= MaxSlotHeight && !data.pShape->IsEmpty())
    {
        Result = Res_ShapeIsTooBig;
        return 0;
    }

    unsigned pad = SlotPadding;
    int x0 = -int(ras->OriginX + pad);
    int y0 = -int(ras->OriginY + pad);
    int x1 = int(ras->Width) - ras->OriginX + pad;
    int y1 = int(ras->Height) - ras->OriginY + pad;
    unsigned w = x1 - x0 + 1;
    unsigned h = y1 - y0 + 1;

    if (h > MaxSlotHeight)
    {
        h = MaxSlotHeight;
        if (RasterTooBigWarning)
        {
            FUN_1424354c0("Warning: Raster glyph is too big - increase GlyphCacheParams.MaxSlotHeight");
            RasterTooBigWarning = false;
        }
    }

    GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
    if (node)
    {
        tm->AddNotifier(Queue.CreateNotifier(node, tm));
        node->Origin.x = SInt16(x0 << 4);
        node->Origin.y = SInt16(y0 << 4);
        node->Scale = 1.0f;

        RasterData.Resize(w * h);
        RasterPitch = w;
        memset(&RasterData.Data[0], 0, w * h);

        unsigned i;
        for (i = 0; i < ras->Height && i + pad < h; ++i)
        {
            memcpy(&RasterData.Data[(i + pad) * RasterPitch + pad],
                   &ras->Raster.Data[ras->Width * i], ras->Width);
        }
        updateTextureGlyph(node);
        ++RasterizationCount;
        return node;
    }

    Result = Res_CacheFull;
    if (RasterCacheWarning)
    {
        FUN_1424354c0("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
        RasterCacheWarning = false;
    }
    return 0;
}

}
}
}   // namespace f4m_142439850
