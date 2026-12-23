// src/f4staging/f4blk_142920000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142921040
namespace f4m_142921040 {
// The four cell offsets {0, 1, 2, 3} a partial block is tested at.
const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);

namespace Umbra
{
    class RasterizerImpl
    {
    public:
        struct BlockIterator
        {
            unsigned short* pFirst;
            unsigned short* pSecond;
            __m128 position;
            __m128 rowPosition;
            __m128 stepInRow;
            __m128 stepToNextRow;
            int stepsInRow;
            int stepsRemaining;
            int firstStride;
            int secondStride;
            int blocksRemaining;
        };

    private:
        // src: PDB 1.10.155 (function name)
        unsigned int processRasterBlocks(BlockIterator& iterator, const __m128& firstOffset, const __m128& secondOffset);

    public:
        unsigned char unknown000[0x30];
        __m128 blockAcross;
        __m128 blockDown;
    };
}

unsigned int Umbra::RasterizerImpl::processRasterBlocks(BlockIterator& iterator, const __m128& firstOffset, const __m128& secondOffset)
{
    unsigned int coverage = 0;
    unsigned int changed = 0;
    unsigned int mask = 0;
    unsigned short* previous = iterator.pFirst; // the previous block's first buffer pointer, carried across the loop (the PDB lists no such local)
    int nearMask;
    int farMask;

    nearMask = _mm_movemask_ps(_mm_add_ps(iterator.position, firstOffset));
    farMask = _mm_movemask_ps(_mm_add_ps(iterator.position, secondOffset));

    while (iterator.blocksRemaining--)
    {
        unsigned int oldCoverage = coverage;
        unsigned int oldMask = mask;
        coverage = *iterator.pSecond;
        unsigned short* output = previous;
        previous = iterator.pFirst;
        __m128 sample = iterator.position;
        bool empty = nearMask != 15;
        bool full = farMask == 15;

        if (iterator.stepsRemaining == 0)
        {
            iterator.stepsRemaining = iterator.stepsInRow;
            iterator.pFirst += iterator.firstStride;
            iterator.pSecond += iterator.secondStride;
            iterator.rowPosition = _mm_add_ps(iterator.stepToNextRow, iterator.rowPosition);
            iterator.position = iterator.rowPosition;
        }
        else
        {
            --iterator.stepsRemaining;
            ++iterator.pFirst;
            ++iterator.pSecond;
            iterator.position = _mm_add_ps(iterator.stepInRow, iterator.position);
        }

        nearMask = _mm_movemask_ps(_mm_add_ps(iterator.position, firstOffset));
        farMask = _mm_movemask_ps(_mm_add_ps(iterator.position, secondOffset));

        if (empty || !coverage)
        {
            mask = 0;
        }
        else if (full)
        {
            mask = 0xffff;
        }
        else
        {
            const __m128 across0 = _mm_shuffle_ps(blockAcross, blockAcross, _MM_SHUFFLE(0, 0, 0, 0));
            const __m128 origin0 = _mm_shuffle_ps(sample, sample, _MM_SHUFFLE(0, 0, 0, 0));
            const __m128 down0 = _mm_shuffle_ps(blockDown, blockDown, _MM_SHUFFLE(0, 0, 0, 0));
            const __m128 a0 = _mm_add_ps(_mm_mul_ps(across0, DAT_146733820), origin0);
            const __m128 a1 = _mm_add_ps(a0, down0);
            const __m128 a2 = _mm_add_ps(a1, down0);
            const __m128 a3 = _mm_add_ps(a2, down0);

            const __m128 across1 = _mm_shuffle_ps(blockAcross, blockAcross, _MM_SHUFFLE(1, 1, 1, 1));
            const __m128 origin1 = _mm_shuffle_ps(sample, sample, _MM_SHUFFLE(1, 1, 1, 1));
            const __m128 down1 = _mm_shuffle_ps(blockDown, blockDown, _MM_SHUFFLE(1, 1, 1, 1));
            const __m128 b0 = _mm_add_ps(_mm_mul_ps(across1, DAT_146733820), origin1);
            const __m128 b1 = _mm_add_ps(b0, down1);
            const __m128 b2 = _mm_add_ps(b1, down1);
            const __m128 b3 = _mm_add_ps(b2, down1);

            const __m128 across2 = _mm_shuffle_ps(blockAcross, blockAcross, _MM_SHUFFLE(2, 2, 2, 2));
            const __m128 origin2 = _mm_shuffle_ps(sample, sample, _MM_SHUFFLE(2, 2, 2, 2));
            const __m128 down2 = _mm_shuffle_ps(blockDown, blockDown, _MM_SHUFFLE(2, 2, 2, 2));
            const __m128 c0 = _mm_add_ps(_mm_mul_ps(across2, DAT_146733820), origin2);
            const __m128 c1 = _mm_add_ps(c0, down2);
            const __m128 c2 = _mm_add_ps(c1, down2);
            const __m128 c3 = _mm_add_ps(c2, down2);

            const __m128 across3 = _mm_shuffle_ps(blockAcross, blockAcross, _MM_SHUFFLE(3, 3, 3, 3));
            const __m128 origin3 = _mm_shuffle_ps(sample, sample, _MM_SHUFFLE(3, 3, 3, 3));
            const __m128 down3 = _mm_shuffle_ps(blockDown, blockDown, _MM_SHUFFLE(3, 3, 3, 3));
            const __m128 d0 = _mm_add_ps(_mm_mul_ps(across3, DAT_146733820), origin3);
            const __m128 d1 = _mm_add_ps(d0, down3);
            const __m128 d2 = _mm_add_ps(d1, down3);
            const __m128 d3 = _mm_add_ps(d2, down3);

            const unsigned int row0 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a0, b0), c0), d0));
            const unsigned int row1 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a1, b1), c1), d1));
            const unsigned int row2 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a2, b2), c2), d2));
            const unsigned int row3 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a3, b3), c3), d3));

            mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
        }

        unsigned int old = *output;
        unsigned int value = old | (oldMask & oldCoverage);
        *output = static_cast<unsigned short>(value);
        changed |= old ^ value;
    }

    unsigned int old = *previous;
    unsigned int value = old | (coverage & mask);
    *previous = static_cast<unsigned short>(value);
    return changed | (value ^ old);
}
}   // namespace f4m_142921040

