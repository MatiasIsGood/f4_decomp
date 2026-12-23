// src/f4staging/f4blk_142130000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x14213f3f0
namespace f4m_14213f3f0 {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace Render
    {
        class LinearHeap
        {
        public:
            struct PageType
            {
                UByte* pStart;
                UByte* pEnd;
                UByte* pFree;
            };

            void ClearAndRelease();

            MemoryHeap* pHeap;
            UPInt Granularity;
            PageType* pPagePool;
            PageType* pLastPage;
            UPInt MaxPages;
        };
    }
}

// Frees every page (last first) and the page pool itself.
// src: PC_PDB_2019 0x14213f3f0
void Scaleform::Render::LinearHeap::ClearAndRelease()
{
    if (MaxPages)
    {
        PageType* page = pPagePool + MaxPages - 1;
        while (MaxPages--)
        {
            if (page->pStart)
                pHeap->Free(page->pStart);
            --page;
        }
        pHeap->Free(pPagePool);
    }
    pPagePool = pLastPage = 0;
    MaxPages = 0;
}
}   // namespace f4m_14213f3f0

// @f4 0x14213f4b0
namespace f4m_14213f4b0 {
// src: PC_PDB_2019 0x14213f4b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // src: PDB 1.10.155 (AllocInHeap)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t align) { return heap->Alloc(size, align); }
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class EntryPage;
            class EntryData;

            // src: PDB 1.10.155 (base, members, Clone)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                static SnapshotPage* Clone(MemoryHeap* pheap, SnapshotPage* psource);

                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            SnapshotPage* SnapshotPage::Clone(MemoryHeap* pheap, SnapshotPage* psource)
            {
                SnapshotPage* page = static_cast<SnapshotPage*>(Memory::AllocInHeap(pheap, sizeof(SnapshotPage), 16));
                if (!page)
                {
                    return 0;
                }

                // a copy of the source's entries, linked to it as its newer page
                page->pNext = page->pPrev = 0;
                page->pEntryPage = psource->pEntryPage;
                page->pOlderSnapshotPage = psource;
                page->pNewerSnapshotPage = 0;
                memcpy(page->pData, psource->pData, sizeof(page->pData));

                psource->pNewerSnapshotPage = page;
                return page;
            }
        }
    }
}
}   // namespace f4m_14213f4b0

// @f4 0x14213f5c0
namespace f4m_14213f5c0 {
void FUN_14213f5c0(uint64_t argument1,int64_t argument2)
{
  *(uint64_t *)(*(int64_t *)(argument2 + 0xa0) + 8) = *(uint64_t *)(argument2 + 0xa8);
  **(uint64_t **)(argument2 + 0xa8) = *(uint64_t *)(argument2 + 0xa0);
  *(uint64_t *)(argument2 + 0xa0) = 0xffffffffffffffff;
  *(uint64_t *)(argument2 + 0xa8) = 0xffffffffffffffff;
  *(uint64_t *)(argument2 + 0x88) = 0;
  *(uint8_t *)(argument2 + 0x91) = 0;
  return;
}
}   // namespace f4m_14213f5c0

// @f4 0x14213f610
namespace f4m_14213f610 {
void FUN_14213f610(int64_t argument1)
{
  int64_t value1;

  for (value1 = *(int64_t *)(argument1 + 0x10); value1 != argument1 + 8; value1 = *(int64_t *)(value1 + 8)
      ) {
    *(uint8_t *)(*(int64_t *)(value1 + 0x10) + 0x91) = 0;
  }
  return;
}
}   // namespace f4m_14213f610

// @f4 0x14213f640
namespace f4m_14213f640 {
// Empty stub: returns immediately without touching any state.
void FUN_14213f640() {
}
}   // namespace f4m_14213f640

// @f4 0x14213f650
namespace f4m_14213f650 {
// Empty stub: returns immediately without touching any state.
void FUN_14213f650() {
}
}   // namespace f4m_14213f650

// @f4 0x14213f660
namespace f4m_14213f660 {
// Empty stub: returns immediately without touching any state.
void FUN_14213f660() {
}
}   // namespace f4m_14213f660

// @f4 0x14213f670
namespace f4m_14213f670 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Snapshot
{
    uint8_t unknown000[0x88];
    uint8_t unknown088;
};

struct Context
{
    uint8_t unknown000[0xc8];
    Snapshot* pSnapshots[4];
};

