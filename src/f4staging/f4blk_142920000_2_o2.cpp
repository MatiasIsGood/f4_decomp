// src/f4staging/f4blk_142920000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x142922040
#pragma push_macro("COMPUTE_PLANE_MASKS")
#pragma push_macro("SIMDAdd")
#pragma push_macro("SIMDBitwiseAnd")
#pragma push_macro("SIMDBitwiseAndNot")
#pragma push_macro("SIMDCompareGT")
#pragma push_macro("SIMDExtract16Signs")
#pragma push_macro("SIMDIntToFloat")
#pragma push_macro("SIMDLoad32")
#pragma push_macro("SIMDMultiply")
#pragma push_macro("SIMDMultiplyAdd")
#pragma push_macro("SIMDReplicate")
#pragma push_macro("SIMDSub")
#pragma push_macro("SIMDZero")
#pragma push_macro("UMBRA_FORCE_INLINE")
namespace f4m_142922040 {
#define UMBRA_FORCE_INLINE __forceinline

// src: Umbra 3 SDK (runtime portal rasterizer: umbraPortalRaster.cpp/.hpp, umbraRasterDefs.hpp,
// umbraSIMD.hpp, umbraSIMD_SSE.hpp, standard/Util.hpp). RasterizerImpl::processTileBlocks.

namespace Umbra
{

typedef int32_t INT32;
typedef uint32_t UINT32;
typedef uint16_t UINT16;
typedef uint8_t UINT8;

template <class T> static inline const T& min2 (const T& a, const T& b) { return a<=b ? a : b; }
template <class T> static inline const T& max2 (const T& a, const T& b) { return a>=b ? a : b; }

class Vector4i
{
public:
    int32_t i,j,k,l;
    Vector4i(void) : i(0),j(0),k(0),l(0) {}
    Vector4i(const Vector4i& s) : i(s.i),j(s.j),k(s.k),l(s.l) {}
    Vector4i(int ci, int cj, int ck, int cl) : i(ci),j(cj),k(ck),l(cl) {}
};

typedef __m128 SIMDRegister;
typedef __m128i SIMDRegister32;

#define SIMDZero()                  _mm_setzero_ps()
#define SIMDAdd(a,b)                _mm_add_ps(a,b)
#define SIMDSub(a,b)                _mm_sub_ps(a,b)
#define SIMDMultiply(a,b)           _mm_mul_ps(a,b)
#define SIMDCompareGT(a,b)          _mm_cmpgt_ps(a,b)
#define SIMDBitwiseAnd(a,b)         _mm_and_ps(a,b)
#define SIMDBitwiseAndNot(a,b)      _mm_andnot_ps(b,a)
#define SIMDReplicate(v, i)         _mm_shuffle_ps(v,v, _MM_SHUFFLE(i,i,i,i))
#define SIMDMultiplyAdd(a,b,c)      _mm_add_ps(_mm_mul_ps(a,b),c)
#define SIMDIntToFloat(v)           _mm_cvtepi32_ps(v)
#define SIMDLoad32(a)               _mm_set1_epi32(a)

UMBRA_FORCE_INLINE SIMDRegister SIMDLoad(float f) { return _mm_set1_ps(f); }
UMBRA_FORCE_INLINE SIMDRegister SIMDLoad(float x, float y, float z, float w) { return _mm_setr_ps(x,y,z,w); }

UMBRA_FORCE_INLINE int SIMDExtractSignBits(const SIMDRegister& a)
{
    return _mm_movemask_ps(a);
}

#define SIMDExtract16Signs(a,b,c,d) ((SIMDExtractSignBits(a) << 0) | (SIMDExtractSignBits(b) << 4) | (SIMDExtractSignBits(c) << 8) | (SIMDExtractSignBits(d) << 12))

enum
{
    FullNegativeMask = 0xF
};

UMBRA_FORCE_INLINE void SIMDWriteNegativeMask(int& result, const SIMDRegister& a)
{
    result = _mm_movemask_ps(a);
}

UMBRA_FORCE_INLINE void SIMDWriteNegativeMask2(int& result1, int& result2, SIMDRegister a, SIMDRegister b)
{
    SIMDWriteNegativeMask(result1, a);
    SIMDWriteNegativeMask(result2, b);
}

// Runtime-initialised constants in the game image.
static const SIMDRegister DAT_1467337e0 = SIMDLoad(16.f);
static const SIMDRegister DAT_1467337f0 = SIMDLoad(4.f);
static const SIMDRegister DAT_146733820 = SIMDLoad(0.f, 1.f, 2.f, 3.f);

struct PackedScreenBounds
{
    PackedScreenBounds (void) : minX(0), minY(0), maxX(0), maxY(0) {}
    PackedScreenBounds (const Vector4i& v) : minX((UINT8)v.i), minY((UINT8)v.j), maxX((UINT8)v.k), maxY((UINT8)v.l) {}

    void set(const Vector4i& v) { minX = (UINT8)v.i; minY = (UINT8)v.j; maxX = (UINT8)v.k; maxY = (UINT8)v.l; }
    Vector4i getVector4i(void) const { return Vector4i(minX, minY, maxX, maxY); }
    int getArea(void) const { return ((int)maxX - (int)minX) * ((int)maxY - (int)minY); }
    bool operator==(const PackedScreenBounds& o) { return *(UINT32*)this == *(UINT32*)&o; }

    UINT8   minX;
    UINT8   minY;
    UINT8   maxX;
    UINT8   maxY;
};

class BlockRasterBuffer
{
public:
    enum
    {
        RectBlockWidthLog2      = 3,
        RectBlockHeightLog2     = 2,
        RectBlockWidth          = (1 << RectBlockWidthLog2),
        RectBlockHeight         = (1 << RectBlockHeightLog2),

