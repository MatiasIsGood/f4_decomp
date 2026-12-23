// src/f4staging/f4blk_142320000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142323070
namespace f4m_142323070 {
namespace Scaleform
{

typedef unsigned int UInt32;

namespace Render
{

template<typename T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

template<typename T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    void SetRect(T x, T y, const Size<T>& sz)
    {
        x1 = x;
        y1 = y;
        x2 = x + sz.Width;
        y2 = y + sz.Height;
    }

    void Clear() { SetRect(0, 0, Size<T>(0, 0)); }

    bool IntersectRect(Rect* result, const Rect& r) const
    {
        if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
        {
            result->x1 = (x1 > r.x1) ? x1 : r.x1;
            result->x2 = (x2 > r.x2) ? r.x2 : x2;
            result->y1 = (y1 > r.y1) ? y1 : r.y1;
            result->y2 = (y2 > r.y2) ? r.y2 : y2;
            return true;
        }
        return false;
    }

    T x1;
    T y1;
    T x2;
    T y2;
};

class Viewport
{
public:
    enum
    {
        View_UseScissorRect   = 0x04,
        View_Orientation_R90  = 0x10,
        View_Orientation_L90  = 0x30,
        View_Orientation_Mask = 0x30
    };

    int GetOrientation() const { return (int)(Flags & View_Orientation_Mask); }

    template<typename T>
    bool GetClippedRect(Rect<T>* prect, bool orient) const;

    int    BufferWidth;
    int    BufferHeight;
    int    Left;
    int    Top;
    int    Width;
    int    Height;
    int    ScissorLeft;
    int    ScissorTop;
    int    ScissorWidth;
    int    ScissorHeight;
    UInt32 Flags;
};

// The viewport rectangle (width and height swapped for 90-degree orientations when orient is set) clipped to the
// buffer and, when enabled, the scissor rectangle; false (and an empty rectangle) when nothing is left.
// src: PC_PDB_2019 0x142323070
template<typename T>
bool Viewport::GetClippedRect(Rect<T>* prect, bool orient) const
{
    T w;
    T h;
    switch (orient ? GetOrientation() : 0)
    {
    case View_Orientation_R90:
    case View_Orientation_L90:
        w = Height;
        h = Width;
        break;
    default:
        h = Height;
        w = Width;
        break;
    }

    Rect<T> bufferRect(0, 0, BufferWidth, BufferHeight);
    Rect<T> viewRect(Left, Top, Left + w, Top + h);
    if (!viewRect.IntersectRect(prect, bufferRect))
    {
        prect->Clear();
        return false;
    }

    if (Flags & View_UseScissorRect)
    {
        Rect<T> scissorRect(ScissorLeft, ScissorTop, ScissorLeft + ScissorWidth, ScissorTop + ScissorHeight);
        if (!prect->IntersectRect(prect, scissorRect))
        {
            prect->Clear();
            return false;
        }
    }
    return true;
}

template bool Viewport::GetClippedRect<int>(Rect<int>* prect, bool orient) const;

}
}
}   // namespace f4m_142323070