void FUN_14213f670(Context* context)
{
    Snapshot* snapshot = context->pSnapshots[0];
    if (snapshot != nullptr)
    {
        snapshot->unknown088 = 1;
    }
}
}   // namespace f4m_14213f670

// @f4 0x14213f690
namespace f4m_14213f690 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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

void FUN_14213f690(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->m18 = apArg1->m18;
    }
    if (apArg1->m18 != 0)
    {
        apArg1->m18->m20 = apArg1->m20;
    }
    DAT_146577eb0->vf12(apArg1);
}
}   // namespace f4m_14213f690

// @f4 0x14213f6d0
namespace f4m_14213f6d0 {
namespace Scaleform { namespace Render {
class ContextImpl {
public:
    struct EntryChange { void* pNode; EntryChange* pNext; };
    class Snapshot {
    public:
        void FreeChangeItem(EntryChange* pnode);
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        EntryChange* pFreeChangeItems;   // 38
    };
};
}}

// src: PC_PDB_2019 0x14213f6d0
void Scaleform::Render::ContextImpl::Snapshot::FreeChangeItem(EntryChange* pnode) {
    pnode->pNode = 0;
    pnode->pNext = pFreeChangeItems;
    pFreeChangeItems = pnode;
}
}   // namespace f4m_14213f6d0

// @f4 0x14213f6f0
namespace f4m_14213f6f0 {
struct HeapRegion_14213f6f0;

struct HeapPageLookup_14213f6f0 {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapRegion_14213f6f0 {
    uint8_t unk00[0x10];
    uint32_t count;                    
    uint8_t unk14[0xc];
    HeapPageLookup_14213f6f0* lookup;  
};

struct ListNode_14213f6f0 {
    ListNode_14213f6f0* next;          
    ListNode_14213f6f0* prev;          
};

struct ListOwner_14213f6f0 {
    uint8_t unk00[0x20];
    ListNode_14213f6f0 head;           
};

void FUN_14213f760(ListOwner_14213f6f0* owner, HeapRegion_14213f6f0* region);

void FUN_14213f6f0(ListOwner_14213f6f0* owner, ListNode_14213f6f0* node)
{
    ListNode_14213f6f0* previous = owner->head.prev;
    ListNode_14213f6f0* head = &owner->head;
    node->next = head;
    node->prev = previous;
    head->prev->next = node;
    head->prev = node;

    uintptr_t address = (uintptr_t)node;
    HeapRegion_14213f6f0* region = (HeapRegion_14213f6f0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    region->lookup->slots[(uint32_t)index] = 0;

    if (--region->count == 0)
        FUN_14213f760(owner, region);
}
}   // namespace f4m_14213f6f0

// @f4 0x14213f900
namespace f4m_14213f900 {
struct Header
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Block
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* FUN_14213f900(void* address)
{
    Header* header = (Header*)((uintptr_t)address & 0xfffffffffffff000);
    return ((Block*)header->unknown018)->unknown010;
}
}   // namespace f4m_14213f900

// @f4 0x14213f910
namespace f4m_14213f910 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class EntryData;

class EntryPage
{
    uint8_t unknown000[0x20];
public:
    EntryData** unknown020;
};

class EntryRef
{
public:
    EntryPage* pPage;
    unsigned int Index;

    EntryData*& FUN_14213f910() const;
};

}
}
}

Scaleform::Render::ContextImpl::EntryData*& Scaleform::Render::ContextImpl::EntryRef::FUN_14213f910() const
{
    EntryPage* page = pPage;
    uint64_t index = static_cast<uint64_t>(Index);
    return page->unknown020[index + 5];
}
}   // namespace f4m_14213f910

// @f4 0x14213f930
namespace f4m_14213f930 {
struct Obj_14213f930
{
    char pad[8];
    int f;
};

int FUN_14213f930(Obj_14213f930* p)
{
    return p->f;
}
}   // namespace f4m_14213f930

// @f4 0x14213f940
namespace f4m_14213f940 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* FUN_14213f940(Object* apArg1)
{
    return apArg1->m0->m28;
}
}   // namespace f4m_14213f940

// @f4 0x14213f950
namespace f4m_14213f950 {
struct A_14213f950 { char pad[40]; int f; };
A_14213f950* FUN_14213f950(int* p) { return (A_14213f950*)((char*)p - 40); }
}   // namespace f4m_14213f950

