// src: PC_PDB_2019 0x141b36010
#include "f4_common.h"
#include <stdlib.h>

extern void (*DAT_145b67280)(void*);

inline void operator delete(void* p)
{
    if (DAT_145b67280)
        DAT_145b67280(p);
    else
        free(p);
}

#define _Buynode0 FUN_141b37040
#include <xtree>
#undef _Buynode0

void FUN_141b36f70(void* dst, void* src);

struct WString {
    wchar_t _Buf[8];
    size_t _Mysize;
    size_t _Myres;

    WString(WString&& src) {
        _Myres = 7;
        _Mysize = 0;
        _Buf[0] = 0;
        FUN_141b36f70(this, &src);
    }
};

typedef std::_Tree_buy<WString, std::allocator<WString> > Buy;

template<>
Buy::_Nodeptr Buy::FUN_141b37040();

template Buy::_Nodeptr Buy::_Buynode<WString>(WString&&);
