// src/f4staging/f4blk_142920000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1429200c0
namespace f4m_1429200c0 {
namespace Umbra
{
class BlockRasterBuffer
{
 public:
    int getWidth() const
    {
        return m_x1 - m_x0;
    }

    unsigned int* getBlockPtr(int bx, int by) const
    {
        return &m_data[getWidth() * (by - m_y0) - m_x0 + bx];
    }

    unsigned char m_x0;
    unsigned char m_y0;
    unsigned char m_x1;
    unsigned char m_y1;
    unsigned int* m_data;
};

class RasterOps
{
 public:
    static void blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src);
};

// src: PDB 1.10.155 0x1429200c0 (Umbra::RasterOps::blit)
void RasterOps::blit(BlockRasterBuffer& dst, const BlockRasterBuffer& src)
{
    int y1 = src.m_y1;
    int y0 = src.m_y0;
    int x0 = src.m_x0;
    int x1 = src.m_x1;
    const unsigned int* s = src.m_data;
    for (int y = y0; y < y1; y++)
    {
        unsigned int* d = dst.getBlockPtr(x0, y);
        int n = x1 - x0;
        do
        {
            *d++ = *s++;
        } while (--n);
    }
}
}
}   // namespace f4m_1429200c0

// @f4 0x142920150
namespace f4m_142920150 {
// src: PDB 1.10.155 0x142920150

namespace Umbra
{
    class BlockRasterBuffer
    {
    public:
        unsigned char minX;
        unsigned char minY;
        unsigned char maxX;
        unsigned char maxY;
        unsigned int* pBits;
    };

    class RasterOps
    {
    public:
        static bool blitOr(BlockRasterBuffer& arDest, const BlockRasterBuffer& arSrc);
    };
}

bool Umbra::RasterOps::blitOr(Umbra::BlockRasterBuffer& arDest, const Umbra::BlockRasterBuffer& arSrc)
{
    unsigned int uiChanged = 0;
    const int iMaxY = (int)arSrc.maxY;
    const int iMinX = (int)arSrc.minX;
    const int iMaxX = (int)arSrc.maxX;
    const unsigned int* pSrc = arSrc.pBits;

    for (int iY = (int)arSrc.minY; iY < iMaxY; ++iY)
    {
        int iCount = iMaxX - iMinX;
        const int iPitch = (int)arDest.maxX - (int)arDest.minX;
        const int iOffset = iPitch * (iY - (int)arDest.minY) - (int)arDest.minX + iMinX;
        unsigned int* pDest = arDest.pBits + iOffset;

        do
        {
            const unsigned int& rSrc = *pSrc++;
            uiChanged |= (rSrc | *pDest) ^ *pDest;
            *pDest = rSrc | *pDest;
            pDest += 1;
        }
        while (--iCount != 0);
    }

    return uiChanged != 0;
}
}   // namespace f4m_142920150