        RasterBlockSizeLog2     = 2,
        RasterBlockSize         = 4,
        RasterBlocksTotalPerDim = 64 / RasterBlockSize,
        RasterBlocksTotal       = RasterBlocksTotalPerDim * RasterBlocksTotalPerDim,

        TileSizeLog2            = 4,
        TileSize                = (1 << TileSizeLog2),
        RasterBlocksPerTile     = TileSize / RasterBlockSize
    };

    BlockRasterBuffer(void) : m_blocks(NULL) {}

    UINT32* getBufferPtr(void) { return m_blocks; }
    bool isEmpty(void) const { return m_blocks == NULL; }
    Vector4i getBlockRect(void) const { return m_blockRect.getVector4i(); }
    int getNumRectBlocks(void) const { return m_blockRect.getArea(); }

    Vector4i getBounds(void) const
    {
        return Vector4i(
            m_blockRect.minX << RectBlockWidthLog2,
            m_blockRect.minY << RectBlockHeightLog2,
            m_blockRect.maxX << RectBlockWidthLog2,
            m_blockRect.maxY << RectBlockHeightLog2);
    }

    UMBRA_FORCE_INLINE UINT32* getRectBlockPtr(int blockX, int blockY) const
    {
        int     rectBlockStride = getRectBlockStride();
        int     localBlockY     = blockY - m_blockRect.minY;
        int     localBlockX     = blockX - m_blockRect.minX;
        return &m_blocks[localBlockY*rectBlockStride + localBlockX];
    }

    UMBRA_FORCE_INLINE UINT16* getRasterBlockPtr(int blockX, int blockY) const
    {
        UINT16* ptr                 = (UINT16*)m_blocks;
        int     rasterBlockStride   = getRasterBlockStride();
        int     localBlockY         = blockY - m_blockRect.minY;
        int     localBlockX         = blockX - 2*m_blockRect.minX;
        return &ptr[localBlockY*rasterBlockStride + localBlockX];
    }

    int getRectBlockStride(void) const { return (m_blockRect.maxX - m_blockRect.minX); }
    int getRasterBlockStride(void) const { return getRectBlockStride() * 2; }

private:
    PackedScreenBounds  m_blockRect;
    UINT32*             m_blocks;
};

template <int NumActivePlanes>
static UMBRA_FORCE_INLINE UINT32 rasterizePortalBlock(const SIMDRegister& blockC, const SIMDRegister& cxStep, const SIMDRegister& cyStep)
{
    // Is outside masks.
    SIMDRegister scan0Mask;
    SIMDRegister scan1Mask;
    SIMDRegister scan2Mask;
    SIMDRegister scan3Mask;

    // Apply plane tests to each scanline outside mask.
#define COMPUTE_PLANE_MASKS(PLANE_NDX) do { SIMDRegister scanC = SIMDReplicate(blockC, PLANE_NDX); SIMDRegister scanCYStep = SIMDReplicate(cyStep, PLANE_NDX); SIMDRegister cxOffsets = SIMDReplicate(cxStep, PLANE_NDX); SIMDRegister scan0C = SIMDMultiplyAdd(cxOffsets, DAT_146733820, scanC); SIMDRegister scan1C = SIMDAdd(scan0C, scanCYStep); SIMDRegister scan2C = SIMDAdd(scan1C, scanCYStep); SIMDRegister scan3C = SIMDAdd(scan2C, scanCYStep); if (PLANE_NDX == 0) { scan0Mask = scan0C; scan1Mask = scan1C; scan2Mask = scan2C; scan3Mask = scan3C; } else { scan0Mask = SIMDBitwiseAnd(scan0Mask, scan0C); scan1Mask = SIMDBitwiseAnd(scan1Mask, scan1C); scan2Mask = SIMDBitwiseAnd(scan2Mask, scan2C); scan3Mask = SIMDBitwiseAnd(scan3Mask, scan3C); } } while (0)

    COMPUTE_PLANE_MASKS(0);
    if (NumActivePlanes >= 2) COMPUTE_PLANE_MASKS(1);
    if (NumActivePlanes >= 3) COMPUTE_PLANE_MASKS(2);
    if (NumActivePlanes >= 4) COMPUTE_PLANE_MASKS(3);

#undef COMPUTE_PLANE_MASKS

    return SIMDExtract16Signs(scan0Mask, scan1Mask, scan2Mask, scan3Mask);
}

class RasterizerImpl
{
private:
    BlockRasterBuffer& buf;
    const BlockRasterBuffer& mask;
    Vector4i bounds;
    SIMDRegister cBase;
    SIMDRegister cxStep;
    SIMDRegister cyStep;

public:
    UMBRA_FORCE_INLINE RasterizerImpl(
        BlockRasterBuffer& buf,
        const BlockRasterBuffer& mask,
        const Vector4i& bounds)
        : buf(buf), mask(mask), bounds(bounds)
    {
    }

    UINT32 FUN_142922040(int blockXMin, int blockYMin, int blockXMax, int blockYMax);

private:
    RasterizerImpl(const RasterizerImpl&);
    RasterizerImpl& operator=(const RasterizerImpl&);

