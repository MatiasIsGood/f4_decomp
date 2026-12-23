// src/f4staging/f4blk_1421e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421e0070
namespace f4m_1421e0070 {
// Render::TreeCacheContainer vftable
extern const void* const DAT_142ec9570[];
// Render::TreeCacheShape vftable
extern const void* const DAT_142ec99b0[];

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
        class TreeNode
        {
        };

        class TreeShape : public TreeNode
        {
        };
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
            TreeCacheContainer(TreeNode* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
                : TreeCacheNode(pnode, prenderer2D, flags),
                  Children((*reinterpret_cast<const void* const**>(this) = DAT_142ec9570, List<TreeCacheNode, TreeCacheNode>()))
            {
            }

            List<TreeCacheNode, TreeCacheNode> Children;
            BundleEntryRange CachedChildPattern;
        };

        // The game's TreeCacheShape vftable (DAT_142ec99b0) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) TreeCacheShape : public TreeCacheContainer
        {
        public:
            TreeCacheShape(TreeShape* pnode, Renderer2DImpl* prenderer2D, unsigned flags);
        };

        // src: PC_PDB_2019 0x1421e0070
        TreeCacheShape::TreeCacheShape(TreeShape* pnode, Renderer2DImpl* prenderer2D, unsigned flags)
            : TreeCacheContainer(pnode, prenderer2D, flags)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec99b0;
        }
    }
}
}   // namespace f4m_1421e0070

// @f4 0x1421e00d0
namespace f4m_1421e00d0 {
extern "C" void FUN_14235f4c0(void*, void*, void*, void*, unsigned int);
extern "C" char DAT_142ec9a20[];

struct TreeNode;
struct SortKey
{
    void* m_first;
};

struct Layer
{
    void* m_vptr;
    char m_pad[0xb0];
    void* m_b8;
    void* m_c0;
    char m_c8;
    char m_pad2[3];
    unsigned int m_cc;
};

// src: PC_PDB_2019 0x1421e00d0
Layer* FUN_1421e00d0(Layer* self, TreeNode* node, SortKey* key, unsigned int id,
                     void* arg5, unsigned int arg6)
{
    FUN_14235f4c0(self, node, key, arg5, arg6);
    self->m_vptr = &DAT_142ec9a20;
    self->m_b8 = 0;
    self->m_c0 = 0;
    self->m_c8 = (*(int*)((char*)key->m_first + 8) == 2);
    self->m_cc = id;
    return self;
}
}   // namespace f4m_1421e00d0

// @f4 0x1421e01c0
namespace f4m_1421e01c0 {
// src: PC_PDB_2019 0x1421e01c0
// Destroys a TreeCacheShape by unlinking and deleting all child TreeCacheNode objects.

extern uint64_t DAT_142ec99b0;
extern void FUN_14235f690(void* self);

namespace Scaleform
{
    namespace Render
    {
        class TreeCacheNode;

        struct TreeCacheNodeListNode
        {
            TreeCacheNode* pPrev;
            TreeCacheNode* pNext;
        };

        class TreeCacheNode : public TreeCacheNodeListNode
        {
        public:
            virtual ~TreeCacheNode();

            uint64_t pad18;
            uint64_t pad20;
            uint64_t pad28;
            TreeCacheNode* pParent;

            void RemoveNode()
            {
                pPrev->pNext = pNext;
                pNext->pPrev = pPrev;
                pNext = reinterpret_cast<TreeCacheNode*>(-1);
                pPrev = 0;
            }
        };

        struct TreeCacheNodeList
        {
            TreeCacheNodeListNode Root;

            bool IsEmpty() const
            {
                return Root.pNext == static_cast<const TreeCacheNode*>(&Root);
            }

            TreeCacheNode* GetFirst() const
            {
                return Root.pNext;
            }
        };

        struct TreeCacheShapeData
        {
            void* vtable;
            uint8_t pad08[0x68];
            TreeCacheNodeList Children;

            void FUN_1421e01c0();
        };

        void TreeCacheShapeData::FUN_1421e01c0()
        {
            vtable = &DAT_142ec99b0;
            while (!Children.IsEmpty())
            {
                TreeCacheNode* p = Children.GetFirst();
                p->RemoveNode();
                p->pParent = 0;
                delete p;
            }
            FUN_14235f690(this);
        }
    }
}
}   // namespace f4m_1421e01c0

// @f4 0x1421e0250
namespace f4m_1421e0250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    void* mb8; // +0xb8
    Object2* mc0; // +0xc0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ec9a20[];
void FUN_14235f710(void*);
void FUN_14236e970(void*);

void FUN_1421e0250(Object* apArg1)
{
    apArg1->m0 = DAT_142ec9a20;
    if (apArg1->mc0 != 0)
    {
        apArg1->mc0->vf2();
    }
    if (apArg1->mb8 != 0)
    {
        FUN_14236e970(apArg1->mb8);
    }
    FUN_14235f710(apArg1);
}
}   // namespace f4m_1421e0250

// @f4 0x1421e02a0
namespace f4m_1421e02a0 {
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

void FUN_1421e02a0(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x44;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_1421e02a0

// @f4 0x1421e02d0
namespace f4m_1421e02d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void* FUN_1421e02d0(Object* apArg1, void* apArg2)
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
}   // namespace f4m_1421e02d0

// @f4 0x1421e0310
namespace f4m_1421e0310 {
// src: PC_PDB_2019 0x1421e0310
namespace Scaleform
{
	class Unnamed_1421e0310;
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

	template class Ptr<Unnamed_1421e0310>;
}
}   // namespace f4m_1421e0310

// @f4 0x1421e0350
namespace f4m_1421e0350 {
namespace Scaleform {

namespace Render {

class MeshKey {
public:
    void Release();
};

} // namespace Render

template <class C>
class Ptr {
public:
    C* pObject;

