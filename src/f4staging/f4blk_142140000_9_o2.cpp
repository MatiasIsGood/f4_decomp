// src/f4staging/f4blk_142140000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421490a0
namespace f4m_1421490a0 {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render
{
class HAL;

class RenderBuffer : public RefCountImplCore
{
public:
    // vtable slots 1 and 2, called through the pointer by Ptr
    virtual void AddRef();
    virtual void Release();
};

class RenderTarget : public RenderBuffer
{
};

template <class T>
struct RectData
{
    T left, top, right, bottom;   // names are a guess
};

template <class T>
class Rect : public RectData<T>
{
public:
    void SetRect(T l, T t, T r, T b)
    {
        this->left = l;
        this->top = t;
        this->right = r;
        this->bottom = b;
    }
    const Rect<T>& operator=(const Rect<T>& r)
    {
        SetRect(r.left, r.top, r.right, r.bottom);
        return *this;
    }
};

// Matrices are plain float grids; the array is the real storage, not filler.
template <class T>
struct __declspec(align(16)) Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

template <class T>
class Matrix3x4
{
public:
    T M[3][4];
};

template <class T>
class Matrix4x4
{
public:
    T M[4][4];
};

// Field meanings are not known; only the size (0x2C) and the int copies are seen.
class Viewport
{
public:
    int iUnknown00;
    int iUnknown04;
    int iUnknown08;
    int iUnknown0C;
    int iUnknown10;
    int iUnknown14;
    int iUnknown18;
    int iUnknown1C;
    int iUnknown20;
    int iUnknown24;
    unsigned int uiUnknown28;
};

// Layout from the MatrixState(HAL*) constructor and its operator=; only UVP and pHAL are named
// from the evidence (GetUVP returns +0x200, the constructor stores its HAL* at +0x290).
class MatrixState : public RefCountImplCore
{
public:
    virtual ~MatrixState();
    MatrixState& operator=(const MatrixState& src);

    Matrix2x4<float> Unknown10;          // meaning unknown
    Matrix3x4<float> Unknown30;          // meaning unknown
    Matrix4x4<float> Unknown60;          // meaning unknown
    Matrix4x4<float> UnknownA0;          // meaning unknown
    Matrix4x4<float> UnknownE0;          // meaning unknown
    Matrix2x4<float> Unknown120;         // meaning unknown
    Matrix2x4<float> Unknown140;         // meaning unknown
    Matrix2x4<float> Unknown160;         // meaning unknown
    Matrix4x4<float> Unknown180;         // meaning unknown
    Rect<int> Unknown1C0;                // meaning unknown
    Rect<int> Unknown1D0;                // meaning unknown
    Matrix2x4<float> Unknown1E0;         // meaning unknown
    Matrix4x4<float> UVP;
    Matrix4x4<float> Unknown240;         // meaning unknown
    bool bUnknown280;                    // meaning unknown
    bool bUnknown281;                    // meaning unknown
    uint32_t uiUnknown284;               // meaning unknown
    Ptr<RenderBuffer> pUnknown288;       // meaning unknown; a ref-counted pointer
    HAL* pHAL;
    Matrix2x4<float> Unknown2A0;         // meaning unknown
};

class HAL
{
public:
    // The assignment operator is the compiler-generated one; it is spelled out member by member here.
    struct RenderTargetEntry
    {
        RenderTargetEntry& operator=(const RenderTargetEntry& __that);

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
    };
};

// src: PC_PDB_2019 0x1421490a0
HAL::RenderTargetEntry& HAL::RenderTargetEntry::operator=(const RenderTargetEntry& __that)
{
    pRenderTarget = __that.pRenderTarget;
    OldMatrixState = __that.OldMatrixState;
    OldViewRect = __that.OldViewRect;
    OldViewport = __that.OldViewport;
    return *this;
}
}
}
}   // namespace f4m_1421490a0

