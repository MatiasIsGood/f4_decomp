// src/f4staging/f4blk_142420000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14242d760
namespace f4m_14242d760 {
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

        struct PixelFilterGray8
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterGray8,Scaleform::Render::PixelFilterGray8> (src: PC_PDB_2019 0x14242d760)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary: the first pass filters
        // each source row and writes it down a column of the temporary, the second filters down the source
        // columns held in the temporary and writes each destination column.
        void FUN_14242d760(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterGray8& filter1, const PixelFilterGray8& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterGray8>(transposed, dstWidth, srcHeight, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed++;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterGray8>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                 &columnSource[0], filter2, lut);
                transposed += srcHeight;
                pDst++;
            }
        }
    }
}
}   // namespace f4m_14242d760

// @f4 0x14242da90
namespace f4m_14242da90 {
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

        struct PixelFilterRGB24
        {
        };

        struct PixelFilterRGB24toRGBA32
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGB24,Scaleform::Render::PixelFilterRGB24> (src: PC_PDB_2019 0x14242da90)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary holding three bytes per
        // pixel: the first pass filters each source row and writes it down a column of the temporary, the
        // second filters down the source columns held in the temporary and writes each destination column
        // as three bytes per pixel.
        void FUN_14242da90(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGB24& filter1, const PixelFilterRGB24& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight * 3);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(transposed, dstWidth, srcHeight * 3, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed += 3;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                         &columnSource[0], filter2, lut);
                transposed += srcHeight * 3;
                pDst += 3;
            }
        }
    }
}
}   // namespace f4m_14242da90

// @f4 0x14242ddd0
namespace f4m_14242ddd0 {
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

        struct PixelFilterRGB24
        {
        };

        struct PixelFilterRGB24toRGBA32
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGB24,Scaleform::Render::PixelFilterRGB24toRGBA32> (src: PC_PDB_2019 0x14242ddd0)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary holding three bytes per
        // pixel: the first pass filters each source row and writes it down a column of the temporary, the
        // second filters down the source columns held in the temporary and writes each destination column
        // as four bytes per pixel.
        void FUN_14242ddd0(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGB24& filter1, const PixelFilterRGB24toRGBA32& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight * 3);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(transposed, dstWidth, srcHeight * 3, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed += 3;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGB24toRGBA32>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                         &columnSource[0], filter2, lut);
                transposed += srcHeight * 3;
                pDst += 4;
            }
        }
    }
}
}   // namespace f4m_14242ddd0
