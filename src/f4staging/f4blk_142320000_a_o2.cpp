// src/f4staging/f4blk_142320000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14232a180
namespace f4m_14232a180 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14232a180(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_14232a180(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_14232a180

// @f4 0x14232a1c0
namespace f4m_14232a1c0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14232a1c0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14232a1c0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14232a1c0

// @f4 0x14232a210
namespace f4m_14232a210 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_14232a210(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14232a210

// @f4 0x14232a330
namespace f4m_14232a330 {
extern const unsigned char DAT_142d274a0[];
extern const unsigned char DAT_142eeb118[];
extern const unsigned char DAT_142eeb130[];

namespace Scaleform {

class RefCountImplCore {
public:
    void** vftable;
    volatile int RefCount;
};

namespace Render {

template <class T, int Stat>
class RefCountBaseStatImpl : public RefCountImplCore {};

template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<T, Stat> {};

class RenderTarget {
public:
    void** vftable;
};

template <class T>
struct Ptr_32a330 {
    T* pObject;
};

class RenderQueueItem {
public:
    class Interface {
    public:
        void** vftable;
    };
};

class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface {
public:
    enum CacheState {
        Cache_Uncached = 0
    };

    CacheState Caching;
    Ptr_32a330<RenderTarget> CacheResults[2];
    void* PrimitiveAreaData;
    int64_t PrimitiveAreaSize;
    int64_t PrimitiveAreaCapacity;
    bool MaskPresent;

    CacheablePrimitive(bool masksPresent);
};

}
}

// src: PC_PDB_2019 0x14232a330
Scaleform::Render::CacheablePrimitive::CacheablePrimitive(bool masksPresent)
{
    RefCountImplCore* core = (RefCountImplCore*)this;
    core->vftable = (void**)DAT_142d274a0;
    core->RefCount = 1;
    core->vftable = (void**)DAT_142eeb118;
    ((RenderQueueItem::Interface*)this)->vftable = (void**)DAT_142eeb130;

    Ptr_32a330<RenderTarget>* pres = CacheResults;
    pres[0].pObject = nullptr;
    pres[1].pObject = nullptr;
    PrimitiveAreaData = nullptr;
    PrimitiveAreaSize = 0;
    PrimitiveAreaCapacity = 0;
    MaskPresent = masksPresent;
    Caching = Cache_Uncached;

    __int64 count = 2;
    while (count != 0) {
        if (pres->pObject != nullptr) {
            ((void(*)(RenderTarget*))pres->pObject->vftable[2])(pres->pObject);
        }
        pres->pObject = nullptr;
        ++pres;
        --count;
    }

    ((void(*)(CacheablePrimitive*, bool))core->vftable[1])(this, false);
}
}   // namespace f4m_14232a330

// @f4 0x14232a3d0
namespace f4m_14232a3d0 {
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider;
class PrimitiveFillManager;
template<typename T> class Matrix2x4;

class MeshBase {
public:
    MeshBase(Renderer2DImpl* renderer, MeshProvider* meshProvider, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};

class ComplexMesh_32a3d0 : public MeshBase {
public:
    ComplexMesh_32a3d0(Renderer2DImpl* renderer, MeshProvider* meshProvider, PrimitiveFillManager* fillManager, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};
}}

extern const void* const DAT_142eeb0f0;
extern const void* const DAT_142eeb100;

struct Matrix2x4f {
    float M[2][4];
    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

struct ComplexMeshLayout {
    const void* vtable;
    char pad08[0x08];
    const void* unk10;
    char pad18[0x88];
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    uint8_t unkC0;
    char padC1[0x0f];
    Matrix2x4f VertexMatrix;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
};

// src: PC_PDB_2019 0x14232a3d0
Scaleform::Render::ComplexMesh_32a3d0::ComplexMesh_32a3d0(
    Scaleform::Render::Renderer2DImpl* renderer,
    Scaleform::Render::MeshProvider* meshProvider,
    Scaleform::Render::PrimitiveFillManager* fillManager,
    Scaleform::Render::Matrix2x4<float> const& viewMatrix,
    float morphRatio,
    unsigned int layer,
    unsigned int meshGenFlags)
    : MeshBase(renderer, meshProvider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    ComplexMeshLayout* self = (ComplexMeshLayout*)this;
    self->vtable = &DAT_142eeb0f0;
    self->unk10 = &DAT_142eeb100;
    (&self->unkA0)[0] = 0;
    self->unkA8 = 0;
    self->unkB0 = fillManager;
    self->unkB8 = 0;
    self->unkC0 = 0;
    self->VertexMatrix.SetIdentity();
    self->unkF0 = 0;
    self->unkF8 = 0;
    self->unk100 = 0;
    self->unk108 = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk120 = 0;
    self->unk128 = 0;
    self->unk130 = 0;
}
}   // namespace f4m_14232a3d0

// @f4 0x14232a4f0
namespace f4m_14232a4f0 {
namespace Scaleform { namespace Render {

class GradientData;
class Image;

class VertexFormat { public: void* pElements; void* pSysFormat; };

extern const VertexFormat DAT_143872f80;   // gradient vertex format

enum FillType {};             // 5 = gradient fill
enum PrimitiveFillType {};    // 6 = gradient primitive fill

class ImageFillMode
{
public:
    ImageFillMode() : Fill(0) {}
    explicit ImageFillMode(unsigned char fill) : Fill(fill) {}
    unsigned char Fill;
};

class FillData
{
public:
    FillData(GradientData* p);

    FillType Type;                      // 0x00
    union
    {
        unsigned long Color;            // 0x08
        GradientData* pGradient;
        Image* pImage;
    };
    PrimitiveFillType PrimFill;         // 0x10
    ImageFillMode FillMode;             // 0x14
    const VertexFormat* pVFormat;       // 0x18
};

// src: PC_PDB_2019 0x14232a4f0
FillData::FillData(GradientData* p)
    : Type((FillType)5), pGradient(p), PrimFill((PrimitiveFillType)6), FillMode(3), pVFormat(&DAT_143872f80)
{
}

}}
}   // namespace f4m_14232a4f0

// @f4 0x14232a520
namespace f4m_14232a520 {
struct Object;
struct Arg2;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	char* p18;
};

struct Arg2
{
	unsigned char u0;
};

extern char DAT_143872f80[];

Object* FUN_14232a520(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = 4;
	apThis->u8 = auiArg1;
	apThis->u10 = 6;
	apThis->u14 = (unsigned char)apArg2->u0;
	apThis->p18 = DAT_143872f80;
	return apThis;
}
}   // namespace f4m_14232a520

// @f4 0x14232a550
namespace f4m_14232a550 {
extern uint8_t DAT_143872f80;
extern uint8_t DAT_143872f08;

struct Object_14232a550 {
    uint32_t mode;          
    uint32_t unk04;         
    uint32_t unk08;         
    uint32_t unk0c;         
    uint32_t kind;          
    uint8_t flag;           
    uint8_t pad15[3];       
    void* table;            
};

Object_14232a550* FUN_14232a550(Object_14232a550* self, uint32_t mode)
{
    self->mode = mode;
    self->unk08 = 0;
    self->kind = 4;
    self->flag = 0;
    self->table = &DAT_143872f80;

    if (mode == 1) {
        self->kind = mode;
        self->table = &DAT_143872f08;
    }

    return self;
}
}   // namespace f4m_14232a550

// @f4 0x14232a590
namespace f4m_14232a590 {
int64_t * FUN_14232a590(int64_t *argument1,int64_t *argument2)



{

  int *destination1;

  

  if (*argument2 != 0) {

    destination1 = (int *)(*argument2 + 8);

    *destination1 = *destination1 + 1;

  }

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  *(int *)(argument1 + 3) = (int)argument2[3];

  *(uint32_t *)((int64_t)argument1 + 0x1c) = *(uint32_t *)((int64_t)argument2 + 0x1c);

  argument1[4] = argument2[4];

  *(int *)(argument1 + 5) = (int)argument2[5];

  *(uint64_t *)((int64_t)argument1 + 0x2c) = *(uint64_t *)((int64_t)argument2 + 0x2c);

  *(uint32_t *)((int64_t)argument1 + 0x34) = *(uint32_t *)((int64_t)argument2 + 0x34);

  return argument1;

}
}   // namespace f4m_14232a590

// @f4 0x14232a5e0
namespace f4m_14232a5e0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14232a5e0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14232a5e0

// @f4 0x14232a5f0
namespace f4m_14232a5f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
};



Object* FUN_14232a5f0(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	apThis->f8 = afArg2;
	apThis->u0 = auiArg1;
	return apThis;
}
}   // namespace f4m_14232a5f0

// @f4 0x14232a600
namespace f4m_14232a600 {
extern unsigned char DAT_143873020[];

uint64_t FUN_14232a600(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    if (value1 == reinterpret_cast<uintptr_t>(DAT_143873020)) {
        return arg1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint32_t*>(value3 + 0x8) = (*reinterpret_cast<const uint32_t*>(value3 + 0x8) + 1);
    return arg1;
}
}   // namespace f4m_14232a600

// @f4 0x14232a620
namespace f4m_14232a620 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_143873020;
Obj* FUN_14232a620(Obj* self) { self->m_value = &DAT_143873020; return self; }
}   // namespace f4m_14232a620

// @f4 0x14232a630
namespace f4m_14232a630 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142eeb0a8;
Obj* FUN_14232a630(Obj* self) { self->m_value = &DAT_142eeb0a8; return self; }
}   // namespace f4m_14232a630