// @f4 0x142921370
namespace f4m_142921370 {
extern const __m128 DAT_1467337f0;
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);

struct RasterCoverageBuffer {
  unsigned char firstX, firstY, endX, endY;
  unsigned short *masks;

  int width() const { return endX - firstX; }

  unsigned short *at(int x, int y) const {
    return masks + (x + 2 * ((y - firstY) * width() - firstX));
  }
};

struct RasterCursor {
  unsigned short *dst;
  const unsigned short *src;
  __m128 edges, rowEdges, stepX, stepY;
  int last, across, dstSkip, srcSkip, count;

  RasterCursor(int left, int top, int right, int bottom, const __m128 &origin, const __m128 &xStep,
               const __m128 &yStep, const RasterCoverageBuffer &dest,
               const RasterCoverageBuffer &incoming) {
    stepX = xStep;
    stepY = yStep;
    rowEdges =
        _mm_add_ps(_mm_add_ps(origin, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)), xStep)),
                   _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), yStep));
    edges = rowEdges;
    last = right - left;
    dst = dest.at(left, top);
    src = incoming.at(left, top);
    dstSkip = dest.width() * 2 - last + 1;
    srcSkip = incoming.width() * 2 - last + 1;
    count = (bottom - top) * last;
    --last;
    across = last;
  }

  void advance() {
    if (across == 0) {
      across = last;
      dst += dstSkip;
      src += srcSkip;
      rowEdges = _mm_add_ps(stepY, rowEdges);
      edges = rowEdges;
    } else {
      --across;
      ++dst;
      ++src;
      edges = _mm_add_ps(stepX, edges);
    }
  }
};