// @f4 0x142323310
namespace f4m_142323310 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142323310(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_142323310(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_142323310

// @f4 0x142323420
namespace f4m_142323420 {
namespace Scaleform {

class MemoryHeap;

namespace Render {

class LinearHeap
{
public:
    LinearHeap(MemoryHeap* heap, uint64_t pageSize = 0x2000) throw()
        : pHeap(heap), PageSize(pageSize), pRootPage(0), pCurPage(0), pCurPos(0) {}

    MemoryHeap* pHeap;
    uint64_t PageSize;
    void* pRootPage;
    void* pCurPage;
    void* pCurPos;
};

class Tessellator
{
public:
    Tessellator(LinearHeap* heap1, LinearHeap* heap2) throw();
    char data[0x568];
};

class Stroker
{
public:
    Stroker(LinearHeap* heap) throw();
    char data[0x58];
};

class StrokeSorter
{
public:
    StrokeSorter(LinearHeap* heap) throw();
    char data[0xd0];
};

class Hairliner
{
public:
    Hairliner(LinearHeap* heap) throw();
    char data[0x2a0];
};

class StrokerAA
{
public:
    StrokerAA(LinearHeap* heap) throw();
    char data[0xd8];
};

struct MeshGenerator
{
    // src: PC_PDB_2019 0x142323420
    MeshGenerator(MemoryHeap* h) throw();

    LinearHeap Heap1;
    LinearHeap Heap2;
    LinearHeap Heap3;
    LinearHeap Heap4;
    Tessellator mTess;
    Stroker mStroker;
    StrokeSorter mStrokeSorter;
    Hairliner mHairliner;
    StrokerAA mStrokerAA;
};

MeshGenerator::MeshGenerator(MemoryHeap* h) throw()
    : Heap1(h), Heap2(h), Heap3(h), Heap4(h),
      mTess(&Heap1, &Heap2),
      mStroker(&Heap3),
      mStrokeSorter(&Heap4),
      mHairliner(&Heap3),
      mStrokerAA(&Heap3)
{
}

}
}
}   // namespace f4m_142323420

// @f4 0x142323510
namespace f4m_142323510 {
struct Object
{
    void* volatile vtable; // +0x0
    uint32_t refCount; // +0x8
};

struct PadTo8 { char pad[8]; };
struct BaseAt8 { char b; };
struct DerivedWithBaseAt8 : PadTo8, BaseAt8 { };
inline __int64 nullcast_down8(__int64 p) { return (__int64)static_cast<DerivedWithBaseAt8*>((BaseAt8*)p); }

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeaee8[];
void FUN_14211e2e0(__int64, int);

__int64 FUN_142323510(__int64 selfAddr, __int64 heap)
{
    Object* self = (Object*)selfAddr;
    (&self->vtable)[0] = (void*)DAT_142d274a0;
    void* derivedVtable = (void*)DAT_142eeaee8;
    (&self->vtable)[0] = derivedVtable;
    (&self->refCount)[0] = 1;
    __int64 lockAddr = (__int64)(selfAddr + (__int64)16);
    unsigned int noFlags = (unsigned int)((unsigned int)0);
    FUN_14211e2e0((__int64)(lockAddr), (int)((int)(noFlags)));
    __int64 node = (__int64)(selfAddr + (__int64)56);
    __int64 nullNode = (unsigned int)((unsigned int)0);
    __int64 adjustedNode = nullcast_down8(node);
    *(__int64*)((char*)(node) + 8) = (__int64)(adjustedNode);
    *(__int64*)((char*)(node)) = (__int64)(adjustedNode);
    __int64 nextNode = (__int64)(node + (__int64)16);
    __int64 prevNode = (__int64)(node + (__int64)8);
    __int64 resultNode = (__int64)((nextNode != (__int64)0) ? prevNode : nullNode);
    *(__int64*)((char*)(nextNode)) = (__int64)(resultNode);
    *(__int64*)((char*)(node) + 24) = (__int64)(resultNode);
    *(__int64*)((char*)(selfAddr) + 88) = (__int64)(heap);
    return (__int64)(selfAddr);
}
}   // namespace f4m_142323510

// @f4 0x1423239d0
namespace f4m_1423239d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    __int64 m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x57];
    bool ma8; // +0xa8
    uint8_t pada9[0xcf];
    void* m178; // +0x178
    void* m180; // +0x180
    void* m188; // +0x188
    void* m190; // +0x190
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    void* __restrict m1a8; // +0x1a8
    void* __restrict m1b0; // +0x1b0
    void* m1b8; // +0x1b8
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
};

extern uint8_t DAT_142eeae60[];
void FUN_142385ca0(void*, void*);
void FUN_142385d60(void*, Object*);

