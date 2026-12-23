// src/f4staging/f4blk_140c80000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c8da20
namespace f4m_140c8da20 {
extern void* DAT_1458e2a30;
extern float DAT_1438457d4;
extern uint16_t DAT_143787dd0;

struct Object_140c8da20
{
    uint8_t unk00[0x20];      
    uint32_t unk20;           
};

struct Subject_140c8da20
{
    uint8_t unk00[0xa0];      
    uint32_t unkA0;           
};

struct Source_140c8da20
{
    uint8_t unk00[0x80];              
    Object_140c8da20* lowTarget;      
    Object_140c8da20* fallbackTarget; 
    Object_140c8da20* highTarget;     
    float threshold;                  
};

float FUN_140fe3da0(void* data, uint32_t index);
void* FUN_141ac9a70();
float FUN_141accf10(void* effect, uint32_t* value);
bool FUN_141ac81f0(Object_140c8da20* object);
void FUN_141ac8a60(Object_140c8da20* object, uint16_t mode);
void FUN_141aca5d0(void* effect, Object_140c8da20* object, uint32_t* field, float value, uint32_t flags, void* unused);
void FUN_141ac8720(Object_140c8da20* object, Subject_140c8da20* subject);
void FUN_141ac8040(Object_140c8da20* object);
uint32_t FUN_140c8d8b0();
Object_140c8da20* FUN_1402dae30(Source_140c8da20* source, uint32_t selector);
bool FUN_140c8d5d0();

static __forceinline void Apply_140c8da20(Object_140c8da20* object, Object_140c8da20* fieldObject,
                                          Subject_140c8da20* subject, float value)
{
    if (FUN_141ac81f0(object))
        FUN_141ac8a60(object, DAT_143787dd0);
    FUN_141aca5d0(FUN_141ac9a70(), object, &fieldObject->unk20, value, 0x10, 0);
    FUN_141ac8720(object, subject);
    FUN_141ac8040(object);
}

void FUN_140c8da20(Source_140c8da20* source, Subject_140c8da20* subject,
                   Object_140c8da20* first, Object_140c8da20* second)
{
    float scale = DAT_1438457d4;
    float factor = FUN_140fe3da0(DAT_1458e2a30, 0) * scale;
    float value = FUN_141accf10(FUN_141ac9a70(), &subject->unkA0);

    Object_140c8da20* fieldObject;
    bool high;
    if (source->highTarget && factor <= source->threshold)
    {
        fieldObject = source->highTarget;
        high = true;
    }
    else
    {
        fieldObject = source->lowTarget;
        high = false;
    }

    if (fieldObject)
        Apply_140c8da20(first, fieldObject, subject, value);

    if (high)
        return;

    Object_140c8da20* secondaryField = FUN_1402dae30(source, FUN_140c8d8b0());
    if (!secondaryField)
    {
        if (!FUN_140c8d5d0())
            return;
        secondaryField = source->fallbackTarget;
        if (!secondaryField)
            return;
    }
    Apply_140c8da20(second, secondaryField, subject, value);
}
}   // namespace f4m_140c8da20