// @f4 0x14213f960
namespace f4m_14213f960 {
struct Obj_14213f960
{
    void* f;
    void* FUN_14213f960();
};

void* Obj_14213f960::FUN_14213f960()
{
    return f;
}
}   // namespace f4m_14213f960

// @f4 0x14213f970
namespace f4m_14213f970 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f970();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f970()
{
    return form;
}
}   // namespace f4m_14213f970

// @f4 0x14213f980
namespace f4m_14213f980 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f980();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f980()
{
    return form;
}
}   // namespace f4m_14213f980

// @f4 0x14213f990
namespace f4m_14213f990 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f990();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f990()
{
    return form;
}
}   // namespace f4m_14213f990

// @f4 0x14213f9a0
namespace f4m_14213f9a0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f9a0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f9a0()
{
    return form;
}
}   // namespace f4m_14213f9a0

// @f4 0x14213f9b0
namespace f4m_14213f9b0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f9b0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f9b0()
{
    return form;
}
}   // namespace f4m_14213f9b0

// @f4 0x14213f9c0
namespace f4m_14213f9c0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f9c0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f9c0()
{
    return form;
}
}   // namespace f4m_14213f9c0

// @f4 0x14213f9d0
namespace f4m_14213f9d0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f9d0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f9d0()
{
    return form;
}
}   // namespace f4m_14213f9d0

// @f4 0x14213f9e0
namespace f4m_14213f9e0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213f9e0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213f9e0()
{
    return form;
}
}   // namespace f4m_14213f9e0

// @f4 0x14213f9f0
namespace f4m_14213f9f0 {
// src: PC_PDB_2019 0x14213f9f0

namespace Scaleform {
namespace Render {
namespace ContextImpl {

struct Entry {
    Entry* pPrev;        // +0x00 (union with pChange)
    Entry* pNext;        // +0x08 (union with RefCount)
    void* pNative;       // +0x10
    void* pRenderer;     // +0x18
    Entry* pParent;      // +0x20
    struct PropagateNode {
        void* unk00;
        void* unk08;
    } PNode;             // +0x28
};

struct EntryListAccessor {
};

} // namespace ContextImpl

class List2 {
public:
    ContextImpl::Entry Root;   // +0x00

    ContextImpl::Entry* GetLast();
};

ContextImpl::Entry* List2::GetLast()
{
    return Root.pPrev;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14213f9f0

// @f4 0x14213fa00
namespace f4m_14213fa00 {
struct Obj_14213fa00
{
    char pad[8];
    int f;
};

int FUN_14213fa00(Obj_14213fa00* p)
{
    return p->f;
}
}   // namespace f4m_14213fa00

// @f4 0x14213fa10
namespace f4m_14213fa10 {
// src: PC_PDB_2019 0x14213fa10

namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{
class EntryChange
{
public:
    void* pNode;
    unsigned int ChangeBits;
    unsigned int m_padding;
};

class Entry;
}

template <typename T, int PageSize>
class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];

        T& GetItem(unsigned int index) { return Items[index]; }
    };
};
}
}

template class Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>;
}   // namespace f4m_14213fa10

// @f4 0x14213fa20
namespace f4m_14213fa20 {
struct Obj_14213fa20
{
    void* f;
    void* FUN_14213fa20();
};

void* Obj_14213fa20::FUN_14213fa20()
{
    return f;
}
}   // namespace f4m_14213fa20

// @f4 0x14213fa30
namespace f4m_14213fa30 {
struct Obj_14213fa30
{
    void* f;
    void* FUN_14213fa30();
};

void* Obj_14213fa30::FUN_14213fa30()
{
    return f;
}
}   // namespace f4m_14213fa30

// @f4 0x14213fa40
namespace f4m_14213fa40 {
struct UnkObject_14213fa40 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t FUN_14213fa40(UnkObject_14213fa40* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}
}   // namespace f4m_14213fa40

// @f4 0x14213fa50
namespace f4m_14213fa50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213fa50();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213fa50()
{
    return form;
}
}   // namespace f4m_14213fa50

// @f4 0x14213fa60
namespace f4m_14213fa60 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213fa60();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213fa60()
{
    return form;
}
}   // namespace f4m_14213fa60