    struct BlockIterator
    {
        UMBRA_FORCE_INLINE BlockIterator(
            int x0, int y0, int x1, int y1,
            SIMDRegister cornerC, SIMDRegister blockXStep, SIMDRegister blockYStep,
            BlockRasterBuffer& dst, const BlockRasterBuffer& mask)
        {
            scanlineC = cornerC;
            currentC = cornerC;
            xStep = blockXStep;
            yStep = blockYStep;
            rowLen = x1 - x0;
            dstPtr = dst.getRasterBlockPtr(x0, y0);
            maskPtr = mask.getRasterBlockPtr(x0, y0);
            dstSkip = dst.getRasterBlockStride() - rowLen + 1;
            maskSkip = mask.getRasterBlockStride() - rowLen + 1;
            count = rowLen * (y1 - y0);
            leftInRow = --rowLen;
        }

        UMBRA_FORCE_INLINE void next()
        {
            if (!leftInRow)
            {
                leftInRow = rowLen;
                scanlineC = SIMDAdd(scanlineC, yStep);
                currentC = scanlineC;
                dstPtr += dstSkip;
                maskPtr += maskSkip;
            }
            else
            {
                --leftInRow;
                currentC = SIMDAdd(currentC, xStep);
                dstPtr++;
                maskPtr++;
            }
        }

        UINT16* dstPtr;
        const UINT16* maskPtr;
        SIMDRegister currentC;
        SIMDRegister scanlineC;
        SIMDRegister xStep;
        SIMDRegister yStep;
        int rowLen;
        int leftInRow;
        int dstSkip;
        int maskSkip;
        int count;
    };

    struct TileIterator
    {
        UMBRA_FORCE_INLINE TileIterator(
            int x0, int y0, int x1, int y1,
            SIMDRegister cBase, SIMDRegister cxStep, SIMDRegister cyStep)
        {
            int blockToTile = BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2;
            int tileXMin = x0 >> blockToTile;
            int tileXMax = (x1 + BlockRasterBuffer::RasterBlocksPerTile-1) >> blockToTile;
            int tileYMin = y0 >> blockToTile;
            int tileYMax = (y1 + BlockRasterBuffer::RasterBlocksPerTile-1) >> blockToTile;
            SIMDRegister xOfs = SIMDIntToFloat(SIMDLoad32(tileXMin));
            SIMDRegister yOfs = SIMDIntToFloat(SIMDLoad32(tileYMin));
            xStep = SIMDMultiply(cxStep, DAT_1467337e0);
            yStep = SIMDMultiply(cyStep, DAT_1467337e0);
            blockXStep = SIMDMultiply(cxStep, DAT_1467337f0);
            blockYStep = SIMDMultiply(cyStep, DAT_1467337f0);
            int xBlockOfs = x0 & (BlockRasterBuffer::RasterBlocksPerTile - 1);
            int yBlockOfs = y0 & (BlockRasterBuffer::RasterBlocksPerTile - 1);
            blockXStartOfs = SIMDMultiply(blockXStep, SIMDLoad((float)xBlockOfs));
            blockYStartOfs = SIMDMultiply(blockYStep, SIMDLoad((float)yBlockOfs));
            scanlineC = SIMDMultiplyAdd(yStep, yOfs, SIMDMultiplyAdd(xStep, xOfs, cBase));
            currentC = scanlineC;
            rowStart = tileXMin;
            rowEnd = tileXMax - 1;
            x = rowStart;
            y = tileYMin;
            count = (tileXMax - tileXMin) * (tileYMax - tileYMin);
            blockOfs = SIMDAdd(blockXStartOfs, blockYStartOfs);
        }

        UMBRA_FORCE_INLINE void next()
        {
            if (x == rowEnd)
            {
                scanlineC = SIMDAdd(scanlineC, yStep);
                currentC = scanlineC;
                blockOfs = blockXStartOfs;
                blockYStartOfs = SIMDZero();
                x = rowStart;
                y++;
            }
            else
            {
                currentC = SIMDAdd(currentC, xStep);
                blockOfs = blockYStartOfs;
                x++;
            }
        }

        SIMDRegister currentC;
        SIMDRegister scanlineC;
        SIMDRegister blockOfs;
        SIMDRegister xStep;
        SIMDRegister yStep;
        SIMDRegister blockXStep;
        SIMDRegister blockYStep;
        SIMDRegister blockXStartOfs;
        SIMDRegister blockYStartOfs;
        int rowStart;
        int rowEnd;
        int x;
        int y;
        int count;
    };

    UMBRA_FORCE_INLINE BlockIterator iterateBlocks(int x0, int y0, int x1, int y1,
        SIMDRegister xStep, SIMDRegister yStep, SIMDRegister cornerC)
    {
        return BlockIterator(x0, y0, x1, y1, cornerC, xStep, yStep, buf, mask);
    }

    UMBRA_FORCE_INLINE BlockIterator iterateBlocks(int x0, int y0, int x1, int y1)
    {
        SIMDRegister xOfs = SIMDIntToFloat(SIMDLoad32(x0));
        SIMDRegister yOfs = SIMDIntToFloat(SIMDLoad32(y0));
        SIMDRegister blockXStep = SIMDMultiply(cxStep, DAT_1467337f0);
        SIMDRegister blockYStep = SIMDMultiply(cyStep, DAT_1467337f0);
        SIMDRegister cornerC = SIMDMultiplyAdd(blockYStep, yOfs, SIMDMultiplyAdd(blockXStep, xOfs, cBase));
        return iterateBlocks(x0, y0, x1, y1, blockXStep, blockYStep, cornerC);
    }

    UMBRA_FORCE_INLINE TileIterator iterateTiles(int x0, int y0, int x1, int y1)
    {
        return TileIterator(x0, y0, x1, y1, cBase, cxStep, cyStep);
    }

    UMBRA_FORCE_INLINE UINT32 updateBlock(UINT16* dst, UINT32 mask, UINT32 portal)
    {
        UINT32 cur = *dst;
        UINT32 res = cur | (mask & portal);
        *dst = (UINT16)res;
        return res ^ cur;
    }

