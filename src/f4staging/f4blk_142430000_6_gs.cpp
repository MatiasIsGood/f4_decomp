// src/f4staging/f4blk_142430000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142436040
namespace f4m_142436040 {
namespace Scaleform
{

struct ArrayDefaultPolicy;

// The array's storage, flattened from its data base class.
// src: PC_PDB_2019 Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy>
// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned char,Scaleform::AllocatorLH_POD<unsigned char,2>,Scaleform::ArrayDefaultPolicy>
template <class T, int SID = 2, class Allocator = ArrayDefaultPolicy>
class ArrayLH_POD
{
public:
    const T& operator[](unsigned __int64 index) const { return Data[index]; }

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

namespace Render
{

class PathDataPackerTypes_142436040
{
};

// src: PC_PDB_2019 Scaleform::Render::PathDataDecoder<Scaleform::ArrayLH_POD<unsigned char,2,Scaleform::ArrayDefaultPolicy> >
template <class ContainerType>
class PathDataDecoder : public PathDataPackerTypes_142436040
{
public:
    unsigned ReadRawEdge_142436040(unsigned pos, unsigned char* raw) const;

    const ContainerType* Data;
};

} // namespace Render
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

// Extra byte count for each of the sixteen edge encodings.
extern const unsigned char DAT_142f1aeb8[16];

// Copies one packed edge (a header byte plus its extra bytes) into raw
// and returns the number of bytes it occupies. Its real name is ReadRawEdge.
// src: PC_PDB_2019 0x142436a90
template <class ContainerType>
inline unsigned PathDataDecoder<ContainerType>::ReadRawEdge_142436040(unsigned pos, unsigned char* raw) const
{
    *raw++ = (*Data)[pos++];
    unsigned nb = DAT_142f1aeb8[raw[-1] & 0xF];
    for (unsigned i = 0; i < nb; ++i)
    {
        *raw++ = (*Data)[pos++];
    }
    return nb + 1;
}

// PathDataDecoder<ArrayLH_POD<unsigned char, 2> >::ReadEdge: unpacks the edge at pos
// into data (edge kind, then its coordinates) and returns its packed size.
// src: PC_PDB_2019 0x142436040
unsigned FUN_142436040(const PathDataDecoder<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >* decoder, unsigned pos,
                       int* data)
{
    unsigned char buff[16];
    unsigned nb = decoder->ReadRawEdge_142436040(pos, buff);

    switch (buff[0] & 0xF)
    {
    case 0:
        data[0] = 0;
        data[1] = (buff[0] >> 4) | ((signed char)buff[1] << 4);
        break;

    case 1:
        data[0] = 0;
        data[1] = (((((signed char)buff[3] << 8) | (signed char)buff[2]) << 8 | buff[1]) << 4) | (buff[0] >> 4);
        break;

    case 2:
        data[0] = 1;
        data[1] = (buff[0] >> 4) | ((signed char)buff[1] << 4);
        break;

    case 3:
        data[0] = 1;
        data[1] = (((((signed char)buff[3] << 8) | (signed char)buff[2]) << 8 | buff[1]) << 4) | (buff[0] >> 4);
        break;

    case 4:
        data[0] = 2;
        data[1] = ((buff[0] >> 2) | (signed char)(buff[1] << 6)) >> 2;
        data[2] = (signed char)buff[1] >> 2;
        break;

    case 5:
        data[0] = 2;
        data[1] = ((signed char)(buff[1] << 2) << 2) | (buff[0] >> 4);
        data[2] = (buff[1] >> 6) | ((signed char)buff[2] << 2);
        break;

    case 6:
        data[0] = 2;
        data[1] = ((((signed char)(buff[2] << 6) << 2) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = (buff[2] >> 2) | ((signed char)buff[3] << 6);
        break;

    case 7:
        data[0] = 2;
        data[1] = (((((((signed char)(buff[4] << 6) << 2) | buff[3]) << 8) | buff[2]) << 8 | buff[1]) << 4) |
                  (buff[0] >> 4);
        data[2] = (((((signed char)buff[7] << 8) | buff[6]) << 8 | buff[5]) << 6) | (buff[4] >> 2);
        break;

    case 8:
        data[0] = 3;
        data[1] = ((buff[0] >> 1) | (signed char)(buff[1] << 7)) >> 3;
        data[2] = (signed char)(buff[1] << 2) >> 3;
        data[3] = ((buff[1] >> 3) | (signed char)(buff[2] << 5)) >> 3;
        data[4] = (signed char)buff[2] >> 3;
        break;

    case 9:
        data[0] = 3;
        data[1] = ((buff[0] >> 3) | (signed char)(buff[1] << 5)) >> 1;
        data[2] = ((buff[1] >> 2) | (signed char)(buff[2] << 6)) >> 1;
        data[3] = ((buff[2] >> 1) | (signed char)(buff[3] << 7)) >> 1;
        data[4] = (signed char)buff[3] >> 1;
        break;

    case 10:
        data[0] = 3;
        data[1] = ((signed char)(buff[1] << 3) << 1) | (buff[0] >> 4);
        data[2] = ((signed char)(buff[2] << 2) << 1) | (buff[1] >> 5);
        data[3] = ((signed char)(buff[3] << 1) << 1) | (buff[2] >> 6);
        data[4] = (buff[3] >> 7) | ((signed char)buff[4] << 1);
        break;

    case 11:
        data[0] = 3;
        data[1] = ((signed char)(buff[1] << 1) << 3) | (buff[0] >> 4);
        data[2] = ((((signed char)(buff[3] << 6) << 2) | buff[2]) << 1) | (buff[1] >> 7);
        data[3] = ((signed char)(buff[4] << 3) << 3) | (buff[3] >> 2);
        data[4] = (buff[4] >> 5) | ((signed char)buff[5] << 3);
        break;

    case 12:
        data[0] = 3;
        data[1] = ((((signed char)(buff[2] << 7) << 1) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = ((signed char)(buff[3] << 2) << 5) | (buff[2] >> 1);
        data[3] = ((((signed char)(buff[5] << 5) << 3) | buff[4]) << 2) | (buff[3] >> 6);
        data[4] = (buff[5] >> 3) | ((signed char)buff[6] << 5);
        break;

    case 13:
        data[0] = 3;
        data[1] = ((((signed char)(buff[2] << 5) << 3) | buff[1]) << 4) | (buff[0] >> 4);
        data[2] = ((((signed char)(buff[4] << 6) << 2) | buff[3]) << 5) | (buff[2] >> 3);
        data[3] = ((((signed char)(buff[6] << 7) << 1) | buff[5]) << 6) | (buff[4] >> 2);
        data[4] = (buff[6] >> 1) | ((signed char)buff[7] << 7);
        break;

    case 14:
        data[0] = 3;
        data[1] = (((((((signed char)(buff[4] << 5) << 3) | buff[3]) << 8) | buff[2]) << 8 | buff[1]) << 4) |
                  (buff[0] >> 4);
        data[2] = (((((((signed char)(buff[8] << 6) << 2) | buff[7]) << 8) | buff[6]) << 8 | buff[5]) << 5) |
                  (buff[4] >> 3);
        data[3] = (((((((signed char)(buff[12] << 7) << 1) | buff[11]) << 8) | buff[10]) << 8 | buff[9]) << 6) |
                  (buff[8] >> 2);
        data[4] = (((((signed char)buff[15] << 8) | buff[14]) << 8 | buff[13]) << 7) | (buff[12] >> 1);
        break;

    case 15:
        data[0] = 4;
        break;
    }
    return nb;
}
}   // namespace f4m_142436040