// @f4 0x14213fa70
namespace f4m_14213fa70 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213fa70();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213fa70()
{
    return form;
}
}   // namespace f4m_14213fa70

// @f4 0x14213fa80
namespace f4m_14213fa80 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213fa80();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213fa80()
{
    return form;
}
}   // namespace f4m_14213fa80

// @f4 0x14213fa90
namespace f4m_14213fa90 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14213fa90();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14213fa90()
{
    return form;
}
}   // namespace f4m_14213fa90

// @f4 0x14213faa0
namespace f4m_14213faa0 {
struct Obj_14213faa0
{
    void* f;
};

void* FUN_14213faa0(Obj_14213faa0* p)
{
    return p->f;
}
}   // namespace f4m_14213faa0

// @f4 0x14213fab0
namespace f4m_14213fab0 {
struct Obj_14213fab0
{
    void* f;
};

void* FUN_14213fab0(Obj_14213fab0* p)
{
    return p->f;
}
}   // namespace f4m_14213fab0

// @f4 0x14213fac0
namespace f4m_14213fac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class TreeCacheNode;

class ContextImpl
{
public:
    class Entry
    {
    public:
        TreeCacheNode* GetRenderDataClean(void) const;
    };
};

}

}

Scaleform::Render::TreeCacheNode* FUN_14213fac0(const Scaleform::Render::ContextImpl::Entry* object)
{
    struct EntryData
    {
        uint8_t unknown000[0x18];
        Scaleform::Render::TreeCacheNode* renderDataClean;
    };
    const EntryData* data = (const EntryData*)object;
    return data->renderDataClean != (Scaleform::Render::TreeCacheNode*)0xbad ? data->renderDataClean : nullptr;
}
}   // namespace f4m_14213fac0

// @f4 0x14213fad0
namespace f4m_14213fad0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
};


void* FUN_14213fad0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m0->m28 == 1)
        {
            return apArg1->m0->m30;
        }
    }
    return 0;
}
}   // namespace f4m_14213fad0

// @f4 0x14213faf0
namespace f4m_14213faf0 {
struct Obj_14213faf0
{
    char pad[8];
    int f;
    int FUN_14213faf0();
};

int Obj_14213faf0::FUN_14213faf0()
{
    return f;
}
}   // namespace f4m_14213faf0

// @f4 0x14213fb00
namespace f4m_14213fb00 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* FUN_14213fb00(Object* apArg1)
{
    return apArg1->m0->m18;
}
}   // namespace f4m_14213fb00

// @f4 0x14213fb10
namespace f4m_14213fb10 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_14213fb10(Object* apArg1)
{
    return apArg1->m0->m20;
}
}   // namespace f4m_14213fb10

// @f4 0x14213fb20
namespace f4m_14213fb20 {
struct Item_14213fb20
{
    uint64_t unk00;
    uint32_t value;
};

struct ListNode_14213fb20
{
    void* unk00;
    ListNode_14213fb20* next;
};

struct SubObject_14213fb20
{
    uint8_t unk00[0x28];
    Item_14213fb20* item;
    uint8_t unk30[0x20];
    ListNode_14213fb20 list;
};

struct Owner_14213fb20
{
    uint8_t unk00[0x93];
    volatile uint8_t flag;
    uint8_t unk94[0x34];
    SubObject_14213fb20* sub;
};

__forceinline bool Cond_1(Item_14213fb20*& item)
{
    return item != 0 && item->value != 0;
}

bool FUN_14213fb20(Owner_14213fb20* owner)
{
    SubObject_14213fb20* sub = owner->sub;

    Item_14213fb20* item = sub->item;
    if (Cond_1(item))
        goto isTrue;

    ListNode_14213fb20* node = &sub->list;
    if (node->next != node)
        goto isTrue;

    if (owner->flag == 0)
        return false;

isTrue:
    return true;
}
}   // namespace f4m_14213fb20

// @f4 0x14213fb50
namespace f4m_14213fb50 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
};

void FUN_14213fb50(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = (void*)1;
    apArg1->m10 = apArg2;
    (&apArg1->m18)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m0 = apArg3;
    apArg1->m30 = 0;
    apArg1->m28 = 0;
}
}   // namespace f4m_14213fb50

