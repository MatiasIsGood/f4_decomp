// src/f4staging/f4blk_1422d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422d3040
namespace f4m_1422d3040 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee71c0[];

uint64_t * FUN_1422d3040(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee71c0);
  return argument1;
}
}   // namespace f4m_1422d3040

// @f4 0x1422d3090
namespace f4m_1422d3090 {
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
extern unsigned char DAT_142ee7260[];

void* FUN_1422d3090(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7260;
    return apArg1;
}
}   // namespace f4m_1422d3090

// @f4 0x1422d30e0
namespace f4m_1422d30e0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7260[];

uint64_t * FUN_1422d30e0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7260);
  return argument1;
}
}   // namespace f4m_1422d30e0

// @f4 0x1422d3130
namespace f4m_1422d3130 {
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
extern unsigned char DAT_142ee7300[];

void* FUN_1422d3130(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7300;
    return apArg1;
}
}   // namespace f4m_1422d3130

// @f4 0x1422d3180
namespace f4m_1422d3180 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7300[];

uint64_t * FUN_1422d3180(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7300);
  return argument1;
}
}   // namespace f4m_1422d3180

// @f4 0x1422d31d0
namespace f4m_1422d31d0 {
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
extern unsigned char DAT_142ee73a0[];

void* FUN_1422d31d0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee73a0;
    return apArg1;
}
}   // namespace f4m_1422d31d0

// @f4 0x1422d3220
namespace f4m_1422d3220 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee73a0[];

uint64_t * FUN_1422d3220(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee73a0);
  return argument1;
}
}   // namespace f4m_1422d3220

// @f4 0x1422d3270
namespace f4m_1422d3270 {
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
extern unsigned char DAT_142ee7440[];

void* FUN_1422d3270(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7440;
    return apArg1;
}
}   // namespace f4m_1422d3270

// @f4 0x1422d32c0
namespace f4m_1422d32c0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7440[];

uint64_t * FUN_1422d32c0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7440);
  return argument1;
}
}   // namespace f4m_1422d32c0

// @f4 0x1422d3310
namespace f4m_1422d3310 {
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
extern unsigned char DAT_142ee74e0[];

void* FUN_1422d3310(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee74e0;
    return apArg1;
}
}   // namespace f4m_1422d3310

// @f4 0x1422d3360
namespace f4m_1422d3360 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee74e0[];

uint64_t * FUN_1422d3360(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee74e0);
  return argument1;
}
}   // namespace f4m_1422d3360

// @f4 0x1422d33b0
namespace f4m_1422d33b0 {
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
extern unsigned char DAT_142ee7640[];

void* FUN_1422d33b0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7640;
    return apArg1;
}
}   // namespace f4m_1422d33b0

// @f4 0x1422d3400
namespace f4m_1422d3400 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7640[];

uint64_t * FUN_1422d3400(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7640);
  return argument1;
}
}   // namespace f4m_1422d3400

// @f4 0x1422d3450
namespace f4m_1422d3450 {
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
extern unsigned char DAT_142ee77a0[];

void* FUN_1422d3450(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee77a0;
    return apArg1;
}
}   // namespace f4m_1422d3450

// @f4 0x1422d34a0
namespace f4m_1422d34a0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee77a0[];

uint64_t * FUN_1422d34a0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee77a0);
  return argument1;
}
}   // namespace f4m_1422d34a0

// @f4 0x1422d34f0
namespace f4m_1422d34f0 {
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
extern unsigned char DAT_142ee7840[];

void* FUN_1422d34f0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7840;
    return apArg1;
}
}   // namespace f4m_1422d34f0

// @f4 0x1422d3540
namespace f4m_1422d3540 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7840[];

uint64_t * FUN_1422d3540(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7840);
  return argument1;
}
}   // namespace f4m_1422d3540

// @f4 0x1422d3590
namespace f4m_1422d3590 {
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
extern unsigned char DAT_142ee78e0[];

void* FUN_1422d3590(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee78e0;
    return apArg1;
}
}   // namespace f4m_1422d3590

// @f4 0x1422d35e0
namespace f4m_1422d35e0 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee78e0[];

uint64_t * FUN_1422d35e0(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee78e0);
  return argument1;
}
}   // namespace f4m_1422d35e0

// @f4 0x1422d3630
namespace f4m_1422d3630 {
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
extern unsigned char DAT_142ee7980[];

void* FUN_1422d3630(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee7980;
    return apArg1;
}
}   // namespace f4m_1422d3630

// @f4 0x1422d3680
namespace f4m_1422d3680 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee7980[];

