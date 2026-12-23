// src/f4staging/f4blk_141a20000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141a2a1c0
namespace f4m_141a2a1c0 {
namespace hkbInternal {
namespace hks {

// Opcode labels describe their observed arithmetic operations.
enum Opcode {
    Add = 0x28, Subtract = 0x2a, Multiply = 0x2c, Divide = 0x2e,
    Modulo = 0x30, Power = 0x32, Negate = 0x35, Unsupported37 = 0x37
};

class CodeGenerator {
protected:
    enum ExpressionKind : int;
    class ExpDescription {
    public:
        ExpressionKind m_kind;
        __declspec(align(8)) union {
            float number; // Numeric alternative, name inferred.
        } m_data;
    };
    int isNumeralExpression(const ExpDescription& expression) const;
    int constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2);
};

// src: PC_PDB_2019 0x141a2a1c0
int CodeGenerator::constantFold(Opcode op, ExpDescription& e1, ExpDescription& e2)
{
    if (!isNumeralExpression(e1) || !isNumeralExpression(e2))
        return 0;

    float left = e1.m_data.number;
    float right = e2.m_data.number;
    float result = 0.0f;
    switch (op) {
    case Add:
        result = left + right;
        break;
    case Subtract:
        result = left - right;
        break;
    case Multiply:
        result = left * right;
        break;
    case Divide:
        if (right == 0.0f)
            return 0;
        result = left / right;
        break;
    case Modulo:
        if (right == 0.0f)
            return 0;
        result = left - floorf(left / right) * right;
        break;
    case Power:
        result = powf(left, right);
        break;
    case Negate:
        result = -left;
        break;
    case Unsupported37:
        return 0;
    }
    e1.m_data.number = result;
    return 1;
}

}
}
}   // namespace f4m_141a2a1c0
