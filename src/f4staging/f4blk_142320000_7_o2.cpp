// src/f4staging/f4blk_142320000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <math.h>

// @f4 0x1423270f0
namespace f4m_1423270f0 {
class FUN_1423270f0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual bool Handle(void* value, void* extra, void* active); // 0x20
};

// Reasoned: forwards a value (with the extra at 0x10) to the target at 0x00 while active (0x08).
struct FUN_1423270f0_Owner
{
    bool FUN_1423270f0(void* value);

    FUN_1423270f0_Target* target; // 0x00
    void*                 active; // 0x08
    void*                 extra;  // 0x10
};

bool FUN_1423270f0_Owner::FUN_1423270f0(void* value)
{
    if (!active)
        return false;
    return target->Handle(value, extra, active);
}
}   // namespace f4m_1423270f0

// @f4 0x142327110
namespace f4m_142327110 {
// Always true (a trivial override).
bool FUN_142327110()
{
    return true;
}
}   // namespace f4m_142327110

// @f4 0x142327120
namespace f4m_142327120 {
extern "C" void FUN_142327430(void* self, void* a, uint64_t count);

struct Cls_142327120 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_142327120(Cls_142327120* self, void** value)
{
    FUN_142327430(self, self, self->size + 1);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *value;
        if (p != nullptr) {
            ++*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        }
        *slot = *value;
    }
}
}   // namespace f4m_142327120

// @f4 0x142327170
namespace f4m_142327170 {
extern "C" void FUN_142327430(void* self, void* a, uint64_t count);

struct Cls_142327120 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_142327170(Cls_142327120* self, void** value)
{
    FUN_142327430(self, self, self->size + 1);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *value;
        if (p != nullptr) {
            ++*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        }
        *slot = *value;
    }
}
}   // namespace f4m_142327170

// @f4 0x1423271e0
namespace f4m_1423271e0 {
// src: PC_PDB_2019 0x1423271e0

namespace Scaleform {
namespace Render {

class FenceImpl;
class RenderSync;

class Fence
{
public:
    union {
        FenceImpl* Data;
        RenderSync* RSContext;
    };
    unsigned short RefCount;
    unsigned char HasData;

    void Release();
};

class FenceImpl
{
public:
    RenderSync* RSContext;
    void* Parent;
    unsigned __int64 APIHandle;
    unsigned __int64 Id;
};

template<class T>
class ListAlloc
{
public:
    char pad[0x18];
    T* pFree;
    char pad2[8];

    void Free(T* p)
    {
        *(void**)p = pFree;
        pFree = p;
    }
};

class RenderSync
{
public:
    char pad1[0x40];
    void (*ReleaseFence)(FenceImpl* data, unsigned __int64 apiHandle); // 0x40
    ListAlloc<FenceImpl> FenceImplAlloc; // 0x48 (pFree at 0x60)
    ListAlloc<Fence>     FenceAlloc;     // 0x70 (pFree at 0x88)
};

void Fence::Release()
{
    if (--RefCount == 0)
    {
        if (HasData)
        {
            FenceImpl* data = Data;
            RenderSync* rs = data->RSContext;
            rs->ReleaseFence(data, data->APIHandle);

            rs->FenceImplAlloc.Free(Data);
            rs->FenceAlloc.Free(this);
        }
        else
        {
            RenderSync* rs = RSContext;
            rs->FenceAlloc.Free(this);
        }
    }
}

}
}
}   // namespace f4m_1423271e0

