// src/f4staging/f4blk_141210000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14121b010
namespace f4m_14121b010 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member168
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168 k168;
};
void FUN_141211b30(void* apThis);
void FUN_1411ed740(Object* apThis);

Object* FUN_14121b010(Object* apThis, unsigned int auiFlags)
{
	FUN_141211b30(&apThis->k168);
	FUN_1411ed740(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14121b010

// @f4 0x14121b080
namespace f4m_14121b080 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x10];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_14108a530(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14121b080(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value3 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_14108a530(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121b080

// @f4 0x14121b110
namespace f4m_14121b110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14108a530(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121b110(void* apArg1, int apArg2)
{
    FUN_14108a530(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121b110

// @f4 0x14121b180
namespace f4m_14121b180 {
struct Object;
struct Object2;
struct Point3;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Point3
{
    unsigned int x; // +0x0
    unsigned int y; // +0x4
    unsigned int z; // +0x8
};

struct Object2
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct Object3
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    Point3 m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_14121b180(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    unsigned int value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = DAT_142c4a948;
    unsigned int result = FUN_141b10d80(&aValue->m10, &tmp, value, 0x14);
    uint64_t index = (uint32_t)result;
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)aValue->m0 + index * 20);
        if (sub != 0)
        {
            sub->m0 = apArg1->m0;
            sub->m4 = apArg1->m4;
            sub->m8 = apArg1->m8;
        }
    }
    return result;
}
}   // namespace f4m_14121b180

// @f4 0x14121b200
namespace f4m_14121b200 {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14121b200(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::FUN_14121b200(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace f4m_14121b200

// @f4 0x14121b270
namespace f4m_14121b270 {
// BSTTuple<BGSWorldLocation,float>
struct BSTTupleBGSWorldLocationFloat {
    BSTTupleBGSWorldLocationFloat(const BSTTupleBGSWorldLocationFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint64_t value3;
    uint32_t value4;
};

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSWorldLocationFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSWorldLocationFloatArray::Add(const BSTTupleBGSWorldLocationFloat& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSWorldLocationFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSWorldLocationFloat*>(data)[index]) BSTTupleBGSWorldLocationFloat(item);
    }
    return index;
}
}   // namespace f4m_14121b270

// @f4 0x14121bd40
namespace f4m_14121bd40 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14121bd40(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14121bd40

// @f4 0x14121bda0
namespace f4m_14121bda0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14121bda0(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14121bda0

// @f4 0x14121be00
namespace f4m_14121be00 {
struct BSTTuple3UintFloatNiPoint3;  // BSTTuple3<uint,float,NiPoint3>

// BSTArray<BSTTuple3<uint,float,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTuple3UintFloatNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTuple3UintFloatNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(BSTTuple3<uint,float,NiPoint3>) */);
}
}   // namespace f4m_14121be00

// @f4 0x14121be40
namespace f4m_14121be40 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSWorldLocationFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BGSWorldLocation,float>) */);
}
}   // namespace f4m_14121be40

// @f4 0x14121be80
namespace f4m_14121be80 {
struct BSPathingStart;  // BSPathingStart
class ScrapHeap;

// BSTArray<BSPathingStart, BSScrapArrayAllocator>
struct BSPathingStartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace f4m_14121be80

// @f4 0x14121bec0
namespace f4m_14121bec0 {
extern "C" void* FUN_142488de0(void* self);
extern "C" void FUN_1411fd020(void* self, void* a, uint8_t b);

extern "C" void FUN_14121bec0(void* self, void* a, uint8_t b)
{
    uint8_t buf[0x30];
    void* r = FUN_142488de0(buf);
    FUN_1411fd020(reinterpret_cast<uint8_t*>(self) + 8, r, b);
}
}   // namespace f4m_14121bec0