// @f4 0x14232a640
namespace f4m_14232a640 {
// src: PC_PDB_2019 0x14232a640

extern const void* const DAT_142eeb080[];
extern const void* const DAT_142eeb090[];

namespace Scaleform {
namespace Render {

class Renderer2DImpl;
class MeshProvider;

class Matrix2x4Data {
public:
    float M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data {
public:
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};

class ArrayReserveLH_Mov {
public:
    void* pData;
    uint64_t sizeAndCapacity[3];
};

class MeshBase {
public:
    const void* const* objectDispatch;
    uint32_t referenceCount;
    const void* const* renderDispatch;
    uint64_t baseState[17];

    MeshBase(Renderer2DImpl* prenderer, MeshProvider* provider,
             const Matrix2x4<float>& viewMatrix, float morphRatio,
             unsigned layer, unsigned meshGenFlags);
};

class Mesh : public MeshBase {
public:
    ArrayReserveLH_Mov cacheItems;
    Matrix2x4<float> vertexMatrix;
    bool largeMesh;

    Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
         const Matrix2x4<float>& viewMatrix, float morphRatio,
         unsigned layer, unsigned meshGenFlags);
};

Mesh::Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
           const Matrix2x4<float>& viewMatrix, float morphRatio,
           unsigned layer, unsigned meshGenFlags)
    : MeshBase(prenderer, provider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    objectDispatch = DAT_142eeb080;
    renderDispatch = DAT_142eeb090;
    cacheItems.pData = 0;
    vertexMatrix.SetIdentity();
    largeMesh = false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232a640

// @f4 0x14232a6d0
namespace f4m_14232a6d0 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb060[];
extern unsigned char DAT_142eeb070[];

struct PrimitiveHead_14232a6d0
{
    void* volatile vptr;
    volatile int refCount;
};

__int64 FUN_14232a6d0(__int64 a0, __int64 a1, __int64 a2, __int64 a3, float a4, unsigned int a5, unsigned int a6)
{
    __int64 zero;
    unsigned int v0;
    unsigned int v1;
    unsigned int v2;
    unsigned int v3;
    unsigned int v4;
    unsigned int v5;
    unsigned int v6;
    unsigned int v7;
    float ratio;
    zero = 0;
    ((PrimitiveHead_14232a6d0*)a0)->vptr = (void*)DAT_142d274a0;
    ((PrimitiveHead_14232a6d0*)a0)->refCount = 1;
    *(__int64*)((char*)(a0) + 0x28) = zero;
    *(__int64*)((char*)(a0) + 0x30) = zero;
    *(__int64*)((char*)(a0) + 0x38) = zero;
    *(__int64*)((char*)(a0) + 0x40) = zero;
    *(int*)((char*)(a0) + 0x48) = (int)zero;
    ((PrimitiveHead_14232a6d0*)a0)->vptr = (void*)DAT_142eeb060;
    (&*(void**)((char*)(a0) + 0x50))[0] = (void*)a1;
    (&*(void**)((char*)(a0) + 0x10))[0] = (void*)DAT_142eeb070;
    if (a2 != 0) {
        ((void (*)(__int64))(*(void***)a2)[1])(a2);
    }
    ratio = a4;
    v0 = *(unsigned int*)(a3);
    *(__int64*)((char*)(a0) + 0x58) = a2;
    *(unsigned int*)((char*)(a0) + 0x70) = v0;
    v1 = *(unsigned int*)((char*)(a3) + 4);
    *(__int64*)((char*)(a0) + 0x60) = zero;
    *(unsigned int*)((char*)(a0) + 0x74) = v1;
    v2 = *(unsigned int*)((char*)(a3) + 8);
    *(unsigned int*)((char*)(a0) + 0x78) = v2;
    v3 = *(unsigned int*)((char*)(a3) + 12);
    *(unsigned int*)((char*)(a0) + 0x7c) = v3;
    v4 = *(unsigned int*)((char*)(a3) + 16);
    *(unsigned int*)((char*)(a0) + 0x80) = v4;
    v5 = *(unsigned int*)((char*)(a3) + 20);
    *(unsigned int*)((char*)(a0) + 0x84) = v5;
    v6 = *(unsigned int*)((char*)(a3) + 24);
    *(unsigned int*)((char*)(a0) + 0x88) = v6;
    v7 = *(unsigned int*)((char*)(a3) + 28);
    *(unsigned int*)((char*)(a0) + 0x8c) = v7;
    *(unsigned int*)((char*)(a0) + 0x94) = a5;
    (&*(float*)((char*)(a0) + 0x90))[0] = ratio;
    *(unsigned int*)((char*)(a0) + 0x98) = a6;
    return a0;
}
}   // namespace f4m_14232a6d0

// @f4 0x14232a7c0
namespace f4m_14232a7c0 {
// A shared, counted piece of data.
struct SharedData {
    uint64_t unk00;
    int32_t refCount;
};

// The slot through which shared data is reached.
struct SharedSlot {
    SharedData* data;
};

extern SharedSlot DAT_143873020;

// A handle on shared data; the handle on DAT_143873020 is the empty one and is not counted.
struct SharedHandle {
    SharedHandle(const SharedHandle& other) : slot(other.slot)
    {
        if (slot != &DAT_143873020) {
            ++slot->data->refCount;
        }
    }

