// src/f4staging/f4blk_1419b0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419b0620
namespace f4m_1419b0620 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbCompiledExpressionSet
{
public:
    bool evaluateExpression(const hkbContext& context, int index, float& result) const;
};

struct hkbExpressionCondition
{
    uint8_t unknown000[0x18];
    hkbCompiledExpressionSet* compiledExpressionSet;
};

bool FUN_1419b0620(const hkbExpressionCondition& object, const hkbContext& context)
{
    float result = 0.0f;
    if (object.compiledExpressionSet->evaluateExpression(context, 0, result))
    {
        return result != 0.0f;
    }
    return false;
}
}   // namespace f4m_1419b0620
