#include "f4_common.h"
#include <vector>

// src: PC_PDB_2019 0x1429324d0
template <class T>
class FR2MatrixVTC
{
public:
    ~FR2MatrixVTC();

    float m_fEntry[2][4];
};

extern void FUN_142937b90(void* _Dst, void* _Src, unsigned __int64 _Size, int _Count, void (__cdecl* _Ctor)(void*, void*), void (__cdecl* _Dtor)(void*));
extern void FUN_140692d30(void* _This, void* _Other);
extern void FUN_140670600(void* _This);

struct FanFgResidualS
{
    __forceinline FanFgResidualS(const FanFgResidualS& _Other)
    {
        resOffset = _Other.resOffset;
        resScale = _Other.resScale;
        FUN_142937b90((void*)resMode, (void*)_Other.resMode, 32, 4, &FUN_140692d30, &FUN_140670600);
    }

    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

namespace std
{
template <>
template <>
FanFgResidualS* vector<FanFgResidualS>::_Umove<FanFgResidualS*>(FanFgResidualS* _First, FanFgResidualS* _Last, FanFgResidualS* _Ptr)
{
    _Wrap_alloc<allocator<FanFgResidualS> > _Alval(this->_Getal());
    FanFgResidualS* _Dest = _Ptr;
    for (; _First != _Last; ++_Dest, ++_First)
        _Alval.construct(_Dest, (FanFgResidualS&&)*_First);
    return _Dest;
}
}
