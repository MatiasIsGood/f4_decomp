// src/f4staging/f4blk_142300000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14230fc20
namespace f4m_14230fc20 {
// src: PC_PDB_2019 0x14230fc20 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (member, GetHeap)
    class StringDH
    {
    public:
        MemoryHeap* GetHeap() const { return pHeap; }

        uint8_t unknown000[0x8];
        MemoryHeap* pHeap;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, FontFlags, flag helpers)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_CodePage_Mask = 0x300,
                FF_CodePage_Unicode = 0,
                FF_CodePage_Ansi = 0x100,
                FF_CodePage_ShiftJis = 0x200,
                FF_WideCodes = 0x4000
            };

            virtual ~Font();

            bool IsItalic() const { return (Flags & FF_Italic) != 0; }
            bool IsBold() const { return (Flags & FF_Bold) != 0; }
            FontFlags GetCodePage() const { return FontFlags(Flags & FF_CodePage_Mask); }

            void SetItalic(bool italic)
            {
                if (italic)
                {
                    Flags |= FF_Italic;
                }
                else
                {
                    Flags &= ~FF_Italic;
                }
            }

            void SetBold(bool bold)
            {
                if (bold)
                {
                    Flags |= FF_Bold;
                }
                else
                {
                    Flags &= ~FF_Bold;
                }
            }

            void SetCodePage(FontFlags codePage)
            {
                Flags = (Flags & ~FF_CodePage_Mask) | (codePage & FF_CodePage_Mask);
            }

            void SetWideCodes(bool wide)
            {
                if (wide)
                {
                    Flags |= FF_WideCodes;
                }
                else
                {
                    Flags &= ~FF_WideCodes;
                }
            }

            uint8_t unknown008[0x14];
            unsigned int Flags;
            uint8_t unknown020[0x18];
        };
    }

    namespace GFx
    {
        class Stream;

        // src: PDB 1.10.155 (enum values)
        enum TagType
        {
            Tag_DefineFontInfo = 13,
            Tag_DefineFontInfo2 = 0x3e
        };

        template <class T> class LogBase;

        // src: PDB 1.10.155 (slot 0, LogParse)
        template <>
        class LogBase<Stream>
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (base, members, readers)
        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }

            bool EnsureBufferSize1()
            {
                Align();
                if (int(DataSize) - int(Pos) < 1)
                {
                    return PopulateBuffer1();
                }
                return true;
            }

            unsigned char ReadU8()
            {
                EnsureBufferSize1();
                return pBuffer[Pos++];
            }

            char* ReadStringWithLength(MemoryHeap* heap);
            bool IsVerboseParse() const;
            MemoryHeap* GetHeap() const { return FileName.GetHeap(); }

            uint8_t unknown008[0x21];
            unsigned char UnusedBits;
            uint8_t unknown02a[0x6];
            StringDH FileName;
            uint8_t unknown040[0xc];
            unsigned int Pos;
            unsigned int DataSize;
            uint8_t unknown054[0xc];
            unsigned char* pBuffer;

        private:
            bool PopulateBuffer1();
        };

        // src: PDB 1.10.155 (base, member)
        class FontData : public Render::Font
        {
        public:
            void ReadFontInfo(Stream* in, TagType tagType);

        private:
            void ReadCodeTable(Stream* in);

        public:
            char* Name;
        };

        void FontData::ReadFontInfo(Stream* in, TagType tagType)
        {
            if (Name)
            {
                DAT_146577eb0->Free(Name);
                Name = 0;
            }
            Name = in->ReadStringWithLength(in->GetHeap());

            unsigned char fontFlags = in->ReadU8();
            unsigned char language = 0;
            if (tagType == Tag_DefineFontInfo2)
            {
                language = in->ReadU8();
            }

            if (fontFlags & 0x10)
            {
                SetCodePage(FF_CodePage_ShiftJis);
            }
            else if (fontFlags & 0x08)
            {
                SetCodePage(FF_CodePage_Ansi);
            }
            else
            {
                SetCodePage(FF_CodePage_Unicode);
            }
            SetItalic((fontFlags & 0x04) != 0);
            SetBold((fontFlags & 0x02) != 0);
            SetWideCodes((fontFlags & 0x01) != 0);

            if (in->IsVerboseParse())
            {
                if (tagType == Tag_DefineFontInfo)
                {
                    in->LogParse("reading DefineFontInfo\n");
                }
                else
                {
                    in->LogParse("reading DefineFontInfo2\n");
                }
                in->LogParse("  Name = %s\n", Name ? Name : "(none)");

                const char* codePageName = "Unicode";
                if (GetCodePage() == FF_CodePage_ShiftJis)
                {
                    codePageName = "ShiftJIS";
                }
                else if (GetCodePage() == FF_CodePage_Ansi)
                {
                    codePageName = "ANSI";
                }
                in->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageName, IsItalic(), IsBold());
                if (tagType == Tag_DefineFontInfo2)
                {
                    in->LogParse("  LangCode = %d\n", language);
                }
            }

            ReadCodeTable(in);
        }
    }
}
}   // namespace f4m_14230fc20

// @f4 0x14230fe10
namespace f4m_14230fe10 {
extern const uint8_t DAT_142ee9a08[];   // extra byte count by low nibble of the first byte

struct PageTable_14230fe10
{
    char pad00[0x20];
    uint8_t** pages;        // 0x20
};

struct Reader_14230fe10
{
    PageTable_14230fe10* table;

    uint8_t ReadByte(uint32_t position)
    {
        return table->pages[position >> 12][position & 0xfff];
    }
};

// Copies one variable-length record starting at position into out; returns its length.
uint32_t FUN_14230fe10(Reader_14230fe10* reader, uint32_t position, uint8_t* out)
{
    uint8_t first = reader->ReadByte(position++);
    *out++ = first;
    uint32_t extra = DAT_142ee9a08[first & 0xf];
    for (uint32_t i = 0; i < extra; ++i)
        *out++ = reader->ReadByte(position++);
    return extra + 1;
}
}   // namespace f4m_14230fe10

// @f4 0x14230fea0
namespace f4m_14230fea0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" const unsigned char DAT_142ee9bc0[16];

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    const T& operator[](size_t index) const { return Data[index]; }
    T* Data;
    size_t Size;
};

namespace Render {
class PathDataPackerTypes {};

template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes {
public:
    unsigned ReadRawEdge_14230fea0(unsigned pos, unsigned char* data) const;
    const ContainerType* Data;
};

// src: PC_PDB_2019 0x14230fea0
template <>
unsigned PathDataDecoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::ReadRawEdge_14230fea0(unsigned pos, unsigned char* data) const
{
    unsigned i;
    data[0] = (*Data)[pos++];
    unsigned nb = DAT_142ee9bc0[data[0] & 0xF];
    ++data;
    for (i = 0; i < nb; ++i) {
        *data++ = (*Data)[pos++];
    }
    return nb + 1;
}
}
}
}   // namespace f4m_14230fea0
