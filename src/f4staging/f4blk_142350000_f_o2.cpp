// src/f4staging/f4blk_142350000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x14235f020
namespace f4m_14235f020 {
class Callback_14235f020
{
public:
    virtual void Unk00();
    virtual void Retain(void* argument);
};

struct CallbackRef_14235f020
{
    Callback_14235f020* callback;
    void* argument;
};

struct Task_14235f020
{
    void* first;                    // 0x00
    void* second;                   // 0x08
    uint32_t count;                 // 0x10
    Callback_14235f020* callback;   // 0x18
    void* argument;                 // 0x20
    void* pending;                  // 0x28
    bool done;                      // 0x30
    void* owner;                    // 0x38
};

Task_14235f020* FUN_14235f020(Task_14235f020* self, void* owner, const CallbackRef_14235f020* ref)
{
    self->first = 0;
    self->second = 0;
    self->count = 0;
    self->callback = ref->callback;
    self->argument = ref->argument;
    self->callback->Retain(self->argument);
    self->pending = 0;
    self->owner = owner;
    self->done = false;
    return self;
}
}   // namespace f4m_14235f020

// @f4 0x14235f100
namespace f4m_14235f100 {
class DispatchInterface14235f100_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14235f100(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    reinterpret_cast<DispatchInterface14235f100_1a*>(value1)->Invoke(value3);
    return arg1;
}
}   // namespace f4m_14235f100

// @f4 0x14235f1f0
namespace f4m_14235f1f0 {
// src: PC_PDB_2019 0x14235f1f0

namespace Scaleform {
namespace Render {

struct RectData {
    float x1;
    float y1;
    float x2;
    float y2;
};

struct Matrix3x4Data {
    float M[3][4];
};
struct Matrix3x4 : Matrix3x4Data {};

struct ViewMatrix3DState;
struct ProjectionMatrix3DState;

struct Matrix4x4Data {
    float M[4][4];
};
struct Matrix4x4 : Matrix4x4Data {};

struct Matrix2x4Data {
    float M[2][4];
};
struct Matrix2x4 : Matrix2x4Data {};

struct Cxform {
    unsigned __int64 M[4];
};

struct TransformArgs {
    RectData CullRect;       // +0x00
    Matrix3x4 Mat3D;         // +0x10
    const ViewMatrix3DState* viewState;   // +0x40
    const ProjectionMatrix3DState* projState; // +0x48
    Matrix4x4 ViewProj;      // +0x50
    bool bRecomputeViewProj; // +0x90
    char pad91[0x0f];
    Matrix2x4 Mat;           // +0xa0
    Cxform Cx;               // +0xc0

    TransformArgs(const TransformArgs& copy, const Matrix3x4& mat);
};

} // namespace Render
} // namespace Scaleform

extern float DAT_1436d4300;
extern float DAT_1436d4304;
extern float DAT_1436d4308;
extern float DAT_1436d430c;
extern float DAT_1436d4310;
extern float DAT_1436d4314;
extern float DAT_1436d4318;
extern float DAT_1436d431c;

Scaleform::Render::TransformArgs::TransformArgs(
    const Scaleform::Render::TransformArgs& other,
    const Scaleform::Render::Matrix3x4& matrix)
{
    float x2 = other.CullRect.x2;
    float y2 = other.CullRect.y2;
    float y1 = other.CullRect.y1;
    float x1 = other.CullRect.x1;
    CullRect.x1 = x1;
    CullRect.y1 = y1;
    CullRect.x2 = x2;
    CullRect.y2 = y2;

    Mat3D.M[0][0] = matrix.M[0][0];
    Mat3D.M[0][1] = matrix.M[0][1];
    Mat3D.M[0][2] = matrix.M[0][2];
    Mat3D.M[0][3] = matrix.M[0][3];
    Mat3D.M[1][0] = matrix.M[1][0];
    Mat3D.M[1][1] = matrix.M[1][1];
    Mat3D.M[1][2] = matrix.M[1][2];
    Mat3D.M[1][3] = matrix.M[1][3];
    Mat3D.M[2][0] = matrix.M[2][0];
    Mat3D.M[2][1] = matrix.M[2][1];
    Mat3D.M[2][2] = matrix.M[2][2];
    Mat3D.M[2][3] = matrix.M[2][3];

    Mat.M[0][0] = DAT_1436d4300;
    Mat.M[0][1] = DAT_1436d4304;
    Mat.M[0][2] = DAT_1436d4308;
    Mat.M[0][3] = DAT_1436d430c;
    Mat.M[1][0] = DAT_1436d4310;
    Mat.M[1][1] = DAT_1436d4314;
    Mat.M[1][2] = DAT_1436d4318;
    Mat.M[1][3] = DAT_1436d431c;

    Cx.M[0] = other.Cx.M[0];
    Cx.M[1] = other.Cx.M[1];
    Cx.M[2] = other.Cx.M[2];
    Cx.M[3] = other.Cx.M[3];

    viewState = other.viewState;
    projState = other.projState;

    bRecomputeViewProj = other.bRecomputeViewProj;

    ViewProj.M[0][0] = other.ViewProj.M[0][0];
    ViewProj.M[0][1] = other.ViewProj.M[0][1];
    ViewProj.M[0][2] = other.ViewProj.M[0][2];
    ViewProj.M[0][3] = other.ViewProj.M[0][3];
    ViewProj.M[1][0] = other.ViewProj.M[1][0];
    ViewProj.M[1][1] = other.ViewProj.M[1][1];
    ViewProj.M[1][2] = other.ViewProj.M[1][2];
    ViewProj.M[1][3] = other.ViewProj.M[1][3];
    ViewProj.M[2][0] = other.ViewProj.M[2][0];
    ViewProj.M[2][1] = other.ViewProj.M[2][1];
    ViewProj.M[2][2] = other.ViewProj.M[2][2];
    ViewProj.M[2][3] = other.ViewProj.M[2][3];
    ViewProj.M[3][0] = other.ViewProj.M[3][0];
    ViewProj.M[3][1] = other.ViewProj.M[3][1];
    ViewProj.M[3][2] = other.ViewProj.M[3][2];
    ViewProj.M[3][3] = other.ViewProj.M[3][3];
}
}   // namespace f4m_14235f1f0

