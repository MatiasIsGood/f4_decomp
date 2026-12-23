// src/f4staging/f4blk_142920000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142923870
namespace f4m_142923870 {
extern const __m128 DAT_146733800, DAT_1467337d0, DAT_146733810, DAT_1467337c0;
extern const __m128 DAT_1467337f0, DAT_1467337e0;
// Q14: Give the four column offsets their startup values here so mask writes cannot alias the vector.
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f);
extern const __m128i DAT_142c49190;

// The game symbols identify the method and its argument types. The field, helper, parameter and local names are ours.
namespace Umbra {
class BlockRasterBuffer {
public:
    unsigned char firstX, firstY, endX, endY;
    unsigned short *masks;

    int width() const { return endX - firstX; }

    unsigned int *wordAt(int x, int y) const {
        return reinterpret_cast<unsigned int *>(masks) + ((y - firstY) * width() - firstX + x);
    }

    unsigned short *at(int x, int y) const { return masks + (x + 2 * ((y - firstY) * width() - firstX)); }
};

struct RasterCursor {
    unsigned short *dst;
    const unsigned short *src;
    __m128 edges, rowEdges, stepX, stepY;
    int last, across, dstSkip, srcSkip, count;

    RasterCursor(int left, int top, int right, int bottom, const __m128 &start, const __m128 &xStep,
                 const __m128 &yStep, const BlockRasterBuffer &dest, const BlockRasterBuffer &incoming) {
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

    // Q14: Read samples through this reference. The medium scan also uses it for the corner tests.
    const __m128 &position() const { return edges; }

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

class Vector4i {
public:
    int left, top, right, bottom;
};

struct VQuad {
    __m128 x, y, w, extrusion;
};
struct AxisNormals {
    __m128 x, y, w;
};

// Q14: Keep lane selection, row coverage and corner tests inline. Their boundaries affect cursor count operands.
template <int Lane> inline __m128 laneOf(__m128 value) {
    return _mm_shuffle_ps(value, value, Lane * 85);
}

struct BlockCursor {
    __m128 edges, rowEdges, offset, stepX, stepY, tileX, tileY, xOffset, yOffset;
    int firstX, lastX, x, y, count;

    BlockCursor(int left, int top, int right, int bottom, const __m128 &base, __m128 dx, __m128 dy) {
        stepX = _mm_mul_ps(dx, DAT_1467337e0);
        stepY = _mm_mul_ps(dy, DAT_1467337e0);
        tileX = _mm_mul_ps(dx, DAT_1467337f0);
        tileY = _mm_mul_ps(dy, DAT_1467337f0);
        // Q14: Set y directly and keep the bottom limit and both offset broadcasts in their expressions.
        int blockLeft = left >> 2;
        y = top >> 2;
        int blockRight = (right + 3) >> 2;
        xOffset = _mm_mul_ps(_mm_set1_ps(float(left & 3)), tileX);
        yOffset = _mm_mul_ps(_mm_set1_ps(float(top & 3)), tileY);
        offset = _mm_add_ps(yOffset, xOffset);
        firstX = blockLeft;
        lastX = blockRight - 1;
        x = blockLeft;
        count = (((bottom + 3) >> 2) - y) * (blockRight - firstX);
        edges = rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(x)), stepX)),
                                      _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(y)), stepY));
    }

    void advance() {
        if (x == lastX) {
            x = firstX;
            ++y;
            rowEdges = _mm_add_ps(stepY, rowEdges);
            edges = rowEdges;
            offset = xOffset;
            yOffset = _mm_setzero_ps();
        } else {
            ++x;
            edges = _mm_add_ps(stepX, edges);
            offset = yOffset;
        }
    }
};