    UMBRA_FORCE_INLINE void computeNearFarOffsets(SIMDRegister& near_offset, SIMDRegister& far_offset, const SIMDRegister& blockXStep, const SIMDRegister& blockYStep)
    {
        SIMDRegister blockX = SIMDSub(blockXStep, cxStep);
        SIMDRegister blockY = SIMDSub(blockYStep, cyStep);
        SIMDRegister xNeg = SIMDCompareGT(SIMDZero(), cxStep);
        SIMDRegister yNeg = SIMDCompareGT(SIMDZero(), cyStep);
        near_offset = SIMDAdd(SIMDBitwiseAnd(blockX, xNeg), SIMDBitwiseAnd(blockY, yNeg));
        far_offset = SIMDAdd(SIMDBitwiseAndNot(blockX, xNeg), SIMDBitwiseAndNot(blockY, yNeg));
    }

    UMBRA_FORCE_INLINE UINT32 processRasterBlocks(BlockIterator& iter, const SIMDRegister& nearCornerOfs, const SIMDRegister& farCornerOfs)
    {
        UINT32 changedMask = 0;
        UINT32 srcMask = 0;
        // Dirty trick to avoid having to branch inside loop: we write the first UINT16 twice
        UINT16* dstPtr = iter.dstPtr;
        UINT32 portalMask = 0;
        int nearMask;
        int farMask;

        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        while (iter.count--)
        {
            UINT32 prevSrc = srcMask;
            UINT16* prevDst = dstPtr;
            UINT32 prevPortal = portalMask;
            srcMask = *iter.maskPtr;
            dstPtr = iter.dstPtr;

            bool isFullyOutside = (nearMask != FullNegativeMask);
            bool isFullyInside = (farMask == FullNegativeMask);
            SIMDRegister blockC = iter.currentC;

            // get negative masks for next block
            iter.next();
            SIMDWriteNegativeMask2(nearMask, farMask,
                SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

            // retrieve portalMask for current block
            if (isFullyOutside || !srcMask)
                portalMask = 0;
            else if (isFullyInside)
                portalMask = 0xFFFF;
            else
                portalMask = rasterizePortalBlock<4>(blockC, cxStep, cyStep);

            changedMask |= updateBlock(prevDst, prevSrc, prevPortal);
        }

        // loop footer
        changedMask |= updateBlock(dstPtr, srcMask, portalMask);
        return changedMask;
    }

    UMBRA_FORCE_INLINE UINT32 processTileBlocks(int blockXMin, int blockYMin, int blockXMax, int blockYMax)
    {
        TileIterator iter = iterateTiles(blockXMin, blockYMin, blockXMax, blockYMax);

        SIMDRegister nearCornerOfs, farCornerOfs;
        SIMDRegister nearCornerOfsBlock, farCornerOfsBlock;
        computeNearFarOffsets(nearCornerOfs, farCornerOfs, iter.xStep, iter.yStep);
        computeNearFarOffsets(nearCornerOfsBlock, farCornerOfsBlock, iter.blockXStep, iter.blockYStep);

        int nearMask, farMask;
        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        UINT32 changedMask = 0;
        while (iter.count--)
        {
            bool isFullyOutside = (nearMask != FullNegativeMask);
            bool isFullyInside = (farMask == FullNegativeMask);
            int xOfs = iter.x << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
            int yOfs = iter.y << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
            SIMDRegister blockC = SIMDAdd(iter.currentC, iter.blockOfs);

            iter.next();
            SIMDWriteNegativeMask2(nearMask, farMask,
                SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

            if (isFullyOutside)
                continue;

            int x0 = max2(blockXMin, xOfs);
            int y0 = max2(blockYMin, yOfs);
            int x1 = min2(blockXMax, xOfs + BlockRasterBuffer::RasterBlocksPerTile);
            int y1 = min2(blockYMax, yOfs + BlockRasterBuffer::RasterBlocksPerTile);

            if (isFullyInside)
            {
                x0 = x0 >> 1;
                x1 = (x1 + 1) >> 1;
                int rowLen = x1 - x0;
                int numRows = y1 - y0;
                UINT32* dstPtr = buf.getRectBlockPtr(x0, y0);
                const UINT32* maskPtr = mask.getRectBlockPtr(x0, y0);
                int dstSkip = buf.getRectBlockStride() - rowLen;
                int maskSkip = mask.getRectBlockStride() - rowLen;
                while (numRows--)
                {
                    int x = rowLen;
                    while (x--)
                    {
                        UINT32 dst = *dstPtr;
                        UINT32 res = dst | *maskPtr++;
                        changedMask |= (res ^ dst);
                        *dstPtr++ = res;
                    }
                    dstPtr += dstSkip;
                    maskPtr += maskSkip;
                }
            }
            else
            {
                BlockIterator blockIter = iterateBlocks(x0, y0, x1, y1, iter.blockXStep, iter.blockYStep, blockC);
                changedMask |= processRasterBlocks(blockIter, nearCornerOfsBlock, farCornerOfsBlock);
            }
        }

        return changedMask;
    }
};

UINT32 RasterizerImpl::FUN_142922040(int blockXMin, int blockYMin, int blockXMax, int blockYMax)
{
    TileIterator iter = iterateTiles(blockXMin, blockYMin, blockXMax, blockYMax);

    SIMDRegister nearCornerOfs, farCornerOfs;
    SIMDRegister nearCornerOfsBlock, farCornerOfsBlock;
    computeNearFarOffsets(nearCornerOfs, farCornerOfs, iter.xStep, iter.yStep);
    computeNearFarOffsets(nearCornerOfsBlock, farCornerOfsBlock, iter.blockXStep, iter.blockYStep);

    int nearMask, farMask;
    SIMDWriteNegativeMask2(nearMask, farMask,
        SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

    UINT32 changedMask = 0;
    while (iter.count--)
    {
        bool isFullyOutside = (nearMask != FullNegativeMask);
        bool isFullyInside = (farMask == FullNegativeMask);
        int xOfs = iter.x << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
        int yOfs = iter.y << (BlockRasterBuffer::TileSizeLog2 - BlockRasterBuffer::RasterBlockSizeLog2);
        SIMDRegister blockC = SIMDAdd(iter.currentC, iter.blockOfs);

        iter.next();
        SIMDWriteNegativeMask2(nearMask, farMask,
            SIMDAdd(iter.currentC, nearCornerOfs), SIMDAdd(iter.currentC, farCornerOfs));

        if (isFullyOutside)
            continue;

        int x0 = max2(blockXMin, xOfs);
        int y0 = max2(blockYMin, yOfs);
        int x1 = min2(blockXMax, xOfs + BlockRasterBuffer::RasterBlocksPerTile);
        int y1 = min2(blockYMax, yOfs + BlockRasterBuffer::RasterBlocksPerTile);

        if (isFullyInside)
        {
            x0 = x0 >> 1;
            x1 = (x1 + 1) >> 1;
            int rowLen = x1 - x0;
            int numRows = y1 - y0;
            UINT32* dstPtr = buf.getRectBlockPtr(x0, y0);
            const UINT32* maskPtr = mask.getRectBlockPtr(x0, y0);
            int dstSkip = buf.getRectBlockStride() - rowLen;
            int maskSkip = mask.getRectBlockStride() - rowLen;
            while (numRows--)
            {
                int x = rowLen;
                while (x--)
                {
                    UINT32 dst = *dstPtr;
                    UINT32 res = dst | *maskPtr++;
                    changedMask |= (res ^ dst);
                    *dstPtr++ = res;
                }
                dstPtr += dstSkip;
                maskPtr += maskSkip;
            }
        }
        else
        {
            BlockIterator blockIter = iterateBlocks(x0, y0, x1, y1, iter.blockXStep, iter.blockYStep, blockC);
            changedMask |= processRasterBlocks(blockIter, nearCornerOfsBlock, farCornerOfsBlock);
        }
    }

    return changedMask;
}

} // namespace Umbra
}   // namespace f4m_142922040
#pragma pop_macro("COMPUTE_PLANE_MASKS")
#pragma pop_macro("SIMDAdd")
#pragma pop_macro("SIMDBitwiseAnd")
#pragma pop_macro("SIMDBitwiseAndNot")
#pragma pop_macro("SIMDCompareGT")
#pragma pop_macro("SIMDExtract16Signs")
#pragma pop_macro("SIMDIntToFloat")
#pragma pop_macro("SIMDLoad32")
#pragma pop_macro("SIMDMultiply")
#pragma pop_macro("SIMDMultiplyAdd")
#pragma pop_macro("SIMDReplicate")
#pragma pop_macro("SIMDSub")
#pragma pop_macro("SIMDZero")
#pragma pop_macro("UMBRA_FORCE_INLINE")

// @f4 0x142922840
namespace f4m_142922840 {
// Q14: Use the startup values for both scales and the sample offsets.
static const __m128 DAT_1467337f0 = _mm_set1_ps(4.0f);                   // pixels per block
static const __m128 DAT_146733820 = _mm_setr_ps(0.0f, 1.0f, 2.0f, 3.0f); // sample offsets inside a block row
static const __m128 DAT_1467337e0 = _mm_set1_ps(16.0f);                  // pixels per tile

// PDB 1.10.155 names Umbra::RasterizerImpl::rasterize, BlockRasterBuffer, BlockIterator, TileIterator and
// processRasterBlocks. The other helper names, the field names and the layouts are not from the PDB. They are descriptive
// names, most of them carried over from the shared draft on the site that this version builds on.
namespace Umbra
{
    // Q14: Keep the vector operations inline and pass their inputs by reference.
    static __forceinline __m128 simdSub(const __m128& a, const __m128& b)
    {
        return _mm_sub_ps(a, b);
    }