Object* FUN_1423239d0(Object* apArg1, void* __restrict apArg2)
{
    apArg1->m8 = 0x2000;
    apArg1->m0 = apArg2;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = apArg2;
    (&apArg1->m30)[0] = 0x2000;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m48)[0] = 0;
    FUN_142385d60(&apArg1->m50, apArg1);
    FUN_142385ca0(&apArg1->ma8, &apArg1->m28);
    (&apArg1->m178)[0] = DAT_142eeae60;
    apArg1->m188 = 0;
    apArg1->m190 = 0;
    (&apArg1->m198)[0] = 0;
    apArg1->m1a0 = 0;
    (&apArg1->m180)[0] = apArg1;
    apArg1->m1b0 = 0;
    apArg1->m1b8 = 0;
    (&apArg1->m1c0)[0] = 0;
    apArg1->m1c8 = 0;
    apArg1->m1a8 = apArg1;
    return apArg1;
}
}   // namespace f4m_1423239d0

// @f4 0x142323b40
namespace f4m_142323b40 {
struct Allocator_142326900;

struct Sub_142323b40
{
    void* unk00;
    void* unk08;
};

struct Object2_142323b40
{
    void* first;
    void* second;
};

struct Object_142323b40
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t self;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Sub_142323b40 sub;
    void* unk80;
    void* unk88;
    uint32_t unk90;
    uint32_t unk94;
    void* unk98;
    void* unkA0;
    void* unkA8;
    uint64_t unkB0;
    void* unkB8;
    uint8_t unkC0;
    uint8_t unkC1;
    uint8_t unkC2;
    uint8_t unkC3;
    uint8_t unkC4;
    uint8_t unkC5;
    uint8_t unkC6;
    uint8_t unkC7;
    void* unkC8;
    uint32_t unkD0;
    uint32_t unkD4;
    void* unkD8;
    void* unkE0;
    Object2_142323b40 pairs[16];
};

struct Manager_142323b40
{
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
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void* unk78(Object_142323b40* object) = 0;
};

extern void* DAT_142ec9570;
extern void* DAT_142eead70;
extern Allocator_142326900* DAT_146577eb0;

void FUN_14235f580(Object_142323b40* object, void* arg5, void* arg2, void* arg4);

Object_142323b40* FUN_142323b40(Object_142323b40* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    FUN_14235f580(object, arg5, arg2, arg4);

    object->vtable = &DAT_142ec9570;
    Sub_142323b40* sub = &object->sub;
    void* anchor = sub ? static_cast<void*>(reinterpret_cast<char*>(sub) - 8) : 0;
    sub->unk00 = anchor;
    sub->unk08 = anchor;
    object->unk80 = 0;
    object->unk88 = 0;
    object->unk90 = 0x80000000u;
    object->unk98 = arg3;

    (&object->vtable)[0] = &DAT_142eead70;
    object->unkA0 = 0;
    object->unkA8 = 0;
    object->unkB8 = 0;
    object->unkC0 = 0;

    void* result = (*reinterpret_cast<Manager_142323b40**>(&DAT_146577eb0))->unk78(object);

    object->unkD0 = 0;
    object->unkC8 = object->pairs;
    object->unkD4 = 0x20;
    object->unkE0 = 0;
    object->unkD8 = result;

    for (uint32_t index = 0; index < 16; ++index) {
        object->pairs[index].first = object->unkE0;
        object->pairs[index].second = object->unkE0;
    }

    (&object->self)[0] = reinterpret_cast<uint64_t>(object);
    object->unk88 = 0;
    object->unk80 = 0;
    object->unk90 = 0;

    return object;
}
}   // namespace f4m_142323b40

// @f4 0x142323cc0
namespace f4m_142323cc0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323cc0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323cc0* data;
};

void FUN_142323cc0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323cc0

// @f4 0x142323d20
namespace f4m_142323d20 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323d20
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323d20* data;
};

void FUN_142323d20(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323d20

// @f4 0x142323d80
namespace f4m_142323d80 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323d80
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323d80* data;
};

