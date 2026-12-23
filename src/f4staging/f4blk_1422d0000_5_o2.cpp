// src/f4staging/f4blk_1422d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422d50f0
namespace f4m_1422d50f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    int m10;
    int m14;
    int m18;
    int m1c;
    uint8_t m20;
    uint8_t m21;
    uint8_t pad22[0x2];
    int m24;
    uint8_t m28;
    uint8_t pad29[0x3];
    uint32_t m2c[32];
    uint32_t mac;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern "C" void* DAT_142ee6ad0;
extern "C" void* DAT_142ee77f0;

void* FUN_1422d50f0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = &DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = &DAT_142ee77f0;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m21 = apArg2->m21;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->mac = apArg2->mac;
    if (apArg2->mac != 0)
    {
        uint64_t size = (uint64_t)apArg2->mac << 2;
        if (size > 0x80)
            size = 0x80;
        memcpy(apArg1->m2c, apArg2->m2c, size);
    }
    return apArg1;
}
}   // namespace f4m_1422d50f0

// @f4 0x1422d51b0
namespace f4m_1422d51b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    float m10; // +0x10
    float m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    unsigned char m21; // +0x21
    uint8_t pad22[0x2];
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x3];
    unsigned char m2c; // +0x2c
    uint8_t pad2d[0x7f];
    int mac; // +0xac
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee77f0[];
void* FUN_142936d44(void*, void*, unsigned __int64);

void* FUN_1422d51b0(Object* apArg1, Object2* apArg2, float apArg3, float apArg4, int apArg5, int apArg6, unsigned char apArg7, unsigned char apArg8, int apArg9, unsigned char apArg10, void* apArg11, int apArg12)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1();
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = DAT_142ee77f0;
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m20 = apArg7;
    apArg1->m21 = apArg8;
    apArg1->m24 = apArg9;
    apArg1->m28 = apArg10;
    apArg1->mac = ((unsigned int)apArg12 < 0x10 ? apArg12 : 0x10);
    if (apArg12 != 0)
    {
        FUN_142936d44(&apArg1->m2c, apArg11, ((unsigned __int64)(unsigned int)apArg12) << 2);
    }
    return apArg1;
}
}   // namespace f4m_1422d51b0

// @f4 0x1422d5290
namespace f4m_1422d5290 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee7890;

uint8_t * FUN_1422d5290(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee7890);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint64_t *)(self + 0x40) = *(uint64_t *)(a1 + 0x40);
    return self;
}
}   // namespace f4m_1422d5290

// @f4 0x1422d53f0
namespace f4m_1422d53f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
};

extern unsigned char DAT_142ee7a80[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d53f0(Object* apArg1, Object2* apArg2)
{
    FUN_1422d56e0(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7a80;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    return apArg1;
}
}   // namespace f4m_1422d53f0

// @f4 0x1422d54e0
namespace f4m_1422d54e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    unsigned char m1d; // +0x1d
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7930[];

void* FUN_1422d54e0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7930;
    apArg1->m10 = apArg2->m10;
    apArg1->m14 = apArg2->m14;
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m1d = apArg2->m1d;
    return apArg1;
}
}   // namespace f4m_1422d54e0

// @f4 0x1422d5550
namespace f4m_1422d5550 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    unsigned char m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object2*, int, int);
};

struct Object3
{
    int m0; // +0x0
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee7930[];

void* FUN_1422d5550(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, Object3* apArg5, unsigned char apArg6)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2 != 0)
    {
        apArg2->vf1(apArg2, apArg3, apArg4);
    }
    (&apArg1->m8)[0] = apArg2;
    apArg1->m10 = apArg3;
    apArg1->m14 = apArg4;
    apArg1->m0 = DAT_142ee7930;
    (&apArg1->m18)[0] = apArg5->m0;
    apArg1->m1c = apArg6;
    return apArg1;
}
}   // namespace f4m_1422d5550

// @f4 0x1422d55d0
namespace f4m_1422d55d0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee79d0;

uint8_t * FUN_1422d55d0(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee79d0);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v2 = *(uint32_t *)(a1 + 0x18);
    v3 = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = v3;
    *(uint32_t *)(self + 0x18) = v2;
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint64_t *)(self + 0x20) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x28) = *(uint64_t *)(a1 + 0x28);
    return self;
}
}   // namespace f4m_1422d55d0

// @f4 0x1422d5650
namespace f4m_1422d5650 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee79d0[];

uint64_t * FUN_1422d5650(uint64_t *argument1,int64_t *argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5)
{
  uint32_t value1;
  uint32_t value2;
  uint32_t value3;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee79d0);
  value1 = argument3[3];
  value2 = argument3[2];
  value3 = argument3[1];
  *(uint32_t *)(argument1 + 2) = *argument3;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value3;
  *(uint32_t *)(argument1 + 3) = value2;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[5] = argument5;
  argument1[4] = argument4;
  return argument1;
}
}   // namespace f4m_1422d5650

// @f4 0x1422d56e0
namespace f4m_1422d56e0 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142ee6ad0;
extern uint8_t DAT_142ee6c60;

uint8_t * FUN_1422d56e0(uint8_t *self,uint8_t *a1)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6ad0);
    if (*(int64_t **)(a1 + 8) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 8) + 8)))(*(int64_t **)(a1 + 8));
    }
    *(uint64_t *)(self + 8) = *(uint64_t *)(a1 + 8);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ee6c60);
    if (*(int64_t **)(a1 + 0x10) != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(a1 + 0x10) + 8)))(*(int64_t **)(a1 + 0x10));
    }
    *(uint64_t *)(self + 0x10) = *(uint64_t *)(a1 + 0x10);
    v2 = *(uint32_t *)(a1 + 0x24);
    v1 = *(uint32_t *)(a1 + 0x1c);
    v3 = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = v1;
    *(uint32_t *)(self + 0x20) = v3;
    *(uint32_t *)(self + 0x24) = v2;
    v1 = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = v1;
    return self;
}
}   // namespace f4m_1422d56e0