// @f4 0x14235f3c0
namespace f4m_14235f3c0 {
// src: PC_PDB_2019 0x14235f3c0 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::TransformArgs::TransformArgs(const Rect<float>&, const Matrix2x4<float>&, const Matrix3x4<float>&,
// const Cxform&) (symbols file)

namespace Scaleform {
namespace Render {

// Rect<float>
struct RectF14235f3c0
{
    float x1, y1, x2, y2;

    RectF14235f3c0(const RectF14235f3c0& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    void SetRect(float l, float t, float r, float b) { x1 = l; y1 = t; x2 = r; y2 = b; }
};

// Matrix2x4<float>
struct Matrix2F14235f3c0
{
    float M[2][4];
};

// Matrix3x4<float>
struct Matrix3F14235f3c0
{
    float M[3][4];
};

// Matrix4x4<float> (left uninitialised here)
struct Matrix4F14235f3c0
{
    float M[4][4];
};

// Cxform: SIMD-aligned colour transform.
struct Cxform14235f3c0
{
    __m128 M[2];
};

// src: RTTI
struct TransformArgs
{
    TransformArgs(const RectF14235f3c0& cullRect, const Matrix2F14235f3c0& mat, const Matrix3F14235f3c0& mat3D,
                  const Cxform14235f3c0& cx);

    RectF14235f3c0 CullRect;            // 00
    Matrix3F14235f3c0 Mat3D;            // 10
    const void* pViewProj;              // 40
    const void* pPerspective;           // 48
    Matrix4F14235f3c0 ViewProj;         // 50
    bool ViewProjValid;                 // 90
    uint8_t unk91[0xf];                 // 91
    Matrix2F14235f3c0 Mat;              // A0
    Cxform14235f3c0 Cx;                 // C0
};

TransformArgs::TransformArgs(const RectF14235f3c0& cullRect, const Matrix2F14235f3c0& mat, const Matrix3F14235f3c0& mat3D,
                             const Cxform14235f3c0& cx)
    : CullRect(cullRect), Mat3D(mat3D), pViewProj(0), pPerspective(0), ViewProjValid(false), Mat(mat), Cx(cx)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14235f3c0

// @f4 0x14235f4c0
namespace f4m_14235f4c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned short m48; // +0x48
    unsigned short m4a; // +0x4a
    int m4c; // +0x4c
    void* m50; // +0x50
    uint8_t pad58[0x8];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, Object2*, void*);
};

extern unsigned char DAT_142f00180[];
extern unsigned char DAT_143873020[];

Object* FUN_14235f4c0(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, unsigned short apArg5)
{
    apArg1->m20 = apArg2;
    apArg1->m18 = 0;
    apArg1->m28 = apArg4;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m4a)[0] = apArg5;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x7e0000;
    apArg1->m50 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142f00180;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    Object3* hoist1 = apArg3->m0;
    apArg1->m88 = hoist1;
    Object3* value = hoist1;
    void* hoist0 = apArg3->m8;
    apArg1->m90 = hoist0;
    value->vf1(hoist0, apArg3, apArg4);
    (&apArg1->m98)[0] = 0;
    apArg1->ma8 = apArg1;
    apArg1->ma0 = 0;
    (&apArg1->mb0)[0] = DAT_143873020;
    return apArg1;
}
}   // namespace f4m_14235f4c0