    SharedSlot* slot;
};

// A counted object.
struct Counted {
    void FUN_14210ebf0();
};

// A counted pointer.
struct CountedPointer {
    CountedPointer(const CountedPointer& other)
    {
        if (other.object) {
            other.object->FUN_14210ebf0();
        }
        object = other.object;
    }

    Counted* object;
};

// A handle together with a counted object.
struct HandleAndObject {
    HandleAndObject(const HandleAndObject& other);

    SharedHandle handle;
    CountedPointer object;
};

// Copies the pair, counting a new reference on both parts.
HandleAndObject::HandleAndObject(const HandleAndObject& other) : handle(other.handle), object(other.object)
{
}
}   // namespace f4m_14232a7c0

// @f4 0x14232a860
namespace f4m_14232a860 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb0d0[];
extern unsigned char DAT_142eeb0d8[];
extern unsigned char DAT_146591b24[];
extern unsigned char DAT_146591b28[];

struct PrimitiveHead_14232a860
{
    void* volatile vptr; // +0x0
    volatile int refCount; // +0x8
};

__int64 FUN_14232a860(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1001;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned char v1008;
    unsigned char v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    v1001 = (__int64)((__int64)DAT_142d274a0);
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142d274a0;
    *(__int64*)((char*)((__int64)(a0)) + 24) = (__int64)((__int64)(a1));
    v1002 = (__int64)((__int64)DAT_142eeb0d0);
    ((PrimitiveHead_14232a860*)a0)->refCount = 1;
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142eeb0d0;
    v1003 = (__int64)((__int64)DAT_142eeb0d8);
    *(__int64*)((char*)((__int64)(a0)) + 16) = (__int64)(v1003);
    if ((__int64)(a2) != (__int64)0) {
        *(int*)((char*)((__int64)(a2)) + 8) += (int)1;
    }
    v1004 = (__int64)((__int64)(a0) + (__int64)40);
    *(__int64*)((char*)((__int64)(a0)) + 32) = (__int64)((__int64)(a2));
    *(__int64*)((char*)(v1004)) = (__int64)(v1004);
    *(__int64*)((char*)(v1004) + 8) = (__int64)(v1004);
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a2)) + 16));
    v1006 = (unsigned int)(v1005 + (unsigned int)(-5));
    if (v1006 <= (unsigned int)5) {
        v1007 = (unsigned int)(v1005 + (unsigned int)(-9));
        v1008 = (unsigned char)(v1007 <= (unsigned int)1);
        v1009 = (unsigned char)(v1008 + (unsigned char)1);
    } else {
        v1009 = (unsigned char)((unsigned char)0);
    }
    *(int*)DAT_146591b24 = (int)((int)(*(int*)DAT_146591b24) + (int)1);
    *(int*)DAT_146591b28 = (int)((int)(*(int*)DAT_146591b28) + (int)1);
    v1010 = (unsigned char)(v1009 + (unsigned char)1);
    *(unsigned char*)((char*)((__int64)(a0)) + 56) = (unsigned char)(v1010);
    v1011 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 64) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 72) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 80) = (__int64)(v1011);
    *(int*)((char*)((__int64)(a0)) + 88) = (int)((unsigned int)(v1011));
    v1012 = (__int64)((__int64)(a0));
    return (__int64)(v1012);
}
}   // namespace f4m_14232a860

