// src/f4staging/f4blk_1422d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d2070
namespace f4m_1422d2070 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d0c50(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d2070(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d0c50(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2070

// @f4 0x1422d20e0
namespace f4m_1422d20e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d0cc0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d20e0(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d0cc0(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d20e0

// @f4 0x1422d2150
namespace f4m_1422d2150 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d1370(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d2150(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d1370(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2150

// @f4 0x1422d21c0
namespace f4m_1422d21c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d0d40(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d21c0(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d0d40(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d21c0

// @f4 0x1422d2230
namespace f4m_1422d2230 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee6e70[];
void FUN_1422d56e0(Object5*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
Object5* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2230(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = FUN_1423f5ec0(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d56e0(result2, apArg2);
            result2->m0 = DAT_142ee6e70;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2230

// @f4 0x1422d22e0
namespace f4m_1422d22e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d14b0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d22e0(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d14b0(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d22e0

// @f4 0x1422d2350
namespace f4m_1422d2350 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d0e20(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d2350(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d0e20(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2350

// @f4 0x1422d23c0
namespace f4m_1422d23c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d4310(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d23c0(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d4310(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d23c0

// @f4 0x1422d2450
namespace f4m_1422d2450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d4430(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2450(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d4430(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2450

// @f4 0x1422d24e0
namespace f4m_1422d24e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d1620(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d24e0(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d1620(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d24e0

// @f4 0x1422d2550
namespace f4m_1422d2550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d4600(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2550(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d4600(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2550

// @f4 0x1422d25e0
namespace f4m_1422d25e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d16e0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d25e0(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d16e0(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d25e0

// @f4 0x1422d2650
namespace f4m_1422d2650 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d47c0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2650(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d47c0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2650

// @f4 0x1422d26e0
namespace f4m_1422d26e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d48d0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d26e0(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d48d0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d26e0

// @f4 0x1422d2770
namespace f4m_1422d2770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d49c0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2770(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d49c0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2770

// @f4 0x1422d2800
namespace f4m_1422d2800 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d1030(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d2800(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d1030(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2800

// @f4 0x1422d2870
namespace f4m_1422d2870 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d4c70(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2870(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x28, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d4c70(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2870

// @f4 0x1422d2900
namespace f4m_1422d2900 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d4d60(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2900(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x40, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d4d60(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2900

// @f4 0x1422d2990
namespace f4m_1422d2990 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d50f0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2990(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0xb0, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d50f0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2990

// @f4 0x1422d2a20
namespace f4m_1422d2a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d5290(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2a20(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x48, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d5290(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2a20

// @f4 0x1422d2ab0
namespace f4m_1422d2ab0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void FUN_1422d56e0(Object5*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
Object5* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2ab0(Object* apArg1, Object6* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        Object5* result2 = FUN_1423f5ec0(apArg1->m50, 0x38, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d56e0(result2, apArg2);
            result2->m0 = DAT_142ee7a80;
            result2->m30 = apArg2->m30;
            result2->m34 = apArg2->m34;
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2ab0

// @f4 0x1422d2b60
namespace f4m_1422d2b60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d54e0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2b60(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x20, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d54e0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2b60

// @f4 0x1422d2bf0
namespace f4m_1422d2bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d55d0(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);
void* FUN_1423f5ec0(void*, int, void*);

void FUN_1422d2bf0(Object* apArg1, Object5* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    unsigned char result = FUN_1423f5a40(apArg2, apArg1);
    if (result == 0)
    {
        void* result2 = FUN_1423f5ec0(apArg1->m50, 0x30, &apArg1->m50->m70);
        if (result2 != 0)
        {
            FUN_1422d55d0(result2, apArg2);
        }
        unsigned char result4 = apArg2->vf3();
        if ((result4 & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2bf0

// @f4 0x1422d2c80
namespace f4m_1422d2c80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
    uint8_t pad58[0x58];
    Object2* mb0; // +0xb0
};

struct Object2
{
    uint8_t pad0[0x148];
    Object3* m148; // +0x148
};

struct Object3
{
    uint8_t pad0[0x93];
    unsigned char m93; // +0x93
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
};

void FUN_1422d1a70(void*, void*);
void FUN_1423f4fe0(void*);
unsigned char FUN_1423f5a40(void*, Object*);

void FUN_1422d2c80(Object* apArg1, Object4* apArg2)
{
    if (apArg1->mb0 != 0)
    {
        if (apArg1->mb0->m148 != 0)
        {
            apArg1->mb0->m148->m93 = 1;
        }
    }
    if ((FUN_1423f5a40(apArg2, apArg1)) == 0)
    {
        FUN_1422d1a70(apArg1->m50, apArg2);
        if ((apArg2->vf3() & 0x10) != 0)
        {
            FUN_1423f4fe0(apArg1->m50);
        }
    }
}
}   // namespace f4m_1422d2c80

// @f4 0x1422d2d70
namespace f4m_1422d2d70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6bc0[];

void* FUN_1422d2d70(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6bc0;
    return apArg1;
}
}   // namespace f4m_1422d2d70

// @f4 0x1422d2dc0
namespace f4m_1422d2dc0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6bc0[];

uint64_t * FUN_1422d2dc0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6bc0);
  return argument1;
}
}   // namespace f4m_1422d2dc0

// @f4 0x1422d2e10
namespace f4m_1422d2e10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6b20[];

void* FUN_1422d2e10(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6b20;
    return apArg1;
}
}   // namespace f4m_1422d2e10

// @f4 0x1422d2e60
namespace f4m_1422d2e60 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6b20[];

uint64_t * FUN_1422d2e60(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6b20);
  return argument1;
}
}   // namespace f4m_1422d2e60

// @f4 0x1422d2eb0
namespace f4m_1422d2eb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6d70[];

void* FUN_1422d2eb0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6d70;
    return apArg1;
}
}   // namespace f4m_1422d2eb0

// @f4 0x1422d2f00
namespace f4m_1422d2f00 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6d70[];

uint64_t * FUN_1422d2f00(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6d70);
  return argument1;
}
}   // namespace f4m_1422d2f00

// @f4 0x1422d2f50
namespace f4m_1422d2f50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7120[];

void* FUN_1422d2f50(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7120;
    return apArg1;
}
}   // namespace f4m_1422d2f50

// @f4 0x1422d2fa0
namespace f4m_1422d2fa0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7120[];

uint64_t * FUN_1422d2fa0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7120);
  return argument1;
}
}   // namespace f4m_1422d2fa0

// @f4 0x1422d2ff0
namespace f4m_1422d2ff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee71c0[];

void* FUN_1422d2ff0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee71c0;
    return apArg1;
}
}   // namespace f4m_1422d2ff0