// @f4 0x142327250
namespace f4m_142327250 {
struct ListNode_142327250 {
    ListNode_142327250* prev;
    ListNode_142327250* next;
};

struct ListOwner_142327250 {
    uint8_t unk00[0x10];
    ListNode_142327250 sentinel;
    uint8_t unk20[0x18];
    ListNode_142327250* freeList;
    uint8_t unk40[0x60];
    int32_t count;
};

void FUN_1423267c0(ListNode_142327250* node);

void FUN_142327250(ListOwner_142327250* owner)
{
    ListNode_142327250* sentinel = &owner->sentinel;
    ListNode_142327250* node = owner->sentinel.next;

    while (node != sentinel)
    {
        ListNode_142327250* following = node->next;
        node->prev->next = node->next;
        node->next->prev = node->prev;

        node->prev = (ListNode_142327250*)(intptr_t)-1;
        node->next = (ListNode_142327250*)(intptr_t)-1;

        FUN_1423267c0(node);

        ListNode_142327250** freeSlot = &owner->freeList;
        node->prev = *freeSlot;
        *freeSlot = node;
        --owner->count;

        node = following;
    }
}
}   // namespace f4m_142327250

// @f4 0x142327310
namespace f4m_142327310 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class Fence;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142327310
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::Render::Fence>, AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2>, ArrayConstPolicy<128, 64, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::Render::Fence>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::Render::Fence>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::Render::Fence>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::Render::Fence>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::Render::Fence>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142327310

// @f4 0x1423273d0
namespace f4m_1423273d0 {
struct Object
{
    void** elements;
    uint64_t count;
};

void FUN_142327430(Object* object, Object* other, uint64_t count);

void FUN_1423273d0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_142327430(object, object, count);
    if (count > oldCount)
    {
        void** element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        for (; remaining != 0; --remaining)
        {
            if (element)
                *element = nullptr;
            ++element;
        }
    }
}
}   // namespace f4m_1423273d0

// @f4 0x142327430
namespace f4m_142327430 {
uint64_t FUN_142327310(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142326cd0(uint64_t, uint64_t);

void FUN_142327430(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg3 >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = FUN_142326cd0(value2 + (arg3 * 8), (value1 - arg3));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg3 >= (value4 >> 1))) {
            FUN_142327310(arg1, arg2, arg3);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg3 <= value2)) {
        const uint64_t callResult1 = FUN_142327310(arg1, arg2, ((arg3 >> 2) + arg3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return;
}
}   // namespace f4m_142327430

// @f4 0x1423274e0
namespace f4m_1423274e0 {
class FUN_1423274e0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual void Handle(void* value, void* extra, void* active); // 0x28
};

// Reasoned: forwards a value (with the extra at 0x10) to the target at 0x00 while active (0x08).
struct FUN_1423274e0_Owner
{
    void FUN_1423274e0(void* value);

    FUN_1423274e0_Target* target; // 0x00
    void*                 active; // 0x08
    void*                 extra;  // 0x10
};

void FUN_1423274e0_Owner::FUN_1423274e0(void* value)
{
    if (active)
        target->Handle(value, extra, active);
}
}   // namespace f4m_1423274e0

// @f4 0x142327500
namespace f4m_142327500 {
// A 16-byte slot handed out by the pool.
struct PoolSlot
{
    uint64_t value0;
    uint64_t value1;
};

// Recycled slots form a singly linked list through their first word.
struct PoolFreeSlot
{
    PoolFreeSlot* next;
    uint64_t unused;
};

// A chunk holds 127 slots followed by the link to the next chunk.
struct PoolChunk
{
    PoolSlot slots[127];
    PoolChunk* nextChunk;
};

// The global allocator's vtable: the allocation routine is slot 14 (0x70).
struct Allocator
{
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void unk3() = 0;
    virtual void unk4() = 0;
    virtual void unk5() = 0;
    virtual void unk6() = 0;
    virtual void unk7() = 0;
    virtual void unk8() = 0;
    virtual void unk9() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void* allocate(void* tag, uint32_t size, uint32_t* flags) = 0;
};

extern Allocator* DAT_146577eb0;

// A chunked, free-list backed pool of 16-byte slots.  src: reasoned name from the
// chunk size (0x7f8), the 127-slot fast path and the per-slot recycling list.
struct SlotPool
{
    PoolChunk* firstChunk;
    PoolChunk* currentChunk;
    uint32_t used;
    PoolFreeSlot* freeList;
    void* allocationTag;
};

// Hands out one 16-byte slot: recycle a freed one, bump the current chunk, or grow the chunk chain.
// src: reasoned name from the 0x7f8 chunk size, 127-slot fast path and per-slot free list.
void* AcquireSlot(SlotPool* self)
{
    PoolFreeSlot* recycled = self->freeList;
    if (recycled)
    {
        self->freeList = recycled->next;
        return recycled;
    }

    uint32_t used = self->used;
    if (used < 127)
        return &self->currentChunk->slots[self->used++];

    uint32_t flags = 2;
    PoolChunk* chunk = static_cast<PoolChunk*>(DAT_146577eb0->allocate(self->allocationTag, 0x7f8, &flags));
    chunk->nextChunk = 0;

    PoolChunk* previous = self->currentChunk;
    if (previous)
        previous->nextChunk = chunk;
    else
        self->firstChunk = chunk;

    self->currentChunk = chunk;
    self->used = 1;
    return chunk;
}
}   // namespace f4m_142327500

