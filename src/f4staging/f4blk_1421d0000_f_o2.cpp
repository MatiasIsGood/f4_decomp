// src/f4staging/f4blk_1421d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421dfbd0
namespace f4m_1421dfbd0 {
struct Object_1421dfbd0 {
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
    virtual void* unk50(uint32_t size, uint32_t align);
};

struct Holder_1421dfbd0 {
    Object_1421dfbd0* allocator;
};

void FUN_1421dfd70(void* object, void** source);
void FUN_142141270(Holder_1421dfbd0* holder, void* object);

void FUN_1421dfbd0(Holder_1421dfbd0* holder, void** source)
{
    void* object = holder->allocator->unk50(0xa0, 0);
    if (object)
    {
        void* value = *source;
        FUN_1421dfd70(object, &value);
    }
    FUN_142141270(holder, object);
}
}   // namespace f4m_1421dfbd0

// @f4 0x1421dfc70
namespace f4m_1421dfc70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eafed0[];
void FUN_1421cc890(void*, void*);

void* FUN_1421dfc70(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    FUN_1421cc890(apArg1, &tmp);
    apArg1->m0 = DAT_142eafed0;
    return apArg1;
}
}   // namespace f4m_1421dfc70

// @f4 0x1421dfd70
namespace f4m_1421dfd70 {
namespace Scaleform {

// src: modding community (Scaleform::Ptr: a reference to a refcounted object)
template <class C>
class Ptr {
public:
    Ptr(const Ptr<C>& aSrc) {
        if (aSrc.pObject)
            aSrc.pObject->AddRef();
        pObject = aSrc.pObject;
    }

    C* pObject;
};

namespace Render {

// The vtable of TreeShape::NodeData.
extern const void* const DAT_142eaff20[];

// src: symbols (MeshProvider::AddRef and MeshProvider_RCImpl::AddRef are virtual)
class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

class MeshProvider_RCImpl : public MeshProvider {
public:
    virtual void AddRef();
    virtual void Release();

    int RefCount;
};

// The first base of the mesh provider (16 bytes, polymorphic); the refcount implementation follows at +0x10.
class ShapeMeshProviderHead {
public:
    virtual ~ShapeMeshProviderHead();

    void* pHeadData;
};

class ShapeMeshProvider : public ShapeMeshProviderHead, public MeshProvider_RCImpl {
public:
    virtual void AddRef();
    virtual void Release();
};

namespace ContextImpl {

// src: PC_PDB_2019 (NonlocalCloneArg<T>: pC at +0, 8 bytes)
template <class T>
struct NonlocalCloneArg {
    NonlocalCloneArg(const T& aC) : pC(&aC) {}
    NonlocalCloneArg(const NonlocalCloneArg<T>& aSrc) : pC(aSrc.pC) {}

    const T* pC;
};

template <class D, class B>
class ContextData_ImplMixin : public B {
public:
    ContextData_ImplMixin(NonlocalCloneArg<D> aSrc) : B(NonlocalCloneArg<B>(*aSrc.pC)) { this->pVTable = D::GetVTable(); }
};

}

class TreeNode {
public:
    // src: PC_PDB_2019 (TreeNode::NodeData: 0x90 bytes)
    class NodeData {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> aSrc);

        // The virtual function table pointer, kept as a field: the vtable of TreeShape::NodeData has no name in
        // the shared symbol map yet, so it is stored by address.
        const void* const* pVTable;
        char unk008[0x88];
    };
};

class TreeShape {
public:
    // src: PC_PDB_2019 (TreeShape::NodeData: pMeshProvider at +0x90, MorphRatio at +0x98)
    class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData> {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);

        static const void* const* GetVTable() { return DAT_142eaff20; }

        Ptr<ShapeMeshProvider> pMeshProvider;
        float MorphRatio;
    };
};

// src: PC_PDB_2019 0x1421dfd70
TreeShape::NodeData::NodeData(ContextImpl::NonlocalCloneArg<NodeData> src)
    : ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>(src), pMeshProvider(src.pC->pMeshProvider),
      MorphRatio(src.pC->MorphRatio) {}

}
}
}   // namespace f4m_1421dfd70

