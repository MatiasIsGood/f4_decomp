// src/f4staging/f4blk_1421c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421cc050
namespace f4m_1421cc050 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class StateData {
public:
    class Interface {
    public:
        virtual ~Interface();
        virtual void AddRef(void* data, int refType);
        virtual void Release(void* data, int refType);
    };

    struct ArrayData {
        void Release(UPInt size);
    };

    enum {
        Ref_All = 1
    };

protected:
    bool isSingleState() const { return (ArraySize & 1) != 0; }
    Interface* getInterface() const { return reinterpret_cast<Interface*>(ArraySize & ~UPInt(1)); }
    UPInt getArraySize() const { return ArraySize >> 1; }
    void destroyBag_NotEmpty();

    union {
        Interface* pInterface;
        UPInt ArraySize;
    };
    union {
        void* pData;
        UPInt DataValue;
        ArrayData* pArray;
    };
};

// src: PC_PDB_2019 0x1421cc050
void StateData::destroyBag_NotEmpty() {
    if (isSingleState()) {
        getInterface()->Release(pData, Ref_All);
    } else {
        pArray->Release(getArraySize());
    }
    pInterface = 0;
    pData = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421cc050

// @f4 0x1421cc1a0
namespace f4m_1421cc1a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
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
    virtual Object4* vf10(int, int);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_142eb44e0[];
void FUN_142141270(void*, Object4*);
void* FUN_1421cc890(Object4*, void*);

void FUN_1421cc1a0(Object* apArg1, Object3* apArg2)
{
    Object4* result = (Object4*)(apArg1->m0->vf10(0xa0, 0));
    {
        void* tmp;
        if (result != 0)
        {
            tmp = apArg2->m0;
            FUN_1421cc890(result, &tmp);
            result->m0 = DAT_142eb44e0;
            result->m98 = 0;
            result->m90 = 0;
        }
    }
    FUN_142141270(apArg1, result);
}
}   // namespace f4m_1421cc1a0

// @f4 0x1421cc410
namespace f4m_1421cc410 {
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

extern unsigned char DAT_142eb4490[];
void FUN_1421cc890(void*, void*);

void* FUN_1421cc410(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    FUN_1421cc890(apArg1, &tmp);
    apArg1->m0 = DAT_142eb4490;
    return apArg1;
}
}   // namespace f4m_1421cc410

// @f4 0x1421cc4c0
namespace f4m_1421cc4c0 {
// src: PC_PDB_2019 0x1421cc4c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9540[];
void FUN_142936d38(uint64_t, uint32_t, uint32_t);

struct Vol1421cc4c0_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t FUN_1421cc4c0(uint64_t a0)
{
    FUN_142936d38((a0 + (uint64_t)0x10), 0, (0 + 0x30));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x10) = 0x3f800000;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x24))[0] = 0x3f800000;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x38))[0] = 0x3f800000;
    ((Vol1421cc4c0_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142d274a0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8) = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142ec9540;
    return a0;
}
}   // namespace f4m_1421cc4c0

// @f4 0x1421cc590
namespace f4m_1421cc590 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1421cc590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9550[];
void FUN_142936d38(uint64_t, uint32_t, uint32_t);

struct Vol1421cc590_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t FUN_1421cc590(uint64_t a0)
{
    FUN_142936d38((a0 + (uint64_t)0x10), 0, (0 + 0x40));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x10) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x24) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x38) = 0x3f800000;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x4c) = 0x3f800000;
    ((Vol1421cc590_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142d274a0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x8))[0] = 1;
    ((Vol1421cc590_0_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)DAT_142ec9550;
    return a0;
}
}   // namespace f4m_1421cc590

// @f4 0x1421cc650
namespace f4m_1421cc650 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421cc650(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1421cc650

// @f4 0x1421cc7d0
namespace f4m_1421cc7d0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1421cc7d0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ec9560[];
uint8_t* FUN_1421236f0(uint8_t*);

struct Vol1421cc7d0_0_uint32_t
{
    uint32_t volatile f;
};

uint64_t FUN_1421cc7d0(uint64_t a0)
{
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142d274a0;
    ((Vol1421cc7d0_0_uint32_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)DAT_142ec9560;
    FUN_1421236f0((uint8_t*)(a0 + (uint64_t)0x10));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = 0;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x1c) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = 0;
    return a0;
}
}   // namespace f4m_1421cc7d0

// @f4 0x1421cc850
namespace f4m_1421cc850 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
};

extern unsigned char DAT_142eb44e0[];
void FUN_1421cc890(void*, void*);

