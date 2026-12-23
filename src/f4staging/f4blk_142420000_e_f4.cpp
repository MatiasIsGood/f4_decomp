// src/f4staging/f4blk_142420000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14242e110
namespace f4m_14242e110 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                DAT_146577eb0->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class ImageFilterLut;
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelScale = 1 << ImgSubpixelShift,
            ImgSubpixelOffset = ImgSubpixelScale / 2
        };

        // src: PDB 1.10.155 (members, methods, the constructor's parameters): steps from y1 to y2 in count equal
        // integer steps, spreading the remainder over the steps
        class LinearInterpolator
        {
        public:
            LinearInterpolator(int y1, int y2, int count)
                : Cnt(count), Lft((y2 - y1) / count), Rem((y2 - y1) % count), m_y(y1)
            {
                Mod = Rem;
                if (Mod <= 0)
                {
                    Mod += count;
                    Rem += count;
                    Lft--;
                }
                Mod -= count;
            }

            void operator++()
            {
                Mod += Rem;
                m_y += Lft;
                if (Mod > 0)
                {
                    Mod -= Cnt;
                    m_y++;
                }
            }

            int y() const { return m_y; }

        private:
            int Cnt;
            int Lft;
            int Rem;
            int Mod;
            int m_y;
        };

        struct PixelFilterRGBA32;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstPitch,
                            const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // src: PDB 1.10.155 (function name)
        // Fills coords with the source coordinate of every destination step in subpixels.
        static void CreateResizeInterpolationArray(ArrayUnsafe<int, 2>& coords, int dstWidth, int srcWidth)
        {
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);
            int column;

            coords.Resize(dstWidth);
            for (column = 0; column < dstWidth; column++)
            {
                coords[column] = alongX.y() - ImgSubpixelOffset;
                ++alongX;
            }
        }

        template <class TSourceFilter, class TDestFilter>
        void ResizeImageTwoPass(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                                const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                                const TSourceFilter& filter1, const TDestFilter& filter2,
                                const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGBA32,Scaleform::Render::PixelFilterRGBA32> (src: PC_PDB_2019 0x14242e110)
        // Resizes the image in two filtered passes through a transposed temporary image: the first pass
        // filters each source row into the temporary, the second filters each temporary column into the
        // destination.
        template <>
        void ResizeImageTwoPass<PixelFilterRGBA32, PixelFilterRGBA32>(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGBA32& filter1, const PixelFilterRGBA32& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> coords;
            ArrayUnsafe<unsigned char, 2> tempImage;
            int row;

            tempImage.Resize(dstWidth * srcHeight * 4);
            unsigned char* tempRow = &tempImage[0];

            CreateResizeInterpolationArray(coords, dstWidth, srcWidth);
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGBA32>(tempRow, dstWidth, srcHeight * 4, pSrc, srcWidth,
                                                 &coords[0], filter1, lut);
                pSrc += srcPitch;
                tempRow += 4;
            }

            tempRow = &tempImage[0];
            CreateResizeInterpolationArray(coords, dstHeight, srcHeight);
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGBA32>(pDst, dstHeight, dstPitch, tempRow, srcHeight,
                                                 &coords[0], filter2, lut);
                tempRow += srcHeight * 4;
                pDst += 4;
            }
        }
    }
}
}   // namespace f4m_14242e110