// @f4 0x14232a8f0
namespace f4m_14232a8f0 {
uint32_t * FUN_14232a8f0(uint32_t *argument1,uint32_t argument2,uint64_t argument3)



{

  *argument1 = argument2;

  argument1[1] = 0;

  *(uint16_t *)(argument1 + 2) = 0;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  *(uint64_t *)(argument1 + 8) = argument3;

  return argument1;

}
}   // namespace f4m_14232a8f0

// @f4 0x14232a910
namespace f4m_14232a910 {
struct RefObj_14232a910;
void FUN_14210ebf0(RefObj_14232a910* p);   // add ref
void FUN_14210ec90(RefObj_14232a910* p);   // release

struct RefPtr_14232a910
{
    RefPtr_14232a910() : ptr(0) {}
    RefPtr_14232a910& operator=(RefObj_14232a910* p)
    {
        if (p)
            FUN_14210ebf0(p);
        if (ptr)
            FUN_14210ec90(ptr);
        ptr = p;
        return *this;
    }
    RefObj_14232a910* ptr;
};

struct Flags_14232a910
{
    Flags_14232a910() : first(0), second(0) {}
    uint8_t first;
    uint8_t second;
};

struct Header_14232a910
{
    explicit Header_14232a910(int32_t id) : id(id), zero(0) {}
    int32_t id;
    int32_t zero;
};

struct Record_FUN_14232a910
{
    Record_FUN_14232a910(int32_t id, uint64_t extra, RefObj_14232a910* a,
                         const uint8_t& firstSrc, RefObj_14232a910* b, const uint8_t& secondSrc);
    Header_14232a910 header;
    Flags_14232a910 flags;
    RefPtr_14232a910 refA;
    RefPtr_14232a910 refB;
    uint64_t extra;
};

Record_FUN_14232a910::Record_FUN_14232a910(int32_t id, uint64_t extra, RefObj_14232a910* a,
                                           const uint8_t& firstSrc, RefObj_14232a910* b, const uint8_t& secondSrc)
: header(id), extra(extra)
{
    flags.first = firstSrc;
    flags.second = secondSrc;
    refA = a;
    refB = b;
}
}   // namespace f4m_14232a910