void* FUN_1421cc850(Object2* apArg1, Object* apArg2)
{
    void* tmp;
    tmp = apArg2->m0;
    FUN_1421cc890(apArg1, &tmp);
    apArg1->m0 = DAT_142eb44e0;
    apArg1->m98 = 0;
    apArg1->m90 = 0;
    return apArg1;
}
}   // namespace f4m_1421cc850

// @f4 0x1421cc890
namespace f4m_1421cc890 {
// The two render vtables the clone ctor installs: the entry data's first, then the
// node data's own. They are written into the vtable slot explicitly (the class
// stand-ins below are not polymorphic, so the compiler emits no vtable of its own).
extern "C" char DAT_142eafc40[];
extern "C" char DAT_142eafdc0[];

namespace Scaleform {
namespace Render {

// A 2D rectangle: x1, y1, x2, y2.
template <class T>
struct RectData
{
    RectData() {}
    RectData(T a, T b, T c, T d) : x1(a), y1(b), x2(c), y2(d) {}

    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(const Rect& r) : RectData<T>(r.x1, r.y1, r.x2, r.y2) {}
};

// A 3x4 row-major affine matrix (12 floats).
template <class T>
struct Matrix3x4Data
{
    T M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    Matrix3x4() {}
    Matrix3x4(const Matrix3x4& m) : Matrix3x4Data<T>(m) {}
};

// A color transform: two rows of four floats, copied as four 8-byte words.
class Cxform
{
public:
    union
    {
        float M[2][4];
        unsigned long long Q[4];
    };
};

// The reference-counted payload a StateBag holds.
class StateData
{
public:
    StateData() : ArraySize(0), DataValue(0) {}

    union
    {
        void* pInterface;
        unsigned long long ArraySize;
    };
    union
    {
        void* pData;
        unsigned long long DataValue;
    };
};

class StateBag : public StateData
{
public:
    StateBag() : StateData() {}
};

namespace ContextImpl {

// A by-value wrapper that marks its argument as cloned rather than shared.
template <class T>
struct NonlocalCloneArg
{
    NonlocalCloneArg(const T& c) : pC(&c) {}
    NonlocalCloneArg(const NonlocalCloneArg& o) : pC(o.pC) {}
    template <class U>
    operator NonlocalCloneArg<U>() const { return NonlocalCloneArg<U>(*pC); }

    const T* operator->() const { return pC; }

    const T* pC;
};

// What the renderer keeps for one context entry: the class vtable, the entry type
// and the entry flags. The vtable slot is volatile so that a clone ctor keeps both
// of its vtable stores.
class EntryData
{
public:
    EntryData() : pVftable(0), Type(0), Flags(0) {}
    EntryData(const NonlocalCloneArg<EntryData>& src)
        : pVftable((void*)&DAT_142eafc40), Type(src->Type), Flags(src->Flags & 0xffcf)
    {
        pVftable = (void*)&DAT_142eafdc0;
    }

    volatile void* pVftable;    // 0x00
    unsigned short Type;        // 0x08
    unsigned short Flags;       // 0x0a
};

}  // namespace ContextImpl

using ContextImpl::NonlocalCloneArg;

// The per-node render data the render tree stores beside each node.
class TreeNode
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        NodeData(const NonlocalCloneArg<NodeData>& src);