// @f4 0x1421dfdf0
namespace f4m_1421dfdf0 {
extern char DAT_142d274a0;
extern char DAT_142ec99a8;

struct Rect_1421dfdf0 { uint32_t x1; float y1, x2, y2; };
struct Matrix2x4_1421dfdf0 { float m[8]; };
struct Base_1421dfdf0 {
    void* volatile vptr;
    volatile uint32_t refCount;
    uint32_t pad0c;
};
struct Scale9GridData_1421dfdf0 : Base_1421dfdf0 {
    Rect_1421dfdf0 S9Rect;
    Rect_1421dfdf0 Bounds;
    Matrix2x4_1421dfdf0 ShapeMtx;
    Matrix2x4_1421dfdf0 Scale9Mtx;
    Matrix2x4_1421dfdf0 ViewMtx;
};
__forceinline void copyRect_1421dfdf0(Rect_1421dfdf0* dst, const Rect_1421dfdf0* src, uint32_t* p0)
{
    uint32_t r0 = src->x1;
    float r3 = src->y2;
    float r2 = src->x2;
    float r1 = src->y1;
    *p0 = r0;
    dst->y1 = r1;
    dst->x2 = r2;
    dst->y2 = r3;
}
// src: PC_PDB_2019 0x1421dfdf0
Scale9GridData_1421dfdf0* FUN_1421dfdf0(Scale9GridData_1421dfdf0* self, const Scale9GridData_1421dfdf0& that)
{
    self->vptr = &DAT_142d274a0;
    self->refCount = 1;
    self->vptr = &DAT_142ec99a8;

    uint32_t* pS9 = &self->S9Rect.x1;
    uint32_t* pBd = &self->Bounds.x1;


    copyRect_1421dfdf0(&self->S9Rect, &that.S9Rect, &self->S9Rect.x1);
    copyRect_1421dfdf0(&self->Bounds, &that.Bounds, &self->Bounds.x1);
    for (int i = 0; i < 8; ++i) self->ShapeMtx.m[i] = that.ShapeMtx.m[i];
    for (int i = 0; i < 8; ++i) self->Scale9Mtx.m[i] = that.Scale9Mtx.m[i];
    for (int i = 0; i < 8; ++i) self->ViewMtx.m[i] = that.ViewMtx.m[i];
    return self;
}
}   // namespace f4m_1421dfdf0

// @f4 0x1421dff00
namespace f4m_1421dff00 {
extern void* DAT_142ec99a8[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        volatile int RefCount;

        RefCountImplCore() { RefCount = 1; }
        virtual ~RefCountImplCore();
    };

    namespace Render
    {
        struct Scale9GridData : public RefCountImplCore
        {
            Scale9GridData();
        };

        // src: PC_PDB_2019 0x1421dff00
        Scale9GridData::Scale9GridData()
        {
            *(void**)this = DAT_142ec99a8;
        }
    }
}
}   // namespace f4m_1421dff00

// @f4 0x1421dff20
namespace f4m_1421dff20 {
struct Object_1421dff20;
struct Object2_1421dff20;
struct Object3_1421dff20;

struct Object_1421dff20
{
    int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    uint8_t pad10[0x30];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    unsigned char m90; // +0x90
    uint8_t pad91[0x2f];
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object2_1421dff20
{
    int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    uint8_t pad10[0x30];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    int m78; // +0x78
    int m7c; // +0x7c
    int m80; // +0x80
    int m84; // +0x84
    int m88; // +0x88
    int m8c; // +0x8c
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    int ma0; // +0xa0
    int ma4; // +0xa4
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    int mb8; // +0xb8
    int mbc; // +0xbc
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
};

struct Object3_1421dff20
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


// src: PC_PDB_2019 0x1421dff20
Object2_1421dff20* FUN_1421dff20(Object2_1421dff20* apArg1, Object_1421dff20* apArg2, Object3_1421dff20* apArg3)
{
    int32_t value = apArg2->m0;
    float value2 = apArg2->mc;
    float value4 = apArg2->m8;
    float value3 = apArg2->m4;
    apArg1->m0 = value;
    apArg1->m4 = value3;
    apArg1->m8 = value4;
    apArg1->mc = value2;
    apArg1->ma0 = apArg3->m0;
    apArg1->ma4 = apArg3->m4;
    apArg1->ma8 = apArg3->m8;
    apArg1->mac = apArg3->mc;
    apArg1->mb0 = apArg3->m10;
    apArg1->mb4 = apArg3->m14;
    apArg1->mb8 = apArg3->m18;
    apArg1->mbc = apArg3->m1c;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->md0 = apArg2->md0;
    apArg1->md8 = apArg2->md8;
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m90 = apArg2->m90;
    apArg1->m50 = apArg2->m50;
    apArg1->m54 = apArg2->m54;
    apArg1->m58 = apArg2->m58;
    apArg1->m5c = apArg2->m5c;
    apArg1->m60 = apArg2->m60;
    apArg1->m64 = apArg2->m64;
    apArg1->m68 = apArg2->m68;
    apArg1->m6c = apArg2->m6c;
    apArg1->m70 = apArg2->m70;
    apArg1->m74 = apArg2->m74;
    apArg1->m78 = apArg2->m78;
    apArg1->m7c = (&apArg2->m7c)[0];
    apArg1->m80 = apArg2->m80;
    apArg1->m84 = apArg2->m84;
    apArg1->m88 = apArg2->m88;
    apArg1->m8c = apArg2->m8c;
    return apArg1;
}
}   // namespace f4m_1421dff20
