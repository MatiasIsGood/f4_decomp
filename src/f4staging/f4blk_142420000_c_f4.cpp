// src/f4staging/f4blk_142420000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14242c120
namespace f4m_14242c120 {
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
            ImgSubpixelMask = ImgSubpixelScale - 1,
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

        // Scaleform::Render::ImageResizeFilter2x2<void (*)(unsigned char*, const unsigned char*, const unsigned char*,
        // const unsigned char*, const unsigned char*, int, int)> (src: PDB 1.10.155), a file-static instance of a
        // function template that the shared map does not name.
        // Resizes the image pSrc into pDst with a 2 x 2 filter: each destination pixel is made by filter from the four
        // source pixels around its centre and the centre's subpixel fractions, the source's edge pixels standing in
        // where the window falls outside it.
        void FUN_14242c120(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch, int dstBpp,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch, int srcBpp,
                           void (*filter)(unsigned char*, const unsigned char*, const unsigned char*,
                                          const unsigned char*, const unsigned char*, int, int))
        {
            ArrayUnsafe<int, 2> columnSource;
            columnSource.Resize(dstWidth);
            int column;
            int row;
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;

            // the source x of every destination column, in subpixels, measured from the left pixel's centre
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);
            for (column = 0; column < dstWidth; column++)
            {
                columnSource[column] = alongX.y() - ImgSubpixelOffset;
                ++alongX;
            }

            firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
            LinearInterpolator alongY(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

            unsigned char* rowStart = pDst;

            for (row = 0; row < dstHeight; row++)
            {
                int rowFraction = alongY.y() - ImgSubpixelOffset;
                int sourceRow = rowFraction >> ImgSubpixelShift;
                rowFraction &= ImgSubpixelMask;

                const unsigned char* upperLine = (sourceRow < 0) ? pSrc : pSrc + srcPitch * sourceRow;
                ++sourceRow;
                if (sourceRow >= srcHeight)
                {
                    sourceRow = srcHeight - 1;
                }
                const unsigned char* lowerLine = pSrc + srcPitch * sourceRow;

                unsigned char* target = rowStart;
                int sourceColumn;
                int columnFraction;
                int leftOffset;
                int rightOffset;

                // columns left of the source: its first pixels
                for (column = 0; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column];
                    sourceColumn = columnFraction >> ImgSubpixelShift;
                    columnFraction &= ImgSubpixelMask;
                    if (sourceColumn >= 0)
                    {
                        break;
                    }
                    filter(target, upperLine, upperLine, lowerLine, lowerLine, columnFraction, rowFraction);
                    target += dstBpp;
                }

                // columns inside the source
                int lastColumn = srcWidth - 1;
                for (; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column];
                    sourceColumn = columnFraction >> ImgSubpixelShift;
                    columnFraction &= ImgSubpixelMask;
                    if (sourceColumn >= lastColumn)
                    {
                        break;
                    }
                    leftOffset = sourceColumn * srcBpp;
                    rightOffset = (sourceColumn + 1) * srcBpp;
                    filter(target, upperLine + leftOffset, upperLine + rightOffset, lowerLine + leftOffset,
                           lowerLine + rightOffset, columnFraction, rowFraction);
                    target += dstBpp;
                }

                // columns right of the source: its last pixels
                upperLine += (srcWidth - 1) * srcBpp;
                lowerLine += (srcWidth - 1) * srcBpp;
                for (; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column] & ImgSubpixelMask;
                    filter(target, upperLine, upperLine, lowerLine, lowerLine, columnFraction, rowFraction);
                    target += dstBpp;
                }

                ++alongY;
                rowStart += dstPitch;
            }
        }
    }
}
}   // namespace f4m_14242c120