        Matrix3x4<float> M34;              // 0x10
        StateBag States;                   // 0x40
        Cxform Cx;                         // 0x50
        Rect<float> AproxLocalBounds;      // 0x70
        Rect<float> AproxParentBounds;     // 0x80
    };
};

// src: PC_PDB_2019 0x1421cc890
TreeNode::NodeData::NodeData(const NonlocalCloneArg<NodeData>& src)
    : EntryData(src), M34(src->M34), States(), Cx(src->Cx),
      AproxLocalBounds(src->AproxLocalBounds), AproxParentBounds(src->AproxParentBounds)
{
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_1421cc890

// @f4 0x1421cc9d0
namespace f4m_1421cc9d0 {
// src: PC_PDB_2019 0x1421cc9d0
struct Core {
    void* volatile vptr;
    volatile int refCount;
    void CoreCtor();
};
struct S : Core {
    uint64_t scale9a;
    uint64_t scale9b;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142ec9530[];

inline void Core::CoreCtor()
{
    vptr = DAT_142d274a0;
    refCount = 1;
}

// src: PC_PDB_2019 0x1421cc9d0
S* FUN_1421cc9d0(S* self)
{
    ((Core*)self)->Core::CoreCtor();
    self->vptr = DAT_142ec9530;
    self->scale9a = 0;
    self->scale9b = 0;
    return self;
}
}   // namespace f4m_1421cc9d0

// @f4 0x1421cca00
namespace f4m_1421cca00 {
// Render::TreeCacheContainer vftable
extern const void* const DAT_142ec9570[];


namespace Scaleform
{
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }
        // stand-in: copying gives an empty list (lets the ctors store their vftable first)
        List(const List&) { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeNode;
        class TreeShape;
        class Renderer2DImpl;
        class BundleEntry;

        class BundleEntryRange
        {
        public:
            BundleEntryRange() : pFirst(0), pLast(0), Length(0x80000000) {}

            BundleEntry* pFirst;
            BundleEntry* pLast;
            unsigned long Length;
        };

        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            TreeCacheNode(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags);
            virtual ~TreeCacheNode();

            // stand-in fields (the class is 112 bytes)
            void* unk18;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
        };

        // The game's TreeCacheContainer vftable (DAT_142ec9570) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) TreeCacheContainer : public TreeCacheNode
        {
        public:
            TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags);

            List<TreeCacheNode, TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // src: PC_PDB_2019 0x1421cca00
        TreeCacheContainer::TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
            : TreeCacheNode(pnode, prenderer2D, flags),
              Children((*reinterpret_cast<const void* const**>(this) = DAT_142ec9570, List<TreeCacheNode, TreeCacheNode>()))
        {
        }
    }
}
}   // namespace f4m_1421cca00

// @f4 0x1421cca60
namespace f4m_1421cca60 {
struct RefBlock_1421cca60
{
    long refCount;   
};

struct Handle_1421cca60
{
    uintptr_t ptr;   
    uint64_t unk08;  
};

Handle_1421cca60* FUN_1421cca60(Handle_1421cca60* dest, const Handle_1421cca60* src)
{
    dest->ptr = src->ptr;
    dest->unk08 = src->unk08;

    if (*(uint8_t*)&src->ptr & 1)
    {
        uintptr_t raw = src->ptr;
        RefBlock_1421cca60* block = (RefBlock_1421cca60*)(raw & ~(uintptr_t)1);
        _InterlockedExchangeAdd(&block->refCount, 1);
        dest->unk08 = 0;
    }

    return dest;
}
}   // namespace f4m_1421cca60

// @f4 0x1421cca90
namespace f4m_1421cca90 {
void FUN_14210ead0();

void FUN_1421cca90(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421cca90

// @f4 0x1421ccaa0
namespace f4m_1421ccaa0 {
void FUN_14210ead0();

void FUN_1421ccaa0(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccaa0

// @f4 0x1421ccab0
namespace f4m_1421ccab0 {
struct Object_1421ccab0 {
    void* pTarget;
};

void FUN_14210ec90(void* target);

void FUN_1421ccab0(Object_1421ccab0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_14210ec90(target);
}
}   // namespace f4m_1421ccab0

// @f4 0x1421ccac0
namespace f4m_1421ccac0 {
struct Object_1421ccac0 {
    void* pTarget;
};

void FUN_14210ec90(void* target);

void FUN_1421ccac0(Object_1421ccac0* object)
{
    void* target = object->pTarget;
    if (target != 0)
        FUN_14210ec90(target);
}
}   // namespace f4m_1421ccac0

// @f4 0x1421ccad0
namespace f4m_1421ccad0 {
struct Holder_1421ccad0 {
    void* pTarget;
};

void FUN_14210ec90(void* target);

void FUN_1421ccad0(Holder_1421ccad0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        FUN_14210ec90(target);
}
}   // namespace f4m_1421ccad0

// @f4 0x1421ccae0
namespace f4m_1421ccae0 {
struct Holder_1421ccae0 {
    void* pTarget;
};

void FUN_14210ec90(void* target);

void FUN_1421ccae0(Holder_1421ccae0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        FUN_14210ec90(target);
}
}   // namespace f4m_1421ccae0

// @f4 0x1421ccaf0
namespace f4m_1421ccaf0 {
struct Holder_1421ccaf0 {
    void* pTarget;
};

void FUN_14210ec90(void* target);

void FUN_1421ccaf0(Holder_1421ccaf0* holder)
{
    void* target = holder->pTarget;
    if (target != 0)
        FUN_14210ec90(target);
}
}   // namespace f4m_1421ccaf0

// @f4 0x1421ccb00
namespace f4m_1421ccb00 {
void FUN_14210ead0();

void FUN_1421ccb00(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb00

// @f4 0x1421ccb10
namespace f4m_1421ccb10 {
void FUN_14210ead0();

void FUN_1421ccb10(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb10

// @f4 0x1421ccb20
namespace f4m_1421ccb20 {
void FUN_14210ead0();

void FUN_1421ccb20(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb20

// @f4 0x1421ccb30
namespace f4m_1421ccb30 {
void FUN_14210ead0();

void FUN_1421ccb30(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb30

// @f4 0x1421ccb40
namespace f4m_1421ccb40 {
void FUN_14210ead0();

void FUN_1421ccb40(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb40

// @f4 0x1421ccb50
namespace f4m_1421ccb50 {
void FUN_14210ead0();

void FUN_1421ccb50(void)
{
    FUN_14210ead0();
    return;
}
}   // namespace f4m_1421ccb50

// @f4 0x1421ccb60
namespace f4m_1421ccb60 {
struct RefCountedBlock_1421ccb60
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Owner_1421ccb60
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct Allocator_1421ccb60
{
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
    virtual void unk60(void* block);
};

extern Allocator_1421ccb60* DAT_146577eb0;

void FUN_14210ead0(Owner_1421ccb60* owner);

void FUN_1421ccb60(Owner_1421ccb60* owner)
{
    RefCountedBlock_1421ccb60* block = (RefCountedBlock_1421ccb60*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        DAT_146577eb0->unk60(block);
    FUN_14210ead0(owner);
}
}   // namespace f4m_1421ccb60

// @f4 0x1421ccbb0
namespace f4m_1421ccbb0 {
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

void FUN_1421ccbb0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x47;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccbb0

// @f4 0x1421ccbe0
namespace f4m_1421ccbe0 {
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

void FUN_1421ccbe0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 2;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccbe0

// @f4 0x1421ccc10
namespace f4m_1421ccc10 {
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

void FUN_1421ccc10(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x47;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421ccc10

// @f4 0x1421ccd10
namespace f4m_1421ccd10 {
// src: PC_PDB_2019 0x1421ccd10
namespace Scaleform
{
	class Unnamed_1421ccd10;
	void FUN_14210ec90(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			FUN_14210ec90(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_1421ccd10>;
}
}   // namespace f4m_1421ccd10

// @f4 0x1421ccd50
namespace f4m_1421ccd50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421ccd50(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_1421ccd50

// @f4 0x1421ccdb0
namespace f4m_1421ccdb0 {
struct Manager_1421c5040;
struct Object_1421ccdb0;
struct Object2_1421ccdb0;
struct Object3_1421ccdb0;
struct Object4_1421ccdb0;
struct Object5_1421ccdb0;

struct Object_1421ccdb0
{
    void* m0; 
    void* m8; 
};

struct Object2_1421ccdb0
{
    unsigned char m0; 
    uint8_t pad1[0x7];
    void* m8; 
};

struct Object3_1421ccdb0
{
    int m0; 
};

struct Object4_1421ccdb0
{
    int m0; 
};

struct Object5_1421ccdb0
{
    virtual void unk0();
    virtual void unk8();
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
    virtual void unk60(Object4_1421ccdb0*);
};

extern Manager_1421c5040* DAT_146577eb0;

void* FUN_1421ccdb0(Object_1421ccdb0* apArg1, Object2_1421ccdb0* apArg2)
{
    void* value6 = apArg1->m0;
    void* value5 = apArg2->m8;
    if ((apArg2->m0 & 1) != 0)
    {
        Object3_1421ccdb0* sub = (Object3_1421ccdb0*)(((unsigned __int64)(*(void**)&apArg2->m0)) & 0xfffffffffffffffe);
        void* value2 = apArg1->m0;
        _InterlockedExchangeAdd((long*)&sub->m0, 1);
        value5 = 0;
        value6 = value2;
    }
    if ((((unsigned __int64)value6) & 1) != 0)
    {
        Object4_1421ccdb0* sub2 = (Object4_1421ccdb0*)(((unsigned __int64)value6) & 0xfffffffffffffffe);
        if (_InterlockedDecrement((long*)&sub2->m0) == 0)
        {
            (*reinterpret_cast<Object5_1421ccdb0**>(&DAT_146577eb0))->unk60(sub2);
        }
    }
    void* value8 = (*(void**)&apArg2->m0);
    apArg1->m8 = value5;
    apArg1->m0 = value8;
    return value8;
}
}   // namespace f4m_1421ccdb0

// @f4 0x1421ccf90
namespace f4m_1421ccf90 {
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

void* FUN_1421ccf90(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ccf90

// @f4 0x1421ccfd0
namespace f4m_1421ccfd0 {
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

void* FUN_1421ccfd0(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ccfd0