// @f4 0x1423275a0
namespace f4m_1423275a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    Object5* m8; // +0x8
    unsigned int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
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
    virtual void vf12();
    virtual void vf13();
    virtual Object4* vf14(void*, int, void*);
};

struct Object4
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object5
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

extern Object3* DAT_146577eb0;

void* FUN_1423275a0(Object* apArg1)
{
    int tmp;
    if (apArg1->m18 != 0)
    {
        void* value = apArg1->m18;
        apArg1->m18 = (Object2*)apArg1->m18->m0;
        return value;
    }
    if (apArg1->m10 < 0x7f)
    {
        void* value2 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m10) << 6);
        apArg1->m10 = apArg1->m10 + 1;
        return value2;
    }
    void* value4 = apArg1->m20;
    tmp = 2;
    Object4* result = (Object4*)(DAT_146577eb0->vf14(value4, 0x1fc8, &tmp));
    result->m1fc0 = 0;
    if (apArg1->m8 != 0)
    {
        apArg1->m8->m1fc0 = result;
        apArg1->m8 = (Object5*)result;
        (&apArg1->m10)[0] = 1;
        return result;
    }
    apArg1->m0 = result;
    apArg1->m8 = (Object5*)result;
    apArg1->m10 = 1;
    return result;
}
}   // namespace f4m_1423275a0

// @f4 0x142327640
namespace f4m_142327640 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (AllocInfo)
    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const AllocInfo* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info) throw();
    };

    // src: Scaleform SDK (Memory::pGlobalHeap)
    extern MemoryHeap* DAT_146577eb0;

    // src: Scaleform SDK (AllocatorLH_POD: allocates from the heap that owns the given address)
    template <class T, int StatId>
    struct AllocatorLH_POD
    {
        static void* Alloc(const void* pHeapAddr, UPInt size)
        {
            AllocInfo info(StatId);
            return DAT_146577eb0->AllocAutoHeap(pHeapAddr, size, &info);
        }
    };

    namespace Render
    {
        // src: Scaleform SDK (Render::FenceImpl); only its 32-byte size matters here
        class FenceImpl
        {
        public:
            void* RSContext;      // 00
            void* Parent;         // 08
            UPInt APIHandle;      // 10
            UPInt FenceID;        // 18
        };
    }

    // src: Scaleform SDK (ListAllocBase: a free list over pages of PageSize nodes)
    template <class T, int PageSize, class Allocator>
    class ListAllocBase
    {
    public:
        struct NodeType
        {
            NodeType* pNext;
        };

        struct PageType
        {
            T Nodes[PageSize];
            PageType* pNext;
        };

    private:
        T* allocate();

        PageType* FirstPage;          // 00
        PageType* LastPage;           // 08
        unsigned NumElementsInPage;   // 10
        NodeType* FirstEmptySlot;     // 18
        void* pHeapOrPtr;             // 20
    };

    // src: PC_PDB_2019 0x142327640
    // Takes a freed node if there is one, else the next node of the last page, else a new page.
    template <class T, int PageSize, class Allocator>
    T* ListAllocBase<T, PageSize, Allocator>::allocate()
    {
        if (FirstEmptySlot) {
            T* ret = (T*)FirstEmptySlot;
            FirstEmptySlot = FirstEmptySlot->pNext;
            return ret;
        }
        if (NumElementsInPage < PageSize)
            return &LastPage->Nodes[NumElementsInPage++];

        PageType* page = (PageType*)Allocator::Alloc(pHeapOrPtr, sizeof(PageType));
        page->pNext = 0;
        if (LastPage)
            LastPage->pNext = page;
        else
            FirstPage = page;
        LastPage = page;
        NumElementsInPage = 1;
        return page->Nodes;
    }

    template class ListAllocBase<Render::FenceImpl, 127, AllocatorLH_POD<Render::FenceImpl, 2> >;
}
}   // namespace f4m_142327640

