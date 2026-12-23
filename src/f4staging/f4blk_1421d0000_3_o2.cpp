// src/f4staging/f4blk_1421d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d3f20
namespace f4m_1421d3f20 {
struct Object_1421d3f20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

bool FUN_1421d3bd0(Object_1421d3f20* object);
bool FUN_1421d4650(Object_1421d3f20* object, void* arg, float a, float b, uint64_t p1, uint64_t p2);

bool FUN_1421d3f20(Object_1421d3f20* object, void* arg, float a, float b, uint64_t p1, uint64_t p2)
{
    if (FUN_1421d3bd0(object))
        return true;

    if (object->unk18() != 0) {
        object->unk38();
        return FUN_1421d4650(object, arg, a, b, p1, p2);
    }

    return false;
}
}   // namespace f4m_1421d3f20
