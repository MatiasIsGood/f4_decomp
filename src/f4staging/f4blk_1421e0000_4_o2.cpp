// src/f4staging/f4blk_1421e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>

// @f4 0x1421e4000
namespace f4m_1421e4000 {
class Manager_1421e33b0;
struct RefCounted_1421e7280;

struct Callable_1421e4000 {
    virtual void unk00(uint32_t arg) = 0;
};

struct Manager_1421e4000 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* arg) = 0;
};

struct RefCounted_1421e4000 {
    uint64_t unk00;
    uint64_t refCount;
};

struct Object_1421e4000 {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x28];
    RefCounted_1421e4000* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint8_t unk68[5];
    uint8_t selector;
};

extern uint8_t DAT_142ec9ac0;
extern uint8_t DAT_142ec9d50;
extern void* DAT_142ec9ab0;
extern Manager_1421e33b0* DAT_146577eb0;
void FUN_142141350(RefCounted_1421e7280*);
void FUN_14210eaf0(Object_1421e4000* obj);

void FUN_1421e4000(Object_1421e4000* obj)
{
    void* first = obj->unk50;
    obj->unk00 = &DAT_142ec9ac0;
    obj->unk18 = &DAT_142ec9d50;

    if (first)
        (*reinterpret_cast<Manager_1421e4000**>(&DAT_146577eb0))->unk60(first);

    if (obj->unk58)
        (*reinterpret_cast<Manager_1421e4000**>(&DAT_146577eb0))->unk60(obj->unk58);

    if (obj->unk60)
        (*reinterpret_cast<Manager_1421e4000**>(&DAT_146577eb0))->unk60(obj->unk60);

    uint8_t index = obj->selector;
    if (index)
    {
        uint32_t* slot = reinterpret_cast<uint32_t*>(obj) + index;
        reinterpret_cast<Callable_1421e4000*>(slot)->unk00(0);
    }

    RefCounted_1421e4000* ref = obj->unk48;
    if (ref)
    {
        if (--ref->refCount == 0)
            FUN_142141350(reinterpret_cast<RefCounted_1421e7280*>(ref));
    }

    obj->unk18 = reinterpret_cast<uint8_t*>(&DAT_142ec9ab0);
    FUN_14210eaf0(obj);
}
}   // namespace f4m_1421e4000

// @f4 0x1421e40c0
namespace f4m_1421e40c0 {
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_1421e40c0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x142;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421e40c0

// @f4 0x1421e4130
namespace f4m_1421e4130 {
namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int32_t RefCount;
    uint32_t HashFlags;
};
}
}

void FUN_1421aca00(Scaleform::GFx::ASStringNode* node);

namespace Scaleform
{
struct MemoryHeap
{
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual void Unused0B();
    virtual void Free(void* memory);
};

namespace GFx
{
struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            FUN_1421aca00(node);
    }
};

struct CharacterHandle
{
    int32_t RefCount;
    uint32_t Flags;
    void* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;

    void Release();
};
}

template <class T>
class Ptr
{
public:
    T* pObject;
    const Ptr<T>& operator=(T& src);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

inline void Scaleform::GFx::CharacterHandle::Release()
{
    if (--RefCount <= 0)
    {
        OriginalName.Release();
        NamePath.Release();
        Name.Release();
        DAT_146577eb0->Free(this);
    }
}

const Scaleform::Ptr<Scaleform::GFx::CharacterHandle>& Scaleform::Ptr<Scaleform::GFx::CharacterHandle>::operator=(
    Scaleform::GFx::CharacterHandle& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}
}   // namespace f4m_1421e4130