// @f4 0x14232aa10
namespace f4m_14232aa10 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void FUN_14232aa10(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_14232aa10

// @f4 0x14232aac0
namespace f4m_14232aac0 {
// Element: third slot (+0x10) invoked per element.
class Elem114 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

// Global dispatch object: 13 slots so Slot12 sits at +0x60.
class Glob114 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12(Elem114**);
};
extern Glob114* DAT_146577eb0;

// Stand-in (Q5 flagged until include/ has the class).
class Cls14232aac0 {
public:
    Elem114** f00;          // +0x00 element array
    uint64_t f08;           // +0x08 count

    void FUN_14232aac0();
};

void Cls14232aac0::FUN_14232aac0()
{
    uint64_t n = f08;
    Elem114** p = f00 + n - 1;
    for (uint64_t i = n; i != 0; --p, --i) {
        Elem114* e = *p;
        if (e) {
            e->Slot2();
        }
    }
    DAT_146577eb0->Slot12(f00);
}
}   // namespace f4m_14232aac0

// @f4 0x14232ab30
namespace f4m_14232ab30 {
// src: PC_PDB_2019 0x14232ab30
// Scaleform::ArrayDataBase<ComplexMesh::FillRecord,AllocatorLH<...,2>,ArrayDefaultPolicy>::~ArrayDataBase

class RefCounted_14232ab30
{
public:
    void FUN_14210ecb0() const throw();     // Release
};

struct FillRecord_14232ab30
{
    ~FillRecord_14232ab30() throw()
    {
        if (texture)
            texture->FUN_14210ecb0();
    }