    static __forceinline __m128 simdAndNot(const __m128& a, const __m128& b)
    {
        return _mm_andnot_ps(a, b);
    }

    static __forceinline __m128 simdLess(const __m128& a, const __m128& b)
    {
        return _mm_cmplt_ps(a, b);
    }

    static __forceinline __m128 simdZero()
    {
        return _mm_setzero_ps();
    }

    // Q14: Return the selected coordinate by reference, keeping the first on ties.
    template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
    template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

    struct BlockRasterBuffer
    {
        uint8_t m_minX;
        uint8_t m_minY;
        uint8_t m_maxX;
        uint8_t m_maxY;
        uint32_t m_unk04;
        uint16_t* m_blocks;

        int getWidth() const { return m_maxX - m_minX; }
        uint32_t* getBlockPair(int x, int y) const { return (uint32_t*)m_blocks + ((y - m_minY) * getWidth() - m_minX + x); }
        uint16_t* getBlock(int x, int y) const { return m_blocks + (x + 2 * ((y - m_minY) * getWidth() - m_minX)); }
    };

    class RasterizerImpl
    {
    public:
        struct BlockIterator
        {
            uint16_t* m_dst;
            const uint16_t* m_src;
            __m128 m_pos;
            __m128 m_rowPos;
            __m128 m_dx;
            __m128 m_dy;
            int m_lastColumn;
            int m_column;
            int m_dstSkip;
            int m_srcSkip;
            int m_count;

