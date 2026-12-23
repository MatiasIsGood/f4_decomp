// src/f4staging/f4blk_142920000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>
#include <functional>
#include <emmintrin.h>

// @f4 0x142925110
namespace f4m_142925110 {
struct CoverageBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short* masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void* owner;
    const unsigned char* samples;
    DepthTileCursor begin(const PixelRectangle& tiles) const;
};

extern const unsigned DAT_1430a1af0[4], DAT_1430a1b00[4];
extern const unsigned DAT_1430a1b10[4], DAT_1430a1b20[4];

struct DepthTileCursor {
    const unsigned char* row;
    const unsigned char* end;
    const unsigned char* block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (blocksLeft == 0) {
            const unsigned char *next = row + 1024;
            if (next < end) {
                block = next + xOffset;
                blocksLeft = last;
            }
            row = next;
        } else {
            block += 64;
            --blocksLeft;
        }
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle& tiles) const {
    DepthTileCursor cursor;
    const unsigned char* firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

bool FUN_142925110(const CoverageBuffer& coverage, const PixelRectangle& rect,
                   const DepthBuffer& depth, float threshold) {
    const int left = rect.left;
    const int right = rect.right;
    const int top = rect.top;
    const int bottom = rect.bottom;
    const __m128 test = _mm_set1_ps(threshold);
    PixelRectangle tiles;
    tiles.left = left >> 2;
    tiles.top = top >> 2;
    tiles.bottom = (bottom + 3) >> 2;
    tiles.right = (right + 3) >> 2;
    const unsigned leftMask = DAT_1430a1af0[left & 3];
    const unsigned rightMask = DAT_1430a1b00[right & 3];
    const unsigned topMask = DAT_1430a1b10[top & 3];
    const unsigned bottomMask = DAT_1430a1b20[bottom & 3];
    DepthTileCursor cursor = depth.begin(tiles);
    for (int y = tiles.top; y < tiles.bottom; ++y) {
        unsigned visible = 0;
        const int maskStride = coverage.endX - coverage.firstX;
        const unsigned short* masks = coverage.masks + (tiles.left +
            2 * ((y - coverage.firstY) * maskStride - coverage.firstX));
        unsigned rowMask = 0xffff;
        if (y == tiles.top)
            rowMask &= topMask;
        if (y == tiles.bottom - 1)
            rowMask &= bottomMask;
        unsigned tileMask = rowMask & leftMask;
        int remaining = (tiles.right - tiles.left);
        while (remaining) {
            --remaining;
            const unsigned pixels = *masks++ & tileMask & (((-remaining) >> 31) | rightMask);
            const __m128* rows = reinterpret_cast<const __m128*>(cursor.block);
            int passing = _mm_movemask_ps(_mm_cmple_ps(test, rows[3]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[2]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[1]));
            passing = (passing << 4) | _mm_movemask_ps(_mm_cmple_ps(test, rows[0]));
            visible |= passing & pixels;
            tileMask = rowMask;
            cursor.advance();
        }
        if (visible)
            return true;
    }
    return false;
}
}   // namespace f4m_142925110

// @f4 0x142925340
namespace f4m_142925340 {
// src: PC_PDB_2019 0x142924f50 (class name)
struct BlockRasterBuffer
{
    uint8_t left;
    uint8_t top;
    uint8_t right;
    uint8_t bottom;
    const uint16_t* blocks;
};

// src: reasoned name from the four clipping coordinates
struct RasterBounds
{
    RasterBounds(int leftEdge, int topEdge, int rightEdge, int bottomEdge)
        : left(leftEdge), top(topEdge), right(rightEdge), bottom(bottomEdge)
    {
    }

