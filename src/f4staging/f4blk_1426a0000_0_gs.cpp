// src/f4staging/f4blk_1426a0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1426a0070
namespace f4m_1426a0070 {
// FUN_1426a0070: Bethesda.net library helper. Reads a string field as a decimal unsigned 64-bit number; a
// fraction ('.') or a sign ('-') is rejected with EINVAL (22).

extern void (*DAT_1465a34c0)(void* p);

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector()
        {
            if (_Myfirst)
                Alloc().deallocate(_Myfirst, _Myend - _Myfirst);
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };


namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const
        {
            return (m_dynamicBuffer._Myend - m_dynamicBuffer._Myfirst) != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
        }

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}
}
}

namespace bnet
{
namespace _impl
{
    struct StringView
    {
        _detail::FixedString<char, 128, 1, 1, StdAllocator<char> > FUN_142697170() const;

        bool Contains(char c) const
        {
            for (const char* p = m_data; p < m_data + m_length; ++p)
            {
                if (*p == c)
                    return true;
            }
            return false;
        }

        const char* m_data;
        unsigned __int64 m_length;
    };
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

int FUN_14269fcc0(const void* apObject, const char* apKey, bnet::_impl::StringView* apValue, int aiType);

int FUN_1426a0070(const void* apObject, const char* apKey, unsigned __int64* apValue)
{
    bnet::_impl::StringView kView = { 0, 0 };
    int iResult = FUN_14269fcc0(apObject, apKey, &kView, 4);
    if (iResult == 0)
    {
        if (kView.Contains('.') || kView.Contains('-'))
            return 22;
        *apValue = _strtoui64(kView.FUN_142697170().c_str(), 0, 10);
    }
    return iResult;
}
}   // namespace f4m_1426a0070
