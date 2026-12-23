// src/f4staging/f4blk_1422d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422d7020
namespace f4m_1422d7020 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7020(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7020

// @f4 0x1422d7070
namespace f4m_1422d7070 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7070(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7070

// @f4 0x1422d70c0
namespace f4m_1422d70c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d70c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d70c0

// @f4 0x1422d7110
namespace f4m_1422d7110 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7110(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7110

// @f4 0x1422d74c0
namespace f4m_1422d74c0 {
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
void FUN_14210ead0(void*, int);

void* FUN_1422d74c0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d74c0

// @f4 0x1422d7500
namespace f4m_1422d7500 {
void FUN_140003110(void*);
void FUN_14213e5a0(void*, int);

void* FUN_1422d7500(void* apArg1, int apArg2)
{
    FUN_14213e5a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7500

// @f4 0x1422d7530
namespace f4m_1422d7530 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7530(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7530

// @f4 0x1422d7580
namespace f4m_1422d7580 {
struct Filter;

struct RefCounted
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void Release() = 0;
};

struct DICommand_ApplyFilter
{
    void* vftable;
    RefCounted* pImage;
    RefCounted* pSource;
    uint8_t pad18[0x18];
    Filter* pFilter;

    void* FUN_1422d7580(uint32_t flags);
};

extern void* DAT_142ee6ad0[];
void FUN_14210ec90(Filter*);
void FUN_140003110(void*);

void* DICommand_ApplyFilter::FUN_1422d7580(uint32_t flags)
{
    if (pFilter != 0)
        FUN_14210ec90(pFilter);
    if (pSource != 0)
        pSource->Release();
    ((void**)this)[0] = DAT_142ee6ad0;
    if (pImage != 0)
        pImage->Release();
    if ((flags & 1u) != 0u)
        FUN_140003110(this);
    return this;
}
}   // namespace f4m_1422d7580

// @f4 0x1422d75f0
namespace f4m_1422d75f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d75f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d75f0

// @f4 0x1422d76a0
namespace f4m_1422d76a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    Object4* m8;
    Object3* m10;
    uint8_t pad18[0x18];
    Object2* m30;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ee6ad0[];
extern "C" void FUN_140003110(void*);

void* FUN_1422d76a0(Object* apArg1, int apArg2)
{
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf2(apArg2);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2();
    }
    (&apArg1->m0)[0] = &DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2();
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d76a0

// @f4 0x1422d7770
namespace f4m_1422d7770 {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform {
namespace Render {

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// Holder that releases its image when cleared.
struct DrawableImagePtr {
    DrawableImage* pObject;

    void Clear()
    {
        if (pObject)
            pObject->Release();
    }
};

// Vtable of DICommand.
extern const void* DAT_142ee6ad0[];

struct DICommand_CopyPixels {
    const void* const* vtable;
    DrawableImagePtr pImage;        // 08
    DrawableImagePtr pSource;       // 10
    int32_t SourceRect[4];          // 18
    int32_t DestPoint[2];           // 28
    DrawableImagePtr pAlphaSource;  // 30
    int32_t AlphaPoint[2];          // 38
    bool MergeAlpha;                // 40

    void* FUN_1422d7770(unsigned int flags);
};

// Scalar deleting destructor: releases the alpha source, the source and the target image, then frees the command.
void* DICommand_CopyPixels::FUN_1422d7770(unsigned int flags)
{
    pAlphaSource.Clear();
    pSource.Clear();
    vtable = DAT_142ee6ad0;
    pImage.Clear();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}

}
}
}   // namespace f4m_1422d7770

// @f4 0x1422d77e0
namespace f4m_1422d77e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d77e0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d77e0

// @f4 0x1422d7830
namespace f4m_1422d7830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7830(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7830

// @f4 0x1422d7880
namespace f4m_1422d7880 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7880(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7880

// @f4 0x1422d78d0
namespace f4m_1422d78d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d78d0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d78d0

// @f4 0x1422d7920
namespace f4m_1422d7920 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7920(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7920

// @f4 0x1422d7970
namespace f4m_1422d7970 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7970(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7970

// @f4 0x1422d79c0
namespace f4m_1422d79c0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d79c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d79c0

// @f4 0x1422d7a10
namespace f4m_1422d7a10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7a10(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7a10

// @f4 0x1422d7b20
namespace f4m_1422d7b20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7b20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7b20

// @f4 0x1422d7b70
namespace f4m_1422d7b70 {
void FUN_140003110(void*);
void FUN_1422d6600(void*, int);

void* FUN_1422d7b70(void* apArg1, int apArg2)
{
    FUN_1422d6600(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7b70

// @f4 0x1422d7ba0
namespace f4m_1422d7ba0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7ba0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7ba0

// @f4 0x1422d7cb0
namespace f4m_1422d7cb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7cb0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7cb0

// @f4 0x1422d7d00
namespace f4m_1422d7d00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

extern unsigned char DAT_142ee6ad0[];
void FUN_140003110(void*);

void* FUN_1422d7d00(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7d00

// @f4 0x1422d7e10
namespace f4m_1422d7e10 {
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
void FUN_14210ead0(void*, int);

void* FUN_1422d7e10(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e10

// @f4 0x1422d7e50
namespace f4m_1422d7e50 {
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
void FUN_1422d67e0(void*, int);

void* FUN_1422d7e50(void* apArg1, int apArg2)
{
    FUN_1422d67e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e50

// @f4 0x1422d7e90
namespace f4m_1422d7e90 {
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
void FUN_1422d69c0(void*, int);

void* FUN_1422d7e90(void* apArg1, int apArg2)
{
    FUN_1422d69c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422d7e90

// @f4 0x1422d7ed0
namespace f4m_1422d7ed0 {
namespace Scaleform {

class RefCountVImpl;

}

void FUN_14210ebf0(Scaleform::RefCountVImpl* p) throw();    // RefCountVImpl::AddRef

namespace Scaleform {

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorLH
{
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heapAddr, size_t newSize) throw();
    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        new (Data + Size - 1) T(val);
    }

    T* Data;
    size_t Size;
    Policy policy;
};

namespace Render {

struct FillStyleType
{
    FillStyleType(const FillStyleType& src) throw() : Color(src.Color)
    {
        if (src.pFill)
            FUN_14210ebf0(src.pFill);
        pFill = src.pFill;
    }

    uint32_t Color;
    RefCountVImpl* pFill;
};

struct ShapeDataFloat
{
    char pad00[0x18];
    ArrayDataBase<FillStyleType, AllocatorLH<FillStyleType, 2>, ArrayDefaultPolicy> FillStyles;    // 0x18
};

class ShapeDataFloatMP
{
public:
    unsigned int AddFillStyle(const FillStyleType& fill);

    char pad00[0x88];
    ShapeDataFloat* pData;      // 0x88
};

// src: PC_PDB_2019 0x1422d7ed0
unsigned int ShapeDataFloatMP::AddFillStyle(const FillStyleType& fill)
{
    ShapeDataFloat* d = pData;
    d->FillStyles.PushBack(fill);
    return (unsigned int)d->FillStyles.Size;
}

}}
}   // namespace f4m_1422d7ed0