    RefCounted_14232ab30* texture;          // 0x00
    uint8_t pad08[0x38 - 8];
};

class Heap_14232ab30
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Free(void* memory);
};

extern Heap_14232ab30* DAT_146577eb0;

struct ArrayData_14232ab30
{
    FillRecord_14232ab30* data;     // 0x00
    uint64_t size;                  // 0x08

    ~ArrayData_14232ab30() throw();
};

inline void DestructArray_14232ab30(FillRecord_14232ab30* elements, uint64_t count)
{
    elements += count - 1;
    for (uint64_t i = 0; i < count; ++i, --elements)
        elements->~FillRecord_14232ab30();
}

ArrayData_14232ab30::~ArrayData_14232ab30() throw()
{
    DestructArray_14232ab30(data, size);
    DAT_146577eb0->Free(data);
}
}   // namespace f4m_14232ab30

// @f4 0x14232aba0
namespace f4m_14232aba0 {
struct Allocator_142326900;

struct Sentinel_14232aba0 {
    void* unk00;                      
};

struct Element_14232aba0 {
    Sentinel_14232aba0* unk00;        
    void* unk08;                      
};

struct Holder_14232aba0 {
    Element_14232aba0* data;          
    uint64_t count;                   
};

struct Manager_14232aba0 {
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
    virtual void unk60(Element_14232aba0* data);
};

extern Sentinel_14232aba0 DAT_143873020;
extern Allocator_142326900* DAT_146577eb0;

void FUN_14210ec90(void* ptr);
void FUN_14233f900(void* ptr);

void FUN_14232aba0(Holder_14232aba0* holder)
{
    uint64_t count = holder->count;
    Element_14232aba0* element = holder->data + count - 1;

    for (; count != 0; --count, --element)
    {
        if (element->unk08 != 0)
            FUN_14210ec90(element->unk08);

        if (element->unk00 != &DAT_143873020)
            FUN_14233f900(element->unk00->unk00);
    }

    (*reinterpret_cast<Manager_14232aba0**>(&DAT_146577eb0))->unk60(holder->data);
}
}   // namespace f4m_14232aba0