// @f4 0x1422d5770
namespace f4m_1422d5770 {
namespace Scaleform {
namespace Render {

extern void* DAT_142ee6ad0;
extern void* DAT_142ee6c60;

class DrawableImage {
public:
    virtual void Release();
    virtual void AddRef();
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
};

template<class T> class Point {
public:
    T x;
    T y;
    Point(T px, T py) : x(px), y(py) {}
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
    RectData(T l, T t, T r, T b) : Left(l), Top(t), Right(r), Bottom(b) {}
};

template<class T> class Rect : public RectData<T> {
public:
    Rect(T l, T t, T r, T b) : RectData<T>(l, t, r, b) {}
};

class DICommandBase {
public:
    void* vptr;
    DICommandBase() : vptr(&DAT_142ee6ad0) {}
};

class DICommand : public DICommandBase {
public:
    Ptr<DrawableImage> pImage;
    DICommand(DrawableImage* image, void* vt) : pImage(image) { vptr = vt; }
};

class DICommand_SourceRect : public DICommand {
public:
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

// src: PC_PDB_2019 0x1422d5770
DICommand_SourceRect::DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand(image, &DAT_142ee6c60), pSource(source),
      SourceRect(sr.Left, sr.Top, sr.Right, sr.Bottom),
      DestPoint(dp.x, dp.y)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d5770

// @f4 0x1422d5810
namespace f4m_1422d5810 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d5810(Object* apArg1, Object2* apArg2)
{
    FUN_1422d56e0(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7b40;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    apArg1->m40 = apArg2->m40;
    return apArg1;
}
}   // namespace f4m_1422d5810

// @f4 0x1422d5860
namespace f4m_1422d5860 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char DAT_142ee7b40[];
void FUN_1422d5770(void*, void*, void*, void*, void*);

void* FUN_1422d5860(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5, int apArg6, int apArg7, int apArg8, int apArg9, unsigned char apArg10)
{
    FUN_1422d5770(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142ee7b40;
    apArg1->m30 = apArg6;
    apArg1->m34 = apArg7;
    apArg1->m38 = apArg8;
    apArg1->m3c = apArg9;
    apArg1->m40 = apArg10;
    return apArg1;
}
}   // namespace f4m_1422d5860

// @f4 0x1422d5bc0
namespace f4m_1422d5bc0 {
// src: PC_PDB_2019 0x1422d5bc0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_146577eb0;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ee69c0[];
extern uint8_t DAT_142ee69d0[];
uint8_t* FUN_14211e2e0(uint8_t*, uint32_t);
uint8_t* FUN_14213e020(uint8_t*, uint8_t*);
uint8_t* FUN_1423f47f0(uint8_t*, uint8_t*);
void FUN_14210ec90(uint8_t*);
void FUN_14213ed30(uint8_t*, uint8_t*);

struct Vol1422d5bc0_148_uint64_t
{
    uint8_t pad0[0x148];
    uint64_t volatile f;
};

struct Vol1422d5bc0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t FUN_1422d5bc0(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint32_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint8_t* t8;
    uint8_t* r9;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol1422d5bc0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    ((Vol1422d5bc0_148_uint64_t*)(a0))->f = a1;
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ee69c0;
    *(uint64_t*)(a0 + 0x150) = a2;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)DAT_142ee69d0;
    FUN_14211e2e0((a0 + 0x158), 0);
    *(uint64_t*)(a0 + 0x180) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x188) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x190) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x198) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1a0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3);
    *(uint64_t*)(a0 + 0x1a8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x8);
    *(uint64_t*)(a0 + 0x1b0) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x10);
    *(uint64_t*)(a0 + 0x1b8) = *(uint64_t*)((uint8_t*)(uint8_t*)a3 + 0x18);
    if (((uint64_t)(a0 + 0x38) != (uint64_t)0)) {
        t0 = DAT_146577eb0;
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
        r2 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78))(t0, a0);
        t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x78);
        r4 = FUN_14213e020((a0 + 0x38), (uint8_t*)r2);
        v0 = (a0 + 0x38);
        v1 = r4;
    } else {
        v0 = 0;
        v1 = 0;
    }
    *(uint64_t*)(a0 + 0x30) = (uint64_t)v1;
    t5 = DAT_146577eb0;
    h8 = 2;
    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
    r7 = ((uint64_t (*)(uint64_t, uint8_t*, uint32_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70))(t5, a0, 0xf0, (uint8_t*)&h8);
    t8 = *(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x70);
    if ((r7 != (uint64_t)0)) {
        r9 = FUN_1423f47f0((uint8_t*)r7, a0);
        v2 = r9;
        v3 = r9;
    } else {
        v2 = 0;
        v3 = 0;
    }
    if ((*(uint64_t*)(a0 + 0x198) != (uint64_t)0)) {
        FUN_14210ec90((uint8_t*)*(uint64_t*)(a0 + 0x198));
    }
    *(uint64_t*)(a0 + 0x198) = (uint64_t)v2;
    if ((((uint64_t*)(a0 + 0x148))[0] != (uint64_t)0)) {
        FUN_14213ed30((uint8_t*)*(uint64_t*)(a0 + 0x148), (a0 + 0x10));
    }
    return (uint64_t)a0;
}
}   // namespace f4m_1422d5bc0