// @f4 0x1429202a0
namespace f4m_1429202a0 {
// Clears the bits in [first, last) of a packed bit array.
void FUN_1429202a0(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
}   // namespace f4m_1429202a0

// @f4 0x1429203b0
namespace f4m_1429203b0 {
struct ProjectedQuad
{
    __m128 x;
    __m128 y;
    __m128 w;
    __m128 clipOffset;
};

struct ClipPlane
{
    __m128 x;
    __m128 y;
    __m128 w;
};

struct RasterEdges
{
    __m128 minimumBounds;
    __m128 maximumBounds;
    __m128 constant;
    __m128 xCoefficient;
    __m128 yCoefficient;
};

extern "C"
{
    extern const __m128i DAT_142c49190;
    extern const __m128 DAT_146733800;
    extern const __m128 DAT_1467337d0;
    extern const __m128 DAT_146733810;
    extern const __m128 DAT_1467337c0;
}

void FUN_1429203b0(RasterEdges* __restrict edges, const ProjectedQuad& quad, const ClipPlane& plane)   // output edges do not alias the inputs or the constants
{

    const __m128 clipOffset = quad.clipOffset;
    __m128 x = quad.x;
    __m128 y = quad.y;
    __m128 w = quad.w;
    const int nextVertex = _MM_SHUFFLE(0, 3, 2, 1);
    __m128 nextX = _mm_shuffle_ps(x, x, nextVertex);
    __m128 nextY = _mm_shuffle_ps(y, y, nextVertex);
    __m128 nextW = _mm_shuffle_ps(w, w, nextVertex);

    const __m128 distance = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(plane.y, y), _mm_mul_ps(plane.w, w)),
        _mm_mul_ps(plane.x, x));
    const __m128 mask = _mm_cmpgt_ps(distance, _mm_setzero_ps());
    const __m128 xOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(0, 0, 0, 0)), mask);
    const __m128 yOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(1, 1, 1, 1)), mask);
    const __m128 wOffset = _mm_and_ps(_mm_shuffle_ps(clipOffset, clipOffset, _MM_SHUFFLE(3, 3, 3, 3)), mask);

    x = _mm_add_ps(x, xOffset);
    w = _mm_add_ps(w, wOffset);
    nextW = _mm_add_ps(nextW, wOffset);
    nextX = _mm_add_ps(nextX, xOffset);
    y = _mm_add_ps(y, yOffset);
    nextY = _mm_add_ps(nextY, yOffset);

    __m128 constant = _mm_sub_ps(_mm_mul_ps(nextY, x), _mm_mul_ps(nextX, y));
    const __m128 edgeX = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(nextW, y), _mm_mul_ps(nextY, w)), DAT_146733800);
    const __m128 edgeY = _mm_mul_ps(_mm_sub_ps(_mm_mul_ps(nextX, w), _mm_mul_ps(nextW, x)), DAT_146733800);
    const __m128 signMask = _mm_castsi128_ps(_mm_load_si128(&DAT_142c49190));
    edges->xCoefficient = edgeX;
    edges->yCoefficient = edgeY;

    const __m128 absoluteY = _mm_andnot_ps(signMask, edgeY);
    const __m128 absoluteX = _mm_andnot_ps(signMask, edgeX);
    const __m128 bias = _mm_max_ps(_mm_add_ps(absoluteY, absoluteX), DAT_146733810);
    const __m128 scaledX = _mm_mul_ps(edgeX, DAT_1467337d0);
    constant = _mm_add_ps(constant, scaledX);
    constant = _mm_add_ps(constant, _mm_mul_ps(edgeY, DAT_1467337d0));
    edges->constant = _mm_add_ps(constant, _mm_mul_ps(bias, DAT_1467337c0));
}
}   // namespace f4m_1429203b0

// @f4 0x142920550
namespace f4m_142920550 {
namespace Umbra
{
// src: Umbra symbols for the type and reasoned field names from the block bounds and storage.
class BlockRasterBuffer
{
public:
    uint8_t minX;
    uint8_t minY;
    uint8_t maxX;
    uint8_t maxY;
    uint32_t* blocks;
};
}

// src: reasoned name CopyRasterWithPadding, which copies blocks and clears the border.
void FUN_142920550(Umbra::BlockRasterBuffer& destination, const Umbra::BlockRasterBuffer& source)
{
    // src: reasoned name for the bounds used in the block calculations.
    struct Bounds
    {
        int minX;
        int minY;
        int maxX;
        int maxY;

    };
    const Bounds destinationBounds = {
        destination.minX, destination.minY, destination.maxX, destination.maxY
    };
    const Bounds sourceBounds = { source.minX, source.minY, source.maxX, source.maxY };

    const int sourceWidth = sourceBounds.maxX - sourceBounds.minX;
    const int sourceHeight = sourceBounds.maxY - sourceBounds.minY;
    const int destinationHeight = destinationBounds.maxY - destinationBounds.minY;
    const int rowOffset = sourceBounds.minY - destinationBounds.minY;
    const int destinationWidth = destinationBounds.maxX - destinationBounds.minX;

    // Q14: Keep the block offsets explicit before forming the pointers.
    const int destinationSize = destinationHeight * destinationWidth;
    const int bottomStart = (sourceHeight + rowOffset) * destinationWidth;

    uint32_t* firstBottomBlock = destination.blocks + bottomStart;
    uint32_t* output = destination.blocks + destinationSize - 1;
    while (output >= firstBottomBlock)
        *output-- = 0;

    if (sourceWidth == destinationWidth)
    {
        if (rowOffset == 0 && destination.blocks == source.blocks)
            return;

        int blocksLeft = sourceWidth * sourceHeight;
        const uint32_t* input = source.blocks + blocksLeft - 1;
        while (blocksLeft != 0)
        {
            *output-- = *input--;
            --blocksLeft;
        }
    }
    else
    {
        const int rightPadding = destinationBounds.maxX - sourceBounds.maxX;
        const int leftPadding = sourceBounds.minX - destinationBounds.minX;
        const uint32_t* input = source.blocks + sourceWidth * sourceHeight - 1;
        int rowsLeft = sourceHeight;
        while (rowsLeft != 0)
        {
            --rowsLeft;
            for (int column = 0; column < rightPadding; ++column)
                *output-- = 0;
            for (int column = 0; column < sourceWidth; ++column)
                *output-- = *input--;
            for (int column = 0; column < leftPadding; ++column)
                *output-- = 0;
        }
    }

    uint32_t* firstBlock = destination.blocks;
    while (output >= firstBlock)
        *output-- = 0;
}
}   // namespace f4m_142920550