namespace Umbra {
class RasterizerImpl {
  __forceinline unsigned processRasterBlocks(RasterCursor &cursor, const __m128 &tileMin,
                                             const __m128 &tileMax) {
    unsigned changed = 0, coverage = 0;
    unsigned short *previous = cursor.dst;
    unsigned mask = 0;
    int nearMask, farMask;
    nearMask = _mm_movemask_ps(_mm_add_ps(cursor.edges, tileMin));
    farMask = _mm_movemask_ps(_mm_add_ps(cursor.edges, tileMax));
    while (cursor.count--) {

      // Advance the cursor before committing the previous tile.
      unsigned oldCoverage = coverage;
      unsigned oldMask = mask;
      coverage = *cursor.src;
      unsigned short *output = previous;
      previous = cursor.dst;
      __m128 sample = cursor.edges;
      bool empty = nearMask != 15, full = farMask == 15;
      cursor.advance();
      nearMask = _mm_movemask_ps(_mm_add_ps(cursor.edges, tileMin));
      farMask = _mm_movemask_ps(_mm_add_ps(cursor.edges, tileMax));
      if (empty || !coverage) {
        mask = 0;
      } else if (full) {
        mask = 0xffff;
      } else {
        const __m128 aX = _mm_shuffle_ps(dx, dx, 0);
        const __m128 aOrigin = _mm_shuffle_ps(sample, sample, 0);
        const __m128 aY = _mm_shuffle_ps(dy, dy, 0);
        const __m128 a0 = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aOrigin);
        const __m128 a1 = _mm_add_ps(a0, aY);
        const __m128 a2 = _mm_add_ps(a1, aY);
        const __m128 a3 = _mm_add_ps(a2, aY);
        const __m128 bX = _mm_shuffle_ps(dx, dx, 85);
        const __m128 bOrigin = _mm_shuffle_ps(sample, sample, 85);
        const __m128 bY = _mm_shuffle_ps(dy, dy, 85);
        const __m128 b0 = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bOrigin);
        const __m128 b1 = _mm_add_ps(b0, bY);
        const __m128 b2 = _mm_add_ps(b1, bY);
        const __m128 b3 = _mm_add_ps(b2, bY);
        const __m128 cX = _mm_shuffle_ps(dx, dx, 170);
        const __m128 cOrigin = _mm_shuffle_ps(sample, sample, 170);
        const __m128 cY = _mm_shuffle_ps(dy, dy, 170);
        const __m128 c0 = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cOrigin);
        const __m128 c1 = _mm_add_ps(c0, cY);
        const __m128 c2 = _mm_add_ps(c1, cY);
        const __m128 c3 = _mm_add_ps(c2, cY);
        const __m128 dX = _mm_shuffle_ps(dx, dx, 255);
        const __m128 dOrigin = _mm_shuffle_ps(sample, sample, 255);
        const __m128 dY = _mm_shuffle_ps(dy, dy, 255);
        const __m128 d0 = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dOrigin);
        const __m128 d1 = _mm_add_ps(d0, dY);
        const __m128 d2 = _mm_add_ps(d1, dY);
        const __m128 d3 = _mm_add_ps(d2, dY);
        const unsigned row0 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a0, b0), c0), d0));
        const unsigned row1 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a1, b1), c1), d1));
        const unsigned row2 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a2, b2), c2), d2));
        const unsigned row3 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a3, b3), c3), d3));
        mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
      }
      unsigned old = *output, value = old | (oldMask & oldCoverage);
      *output = static_cast<unsigned short>(value);
      changed |= old ^ value;
    }
    unsigned old = *previous, value = old | (coverage & mask);
    *previous = static_cast<unsigned short>(value);
    return changed | (value ^ old);
  }

  unsigned FUN_142921370(int left, int top, int right, int bottom);

public:
  RasterCoverageBuffer *destination;
  const RasterCoverageBuffer *source;
  int tileBounds[4];
  __m128 base, dx, dy;
};

} // namespace Umbra

using namespace Umbra;

unsigned RasterizerImpl::FUN_142921370(int left, int top, int right, int bottom) {
  const __m128 stepX = _mm_mul_ps(dx, DAT_1467337f0);
  const __m128 stepY = _mm_mul_ps(dy, DAT_1467337f0);
  RasterCursor cursor(left, top, right, bottom, base, stepX, stepY, *destination, *source);
  __m128 tileMin, tileMax;
  __m128 spanX = _mm_sub_ps(cursor.stepX, dx);
  __m128 negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
  __m128 spanY = _mm_sub_ps(cursor.stepY, dy);
  __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
  tileMin = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
  tileMax = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
  return processRasterBlocks(cursor, tileMin, tileMax);
}
}   // namespace f4m_142921370

// @f4 0x1429217f0
namespace f4m_1429217f0 {
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);

struct RasterCoverageBuffer;

struct RasterCursor
{
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    void advance()
    {
        if (across == 0)
        {
            across = last;
            dst += dstSkip;
            src += srcSkip;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
        }
        else
        {
            --across;
            ++dst;
            ++src;
            edges = _mm_add_ps(stepX, edges);
        }
    }
};

