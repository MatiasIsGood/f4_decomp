// src/f4staging/f4blk_142450000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142455720
namespace f4m_142455720 {
// src: PC_PDB_2019 0x142455720 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, constructor, destructor, GetSize, AppendChar, AppendString, ToCStr)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* = DAT_146577eb0);
        ~StringBuffer();

        unsigned __int64 GetSize() const { return Size; }
        const char* ToCStr() const { return pData ? pData : ""; }

        void AppendChar(unsigned long);
        void AppendString(const wchar_t*, __int64);

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Item, int Id, class Growth>
    class Array
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Item& operator[](unsigned __int64 index) const { return Data[index]; }

        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (SetFontList)
            class TextFormat
            {
            public:
                void SetFontList(const char*, unsigned __int64);

                uint8_t unknown000[0x50];
            };

            // src: PDB 1.10.155 (member, size)
            struct Style
            {
                TextFormat mTextFormat;
                uint8_t unknown050[0x28];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, TokenType)
            template <class Ch>
            struct CSSToken
            {
                enum TokenType
                {
                    TT_Name = 0,
                    TT_QString = 1,
                    TT_WhiteSpace = 2,
                    TT_Comma = 5
                };

                TokenType Type;
                const Ch* pBase;
                unsigned __int64 Length;
            };

            template <class Ch> class TextStyleParserHandler;

            // src: PDB 1.10.155 (HandleFontFamily; size)
            template <>
            class TextStyleParserHandler<wchar_t>
            {
            private:
                void HandleFontFamily(const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                                      const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value);

                uint8_t unknown000[0x10];
            };

            // the comma-separated font names of a font-family value become every style's font list
            void TextStyleParserHandler<wchar_t>::HandleFontFamily(
                const Array<Render::Text::Style*, 2, ArrayDefaultPolicy>& styles,
                const Array<CSSToken<wchar_t>, 2, ArrayDefaultPolicy>& value)
            {
                typedef CSSToken<wchar_t> Token;

                unsigned __int64 pos = 0;
                unsigned __int64 count = value.GetSize();
                StringBuffer fontstr;
                while (pos < count)
                {
                    if (fontstr.GetSize() > 0)
                    {
                        fontstr.AppendChar(',');
                    }
                    // one blank before a name is skipped
                    if (value[pos].Type == Token::TT_WhiteSpace)
                    {
                        pos++;
                        if (count < pos + 1)
                        {
                            return;
                        }
                    }
                    // a plain name, or a quoted one that holds more than its quotes
                    if (value[pos].Type != Token::TT_Name &&
                        !(value[pos].Type == Token::TT_QString && value[pos].Length > 2))
                    {
                        return;
                    }
                    const wchar_t* name = value[pos].pBase;
                    unsigned __int64 length = value[pos].Length;
                    if (value[pos].Type == Token::TT_QString)
                    {
                        name++;
                        length -= 2;
                    }
                    fontstr.AppendString(name, length);
                    // on to the token after the next comma
                    while (pos < count && value[pos++].Type != Token::TT_Comma)
                    {
                    }
                }
                for (unsigned __int64 i = 0; i < styles.GetSize(); i++)
                {
                    styles[i]->mTextFormat.SetFontList(fontstr.ToCStr(), ~0ull);
                }
            }
        }
    }
}
}   // namespace f4m_142455720