// @f4 0x14213fb80
namespace f4m_14213fb80 {
// src: PC_PDB_2019 0x14213fb80
// Scaleform::Render::ContextImpl::EntryRef::IsDestroyed

namespace Scaleform { namespace Render {

class EntryPage;

class ContextImpl
{
public:
    class EntryRef
    {
    public:
        bool IsDestroyed() const;

    private:
        EntryPage* pPage;       // 0x00
        unsigned int Index;     // 0x08
    };
};

// One eight-byte entry of a page's table; the destroyed bit is the low bit.
struct EntryInfo
{
    unsigned char m_isDestroyed : 1;
    unsigned char m_reserved : 7;
    unsigned char m_payload[7];
};

// The table itself starts with a 0x28-byte header, then the entries.
struct EntryTable
{
    unsigned char m_header[0x28];
    EntryInfo m_entries[1];
};

class EntryPage
{
public:
    unsigned char m_state[0x20];        // 0x00
    EntryTable* m_table;                // 0x20
};

} } // namespace Scaleform::Render

bool Scaleform::Render::ContextImpl::EntryRef::IsDestroyed() const
{
    return pPage->m_table->m_entries[Index].m_isDestroyed;
}
}   // namespace f4m_14213fb80

// @f4 0x14213fba0
namespace f4m_14213fba0 {
namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{

class EntryData;
struct EntryPage;

template <class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

enum
{
    PageEntryCount = 72
};

// SnapshotPage holds a table of EntryData pointers for its associated
// EntryPage; the low bit of a slot marks the entry as destroyed.
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const;
};

// src: PC_PDB_2019 0x14213fba0
bool SnapshotPage::IsDestroyed(unsigned index) const
{
    return *((uintptr_t*)(void*)&pData[index]) & 1;
}

}
}
}
}   // namespace f4m_14213fba0

// @f4 0x14213fbb0
namespace f4m_14213fbb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_14213fbb0(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14213fbb0

// @f4 0x14213fbc0
namespace f4m_14213fbc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_14213fbc0(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14213fbc0

// @f4 0x14213fbd0
namespace f4m_14213fbd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct NodeOwner;

struct HandleData
{
    uint8_t unknown000[0x10];
};

struct ListNodeHandleData
{
    ListNodeHandleData* next;
    NodeOwner* prev;
    HandleData value;
};

struct List
{
    ListNodeHandleData root;
};

struct ListPrefix
{
    uint8_t unknown000[0x10];
};

struct NodeOwner : ListPrefix, List
{
};

bool FUN_14213fbd0(const List* list)
{
    const NodeOwner* owner = static_cast<const NodeOwner*>(list);
    return list->root.prev == owner;
}
}   // namespace f4m_14213fbd0

// @f4 0x14213fbf0
namespace f4m_14213fbf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_14213fbf0(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14213fbf0

// @f4 0x14213fc00
namespace f4m_14213fc00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool FUN_14213fc00(Object* apArg1)
{
    return ((void*)apArg1->m8 == (void*)apArg1);
}
}   // namespace f4m_14213fc00

// @f4 0x14213fc10
namespace f4m_14213fc10 {
// FUN_14213fc10: 21 bytes.
// A node of an intrusive list keeps a back pointer to the owner record that sits immediately before it in
// memory; the check answers whether that back pointer is the owner, which is null for the list head. The
// comparison itself is unconditional, as the original is.

// The owner record an intrusive node hangs off.
struct Owner
{
    char m_kFields[0x08];
};

struct Node
{
    char m_kHead[0x08];  // +0x00
    void* m_pBack;       // +0x08
};

bool FUN_14213fc10(Node* apNode)
{
    void* const pOwner = (apNode != 0) ? (void*)((Owner*)apNode - 1) : 0;

    return apNode->m_pBack == pOwner;
}
}   // namespace f4m_14213fc10

// @f4 0x14213fc30
namespace f4m_14213fc30 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Page
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

struct PagedItemBuffer
{
    Page* pPages;
    Page* pLast;
};

bool FUN_14213fc30(const PagedItemBuffer* object)
{
    Page* pPages = object->pPages;
    if (pPages == nullptr || pPages->unknown008 == 0)
        return true;
    return false;
}
}   // namespace f4m_14213fc30