void FUN_142323d80(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323d80

// @f4 0x142323de0
namespace f4m_142323de0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323de0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323de0* data;
};

void FUN_142323de0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323de0

// @f4 0x142323e40
namespace f4m_142323e40 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323e40
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323e40* data;
};

void FUN_142323e40(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323e40

// @f4 0x142323ea0
namespace f4m_142323ea0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142323ea0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142323ea0* data;
};

void FUN_142323ea0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142323ea0

// @f4 0x142323f60
namespace f4m_142323f60 {
struct Member28
{
	char data[0x28];
};

struct Member50
{
	char data[0x28];
};

struct Member78
{
	char data[0x28];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	Member50 k50;
	Member78 k78;
	void** pVtablea0;
	char pada8[0x560];
	void** pVtable608;
	char pad610[0x50];
	void** pVtable660;
	char pad668[0xc8];
	void** pVtable730;
	char pad738[0x298];
	void** pVtable9d0;
};
extern void* DAT_142eeade0[];
void FUN_14213f3f0(void* apThis);

void FUN_142323f60(Object* apThis)
{
	apThis->pVtable9d0 = DAT_142eeade0;
	apThis->pVtable730 = DAT_142eeade0;
	apThis->pVtable660 = DAT_142eeade0;
	apThis->pVtable608 = DAT_142eeade0;
	apThis->pVtablea0 = DAT_142eeade0;
	FUN_14213f3f0(&apThis->k78);
	FUN_14213f3f0(&apThis->k50);
	FUN_14213f3f0(&apThis->k28);
	FUN_14213f3f0(apThis);
}
}   // namespace f4m_142323f60

// @f4 0x142323fc0
namespace f4m_142323fc0 {
// Vtable of the derived object.  src: reasoned name
extern "C" char DAT_142eeaee8[];

// Releases the object's resources.  src: reasoned name
void FUN_14236e0a0(void* self);

// Destroys the array member at +0x10.  src: reasoned name
void FUN_14211e360(void* member);

// Base destructor.  src: reasoned name
void FUN_14210ead0(void* self);

// Object torn down here.  src: reasoned name
struct Teardown {
    void** vtable;      // +0
    char pad008[8];
    void* member10;     // +0x10
};

// Tears the object down: derived vtable, member, then the base destructor.  src: reasoned name
void FUN_142323fc0(Teardown* self)
{
    self->vtable = (void**)DAT_142eeaee8;
    FUN_14236e0a0(self);
    FUN_14211e360(&self->member10);
    FUN_14210ead0(self);
}
}   // namespace f4m_142323fc0

// @f4 0x142323ff0
namespace f4m_142323ff0 {
class HandleManager_142068630;

class Manager_142323ff0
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
    virtual void unk60(void* block);
};

extern HandleManager_142068630* DAT_146577eb0;

struct TableEntry_142323ff0
{
    int64_t key;
    uint64_t unk08;
    uint64_t unk10;
};

struct Table_142323ff0
{
    uint64_t unk00;
    uint64_t lastIndex;
    TableEntry_142323ff0 entries[1];
};

struct TableRef_142323ff0
{
    Table_142323ff0* table;

    void Clear()
    {
        if (table)
        {
            uint64_t last = table->lastIndex;
            for (uint64_t index = 0; index <= last; ++index)
            {
                if (table->entries[index].key != -2)
                    table->entries[index].key = -2;
            }

            ((Manager_142323ff0*)DAT_146577eb0)->unk60(table);
            table = 0;
        }
    }
};

struct Object_142323ff0
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    TableRef_142323ff0 second;
    TableRef_142323ff0 first;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern const char DAT_142eead50;

void FUN_14210ead0(void* object);

void FUN_142323ff0(Object_142323ff0* object)
{
    object->vtable = &DAT_142eead50;
    object->first.Clear();
    object->second.Clear();
    FUN_14210ead0(object);
}
}   // namespace f4m_142323ff0
