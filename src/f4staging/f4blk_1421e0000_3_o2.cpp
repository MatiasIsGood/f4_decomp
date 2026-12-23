// src/f4staging/f4blk_1421e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e3230
namespace f4m_1421e3230 {
extern void FUN_1421e3040(uint64_t);

void FUN_1421e3230(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  if (*(char *)(*(int64_t *)
                 ((*(uint64_t *)
                    (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
                    ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU
                    ) * 8) & 0xfffffffffffffffe) + 0x90) + 0x80) == '\0') {
    return;
  }
  FUN_1421e3040((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1421e3230

// @f4 0x1421e3390
namespace f4m_1421e3390 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned short m10; // +0x10
    unsigned short m12; // +0x12
};


Object* FUN_1421e3390(Object* apArg1, unsigned short apArg2)
{
    apArg1->m12 = apArg2;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421e3390

// @f4 0x1421e33b0
namespace f4m_1421e33b0 {
class Manager_1421e33b0;

struct List_1421e33b0
{
    void* head;      
    void* unk08;     
    uint16_t unk10;  
};

class Manager_1421e33b0
{
public:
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
    virtual void unk60(void* item);
};

extern Manager_1421e33b0* DAT_146577eb0;

void FUN_1421e33b0(List_1421e33b0* list)
{
    void* item = list->head;
    if (item != 0)
    {
        do
        {
            void* next = *(void**)item;
            DAT_146577eb0->unk60(item);
            item = next;
        } while (item != 0);
    }
    list->head = 0;
    list->unk08 = 0;
    list->unk10 = 0;
}
}   // namespace f4m_1421e33b0

// @f4 0x1421e3400
namespace f4m_1421e3400 {
// src: PC_PDB_2019 0x1421e3400

class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* Alloc(const void* p, unsigned __int64 size, const int* pAlignment);
};

extern MemoryRouter* DAT_146577eb0;

namespace Scaleform
{
namespace GFx
{

class PathAllocator
{
public:
    struct Page
    {
        Page* pNext;
        unsigned long UsedBytes;
        unsigned char Data[1];
    };

    PathAllocator(unsigned long defaultPageSize);
    ~PathAllocator();

    unsigned char* AllocMemoryBlock(unsigned long sizeForCurrentPage, unsigned long sizeInNewPage);

private:
    Page* pFirstPage;
    Page* pLastPage;
    unsigned short FreeBytes;
    unsigned short DefaultPageSize;
};

unsigned char* PathAllocator::AllocMemoryBlock(unsigned long sizeForCurrentPage, unsigned long sizeInNewPage)
{
    unsigned long freeBytes = FreeBytes;
    unsigned long usedBytes = sizeInNewPage;

    if (pLastPage && freeBytes >= sizeForCurrentPage)
    {
        usedBytes = sizeForCurrentPage;
    }
    else
    {
        unsigned long pageSize = DefaultPageSize;
        Page* pPage;

        if (sizeInNewPage > pageSize)
            pageSize = sizeInNewPage;

        pPage = (Page*)DAT_146577eb0->Alloc(this, (unsigned __int64)pageSize + sizeof(Page), 0);

        if (!pPage)
            return 0;

        pPage->pNext = 0;
        pPage->UsedBytes = pageSize;

        if (pLastPage)
        {
            pLastPage->pNext = pPage;
            pLastPage->UsedBytes -= FreeBytes;
        }

        pLastPage = pPage;

        if (!pFirstPage)
            pFirstPage = pPage;
        freeBytes = pageSize;
    }

    unsigned char* pResult = pLastPage->Data + ((unsigned __int64)pLastPage->UsedBytes - freeBytes);
    FreeBytes = (unsigned short)(freeBytes - usedBytes);

    return pResult;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1421e3400

// @f4 0x1421e34c0
namespace f4m_1421e34c0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.cpp, PathAllocator::AllocPath
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.h (PathAllocator, Page)
// src: PC_PDB_2019 0x1421e34c0

namespace Scaleform {
namespace GFx {

typedef uint8_t UByte;
typedef unsigned long UInt32;
typedef uint16_t UInt16;
typedef uint64_t UPInt;

class PathAllocator
{
private:
    struct Page
    {
        Page*       pNext;
        UInt32      PageSize;

        UByte*          GetBufferPtr()                      { return ((UByte*)(&PageSize + 1)); }
        UByte*          GetBufferPtr(unsigned freeBytes)    { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytes; }
        const UByte*    GetBufferPtr() const                { return ((UByte*)(&PageSize + 1)); }
        const UByte*    GetBufferPtr(unsigned freeBytes) const  { return ((UByte*)(&PageSize + 1)) + PageSize - freeBytes; }
    };
    Page        *pFirstPage, *pLastPage;
    UInt16      FreeBytes;
    UInt16      DefaultPageSize;

public:
    UByte* AllocPath(unsigned edgesDataSize, unsigned pathSize, unsigned edgeSize);
    UByte* AllocMemoryBlock(UInt32 sizeForCurrentPage, UInt32 sizeInNewPage);
};

UByte* PathAllocator::AllocPath(unsigned edgesDataSize, unsigned pathSize, unsigned edgeSize)
{
    unsigned freeBytes = FreeBytes;
    unsigned size = 1 + pathSize*3 + edgesDataSize;
    unsigned sizeForCurrentPage = size;

    if (edgesDataSize > 0)
    {
        unsigned delta = 0;
        if (pLastPage)
        {
            UByte* ptr = pLastPage->GetBufferPtr(freeBytes) + 1;

            delta = (unsigned)(((UPInt)ptr) & (pathSize - 1));
            delta = ((delta + pathSize - 1) & (~(pathSize - 1))) - delta;

            unsigned delta2 = (unsigned)((UPInt)ptr + delta + pathSize*3) & (edgeSize - 1);
            delta2 = ((delta2 + edgeSize - 1) & (~(edgeSize - 1))) - delta2;

            delta += delta2;
        }
        sizeForCurrentPage += delta;
        if (!pLastPage || FreeBytes < sizeForCurrentPage)
        {
            delta = (1 + (pathSize - 1)) & (~(pathSize - 1));
            delta = ((delta + pathSize*3 + (edgeSize - 1)) & (~(edgeSize - 1))) + edgesDataSize - size;
        }
        size += delta;
    }
    UByte* ptr = AllocMemoryBlock(sizeForCurrentPage, size);
    return ptr;
}

} // GFx
} // Scaleform
}   // namespace f4m_1421e34c0

// @f4 0x1421e35a0
namespace f4m_1421e35a0 {
void FUN_1421e3400(void*, int, int);

void FUN_1421e35a0(void* apArg1, int apArg2)
{
    FUN_1421e3400(apArg1, apArg2, apArg2);
}
}   // namespace f4m_1421e35a0

// @f4 0x1421e35b0
namespace f4m_1421e35b0 {
namespace Scaleform {
namespace GFx {

struct PathAllocator {
    void* pFirstPage;
    void* pLastPage;
    unsigned short FreeBytes;
    unsigned short DefaultPageSize;
    void Clear();
};

} // namespace GFx
} // namespace Scaleform

extern void* DAT_146577eb0;

// src: PC_PDB_2019 0x1421e35b0
void Scaleform::GFx::PathAllocator::Clear()
{
    void* page = pFirstPage;
    if (page) {
        do {
            void** manager = (void**)DAT_146577eb0;
            void* next = *(void**)page;
            void** vtable = *(void***)manager;
            ((void (*)(void*, void*))vtable[0x60 / sizeof(void*)])(manager, page);
            page = next;
        } while (page);
    }
    pFirstPage = 0;
    pLastPage = 0;
    FreeBytes = 0;
}
}   // namespace f4m_1421e35b0

// @f4 0x1421e3600
namespace f4m_1421e3600 {
namespace Scaleform {
namespace GFx {
namespace MovieDefImpl {
class BindTaskData;
}
}
namespace Render {
class ShapeMeshProvider;
class TreeShape;
}
}
uint8_t * FUN_1421e3600(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3);
namespace Scaleform {
namespace GFx {
namespace MovieDefImpl {
class BindTaskData {
public:
    void AddShapeMeshProvider(Scaleform::Render::ShapeMeshProvider *, Scaleform::Render::ShapeMeshProvider *);
};
}
}
namespace Render {
class TreeShape {
public:
    void SetShape(Scaleform::Render::ShapeMeshProvider *);
};
}
}

extern uint8_t DAT_142eaff20;
uint8_t FUN_142061c50(uint8_t *, uint32_t);

uint8_t * FUN_142141270(uint8_t *, uint8_t *);
void FUN_142141350(uint8_t *);

uint8_t * FUN_1421fb780(uint8_t *, uint8_t *, uint8_t *);

uint8_t * FUN_1421e3600(uint8_t *self,uint8_t *a1, uint8_t *a2,uint8_t *a3)
{
    uint8_t *v1;
    int64_t v2;
    char v3;
    uint8_t *this_00;
    struct { uint8_t *v; } w_this_01;
    int64_t *v4;
    struct { uint8_t *v; } w_home_8;
    struct { int64_t v; } w_home_10;

    this_00 = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(**(int64_t **)a2 + 0x50))(*(int64_t **)a2,0xa0,0);
    if (this_00 != (uint8_t *)0x0) {
        FUN_142061c50(this_00,3);
        *(uint8_t ***)this_00 = (uint8_t **)(&DAT_142eaff20);
        *(uint64_t *)(this_00 + 0x90) = 0;
        *(uint32_t *)(this_00 + 0x98) = 0;
    }
    w_this_01.v = FUN_142141270(a2,(uint8_t *)this_00);
    v3 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x70))(self);
    if (v3 != '\0') {
        FUN_1421fb780 (*(uint8_t **)(a3 + 0x38), (uint8_t *)&w_home_8.v, *(uint8_t **)(self + 0x20));
        if (w_home_8.v == (uint8_t *)0x0) {
            v4 = (int64_t *)(*(uint64_t (**)(uint8_t *, int64_t *, int64_t))(*(int64_t *)self + 0x68))(self,&w_home_10.v,*(int64_t *)(a3 + 0x38) + 0x30);
            v2 = *v4;
            if (v2 != 0) {
                (*(void (**)(int64_t))(*(int64_t *)(v2 + 0x10) + 8))(v2 + 0x10);
            }
            if (w_home_8.v != (uint8_t *)0x0) {
                (*(void (**)(uint8_t *))(*(int64_t *)(w_home_8.v + 0x10) + 0x10))(w_home_8.v + 0x10);
            }
            w_home_8.v = (uint8_t *)*v4;
            if (w_home_10.v != 0) {
                (*(void (**)(int64_t))(*(int64_t *)(w_home_10.v + 0x10) + 0x10))(w_home_10.v + 0x10);
            }
            ((Scaleform::GFx::MovieDefImpl::BindTaskData *)(*(uint8_t **)(a3 + 0x38)))->AddShapeMeshProvider((Scaleform::Render::ShapeMeshProvider *)(*(uint8_t **)(self + 0x20)), (Scaleform::Render::ShapeMeshProvider *)(w_home_8.v)) ;
        }
        ((Scaleform::Render::TreeShape *)((uint8_t *)w_this_01.v))->SetShape((Scaleform::Render::ShapeMeshProvider *)(w_home_8.v));
        if (w_home_8.v != (uint8_t *)0x0) {
            (*(void (**)(uint8_t *))(*(int64_t *)(w_home_8.v + 0x10) + 0x10))(w_home_8.v + 0x10);
        }
    }
    else {
        ((Scaleform::Render::TreeShape *)((uint8_t *)w_this_01.v))->SetShape((Scaleform::Render::ShapeMeshProvider *)(*(uint8_t **)(self + 0x20)));
    }
    if (w_this_01.v != (uint8_t *)0x0) {
        *(int64_t *)(w_this_01.v + 8) = *(int64_t *)(w_this_01.v + 8) + 1;
    }
    *(uint8_t **)a1 = w_this_01.v;
    if (w_this_01.v != (uint8_t *)0x0) {
        v1 = w_this_01.v + 8;
        *(int64_t *)v1 = *(int64_t *)v1 + -1;
        if (*(int64_t *)v1 == 0) {
            FUN_142141350(w_this_01.v);
        }
    }
    return a1;
}
}   // namespace f4m_1421e3600

// @f4 0x1421e37d0
namespace f4m_1421e37d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Shape.cpp, PathAllocator::ReallocLastBlock
// src: PC_PDB_2019 0x1421e37d0

namespace Scaleform { namespace GFx {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef unsigned short UInt16;
typedef size_t UPInt;

class PathAllocator
{
public:
    struct Page
    {
        Page*   pNext;
        UInt32  PageSize;

        UByte*       GetBufferPtr()                     { return ((UByte*)(&PageSize + 1)); }
        const UByte* GetBufferPtr() const               { return ((const UByte*)(&PageSize + 1)); }
    };

    Page*   pFirstPage;
    Page*   pLastPage;
    UInt16  FreeBytes;
    UInt16  DefaultPageSize;

    static bool IsInPage(const void* ppage, const UByte* ptr)
    {
        const Page* p = (const Page*)ppage;
        return (ptr - (const UByte*)(&p->PageSize + 1)) < (int)p->PageSize;
    }

    bool ReallocLastBlock(UByte* ptr, UInt32 oldSize, UInt32 newSize);
};

bool PathAllocator::ReallocLastBlock(UByte* ptr, UInt32 oldSize, UInt32 newSize)
{
    if (newSize < oldSize && pLastPage && IsInPage(pLastPage, ptr))
    {
        UPInt off = ptr - pLastPage->GetBufferPtr();
        if (pLastPage->PageSize - (off + oldSize) == FreeBytes)
        {
            UPInt newFreeBytes = pLastPage->PageSize - (off + newSize);
            if (newFreeBytes < 65536)
                FreeBytes = UInt16(newFreeBytes);
        }
    }
    return false;
}

} }
}   // namespace f4m_1421e37d0

// @f4 0x1421e3860
namespace f4m_1421e3860 {
struct TreeNodeStub { void* unk00; long long refCount; };
struct TreeContainerStub { void* unk00; long long refCount; };
struct TreeContainerPtrStub {
    TreeContainerStub* pObject;
};

void FUN_142141350(TreeNodeStub* self);

struct NodePtrStub {
    TreeNodeStub* pObject;

