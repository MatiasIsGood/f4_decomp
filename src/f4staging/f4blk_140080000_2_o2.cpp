// src/f4staging/f4blk_140080000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400824e0
namespace f4m_1400824e0 {
enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_FIRST = 0
};

class ExtraDataList
{
public:
    enum CLEAR_FOR
    {
        CLEAR_FOR_FIRST = 0
    };

    // src: PC_PDB_2019 0x1400824e0
    static bool ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor);
};

// src: PC_PDB_2019 0x1400824e0
bool ExtraDataList::ShouldClearFor(EXTRA_DATA_TYPE aeType, CLEAR_FOR aeFor)
{
    bool result = false;
    switch (aeType) {
    case 11:
    case 12:
    case 14:
    case 33:
    case 34:
    case 35:
    case 37:
    case 39:
    case 40:
    case 46:
    case 53:
    case 62:
    case 72:
    case 136:
    case 140:
    case 142:
    case 150:
    case 153:
    case 155:
    case 159:
    case 160:
    case 186:
    case 201:
        break;
    case 28:
    case 47:
    case 61:
    case 70:
    case 73:
    case 149:
        result = aeFor != 0;
        break;
    case 145:
        result = aeFor != 1;
        break;
    default:
        result = true;
        break;
    }
    return result;
}
}   // namespace f4m_1400824e0

// @f4 0x1400828b0
namespace f4m_1400828b0 {
void FUN_140082770(void*, void*, void (*)());
void FUN_1400a2310();

void FUN_1400828b0(void* apArg1, void* apArg2)
{
    FUN_140082770(apArg1, apArg2, FUN_1400a2310);
}
}   // namespace f4m_1400828b0

// @f4 0x1400828d0
namespace f4m_1400828d0 {
void FUN_140082770(void*, void*, void (*)());
void FUN_1400a2330();

void FUN_1400828d0(void* apArg1, void* apArg2)
{
    FUN_140082770(apArg1, apArg2, FUN_1400a2330);
}
}   // namespace f4m_1400828d0
