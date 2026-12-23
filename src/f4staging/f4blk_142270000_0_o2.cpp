// src/f4staging/f4blk_142270000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142270790
namespace f4m_142270790 {
// src: PC_PDB_2019 0x142270790
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    static int CompareNoCase(const char* a, const char* b);
};

namespace Render { namespace Text {

class FontHandle;

class TextFormat
{
public:
    enum
    {
        Format_Bold = 0x1,
        Format_Italic = 0x2,
        PresentMask_FontName = 0x4,
        PresentMask_FontHandle = 0x800
    };
    char pad[0x10];
    String FontName;              // +0x10
    char pad18[0x20];
    FontHandle* pFontHandle;      // +0x38
    char pad40[8];
    unsigned char FormatFlags;    // +0x48
    char pad49;
    unsigned short PresentMask;   // +0x4a

    bool IsFontNameSet() const { return (PresentMask >> 2) & 1; }
    bool IsFontHandleSet() const { return (PresentMask >> 11) & 1; }
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }

    bool IsFontSame(const TextFormat& fmt) const;
};

bool TextFormat::IsFontSame(const TextFormat& fmt) const
{
    return ((IsFontNameSet() && fmt.IsFontNameSet() && String::CompareNoCase(FontName.ToCStr(), fmt.FontName.ToCStr()) == 0) ||
            (IsFontHandleSet() && fmt.IsFontHandleSet() && pFontHandle == fmt.pFontHandle)) &&
           IsBold() == fmt.IsBold() && IsItalic() == fmt.IsItalic();
}

} } }
}   // namespace f4m_142270790

// @f4 0x142270840
namespace f4m_142270840 {
// src: PC_PDB_2019 0x142270840 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (members, HeapType, GetData, ToCStr, CompareNoCase)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };

        DataDesc* GetData() const
        {
            DataDescUnion bits;
            bits.pData = pData;
            bits.HeapTypeBits = bits.HeapTypeBits & ~(unsigned __int64)HT_Mask;
            return bits.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        static int CompareNoCase(const char*, const char*);
        int CompareNoCase(const String& str) const { return CompareNoCase(GetData()->Data, str.ToCStr()); }

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (base, member)
    class StringDH : public String
    {
    public:
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            class Allocator;
            class HTMLImageTagDesc;
            class FontHandle;

            // src: PDB 1.10.155 (FixpToPixels)
            template <class T>
            inline T FixpToPixels(T x)
            {
                return (T)(x / 20);
            }

            template <>
            inline float FixpToPixels(float x)
            {
                return x * 0.05f;
            }

            // src: PDB 1.10.155 (members, flags, accessors, IsHTMLFontTagSame)
            class TextFormat
            {
            public:
                enum
                {
                    Format_Kerning = 0x8
                };

                enum
                {
                    PresentMask_FontList = 0x4,
                    PresentMask_FontHandle = 0x800
                };

                bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }
                unsigned int GetColor32() const { return ColorV; }
                unsigned char GetAlpha() const { return (unsigned char)((ColorV >> 24) & 0xff); }
                float GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
                float GetFontSize() const { return FixpToPixels((float)FontSize); }
                bool IsFontListSet() const { return (PresentMask & PresentMask_FontList) != 0; }
                bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }

                bool IsHTMLFontTagSame(const TextFormat& fmt) const;

                Allocator* pAllocator;
                unsigned int RefCount;
                StringDH FontList;
                StringDH Url;
                Ptr<HTMLImageTagDesc> pImageDesc;
                Ptr<FontHandle> pFontHandle;
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // same font (by name or handle), colour, alpha, size, kerning and letter spacing
            bool TextFormat::IsHTMLFontTagSame(const TextFormat& fmt) const
            {
                bool sameFont = (IsFontListSet() && fmt.IsFontListSet() && FontList.CompareNoCase(fmt.FontList) == 0) ||
                                (IsFontHandleSet() && fmt.IsFontHandleSet() &&
                                 pFontHandle.pObject == fmt.pFontHandle.pObject);
                return sameFont && (GetColor32() & 0xffffffu) == (fmt.GetColor32() & 0xffffffu) &&
                       GetAlpha() == fmt.GetAlpha() && GetFontSize() == fmt.GetFontSize() &&
                       IsKerning() == fmt.IsKerning() && GetLetterSpacing() == fmt.GetLetterSpacing();
            }
        }
    }
}
}   // namespace f4m_142270840

// @f4 0x142270a40
namespace f4m_142270a40 {
void* FUN_142124f30(void* object);

struct FlaggedObject_142270a40
{
    uint8_t unk00[0x20];
    uint8_t sub[0x2a];   
    uint16_t flags;      
};

bool FUN_142270a40(FlaggedObject_142270a40* object)
{
    if ((object->flags & 0x100) != 0)
    {
        if (FUN_142124f30(&object->sub) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_142270a40