// @f4 0x14232ac50
namespace f4m_14232ac50 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void FUN_14232ac50(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_14232ac50

// @f4 0x14232acb0
namespace f4m_14232acb0 {
// FUN_14232acb0: releases every live element of a pointer array, then returns the
// array's backing block to the global allocator through a virtual deallocate.

// An element is a reference-counted polymorphic object; slot 0 of its vtable is
// the release hook used below.
struct ArrayElement {
    void* vtable;
};

// Sentinel address that marks a non-owning / null element.
extern ArrayElement DAT_143873020;

extern "C" void FUN_14233f900(void* vtable);

// The global allocator singleton.  Its vtable slot 12 frees a data block.
struct Allocator {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void deallocate(void* block) = 0;
};

extern Allocator* DAT_146577eb0;

struct PointerArray {
    ArrayElement** data;   // +0x00
    uint64_t count;        // +0x08
};

void FUN_14232acb0(PointerArray* array)
{
    uint64_t count = array->count;
    ArrayElement** data = array->data;
    ArrayElement** it = data + (count - 1);

    if (count != 0)
    {
        do
        {
            ArrayElement* element = *it;
            if (element != &DAT_143873020)
                FUN_14233f900(element->vtable);
            --it;
        } while (--count != 0);
    }

    DAT_146577eb0->deallocate(array->data);
}
}   // namespace f4m_14232acb0

// @f4 0x14232ad60
namespace f4m_14232ad60 {
struct GMemoryHeap {
    virtual void fn00(); virtual void fn08(); virtual void fn10(); virtual void fn18();
    virtual void fn20(); virtual void fn28(); virtual void fn30(); virtual void fn38();
    virtual void fn40(); virtual void fn48(); virtual void fn50(); virtual void fn58();
    virtual void Free(void* p);
};
extern "C" extern GMemoryHeap* DAT_146577eb0;

struct GArray {
    struct Item { virtual void fn00(); virtual void fn08(); virtual void Release(); };
    Item** m_data;
    uint64_t m_size;
};

void FUN_14232ad60(GArray* self) {
    uint64_t n = self->m_size;
    GArray::Item** p = &self->m_data[n - 1];
    while (n) {
        if (*p) {
            (*p)->Release();
        }
        --p;
        --n;
    }
    DAT_146577eb0->Free(self->m_data);
}
}   // namespace f4m_14232ad60

// @f4 0x14232ae90
namespace f4m_14232ae90 {
struct StringData;
void FUN_14233f900(StringData* data) throw();

struct StringHandle
{
    StringData* data;
};

extern StringHandle DAT_143873020;

struct ScaleformHeap
{
    const void* const* dispatch;

    void Free(void* memory) throw()
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[12])(this, memory);
    }
};

extern ScaleformHeap* DAT_146577eb0;

struct Resource
{
    virtual ~Resource();
    virtual void AddRef();
    virtual void Release();
};

struct ResourceReference
{
    Resource* resource;

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }

    void Release()
    {
        if (resource)
            resource->Release();
    }
};

struct StringArray
{
    StringHandle** entries;
    size_t count;

