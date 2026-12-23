// src/f4staging/f4blk_142810000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14281d200
namespace f4m_14281d200 {
// A 4x4 matrix produced by the transform builder.  src: reasoned name
__declspec(align(16)) struct Transform {
    float m[16];   // +0x00
};

extern "C" Transform* FUN_14281cea0(Transform* scratch, const float* from, const float* to);

// Builds the transform between two points and copies it out.  src: reasoned name
void FUN_14281d200(const float* from, const float* to, Transform* out)
{
    Transform scratch;
    Transform* result = FUN_14281cea0(&scratch, from, to);
    *out = *result;
}
}   // namespace f4m_14281d200

// @f4 0x14281d250
namespace f4m_14281d250 {
union Flags_14281d250
{
    struct
    {
        uint32_t flag0 : 1;                  
        uint32_t unk01 : 13;                 
        uint32_t flag14 : 1;                 
        uint32_t unk0f : 17;                 
    } bits;
    uint64_t value;                          
};

struct Node_14281d250
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();

    uint64_t data08;                         
    uint64_t data10;                         
    uint64_t data18;                         
    uint64_t data20;                         
    Node_14281d250* parent;                  
    uint64_t data30;                         
    uint64_t data38;                         
    uint64_t data40;                         
    uint64_t data48;                         
    uint64_t data50;                         
    uint64_t data58;                         
    uint64_t data60;                         
    uint64_t data68;                         
    uint64_t data70;                         
    uint64_t data78;                         
    uint64_t data80;                         
    uint64_t data88;                         
    uint64_t data90;                         
    uint64_t data98;                         
    uint64_t dataa0;                         
    uint64_t dataa8;                         
    uint64_t datab0;                         
    uint64_t datab8;                         
    uint64_t datac0;                         
    uint64_t datac8;                         
    uint64_t datad0;                         
    uint64_t datad8;                         
    uint64_t datae0;                         
    uint64_t datae8;                         
    uint64_t dataf0;                         
    uint64_t dataf8;                         
    uint64_t data100;                        
    Flags_14281d250 flags;                   
};

extern uint8_t DAT_145c09000;
Node_14281d250* FUN_140163e80(Node_14281d250* node);

bool FUN_14281d250(Node_14281d250* object)
{
    bool flag = object->flags.bits.flag0;
    Node_14281d250* parent = object->parent;

    if (parent != 0) {
        if (((uint8_t)(object->flags.value >> 14) & 1) != 0 && object->unk30() != 0)
            return flag;
        if (flag)
            return flag;
        if (parent->unk10() == &DAT_145c09000) {
            if (FUN_140163e80(parent) != object)
                return true;
        }
        bool (*const recurse_14281d250)(Node_14281d250*) = FUN_14281d250;
        return recurse_14281d250(parent);
    }
    return flag;
}
}   // namespace f4m_14281d250