uint64_t * FUN_1422d3680(uint64_t *argument1,int64_t *argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee7980);
  return argument1;
}
}   // namespace f4m_1422d3680

// @f4 0x1422d36d0
namespace f4m_1422d36d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6cb0[];
void FUN_1422d56e0(void*);

void* FUN_1422d36d0(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee6cb0;
    return apArg1;
}
}   // namespace f4m_1422d36d0

// @f4 0x1422d3700
namespace f4m_1422d3700 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_ApplyFilter>'s vtable (no symbol either)
extern const void* const DAT_142ee6cb0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ApplyFilter;

// src: PC_PDB_2019 0x1422d3700
template <>
DICommand_SourceRectImpl<DICommand_ApplyFilter>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6cb0;
}
}
}
}   // namespace f4m_1422d3700

// @f4 0x1422d3730
namespace f4m_1422d3730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6fa0[];
void FUN_1422d56e0(void*);

void* FUN_1422d3730(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee6fa0;
    return apArg1;
}
}   // namespace f4m_1422d3730

// @f4 0x1422d3760
namespace f4m_1422d3760 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_ColorTransform>'s vtable (no symbol either)
extern const void* const DAT_142ee6fa0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d3760
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6fa0;
}
}
}
}   // namespace f4m_1422d3760

// @f4 0x1422d3790
namespace f4m_1422d3790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7060[];
void FUN_1422d56e0(void*);

void* FUN_1422d3790(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee7060;
    return apArg1;
}
}   // namespace f4m_1422d3790

// @f4 0x1422d37c0
namespace f4m_1422d37c0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_Compare>'s vtable (no symbol either)
extern const void* const DAT_142ee7060[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Compare;

// src: PC_PDB_2019 0x1422d37c0
template <>
DICommand_SourceRectImpl<DICommand_Compare>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee7060;
}
}
}
}   // namespace f4m_1422d37c0

// @f4 0x1422d37f0
namespace f4m_1422d37f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6e10[];
void FUN_1422d56e0(void*);

void* FUN_1422d37f0(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee6e10;
    return apArg1;
}
}   // namespace f4m_1422d37f0

// @f4 0x1422d3820
namespace f4m_1422d3820 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_CopyChannel>'s vtable (no symbol either)
extern const void* const DAT_142ee6e10[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1422d3820
template <>
DICommand_SourceRectImpl<DICommand_CopyChannel>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6e10;
}
}
}
}   // namespace f4m_1422d3820

// @f4 0x1422d3850
namespace f4m_1422d3850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6ed0[];
void FUN_1422d56e0(void*);

void* FUN_1422d3850(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee6ed0;
    return apArg1;
}
}   // namespace f4m_1422d3850

// @f4 0x1422d3880
namespace f4m_1422d3880 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_CopyPixels>'s vtable (no symbol either)
extern const void* const DAT_142ee6ed0[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1422d3880
template <>
DICommand_SourceRectImpl<DICommand_CopyPixels>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee6ed0;
}
}
}
}   // namespace f4m_1422d3880

// @f4 0x1422d38b0
namespace f4m_1422d38b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7580[];
void FUN_1422d56e0(void*);

void* FUN_1422d38b0(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee7580;
    return apArg1;
}
}   // namespace f4m_1422d38b0

// @f4 0x1422d38e0
namespace f4m_1422d38e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7580[];
void FUN_1422d5770(void*, void*, void*, void*, void*);

void* FUN_1422d38e0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    FUN_1422d5770(apArg1, apArg2, apArg3, apArg4, apArg5);
    apArg1->m0 = DAT_142ee7580;
    return apArg1;
}
}   // namespace f4m_1422d38e0

// @f4 0x1422d3910
namespace f4m_1422d3910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee76e0[];
void FUN_1422d56e0(void*);

void* FUN_1422d3910(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee76e0;
    return apArg1;
}
}   // namespace f4m_1422d3910

