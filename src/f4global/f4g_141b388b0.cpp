// src: PDB 1.10.155 (basic_string<wchar_t>::assign with the game's allocator)
#include "f4_common.h"
#include <string>
#include <string.h>

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xout_of_range(const char*);
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

extern "C" {
void FUN_141b3ab20(std::wstring* self, size_t off, size_t count);
void FUN_141b370c0(std::wstring* self, size_t want, size_t oldSize);
}

std::wstring* AssignWideString_141b388b0(std::wstring& self,
                                         const std::wstring& right,
                                         size_t offset, size_t count)
{
    if (right.size() < offset)
        std::_Xout_of_range("invalid string position");
    size_t num = right.size() - offset;
    if (count < num)
        num = count;

    if (&self == &right)
    {
        size_t at = offset + num;
        if (self.size() < at)
            std::_Xout_of_range("invalid string position");
        self._Myptr()[self._Mysize = at] = L'\0';
        FUN_141b3ab20(&self, 0, offset);
    }
    else
    {
        if (self.max_size() < num)
            std::_Xlength_error("string too long");
        if (self._Myres < num)
            FUN_141b370c0(&self, num, self._Mysize);
        else if (num == 0)
            self._Myptr()[self._Mysize = 0] = L'\0';
        if (0 < num)
        {
            std::char_traits<wchar_t>::copy(self._Myptr(), right._Myptr() + offset, num);
            self._Myptr()[self._Mysize = num] = L'\0';
        }
    }
    return &self;
}