    __forceinline void Destroy()
    {
        size_t remaining = count;
        StringHandle** current = entries + remaining - 1;
        if (remaining)
        {
            do
            {
                StringHandle* handle = *current;
                if (handle != &DAT_143873020)
                    FUN_14233f900(handle->data);
                --current;
            } while (--remaining);
        }
        DAT_146577eb0->Free(entries);
    }
};

struct ResourceOwner
{
    const void* vtable;
    uintptr_t referenceCount;
    const void* providerVtable;
    void* provider;
    ResourceReference resources[2];
    StringArray names;
};

extern const void* DAT_142eeb118;
extern const void* DAT_142eeb130;
extern const void* DAT_142eeb0a8;
void FUN_14210ead0(ResourceOwner* owner);

void FUN_14232ae90(ResourceOwner* owner)
{
    owner->vtable = &DAT_142eeb118;
    owner->providerVtable = &DAT_142eeb130;

    ResourceReference* resource = owner->resources;
    size_t remaining = 2;
    do
    {
        resource->Reset();
        ++resource;
    } while (--remaining);

    owner->names.Destroy();

    resource = owner->resources + 2;
    int32_t last = 1;
    do
    {
        (--resource)->Release();
    } while (--last >= 0);

    owner->providerVtable = &DAT_142eeb0a8;
    return FUN_14210ead0(owner);
}
}   // namespace f4m_14232ae90

// @f4 0x14232af80
namespace f4m_14232af80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ComplexMesh;
struct Object2_14232af80;
struct Object3_14232af80;
struct Object4_14232af80;
struct Object5_14232af80;
struct Object6_14232af80;
struct Object7_14232af80;

struct ComplexMesh
{
    ~ComplexMesh();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x40];
    Object7_14232af80* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x38];
    Object2_14232af80* ma0; // +0xa0
    Object3_14232af80* ma8; // +0xa8
    uint8_t padb0[0x8];
    void* mb8; // +0xb8
    uint8_t padc0[0x30];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x17];
    void* m108; // +0x108
    uint8_t pad110[0x10];
    void* m120; // +0x120
    unsigned __int64 m128; // +0x128
};

struct Object2_14232af80
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3_14232af80
{
    void* m0; // +0x0
};

struct Object4_14232af80
{
    Object5_14232af80* m0; // +0x0
};

struct Object5_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6_14232af80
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

struct Object7_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern Object6_14232af80* DAT_146577eb0;
extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb0f0[];
extern unsigned char DAT_142eeb100[];
void FUN_14210ead0(void*);
void* FUN_14210ec90(void*);
void* FUN_14232ab30(void*);
void* FUN_14243d950(void*, void*);

// src: PC_PDB_2019 0x14232af80
ComplexMesh::~ComplexMesh()
{
    this->m0 = DAT_142eeb0f0;
    this->m10 = DAT_142eeb100;
    if (this->ma0 != 0)
    {
        this->ma0->m8 = this->ma8;
        this->ma8->m0 = this->ma0;
        (*(__int64*)&this->ma0) = -1;
        (*(__int64*)&this->ma8) = -1;
    }
    if (this->mb8 != 0)
    {
        FUN_14243d950(this->mb8, this);
    }
    unsigned __int64 value4 = this->m128;
    void* value6 = (uint8_t*)this->m120 + (this->m128 - 1) * 8;
    Object4_14232af80* cur = (Object4_14232af80*)value6;
    unsigned __int64 cur2 = value4;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            cur->m0->vf2();
        }
        cur = (Object4_14232af80*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(this->m120);
    DAT_146577eb0->vf12(this->m108);
    FUN_14232ab30(&this->mf0);
    if (this->m60 != 0)
    {
        FUN_14210ec90(this->m60);
    }
    if (this->m58 != 0)
    {
        this->m58->vf2();
    }
    this->m10 = DAT_142eeb040;
    FUN_14210ead0(this);
}
}   // namespace f4m_14232af80
