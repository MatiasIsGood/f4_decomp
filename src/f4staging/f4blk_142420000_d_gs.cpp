// src/f4staging/f4blk_142420000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14242d1b0
namespace f4m_14242d1b0 {
// src: PC_PDB_2019 0x14242d1b0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, operator[])
    template <class Element, class Storage>
    class ArrayUnsafeBase
    {
    public:
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    template <class Element, int HeapTag>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int HeapTag>
    class ArrayUnsafe : public ArrayUnsafeBase<Element, AllocatorGH<Element, HeapTag> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators and their values)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 0x10,
            ImgSubpixelScale = 0x100,
            ImgSubpixelMask = 0xff,
            ImgSubpixelOffset = 0x80,
            ImgSubpixelInitial = 0x8000,
            ImgFilterShift = 14,
            ImgFilterScale = 0x4000,
            ImgFilterMask = 0x3fff,
            ImgMaxFilterRadius = 8
        };

        // src: PDB 1.10.155 (members, accessors)
        class ImageFilterLut
        {
        public:
            unsigned int GetDiameter() const { return Diameter; }
            int GetStart() const { return Start; }
            const short* GetWeightArray() const { return &WeightArray[0]; }

        private:
            float Radius;
            unsigned int Diameter;
            int Start;
            ArrayUnsafe<short, 2> WeightArray;
        };

        // src: PDB 1.10.155 (CopySrcPixel, Filter): four bytes per pixel in and out; forced inline as the library
        // declares them
        struct PixelFilterRGBA32
        {
            enum
            {
                SourceBytes = 4,
                TargetBytes = 4
            };

            static __forceinline void CopySrcPixel(unsigned char* output, const unsigned char* input)
            {
                output[0] = input[0];
                output[1] = input[1];
                output[2] = input[2];
                output[3] = input[3];
            }

            static __forceinline void Filter(unsigned char* output, const unsigned char* input, const short* table,
                                             int phase, int tapCount)
            {
                int total[4] = {ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2};

                for (;;)
                {
                    int factor = table[phase];
                    total[0] += factor * input[0];
                    total[1] += factor * input[1];
                    total[2] += factor * input[2];
                    total[3] += factor * input[3];
                    if (--tapCount == 0)
                        break;
                    phase += ImgSubpixelScale;
                    input += SourceBytes;
                }

                total[0] >>= ImgFilterShift;
                total[1] >>= ImgFilterShift;
                total[2] >>= ImgFilterShift;
                total[3] >>= ImgFilterShift;

                if (total[0] < 0)
                    total[0] = 0;
                if (total[1] < 0)
                    total[1] = 0;
                if (total[2] < 0)
                    total[2] = 0;
                if (total[3] < 0)
                    total[3] = 0;

                if (total[0] > 255)
                    total[0] = 255;
                if (total[1] > 255)
                    total[1] = 255;
                if (total[2] > 255)
                    total[2] = 255;
                if (total[3] > 255)
                    total[3] = 255;

                output[0] = (unsigned char)total[0];
                output[1] = (unsigned char)total[1];
                output[2] = (unsigned char)total[2];
                output[3] = (unsigned char)total[3];
            }
        };

        template <class PixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstInc, const unsigned char* pSrc,
                            unsigned int srcWidth, const int* srcCoordX, const PixelFilter& filter,
                            const ImageFilterLut& lut);

        // Resamples one row: each output pixel filters the source pixels under the window at its subpixel position.
        // Near the edges the window's pixels are gathered into tmpSrc with the edge pixel repeated.
        template <>
        void ResizeImageRow<PixelFilterRGBA32>(unsigned char* pDst, unsigned int dstWidth, int dstInc,
                                              const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoordX,
                                              const PixelFilterRGBA32& filter, const ImageFilterLut& lut)
        {
            unsigned int taps = lut.GetDiameter();
            int windowStart = lut.GetStart();
            const short* table = lut.GetWeightArray();

            unsigned int tap;
            unsigned int column;
            int position;
            int first;
            int sourceColumn;
            unsigned char tmpSrc[(ImgMaxFilterRadius * 2 + 2) * PixelFilterRGBA32::SourceBytes];

            // the window starts left of the source
            for (column = 0; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first >= 0)
                    break;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn < 0)
                        sourceColumn = 0;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window lies inside the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first + taps > srcWidth)
                    break;
                filter.Filter(pDst, pSrc + PixelFilterRGBA32::SourceBytes * first, table,
                              ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window ends right of the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn >= int(srcWidth))
                        sourceColumn = int(srcWidth) - 1;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }
        }
    }
}
}   // namespace f4m_14242d1b0
