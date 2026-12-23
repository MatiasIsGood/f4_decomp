// src/f4staging/f4blk_140a20000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a22b10
namespace f4m_140a22b10 {
extern float DAT_145b5b6d4;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;
extern float DAT_142c4b7a8;

struct StateObject_140a22b10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38();

    uint8_t unk08Bytes[0xe0];    
    float factor;                
    uint32_t state;              
};

struct Solver_140a22b10
{
    uint8_t unk00[0x1d0];        
};

void FUN_14210dbe0(Solver_140a22b10* solver, StateObject_140a22b10* object);
float FUN_14210e3b0(Solver_140a22b10* solver, float value);
void FUN_14210dd70(Solver_140a22b10* solver);

void FUN_140a22b10(StateObject_140a22b10* object)
{
    uint32_t state = object->state;
    if (state - 2 <= 1)
    {
        Solver_140a22b10 solver;
        float base = DAT_145b5b6d4 * object->factor;
        bool increasing = (state == 2);
        float signedValue = (increasing ? DAT_142c48d60 : DAT_142c4b1f0) * base;
        FUN_14210dbe0(&solver, object);
        float result = FUN_14210e3b0(&solver, signedValue);
        if (signedValue > 0.0f ? result == DAT_142c4b7a8 : result == 0.0f)
            object->state = increasing ? 0 : 1;
        FUN_14210dd70(&solver);
    }
    if (object->unk38())
    {
        if (object->state != 0)
            object->state = 2;
    }
    else
    {
        if (object->state != 1)
            object->state = 3;
    }
}
}   // namespace f4m_140a22b10