// @f4 0x1423276e0
namespace f4m_1423276e0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423276e0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1423276e0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423276e0

// @f4 0x1423277a0
namespace f4m_1423277a0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423277a0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1423277a0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1423277a0

// @f4 0x142327810
namespace f4m_142327810 {
// The virtual function tables of the two filter classes; the shared symbols do not name them.
extern const void* const DAT_142ee01c8[];
extern const void* const DAT_142eeaf98[];

extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform {

// The root of the counted classes.  The count is volatile in the library's own declaration (SF_RefCount.h:70).
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

    RefCountImplCore() : RefCount(1) {}

    volatile int32_t RefCount;
};

namespace Render {

template <class T>
class Point {
public:
    T x;
    T y;

    Point() {}
    Point(T px, T py) : x(px), y(py) {}
    Point(const Point& p) { SetPoint(p.x, p.y); }
    Point& operator=(const Point& p) { x = p.x; y = p.y; return *this; }
    void SetPoint(T px, T py) { x = px; y = py; }
};

struct Color {
    uint32_t Raw;
    Color() {}
    Color(const Color& c) : Raw(c.Raw) {}
};

struct BlurFilterParams {
    uint32_t Mode;
    uint32_t Passes;
    float BlurX;
    float BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
};

class __declspec(novtable) FilterImpl : public RefCountImplCore {
public:
    FilterImpl(uint32_t type) : Type(type), Frozen(false) {}

    uint32_t Type;
    bool Frozen;
};

// Stands for BlurFilterImpl's own virtual function table, which the shared symbols do not name: sets it where
// the compiler would.
class __declspec(novtable) BlurFilterImplTable : public FilterImpl {
public:
    BlurFilterImplTable(uint32_t type) : FilterImpl(type)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ee01c8;
    }
};

class __declspec(novtable) BlurFilterImpl : public BlurFilterImplTable {
public:
    BlurFilterImpl(uint32_t type, const BlurFilterParams& params)
        : BlurFilterImplTable(type), Params(params), Distance(0.0f), Angle(0.0f) {}

    BlurFilterParams Params;
    float Distance;
    float Angle;
};

// Stands for BevelFilter's own virtual function table in the same way.
class __declspec(novtable) BevelFilterTable : public BlurFilterImpl {
public:
    BevelFilterTable(const BlurFilterParams& params) : BlurFilterImpl(3, params)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eeaf98;
    }
};

class __declspec(novtable) BevelFilter : public BevelFilterTable {
public:
    BevelFilter(const BlurFilterParams& params, float angle, float dist);
};

