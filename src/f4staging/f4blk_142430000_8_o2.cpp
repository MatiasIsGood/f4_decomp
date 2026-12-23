// src/f4staging/f4blk_142430000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142438df0
namespace f4m_142438df0 {
void FUN_142936d44(uint64_t, uint64_t, uint64_t);

void FUN_142438df0(uint64_t argument1,int64_t argument2,int64_t argument3,uint32_t argument4,uint32_t argument5,
                  int argument6,uint32_t argument7,uint32_t argument8)

{
  uint32_t value1;
  
  value1 = 0;
  if (argument8 != 0) {
    do {
      FUN_142936d44((uint64_t)((uint64_t)(value1 + argument6) * *(int64_t *)(argument2 + 8) +
                          (uint64_t)argument5 + *(int64_t *)(argument2 + 0x18)),(uint64_t)(argument3),(uint64_t)(argument7));
      value1 = value1 + 1;
      argument3 = argument3 + (uint64_t)argument4;
    } while (value1 < argument8);
  }
  return;
}
}   // namespace f4m_142438df0

// @f4 0x142438e90
namespace f4m_142438e90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::createShadowFromRaster
// src: PC_PDB_2019 0x142438e90

extern "C" float ceilf(float);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;
typedef short SInt16;

template<class T> class ArrayLH_POD
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;

    void FUN_1421d9b20(UPInt newSize);

    UPInt GetSize() const { return Size; }
    void Resize(UPInt newSize) { FUN_1421d9b20(newSize); }
    T& operator[](UPInt index) { return Data[index]; }
    const T& operator[](UPInt index) const { return Data[index]; }
    const ArrayLH_POD& operator=(const ArrayLH_POD& a)
    {
        Resize(a.GetSize());
        for (UPInt i = 0; i < Size; i++)
            *(Data + i) = a[i];
        return *this;
    }
};

namespace Render {

struct GlyphParam
{
    void*          pFont;
    unsigned short GlyphIndex;
    unsigned short FontSize;
    unsigned short Flags;
    unsigned short BlurX;
    unsigned short BlurY;
    unsigned short BlurStrength;

    enum { KnockOut = 0x0020 };

    float GetFontSize()     const { return float(FontSize) / 16.0f; }
    bool  IsKnockOut()      const { return (Flags & KnockOut) != 0; }
    float GetBlurX()        const { return float(BlurX) / 16.0f; }
    float GetBlurY()        const { return float(BlurY) / 16.0f; }
    float GetBlurStrength() const { return float(BlurStrength) / 16.0f; }
};

struct Point16 { SInt16 x, y; };

struct GlyphNode
{
    GlyphParam Param;
    void*      pSlot;
    GlyphNode* pNext;
    GlyphNode* pNex2;
    unsigned short mRect[4];
    Point16    Origin;
    float      Scale;
};

struct GlyphRaster
{
    void*                 vtbl;
    int                   RefCount;
    ArrayLH_POD<UByte>    Raster;
    unsigned              Width;
    unsigned              Height;
    int                   OriginX;
    int                   OriginY;
    unsigned              HintedSize;
};

struct GlyphRunData
{
    char  Head[224];
    float HeightRatio;
};

struct TextNotifier;

class TextMeshProvider
{
public:
    void FUN_142469d60(TextNotifier* n);
    void AddNotifier(TextNotifier* n) { FUN_142469d60(n); }
};

struct GlyphQueue
{
    GlyphNode*    FUN_1424735d0(const GlyphParam& gp, unsigned w, unsigned h);
    TextNotifier* FUN_142473f90(GlyphNode* node, TextMeshProvider* tm);
    GlyphNode*    AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h) { return FUN_1424735d0(gp, w, h); }
    TextNotifier* CreateNotifier(GlyphNode* node, TextMeshProvider* tm) { return FUN_142473f90(node, tm); }
};

enum ResizeImageType { ResizeNone, ResizeRgbToRgb, ResizeRgbaToRgba, ResizeRgbToRgba, ResizeGray };
void ResizeImageBilinear(UByte* pdest, int dw, int dh, int dpitch,
                         const UByte* psrc, int sw, int sh, int spitch, ResizeImageType type);

class GlyphCache
{
public:
    enum RasResult { Res_Success, Res_CacheFull = 5 };

    char     Head0[0x84];
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    char     Head1[0x94 - 0x8c];
    float    ShadowQuality;
    char     Head2[0x1098 - 0x98];
    GlyphQueue Queue;
    char     Head3[0x13b0 - 0x1098 - sizeof(GlyphQueue)];
    int      Result;
    char     Head4[0x1aa8 - 0x13b4];
    ArrayLH_POD<UByte> RasterData;
    ArrayLH_POD<UByte> RasterDataSrc;
    ArrayLH_POD<UByte> KnockOutCopy;
    unsigned RasterPitch;
    char     Head5[0x1c90 - 0x1af4];
    unsigned RasterizationCount;
    bool     RasterCacheWarning;