struct EdgeRasterizer
{
    RasterCoverageBuffer *destination;
    const RasterCoverageBuffer *source;
    __m128 tileBounds, base, dx, dy;
};

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d)
{
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

static __forceinline unsigned tileMask(const EdgeRasterizer &raster, const RasterCursor &cursor)
{
    const __m128 &slopeY = raster.dy;
    const __m128 &position = cursor.edges;
    const __m128 &slopeX = raster.dx;
    const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
    const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
    const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
    const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
    const __m128 a1 = _mm_add_ps(a, aY);
    const __m128 a2 = _mm_add_ps(a1, aY);
    const __m128 a3 = _mm_add_ps(a2, aY);
    const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
    const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
    const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
    const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
    const __m128 b1 = _mm_add_ps(b, bY);
    const __m128 b2 = _mm_add_ps(b1, bY);
    const __m128 b3 = _mm_add_ps(b2, bY);
    const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
    const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
    const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
    const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
    const __m128 c1 = _mm_add_ps(c, cY);
    const __m128 c2 = _mm_add_ps(c1, cY);
    const __m128 c3 = _mm_add_ps(c2, cY);
    const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
    const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
    const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
    const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
    const __m128 d1 = _mm_add_ps(d, dY);
    const __m128 d2 = _mm_add_ps(d1, dY);
    const __m128 d3 = _mm_add_ps(d2, dY);
    const unsigned row0 = coveredRow(a, b, c, d);
    const unsigned row1 = coveredRow(a1, b1, c1, d1);
    const unsigned row2 = coveredRow(a2, b2, c2, d2);
    const unsigned row3 = coveredRow(a3, b3, c3, d3);
    return ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
}

unsigned FUN_1429217f0(const EdgeRasterizer &raster, RasterCursor &cursor)
{
    unsigned changed = 0;
    // Compute the first tile before entering the lookahead loop.
    unsigned mask = tileMask(raster, cursor);
    if (--cursor.count)
    {
        do
        {
            --cursor.count;
            unsigned short *prior = cursor.dst;
            const unsigned coverage = mask;
            const unsigned incoming = *cursor.src;
            // Prepare the next tile before merging the saved source and coverage.
            cursor.advance();
            mask = tileMask(raster, cursor);
            const unsigned previous = *prior;
            const unsigned covered = coverage & incoming;
            const unsigned combined = covered | previous;
            *prior = static_cast<unsigned short>(combined);
            changed |= combined ^ previous;
        } while (cursor.count);
    }
    --cursor.count;
    const unsigned incoming = *cursor.src;
    unsigned short *prior = cursor.dst;
    const unsigned coverage = mask;
    const unsigned previous = *prior;
    const unsigned covered = coverage & incoming;
    const unsigned combined = covered | previous;
    *prior = static_cast<unsigned short>(combined);
    changed |= combined ^ previous;
    return changed;
}
}   // namespace f4m_1429217f0

// @f4 0x142921bb0
namespace f4m_142921bb0 {
extern const __m128 DAT_1467337f0;
extern const __m128 DAT_146733820;

struct RasterCoverageBuffer
{
    unsigned char firstX, firstY, endX, endY;
    unsigned short *masks;

    int width() const { return endX - firstX; }

    unsigned short *at(int x, int y) const
    {
        return masks + (x + 2 * ((y - firstY) * width() - firstX));
    }
};

struct RasterCursor
{
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    RasterCursor(int left, int top, int right, int bottom, const __m128 &start, const __m128 &xStep,
                 const __m128 &yStep, const RasterCoverageBuffer &dest,
                 const RasterCoverageBuffer &incoming)
    {
        rowEdges = start;
        edges = start;
        stepX = xStep;
        stepY = yStep;
        last = right - left;
        dst = dest.at(left, top);
        src = incoming.at(left, top);
        dstSkip = dest.width() * 2 - last + 1;
        srcSkip = incoming.width() * 2 - last + 1;
        count = (bottom - top) * last;
        --last;
        across = last;
    }