    // src: PC_PDB_2019 0x1421e3860
    NodePtrStub& FUN_1421e3860(const TreeContainerPtrStub& src);
};

NodePtrStub& NodePtrStub::FUN_1421e3860(const TreeContainerPtrStub& src)
{
    if (src.pObject)
        ++src.pObject->refCount;
    TreeNodeStub* old = pObject;
    if (old && --old->refCount == 0)
        FUN_142141350(old);
    pObject = (TreeNodeStub*)src.pObject;
    return *this;
}
}   // namespace f4m_1421e3860

// @f4 0x1421e38b0
namespace f4m_1421e38b0 {
void FUN_142325c00(void*);

void* FUN_1421e38b0(void* apArg1)
{
    FUN_142325c00(apArg1);
    return apArg1;
}
}   // namespace f4m_1421e38b0

// @f4 0x1421e3920
namespace f4m_1421e3920 {
void FUN_1422d09a0(void*);

void* FUN_1421e3920(void* apArg1)
{
    FUN_1422d09a0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421e3920

// @f4 0x1421e3ba0
namespace f4m_1421e3ba0 {
// GFx::DisplayObjectBase vftables (RefCountBaseWeakSupport part, LogBase part)
extern const void* const DAT_142ec9ac0[];
extern const void* const DAT_142ec9d50[];
// GFx::DisplayObject vftables
extern const void* const DAT_142ec9d60[];
extern const void* const DAT_142eca008[];

namespace Scaleform
{
    namespace Render
    {
        class TreeNode
        {
        public:
            void SetVisible(bool visible);
        };
    }

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class WeakPtrProxy;

    // stand-ins without virtuals: the game's vftables here have no symbol-map names,
    // so the ctors store them by hand.
    class RefCountWeakSupportImpl
    {
    public:
        RefCountWeakSupportImpl() : RefCount(1), pWeakProxy(0) {}

        const void* const* vfptr;
        int RefCount;
        WeakPtrProxy* pWeakProxy;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;
        class CharacterHandle;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class LogBase
        {
        public:
            const void* const* vfptr;
        };

        class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase
        {
        public:
            enum
            {
                Mask_Visible = 0x4000,
                Mask_DisplayObject = 0x100
            };
            struct GeomDataType;
            struct PerspectiveDataType;
            struct IndirectTransformDataType;

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
                : pASRoot((RefCountWeakSupportImpl::vfptr = DAT_142ec9ac0, LogBase::vfptr = DAT_142ec9d50, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
            }

            DisplayObjectBase(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id, const void* const* vt0, const void* const* vt1)
                : pASRoot((RefCountWeakSupportImpl::vfptr = DAT_142ec9ac0, LogBase::vfptr = DAT_142ec9d50, pasRoot)), Id(id), Depth(-1), CreateFrame(0), pParent(pparent),
                  pGeomData(0), pPerspectiveData(0), pIndXFormData(0), ClipDepth(0), Flags(Mask_Visible), BlendMode(0), AvmObjOffset(0)
            {
                if (pRenNode)
                    pRenNode->SetVisible(true);
                RefCountWeakSupportImpl::vfptr = vt0;
                LogBase::vfptr = vt1;
            }

            ASMovieRootBase* pASRoot;
            ResourceId Id;
            int Depth;
            unsigned CreateFrame;
            InteractiveObject* pParent;
            float LastHitTestX;
            float LastHitTestY;
            Ptr<Render::TreeNode> pRenNode;
            GeomDataType* pGeomData;
            PerspectiveDataType* pPerspectiveData;
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            unsigned char BlendMode;
            unsigned char AvmObjOffset;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo;

            DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            Ptr<CharacterHandle> pNameHandle;
            DisplayObject* pMaskCharacter;
            ScrollRectInfo* pScrollRect;
            unsigned short Flags;
        };

        // src: PC_PDB_2019 0x1421e3ba0
        DisplayObject::DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
            : DisplayObjectBase(pasRoot, pparent, id, DAT_142ec9d60, DAT_142eca008)
        {
            DisplayObjectBase::Flags |= Mask_DisplayObject;
            pScrollRect = 0;
            Flags = 0xa;
            pMaskCharacter = 0;
        }
    }
}
}   // namespace f4m_1421e3ba0

// @f4 0x1421e3c60
namespace f4m_1421e3c60 {
extern uint8_t DAT_142ec9ac0;
extern uint8_t DAT_142ec9d50;

void FUN_1421cfb40(void* target, bool notify);

struct TaskState_1421e3c60
{
    const void* vtable;
    uint32_t type;
    uint32_t unk0c;
    void* link;
    const void* handler;
    void* owner;
    uint32_t priority;
    uint32_t index;
    uint32_t state;
    uint32_t unk34;
    void* context;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    uint32_t flags;
    uint16_t unk6c;
};

TaskState_1421e3c60* FUN_1421e3c60(TaskState_1421e3c60* object, void* owner, void* context, const uint32_t* priority)
{
    object->type = 1;
    object->link = 0;
    object->owner = owner;
    object->vtable = reinterpret_cast<const char*>(&DAT_142ec9ac0);
    object->handler = reinterpret_cast<const char*>(&DAT_142ec9d50);
    object->priority = *priority;
    (&object->index)[0] = 0xffffffffu;
    object->state = 0;
    object->context = context;
    object->unk48 = 0;
    object->unk50 = 0;
    object->unk58 = 0;
    object->unk60 = 0;
    (&object->flags)[0] = 0x40000000u;
    object->unk6c = 0;
    if (object->link)
        FUN_1421cfb40(object->link, true);
    return object;
}
}   // namespace f4m_1421e3c60

// @f4 0x1421e3d50
namespace f4m_1421e3d50 {
struct Object_1421e3d50
{
    float m00;          
    float m01;          
    float m02;          
    float m03;          
    float m10;          
    float m11;          
    float m12;          
    float m13;          
    float m20;          
    float m21;          
    float m22;          
    float m23;          
};

Object_1421e3d50* FUN_1421e3d50(Object_1421e3d50* matrix)
{
    memset(matrix, 0, 0x30);
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace f4m_1421e3d50

// @f4 0x1421e3d90
namespace f4m_1421e3d90 {
struct Transform_1421e3d90
{
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
    uint64_t unk18;
    float f20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    float f34;
    uint32_t pad38;
    uint32_t pad3c;
    uint32_t pad40;
    uint32_t pad44;
    float f48;
};

double FUN_1421ae900();

Transform_1421e3d90* FUN_1421e3d90(Transform_1421e3d90* transform)
{
    transform->unk00 = 0;
    transform->unk08 = 0;
    memset(&transform->f20, 0, 0x30);
    transform->f20 = 1.0f;
    transform->f34 = 1.0f;
    transform->f48 = 1.0f;
    float x = (float)FUN_1421ae900();
    transform->unk10 = x;
    float y = (float)FUN_1421ae900();
    transform->unk14 = y;
    return transform;
}
}   // namespace f4m_1421e3d90

// @f4 0x1421e3e20
namespace f4m_1421e3e20 {
struct TransformState_1421e3e20
{
    void* unk00;          
    void* unk08;          
    void* unk10;          
    void* unk18;          
    void* unk20;          
    uint64_t unk28;       
    float values[12];     
};

TransformState_1421e3e20* FUN_1421e3e20(TransformState_1421e3e20* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    memset(self->values, 0, sizeof(self->values));
    self->values[0] = 1.0f;
    self->values[5] = 1.0f;
    self->values[10] = 1.0f;
    return self;
}
}   // namespace f4m_1421e3e20

// @f4 0x1421e3eb0
namespace f4m_1421e3eb0 {
struct RefCounted_1421e3eb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;             
};

struct Holder_1421e3eb0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted_1421e3eb0* first;  
    RefCounted_1421e3eb0* second; 
    RefCounted_1421e3eb0* third;  
};

void FUN_1421aca00(RefCounted_1421e3eb0* object);

void FUN_1421e3eb0(Holder_1421e3eb0* holder)
{
    RefCounted_1421e3eb0* first = holder->third;
    if (--first->refCount == 0)
        FUN_1421aca00(first);

    RefCounted_1421e3eb0* second = holder->second;
    if (--second->refCount == 0)
        FUN_1421aca00(second);

    RefCounted_1421e3eb0* third = holder->first;
    if (--third->refCount == 0)
        FUN_1421aca00(third);
}
}   // namespace f4m_1421e3eb0

// @f4 0x1421e3ef0
namespace f4m_1421e3ef0 {
// src: PC_PDB_2019 0x1421e3ef0

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap every block is handed back to;
    // its twelfth entry (offset 0x60) is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* DAT_146577eb0;

    inline void MemFree(void* p)
    {
        DAT_146577eb0->Free(p);
    }

    // The reference count at the front of a Scaleform object.
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };
}

namespace Scaleform { namespace GFx {

    extern unsigned char DAT_142ec9d60[];
    extern unsigned char DAT_142eca008[];

    // The heap block behind a Scaleform string: the text and the number of
    // strings that still point at it.
    class ASStringNode
    {
    public:
        void*    pHeap;      // +0x00
        char*    pData;      // +0x08
        UPInt    Size;       // +0x10
        unsigned RefCount;   // +0x18

        void ReleaseNode() throw();
    };

    // A string: one reference to a shared node.
    class ASString
    {
    public:
        ASStringNode* pNode;   // +0x00

        ~ASString() throw()
        {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0)
                p->ReleaseNode();
        }
    };

    class DisplayObject;

    // The record a display object shares with every other object that names
    // it: a count, the object, the name and the paths built from the name.
    class CharacterHandle
    {
    public:
        long           RefCount;       // +0x00
        DisplayObject* pCharacter;     // +0x08
        ASString       Name;           // +0x10
        ASString       OriginalName;   // +0x18
        ASString       NamePath;       // +0x20

        void Release() const throw()
        {
            CharacterHandle* self = const_cast<CharacterHandle*>(this);
            if (--self->RefCount <= 0)
            {
                self->~CharacterHandle();
                operator delete(self);
            }
        }

        static void operator delete(void* p)
        {
            MemFree(p);
        }

        ~CharacterHandle() throw()
        {
        }
    };

    // The scroll rectangle a display object clips itself to.
    class ScrollRectInfo
    {
    public:
        unsigned char    m_reserved[0x20];
        RefCountNTSImpl* pScrollRect;   // +0x20
    };

    // A counted reference to a Scaleform object.
    template <class T>
    class Ptr
    {
    public:
        T* pObject;   // +0x00

        ~Ptr() throw()
        {
            T* p = pObject;
            if (p)
                p->Release();
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }
    };

    // The two polymorphic interfaces a display object begins with.
    class RefCountHelper
    {
    public:
        virtual ~RefCountHelper();

    private:
        long  RefCount;        // +0x08
        long  RefCountFlags;   // +0x0c
        void* pWeakRefSupport; // +0x10
    };

    class RefCountWeakSupport
    {
    public:
        virtual ~RefCountWeakSupport();
    };

    class ASMovieRootBase;
    class InteractiveObject;

    class __declspec(novtable) DisplayObjectBase : public RefCountHelper, public RefCountWeakSupport
    {
    public:
        DisplayObjectBase(ASMovieRootBase* pmovieRoot, InteractiveObject* piobj, int resourceId);
        virtual ~DisplayObjectBase();
        virtual void Vtbl01() = 0;
        virtual void Vtbl02() = 0;
        virtual void Vtbl03() = 0;
        virtual void Vtbl04() = 0;
        virtual void Vtbl05() = 0;
        virtual void Vtbl06() = 0;
        virtual void Vtbl07() = 0;
        virtual void Vtbl08() = 0;
        virtual void Vtbl09() = 0;
        virtual void Vtbl10() = 0;
        virtual void Vtbl11() = 0;
        virtual void Vtbl12() = 0;
        virtual void Vtbl13() = 0;
        virtual void Vtbl14() = 0;
        virtual void Vtbl15() = 0;
        virtual void Vtbl16() = 0;
        virtual void Vtbl17() = 0;
        virtual void Vtbl18() = 0;
        virtual void Vtbl19() = 0;
        virtual void Vtbl20() = 0;
        virtual void Vtbl21() = 0;
        virtual void Vtbl22() = 0;
        virtual void Vtbl23() = 0;
        virtual void Vtbl24() = 0;
        virtual void Vtbl25() = 0;
        virtual void Vtbl26() = 0;
        virtual void Vtbl27() = 0;
        virtual void Vtbl28() = 0;
        virtual void Vtbl29() = 0;
        virtual void Vtbl30() = 0;
        virtual void Vtbl31() = 0;
        virtual void Vtbl32() = 0;
        virtual void Vtbl33() = 0;
        virtual void Vtbl34() = 0;
        virtual void Vtbl35() = 0;
        virtual void Vtbl36() = 0;
        virtual void Vtbl37() = 0;
        virtual void Vtbl38() = 0;
        virtual void Vtbl39() = 0;
        virtual void Vtbl40() = 0;
        virtual void Vtbl41() = 0;
        virtual void Vtbl42() = 0;
        virtual void Vtbl43() = 0;
        virtual void Vtbl44() = 0;
        virtual void Vtbl45() = 0;
        virtual void Vtbl46() = 0;
        virtual void Vtbl47() = 0;
        virtual void Vtbl48() = 0;
        virtual void Vtbl49() = 0;
        virtual void Vtbl50() = 0;
        virtual void Vtbl51() = 0;
        virtual void Vtbl52() = 0;
        virtual void Vtbl53() = 0;
        virtual void Vtbl54() = 0;
        virtual void Vtbl55() = 0;
        virtual void Vtbl56() = 0;
        virtual void Vtbl57() = 0;
        virtual void Vtbl58() = 0;
        virtual void Vtbl59() = 0;
        virtual void Vtbl60() = 0;
        virtual void Vtbl61() = 0;
        virtual void Vtbl62() = 0;
        virtual void Vtbl63() = 0;
        virtual void Vtbl64() = 0;
        virtual void Vtbl65() = 0;
        virtual void Vtbl66() = 0;
        virtual void Vtbl67() = 0;
        virtual void Vtbl68() = 0;
        virtual void Vtbl69() = 0;
        virtual void Vtbl70() = 0;
        virtual void Vtbl71() = 0;
        virtual void Vtbl72() = 0;
        virtual void Vtbl73() = 0;
        virtual void Vtbl74() = 0;
        virtual void Vtbl75() = 0;
        virtual void Vtbl76() = 0;
        virtual void Vtbl77() = 0;
        virtual bool IsUsedAsMask() const;

    private:
        ASMovieRootBase*   pMovieRoot;         // +0x20
        int                ResourceId;         // +0x28
        int                Depth;              // +0x2c
        int                StageObjectId;      // +0x30
        InteractiveObject* pInteractiveObject; // +0x38
        void*              pGeomData;          // +0x40
        void*              pCxformData;        // +0x48
        void*              pMatrixData;        // +0x50
        void*              pIndirectData;      // +0x58
        void*              pPerspectiveData;   // +0x60
        unsigned int       Flags;              // +0x68
        unsigned char      AVMFlags;           // +0x6c
        unsigned char      AvmObjOffset;       // +0x6d
    };

    class __declspec(novtable) DisplayObject : public DisplayObjectBase
    {
    public:
        virtual ~DisplayObject() throw();

        void SetMask(DisplayObject* pmask);

    private:
        Ptr<CharacterHandle> pNameHandle;    // +0x70
        DisplayObject*       pMaskCharacter; // +0x78
        ScrollRectInfo*      pScrollRect;    // +0x80
        unsigned short       Flags;          // +0x88
    };

    // src: PC_PDB_2019 0x1421e3ef0
    DisplayObject::~DisplayObject() throw()
    {
        *(void**)this = (void*)DAT_142ec9d60;
        *(void**)((char*)this + 0x18) = (void*)DAT_142eca008;

        if (ScrollRectInfo* pscroll = pScrollRect)
        {
            if (pscroll->pScrollRect)
                pscroll->pScrollRect->Release();
            MemFree(pscroll);
        }

        if (pMaskCharacter)
        {
            DisplayObjectBase* pbase = this;
            if (!pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    SetMask(0);
            }
            if (pMaskCharacter && pbase->IsUsedAsMask())
            {
                if (pMaskCharacter)
                    pMaskCharacter->SetMask(0);
            }
        }

        if (pNameHandle)
            pNameHandle->pCharacter = 0;
    }

}} // namespace Scaleform::GFx
}   // namespace f4m_1421e3ef0
