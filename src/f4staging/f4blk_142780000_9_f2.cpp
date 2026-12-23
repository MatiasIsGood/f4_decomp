// src/f4staging/f4blk_142780000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142789830
namespace f4m_142789830 {
namespace BSScript { namespace ByteCode {
class Argument {
public:
    int kType;
    char cValBuffer[8];
    bool operator==(Argument const& arOther) const;
};
// src: PC_PDB_2019 0x142789830
bool Argument::operator==(Argument const& arOther) const
{
    bool result = false;
    if (kType == arOther.kType)
    {
        switch (kType)
        {
        case 1:
        case 2:
        case 8:
            result = *(const long long*)cValBuffer == *(const long long*)arOther.cValBuffer;
            break;
        case 5:
            result = (*(const int*)cValBuffer != 0) == (*(const int*)arOther.cValBuffer != 0);
            break;
        case 3:
        case 6:
        case 7:
            result = *(const int*)cValBuffer == *(const int*)arOther.cValBuffer;
            break;
        case 0:
            result = true;
            break;
        case 4:
            result = *(const float*)cValBuffer == *(const float*)arOther.cValBuffer;
            break;
        }
    }
    return result;
}
}}
}   // namespace f4m_142789830