    void advance()
    {
        if (across == 0)
        {
            across = last;
            dst += dstSkip;
            src += srcSkip;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
        }
        else
        {
            --across;
            ++dst;
            ++src;
            edges = _mm_add_ps(stepX, edges);
        }
    }
};

struct EdgeRasterizer
{
    RasterCoverageBuffer *destination;
    const RasterCoverageBuffer *source;
    __m128 parameters10, base, dx, dy;
};

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d)
{
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

unsigned FUN_142921bb0(const EdgeRasterizer &raster, int left, int top, int right, int bottom)
{

    const __m128 rowEdges = _mm_add_ps(
        _mm_add_ps(raster.base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)),
                                           _mm_mul_ps(raster.dx, DAT_1467337f0))),
        _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), _mm_mul_ps(raster.dy, DAT_1467337f0)));
    RasterCursor cursor(left, top, right, bottom, rowEdges, _mm_mul_ps(raster.dx, DAT_1467337f0),
                        _mm_mul_ps(raster.dy, DAT_1467337f0), *raster.destination, *raster.source);
    unsigned changed = 0;
    // Sample four pixel rows against all four edges of the first tile.
    unsigned mask;
    {
        const __m128 position = cursor.edges;
        const __m128 slopeX = raster.dx;
        const __m128 slopeY = raster.dy;
        const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
        const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
        const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
        const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
        const __m128 a1 = _mm_add_ps(a, aY);
        const __m128 a2 = _mm_add_ps(a1, aY);
        const __m128 a3 = _mm_add_ps(a2, aY);
        const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
        const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
        const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
        const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
        const __m128 b1 = _mm_add_ps(b, bY);
        const __m128 b2 = _mm_add_ps(b1, bY);
        const __m128 b3 = _mm_add_ps(b2, bY);
        const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
        const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
        const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
        const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
        const __m128 c1 = _mm_add_ps(c, cY);
        const __m128 c2 = _mm_add_ps(c1, cY);
        const __m128 c3 = _mm_add_ps(c2, cY);
        const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
        const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
        const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
        const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
        const __m128 d1 = _mm_add_ps(d, dY);
        const __m128 d2 = _mm_add_ps(d1, dY);
        const __m128 d3 = _mm_add_ps(d2, dY);
        const unsigned row0 = coveredRow(a, b, c, d);
        const unsigned row1 = coveredRow(a1, b1, c1, d1);
        const unsigned row2 = coveredRow(a2, b2, c2, d2);
        const unsigned row3 = coveredRow(a3, b3, c3, d3);
        mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
    }
    if (--cursor.count)
    {
        do
        {
            --cursor.count;
            const unsigned incoming = *cursor.src;
            const unsigned coverage = mask;
            unsigned short *prior = cursor.dst;
            // Prepare the next tile before merging the saved source and coverage.
            cursor.advance();
            const __m128 aBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0x00);
            const __m128 aX = _mm_shuffle_ps(raster.dx, raster.dx, 0x00);
            const __m128 aY = _mm_shuffle_ps(raster.dy, raster.dy, 0x00);
            const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
            const __m128 a1 = _mm_add_ps(a, aY);
            const __m128 a2 = _mm_add_ps(a1, aY);
            const __m128 a3 = _mm_add_ps(a2, aY);
            const __m128 bBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0x55);
            const __m128 bX = _mm_shuffle_ps(raster.dx, raster.dx, 0x55);
            const __m128 bY = _mm_shuffle_ps(raster.dy, raster.dy, 0x55);
            const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
            const __m128 b1 = _mm_add_ps(b, bY);
            const __m128 b2 = _mm_add_ps(b1, bY);
            const __m128 b3 = _mm_add_ps(b2, bY);
            const __m128 cBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0xaa);
            const __m128 cX = _mm_shuffle_ps(raster.dx, raster.dx, 0xaa);
            const __m128 cY = _mm_shuffle_ps(raster.dy, raster.dy, 0xaa);
            const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
            const __m128 c1 = _mm_add_ps(c, cY);
            const __m128 c2 = _mm_add_ps(c1, cY);
            const __m128 c3 = _mm_add_ps(c2, cY);
            const __m128 dBase = _mm_shuffle_ps(cursor.edges, cursor.edges, 0xff);
            const __m128 dX = _mm_shuffle_ps(raster.dx, raster.dx, 0xff);
            const __m128 dY = _mm_shuffle_ps(raster.dy, raster.dy, 0xff);
            const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
            const __m128 d1 = _mm_add_ps(d, dY);
            const __m128 d2 = _mm_add_ps(d1, dY);
            const __m128 d3 = _mm_add_ps(d2, dY);
            const unsigned row0 = coveredRow(a, b, c, d);
            const unsigned row1 = coveredRow(a1, b1, c1, d1);
            const unsigned row2 = coveredRow(a2, b2, c2, d2);
            const unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
            const unsigned previous = *prior;
            const unsigned covered = coverage & incoming;
            const unsigned combined = covered | previous;
            *prior = static_cast<unsigned short>(combined);
            changed |= combined ^ previous;
        } while (cursor.count);
    }
    const unsigned incoming = *cursor.src;
    unsigned short *prior = cursor.dst;
    const unsigned coverage = mask;
    const unsigned previous = *prior;
    const unsigned covered = coverage & incoming;
    const unsigned combined = covered | previous;
    *prior = static_cast<unsigned short>(combined);
    changed |= combined ^ previous;
    return changed;
}
}   // namespace f4m_142921bb0