    const Ptr<C>& operator=(C& src);
};

// src: PC_PDB_2019 0x1421e0350
template <class C>
const Ptr<C>& Ptr<C>::operator=(C& src) {
    if (pObject) {
        pObject->Release();
    }
    pObject = &src;
    return *this;
}

template const Ptr<Render::MeshKey>& Ptr<Render::MeshKey>::operator=(Render::MeshKey& src);

} // namespace Scaleform
}   // namespace f4m_1421e0350

// @f4 0x1421e0390
namespace f4m_1421e0390 {
struct RefCounted_1421e0390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t refCount;   
};

struct Holder_1421e0390
{
    RefCounted_1421e0390* target;   
};

void FUN_14236e970(RefCounted_1421e0390* object);

Holder_1421e0390* FUN_1421e0390(Holder_1421e0390* holder, RefCounted_1421e0390* value)
{
    if (value != 0)
        ++value->refCount;

    RefCounted_1421e0390* current = holder->target;
    if (current != 0)
        FUN_14236e970(current);

    holder->target = value;
    return holder;
}
}   // namespace f4m_1421e0390

// @f4 0x1421e03e0
namespace f4m_1421e03e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(void*);
};

struct Object3
{
    Object4* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};


void* FUN_1421e03e0(Object3* apArg1, Object* apArg2)
{
    apArg2->m0->vf1(apArg2->m8);
    apArg1->m0->vf2(apArg1->m8);
    apArg1->m0 = (Object4*)apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421e03e0

// @f4 0x1421e0500
namespace f4m_1421e0500 {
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

void* FUN_1421e0500(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e0500

// @f4 0x1421e0540
namespace f4m_1421e0540 {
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

void* FUN_1421e0540(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e0540

// @f4 0x1421e0580
namespace f4m_1421e0580 {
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
void FUN_1421e01c0(void*, int);

void* FUN_1421e0580(void* apArg1, int apArg2)
{
    FUN_1421e01c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e0580

// @f4 0x1421e05c0
namespace f4m_1421e05c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    void* mb8; // +0xb8
    Object2* mc0; // +0xc0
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
extern unsigned char DAT_142ec9a20[];
void FUN_14235f710(void*);
void FUN_14236e970(void*);

void* FUN_1421e05c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec9a20;
    if (apArg1->mc0 != 0)
    {
        apArg1->mc0->vf2(apArg2);
    }
    if (apArg1->mb8 != 0)
    {
        FUN_14236e970(apArg1->mb8);
    }
    FUN_14235f710(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421e05c0

// @f4 0x1421e0650
namespace f4m_1421e0650 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ecb0(void*);

void FUN_1421e0650(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ecb0(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1421e0650

// @f4 0x1421e0680
namespace f4m_1421e0680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14236e970(void*);

void FUN_1421e0680(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14236e970(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1421e0680

// @f4 0x1421e0f40
namespace f4m_1421e0f40 {
uint64_t FUN_1421e0f40(int64_t argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument1 + 0x20);
  if (value1 == 0) {
    value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x30) + 0x20);
  }
  return *(uint64_t *)
          ((*(uint64_t *)
             (*(int64_t *)((value1 & 0xfffffffffffff000) + 0x28) + 0x28 +
             ((int64_t)((value1 - (value1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) * 8)
           & 0xfffffffffffffffe) + 0x90);
}
}   // namespace f4m_1421e0f40

// @f4 0x1421e0fa0
namespace f4m_1421e0fa0 {
struct HeapPageLookup_1421e0fa0;

struct HeapRegion_1421e0fa0 {
    uint8_t unk00[0x28];
    HeapPageLookup_1421e0fa0* lookup;  
};

struct HeapPageLookup_1421e0fa0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1421e0fa0 {
    uint8_t unk00[0x98];
    float value;                       
};

struct Holder_1421e0fa0 {
    uint8_t unk00[0x20];
    void* block;                       
};

float FUN_1421e0fa0(Holder_1421e0fa0* holder)
{
    uintptr_t address = (uintptr_t)holder->block;
    HeapRegion_1421e0fa0* region = (HeapRegion_1421e0fa0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421e0fa0* owner = (HeapSlotOwner_1421e0fa0*)region->lookup->slots[(uint32_t)(index)];
    owner = (HeapSlotOwner_1421e0fa0*)((uintptr_t)owner & 0xfffffffffffffffeULL);
    return owner->value;
}
}   // namespace f4m_1421e0fa0

// @f4 0x1421e0ff0
namespace f4m_1421e0ff0 {
struct HeapPageLookup_1421e0ff0 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapRegion_1421e0ff0 {
    uint8_t unk00[0x20];
    void* block;                       
    HeapPageLookup_1421e0ff0* lookup;  
};

struct HeapSlotOwner_1421e0ff0 {
    uint8_t unk00[0x98];
    float value;                       
};

struct Object_1421e0ff0 {
    uint8_t unk00[0x20];
    void* block;                       
    uint8_t unk28[0x8];
    Object_1421e0ff0* parent;          
};

float FUN_1421e0ff0(Object_1421e0ff0* object)
{
    void* block = object->block;
    if (block == 0)
        block = object->parent->block;

    uintptr_t address = (uintptr_t)block;
    HeapRegion_1421e0ff0* region = (HeapRegion_1421e0ff0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1421e0ff0* owner = (HeapSlotOwner_1421e0ff0*)((uintptr_t)region->lookup->slots[(uint32_t)index] & 0xfffffffffffffffeULL);
    return owner->value;
}
}   // namespace f4m_1421e0ff0
