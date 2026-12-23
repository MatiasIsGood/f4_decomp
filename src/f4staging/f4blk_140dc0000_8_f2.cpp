// src/f4staging/f4blk_140dc0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140dc8150
namespace f4m_140dc8150 {
extern float DAT_142c48d60;

class Calculator
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual float unknown038(int mode, void* context);
    virtual void unknown040(void* context, float value);
};

struct Context
{
    uint8_t unknown000[0x58];
    Calculator calculator;
};

struct Result
{
    float value;
};

struct Object
{
    Result* result;
    Context* context;
};

int FUN_140dc8150(Object* object, void* context)
{
    float value = object->context->calculator.unknown038(2, context);
    object->result->value = value;
    if (0.0f > value)
    {
        float remainder = DAT_142c48d60 - value;
        object->context->calculator.unknown040(context, remainder);
    }
    return 1;
}
}   // namespace f4m_140dc8150