// @f4 0x14213fc50
namespace f4m_14213fc50 {
// One flag of the object state word at 0x08: this accessor reads only the
// highest bit of the word.
class FlaggedObject
{
public:
    void* pUnknown;               // 0x00
    unsigned int Settings : 31;   // 0x08
    unsigned int HighBit : 1;     // bit 31 of the word at 0x08
};

// src: unknown (this address has no name in the shared symbol map)
bool FUN_14213fc50(FlaggedObject* pObject)
{
    return pObject->HighBit;
}
}   // namespace f4m_14213fc50

// @f4 0x14213fc60
namespace f4m_14213fc60 {
// src: PC_PDB_2019 0x14213fc60
// Scaleform::List2<Scaleform::Render::ContextImpl::Entry,
//                  Scaleform::Render::ContextImpl::EntryListAccessor>::IsNull
// The list object is its own sentinel node, so "null" means "the list itself".

namespace Scaleform
{
namespace Render
{

class ContextImpl
{
public:
	// One node of an entry list.
	class Entry
	{
	public:
		char m_links[56];
	};

	// Intrusive list accessors for the entry links.
	struct EntryListAccessor
	{
	};
};

}   // namespace Render
}   // namespace Scaleform

namespace Scaleform
{

template <class T, class Accessor>
class List2 : public T
{
public:
	bool IsNull(const T* p) const;
};

template <class T, class Accessor>
bool List2<T, Accessor>::IsNull(const T* p) const
{
	return p == this;
}

}   // namespace Scaleform

template class Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>;
}   // namespace f4m_14213fc60

// @f4 0x14213fc70
namespace f4m_14213fc70 {
// src: PC_PDB_2019 0x14213fc70
//
// Scaleform::List::IsNull: a node pointer names the list's root when it points
// at the list header itself, which is where the root node sits.

namespace Scaleform
{
// One link of a list: the node before it and the node after it.
template <class T>
class ListNode
{
public:
	ListNode<T>* pNext;   // +0
	ListNode<T>* pPrev;   // +8
};

namespace Render
{
namespace ContextImpl
{
struct EntryPageBase
{
};

struct EntryPage : EntryPageBase
{
};
}
}

// The intrusive list: the root node comes first.
template <class T, class U>
class List
{
public:
	bool IsNull(const T* p) const
	{
		return p == (const T*)&Root;
	}

	ListNode<U> Root;   // +0
};

// The unit instantiates the list for the render context's pages.
template class List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>;
}
}   // namespace f4m_14213fc70