// src: PC_PDB_2019 0x142327810
BevelFilter::BevelFilter(const BlurFilterParams& params, float angle, float dist)
    : BevelFilterTable(params)
{
    Angle = angle;
    Distance = dist * 20.0f;
    Params.Offset = Point<float>(cosf(Angle) * Distance, sinf(Angle) * Distance);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142327810

// @f4 0x142327a50
namespace f4m_142327a50 {
struct ColorMatrixFilter;

struct ColorMatrixFilter
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    uint8_t pad1c[0xc];
    float m28; // +0x28
    uint8_t pad2c[0xc];
    float m38; // +0x38
    uint8_t pad3c[0xc];
    float m48; // +0x48
    uint8_t pad4c[0xc];
    float m58; // +0x58
};


extern __m128 DAT_143872850;
extern __m128 DAT_143872860;
extern __m128 DAT_143872870;
extern __m128 DAT_143872880;
extern __m128 DAT_143872890;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeafb8[];

ColorMatrixFilter* FUN_142327a50(ColorMatrixFilter* apThis)
{
    apThis->m10 = 8;
    apThis->m14 = 0;
    (&apThis->m0)[0] = DAT_142d274a0;
    apThis->m8 = 1;
    apThis->m0 = DAT_142eeafb8;
    _mm_storeu_ps(&apThis->m18, DAT_143872850);
    _mm_storeu_ps(&apThis->m28, DAT_143872860);
    _mm_storeu_ps(&apThis->m38, DAT_143872870);
    _mm_storeu_ps(&apThis->m48, DAT_143872880);
    _mm_storeu_ps(&apThis->m58, DAT_143872890);
    return apThis;
}
}   // namespace f4m_142327a50

// @f4 0x142327ac0
namespace f4m_142327ac0 {
// src: PC_PDB_2019 0x142327ac0

extern "C" char DAT_142d274a0[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char DAT_142eeaff8[]; // DisplacementMapFilter vftable

namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CHANNEL_BITS_0 = 0 }; }

namespace DisplacementMapFilterNS { enum DisplacementMode { DISPLACEMENT_MODE_0 = 0 }; }

class Color {
public:
    Color() : Value(0) {}
    Color(const Color& o) : Value(o.Value) {}
    unsigned int Value;
};

struct RefCountImplCore {
    void* vptr;                                    // 0x00
    volatile int RefCount;                         // 0x08
    int pad0C;                                     // 0x0c
};

template <class T> struct Ptr {
    T* p;
};

struct DisplacementMapFilter : RefCountImplCore {
    int Type;                                      // 0x10
    bool Frozen;                                   // 0x14
    // 0x15..0x17 padding
    Ptr<Image> DisplacementMap;                    // 0x18
    float MapPointX;                               // 0x20
    float MapPointY;                               // 0x24
    int ComponentX;                                // 0x28
    int ComponentY;                                // 0x2c
    int Mode;                                      // 0x30
    float ScaleX;                                  // 0x34
    float ScaleY;                                  // 0x38
    unsigned int ColorValue;                       // 0x3c

    DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                          DrawableImage::ChannelBits compx,
                          DrawableImage::ChannelBits compy,
                          DisplacementMapFilterNS::DisplacementMode mode,
                          float scaleX, float scaleY, Color color);
};

