// src/f4staging/f4blk_140830000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14083a700
namespace f4m_14083a700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

extern int DAT_145a591c8;
extern int DAT_145a591d8;
extern void* DAT_145a591c0;
extern void* DAT_145a591d0;
Object6* FUN_14083d5a0(void*);
Object5* FUN_14083d630(void*);
Object3* FUN_14083d6b0(void*);
Object4* FUN_14083d710(void*);
Object7* FUN_14083d780(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3a80();
void FUN_142bc3a90();

bool FUN_14083a700(void* apArg1, Object* apArg2)
{
    if ((DAT_145a591d8 & 1) == 0)
    {
        DAT_145a591d8 = DAT_145a591d8 | 1;
        FUN_141b41d40(&DAT_145a591d0, "Forward");
        FUN_142936bcc(FUN_142bc3a90);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a591d0)
    {
        if ((DAT_145a591c8 & 1) == 0)
        {
            DAT_145a591c8 = DAT_145a591c8 | 1;
            FUN_141b41d40(&DAT_145a591c0, "Back");
            FUN_142936bcc(FUN_142bc3a80);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a591c0)
        {
            Object3* result7 = (Object3*)FUN_14083d6b0(DAT_145a591c0);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object7* value20 = (Object7*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)FUN_14083d710(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object7* value19 = (Object7*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)FUN_14083d630(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    Object7* value18 = (Object7*)result11;
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        Object6* result13 = (Object6*)FUN_14083d5a0(result11->m0);
                        Object2* result14 = (Object2*)apArg2->vf2();
                        Object7* value17 = (Object7*)result13;
                        if ((void*)result14->m0 != (void*)result13->m0)
                        {
                            Object7* result15 = (Object7*)FUN_14083d780(result13->m0);
                            Object2* result16 = (Object2*)apArg2->vf2();
                            if ((void*)result16->m0 != (void*)result15->m0)
                            {
                                return false;
                            }
                            value17 = result15;
                        }
                        value18 = value17;
                    }
                    value19 = value18;
                }
                value20 = value19;
            }
        }
    }
    return true;
}
}   // namespace f4m_14083a700

// @f4 0x14083abc0
namespace f4m_14083abc0 {
struct DialogueCameraInput_14083abc0 {
    char unknown[0x38];
    int horizontal;
    int vertical;
};

struct DialogueCameraManager_14083abc0;

extern float DAT_14374d250;
extern DialogueCameraManager_14083abc0* DAT_145aa4388;
void FUN_140ea38b0(DialogueCameraManager_14083abc0* camera, bool enabled, bool forced);

struct DialogueCameraState {
    char unknown[0x218];
    bool acceptInput;

    void FUN_14083abc0(const DialogueCameraInput_14083abc0* input);
    void FUN_14083c380();
};

void DialogueCameraState::FUN_14083abc0(const DialogueCameraInput_14083abc0* input)
{
    if (input && acceptInput) {
        const float threshold = DAT_14374d250;
        if (static_cast<float>(abs(input->horizontal)) > threshold ||
            static_cast<float>(abs(input->vertical)) > threshold) {
            FUN_140ea38b0(DAT_145aa4388, true, false);
        } else {
            FUN_14083c380();
        }
    }
}
}   // namespace f4m_14083abc0
