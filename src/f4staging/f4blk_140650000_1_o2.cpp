// src/f4staging/f4blk_140650000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140651870
namespace f4m_140651870 {
struct Sky;
struct Object2;
struct Object3;
struct Object4;

struct Sky
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x28];
    Object2* pCurrentClimate; // +0x40
    uint8_t pad48[0x48];
    Object3* pMasser; // +0x90
    Object4* pSecunda; // +0x98
};

struct Object2
{
    uint8_t pad0[0x85];
    unsigned char m85; // +0x85
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

extern float DAT_143718c90;
extern float DAT_143718ca8;
extern float DAT_143718cc0;
extern float DAT_143718cd8;
extern float DAT_143718cf0;
extern float DAT_143718d20;
extern float DAT_143718d38;
extern float DAT_143718d50;
extern float DAT_143718d68;
extern float DAT_143718d80;
extern int DAT_143718d08;
extern int DAT_143718d98;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140646f20(void*, const char*, float, float, float, float, float, int);
void* FUN_1406473e0(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void FUN_140651870(Sky* apThis)
{
    void* result;
    void* result2;
    void* result3;
    void* value5;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* value11;
    void* result8;
    void* value12;
    void* result9;
    if (apThis->pCurrentClimate != 0)
    {
        if ((apThis->pCurrentClimate->m85 & 0x80) != 0)
        {
            if (apThis->pMasser != 0)
            {
                goto L_f9;
            }
            if (DAT_1438cce00 != 2)
            {
                result = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            result2 = FUN_141b0efd0(DAT_1438cc980, 0xd8, 0, 0);
            void* value4;
            if (result2 != 0)
            {
                result3 = FUN_140646f20(result2, "Masser", DAT_143718c90, DAT_143718ca8, DAT_143718cc0, DAT_143718cd8, DAT_143718cf0, DAT_143718d08);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            value5 = apThis->m10;
            apThis->pMasser = (Object3*)value4;
            result4 = FUN_1406473e0(value4, value5);
        }
        else
        {
            if (apThis->pMasser != 0)
            {
                result5 = apThis->pMasser->vf0(1);
            }
            apThis->pMasser = 0;
        }
        L_f9: ;
        if ((apThis->pCurrentClimate->m85 & 0x40) != 0)
        {
            if (apThis->pSecunda != 0)
            {
                return;
            }
            if (DAT_1438cce00 != 2)
            {
                result6 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            result7 = FUN_141b0efd0(DAT_1438cc980, 0xd8, 0, 0);
            value11 = 0;
            if (result7 != 0)
            {
                result8 = FUN_140646f20(result7, "Secunda", DAT_143718d20, DAT_143718d38, DAT_143718d50, DAT_143718d68, DAT_143718d80, DAT_143718d98);
                value11 = result8;
            }
            value12 = apThis->m10;
            apThis->pSecunda = (Object4*)value11;
            FUN_1406473e0(value11, value12);
            return;
        }
        if (apThis->pSecunda != 0)
        {
            result9 = apThis->pSecunda->vf0(1);
        }
        apThis->pSecunda = 0;
    }
}
}   // namespace f4m_140651870

// @f4 0x140651a60
namespace f4m_140651a60 {
// The engine singleton whose +0x48 slot tracks the attached object.
// src: reasoned name
struct GlobalObject {
    uint8_t pad000[0x48];
    void*   field48;   // +0x48
};

// The object being attached / detached.  src: reasoned name
struct Attachment {
    uint8_t  pad000[0x48];
    void*    field48;   // +0x48  current attachment
    void*    field50;   // +0x50
    void*    field58;   // +0x58
    void*    field60;   // +0x60
    void*    field68;   // +0x68
    uint8_t  pad070[0x2f0];
    uint32_t field360;  // +0x360
    uint8_t  pad364[0x2c];
    uint32_t field390;  // +0x390
    uint32_t field394;  // +0x394
};

extern "C" GlobalObject* DAT_1458d3300;
extern "C" void FUN_140651be0(Attachment* self, void* a2, bool a3, bool a4);

// Attaches or clears the attachment flags.  src: reasoned name
void FUN_140651a60(Attachment* self, void* a2, bool a3, bool a4)
{
    if (self->field48 != NULL)
    {
        if (a3)
        {
            self->field60 = a2;
        }
        else
        {
            self->field58 = a2;
            DAT_1458d3300->field48 = NULL;
            self->field68 = NULL;
        }

        if (!a4)
            return;

        if (self->field50 != NULL && (self->field394 & 8) == 0)
        {
            self->field394 |= 8;
            self->field390 = self->field360;
            return;
        }

        if (self->field50 != NULL)
            return;

        self->field394 &= ~8;
        self->field390 = 0;
        return;
    }

    FUN_140651be0(self, a2, a3, a4);
}
}   // namespace f4m_140651a60

// @f4 0x140651ae0
namespace f4m_140651ae0 {
struct Object;
struct Type1_50;
struct Type_145aa4388;
struct Local8;
struct Type_146721b70;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	Type1_50* p50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	char pad70[0x18];
	unsigned __int64 u88;
	char pad90[0x10];
	unsigned __int64 ua0;
	char pada8[0x2e8];
	unsigned int u390;
	unsigned int u394;
};

struct Type1_50
{
	char pad00[0xdb8];
	unsigned __int64 udb8;
};

struct Member110_Type_145aa4388
{
	char data[0x8];
};

struct Type_145aa4388
{
	char pad00[0x110];
	Member110_Type_145aa4388 k110;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type_146721b70
{
	char pad00[0x2f8];
	unsigned __int64 u2f8;
};

extern Type_145aa4388* DAT_145aa4388;
extern unsigned int DAT_1438cce04;
extern Type_146721b70* DAT_146721b70;
unsigned char FUN_140c6b9b0(void*, unsigned __int64);
void FUN_140c6b4c0(void*, unsigned __int64, void*, unsigned int);
void FUN_140646520(unsigned __int64);
void FUN_140646600(unsigned __int64);
void FUN_140649a70(unsigned __int64);
void FUN_140651d00(Object*);
void FUN_140655620(Object*);
void FUN_140655be0(Object*, unsigned int);

void FUN_140651ae0(Object* apThis)
{
	Local8 kLocal8;
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	unsigned __int64 v1 = v0->udb8;
	if (v1)
	{
	unsigned char r0 = FUN_140c6b9b0(&DAT_145aa4388->k110, v1);
	if ((unsigned char)r0)
	{
	kLocal8.u0 = DAT_1438cce04;
	FUN_140c6b4c0(&DAT_145aa4388->k110, v1, &kLocal8, 0);
	}
	}
	}
	unsigned __int64 v2 = apThis->u88;
	apThis->u394 = apThis->u394 & 0xfffffff7;
	apThis->u60 = 0;
	apThis->u58 = 0;
	apThis->p50 = 0;
	apThis->u48 = 0;
	apThis->u68 = 0;
	apThis->u390 = 0;
	if (v2)
	{
	FUN_140646520(v2);
	FUN_140646600(apThis->u88);
	}
	unsigned __int64 v3 = apThis->ua0;
	if (v3)
	{
	FUN_140649a70(v3);
	}
	Type_146721b70* v4 = DAT_146721b70;
	if (v4)
	{
	v4->u2f8 = 0;
	}
	FUN_140651d00(apThis);
	FUN_140655620(apThis);
	FUN_140655be0(apThis, 0);
	apThis->u394 = apThis->u394 & 0xffbfffff;
}
}   // namespace f4m_140651ae0

// @f4 0x140651be0
namespace f4m_140651be0 {
struct Object;
struct Type_1458d3300;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	char pad68[0x2f0];
	float f358;
	float f35c;
	unsigned int u360;
	char pad364[0x30];
	unsigned int u394;
};

struct Type_1458d3300
{
	char pad00[0x48];
	unsigned __int64 u48;
};

extern Type_1458d3300* DAT_1458d3300;
extern unsigned __int64 DAT_1458d0ac0;
void FUN_140651ae0();
float FUN_140d1dae0(unsigned __int64);

unsigned int FUN_140651be0(Object* apThis, unsigned __int64 auiArg1, unsigned char auiArg2)
{
	FUN_140651ae0();
	apThis->u48 = auiArg1;
	if ((unsigned char)((unsigned char)auiArg2))
	{
	apThis->u60 = auiArg1;
	apThis->u58 = 0;
	}
	else
	{
	apThis->u58 = auiArg1;
	apThis->u60 = 0;
	}
	apThis->u50 = 0;
	apThis->u360 = 0x3f800000;
	DAT_1458d3300->u48 = 0;
	float r1 = FUN_140d1dae0(DAT_1458d0ac0);
	unsigned int v0 = apThis->u394;
	apThis->f358 = r1;
	apThis->f35c = r1;
	apThis->u394 = (v0 & 0xfffffffe) | 2;
	return (v0 & 0xfffffffe) | 2;
}
}   // namespace f4m_140651be0

// @f4 0x140651c80
namespace f4m_140651c80 {
struct FUN_140651c80_Target
{
    uint8_t unk00[0x60];
    uint64_t unk60;
    uint8_t unk68[0x32c];
    uint32_t unk394;
};

extern "C" void FUN_140651c80(FUN_140651c80_Target* self)
{
    if (self->unk60 != 0)
    {
        self->unk394 |= 0x200000;
        self->unk60 = 0;
    }
}
}   // namespace f4m_140651c80

// @f4 0x140651cb0
namespace f4m_140651cb0 {
extern "C" void* FUN_14048f660(void* self);
extern "C" void* FUN_140152c90(uint32_t id);

extern "C" void* FUN_140651cb0(void* self, uint8_t force)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr || force != 0) {
        void* obj = *reinterpret_cast<void**>(p + 0x40);
        void* result = FUN_14048f660(reinterpret_cast<uint8_t*>(obj) + 0x50);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    if (*reinterpret_cast<void**>(p + 0x58) == nullptr) {
        void* result = FUN_140152c90(0x15E);
        *reinterpret_cast<void**>(p + 0x58) = result;
    }
    return *reinterpret_cast<void**>(p + 0x58);
}
}   // namespace f4m_140651cb0
