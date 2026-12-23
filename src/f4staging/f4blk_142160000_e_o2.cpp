// src/f4staging/f4blk_142160000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14216e030
namespace f4m_14216e030 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206c290(void*, int);

void* FUN_14216e030(void* apArg1, int apArg2)
{
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e030

// @f4 0x14216e070
namespace f4m_14216e070 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* DAT_146577eb0;
void* FUN_14206e3c0(void*);
void* FUN_1420c6790(void*, int);

void* FUN_14216e070(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e070

// @f4 0x14216e0e0
namespace f4m_14216e0e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216e0e0(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e0e0

// @f4 0x14216e150
namespace f4m_14216e150 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216e150(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e150

// @f4 0x14216e190
namespace f4m_14216e190 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216e190(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e190

// @f4 0x14216e1d0
namespace f4m_14216e1d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216a9c0(void*, int);

void* FUN_14216e1d0(void* apArg1, int apArg2)
{
    FUN_14216a9c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e1d0

// @f4 0x14216e210
namespace f4m_14216e210 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216e210(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216e210

// @f4 0x14216e240
namespace f4m_14216e240 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216e240(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e240

// @f4 0x14216e2b0
namespace f4m_14216e2b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216e2b0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e2b0

// @f4 0x14216e2f0
namespace f4m_14216e2f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216e2f0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e2f0

// @f4 0x14216e330
namespace f4m_14216e330 {
class Allocator_14216e330
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_14216e330* DAT_146577eb0;
inline Allocator_14216e330& GetAllocator_14216e330() { return *DAT_146577eb0; }

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 { namespace Instances { namespace fl {

class Object_FUN_14206c290
{
public:
    virtual ~Object_FUN_14206c290() throw();
    char pad08[0x40 - 8];
};

class __declspec(novtable) Error : public Object_FUN_14206c290
{
public:
    virtual ~Error() throw() {}

    static void operator delete(void* p) { GetAllocator_14216e330().Free(p); }

    void* FUN_14216e330(uint32_t flags);

    ASString message;   // 0x40
    ASString name;      // 0x48
    int ID;             // 0x50
};

void* Error::FUN_14216e330(uint32_t flags)
{
    this->Error::~Error();
    if (flags & 1)
        operator delete(this);
    return this;
}

}}}}}
}   // namespace f4m_14216e330

// @f4 0x14216e390
namespace f4m_14216e390 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216e390(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e390

// @f4 0x14216e400
namespace f4m_14216e400 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216ab80(void*, int);

void* FUN_14216e400(void* apArg1, int apArg2)
{
    FUN_14216ab80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e400

// @f4 0x14216e440
namespace f4m_14216e440 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216e440(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e440

// @f4 0x14216e480
namespace f4m_14216e480 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216acb0(void*, int);

void* FUN_14216e480(void* apArg1, int apArg2)
{
    FUN_14216acb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e480

// @f4 0x14216e4c0
namespace f4m_14216e4c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216ad40(void*, int);

void* FUN_14216e4c0(void* apArg1, int apArg2)
{
    FUN_14216ad40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e4c0

// @f4 0x14216e500
namespace f4m_14216e500 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
    uint8_t pad48[0x8];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ebed30[];
void* FUN_142067be0(void*, int);
void* FUN_14206c290(void*);
void* FUN_1420c6790(void*);

void* FUN_14216e500(Object* apArg1, unsigned int apArg2)
{
    FUN_142067be0(&apArg1->m50, apArg2);
    apArg1->m0 = DAT_142ebed30;
    if ((&apArg1->m40)[0])
    {
        if (0 != (((unsigned __int64)apArg1->m40) & 1))
        {
            apArg1->m40 = (Object2*)(((uint8_t*)apArg1->m40) - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m40;
                apArg1->m40->m20 = (&apArg1->m40->m20)[0] - 1;
                FUN_1420c6790(value3);
            }
        }
    }
    FUN_14206c290(apArg1);
    if ((1 & apArg2) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e500

// @f4 0x14216e580
namespace f4m_14216e580 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ebed30[];
void FUN_14206c290(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216e580(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebed30;
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e580

// @f4 0x14216e600
namespace f4m_14216e600 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216e600(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e600

// @f4 0x14216e640
namespace f4m_14216e640 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ec2ce0[];
void FUN_14206c290(Object*, int);

void* FUN_14216e640(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2ce0;
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e640

// @f4 0x14216e690
namespace f4m_14216e690 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216ae90(void*, int);

void* FUN_14216e690(void* apArg1, int apArg2)
{
    FUN_14216ae90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e690

// @f4 0x14216e6d0
namespace f4m_14216e6d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xf0];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206ba40(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216e6d0(Object* apArg1, int apArg2)
{
    if (apArg1->mf0 != 0)
    {
        if ((((unsigned __int64)apArg1->mf0) & 1) != 0)
        {
            apArg1->mf0 = (Object2*)((uint8_t*)apArg1->mf0 - 1);
        }
        else
        {
            if ((apArg1->mf0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mf0;
                apArg1->mf0->m20 = apArg1->mf0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206ba40(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e6d0

// @f4 0x14216e740
namespace f4m_14216e740 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ec2ce0[];
void FUN_14206c290(Object*, int);

void* FUN_14216e740(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2ce0;
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e740

// @f4 0x14216e790
namespace f4m_14216e790 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216e790(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e790

// @f4 0x14216e7d0
namespace f4m_14216e7d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2588[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216e7d0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec2588;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216e7d0

// @f4 0x14216e800
namespace f4m_14216e800 {
class MemoryHeap_146577eb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);       // 0x60
};
extern MemoryHeap_146577eb0* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits { class Thunk; }

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class InstanceTraits::Thunk;
    void ReleaseInternal() const throw();
};

namespace InstanceTraits {
class Thunk : public RefCountBaseGC<328>
{
public:
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<Thunk*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else
                p->Release();
        }
    }
    T* pObject;
};

class Traits_FUN_14206e3c0
{
public:
    virtual ~Traits_FUN_14206e3c0() throw();
    char pad[0xc8 - 8];
};

namespace ClassTraits {
namespace fl {

class Math : public Traits_FUN_14206e3c0
{
public:
    static void operator delete(void* ptr)
    {
        DAT_146577eb0->Free(ptr);
    }
    void* FUN_14216e800(uint32_t flags);

    SPtr<InstanceTraits::Thunk> spInstanceTraits;     // 0xc8
};

// src: PC_PDB_2019 0x14216e800
void* Math::FUN_14216e800(uint32_t flags)
{
    this->Math::~Math();
    if (flags & 1)
        operator delete(this);
    return this;
}

}
}
}
}
}
}   // namespace f4m_14216e800

// @f4 0x14216e870
namespace f4m_14216e870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216e870(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e870

// @f4 0x14216e8b0
namespace f4m_14216e8b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216e8b0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e8b0

// @f4 0x14216e8f0
namespace f4m_14216e8f0 {
class Allocator_14216e8f0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* memory);
};

extern Allocator_14216e8f0* DAT_146577eb0;

struct Shared_14216e8f0
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void FUN_1420c6790(Shared_14216e8f0* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_14216e8f0 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_14216e8f0(uint32_t flags);

    Shared_14216e8f0* shared;   // 0xC8
};

void* Obj_14216e8f0::FUN_14216e8f0(uint32_t flags)
{
    Shared_14216e8f0* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_14216e8f0*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14216e8f0

// @f4 0x14216e960
namespace f4m_14216e960 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216e960(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e960

// @f4 0x14216e9a0
namespace f4m_14216e9a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xe8];
    Object2* mf0; // +0xf0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ebf540[];
void FUN_14206ba40(void*);
void FUN_14210ec90(void*, int);

void* FUN_14216e9a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebf540;
    apArg1->mf0->m18 = 0;
    if (apArg1->mf0 != 0)
    {
        FUN_14210ec90(apArg1->mf0, apArg2);
    }
    FUN_14206ba40(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216e9a0

// @f4 0x14216ea10
namespace f4m_14216ea10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216b120(void*, int);

void* FUN_14216ea10(void* apArg1, int apArg2)
{
    FUN_14216b120(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ea10

// @f4 0x14216ea50
namespace f4m_14216ea50 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14216b1b0(void*, int);

void* FUN_14216ea50(void* apArg1, int apArg2)
{
    FUN_14216b1b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ea50

// @f4 0x14216ea90
namespace f4m_14216ea90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216ea90(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ea90

// @f4 0x14216eb00
namespace f4m_14216eb00 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216eb00(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eb00

// @f4 0x14216eb40
namespace f4m_14216eb40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216eb40(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eb40

// @f4 0x14216eb80
namespace f4m_14216eb80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216eb80(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eb80

// @f4 0x14216ebf0
namespace f4m_14216ebf0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216ebf0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ebf0

// @f4 0x14216ec30
namespace f4m_14216ec30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216ec30(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ec30

// @f4 0x14216ec70
namespace f4m_14216ec70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206c290(void*, int);

void* FUN_14216ec70(void* apArg1, int apArg2)
{
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ec70

// @f4 0x14216ecb0
namespace f4m_14216ecb0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

extern Object3* DAT_146577eb0;
void* FUN_14206e3c0(void*);
void* FUN_1420c6790(void*, int);

void* FUN_14216ecb0(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ecb0

// @f4 0x14216ed20
namespace f4m_14216ed20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216ed20(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ed20

// @f4 0x14216ed60
namespace f4m_14216ed60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216ed60(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ed60

// @f4 0x14216eda0
namespace f4m_14216eda0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
class Namespace : public RefCountBaseGC<328> {};
}}}
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint8_t pad[0x18]; int RefCount; };
class ASString { public: ~ASString() { pNode->Release(); } ASStringNode* pNode; };
namespace AS3 { namespace Instances { namespace fl {
class QName {
public:
    virtual ~QName();
    void FUN_14206c290();                // base (Instances::fl::Object) dtor body, unnamed
    void* FUN_14216eda0(unsigned flags); // scalar deleting destructor
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASString LocalName;   // 40
    SPtr<Namespace> Ns;   // 48
};
}}}}}

namespace Scaleform { class MemoryHeap { public: virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void Free(void* p); }; }
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// unnamed: Instances::fl::QName scalar deleting destructor
void* Instances::fl::QName::FUN_14216eda0(unsigned flags) {
    Ns.~SPtr<Namespace>();
    LocalName.~ASString();
    FUN_14206c290();
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_14216eda0

// @f4 0x14216ee90
namespace f4m_14216ee90 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;

template <int Stat> class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat> class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    void Release() {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20

private:
    void ReleaseInternal() const;
};

class Object : public RefCountBaseGC<328> {};

template <class T> class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

class Traits {
public:
    virtual ~Traits();
};

namespace ClassTraits {
namespace fl {

class ReferenceError : public Traits {
public:
    void* FUN_14216ee90(unsigned int flags);

    // The object reference held at +0xC8.
    SPtr<Object>& HeldObjectRef() { return *reinterpret_cast<SPtr<Object>*>(reinterpret_cast<uint8_t*>(this) + 0xC8); }
};

// Scalar deleting destructor: drops the held reference, destroys the traits base and frees the block when asked.
void* ReferenceError::FUN_14216ee90(unsigned int flags)
{
    HeldObjectRef().~SPtr<Object>();
    this->Traits::~Traits();
    if (flags & 1) {
        DAT_146577eb0->Free(this);
    }
    return this;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216ee90

// @f4 0x14216ef00
namespace f4m_14216ef00 {
class Allocator_14216ef00
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* memory);
};

extern Allocator_14216ef00* DAT_146577eb0;

struct Shared_14216ef00
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void FUN_1420c6790(Shared_14216ef00* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_14216ef00 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_14216ef00(uint32_t flags);

    Shared_14216ef00* shared;   // 0xC8
};

void* Obj_14216ef00::FUN_14216ef00(uint32_t flags)
{
    Shared_14216ef00* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_14216ef00*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14216ef00

// @f4 0x14216ef70
namespace f4m_14216ef70 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206bcd0(void*, int);

void* FUN_14216ef70(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216ef70

// @f4 0x14216efb0
namespace f4m_14216efb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14206ba40(void*, int);

void* FUN_14216efb0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216efb0

// @f4 0x14216eff0
namespace f4m_14216eff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};


extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ec0860[];
extern void* (*DAT_1438a0488)(void*, int);
void* FUN_14206c290(void*);

void* FUN_14216eff0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec0860;
    DAT_1438a0488(apArg1->m40, apArg2);
    void* value2 = apArg1->m50;
    apArg1->m40 = 0;
    Object2* sub = (Object2*)(((unsigned __int64)value2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216eff0