// @f4 0x1429206f0
namespace f4m_1429206f0 {
// src: reasoned (pool of 16-byte slots; freeSlots is bound in the symbol map)
struct UmbraPoolSlot
{
    __m128 bits;
};

struct UmbraSlotRect
{
    uint8_t bounds[4];  // min x, min y, max x, max y
    UmbraPoolSlot* slots;
    ~UmbraSlotRect() {}
};

struct UmbraSlotPool
{
    void freeSlots(UmbraPoolSlot* slots, int count);
    uint8_t storage[0x8090];
    UmbraPoolSlot* emptySlots;  // 0x8090
};

// src: reasoned (reference-returning min/max as in the Umbra runtime)
template <class T> inline const T& min2(const T& a, const T& b) { return a > b ? b : a; }
template <class T> inline const T& max2(const T& a, const T& b) { return a < b ? b : a; }

extern "C" bool FUN_14291ff20(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag);
UmbraPoolSlot* FUN_14291fdb0(UmbraSlotPool* pool, int count, bool flag) throw();
void FUN_142920550(UmbraSlotRect* rect, const UmbraSlotRect* old);

// src: reasoned (grows a slot rectangle to cover the given bounds)
bool FUN_1429206f0(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag)
{
    if (rect->slots == NULL)
    {
        bool ok = FUN_14291ff20(pool, rect, bounds, flag);
        if ((ok & ok))
        {
            float* slot = (float*)rect->slots;
            int count = ((rect->bounds[3] - rect->bounds[1]) * (rect->bounds[2] - rect->bounds[0]) + 3) >> 2;
            __m128 zero = _mm_setzero_ps();
            while (count--)
            {
                _mm_store_ps(slot, zero);
                slot += 4;
            }
        }
        return ok;
    }

    int oldBounds[4];
    oldBounds[3] = rect->bounds[3];
    oldBounds[2] = rect->bounds[2];
    oldBounds[0] = rect->bounds[0];
    oldBounds[1] = rect->bounds[1];
    const int& b3 = bounds[3];
    const int& b2 = bounds[2];
    const int& b1 = bounds[1];
    const int& b0 = bounds[0];
    int newBounds[4];
    newBounds[0] = min2(oldBounds[0], b0);
    newBounds[1] = min2(oldBounds[1], b1);
    newBounds[2] = max2(oldBounds[2], b2);
    newBounds[3] = max2(oldBounds[3], b3);

    if (newBounds[0] == oldBounds[0] && newBounds[1] == oldBounds[1] &&
        newBounds[2] == oldBounds[2] && newBounds[3] == oldBounds[3])
        return true;

    UmbraSlotRect old = *rect;
    UmbraPoolSlot* oldSlots = old.slots;
    for (int i = 0; i < 4; i++)
        rect->bounds[i] = (uint8_t)newBounds[i];

    if (rect->slots != pool->emptySlots)
    {
        int oldCount = (int)(((oldBounds[3] - oldBounds[1]) * (oldBounds[2] - oldBounds[0]) * sizeof(uint32_t) + 31) / 32);
        int newCount = (int)(((newBounds[3] - newBounds[1]) * (newBounds[2] - newBounds[0]) * sizeof(uint32_t) + 31) / 32);
        if (newCount > oldCount)
        {
            rect->slots = FUN_14291fdb0(pool, newCount, flag);
            if (rect->slots == NULL)
            {
                rect->slots = pool->emptySlots;
                pool->freeSlots(oldSlots, oldCount);
                return false;
            }
        }

        FUN_142920550(rect, &old);
        if (rect->slots != old.slots)
            pool->freeSlots(old.slots, oldCount);
        return true;
    }
    return false;
}
}   // namespace f4m_1429206f0

