// src/f4staging/f4blk_142160000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14216f070
namespace f4m_14216f070 {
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

void* FUN_14216f070(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f070

// @f4 0x14216f0e0
namespace f4m_14216f0e0 {
class Allocator_14216f0e0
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

extern Allocator_14216f0e0* DAT_146577eb0;

struct Shared_14216f0e0
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void FUN_1420c6790(Shared_14216f0e0* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_14216f0e0 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_14216f0e0(uint32_t flags);

    Shared_14216f0e0* shared;   // 0xC8
};

void* Obj_14216f0e0::FUN_14216f0e0(uint32_t flags)
{
    Shared_14216f0e0* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_14216f0e0*)((uintptr_t)object - 1);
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
}   // namespace f4m_14216f0e0

// @f4 0x14216f150
namespace f4m_14216f150 {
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

void* FUN_14216f150(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f150

// @f4 0x14216f190
namespace f4m_14216f190 {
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

void* FUN_14216f190(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f190

// @f4 0x14216f1d0
namespace f4m_14216f1d0 {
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

void* FUN_14216f1d0(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f1d0

// @f4 0x14216f240
namespace f4m_14216f240 {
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

void* FUN_14216f240(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f240

// @f4 0x14216f280
namespace f4m_14216f280 {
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

void* FUN_14216f280(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f280

// @f4 0x14216f2c0
namespace f4m_14216f2c0 {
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

void* FUN_14216f2c0(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f2c0

// @f4 0x14216f340
namespace f4m_14216f340 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TypeErrorTraits;
struct Object2;
struct Object3;

struct TypeErrorTraits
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

// src: PC_PDB_2019 0x14216f340 (Scaleform::GFx::AS3::ClassTraits::fl::TypeError scalar deleting destructor)
void* TypeErrorTraits_ScalarDeletingDestructor(TypeErrorTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                FUN_1420c6790(value2, flags);
            }
        }
    }
    FUN_14206e3c0(self);
    if ((flags & 1) != 0)
    {
        DAT_146577eb0->vf12(self);
    }
    return self;
}
}   // namespace f4m_14216f340

// @f4 0x14216f3b0
namespace f4m_14216f3b0 {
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

void* FUN_14216f3b0(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f3b0

// @f4 0x14216f420
namespace f4m_14216f420 {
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

void* FUN_14216f420(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f420

// @f4 0x14216f490
namespace f4m_14216f490 {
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
void FUN_14216b910(void*, int);

void* FUN_14216f490(void* apArg1, int apArg2)
{
    FUN_14216b910(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f490

// @f4 0x14216f4d0
namespace f4m_14216f4d0 {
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
extern unsigned char DAT_142ec30d0[];
void FUN_14206e550(Object*, int);

void* FUN_14216f4d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec30d0;
    FUN_14206e550(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f4d0

// @f4 0x14216f520
namespace f4m_14216f520 {
struct Manager_14216b560;
struct Object_14216b9b0;

struct RefCounted_14216f520
{
    uint8_t unk00[0x20];
    uint32_t flags;              
};

struct Object_14216f520
{
    uint8_t unk00[0xd8];
    uintptr_t unkD8;             
};

struct Manager_14216f520
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Object_14216f520* object);
};

extern Manager_14216b560* DAT_146577eb0;
void FUN_1420c6790(void*);
void FUN_14206cfd0(Object_14216b9b0*);

Object_14216f520* FUN_14216f520(Object_14216f520* object, int destroy)
{
    uintptr_t ref = object->unkD8;
    if (ref != 0)
    {
        if (ref & 1)
        {
            object->unkD8 = ref - 1;
        }
        else
        {
            RefCounted_14216f520* counted = (RefCounted_14216f520*)ref;
            uint32_t flags = counted->flags;
            if ((flags & 0x3fffff) != 0)
            {
                counted->flags = flags - 1;
                FUN_1420c6790(counted);
            }
        }
    }

    FUN_14206cfd0(reinterpret_cast<Object_14216b9b0*>(object));

    if (destroy & 1)
    {
        Manager_14216f520* manager = (*reinterpret_cast<Manager_14216f520**>(&DAT_146577eb0));
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_14216f520

// @f4 0x14216f590
namespace f4m_14216f590 {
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

void* FUN_14216f590(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f590

// @f4 0x14216f5d0
namespace f4m_14216f5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf8a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216f5d0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebf8a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216f5d0

// @f4 0x14216f600
namespace f4m_14216f600 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf8a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216f600(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebf8a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216f600

// @f4 0x14216f630
namespace f4m_14216f630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf8a8[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216f630(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebf8a8;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216f630

// @f4 0x14216f660
namespace f4m_14216f660 {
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

void* FUN_14216f660(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f660

// @f4 0x14216f6d0
namespace f4m_14216f6d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct XMLClassTraits;
struct Object2;
struct Object3;

struct XMLClassTraits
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

// src: PC_PDB_2019 0x14216f6d0 (Scaleform::GFx::AS3::ClassTraits::fl::XML vector deleting destructor)
void* XMLClassTraits_VectorDeletingDestructor(XMLClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                FUN_1420c6790(value2, flags);
            }
        }
    }
    FUN_14206e3c0(self);
    if ((flags & 1) != 0)
    {
        DAT_146577eb0->vf12(self);
    }
    return self;
}
}   // namespace f4m_14216f6d0

// @f4 0x14216f740
namespace f4m_14216f740 {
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

void* FUN_14216f740(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f740

// @f4 0x14216f780
namespace f4m_14216f780 {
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

void* FUN_14216f780(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f780

// @f4 0x14216f7c0
namespace f4m_14216f7c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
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

extern Object4* DAT_146577eb0;
extern unsigned char DAT_142ec1950[];
void FUN_14206c290(void*);
void FUN_1420c6790(void*, int);
void FUN_1421aca00(void*);

void* FUN_14216f7c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec1950;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f7c0

// @f4 0x14216f840
namespace f4m_14216f840 {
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
void FUN_14216bb90(void*, int);

void* FUN_14216f840(void* apArg1, int apArg2)
{
    FUN_14216bb90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f840

// @f4 0x14216f880
namespace f4m_14216f880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object3* m40; // +0x40
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4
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

extern Object4* DAT_146577eb0;
extern unsigned char DAT_142ec1950[];
void FUN_14206c290(void*);
void FUN_1420c6790(void*, int);
void FUN_1421aca00(void*);

void* FUN_14216f880(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec1950;
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object2*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    void* value4 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f880

// @f4 0x14216f900
namespace f4m_14216f900 {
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
void FUN_14216bc90(void*, int);

void* FUN_14216f900(void* apArg1, int apArg2)
{
    FUN_14216bc90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f900

// @f4 0x14216f940
namespace f4m_14216f940 {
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

void* FUN_14216f940(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216f940

// @f4 0x14216f9b0
namespace f4m_14216f9b0 {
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

void* FUN_14216f9b0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f9b0

// @f4 0x14216f9f0
namespace f4m_14216f9f0 {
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

void* FUN_14216f9f0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216f9f0

// @f4 0x14216fa30
namespace f4m_14216fa30 {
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
void FUN_14216bdd0(void*, int);

void* FUN_14216fa30(void* apArg1, int apArg2)
{
    FUN_14216bdd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fa30

// @f4 0x14216fa70
namespace f4m_14216fa70 {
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
void FUN_14216bef0(void*, int);

void* FUN_14216fa70(void* apArg1, int apArg2)
{
    FUN_14216bef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fa70

// @f4 0x14216fab0
namespace f4m_14216fab0 {
// Refcounted base of every AS3 object; only the reference count is used here.
// src: PDB 1.10.155 RefCountBaseGC<328>
struct RefCountBaseGC {
    const void* __vftable;    // 0x00
    unsigned char pad0[0x18]; // 0x08
    unsigned int RefCount;    // 0x20
    unsigned char pad1[0x1C]; // 0x24
};

// src: PDB 1.10.155 Scaleform::GFx::ASStringNode
struct ASStringNode {
    const char* pData;      // 0x00
    void* pManager;         // 0x08
    ASStringNode* pLower;   // 0x10
    unsigned int RefCount;  // 0x18
    unsigned int HashFlags; // 0x1C
    unsigned int Size;      // 0x20
};

// src: PDB 1.10.155 Scaleform::GFx::ASString
struct ASString {
    ASStringNode* pNode;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr {
    T* pObject;
};

struct XML;

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XML
struct XML : RefCountBaseGC {
    ASString Text;    // 0x40
    SPtr<XML> Parent; // 0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl::XMLText
struct XMLText : XML {};

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap {
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

extern const unsigned char DAT_142ec1950[]; // Scaleform::GFx::AS3::Instances::fl::XML vftable
extern MemoryHeap* DAT_146577eb0;           // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void FUN_1420c6790(void* pObject); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal
extern void FUN_1421aca00(ASStringNode* pNode); // src: PDB 1.10.155 ASStringNode::ReleaseNode
extern void FUN_14206c290(void* pInstance);     // src: PDB 1.10.155 Instance::~Instance

// Scaleform::GFx::AS3::Instances::fl::XMLText::`scalar deleting destructor'
// src: PC_PDB_2019 0x14216fab0
void* FUN_14216fab0(XMLText* self, int a2)
{
    self->__vftable = DAT_142ec1950;

    XML* pParent = self->Parent.pObject;
    if (pParent != nullptr) {
        if ((reinterpret_cast<unsigned __int64>(pParent) & 1) != 0) {
            self->Parent.pObject = reinterpret_cast<XML*>(reinterpret_cast<char*>(pParent) - 1);
        } else {
            unsigned int refCount = pParent->RefCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pParent->RefCount = refCount - 1;
                FUN_1420c6790(pParent);
            }
        }
    }

    ASStringNode* pNode = self->Text.pNode;
    if (--pNode->RefCount == 0)
        FUN_1421aca00(pNode);

    FUN_14206c290(self);

    if ((a2 & 1) != 0)
        DAT_146577eb0->Free(self);

    return self;
}
}   // namespace f4m_14216fab0

// @f4 0x14216fb30
namespace f4m_14216fb30 {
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

void* FUN_14216fb30(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216fb30

// @f4 0x14216fba0
namespace f4m_14216fba0 {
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

void* FUN_14216fba0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fba0

// @f4 0x14216fbe0
namespace f4m_14216fbe0 {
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

void* FUN_14216fbe0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fbe0

// @f4 0x14216fc20
namespace f4m_14216fc20 {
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

void* FUN_14216fc20(Object* apArg1, int apArg2)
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
}   // namespace f4m_14216fc20

// @f4 0x14216fc90
namespace f4m_14216fc90 {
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

void* FUN_14216fc90(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fc90

// @f4 0x14216fcd0
namespace f4m_14216fcd0 {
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

void* FUN_14216fcd0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216fcd0

// @f4 0x14216fd10
namespace f4m_14216fd10 {
extern "C" double modf(double x, double* intpart);

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    const char* pData;       // 0x00
    char pad08[0x10];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2Number(double& v) const;
    unsigned long Flags;
    char pad[4];
    void* Bonus;
    double number;
    int GetKind() const { return Flags & 0x1f; }
};

class VM
{
public:
    enum ErrorID { eOutOfRangeError = 0x3ed };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

struct Traits
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Impl {
class SparseArray
{
public:
    void Append(unsigned argc, const Value* argv);
    void Resize(uint64_t newSize);
};
}

namespace Instances { namespace fl {

class Object
{
public:
    virtual void v0();
    char pad08[0x20];
    Traits* pTraits;                // 0x28
    char pad30[0x10];
};

class Array : public Object
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    Impl::SparseArray SA;           // 0x40
};

// src: PC_PDB_2019 0x14216fd10
void Array::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc == 1 && (unsigned)(argv[0].GetKind() - 2) <= 2)
    {
        double num;
        double intp;
        bool bad = false;
        if (argv[0].GetKind() == 4 && modf(argv[0].number, &intp) != 0.0)
            bad = true;
        else
        {
            if (!argv[0].Convert2Number(num).ok)
                return;
            if (num < 0.0)
                bad = true;
        }
        if (bad)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
            return;
        }
        SA.Resize((unsigned int)(int64_t)num);
    }
    else
        SA.Append(argc, argv);
}

}}
}}}
}   // namespace f4m_14216fd10