// @f4 0x1422d3940
namespace f4m_1422d3940 {
// src: PC_PDB_2019 0x1422d3940

namespace Scaleform
{
namespace Render
{

class DrawableImage
{
};

template <typename T>
class Rect
{
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Point
{
    T x;
    T y;
};

class DICommand_SourceRect
{
public:
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

extern void* DAT_142ee76e0;

template <typename T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
};

template <typename T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    *reinterpret_cast<void**>(this) = &DAT_142ee76e0;
}

template class DICommand_SourceRectImpl<int>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d3940

// @f4 0x1422d3970
namespace f4m_1422d3970 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7a20[];
void FUN_1422d56e0(void*);

void* FUN_1422d3970(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee7a20;
    return apArg1;
}
}   // namespace f4m_1422d3970

// @f4 0x1422d39a0
namespace f4m_1422d39a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];
// DICommand_SourceRectImpl<DICommand_Scroll>'s vtable (no symbol either)
extern const void* const DAT_142ee7a20[];

namespace Scaleform {
namespace Render {
class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
};

class DrawableImage : public Image
{
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point
{
public:
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp);
    ~DICommand_SourceRectImpl() {}
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1422d39a0
template <>
DICommand_SourceRectImpl<DICommand_Scroll>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sr, const Point<long>& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    vtable = DAT_142ee7a20;
}
}
}
}   // namespace f4m_1422d39a0

// @f4 0x1422d39d0
namespace f4m_1422d39d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee7ae0[];
void FUN_1422d56e0(void*);

void* FUN_1422d39d0(Object* apArg1)
{
    FUN_1422d56e0(apArg1);
    apArg1->m0 = DAT_142ee7ae0;
    return apArg1;
}
}   // namespace f4m_1422d39d0