struct EdgeRasterizer {
    BlockRasterBuffer *destination;
    const BlockRasterBuffer *source;
    Vector4i pixels;
    __m128 base, dx, dy;
    // Q14: Inline the two larger scans with four scalar limits each to preserve the stack layout.
    __forceinline unsigned scanMedium(int left, int top, int right, int bottom) const;
    __forceinline unsigned scanLarge(int left, int top, int right, int bottom) const;
    // Q14: Keep the three corner calculations separate for operand order. The medium scan binds sign masks by
    // reference, the tile scan uses values, and the block scan tests Y first and updates X in place.
    void bounds(__m128 &nearest, __m128 &farthest, const __m128 &stepX, const __m128 &stepY) const {
        __m128 spanX = _mm_sub_ps(stepX, dx);
        __m128 spanY = _mm_sub_ps(stepY, dy);
        const __m128 &negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 &negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void tileBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        __m128 spanX = _mm_sub_ps(block.tileX, dx);
        __m128 spanY = _mm_sub_ps(block.tileY, dy);
        const __m128 negX = _mm_cmplt_ps(dx, _mm_setzero_ps());
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
    void blockBounds(__m128 &nearest, __m128 &farthest, const BlockCursor &block) const {
        const __m128 negY = _mm_cmplt_ps(dy, _mm_setzero_ps());
        __m128 negX = dx;
        __m128 spanX = _mm_sub_ps(block.stepX, dx);
        __m128 spanY = _mm_sub_ps(block.stepY, dy);
        negX = _mm_cmplt_ps(negX, _mm_setzero_ps());
        nearest = _mm_add_ps(_mm_and_ps(negY, spanY), _mm_and_ps(negX, spanX));
        farthest = _mm_add_ps(_mm_andnot_ps(negY, spanY), _mm_andnot_ps(negX, spanX));
    }
};

static inline const int &larger(const int &a, const int &b) {
    return a >= b ? a : b;
}
static inline const int &smaller(const int &a, const int &b) {
    return a <= b ? a : b;
}

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

inline int cornerMask(const __m128 &edge, const __m128 &offset) {
    return _mm_movemask_ps(_mm_add_ps(edge, offset));
}

__forceinline unsigned EdgeRasterizer::scanLarge(int left, int top, int right, int bottom) const {
    BlockCursor block(left, top, right, bottom, base, dx, dy);
    __m128 blockMin, blockMax, tileMin, tileMax;
    blockBounds(blockMin, blockMax, block);
    tileBounds(tileMin, tileMax, block);
    unsigned changes = 0;
    int blockNear, blockFar;
    blockNear = cornerMask(block.edges, blockMin);
    blockFar = cornerMask(block.edges, blockMax);
    while (block.count) {
        --block.count;
        bool outside = blockNear != 15, inside = blockFar == 15;
        // Q14: Bind the two products to temporaries before moving to the next block.
        const int &tileLeft = block.x * 4, &tileTop = block.y * 4;
        __m128 at = _mm_add_ps(block.offset, block.edges);
        block.advance();
        blockNear = cornerMask(block.edges, blockMin);
        blockFar = cornerMask(block.edges, blockMax);
        if (outside)
            continue;
        int x0 = larger(left, tileLeft), y0 = larger(top, tileTop);
        int x1 = smaller(right, tileLeft + 4), y1 = smaller(bottom, tileTop + 4);
        if (inside) {
            // Fully covered blocks merge pairs of adjacent masks as words.
            int first = x0 >> 1, width = ((x1 + 1) >> 1) - first;
            int rows = y1 - y0;
            unsigned int *dst = destination->wordAt(first, y0);
            const unsigned int *src = source->wordAt(first, y0);
            int dstSkip = destination->width() - width, srcSkip = source->width() - width;
            while (rows--) {
                // Q14: The post-decrement test keeps the word count separate from the change bits.
                int n = width;
                while (n--) {
                    unsigned int old = *dst;
                    unsigned int value = *src++ | old;
                    changes |= value ^ old;
                    *dst++ = value;
                }
                dst += dstSkip;
                src += srcSkip;
            }
        } else {
            RasterCursor cursor(x0, y0, x1, y1, at, block.tileX, block.tileY, *destination, *source);
            // Q14: Start coverage before the mask here. The medium scan needs the opposite register order.
            unsigned coverage = 0, partial = 0, mask = 0;
            unsigned short *previous = cursor.dst;
            int nearMask, farMask;
            nearMask = cornerMask(cursor.edges, tileMin);
            farMask = cornerMask(cursor.edges, tileMax);
            while (cursor.count) {
                --cursor.count;
                // Advance the cursor before committing the previous tile.
                unsigned oldCoverage = coverage, oldMask = mask;
                coverage = *cursor.src;
                unsigned short *output = previous;
                previous = cursor.dst;
                __m128 sample = cursor.position();
                bool empty = nearMask != 15, full = farMask == 15;
                cursor.advance();
                nearMask = cornerMask(cursor.edges, tileMin);
                farMask = cornerMask(cursor.edges, tileMax);
                if (empty || !coverage) {
                    mask = 0;
                } else if (full) {
                    mask = 0xffff;
                } else {
                    // Q14: Expand all four edges in both partial-tile paths and pack the rows from high to low.
                    const __m128 adx = laneOf<0>(dx);
                    const __m128 aOrigin = laneOf<0>(sample);
                    const __m128 ady = laneOf<0>(dy);
                    const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, DAT_146733820), aOrigin);
                    const __m128 a1 = _mm_add_ps(a0, ady);
                    const __m128 a2 = _mm_add_ps(a1, ady);
                    const __m128 a3 = _mm_add_ps(a2, ady);
                    const __m128 bdx = laneOf<1>(dx);
                    const __m128 bOrigin = laneOf<1>(sample);
                    const __m128 bdy = laneOf<1>(dy);
                    const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, DAT_146733820), bOrigin);
                    const __m128 b1 = _mm_add_ps(b0, bdy);
                    const __m128 b2 = _mm_add_ps(b1, bdy);
                    const __m128 b3 = _mm_add_ps(b2, bdy);
                    const __m128 cdx = laneOf<2>(dx);
                    const __m128 cOrigin = laneOf<2>(sample);
                    const __m128 cdy = laneOf<2>(dy);
                    const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, DAT_146733820), cOrigin);
                    const __m128 c1 = _mm_add_ps(c0, cdy);
                    const __m128 c2 = _mm_add_ps(c1, cdy);
                    const __m128 c3 = _mm_add_ps(c2, cdy);
                    const __m128 ddx = laneOf<3>(dx);
                    const __m128 dOrigin = laneOf<3>(sample);
                    const __m128 ddy = laneOf<3>(dy);
                    const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, DAT_146733820), dOrigin);
                    const __m128 d1 = _mm_add_ps(d0, ddy);
                    const __m128 d2 = _mm_add_ps(d1, ddy);
                    const __m128 d3 = _mm_add_ps(d2, ddy);
                    unsigned row0 = coveredRow(a0, b0, c0, d0);
                    unsigned row1 = coveredRow(a1, b1, c1, d1);
                    unsigned row2 = coveredRow(a2, b2, c2, d2);
                    unsigned row3 = coveredRow(a3, b3, c3, d3);
                    mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
                }
                unsigned int old = *output, value = old | (oldMask & oldCoverage);
                *output = static_cast<unsigned short>(value);
                partial |= old ^ value;
            }
            unsigned int old = *previous, value = old | (coverage & mask);
            *previous = static_cast<unsigned short>(value);
            changes |= partial | (value ^ old);
        }
    }
    return changes;
}