            __forceinline void next();
        };

        struct TileIterator
        {
            __m128 m_pos;
            __m128 m_rowPos;
            __m128 m_offset;
            __m128 m_tileDx;
            __m128 m_tileDy;
            __m128 m_blockDx;
            __m128 m_blockDy;
            __m128 m_columnOffset;
            __m128 m_rowOffset;
            int m_firstX;
            int m_lastX;
            int m_x;
            int m_y;
            int m_count;

            // Q14: Take the two gradients by value and the origin by reference.
            __forceinline TileIterator(int x0, int y0, int x1, int y1, const __m128& origin, __m128 dx, __m128 dy);
            __forceinline void next();
        };

        BlockRasterBuffer* m_target;
        BlockRasterBuffer* m_source;
        int m_x0;
        int m_y0;
        int m_x1;
        int m_y1;
        __m128 m_origin;
        __m128 m_dx;
        __m128 m_dy;

        bool rasterize();

    private:
        // Q14: Inline the three scans with four scalar limits and return each iterator by value.
        __forceinline BlockIterator getBlockIterator(int x0, int y0, int x1, int y1);
        __forceinline BlockIterator getBlockIterator(int x0, int y0, int x1, int y1, const __m128& dx, const __m128& dy, const __m128& pos);
        __forceinline TileIterator getTileIterator(int x0, int y0, int x1, int y1);
        // Q14: Keep tile and block bounds separate. Only the tile test replaces the X gradient in place.
        __forceinline void getExtents(__m128& mn, __m128& mx, const __m128& dx, const __m128& dy) const
        {
            __m128 negX = m_dx;
            __m128 farX = simdSub(dx, m_dx);
            __m128 farY = simdSub(dy, m_dy);
            __m128 negY = simdLess(m_dy, simdZero());
            negX = simdLess(negX, simdZero());
            mn = _mm_add_ps(_mm_and_ps(negX, farX), _mm_and_ps(negY, farY));
            mx = _mm_add_ps(simdAndNot(negX, farX), simdAndNot(negY, farY));
        }
        __forceinline void getBlockExtents(__m128& mn, __m128& mx, const __m128& dx, const __m128& dy) const
        {
            __m128 farX = simdSub(dx, m_dx);
            __m128 farY = simdSub(dy, m_dy);
            __m128 negY = simdLess(m_dy, simdZero());
            __m128 negX = simdLess(m_dx, simdZero());
            mn = _mm_add_ps(_mm_and_ps(negX, farX), _mm_and_ps(negY, farY));
            mx = _mm_add_ps(simdAndNot(negX, farX), simdAndNot(negY, farY));
        }
        __forceinline unsigned int getSampleMask(__m128 pos) const;
        struct Corners { __m128 mn, mx; };
        __forceinline unsigned int processRasterBlocks(BlockIterator& it, const __m128& start, const Corners& limits);
        __forceinline unsigned int processRasterBlocksExact(BlockIterator& it);
        __forceinline unsigned int rasterizeBlocks(int x0, int y0, int x1, int y1);
        __forceinline unsigned int rasterizeBlocksExact(int x0, int y0, int x1, int y1);
        __forceinline unsigned int rasterizeTiles(int x0, int y0, int x1, int y1);
    };

    static __forceinline __m128 splat(int i)
    {
        return _mm_cvtepi32_ps(_mm_set1_epi32(i));
    }

    void RasterizerImpl::BlockIterator::next()
    {
        if (m_column == 0)
        {
            m_column = m_lastColumn;
            m_rowPos = _mm_add_ps(m_rowPos, m_dy);
            m_dst += m_dstSkip;
            m_src += m_srcSkip;
            m_pos = m_rowPos;
        }
        else
        {
            m_column--;
            m_dst++;
            m_src++;
            m_pos = _mm_add_ps(m_pos, m_dx);
        }
    }

    // Q14: Update the position before resetting or advancing the column.
    void RasterizerImpl::TileIterator::next()
    {
        if (m_x == m_lastX)
        {
            m_y++;
            m_rowPos = _mm_add_ps(m_rowPos, m_tileDy);
            m_pos = m_rowPos;
            m_x = m_firstX;
            m_offset = m_columnOffset;
            m_rowOffset = simdZero();
        }
        else
        {
            m_pos = _mm_add_ps(m_pos, m_tileDx);
            m_x++;
            m_offset = m_rowOffset;
        }
    }

    RasterizerImpl::TileIterator::TileIterator(int x0, int y0, int x1, int y1, const __m128& origin, __m128 dx, __m128 dy)
    {
        int tx0 = x0 >> 2;
        int ty0 = y0 >> 2;
        int tx1 = (x1 + 3) >> 2;
        int ty1 = (y1 + 3) >> 2;
        // Q14: Broadcast both offsets first. Add the row and column offsets before saving them separately.
        __m128 subX = _mm_set1_ps((float)(x0 & 3));
        __m128 subY = _mm_set1_ps((float)(y0 & 3));
        m_tileDx = _mm_mul_ps(dx, DAT_1467337e0);
        m_tileDy = _mm_mul_ps(dy, DAT_1467337e0);
        m_blockDx = _mm_mul_ps(dx, DAT_1467337f0);
        m_blockDy = _mm_mul_ps(dy, DAT_1467337f0);
        const __m128 column = _mm_mul_ps(subX, m_blockDx);
        const __m128 row = _mm_mul_ps(subY, m_blockDy);
        m_rowPos = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat(tx0), m_tileDx), origin), _mm_mul_ps(splat(ty0), m_tileDy));
        m_pos = m_rowPos;
        m_offset = _mm_add_ps(row, column);
        m_columnOffset = column;
        m_rowOffset = row;
        m_firstX = tx0;
        m_lastX = tx1 - 1;
        m_x = tx0;
        m_y = ty0;
        m_count = (ty1 - ty0) * (tx1 - tx0);
    }