// @f4 0x142920970
namespace f4m_142920970 {
// src: unnamed fill helper (Q9) — repeats a fixed 16-byte pattern across dst.
extern "C" __m128i DAT_142ea1b10;

extern "C" void FUN_142920970(unsigned char* arg)
{
    unsigned char* dst = *(unsigned char**)(arg + 8);
    __m128 pat = _mm_castsi128_ps(_mm_load_si128(&DAT_142ea1b10));

    int n = ((int)(arg[3] - arg[1]) * (int)(arg[2] - arg[0]) + 3) >> 2;

    while (n--) {
        _mm_store_ps((float*)dst, pat);
        dst += 16;
    }
}
}   // namespace f4m_142920970

// @f4 0x1429209b0
namespace f4m_1429209b0 {
// Target: FUN_1429209b0 (161 bytes)
// Finds the first run of `count` clear bits in a fixed bit array (bit count stored at +0x88).

int FUN_1429209b0(unsigned int* bits, int count)
{
    int pos = 0;
    int run = 0;
    int nWords = *(int*)((char*)bits + 0x88) >> 5;
    for (int i = 0; i < nWords; ++i) {
        unsigned int w = bits[i];
        if (run >= count)
            return pos;
        if (w == 0) {
            run += 32;
        } else if (w == 0xFFFFFFFF) {
            run = 0;
            pos = (i + 1) * 32;
        } else {
            do {
                unsigned long c;
                _BitScanForward(&c, w);
                run += c;
                if (run >= count)
                    return pos;
                w >>= c;
                pos += run;
                run = 0;
                _BitScanForward(&c, ~w);
                w >>= c;
                pos += c;
            } while (w);
            run = (-pos) & 31;
        }
    }
    return -1;
}
}   // namespace f4m_1429209b0

// @f4 0x142920b90
namespace f4m_142920b90 {
extern "C" const __m128 DAT_1467337f0;
typedef struct { unsigned char c0; unsigned char c1; unsigned char c2; unsigned char pad[5]; void* base; } Coord;
typedef struct { Coord* first; Coord* second; char pad[0x10]; __m128 baseVec; __m128 scaleFirst; __m128 scaleSecond; } State;
typedef struct { void* p0; void* p8; __m128 v10; __m128 v20; __m128 v30; __m128 v40; int v50; int v54; int v58; int v5c; int v60; } Result;
// src: reasoned
Result* __restrict FUN_142920b90(State* __restrict self, Result* __restrict out, int base, int x, int y, int z)
{
    int dy = 0;
    __m128 sf = _mm_mul_ps(self->scaleFirst, DAT_1467337f0);
    __m128 ss = _mm_mul_ps(self->scaleSecond, DAT_1467337f0);
    Coord* first = self->first;
    __m128 bf = _mm_cvtepi32_ps(_mm_set1_epi32(base));
    __m128 val = _mm_add_ps(_mm_mul_ps(bf, sf), self->baseVec);
    __m128 xf = _mm_cvtepi32_ps(_mm_set1_epi32(x));
    val = _mm_add_ps(val, _mm_mul_ps(xf, ss));
    out->v30 = sf;
    out->v40 = ss;
    out->v20 = val;
    out->v10 = val;
    Coord* second = self->second;
    dy = y - base;
    int c = (x - first->c1) * (first->c2 - first->c0) - first->c0; out->p0 = (char*)first->base + (long long)(base + c * 2) * 2;
    int s0 = second->c0;
    c = (x - second->c1) * (second->c2 - s0) - s0; out->p8 = (char*)second->base + (long long)(base + c * 2) * 2;
    out->v58 = (first->c2 - first->c0) * 2 - dy + 1;
    out->v5c = (second->c2 - s0) * 2 - dy + 1;
    out->v60 = (z - x) * dy;
    int d1 = dy - 1; out->v50 = d1;
    out->v54 = d1;
    return out;
}
}   // namespace f4m_142920b90