// @f4 0x1422d3a00
namespace f4m_1422d3a00 {
// src: PC_PDB_2019 0x1422d3a00

namespace Scaleform {
namespace Render {

struct DICommand_Threshold {};

class DrawableImage {};

template<class T> class Point {
public:
    T x;
    T y;
};

template<class T> class RectData {
public:
    T Left;
    T Top;
    T Right;
    T Bottom;
};

template<class T> class Rect : public RectData<T> {};

class DICommand_SourceRect {
public:
    void* vptr;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

extern void* DAT_142ee7ae0;

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect {
public:
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp);
};

template<class T>
DICommand_SourceRectImpl<T>::DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, Rect<long> const& sr, Point<long> const& dp)
    : DICommand_SourceRect(image, source, sr, dp)
{
    this->vptr = &DAT_142ee7ae0;
}

template class DICommand_SourceRectImpl<DICommand_Threshold>;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d3a00

// @f4 0x1422d3a50
namespace f4m_1422d3a50 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422d3a50(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422d3a50

// @f4 0x1422d3ab0
namespace f4m_1422d3ab0 {
struct RefObject_1422d3ab0 {
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d3ab0 {
    RefObject_1422d3ab0* ref;
};

struct Holder_1422d3ab0 {
    RefObject_1422d3ab0* ref;
};

Holder_1422d3ab0* FUN_1422d3ab0(Holder_1422d3ab0* holder, Source_1422d3ab0* source)
{
    RefObject_1422d3ab0* previous = source->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = source->ref;
    return holder;
}
}   // namespace f4m_1422d3ab0

// @f4 0x1422d3af0
namespace f4m_1422d3af0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_1422d3af0(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d3af0

// @f4 0x1422d3b60
namespace f4m_1422d3b60 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422d3b60(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1422d3b60

// @f4 0x1422d3ba0
namespace f4m_1422d3ba0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1422d3ba0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422d3ba0

// @f4 0x1422d3be0
namespace f4m_1422d3be0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_1422d3be0(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1422d3be0

// @f4 0x1422d3d00
namespace f4m_1422d3d00 {
extern uint8_t DAT_142ee6ad0;

struct RefCounted_1422d3d00
{
    virtual void unk00();
    virtual void unk08();
};

struct Source_1422d3d00
{
    uint64_t unk00;
    RefCounted_1422d3d00* object;
};

struct Target_1422d3d00
{
    void* vtable;
    RefCounted_1422d3d00* object;
};

Target_1422d3d00* FUN_1422d3d00(Target_1422d3d00* self, Source_1422d3d00* source)
{
    self->vtable = &DAT_142ee6ad0;

    RefCounted_1422d3d00* object = source->object;
    if (object != 0)
        object->unk08();

    self->object = source->object;
    return self;
}
}   // namespace f4m_1422d3d00

// @f4 0x1422d3d40
namespace f4m_1422d3d40 {
struct RefCounted_1422d3d40
{
    virtual void unk00();
    virtual void unk08();
};

struct Holder_1422d3d40
{
    void* vtable;                 
    RefCounted_1422d3d40* object; 
};

extern uint8_t DAT_142ee6ad0;

Holder_1422d3d40* FUN_1422d3d40(Holder_1422d3d40* self, RefCounted_1422d3d40* object)
{
    self->vtable = &DAT_142ee6ad0;

    if (object != 0)
        object->unk08();

    self->object = object;
    return self;
}
}   // namespace f4m_1422d3d40

// @f4 0x1422d3d90
namespace f4m_1422d3d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char DAT_142ee6d10[];
void FUN_14210ebf0(void*);
void FUN_1422d56e0(void*, void*);

void* FUN_1422d3d90(Object* apArg1, Object2* apArg2)
{
    FUN_1422d56e0(apArg1, apArg2);
    apArg1->m0 = DAT_142ee6d10;
    if (apArg2->m30 != 0)
    {
        FUN_14210ebf0(apArg2->m30);
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace f4m_1422d3d90

// @f4 0x1422d3de0
namespace f4m_1422d3de0 {
extern uint8_t DAT_142ee6d10;

void FUN_1422d5770(void* self, void* arg2, void* arg3, void* arg4, void* arg5);
void FUN_14210ebf0(void* object);

struct Object_1422d3de0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* unk28;                     
    void* unk30;                     
};

Object_1422d3de0* FUN_1422d3de0(Object_1422d3de0* self, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6)
{
    FUN_1422d5770(self, arg2, arg3, arg4, arg5);
    self->unk00 = &DAT_142ee6d10;
    if (arg6 != 0)
        FUN_14210ebf0(arg6);
    self->unk30 = arg6;
    return self;
}
}   // namespace f4m_1422d3de0

// @f4 0x1422d3e30
namespace f4m_1422d3e30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c10[];

void* FUN_1422d3e30(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6c10;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1422d3e30

// @f4 0x1422d3e80
namespace f4m_1422d3e80 {
typedef void (*Callback1V)(uint64_t);
extern uint8_t DAT_142ee6ad0[];
extern uint8_t DAT_142ee6c10[];

uint64_t * FUN_1422d3e80(uint64_t *argument1,int64_t *argument2,uint32_t *argument3)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6ad0);
  if (argument2 != (int64_t *)0x0) {
    ((Callback1V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2));
  }
  argument1[1] = (uint64_t)argument2;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee6c10);
  *(uint32_t *)(argument1 + 2) = *argument3;
  return argument1;
}
}   // namespace f4m_1422d3e80

// @f4 0x1422d3ee0
namespace f4m_1422d3ee0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char DAT_142ee7000[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d3ee0(Object* apArg1, Object2* apArg2)
{
    FUN_1422d56e0(apArg1, apArg2);
    apArg1->m0 = DAT_142ee7000;
    apArg1->m30 = apArg2->m30;
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace f4m_1422d3ee0

// @f4 0x1422d3f30
namespace f4m_1422d3f30 {
typedef void (*Callback)(__int64);
extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6c60[];
extern unsigned char DAT_142ee7000[];

__int64 FUN_1422d3f30(__int64 obj, __int64 obj2, __int64 obj3, __int64 obj4)
{
    unsigned int value = *(int*)obj3;
    unsigned int value2 = *(int*)((char*)obj3 + 4);
    *(__int64*)obj = (__int64)DAT_142ee6ad0;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 8) = obj2;
    *(__int64*)obj = (__int64)DAT_142ee6c60;
    if (obj2 != 0) {
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2);
    }
    *(__int64*)((char*)obj + 0x10) = obj2;
    unsigned int value3 = *(int*)obj3;
    unsigned int value4 = *(int*)((char*)obj3 + 0xc);
    unsigned int value5 = *(int*)((char*)obj3 + 8);
    unsigned int value6 = *(int*)((char*)obj3 + 4);
    *(int*)((char*)obj + 0x18) = value3;
    *(int*)((char*)obj + 0x1c) = value6;
    *(int*)((char*)obj + 0x20) = value5;
    *(int*)((char*)obj + 0x24) = value4;
    *(int*)((char*)obj + 0x28) = value;
    *(int*)((char*)obj + 0x2c) = value2;
    *(__int64*)obj = (__int64)DAT_142ee7000;
    _mm_storeu_ps((float*)((char*)obj + 0x30), *(__m128*)obj4);
    _mm_storeu_ps((float*)((char*)obj + 0x40), *(__m128*)((char*)obj4 + 0x10));
    return obj;
}
}   // namespace f4m_1422d3f30

// @f4 0x1422d3ff0
namespace f4m_1422d3ff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

extern unsigned char DAT_142ee70c0[];
void FUN_1422d56e0(void*, void*);

void* FUN_1422d3ff0(Object* apArg1, Object2* apArg2)
{
    FUN_1422d56e0(apArg1, apArg2);
    apArg1->m0 = DAT_142ee70c0;
    if (apArg2->m30 != 0)
    {
        apArg2->m30->vf1();
    }
    apArg1->m30 = apArg2->m30;
    return apArg1;
}
}   // namespace f4m_1422d3ff0