// @f4 0x14235f580
namespace f4m_14235f580 {
// src: PC_PDB_2019 0x14235f580
extern uint8_t DAT_142f00110[];

struct TreeCacheNode
{
    uint64_t volatile vptr;          // 0x00
    uint64_t volatile list0;         // 0x08
    uint64_t volatile list1;         // 0x10
    uint64_t volatile pRoot;         // 0x18
    uint64_t volatile pNode;         // 0x20
    uint64_t volatile pRenderer2D;   // 0x28
    uint64_t volatile pParent;       // 0x30
    uint64_t volatile Effects;       // 0x38
    uint64_t volatile pMask;         // 0x40
    uint16_t volatile Depth;         // 0x48
    uint16_t volatile Flags;         // 0x4a
    uint32_t volatile UpdateFlags;   // 0x4c
    uint64_t volatile pNextUpdate;   // 0x50
    uint8_t pad58[8];                // 0x58
    uint64_t volatile bounds0;       // 0x60
    uint64_t volatile bounds1;       // 0x68
    TreeCacheNode(void* pnode, void* prenderer2D, unsigned int flags);
};

TreeCacheNode::TreeCacheNode(void* pnode, void* prenderer2D, unsigned int flags)
{
    this->pNode = (uint64_t)pnode;
    this->pRenderer2D = (uint64_t)prenderer2D;
    this->vptr = (uint64_t)DAT_142f00110;
    this->pRoot = 0;
    this->pParent = 0;
    this->Effects = 0;
    this->pMask = 0;
    this->Depth = 0;
    this->pNextUpdate = 0;
    this->Flags = (uint16_t)flags;
    this->UpdateFlags = 0x7e0000;
    this->bounds0 = 0;
    this->bounds1 = 0;
    this->list1 = 0;
    this->list0 = 0;
}
}   // namespace f4m_14235f580

// @f4 0x14235f5d0
namespace f4m_14235f5d0 {
class DispatchInterface14235f5d0_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_14235f5d0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x420);
    *reinterpret_cast<uint64_t*>(arg1 + 0x410) = 0;
    if (value1 == (arg1 + 0xf & 0xfffffffffffffff0ULL)) {
        return (arg1 + 0xf & 0xfffffffffffffff0ULL);
    }
    const uint64_t value3 = DAT_146577eb0;
    return reinterpret_cast<DispatchInterface14235f5d0_29*>(value3)->Invoke(value1);
}
}   // namespace f4m_14235f5d0

// @f4 0x14235f600
namespace f4m_14235f600 {
struct ScaleformResource
{
    const void* dispatch;
    uint32_t referenceCount;
};

struct ResourceEntry;
struct StorageOwner;

struct StorageDispatch
{
    void (*operations[2])();
    void (*release)(StorageOwner* owner, void* storage);
};

struct StorageOwner
{
    const StorageDispatch* dispatch;
};

void FUN_14210ecb0(ScaleformResource* resource);

struct ResourceReference
{
    ScaleformResource* resource;

    void Retain() const
    {
        ++resource->referenceCount;
    }

    void Release() const
    {
        if (resource)
        {
            FUN_14210ecb0(resource);
        }
    }
};

struct ResourceEntry
{
    std::aligned_storage<0x18, 8>::type entryState;
    StorageOwner* owner;
    void* storage;
    ResourceReference reference;
};

void FUN_14239c240(ScaleformResource* resource, ResourceEntry* entry);

void FUN_14235f600(ResourceEntry* entry)
{
    if (entry->reference.resource)
    {
        entry->reference.Retain();
        ResourceReference retained = entry->reference;
        FUN_14239c240(retained.resource, entry);
        retained.Release();
    }
    entry->reference.Release();
    entry->owner->dispatch->release(entry->owner, entry->storage);
}
}   // namespace f4m_14235f600

