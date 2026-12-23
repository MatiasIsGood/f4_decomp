// src/f4staging/f4blk_142430000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1424306d0
namespace f4m_1424306d0 {
// src: PC_PDB_2019 0x1424306d0 (function name, class names, template arguments)
// src: PDB 1.10.155 (members, method and parameter names, layouts, base classes)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH_POD
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T Element;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, Resize); the shared symbol map names Resize for both instances used here
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void Resize(unsigned __int64 newSize);
    };

    // src: PDB 1.10.155 (member, Resize, operator[])
    template <class Storage>
    class ArrayBase
    {
    public:
        void Resize(unsigned __int64 newSize) { Data.Resize(newSize); }
        typename Storage::Element& operator[](unsigned __int64 index) { return Data.Data[index]; }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetPixel, CopySpanTo): a rectangle of an 8-bit image, read
        // and written column by column (its columns are the blur's rows)
        class ImgBlurWrapperY
        {
        public:
            unsigned GetWidth() const { return H; }
            unsigned GetHeight() const { return W; }
            unsigned char GetPixel(unsigned column, unsigned row) const { return Img[Pitch * (Sy + column) + Sx + row]; }

            void CopySpanTo(unsigned column, unsigned row, unsigned count, const unsigned char* source)
            {
                unsigned char* pixel = Img + Pitch * (Sy + column) + Sx + row;
                do
                {
                    *pixel = *source++;
                    pixel += Pitch;
                } while (--count);
            }

        private:
            unsigned char* Img;
            unsigned Pitch;
            unsigned Sx;
            unsigned Sy;
            unsigned W;
            unsigned H;
        };

        template <class Image, class SumArray, class ByteArray>
        void RecursiveBlur(Image& img, float radius, SumArray& sum, ByteArray& buf);

        // A recursive Gaussian blur of the image along its columns: each row runs forward through the third-order filter
        // into the sum buffer, padded on both sides, then backward into the byte buffer, which is copied back.
        template <>
        void RecursiveBlur<ImgBlurWrapperY, ArrayLH_POD<float, 2, ArrayDefaultPolicy>,
                           ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(
            ImgBlurWrapperY& img, float radius, ArrayLH_POD<float, 2, ArrayDefaultPolicy>& sum,
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>& buf)
        {
            if (radius < 0.62f)
                radius = 0.62f;

            int width = img.GetWidth();
            int height = img.GetHeight();
            int margin = int(ceilf(radius)) + 3;
            int column, row;

            // the filter's coefficients for this radius
            float sigma = radius * 0.5f;
            float scale = (sigma < 2.5f) ?
                          3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) :
                          0.98711f * sigma - 0.96330f;

            float scale2 = scale * scale;
            float scale3 = scale2 * scale;

            float norm = 1.0f / (1.578250f + 2.444130f * scale + 1.428100f * scale2 + 0.422205f * scale3);
            float back1 = 2.44413f * scale + 2.85619f * scale2 + 1.26661f * scale3;
            float back2 = -1.42810f * scale2 + -1.26661f * scale3;
            float back3 = 0.422205f * scale3;

            float gain = 1.0f - (back1 + back2 + back3) * norm;

            back1 *= norm;
            back2 *= norm;
            back3 *= norm;

            sum.Resize(width + 2 * margin);
            buf.Resize(width + 2 * margin);

            for (row = 0; row < height; row++)
            {
                float out0 = 0, out1 = 0, out2 = 0, out3 = 0;

                for (column = 0; column < margin; ++column)
                    sum[column] = 0;

                // forward
                for (column = 0; column < width; ++column)
                {
                    out0 = sum[column + margin] = gain * img.GetPixel(column, row) + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                for (column = 0; column < margin; ++column)
                {
                    out0 = sum[column + width + margin] = back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                }

                out0 = out1 = out2 = out3 = 0;

                // backward, rounded into the byte buffer
                for (column = width + margin + margin - 1; column >= margin; --column)
                {
                    out0 = gain * sum[column] + back1 * out1 + back2 * out2 + back3 * out3;
                    out3 = out2;
                    out2 = out1;
                    out1 = out0;
                    buf[column] = (unsigned char)(out0 + 0.5f);
                }
                img.CopySpanTo(0, row, width, &buf[margin]);
            }
        }
    }
}
}   // namespace f4m_1424306d0

// @f4 0x142430e10
namespace f4m_142430e10 {
namespace Scaleform
{
namespace Render
{
struct FontCacheHandle;  // src: PDB 1.10.155

struct VectorGlyphKey  // src: PDB 1.10.155
{
    FontCacheHandle* pFont;       // 0x00
    unsigned __int16 GlyphIndex;  // 0x08
    unsigned __int8 HintedVector; // 0x0A
    unsigned __int8 HintedRaster; // 0x0B
    unsigned __int16 Flags;       // 0x0C
    unsigned __int16 Outline;     // 0x0E
};

struct VectorGlyphShape  // src: PDB 1.10.155
{
    char pad0[0x38];
    VectorGlyphKey Key;  // 0x38
};
} // namespace Render

struct VectorGlyphShapePtr  // src: PDB 1.10.155
{
    Render::VectorGlyphShape* pObject;
};

struct HashsetCachedEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    VectorGlyphShapePtr Value;     // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;         // 0x00
    unsigned __int64 SizeMask;           // 0x08
    HashsetCachedEntry Entries[1];       // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

void FUN_142433a40(Scaleform::HashsetCachedEntry* entry);  // Clear
void FUN_142431530(Scaleform::HashsetCachedEntry* entry, const Scaleform::HashsetCachedEntry* src);  // constructor

// RemoveAlt: erase the entry whose key matches, relinking its collision chain.  // src: PC_PDB_2019 0x142430e10
void FUN_142430e10(Scaleform::HashSetBase* self, Scaleform::Render::VectorGlyphShape* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return;

    Scaleform::Render::VectorGlyphShape* shape = key;
    const Scaleform::Render::VectorGlyphKey& glyphKey = shape->Key;
    unsigned __int64 hash = (unsigned __int64)glyphKey.pFont
        ^ ((unsigned __int64)glyphKey.pFont >> 6)
        ^ glyphKey.GlyphIndex
        ^ glyphKey.HintedVector
        ^ glyphKey.HintedRaster
        ^ glyphKey.Flags
        ^ (unsigned __int64)glyphKey.Outline;
    hash &= pTable->SizeMask;

    Scaleform::HashsetCachedEntry* entry = &pTable->Entries[hash];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hash)
        return;

    unsigned __int64 target = hash;
    unsigned __int64 prev = (unsigned __int64)-1;
    while (entry->HashValue != target || entry->Value.pObject != shape)
    {
        prev = hash;
        hash = entry->NextInChain;
        if (hash == (unsigned __int64)-1)
            return;
        entry = &pTable->Entries[hash];
    }

    if (target == hash)
    {
        if (entry->NextInChain != (unsigned __int64)-1)
        {
            Scaleform::HashsetCachedEntry* nextEntry = &pTable->Entries[entry->NextInChain];
            FUN_142433a40(entry);
            FUN_142431530(entry, nextEntry);
            entry = nextEntry;
        }
    }
    else
    {
        pTable->Entries[prev].NextInChain = entry->NextInChain;
    }

    FUN_142433a40(entry);
    --self->pTable->EntryCount;
}
}   // namespace f4m_142430e10