    RasterizerImpl::TileIterator RasterizerImpl::getTileIterator(int x0, int y0, int x1, int y1)
    {
        return TileIterator(x0, y0, x1, y1, m_origin, m_dx, m_dy);
    }

    RasterizerImpl::BlockIterator RasterizerImpl::getBlockIterator(int x0, int y0, int x1, int y1)
    {
        __m128 dx = _mm_mul_ps(m_dx, DAT_1467337f0);
        __m128 dy = _mm_mul_ps(m_dy, DAT_1467337f0);
        __m128 pos = _mm_add_ps(_mm_add_ps(_mm_mul_ps(splat(x0), dx), m_origin), _mm_mul_ps(splat(y0), dy));
        return getBlockIterator(x0, y0, x1, y1, dx, dy, pos);
    }

    RasterizerImpl::BlockIterator RasterizerImpl::getBlockIterator(int x0, int y0, int x1, int y1, const __m128& dx, const __m128& dy, const __m128& pos)
    {
        BlockIterator it;
        const BlockRasterBuffer* target = m_target;
        const BlockRasterBuffer* source = m_source;
        int width = x1 - x0;
        it.m_rowPos = pos;
        it.m_pos = pos;
        it.m_dx = dx;
        it.m_dy = dy;
        it.m_dst = target->getBlock(x0, y0);
        it.m_src = source->getBlock(x0, y0);
        // Q14: Read each pitch at its skip calculation and decrement the width after the area calculation.
        it.m_dstSkip = target->getWidth() * 2 - width + 1;
        it.m_srcSkip = source->getWidth() * 2 - width + 1;
        it.m_count = (y1 - y0) * width;
        --width;
        it.m_lastColumn = width;
        it.m_column = width;
        return it;
    }

    // Q14: Compute the first row in a lane helper, then advance each edge through the other three rows.
    template<int lane> static __forceinline __m128 firstRow(const __m128& pos, const __m128& dx)
    {
        __m128 across = _mm_shuffle_ps(dx, dx, lane);
        __m128 start = _mm_shuffle_ps(pos, pos, lane);
        return _mm_add_ps(_mm_mul_ps(across, DAT_146733820), start);
    }