// src: PC_PDB_2019 0x142327ac0  (Scaleform::Render::DisplacementMapFilter::DisplacementMapFilter)
DisplacementMapFilter::DisplacementMapFilter(Image* mapBitmap, Point<float> mapPoint,
                                              DrawableImage::ChannelBits compx,
                                              DrawableImage::ChannelBits compy,
                                              DisplacementMapFilterNS::DisplacementMode mode,
                                              float scaleX, float scaleY, Color color)
{
    this->vptr = DAT_142d274a0;
    this->RefCount = 1;
    this->Type = 0xa;
    this->vptr = DAT_142eeaff8;
    this->Frozen = false;

    if (mapBitmap) {
        void** vt = *(void***)mapBitmap;
        ((void (__fastcall *)(void*))vt[1])(mapBitmap);
    }

    float py = mapPoint.Y;
    this->MapPointX = mapPoint.X;     // +0x20
    this->MapPointY = py;             // +0x24

    Image** pDisp = &this->DisplacementMap.p;
    *pDisp = mapBitmap;                          // +0x18
    this->ComponentY = (int)compy;              // +0x2c
    float* pSX = &this->ScaleX;
    float* pSY = &this->ScaleY;
    *pSX = scaleX;                              // +0x34
    *pSY = scaleY;                              // +0x38
    this->Mode = (int)mode;                     // +0x30
    this->ComponentX = (int)compx;              // +0x28
    this->ColorValue = color.Value;             // +0x3c
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142327ac0

// @f4 0x142327b70
namespace f4m_142327b70 {
// The reference-count core's vtable and this class's own vtable.  src: RTTI
extern "C" {
extern void* DAT_142d274a0;
extern void* DAT_142eeb020;
}

namespace Scaleform { namespace Render {

class Filter;

// A set of filters owned by one render node.  src: PC_PDB_2019 0x142327b70
class FilterSet {
public:
    void* volatile vtable;              // +0x00
    volatile int RefCount;              // +0x08
    int pad0c;                          // +0x0c
    void* FiltersData;                  // +0x10
    uint64_t FiltersSize;               // +0x18
    uint64_t FiltersCapacity;           // +0x20
    bool Frozen;                        // +0x28
    bool CacheAsBitmap;                 // +0x29
    void* pCacheAsBitmapFilter;         // +0x30

    FilterSet(Filter* filter);
    void AddFilter(Filter* filter);
};

// Installs the base vtable and count, then the final vtable, and clears every
// field before adding the first filter.  src: PC_PDB_2019 0x142327b70
FilterSet::FilterSet(Filter* filter)
{
    vtable = &DAT_142d274a0;
    RefCount = 1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    vtable = &DAT_142eeb020;
    FiltersData = 0;
    FiltersSize = 0;
    FiltersCapacity = 0;
    Frozen = false;
    CacheAsBitmap = false;
    pCacheAsBitmapFilter = 0;
    if (filter)
        AddFilter(filter);
}

} } // namespace Scaleform::Render
}   // namespace f4m_142327b70

// @f4 0x142327c40
namespace f4m_142327c40 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilterImpl vftable
extern const void* const DAT_142ee01c8[];
// Scaleform::Render::ShadowFilter vftable
extern const void* const DAT_142ee0208[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& o) { SetPoint(o.x, o.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) { Raw = c.Raw; }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class __declspec(novtable) BlurFilterImpl : public Filter
        {
        public:
            // DAT_142ee01c8 (BlurFilterImpl vftable) has no symbol-map name: it is stored by hand before Params is copied.
            BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params((*reinterpret_cast<const void* const**>(this) = DAT_142ee01c8, params))
            {
            }
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::ShadowFilter vftable (DAT_142ee0208) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7ShadowFilter.
        class __declspec(novtable) ShadowFilter : public BlurFilterImpl
        {
        public:
            ShadowFilter(const BlurFilterParams& params, float angle, float dist);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x142327c40
        ShadowFilter::ShadowFilter(const BlurFilterParams& params, float angle, float dist) : BlurFilterImpl(Filter_Shadow, params)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee0208;
            SetAngleDistance(angle, dist * 20.0f);
        }
    }
}
}   // namespace f4m_142327c40

