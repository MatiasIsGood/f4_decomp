#include "f4_common.h"
#include <algorithm>

extern const char DAT_143038390[];   // "Source is bigger than available space on buffer"
extern const char DAT_1430383c0[];   // "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert."
extern int DAT_1438b09d4;            // log level
extern int DAT_1438b09d8;            // log level
extern unsigned __int64 DAT_1465a22c8;  // log sink

// bnet::_impl::Logger::Log<bnet::BdkMemoryLogT>  // src: PDB 1.10.155
void FUN_142577820(int level, const char* format, const char* detail);
// bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char> >::Append  // src: PDB 1.10.155
void FUN_14257a230(void* dest, const char* src, unsigned __int64 len);

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155
unsigned short FUN_14259b7f0(const char* hexDigits);

// memcpy  // src: PDB 1.10.155
void FUN_142936d44(void* dest, const void* src, unsigned __int64 count);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagDynamic, unsigned int FlagTerminated, class Allocator>
class FixedString
{
public:
    void* m_pBuffer;                // 0x00
    unsigned __int64 m_Length;      // 0x08
    char m_Data[Size];              // 0x10

    // bnet::_impl::FixedString<...>::Append  // src: PDB 1.10.155
    void Append(char const* src, unsigned __int64 len);

    // Appends a character array's text, keeping what does not fit out and the terminator in place.
    template <size_t N>
    __forceinline void Append(const char (&src)[N])
    {
        const unsigned __int64 len = N - 1;
        if (m_Length + len > Size - 1 && DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, DAT_1430383c0, DAT_143038390);
        const unsigned __int64 avail = Size - 1 - m_Length;
        const unsigned __int64 copy = std::min(avail, len);
        FUN_142936d44(&m_Data[m_Length], src, copy);
        m_Length += copy;
        m_Data[m_Length] = 0;
    }
};

// src: PDB 1.10.155
class StringUtil
{
public:
    // bnet::_impl::StringUtil::UTF16toUTF8<FixedString<256,0,1,StdAllocator<char> >>
    // src: PDB 1.10.155
    static unsigned __int64 UTF16toUTF8(char const* text, unsigned __int64 length,
                                        FixedString<256, 0, 1, StdAllocator>& dest);
};

}  // namespace _impl
}  // namespace bnet

unsigned __int64 bnet::_impl::StringUtil::UTF16toUTF8(char const* text, unsigned __int64 length,
                                                      FixedString<256, 0, 1, StdAllocator>& dest)
{
    char const* const end = text + length;
    for (char const* cur = text; cur != end; ++cur)
    {
        if (*cur == '\\' && (unsigned __int64)(end - cur) >= 6 && cur[1] == 'u')
        {
            char const* hex = cur + 2;
            unsigned int code = FUN_14259b7f0(hex);
            unsigned int& codeRef = code;
            if ((unsigned short)codeRef < 0x80)
            {
                char utf8[2] = { (char)code, 0 };
                dest.Append(utf8);
            }
            else if ((unsigned short)code < 0x800)
            {
                char utf8[3] = { (char)(((unsigned short)code >> 6) | 0xC0), (char)(((unsigned short)code & 0x3F) | 0x80), 0 };
                dest.Append(utf8);
            }
            else if ((unsigned short)(code - 0xD800) > 0x7FF)
            {
                char utf8[4] = { (char)(((unsigned short)code >> 12) | 0xE0), (char)((((unsigned short)code >> 6) & 0x3F) | 0x80),
                                 (char)(((unsigned short)code & 0x3F) | 0x80), 0 };
                dest.Append(utf8);
            }
            cur = hex + 3;
        }
        else
        {
            FUN_14257a230(&dest, cur, 1);
        }
    }
    return (unsigned __int64)(end - text);
}