    unsigned int RasterizerImpl::getSampleMask(__m128 pos) const
    {
        // Q14: Load both gradient pairs together. Reuse each vector for the second edge of its pair.
        __m128 ab = m_dy;
        __m128 cd = m_dy;
        const __m128 aStep = _mm_shuffle_ps(ab, ab, 0x00);
        const __m128 a0 = firstRow<0x00>(pos, m_dx);
        const __m128 a1 = _mm_add_ps(a0, aStep);
        const __m128 a2 = _mm_add_ps(a1, aStep);
        const __m128 a3 = _mm_add_ps(a2, aStep);
        ab = _mm_shuffle_ps(ab, ab, 0x55);
        const __m128 b0 = firstRow<0x55>(pos, m_dx);
        const __m128 b1 = _mm_add_ps(b0, ab);
        const __m128 b2 = _mm_add_ps(b1, ab);
        const __m128 b3 = _mm_add_ps(b2, ab);
        const __m128 cStep = _mm_shuffle_ps(cd, cd, 0xaa);
        const __m128 c0 = firstRow<0xaa>(pos, m_dx);
        const __m128 c1 = _mm_add_ps(c0, cStep);
        const __m128 c2 = _mm_add_ps(c1, cStep);
        const __m128 c3 = _mm_add_ps(c2, cStep);
        cd = _mm_shuffle_ps(cd, cd, 0xff);
        const __m128 d0 = firstRow<0xff>(pos, m_dx);
        const __m128 d1 = _mm_add_ps(d0, cd);
        const __m128 d2 = _mm_add_ps(d1, cd);
        const __m128 d3 = _mm_add_ps(d2, cd);
        // Q14: Intersect the four edges from left to right and pack the high row first.
        unsigned int row0 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a0, b0), c0), d0));
        unsigned int row1 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a1, b1), c1), d1));
        unsigned int row2 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a2, b2), c2), d2));
        unsigned int row3 = _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a3, b3), c3), d3));
        return (((row3 << 4 | row2) << 4 | row1) << 4) | row0;
    }

    // Q14: Pass the first position separately from the two bounds. Initialize source bits before the mask.
    unsigned int RasterizerImpl::processRasterBlocks(BlockIterator& it, const __m128& start, const Corners& limits)
    {
        unsigned int changed = 0;
        unsigned int bits = 0;
        unsigned int mask = 0;
        uint16_t* dst = it.m_dst;
        int minBits = _mm_movemask_ps(_mm_add_ps(start, limits.mn));
        int maxBits = _mm_movemask_ps(_mm_add_ps(start, limits.mx));
        while (it.m_count--)
        {
            unsigned int prevBits = bits;
            unsigned int prevMask = mask;
            uint16_t* prevDst = dst;
            dst = it.m_dst;
            bits = *it.m_src;
            __m128 pos = it.m_pos;
            bool rejected = minBits != 0xf;
            bool accepted = maxBits == 0xf;
            it.next();
            minBits = _mm_movemask_ps(_mm_add_ps(it.m_pos, limits.mn));
            maxBits = _mm_movemask_ps(_mm_add_ps(it.m_pos, limits.mx));
            if (rejected || !bits)
                mask = 0;
            else if (accepted)
                mask = 0xffff;
            else
                mask = getSampleMask(pos);
            unsigned int old = *prevDst;
            unsigned int merged = (prevMask & prevBits) | old;
            *prevDst = (uint16_t)merged;
            changed |= merged ^ old;
        }
        unsigned int old = *dst;
        unsigned int merged = (mask & bits) | old;
        *dst = (uint16_t)merged;
        return changed | (merged ^ old);
    }

    unsigned int RasterizerImpl::processRasterBlocksExact(BlockIterator& it)
    {
        __m128 pos = it.m_pos;
        unsigned int changed = 0;
        unsigned int mask = getSampleMask(pos);
        --it.m_count;
        while (it.m_count--)
        {
            unsigned int bits = *it.m_src;
            unsigned int prevMask = mask;
            uint16_t* dst = it.m_dst;
            it.next();
            mask = getSampleMask(it.m_pos);
            unsigned int old = *dst;
            unsigned int merged = (prevMask & bits) | old;
            *dst = (uint16_t)merged;
            changed |= merged ^ old;
        }
        unsigned int old = *it.m_dst;
        unsigned int merged = (*it.m_src & mask) | old;
        *it.m_dst = (uint16_t)merged;
        return changed | (merged ^ old);
    }

    unsigned int RasterizerImpl::rasterizeBlocksExact(int x0, int y0, int x1, int y1)
    {
        BlockIterator it = getBlockIterator(x0, y0, x1, y1);
        return processRasterBlocksExact(it);
    }

    unsigned int RasterizerImpl::rasterizeBlocks(int x0, int y0, int x1, int y1)
    {
        BlockIterator it = getBlockIterator(x0, y0, x1, y1);
        // Q14: Save the starting position before computing the spans. Finish both Y contributions before testing X.
        const __m128 first = it.m_pos;
        __m128 farX = simdSub(it.m_dx, m_dx);
        __m128 farY = simdSub(it.m_dy, m_dy);
        __m128 negY = simdLess(m_dy, simdZero());
        const __m128 minY = _mm_and_ps(negY, farY);
        const __m128 maxY = simdAndNot(negY, farY);
        __m128 negX = simdLess(m_dx, simdZero());
        Corners limits;
        limits.mn = _mm_add_ps(_mm_and_ps(negX, farX), minY);
        limits.mx = _mm_add_ps(simdAndNot(negX, farX), maxY);
        return processRasterBlocks(it, first, limits);
    }

    unsigned int RasterizerImpl::rasterizeTiles(int x0, int y0, int x1, int y1)
    {
        TileIterator tiles = getTileIterator(x0, y0, x1, y1);
        __m128 tileMin;
        __m128 tileMax;
        getExtents(tileMin, tileMax, tiles.m_tileDx, tiles.m_tileDy);
        __m128 blockMin, blockMax;
        getBlockExtents(blockMin, blockMax, tiles.m_blockDx, tiles.m_blockDy);
        // Q14: Group the block bounds after computing them in separate vectors.
        const Corners blocks = { blockMin, blockMax };
        int minBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMin));
        int maxBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMax));
        unsigned int changed = 0;
        while (tiles.m_count--)
        {
            bool rejected = minBits != 0xf;
            // Q14: Bind both coordinate products to temporary references before moving the iterator.
            const int& tx = tiles.m_x * 4;
            bool accepted = maxBits == 0xf;
            __m128 pos = _mm_add_ps(tiles.m_pos, tiles.m_offset);
            const int& ty = tiles.m_y * 4;
            tiles.next();
            minBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMin));
            maxBits = _mm_movemask_ps(_mm_add_ps(tiles.m_pos, tileMax));
            if (rejected)
                continue;
            int bx0 = max2(x0, tx);
            int by0 = max2(y0, ty);
            int bx1 = min2(x1, tx + 4);
            int by1 = min2(y1, ty + 4);
            if (accepted)
            {
                int px0 = bx0 >> 1;
                int width = ((bx1 + 1) >> 1) - px0;
                int height = by1 - by0;
                uint32_t* dst = m_target->getBlockPair(px0, by0);
                const uint32_t* src = m_source->getBlockPair(px0, by0);
                int dstSkip = m_target->getWidth() - width;
                int srcSkip = m_source->getWidth() - width;
                while (height--)
                {
                    for (int i = width; i; i--)
                    {
                        // Q14: Save the source word and read the destination directly for both operations.
                        uint32_t bits = *src++;
                        uint32_t merged = bits | *dst;
                        changed |= merged ^ *dst;
                        *dst++ = merged;
                    }
                    dst += dstSkip;
                    src += srcSkip;
                }
            }
            else
            {
                BlockIterator it = getBlockIterator(bx0, by0, bx1, by1, tiles.m_blockDx, tiles.m_blockDy, pos);
                changed |= processRasterBlocks(it, pos, blocks);
            }
        }
        return changed;
    }

    // src: PDB 1.10.155 0x142922840
    bool RasterizerImpl::rasterize()
    {
        int x0 = m_x0 >> 2;
        int y0 = m_y0 >> 2;
        int x1 = (m_x1 + 3) >> 2;
        int y1 = (m_y1 + 3) >> 2;
        int width = x1 - x0;
        int height = y1 - y0;
        int blocks = width * height;
        unsigned int changed;
        if (blocks > 10 && width != 1 && height != 1)
        {
            if (blocks <= 40)
                changed = rasterizeBlocks(x0, y0, x1, y1);
            else
                changed = rasterizeTiles(x0, y0, x1, y1);
        }
        else
            changed = rasterizeBlocksExact(x0, y0, x1, y1);
        return changed != 0;
    }
}
}   // namespace f4m_142922840