    int left;
    int top;
    int right;
    int bottom;
};

// src: reasoned name from the per-pixel depth lookup
struct DepthBuffer
{
    uint64_t storage;
    const float* pixels;
};

// src: reasoned name for a clipped coverage and depth test
bool FUN_142925340(const BlockRasterBuffer& mask, const RasterBounds& bounds, const DepthBuffer* depth, float minDepth)
{
    const int blockLeft = mask.left;
    const int blockTop = mask.top;
    const int blockRight = mask.right;
    const int blockBottom = mask.bottom;
    const RasterBounds& pixelBounds = RasterBounds(
        blockLeft * 8,
        blockTop * 4,
        blockRight * 8,
        blockBottom * 4);
    const int* const boundBottom = &bounds.bottom;
    const int* const boundRight = &bounds.right;

    // Q14: Select edge addresses before copying the clipped coordinates.
    const int left = std::max(pixelBounds.left, bounds.left);
    const int top = std::max(pixelBounds.top, bounds.top);
    const int right = *(pixelBounds.right > *boundRight ? boundRight : &pixelBounds.right);
    const int bottom = *(pixelBounds.bottom > *boundBottom ? boundBottom : &pixelBounds.bottom);

    if (left >= right || top >= bottom)
        return false;

    for (int y = top; y < bottom; ++y)
    {
        const int64_t blockY = static_cast<int64_t>(y) >> 2;
        const int rowBit = (y & 3) << 2;
        const int64_t width = static_cast<int64_t>(mask.right) - mask.left;
        const int64_t row = (blockY - mask.top) * width;
        for (int x = left; x < right; ++x)
        {
            const int64_t blockX = static_cast<int64_t>(x) >> 2;
            const int bit = (x & 3) + rowBit;
            if (mask.blocks[blockX + (row - mask.left) * 2] & (1 << bit))
            {
                if (!depth || depth->pixels[(x & 3) + ((y & 3) + (blockX + blockY * 16) * 4) * 4] >= minDepth)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_142925340

// @f4 0x142925500
namespace f4m_142925500 {
// The class names and method signature come from the 1.10.155 symbols.
// We named the fields, parameters, locals, helpers, DepthSpan, BlockColumns
// and WideTileCursor.
// Each 32-bit coverage word describes one 8x4 tile.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    const __m128i* masks;
};

class DepthBuffer {
public:
    const void* owner;
    char* samples;
    float maxDepth;
};

// The first row of the rectangle and the row past its end.
struct DepthSpan {
    static const int rowBytes = 1024;
    char* start;
    char* limit;

    DepthSpan(char* samples, int top, int bottom) {
        start = samples + top * rowBytes;
        limit = start + (bottom - top) * rowBytes;
    }
};

// Horizontal range in 4x4 blocks. The offset to the first block is in bytes.
struct BlockColumns {
    static const int blockBytes = 4 * 4 * sizeof(float);
    int offset;
    int width;

    // Q14: Compute the byte offset before the width.
    BlockColumns(int left, int right) {
        offset = left * blockBytes;
        width = right - left;
    }
};

// Each step covers 128 bytes. A row of eight tiles occupies 1024 bytes.
struct WideTileCursor {
    DepthBuffer* buffer;
    int index;
    char* row;
    char* end;
    int xOffset;
    int last;
    char* block;
    int blocksLeft;

    WideTileCursor(DepthBuffer& depth, const DepthSpan& span, int left, int right) {
        buffer = &depth;
        index = 0;
        row = span.start;
        begin(BlockColumns(left, right), span.limit);
    }

    // Q14: Store the byte offset, then the row limit. Set both counts after the block.
    void begin(const BlockColumns& columns, char* limit) {
        xOffset = columns.offset;
        end = limit;
        const int lastPair = columns.width / 2 - 1;
        block = row + columns.offset;
        blocksLeft = last = lastPair;
    }

    float* samples() const { return reinterpret_cast<float*>(block); }
    __m128* rows() const { return reinterpret_cast<__m128*>(block); }

    void advance() {
        if (blocksLeft == 0) {
            row += DepthSpan::rowBytes;
            if (row < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
        } else {
            block += 2 * BlockColumns::blockBytes;
            --blocksLeft;
        }
    }
};

static inline int anyBitSet(__m128i value) {
    return _mm_movemask_epi8(_mm_cmpeq_epi32(_mm_setzero_si128(), value)) != 0xffff;
}

static inline __m128i invert(__m128i value) {
    return _mm_andnot_si128(value, _mm_set1_epi32(-1));
}

// Q14: Write the eight vectors explicitly and walk the rows for full-tile maxima.
static inline void fillTile(__m128* rows, __m128 depth) {
    rows[0] = depth;
    rows[1] = depth;
    rows[2] = depth;
    rows[3] = depth;
    rows[4] = depth;
    rows[5] = depth;
    rows[6] = depth;
    rows[7] = depth;
}

static inline void raiseTile(__m128* rows, __m128 depth) {
    __m128* row = rows;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
    ++row;
    *row = _mm_max_ps(depth, *row);
}

// Q14: Shift the literal lane bits by four per vector, including a shift of zero.
static inline __m128 coveredDepth(__m128i pixels, int row, __m128 depth) {
    const __m128i bits = _mm_slli_epi32(_mm_setr_epi32(1, 2, 4, 8), row * 4);
    return _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(bits, pixels), _mm_setzero_si128())), depth);
}

// Q14: Force the masked tile helper inline and specialize the eight rows. Use aligned loads before masking and aligned stores.
template <int I>
static inline void raiseRow(float* rows, __m128i pixels, __m128 depth) {
    float* dst = rows + I * 4;
    const __m128 current = _mm_load_ps(dst);
    _mm_store_ps(dst, _mm_max_ps(current, coveredDepth(pixels, I, depth)));
}

static __forceinline void raiseCovered(float* rows, __m128i pixels, __m128 depth) {
    raiseRow<0>(rows, pixels, depth);
    raiseRow<1>(rows, pixels, depth);
    raiseRow<2>(rows, pixels, depth);
    raiseRow<3>(rows, pixels, depth);
    raiseRow<4>(rows, pixels, depth);
    raiseRow<5>(rows, pixels, depth);
    raiseRow<6>(rows, pixels, depth);
    raiseRow<7>(rows, pixels, depth);
}

class RasterOps {
public:
    static void updateDepthBuffer(const BlockRasterBuffer& coverage, DepthBuffer& depth, float occluderDepth);
};

// src: PDB 1.10.155 0x142925500
void RasterOps::updateDepthBuffer(const BlockRasterBuffer& coverageBuffer, DepthBuffer& depthBuffer, float occluderDepth) {
    // Q14: Reach both buffers through reference wrappers.
    std::reference_wrapper<DepthBuffer> depthRef(depthBuffer);
    std::reference_wrapper<const BlockRasterBuffer> coverageRef(coverageBuffer);
    const BlockRasterBuffer& coverage = coverageRef;
    DepthBuffer& depth = depthRef;

    // Q14: Read top, right, left and bottom.
    const int top = coverage.firstY;
    int right = coverage.endX;
    int left = coverage.firstX;
    const int bottom = coverage.endY;
    const __m128 depthVector = _mm_set1_ps(occluderDepth);
    int count = (right - left) * (bottom - top);

    // Q14: Select the maximum by address from a local copy of the input. Keep the old depth on ties
    // and read the mask pointer before storing the maximum.
    const float input = occluderDepth;
    const float oldDepth = depth.maxDepth;
    const float* maximum = &std::cref(input).get();
    if (oldDepth >= input)
        maximum = &depth.maxDepth;
    const __m128i* masks = coverage.masks;
    depth.maxDepth = *maximum;
    const bool behindAll = occluderDepth >= oldDepth;

    // Q14: Form the row span, then convert the tile columns to 4x4 blocks in place.
    const DepthSpan span(depth.samples, top, bottom);
    left <<= 1;
    right <<= 1;
    WideTileCursor it(depth, span, left, right);

    // Q14: Use a reference wrapper to keep one addressable cursor across all paths.
    std::reference_wrapper<WideTileCursor> cursor(it);

    __m128i mask = *masks;
    int anySet = anyBitSet(mask);
    int anyClear = anyBitSet(invert(mask));

    // Q14: Advance before loading the next four masks and spell out each tile update.
    // The caller must provide a readable vector after the last complete group.
    while (count >= 4) {
        const int full = !anyClear;
        const int empty = !anySet;
        ++masks;
        const __m128i next = *masks;
        anySet = anyBitSet(next);
        anyClear = anyBitSet(invert(next));
        if (full) {
            if (behindAll) {
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                fillTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            } else {
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
                raiseTile(cursor.get().rows(), depthVector);
                cursor.get().advance();
            }
        } else if (empty) {
            for (int i = 0; i < 4; ++i)
                cursor.get().advance();
        } else {
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xff), depthVector);
            cursor.get().advance();
        }
        mask = next;
        count -= 4;
    }

    // Q14: Skip the remainder switch for complete groups.
    if (count) {
        switch (count) {
        case 3:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0xaa), depthVector);
            break;
        case 2:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            cursor.get().advance();
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x55), depthVector);
            break;
        case 1:
            raiseCovered(cursor.get().samples(), _mm_shuffle_epi32(mask, 0x00), depthVector);
            break;
        }
    }
}

}
}   // namespace f4m_142925500