// @f4 0x14213fc80
namespace f4m_14213fc80 {
// src: PC_PDB_2019 0x14213fc80

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase;
            struct EntryPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool FUN_14213fc80(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::FUN_14213fc80(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase : public Scaleform::ListNode<EntryPageBase>
            {
            };

            struct EntryPage : public EntryPageBase
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::EntryPage,
                              Scaleform::Render::ContextImpl::EntryPageBase>::FUN_14213fc80(
    const Scaleform::Render::ContextImpl::EntryPage* p) const;
}   // namespace f4m_14213fc80

// @f4 0x14213fc90
namespace f4m_14213fc90 {
struct ContextCaptureNotify;

bool FUN_14213fc90(void* pThis, const ContextCaptureNotify* p)
{
    return p == (pThis ? (const ContextCaptureNotify*)((const char*)pThis - 0x10) : 0);
}
}   // namespace f4m_14213fc90

// @f4 0x14213fcb0
namespace f4m_14213fcb0 {
// src: PC_PDB_2019 0x14213fcb0

namespace Scaleform {

template <class T>
class ListNode
{
public:
    ListNode* pPrev;
    ListNode* pNext;
    T*        pValue;
};

template <class T, class B>
class List
{
public:
    ListNode<B> Root;

    bool FUN_14213fcb0(const T* p) const;
};

namespace Render {
namespace ContextImpl {

struct EntryPageBase
{
    char BaseData[56];
};

struct EntryPage : EntryPageBase
{
    char Entries[4032];
};

} // namespace ContextImpl
} // namespace Render

template <class T, class B>
bool List<T, B>::FUN_14213fcb0(const T* p) const
{
    return p == reinterpret_cast<const T*>(&Root);
}

template bool List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>::FUN_14213fcb0(
    const Render::ContextImpl::EntryPage* p) const;

} // namespace Scaleform
}   // namespace f4m_14213fcb0

// @f4 0x14213fcc0
namespace f4m_14213fcc0 {
// src: PC_PDB_2019 0x14213fcc0

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsNull(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::IsNull(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage : public Scaleform::ListNode<SnapshotPage>
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage,
                              Scaleform::Render::ContextImpl::SnapshotPage>::IsNull(
    const Scaleform::Render::ContextImpl::SnapshotPage* p) const;
}   // namespace f4m_14213fcc0

// @f4 0x14213fcd0
namespace f4m_14213fcd0 {
// src: PC_PDB_2019 0x14213fcd0

struct MovieDefRootNode
{
    void* m_pValue; // 0x00
};

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool FUN_14213fcd0(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::FUN_14213fcd0(MovieDefRootNode const* pNode) const
{
    return pNode == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace f4m_14213fcd0

// @f4 0x14213fcf0
namespace f4m_14213fcf0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).
// src: PC_PDB_2019 0x14213fcf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
typedef void* ThreadId;
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TreeCacheNode;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class Context;
class RenderNotify;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
public:
    Lock     LockObject;
};
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
class Context
{
public:
    bool    IsShutdownComplete() const;
private:
    Lock*    getLock() const { return &pCaptureLock->LockObject; }
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    bool   DIChangesRequired;
    volatile bool   ShutdownRequested;
};
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
bool Context::IsShutdownComplete() const
{
    Lock::Locker scopeLock(getLock());
    return ShutdownRequested && (pRenderer == 0);
}
}}}
}   // namespace f4m_14213fcf0

// @f4 0x14213fd50
namespace f4m_14213fd50 {
// src: PC_PDB_2019 0x14213fd50
namespace Scaleform { namespace Render {

namespace ContextImpl { class Entry { public: struct PropagateNode { void* pPrev; void* pNext; }; }; }

template <class T> class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int index, T* pnext, T val);
private:
    bool grow(unsigned int size);
public:
    T* pData;
    unsigned int Size;
    unsigned int Reserved;
};

template <class T>
void DepthUpdateArrayPOD<T>::Link(unsigned int index, T* pnext, T val)
{
    if (index >= Reserved && !grow(index + 1))
        return;
    *pnext = pData[index];
    pData[index] = val;
    if (Size < index + 1)
        Size = index + 1;
}

template void DepthUpdateArrayPOD<ContextImpl::Entry::PropagateNode*>::Link(unsigned int, ContextImpl::Entry::PropagateNode**, ContextImpl::Entry::PropagateNode*);

} }
}   // namespace f4m_14213fd50

// @f4 0x14213fdd0
namespace f4m_14213fdd0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Snapshot::Merge
// src: PC_PDB_2019 0x14213fdd0

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return (T*)Root.pNext; }
    T* GetNext(const T* p) const { return (T*)p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    T* GetLast() const { return (T*)Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = (T*)&Root; }
    void PushListToFront(List<T, B>& src)
    {
        if (!src.IsEmpty())
        {
            T* pfirst = src.GetFirst();
            T* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = (T*)&Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }
};

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(unsigned __int64 size, void* info);
};

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void* v0c();
    virtual void* v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, void* info);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class EntryData;
struct SnapshotPage;
struct EntryPage;
class Snapshot;
class RenderNotify;

}}}