// @f4 0x14235f7c0
namespace f4m_14235f7c0 {
extern "C" void* DAT_142f00110;
extern "C" void FUN_142362020(void* self);
extern "C" void FUN_14244f040(void* self);

struct Cls_14235f7c0 {
    void* vtable;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x18];
    void* unk30;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" void FUN_14235f7c0(Cls_14235f7c0* self)
{
    self->vtable = &DAT_142f00110;
    void* p = self->unk08;
    if (p != nullptr) {
        void* a = self->unk10;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 0x10) = a;
        void* d = self->unk10;
        void* b = self->unk08;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(d) + 8) = b;
        self->unk08 = reinterpret_cast<void*>(0xffffffffffffffffULL);
        self->unk10 = reinterpret_cast<void*>(0xffffffffffffffffULL);
    } else {
        void* q = self->unk30;
        if (q != nullptr) {
            *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x40) = nullptr;
            *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(q) + 0x4a) &= 0xffef;
        }
    }
    void* r = self->unk40;
    if (r != nullptr) {
        FUN_142362020(r);
    }
    FUN_14244f040(&self->unk38);
}
}   // namespace f4m_14235f7c0

// @f4 0x14235f8a0
namespace f4m_14235f8a0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14235f710(void* apThis);

void* FUN_14235f8a0(void* apThis, unsigned int auiFlags)
{
	FUN_14235f710(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14235f8a0

// @f4 0x14235f8e0
namespace f4m_14235f8e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14235f7c0(void* apThis);

void* FUN_14235f8e0(void* apThis, unsigned int auiFlags)
{
	FUN_14235f7c0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14235f8e0

// @f4 0x14235f920
namespace f4m_14235f920 {
namespace Scaleform { namespace Render {

class TreeCacheNode
{
public:
    char pad00[0x48];
    unsigned short Depth;               // 0x48
    unsigned short pad4a;
    unsigned int UpdateFlags;           // 0x4c
    TreeCacheNode* pNextUpdate;         // 0x50
};

template <class T>
class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int depth, T* pnext, T pnode);
    char data[0x38];
};

class TreeCacheRoot
{
public:
    void AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags);

    char pad00[0xb8];
    TreeCacheNode* pUpdateList;                         // 0xb8
    bool DepthUpdatesChained;                           // 0xc0
    char pad41[7];
    DepthUpdateArrayPOD<TreeCacheNode*> DepthUpdates;   // 0xc8
};

// src: PC_PDB_2019 0x14235f920
void TreeCacheRoot::AddToDepthUpdate(TreeCacheNode* pnode, unsigned int flags)
{
    if (!(pnode->UpdateFlags & 0x80000000u))
    {
        if (DepthUpdatesChained)
        {
            DepthUpdates.Link(pnode->Depth, &pnode->pNextUpdate, pnode);
        }
        else
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
        }
        flags |= 0x80000000u;
    }
    pnode->UpdateFlags |= flags;
}

}}
}   // namespace f4m_14235f920

// @f4 0x14235f9a0
namespace f4m_14235f9a0 {
struct DirtyNode
{
    uint8_t unk00[0x4c];
    uint32_t flags;
    DirtyNode* nextDirty;
};

struct DirtyList
{
    uint8_t unk00[0xb8];
    DirtyNode* firstDirty;

    void FUN_14235f9a0(DirtyNode* node, uint32_t changes);
};

// Marks the node with the given change bits; the first time, it is also linked into the dirty list.
void DirtyList::FUN_14235f9a0(DirtyNode* node, uint32_t changes)
{
    if (!(node->flags & 0x80000000)) {
        changes |= 0x80000000;
        node->nextDirty = firstDirty;
        firstDirty = node;
    }
    node->flags |= changes;
}
}   // namespace f4m_14235f9a0

// @f4 0x14235f9d0
namespace f4m_14235f9d0 {
struct List_14235f9d0 {
    void* head;
    void* tail;
    uint32_t count;
};

extern "C" void FUN_14235f9d0(List_14235f9d0* self, List_14235f9d0* other)
{
    void* head = other->head;
    if (head != nullptr) {
        if (self->head != nullptr) {
            *reinterpret_cast<void**>(self->tail) = head;
            self->tail = other->tail;
            self->count += other->count;
            return;
        }
        self->head = head;
        self->tail = other->tail;
        self->count += other->count;
    }
}
}   // namespace f4m_14235f9d0

// @f4 0x14235fa10
namespace f4m_14235fa10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1420fd8c0(void*);

void FUN_14235fa10(Object* apArg1)
{
    FUN_1420fd8c0(&apArg1->m10);
}
}   // namespace f4m_14235fa10