// @f4 0x1421e4360
namespace f4m_1421e4360 {
void FUN_140003110(void *object);

extern void *DAT_142ec9ab0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1421e4360(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ec9ab0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1421e4360

// @f4 0x1421e4390
namespace f4m_1421e4390 {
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
void FUN_14210eaf0(void*, int);

void* FUN_1421e4390(void* apArg1, int apArg2)
{
    FUN_14210eaf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e4390

// @f4 0x1421e43d0
namespace f4m_1421e43d0 {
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
void FUN_14210eaf0(void*, int);

void* FUN_1421e43d0(void* apArg1, int apArg2)
{
    FUN_14210eaf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e43d0

// @f4 0x1421e4410
namespace f4m_1421e4410 {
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
void FUN_1421e3ef0(void*, int);

void* FUN_1421e4410(void* apArg1, int apArg2)
{
    FUN_1421e3ef0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e4410

// @f4 0x1421e4450
namespace f4m_1421e4450 {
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
void FUN_1421e4000(void*, int);

void* FUN_1421e4450(void* apArg1, int apArg2)
{
    FUN_1421e4000(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e4450

// @f4 0x1421e4490
namespace f4m_1421e4490 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void FUN_14210ecb0(void*, int);

void* FUN_1421e4490(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        FUN_14210ecb0(apArg1->m20, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e4490

// @f4 0x1421e44e0
namespace f4m_1421e44e0 {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};

}}

namespace Scaleform { namespace GFx {

// src: PC_PDB_2019 0x1421e44e0
void ASCharacter_MatrixScaleAndRotate2x2(Render::Matrix2x4<float>& m, float sx, float sy, float radians)
{
    float cosVal = cosf(radians);
    float sinVal = sinf(radians);
    float a = m.M[0][0], b = m.M[0][1], c = m.M[1][0], d = m.M[1][1];
    m.M[0][0] = sx * (a * cosVal - c * sinVal);
    m.M[0][1] = sy * (b * cosVal - d * sinVal);
    m.M[1][0] = sx * (a * sinVal + c * cosVal);
    m.M[1][1] = sy * (b * sinVal + d * cosVal);
}

}}
}   // namespace f4m_1421e44e0

// @f4 0x1421e4670
namespace f4m_1421e4670 {
struct Object_1421e4670
{
    uint8_t unk00[0x6d];   
    uint8_t count;         
};

void FUN_1421e4670(Object_1421e4670* object, uint8_t* end)
{
    uint8_t* start = (uint8_t*)object;
    uint64_t diff = (uint64_t)(end - start) + 3;
    object->count = (uint8_t)(diff >> 2);
}
}   // namespace f4m_1421e4670

// @f4 0x1421e4680
namespace f4m_1421e4680 {
struct HeapObj {
    void** vtbl;
    void Free(void* p) {
        typedef void (*Fn)(HeapObj*, void*);
        ((Fn)vtbl[0x60 / 8])(this, p);
    }
};

struct ASStringNode {
    const char* data;
    void* mgr;
    uint64_t pad10;
    int32_t refCount;
};

struct ASString {
    ASStringNode* node;
    void* GetMgr() const { return node->mgr; }
};

struct SFStringData {
    uint64_t size;
    std::atomic<long> refCount;
    char data[1];
};

struct SFString {
    uintptr_t heapBits;
    SFStringData* GetData() const { return (SFStringData*)(heapBits & ~3ull); }
};

struct ParentInfo {
    uint8_t pad0[0x20];
    uint8_t flag20;
};

struct ParentObj {
    uint8_t pad0[0x20];
    ParentInfo* info20;
    uint8_t pad28[0x45];
    uint8_t off6D;
};

struct VObj {
    void** vtbl;
    void GetPath(SFString* out) {
        typedef void (*Fn)(VObj*, SFString*);
        ((Fn)vtbl[0x30 / 8])(this, out);
    }
};

struct TargetObj {
    uint8_t pad0[0x10];
    ASStringNode* str10;
    ASStringNode* str18;
};

extern "C" {
extern char DAT_142c4bb84[];
extern HeapObj* DAT_146577eb0;
void FUN_1421aca00(ASStringNode*);
void FUN_142122ec0(SFString*);
void FUN_142124140(SFString*, const char*, int64_t);
ASStringNode* FUN_1421ac390(void*, const char*, size_t);
}

extern "C" void FUN_1421e4680(TargetObj* self, ASString* name, ParentObj* parent) {
    ASStringNode* newNode = name->node;
    ++newNode->refCount;
    ASStringNode* oldNode = self->str10;
    if (--oldNode->refCount == 0) {
        FUN_1421aca00(oldNode);
    }
    self->str10 = newNode;

    if (parent && parent->info20->flag20 == 1) {
        SFString tmp;
        FUN_142122ec0(&tmp);
        uint8_t off = parent->off6D;
        if (off != 0) {
            VObj* v = (VObj*)((uint32_t*)parent + off);
            v->GetPath(&tmp);
        }
        FUN_142124140(&tmp, DAT_142c4bb84, -1);
        FUN_142124140(&tmp, self->str10->data, -1);

        SFStringData* d = tmp.GetData();
        ASStringNode* created = FUN_1421ac390(name->GetMgr(), d->data, d->size & 0x7fffffffffffffffull);
        created->refCount += 2;
        ASStringNode* old18 = self->str18;
        if (--old18->refCount == 0) {
            FUN_1421aca00(old18);
        }
        self->str18 = created;
        if (--created->refCount == 0) {
            FUN_1421aca00(created);
        }

        SFStringData* d2 = tmp.GetData();
        if (d2->refCount.fetch_sub(1) - 1 == 0) {
            DAT_146577eb0->Free(d2);
        }
    }
}
}   // namespace f4m_1421e4680

// @f4 0x1421e47e0
namespace f4m_1421e47e0 {
// src: PC_PDB_2019 0x1421e47e0
extern __m128 DAT_142c68f30; // identity row 0
extern __m128 DAT_142c4c7e0; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(DAT_142c68f30), M1(DAT_142c4c7e0) {}
};
class TreeNode
{
public:
    void Clear3D();
};
}
namespace GFx {

class DisplayObjectBase
{
public:
    struct GeomDataType
    {
        int X, Y;
        double XScale, YScale;
        double Rotation;
        Render::Matrix2x4<float> OrigMatrix;
        double Z;
        double ZScale;
        double XRotation;
        double YRotation;
        GeomDataType()
        {
            X = Y = 0;
            XScale = YScale = 100.0;
            Rotation = 0;
            Z = 0;
            ZScale = 100.0;
            XRotation = YRotation = 0;
        }
    };

    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void SetDirtyFlag3D(); // slot 12 (+0x60)

    char pad08[0x30];
    DisplayObjectBase* pParent;      // +0x38
    char pad40[8];
    Render::TreeNode* pRenNode;      // +0x48

    void SetGeomData(const GeomDataType& gd);
    void Clear3D(bool bInherit);
};

void DisplayObjectBase::Clear3D(bool bInherit)
{
    if (bInherit && pParent)
        pParent->Clear3D(bInherit);
    {
        GeomDataType geomData;
        SetGeomData(geomData);
    }
    if (pRenNode)
        pRenNode->Clear3D();
    SetDirtyFlag3D();
}

}
}
}   // namespace f4m_1421e47e0

// @f4 0x1421e4890
namespace f4m_1421e4890 {
extern void FUN_1421cd450(uint64_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421e4890(void)
{
  uint64_t value1;

  value1 = FUN_1421e6400();
  FUN_1421cd450((uint64_t)(value1));
  return;
}
}   // namespace f4m_1421e4890

// @f4 0x1421e48b0
namespace f4m_1421e48b0 {
extern void FUN_1421cd480(uint64_t);
extern uint64_t FUN_1421e6400(void);

void FUN_1421e48b0(void)
{
  uint64_t value1;

  value1 = FUN_1421e6400();
  FUN_1421cd480((uint64_t)(value1));
  return;
}
}   // namespace f4m_1421e48b0