__forceinline unsigned EdgeRasterizer::scanMedium(int left, int top, int right, int bottom) const {
    // Q14: Reuse the two step vectors for the corner bounds after the cursor copies them.
    // Broadcast both tile indices before forming the row origin.
    __m128 tileMin = _mm_mul_ps(dx, DAT_1467337f0);
    __m128 tileMax = _mm_mul_ps(dy, DAT_1467337f0);
    const __m128 x = _mm_cvtepi32_ps(_mm_set1_epi32(left));
    const __m128 y = _mm_cvtepi32_ps(_mm_set1_epi32(top));
    const __m128 rowEdges = _mm_add_ps(_mm_add_ps(base, _mm_mul_ps(x, tileMin)), _mm_mul_ps(y, tileMax));
    RasterCursor cursor(left, top, right, bottom, rowEdges, tileMin, tileMax, *destination, *source);
    bounds(tileMin, tileMax, cursor.stepX, cursor.stepY);
    // Q14: Save the output pointer first and initialize the mask before coverage.
    unsigned short *previous = cursor.dst;
    unsigned mask = 0, partial = 0, coverage = 0;
    int nearMask, farMask;
    nearMask = cornerMask(cursor.position(), tileMin);
    farMask = cornerMask(cursor.position(), tileMax);
    while (cursor.count) {
        --cursor.count;
        // Advance the cursor before committing the previous tile.
        unsigned oldCoverage = coverage, oldMask = mask;
        coverage = *cursor.src;
        unsigned short *output = previous;
        previous = cursor.dst;
        __m128 sample = cursor.position();
        bool empty = nearMask != 15, full = farMask == 15;
        cursor.advance();
        nearMask = cornerMask(cursor.position(), tileMin);
        farMask = cornerMask(cursor.position(), tileMax);
        if (empty || !coverage) {
            mask = 0;
        } else if (full) {
            mask = 0xffff;
        } else {
            const __m128 adx = laneOf<0>(dx);
            const __m128 aOrigin = laneOf<0>(sample);
            const __m128 ady = laneOf<0>(dy);
            const __m128 a0 = _mm_add_ps(_mm_mul_ps(adx, DAT_146733820), aOrigin);
            const __m128 a1 = _mm_add_ps(a0, ady);
            const __m128 a2 = _mm_add_ps(a1, ady);
            const __m128 a3 = _mm_add_ps(a2, ady);
            const __m128 bdx = laneOf<1>(dx);
            const __m128 bOrigin = laneOf<1>(sample);
            const __m128 bdy = laneOf<1>(dy);
            const __m128 b0 = _mm_add_ps(_mm_mul_ps(bdx, DAT_146733820), bOrigin);
            const __m128 b1 = _mm_add_ps(b0, bdy);
            const __m128 b2 = _mm_add_ps(b1, bdy);
            const __m128 b3 = _mm_add_ps(b2, bdy);
            const __m128 cdx = laneOf<2>(dx);
            const __m128 cOrigin = laneOf<2>(sample);
            const __m128 cdy = laneOf<2>(dy);
            const __m128 c0 = _mm_add_ps(_mm_mul_ps(cdx, DAT_146733820), cOrigin);
            const __m128 c1 = _mm_add_ps(c0, cdy);
            const __m128 c2 = _mm_add_ps(c1, cdy);
            const __m128 c3 = _mm_add_ps(c2, cdy);
            const __m128 ddx = laneOf<3>(dx);
            const __m128 dOrigin = laneOf<3>(sample);
            const __m128 ddy = laneOf<3>(dy);
            const __m128 d0 = _mm_add_ps(_mm_mul_ps(ddx, DAT_146733820), dOrigin);
            const __m128 d1 = _mm_add_ps(d0, ddy);
            const __m128 d2 = _mm_add_ps(d1, ddy);
            const __m128 d3 = _mm_add_ps(d2, ddy);
            unsigned row0 = coveredRow(a0, b0, c0, d0);
            unsigned row1 = coveredRow(a1, b1, c1, d1);
            unsigned row2 = coveredRow(a2, b2, c2, d2);
            unsigned row3 = coveredRow(a3, b3, c3, d3);
            mask = (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
        }
        unsigned int old = *output, value = old | (oldMask & oldCoverage);
        *output = static_cast<unsigned short>(value);
        partial |= old ^ value;
    }
    unsigned int old = *previous, value = old | (coverage & mask);
    *previous = static_cast<unsigned short>(value);
    return partial | (value ^ old);
}

class RasterOps {
public:
    static bool rasterizePortal(BlockRasterBuffer &, const Vector4i &, const VQuad &, const AxisNormals &,
                                const BlockRasterBuffer &);
};

// src: PDB 1.10.155 0x142923870
bool RasterOps::rasterizePortal(BlockRasterBuffer &destination, const Vector4i &pixels, const VQuad &vertices,
                                const AxisNormals &planes, const BlockRasterBuffer &source) {
    EdgeRasterizer raster;
    raster.destination = &destination;
    raster.source = &source;
    raster.pixels.left = pixels.left;
    raster.pixels.top = pixels.top;
    raster.pixels.right = pixels.right;
    raster.pixels.bottom = pixels.bottom;
    // Q14: Stage the vertex loads in Y, Z, X order and the planes in Y, X, Z order.
    // Interleave the next-vertex shuffles and the masked translations to keep the same live ranges.
    const __m128 translation = vertices.extrusion;
    __m128 y = vertices.y;
    __m128 z = vertices.w;
    __m128 x = vertices.x;
    const __m128 planeY = planes.y;
    const __m128 planeX = planes.x;
    const __m128 planeZ = planes.w;
    const __m128 dot = _mm_add_ps(_mm_add_ps(_mm_mul_ps(planeZ, z), _mm_mul_ps(planeY, y)), _mm_mul_ps(planeX, x));
    __m128 ny = _mm_shuffle_ps(y, y, 0x39);
    __m128 nx = _mm_shuffle_ps(x, x, 0x39);
    __m128 moveX = laneOf<0>(translation);
    __m128 nz = _mm_shuffle_ps(z, z, 0x39);
    const __m128 facing = _mm_cmpgt_ps(dot, _mm_setzero_ps());
    __m128 moveY = laneOf<1>(translation);
    __m128 moveZ = laneOf<3>(translation);
    moveX = _mm_and_ps(moveX, facing);
    moveY = _mm_and_ps(moveY, facing);
    moveZ = _mm_and_ps(moveZ, facing);
    x = _mm_add_ps(x, moveX);
    nx = _mm_add_ps(nx, moveX);
    ny = _mm_add_ps(ny, moveY);
    y = _mm_add_ps(y, moveY);
    z = _mm_add_ps(z, moveZ);
    nz = _mm_add_ps(nz, moveZ);
    // Q14: Write both gradients before scaling them in place, then apply each origin adjustment separately.
    raster.dx = _mm_sub_ps(_mm_mul_ps(y, nz), _mm_mul_ps(z, ny));
    raster.dy = _mm_sub_ps(_mm_mul_ps(z, nx), _mm_mul_ps(x, nz));
    raster.base = _mm_sub_ps(_mm_mul_ps(x, ny), _mm_mul_ps(y, nx));
    raster.dx = _mm_mul_ps(raster.dx, DAT_146733800);
    raster.dy = _mm_mul_ps(raster.dy, DAT_146733800);
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dx, DAT_1467337d0));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(raster.dy, DAT_1467337d0));
    const __m128 magnitude = _mm_add_ps(_mm_andnot_ps(_mm_castsi128_ps(DAT_142c49190), raster.dx),
                                        _mm_andnot_ps(_mm_castsi128_ps(DAT_142c49190), raster.dy));
    raster.base = _mm_add_ps(raster.base, _mm_mul_ps(_mm_max_ps(magnitude, DAT_146733810), DAT_1467337c0));

    Vector4i tiles = {raster.pixels.left >> 2, raster.pixels.top >> 2, (raster.pixels.right + 3) >> 2,
                      (raster.pixels.bottom + 3) >> 2};
    const int width = tiles.right - tiles.left, height = tiles.bottom - tiles.top;
    const int area = width * height;
    unsigned changedBits;
    if (area > 10 && width != 1 && height != 1) {
        if (area <= 40) {
            changedBits = raster.scanMedium(tiles.left, tiles.top, tiles.right, tiles.bottom);
        } else {
            changedBits = raster.scanLarge(tiles.left, tiles.top, tiles.right, tiles.bottom);
        }
    } else {
        const int left = tiles.left;
        const int top = tiles.top;
        const int right = tiles.right;
        const int bottom = tiles.bottom;
        // Q14: Bind both steps by reference for the spill reload order. Keep the first tile separate
        // and let the compiler share the lane products with the following tiles.
        const __m128 &stepX = _mm_mul_ps(raster.dx, DAT_1467337f0);
        const __m128 &stepY = _mm_mul_ps(raster.dy, DAT_1467337f0);
        const __m128 rowEdges =
            _mm_add_ps(_mm_add_ps(raster.base, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(left)), stepX)),
                       _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(top)), stepY));
        RasterCursor cursor(left, top, right, bottom, rowEdges, stepX, stepY, *raster.destination, *raster.source);
        unsigned changed = 0;
        // Sample four pixel rows against all four edges of the first tile.
        unsigned mask;
        {
            const __m128 position = cursor.edges;
            const __m128 slopeX = raster.dx;
            const __m128 slopeY = raster.dy;
            const __m128 aBase = laneOf<0>(position);
            const __m128 aX = laneOf<0>(slopeX);
            const __m128 aY = laneOf<0>(slopeY);
            const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
            const __m128 a1 = _mm_add_ps(a, aY);
            const __m128 a2 = _mm_add_ps(a1, aY);
            const __m128 a3 = _mm_add_ps(a2, aY);
            const __m128 bBase = laneOf<1>(position);
            const __m128 bX = laneOf<1>(slopeX);
            const __m128 bY = laneOf<1>(slopeY);
            const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
            const __m128 b1 = _mm_add_ps(b, bY);
            const __m128 b2 = _mm_add_ps(b1, bY);
            const __m128 b3 = _mm_add_ps(b2, bY);
            const __m128 cBase = laneOf<2>(position);
            const __m128 cX = laneOf<2>(slopeX);
            const __m128 cY = laneOf<2>(slopeY);
            const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
            const __m128 c1 = _mm_add_ps(c, cY);
            const __m128 c2 = _mm_add_ps(c1, cY);
            const __m128 c3 = _mm_add_ps(c2, cY);
            const __m128 dBase = laneOf<3>(position);
            const __m128 dX = laneOf<3>(slopeX);
            const __m128 dY = laneOf<3>(slopeY);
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
        if (--cursor.count) {
            do {
                --cursor.count;
                const unsigned incoming = *cursor.src;
                const unsigned coverage = mask;
                unsigned short *prior = cursor.dst;
                // Prepare the next tile before merging the saved source and coverage.
                cursor.advance();
                const __m128 aBase = laneOf<0>(cursor.edges);
                const __m128 aX = laneOf<0>(raster.dx);
                const __m128 aY = laneOf<0>(raster.dy);
                const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
                const __m128 a1 = _mm_add_ps(a, aY);
                const __m128 a2 = _mm_add_ps(a1, aY);
                const __m128 a3 = _mm_add_ps(a2, aY);
                const __m128 bBase = laneOf<1>(cursor.edges);
                const __m128 bX = laneOf<1>(raster.dx);
                const __m128 bY = laneOf<1>(raster.dy);
                const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
                const __m128 b1 = _mm_add_ps(b, bY);
                const __m128 b2 = _mm_add_ps(b1, bY);
                const __m128 b3 = _mm_add_ps(b2, bY);
                const __m128 cBase = laneOf<2>(cursor.edges);
                const __m128 cX = laneOf<2>(raster.dx);
                const __m128 cY = laneOf<2>(raster.dy);
                const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
                const __m128 c1 = _mm_add_ps(c, cY);
                const __m128 c2 = _mm_add_ps(c1, cY);
                const __m128 c3 = _mm_add_ps(c2, cY);
                const __m128 dBase = laneOf<3>(cursor.edges);
                const __m128 dX = laneOf<3>(raster.dx);
                const __m128 dY = laneOf<3>(raster.dy);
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
        changedBits = changed;
    }
    return changedBits != 0;
}
}
}   // namespace f4m_142923870