// @f4 0x142327d20
namespace f4m_142327d20 {
void FUN_14210ec90(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142327d20(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ec90(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_142327d20

// @f4 0x142327d90
namespace f4m_142327d90 {
// Scaleform::Render::Filter; the array stores Ptr<Filter> elements. // src: PDB 1.10.155
struct Filter;

// Scaleform::Ptr<Scaleform::Render::Filter>: a strong pointer to one filter. // src: PDB 1.10.155
struct FilterPtr
{
    Filter* pObject;
};

// Scaleform::ArrayData<Ptr<Filter>, ...>: element array followed by its count. // src: PDB 1.10.155
struct FilterArrayData
{
    FilterPtr* Data;
    size_t Size;
};

// Global heap: the Free virtual sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* block);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

extern unsigned __int64 DAT_146577eb0; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155
extern void FUN_14210ec90(Filter* pObject); // Scaleform::RefCountImpl::Release // src: PDB 1.10.155

// Scaleform::ArrayBase<ArrayData<Ptr<Filter>, ...> >::~ArrayBase // src: PDB 1.10.155
void FUN_142327d90(FilterArrayData* self)
{
    size_t size = self->Size;
    FilterPtr* data = self->Data;
    FilterPtr* item = &data[size - 1];
    for (; size != 0; --size)
    {
        if (item->pObject != nullptr)
            FUN_14210ec90(item->pObject);
        --item;
    }
    if (self->Data != nullptr)
    {
        GlobalHeap* heap = (GlobalHeap*)DAT_146577eb0;
        heap->vtable->Free(heap, self->Data);
    }
}
}   // namespace f4m_142327d90

// @f4 0x142327e00
namespace f4m_142327e00 {
void FUN_14210ec90(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142327e00(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ec90(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_142327e00

// @f4 0x142327e70
namespace f4m_142327e70 {
void FUN_14210ec90(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern VirtualObject* DAT_146577eb0;

void FUN_142327e70(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            FUN_14210ec90(element);
        --current;
        --remaining;
    }
    if (array->elements)
        DAT_146577eb0->unknown060(array->elements);
}
}   // namespace f4m_142327e70

// @f4 0x142327f30
namespace f4m_142327f30 {
struct Object;
class Type1_18;

struct Object
{
	char pad00[0x18];
	Type1_18* p18;
};

class Type1_18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
};

void FUN_14210ead0(Object*);

void FUN_142327f30(Object* apThis)
{
	Type1_18* v0 = apThis->p18;
	if (v0)
	{
	v0->V2();
	}
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142327f30

// @f4 0x142327f60
namespace f4m_142327f60 {
// Scaleform's reference-counted core: a vtable pointer followed by the count.
// src: RTTI (??_7RefCountImplCore@Scaleform@@6B@ seen on the base destructor).
struct RefCountImplCore {
    void* vtbl;
    int32_t refCount;
};

// Decrements the reference count and destroys at zero.  src: RTTI (the only
// callee that touches [rcx+8] with a locked decrement).
void FUN_14210ec90(RefCountImplCore* obj);

// Base destructor: reinstalls the RefCountImplCore vtable.  src: RTTI.
void FUN_14210ead0(RefCountImplCore* obj);

// The derived class's vtable, kept as data.  src: RTTI.
extern char DAT_142eeb020;

// The allocator functor used by the array.  src: RTTI (its virtual
// deallocate is slot 12, at offset 0x60 in the vtable).
class IArrayAllocator {
public:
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
    virtual void Deallocate(void* block) = 0;
};

// The global functor instance.  src: the code that loads it as a virtual call.
extern IArrayAllocator* DAT_146577eb0;

// One graph node: a vtable, the array of owned children and one owned child.
// src: reasoned (layout from the destructor's field accesses).
struct GraphNode {
    void* vtbl;                     // +0x00
    int32_t refCount;               // +0x08
    int32_t pad0c;                  // +0x0c
    RefCountImplCore** children;    // +0x10
    uint64_t childCount;            // +0x18
    void* pad20;                    // +0x20
    void* pad28;                    // +0x28
    RefCountImplCore* extraChild;   // +0x30
};

// Tears the node down: reinstall its vtable, release the extra child, release
// every owned child back to front, free the array, then run the base destructor.
// src: reasoned (destructor-shaped teardown of a Scaleform ref-counted child array)
void ReleaseGraphNodeChildren(GraphNode* self)
{
    self->vtbl = &DAT_142eeb020;

    if (self->extraChild)
        FUN_14210ec90(self->extraChild);

    uint64_t count = self->childCount;
    RefCountImplCore** children = self->children;
    RefCountImplCore** last = children + (count - 1);
    if (count) {
        do {
            RefCountImplCore* child = *last;
            if (child)
                FUN_14210ec90(child);
            --last;
        } while (--count);
    }

    if (self->children)
        DAT_146577eb0->Deallocate(self->children);

    FUN_14210ead0((RefCountImplCore*)self);
}
}   // namespace f4m_142327f60

// @f4 0x142327ff0
namespace f4m_142327ff0 {
struct Object;
void FUN_14210ec90(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142327ff0(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::FUN_142327ff0(Object* other)
{
    if (object)
        FUN_14210ec90(object);
    object = other;
    return this;
}
}   // namespace f4m_142327ff0