// @f4 0x142149690
namespace f4m_142149690 {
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

void* FUN_142149690(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149690

// @f4 0x1421496d0
namespace f4m_1421496d0 {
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

void* FUN_1421496d0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421496d0

// @f4 0x142149710
namespace f4m_142149710 {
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

void* FUN_142149710(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149710

// @f4 0x1421497a0
namespace f4m_1421497a0 {
void FUN_140003110(void*);
void FUN_142147d00(void*, int);

void* FUN_1421497a0(void* apArg1, int apArg2)
{
    FUN_142147d00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421497a0

// @f4 0x1421497d0
namespace f4m_1421497d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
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

void FUN_140003110(void*);
void FUN_14210ec90(void*);

void* FUN_1421497d0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2();
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421497d0

// @f4 0x142149830
namespace f4m_142149830 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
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
extern unsigned char DAT_142ebb990[];
void FUN_14210ead0(void*);

void* FUN_142149830(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149830

// @f4 0x142149890
namespace f4m_142149890 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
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
void FUN_14210ead0(void*);

void* FUN_142149890(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg2);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf2();
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149890

// @f4 0x1421498f0
namespace f4m_1421498f0 {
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

void* FUN_1421498f0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421498f0

// @f4 0x142149930
namespace f4m_142149930 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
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

extern unsigned char DAT_142ebba58[];
void FUN_140003110(void*);

void* FUN_142149930(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg2);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf2();
    }
    apArg1->m0 = DAT_142ebba58;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149930

// @f4 0x142149990
namespace f4m_142149990 {
void FUN_140003110(void *object);

extern void *DAT_142ebba58;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142149990(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ebba58;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142149990

// @f4 0x1421499c0
namespace f4m_1421499c0 {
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

void FUN_140003110(void*);
void FUN_14210ec90(void*);

void* FUN_1421499c0(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421499c0

// @f4 0x142149a10
namespace f4m_142149a10 {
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
void FUN_142147f00(void*, int);

void* FUN_142149a10(void* apArg1, int apArg2)
{
    FUN_142147f00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149a10

// @f4 0x142149a50
namespace f4m_142149a50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_140003110(void*);
void FUN_14210ec90(void*, int);

void* FUN_142149a50(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149a50

// @f4 0x142149a90
namespace f4m_142149a90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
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
void FUN_14210ead0(void*);
void FUN_14210ec90(void*, int);

void* FUN_142149a90(Object* apArg1, int apArg2)
{
    if (apArg1->m288 != 0)
    {
        FUN_14210ec90(apArg1->m288, apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149a90

// @f4 0x142149ae0
namespace f4m_142149ae0 {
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
extern unsigned char DAT_142ebba80[];

void* FUN_142149ae0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebba80;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149ae0

// @f4 0x142149b20
namespace f4m_142149b20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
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
extern unsigned char DAT_142ebba80[];
extern unsigned char DAT_142ebbaf0[];

void* FUN_142149b20(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ebbaf0;
    apArg1->m8 = DAT_142ebba80;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149b20

// @f4 0x142149b60
namespace f4m_142149b60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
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
extern unsigned char DAT_142ebb990[];
void FUN_14210ead0(void*);

void* FUN_142149b60(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149b60

// @f4 0x142149bc0
namespace f4m_142149bc0 {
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
void FUN_142148150(void*, int);

void* FUN_142149bc0(void* apArg1, int apArg2)
{
    FUN_142148150(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149bc0

// @f4 0x142149c00
namespace f4m_142149c00 {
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
void FUN_142326900(void*, int);

void* FUN_142149c00(void* apArg1, int apArg2)
{
    FUN_142326900(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149c00

// @f4 0x142149c40
namespace f4m_142149c40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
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
extern unsigned char DAT_142ebb990[];
void FUN_14210ead0(void*);

void* FUN_142149c40(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb990;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142149c40

// @f4 0x142149d10
namespace f4m_142149d10 {
struct RefCounted_142149d10 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

int FUN_142149d10(RefCounted_142149d10* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}
}   // namespace f4m_142149d10

// @f4 0x142149d20
namespace f4m_142149d20 {
// src: PC_PDB_2019 0x142149d20
// Scaleform::Render::FenceWrapperList::Alloc: reuse a pooled fence wrapper if there is one, otherwise make a new one;
// the caller gets a reference either way.

namespace Scaleform {
class RefCountImpl;
}

// Scaleform::RefCountImpl::AddRef (interlocked increment); its address has no symbol yet.
void FUN_14210ebf0(Scaleform::RefCountImpl* apThis);

namespace Scaleform {

class RefCountImpl
{
public:
    virtual ~RefCountImpl();

    void AddRef() { FUN_14210ebf0(this); }

    int RefCount;
};

template <class C, int Stat>
class RefCountBase : public RefCountImpl
{
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~size_t(0));
        pNext = reinterpret_cast<T*>(~size_t(0));
    }
};

template <class T, class B = T>
class List
{
public:
    T* GetFirst() const { return static_cast<T*>(Root.pNext); }
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(static_cast<const B*>(&Root)); }

protected:
    ListNode<B> Root;
};

namespace Render {

class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 65>
{
};

class FenceWrapperList
{
public:
    // Virtual slots 1-3: names reasoned from their use (slot 3 makes a fresh wrapper when the pool is empty).
    virtual ~FenceWrapperList();
    virtual void Reserve(unsigned int count);
    virtual void Clear();
    virtual FenceWrapper* CreateWrapper();

    FenceWrapper* Alloc();

    List<FenceWrapper, FenceWrapper> WrapperList;
    unsigned int ReservePoolSize;
};

FenceWrapper* FenceWrapperList::Alloc()
{
    if (WrapperList.IsEmpty())
    {
        FenceWrapper* pwrapper = CreateWrapper();
        pwrapper->AddRef();
        return pwrapper;
    }

    FenceWrapper* pwrapper = WrapperList.GetFirst();
    pwrapper->RemoveNode();
    pwrapper->AddRef();
    return pwrapper;
}

}
}
}   // namespace f4m_142149d20

// @f4 0x142149e70
namespace f4m_142149e70 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
};

void FUN_14210ec90(void*);
void* FUN_142149d20(void*);
void FUN_142326b40(Object*);

void FUN_142149e70(Object* apArg1)
{
    if (apArg1->mb0 != 0)
    {
        void* result = FUN_142149d20(&apArg1->mc0);
        if (apArg1->ma8 != 0)
        {
            FUN_14210ec90(apArg1->ma8);
        }
        apArg1->ma8 = result;
        FUN_142326b40(apArg1);
    }
}
}   // namespace f4m_142149e70

// @f4 0x142149f20
namespace f4m_142149f20 {
extern uint64_t FUN_142331900(void);
extern void FUN_14233b120(uint64_t);
extern void FUN_14233b1b0(uint64_t);

uint8_t FUN_142149f20(int64_t argument1)
{
  char value1;

  value1 = (char)FUN_142331900();
  if (value1 == '\0') {
    return 0;
  }
  FUN_14233b1b0((uint64_t)(argument1 + 0x358));
  FUN_14233b120((uint64_t)(argument1 + 0x374c8));
  return 1;
}
}   // namespace f4m_142149f20

// @f4 0x142149f60
namespace f4m_142149f60 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
    uint8_t pad374c9[0x11c7];
    Object2* m38690; // +0x38690
    unsigned char m38698; // +0x38698
    uint8_t pad38699[0x7];
    unsigned char m386a0; // +0x386a0
    uint8_t pad386a1[0x477];
    void* m38b18; // +0x38b18
    uint8_t pad38b20[0x88];
    int m38ba8; // +0x38ba8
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24(int);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36(void*, int);
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89(int, void*, void*);
};

unsigned char FUN_142331900(void*);
void FUN_14233b120(void*);
void FUN_14233b1b0(void*);

bool FUN_142149f60(Object* apArg1)
{
    if (FUN_142331900(apArg1) != 0)
    {
        FUN_14233b1b0(&apArg1->m358);
        FUN_14233b120(&apArg1->m374c8);
        apArg1->m38690->vf89(1, &apArg1->m38698, &apArg1->m386a0);
        apArg1->m38690->vf24(4);
        apArg1->m38690->vf36(apArg1->m38b18, 0);
        apArg1->m38ba8 = 0;
        return true;
    }
    return false;
}
}   // namespace f4m_142149f60