extern Scaleform::GlobalHeap* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace ContextImpl {

class EntryData {
public:
    virtual ~EntryData();
    virtual void ConstructCopy();
    virtual void CopyTo(void* pdest) const;
    virtual void ReleaseNodes() const;
    virtual void Destroy();
};

class EntryChange;

class Entry {
public:
    union { Entry* pPrev; EntryChange* pChange; };
    union { Entry* pNext; UPInt RefCount; };
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

struct List2 {
    Entry Root;
    bool IsEmpty() const { return Root.pNext == &Root; }
    Entry* GetFirst() const { return Root.pNext; }
    Entry* GetLast() const { return Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = &Root; }
    void PushListToFront(List2& src)
    {
        if (!src.IsEmpty())
        {
            Entry* pfirst = src.GetFirst();
            Entry* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = &Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
};

enum { Change_Context_NewNode = 0x80000000 };

class EntryChange {
public:
    Entry* pNode;
    union {
        unsigned ChangeBits;
        EntryChange* pNextFreeNode;
    };
    bool IsNewNode() const { return (ChangeBits & Change_Context_NewNode) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const { return *((UPInt*)(void*)&pData[index]) & 1; }
    void SetData_KeepDestroyedBit(unsigned index, EntryData* arg)
    { pData[index] = (EntryData*)(((UPInt)arg & ~(UPInt)1) | (((UPInt)pData[index]) & 1)); }
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[PageEntryCount];
};

class EntryRef {
    EntryPage* pPage;
    unsigned Index;
public:
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryPage* GetEntryPage() const { return pPage; }
    unsigned GetIndex() const { return Index; }
    SnapshotPage* GetSnapshotPage() const { return pPage->pSnapshotPage; }
    EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    EntryData* GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
    void SetData_KeepDestroyedBit(EntryData* arg) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, arg); }
    bool IsDestroyed() const { return pPage->pSnapshotPage->IsDestroyed(Index); }
};

template<class C, int ItemsPerPage> class PagedItemBuffer {
public:
    struct Page {
        Page* pNext;
        unsigned Count;
        C Items[ItemsPerPage];
        Page* GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        C& GetItem(unsigned index) { return Items[index]; }
    };
private:
    Page* pPages;
    Page* pLast;

    void ensureCountAvailable(unsigned count)
    {
        if (!pLast)
        {
            pLast = pPages = (Page*)DAT_146577eb0->AllocAutoHeap(this, sizeof(Page), 0);
            pLast->pNext = 0;
            pLast->Count = 0;
        }
        else if ((pLast->Count + count) > ItemsPerPage)
        {
            Page* plast = pLast;
            pLast = (Page*)DAT_146577eb0->AllocAutoHeap(this, sizeof(Page), 0);
            plast->pNext = pLast;
            pLast->pNext = 0;
            pLast->Count = 0;
        }
    }
public:
    Page* GetFirstPage() const { return pPages; }
    C* AddItem()
    {
        ensureCountAvailable(1);
        C* pitem = &pLast->Items[pLast->Count];
        pLast->Count++;
        return pitem;
    }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class HeapNode : public ListNode<HeapNode> {};

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    EntryChange* pFreeChangeNodes;
    List<Entry> PropagateEntrys;
    List2 DestroyedNodes;
    bool ForceUpdateImagesFlag;
    List<HeapNode> Heaps;

    EntryChange* AddChangeItem(Entry* pentry, unsigned changeBits);
    void Merge(Snapshot* pold);
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned changeBits)
{
    EntryChange* pnode;

    if (pFreeChangeNodes)
    {
        pnode = pFreeChangeNodes;
        pFreeChangeNodes = pFreeChangeNodes->pNextFreeNode;
    }
    else
    {
        pnode = Changes.AddItem();
    }

    pnode->pNode = pentry;
    pnode->ChangeBits = changeBits;
    return pnode;
}

void Snapshot::Merge(Snapshot* pold)
{
    ChangeBuffer::Page* poldPage = pold->Changes.GetFirstPage();
    while (poldPage)
    {
        unsigned iitem;
        for (iitem = 0; iitem < poldPage->GetSize(); iitem++)
        {
            EntryChange& change = poldPage->GetItem(iitem);
            if (!change.pNode)
                continue;

            EntryRef entryRef(change.pNode);
            SnapshotPage* poldSSPage = entryRef.GetSnapshotPage()->pOlderSnapshotPage;
            EntryData* oldEntryData = poldSSPage->pData[entryRef.GetIndex()];

            if (entryRef.GetData() != oldEntryData)
            {
                if (!change.IsNewNode())
                {
                    if (entryRef.GetCleanData() == oldEntryData)
                    {
                        oldEntryData->CopyTo(change.pNode->GetNative());
                        entryRef.SetData_KeepDestroyedBit(change.pNode->GetNative());
                    }
                    oldEntryData->Destroy();
                }

                if (change.pNode->GetChange() && !entryRef.IsDestroyed())
                {
                    change.pNode->GetChange()->ChangeBits |=
                        (change.ChangeBits & ~Change_Context_NewNode);
                }
            }
            else
            {
                AddChangeItem(change.pNode, change.ChangeBits);
            }
        }
        poldPage = poldPage->pNext;
    }

    if (pold->ForceUpdateImagesFlag)
        ForceUpdateImagesFlag = pold->ForceUpdateImagesFlag;

    DestroyedNodes.PushListToFront(pold->DestroyedNodes);
    Heaps.PushListToFront(pold->Heaps);
}

}}}
}   // namespace f4m_14213fdd0