    void LogWarning(const char* msg);
    void FUN_1424354c0(const char* msg);
    void recursiveBlur(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void strengthenImage(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool updateTextureGlyph(const GlyphNode* node);
    void FUN_14243a4f0(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float rx, float ry);
    void FUN_14243a790(UByte* img, unsigned imgPitch, unsigned x, unsigned y, unsigned w, unsigned h, float ratio, int bias);
    bool FUN_14243a950(const GlyphNode* node);

    void cacheFullWarning()
    {
        if (RasterCacheWarning)
        {
            FUN_1424354c0("Warning: Increase raster glyph cache capacity - see GlyphCacheParams");
            RasterCacheWarning = false;
        }
    }
    GlyphNode* allocateGlyph(TextMeshProvider* tm, const GlyphParam& gp, unsigned w, unsigned h)
    {
        GlyphNode* node = Queue.AllocateGlyph(gp, w, h);
        if (node)
        {
            tm->AddNotifier(Queue.CreateNotifier(node, tm));
        }
        return node;
    }
    void knockOut(UByte* raster)
    {
        const UByte* src = &KnockOutCopy[0];
        UByte* dst = raster;

        for (UPInt i = 0; i < KnockOutCopy.GetSize(); ++i)
        {
            unsigned s = 255 - *src++;
            unsigned d = *dst;
            *dst++ = UByte((s * d + 255) >> 8);
        }
    }

    GlyphNode* createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras);
};

GlyphNode* GlyphCache::createShadowFromRaster(GlyphRunData& data, TextMeshProvider* tm, const GlyphParam& gp, float screenSize, const GlyphRaster* ras)
{
    float k = gp.GetFontSize() / screenSize;
    float blurX = gp.GetBlurX() * k * data.HeightRatio;
    float blurY = gp.GetBlurY() * k * data.HeightRatio;

    float maxH = float(MaxSlotHeight) * ShadowQuality - float(2*SlotPadding);

    float rasterScale = 1;
    float h = float(ras->Height + 2*blurY);

    if (h >= maxH)
    {
        k = maxH / h;
        blurX *= k;
        blurY *= k;
        rasterScale = k;
    }

    int intBlurX = int(ceilf(blurX));
    int intBlurY = int(ceilf(blurY));

    int padX = SlotPadding + intBlurX;
    int padY = SlotPadding + intBlurY;

    unsigned imgW = ras->Width  + 2*padX + 1;
    unsigned imgH = ras->Height + 2*padY + 1;

    unsigned imgWs = unsigned(ceilf(float(imgW) * rasterScale));
    unsigned imgHs = unsigned(ceilf(float(imgH) * rasterScale));

    if (imgHs > MaxSlotHeight)
        imgHs = MaxSlotHeight;

    GlyphNode* node = allocateGlyph(tm, gp, imgWs, imgHs);
    if (node == 0)
    {
        Result = Res_CacheFull;
        cacheFullWarning();
        return 0;
    }

    node->Origin.x = SInt16(float(-ras->OriginX*16 - padX*16) * imgWs / imgW);
    node->Origin.y = SInt16(float(-ras->OriginY*16 - padY*16) * imgHs / imgH);
    node->Scale = (float(imgH) / float(imgHs) + float(imgW) / float(imgWs)) / 2;

    RasterDataSrc.Resize(imgW * imgH);

    RasterData.Resize(imgWs * imgHs);
    RasterPitch = imgWs;

    memset(&RasterDataSrc[0], 0, imgW * imgH);

    if (imgW > 1 && imgH > 1)
    {
        unsigned y;
        for (y = 0; y < ras->Height && y+padY < imgH; ++y)
        {
            memcpy(&RasterDataSrc[(y+padY)*imgW + padX], &ras->Raster[y*ras->Width], ras->Width);
        }

        int bias = 0;
        int imgX = 0;
        int imgY = 0;
        if (gp.IsKnockOut())
            KnockOutCopy = RasterDataSrc;

        if (blurX > 0 || blurY > 0)
        {
            FUN_14243a4f0(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH, blurX, blurY);
            bias = 8;
        }

        FUN_14243a790(&RasterDataSrc[0], imgW, imgX, imgY, imgW, imgH,
                      gp.GetBlurStrength(), (gp.GetBlurStrength() <= 1) ? 0 : bias);

        if (gp.IsKnockOut())
            knockOut(&RasterDataSrc[0]);
    }

    if (imgH == imgHs && imgW == imgWs)
    {
        RasterData = RasterDataSrc;
    }
    else
    {
        memset(&RasterData[0], 0, imgWs * imgHs);
        ResizeImageBilinear(&RasterData[0], imgWs, imgHs, imgWs,
                            &RasterDataSrc[0], imgW, imgH, imgW,
                            ResizeGray);
    }

    FUN_14243a950(node);
    ++RasterizationCount;
    return node;
}

}}
}   // namespace f4m_142438e90