// @f4 0x142920ca0
namespace f4m_142920ca0 {
// Umbra occlusion-culling runtime: span setup for the SIMD block rasterizer (neighbours are
// Umbra::RasterOps::blit/blitOr and Umbra::BlockRasterBuffer::testPixel). Leaf, no callers: the body was inlined
// everywhere and MSVC still emitted this out-of-line copy.
struct ColorRegion {
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    uint32_t regionFlags;
    uint16_t* table;
};

struct ColorRegionPair {
    ColorRegion* first;
    ColorRegion* second;
};

struct SpanCursor {
    uint16_t* firstPtr;
    uint16_t* secondPtr;
    __m128 initialColor;
    __m128 currentColor;
    __m128 horizontalStep;
    __m128 verticalStep;
    int count;
    int countCopy;
    int spanFirst;
    int spanSecond;
    int total;
};

SpanCursor* FUN_142920ca0(ColorRegionPair* pair, SpanCursor* __restrict result, int base, int value, int limit, int extra,
                          const __m128* srcA, const __m128* srcB, const __m128* srcC)
{
    ColorRegion* first = pair->first;
    ColorRegion* second = pair->second;

    __m128 c = *srcC;
    result->currentColor = c;
    result->initialColor = c;

    __m128 a = *srcA;
    result->horizontalStep = a;

    __m128 b = *srcB;
    result->verticalStep = b;

    int span = limit - base;

    // Q14: each width is declared right before its first use (declared together up front the allocator keeps
    // them in other registers, w0 in r8d and w1 in r9d, and the size grows to 248). The output span is
    // __restrict (it does not alias the two input regions): that is what lets the region field loads be
    // issued ahead of the vector stores, as in the original.
    int w0 = first->right - first->left;
    result->firstPtr = first->table + (base + 2 * ((value - first->top) * w0 - first->left));

    int w1 = second->right - second->left;
    result->secondPtr = second->table + (base + 2 * ((value - second->top) * w1 - second->left));

    result->spanFirst = w0 + w0 - span + 1;
    result->spanSecond = w1 + w1 - span + 1;
    result->total = (extra - value) * span;
    result->count = span - 1;
    result->countCopy = span - 1;

    return result;
}
}   // namespace f4m_142920ca0

// @f4 0x142920da0
namespace f4m_142920da0 {
// src: 0x142b50400 and 0x142b50420 initialize the block and tile scales to 4 and 16.
extern "C" const __m128 DAT_1467337f0;
extern "C" const __m128 DAT_1467337e0;

namespace Umbra
{
    struct TileIterator
    {
        __m128 rowStart;
        __m128 position;
        __m128 subTileOffset;
        __m128 tileStepX;
        __m128 tileStepY;
        __m128 blockStepX;
        __m128 blockStepY;
        __m128 subStepX;
        __m128 subStepY;
        int startX;
        int endX;
        int x;
        int y;
        int tilesLeft;

        // src: 0x14291fc10 (standalone iterator constructor)
        __forceinline TileIterator(int x0, int y0, int x1, int y1, __m128 origin, __m128 dx, __m128 dy)
        {
            const int firstX = x0 >> 2;
            const int firstY = y0 >> 2;
            const int pastX = (x1 + 3) >> 2;
            const int pastY = (y1 + 3) >> 2;

            tileStepX = _mm_mul_ps(dx, DAT_1467337e0);
            tileStepY = _mm_mul_ps(dy, DAT_1467337e0);
            blockStepX = _mm_mul_ps(dx, DAT_1467337f0);
            blockStepY = _mm_mul_ps(dy, DAT_1467337f0);
            subStepX = _mm_mul_ps(_mm_set1_ps(float(x0 & 3)), blockStepX);
            subStepY = _mm_mul_ps(_mm_set1_ps(float(y0 & 3)), blockStepY);

            const __m128 ix = _mm_cvtepi32_ps(_mm_set1_epi32(firstX));
            const __m128 iy = _mm_cvtepi32_ps(_mm_set1_epi32(firstY));
            position = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ix, tileStepX), origin), _mm_mul_ps(iy, tileStepY));
            rowStart = position;

            startX = firstX;
            endX = pastX - 1;
            x = firstX;
            y = firstY;
            tilesLeft = (pastY - firstY) * (pastX - firstX);
            subTileOffset = _mm_add_ps(subStepY, subStepX);
        }
    };

    struct RasterizerImpl
    {
        __m128 m_unk00;
        __m128 m_unk10;
        __m128 m_origin;
        __m128 m_dx;
        __m128 m_dy;

        TileIterator FUN_142920da0(int x0, int y0, int x1, int y1) const;
    };
}

Umbra::TileIterator Umbra::RasterizerImpl::FUN_142920da0(int x0, int y0, int x1, int y1) const
{
    return TileIterator(x0, y0, x1, y1, m_origin, m_dx, m_dy);
}
}   // namespace f4m_142920da0
