// src/f4staging/f4blk_142310000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1423156b0
namespace f4m_1423156b0 {
// src: PC_PDB_2019 0x1423156b0
extern __m128 DAT_142c68f30; // identity row 0
extern __m128 DAT_142c4c7e0; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(DAT_142c68f30), M1(DAT_142c4c7e0) {}
};
}
namespace GFx {

class StreamContext
{
public:
    const unsigned char* pData;
    unsigned __int64 DataSize;
    unsigned __int64 CurByteIndex;
    unsigned int CurBitIndex;

    StreamContext(const unsigned char* pdata) : pData(pdata), DataSize(~0ull), CurByteIndex(0), CurBitIndex(0) {}
    void Skip(unsigned __int64 n) { CurByteIndex += n; }
    void ReadMatrix(Render::Matrix2x4<float>* pm);
};

class GFxPlaceObjectBase
{
public:
    virtual ~GFxPlaceObjectBase();
};

class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool HasCxForm;
    unsigned char pData[1];
    void CheckForCxForm(unsigned __int64 dataSz);
};

void PlaceObjectTag::CheckForCxForm(unsigned __int64 dataSz)
{
    StreamContext sc(pData);
    sc.Skip(4);
    Render::Matrix2x4<float> mat;
    sc.ReadMatrix(&mat);
    HasCxForm = (sc.CurByteIndex < dataSz - 1);
}

}
}
}   // namespace f4m_1423156b0
