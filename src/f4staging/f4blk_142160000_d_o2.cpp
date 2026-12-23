// src/f4staging/f4blk_142160000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14216d2c0
namespace f4m_14216d2c0 {
int FUN_142182760();

bool FUN_14216d2c0()
{
    return (FUN_142182760() < 0);
}
}   // namespace f4m_14216d2c0

// @f4 0x14216d2e0
namespace f4m_14216d2e0 {
namespace Scaleform {

template <class T, class U>
struct Pair {
    T first;
    U second;
};

namespace GFx {
namespace AS3 {

class Value {};

namespace Impl {

class CompareOn {
public:
    bool operator()(Pair<Value const*, unsigned long> const& a,
                    Pair<Value const*, unsigned long> const& b) const;

private:
    double Compare(Value const& a, Value const& b) const;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14216d2e0
bool Scaleform::GFx::AS3::Impl::CompareOn::operator()(
    Scaleform::Pair<Scaleform::GFx::AS3::Value const*, unsigned long> const& a,
    Scaleform::Pair<Scaleform::GFx::AS3::Value const*, unsigned long> const& b) const
{
    return 0.0 > Compare(*a.first, *b.first);
}
}   // namespace f4m_14216d2e0

// @f4 0x14216d300
namespace f4m_14216d300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

int FUN_142182e10(Object*, void*, void*);

bool FUN_14216d300(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    if (apArg1->m0 != 0)
    {
        return ((FUN_142182e10(apArg1, apArg3->m0, apArg2->m0)) < 0);
    }
    return ((FUN_142182e10(apArg1, apArg2->m0, apArg3->m0)) < 0);
}
}   // namespace f4m_14216d300

// @f4 0x14216d3b0
namespace f4m_14216d3b0 {
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

struct ArrayDefaultPolicy {};

template<class T, int SID>
struct AllocatorDH {};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                  // +0x00
    unsigned __int64 Size;    // +0x08
    unsigned __int64 Capacity;// +0x10
    const void* pHeap;        // +0x18

    void Reserve(const void* pheap, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheap, unsigned __int64 newSize) {
        if (newSize < Size) {
            if (newSize < (Capacity >> 1)) {
                Reserve(pheap, newSize);
            }
        } else if (newSize > Capacity) {
            Reserve(pheap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val) {
        ResizeNoConstruct(pHeap, Size + 1);
        void* p = &Data[Size - 1];
        if (p) {
            new (p) T(val);
        }
    }
};

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;
};

namespace Impl {

template<class T1, class T2, class T3>
struct Triple {
    T1 First;
    T2 Second;
    T3 Third;
    Triple(const T1& a, const T2& b, const T3& c) : First(a), Second(b), Third(c) {}
};

}

typedef Impl::Triple<double, const Value*, unsigned long> Triple_14216d3b0;
typedef ArrayDataBase<Triple_14216d3b0, AllocatorDH<Triple_14216d3b0, 2>, ArrayDefaultPolicy> Array_14216d3b0;

struct Host_14216d3b0 {
    void* vftable;
    Array_14216d3b0* pArr; // +0x08

    void Func_14216d3b0(unsigned long idx, const Value& v);
};

void Host_14216d3b0::Func_14216d3b0(unsigned long idx, const Value& v) {
    double num;
    if (v.Convert2Number(num)) {
        Triple_14216d3b0 t(num, &v, idx);
        pArr->PushBack(t);
    }
}

}
}
}
}   // namespace f4m_14216d3b0

// @f4 0x14216d480
namespace f4m_14216d480 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorDH { void* pHeap; };

namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;          // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& s) throw() : pNode(s.pNode) { ++pNode->RefCount; }
    ~ASString() throw() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode emptyNode;     // 0x40
};

struct StringManager
{
    char pad00[0x208];
    StringBuiltins* pBuiltins;  // 0x208
};

class CheckResult
{
public:
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& v) const throw();
    char data[0x20];
};

class VM
{
public:
    char pad00[0x10];
    StringManager& StringManagerRef;    // 0x10
};

namespace Impl {

template <class A, class B, class C>
struct Triple
{
    Triple(const A& a, const B& b, const C& c) throw() : first(a), second(b), third(c) {}
    A first;
    B second;
    C third;
};

}}}

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;
    A Alloc;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(Alloc.pHeap, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 { namespace Impl {

typedef Triple<ASString, const Value*, unsigned long> StrTriple;

class ArrayFunc
{
public:
    virtual void operator()(unsigned long ind, const Value& v);
};

class Value2StrCollector : public ArrayFunc
{
public:
    virtual void operator()(unsigned long ind, const Value& v);

    VM& Vm;
    ArrayDataBase<StrTriple, AllocatorDH<StrTriple, 2>, ArrayDefaultPolicy>& Pairs;
};

// src: PC_PDB_2019 0x14216d480
void Value2StrCollector::operator()(unsigned long ind, const Value& v)
{
    ASString str(&Vm.StringManagerRef.pBuiltins->emptyNode);
    if (v.Convert2String(str))
        Pairs.PushBack(StrTriple(str, &v, ind));
}

}}}}
}   // namespace f4m_14216d480

// @f4 0x14216d550
namespace f4m_14216d550 {
struct Element_14216d550 {
    void* ptr;              
    uint32_t value;         
    uint32_t unk0C;         
};

struct Array_14216d550;
void FUN_14219c040(Array_14216d550* array, void* allocator, uint64_t newCapacity);
struct Array_14216d550 {
    Element_14216d550* data;  
    uint64_t size;            
    uint64_t capacity;        
    void* allocator;          
    void ResizeNoConstruct(void* pheapAddr, uint64_t newSize)
    {
        if (newSize < size)
        {
            if (newSize < capacity / 2)
                FUN_14219c040(this, pheapAddr, newSize);
        }
        else if (newSize > capacity)
        {
            FUN_14219c040(this, pheapAddr, newSize + newSize / 4);
        }
        size = newSize;
    }
};

struct Container_14216d550 {
    uint64_t unk00;           
    Array_14216d550* array;   
};


void FUN_14216d550(Container_14216d550* container, uint32_t value, void* ptr)
{
    Array_14216d550* array = container->array;
    Element_14216d550 entry;
    entry.value = value;
    entry.ptr = ptr;

    array->ResizeNoConstruct(array->allocator, array->size + 1);
    Element_14216d550* slot = array->data + (array->size - 1);
    if (slot)
        *slot = entry;
}
}   // namespace f4m_14216d550

// @f4 0x14216d5f0
namespace f4m_14216d5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void FUN_140003110(Object*);
void FUN_1420c6890(void*, int, unsigned int);
void FUN_1420c6b30(void*, int, unsigned int);

Object* FUN_14216d5f0(Object* apArg1, int apArg2)
{
    if (((int)(apArg1->m8 & 0x1f)) > 9)
    {
        if ((((unsigned int)apArg1->m8 >> 9) & 1) != 0)
        {
            FUN_1420c6b30(&apArg1->m8, apArg2, (unsigned int)apArg1->m8 >> 9);
        }
        else
        {
            FUN_1420c6890(&apArg1->m8, apArg2, (unsigned int)apArg1->m8 >> 9);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d5f0

// @f4 0x14216d650
namespace f4m_14216d650 {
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

void* FUN_14216d650(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d650

// @f4 0x14216d690
namespace f4m_14216d690 {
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

void* FUN_14216d690(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d690

// @f4 0x14216d6d0
namespace f4m_14216d6d0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216d6d0(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d6d0

// @f4 0x14216d730
namespace f4m_14216d730 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_140003110(void*);
void FUN_1421aca00(void*, int);

struct ASStringNode
{
    uint8_t pad0[0x18];
    int RefCount;
};

struct ASString
{
    ASStringNode* pNode;
};

struct AS3Triple
{
    ASString First;
};

// src: PC_PDB_2019 0x14216d730 (Scaleform::GFx::AS3::Impl::Triple<ASString, const Value*, unsigned long> scalar deleting destructor)
void* AS3TripleASString_ScalarDeletingDestructor(AS3Triple* self, int flags)
{
    void* node = self->First.pNode;
    if (--self->First.pNode->RefCount == 0)
    {
        FUN_1421aca00(node, flags);
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_14216d730

// @f4 0x14216d770
namespace f4m_14216d770 {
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
void FUN_14206cfd0(void*, int);

void* FUN_14216d770(void* apArg1, int apArg2)
{
    FUN_14206cfd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d770

// @f4 0x14216d7b0
namespace f4m_14216d7b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216d7b0(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d7b0

// @f4 0x14216d820
namespace f4m_14216d820 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216d820(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d820

// @f4 0x14216d890
namespace f4m_14216d890 {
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
void FUN_14206bcd0(void*, int);

void* FUN_14216d890(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d890

// @f4 0x14216d8d0
namespace f4m_14216d8d0 {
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
void FUN_14206ba40(void*, int);

void* FUN_14216d8d0(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d8d0

// @f4 0x14216d910
namespace f4m_14216d910 {
struct Manager_14216b560;
struct Owner_14216b560;
struct SubPart_14216b610;

struct Object_14216d910;
void FUN_1421691a0(SubPart_14216b610*);
void FUN_142067be0(SubPart_14216b610*);
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);
void FUN_14206c290(Owner_14216b560*);

struct Manager_14216d910 {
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
    virtual void unk60(Object_14216d910* object);
};

extern Manager_14216b560* DAT_146577eb0;

struct Object_14216d910 {
    uint8_t unk00[0x58];
    uint32_t flags;              
    uint8_t unk5c[0x1c];
    uint8_t field78[0x20];
    uint8_t field98[0x20];
};

Object_14216d910* FUN_14216d910(Object_14216d910* object, int destroy)
{
    FUN_1421691a0(reinterpret_cast<SubPart_14216b610*>(&object->field98));
    FUN_142067be0(reinterpret_cast<SubPart_14216b610*>(&object->field78));

    uint32_t flags = object->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            FUN_1420c6b30(reinterpret_cast<uint32_t*>(&object->flags));
        else
            FUN_1420c6890(reinterpret_cast<uint32_t*>(&object->flags));
    }

    FUN_14206c290(reinterpret_cast<Owner_14216b560*>(object));

    if (destroy & 1)
    {
        Manager_14216d910* manager = (*reinterpret_cast<Manager_14216d910**>(&DAT_146577eb0));
        manager->unk60(object);
    }

    return object;
}
}   // namespace f4m_14216d910

// @f4 0x14216d990
namespace f4m_14216d990 {
void FUN_140003110(void *object);

extern void *DAT_142ebf8a8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14216d990(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ebf8a8;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14216d990

// @f4 0x14216d9c0
namespace f4m_14216d9c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216d9c0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216d9c0

// @f4 0x14216d9f0
namespace f4m_14216d9f0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec1e78[];
extern unsigned char DAT_142ec27f8[];
void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216d9f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec27f8;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216d9f0

// @f4 0x14216da60
namespace f4m_14216da60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216da60(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216da60

// @f4 0x14216dad0
namespace f4m_14216dad0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_14216dad0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dad0

// @f4 0x14216db10
namespace f4m_14216db10 {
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
void FUN_14206ba40(void*, int);

void* FUN_14216db10(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216db10

// @f4 0x14216db50
namespace f4m_14216db50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216db50(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216db50

// @f4 0x14216db80
namespace f4m_14216db80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2588[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216db80(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec2588;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216db80

// @f4 0x14216dbb0
namespace f4m_14216dbb0 {
class Allocator_14216dbb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* memory);
};

extern Allocator_14216dbb0* DAT_146577eb0;

struct Shared_14216dbb0
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void FUN_1420c6790(Shared_14216dbb0* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_14216dbb0 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_14216dbb0(uint32_t flags);

    Shared_14216dbb0* shared;   // 0xC8
};

void* Obj_14216dbb0::FUN_14216dbb0(uint32_t flags)
{
    Shared_14216dbb0* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_14216dbb0*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14216dbb0

// @f4 0x14216dc20
namespace f4m_14216dc20 {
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
void FUN_14206bcd0(void*, int);

void* FUN_14216dc20(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dc20

// @f4 0x14216dc60
namespace f4m_14216dc60 {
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
void FUN_14206ba40(void*, int);

void* FUN_14216dc60(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dc60

// @f4 0x14216dca0
namespace f4m_14216dca0 {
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
void FUN_14206c290(void*, int);

void* FUN_14216dca0(void* apArg1, int apArg2)
{
    FUN_14206c290(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dca0

// @f4 0x14216dce0
namespace f4m_14216dce0 {
class CheckTypeTF;
void* FUN_14216dce0(CheckTypeTF* object, unsigned int flags);

extern void* DAT_142ebed30;
extern void FUN_14206c290(void* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned Stat>
class RefCountBaseGC
{
public:
    uint8_t unknown00[0x20];   // +0x00
    unsigned int refCount;     // +0x20
private:
    void ReleaseInternal() const;
    friend void* f4m_14216dce0::FUN_14216dce0(CheckTypeTF*, unsigned int);
};

}
}
}

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void GetName();
    virtual void GetType();
    virtual void GetFlags();
    virtual void GetLimit();
    virtual void SetLimit();
    virtual void GetUsedSpace();
    virtual void GetTotalSpace();
    virtual void GetPeakUsedSpace();
    virtual void GetAllocCount();
    virtual void GetPeakAllocCount();
    virtual void GetHeapInfo();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

class Instance
{
public:
    void* vtable;              // +0x00
    uint8_t unknown08[0x38];   // +0x08
};

class CheckTypeTF : public Instance
{
public:
    Scaleform::GFx::AS3::RefCountBaseGC<328>* pObject;   // +0x40
};

void* FUN_14216dce0(CheckTypeTF* object, unsigned int flags)
{
    object->vtable = &DAT_142ebed30;
    Scaleform::GFx::AS3::RefCountBaseGC<328>* p = object->pObject;
    if (p)
    {
        if ((uintptr_t)p & 1)
        {
            object->pObject = (Scaleform::GFx::AS3::RefCountBaseGC<328>*)((uintptr_t)p - 1);
        }
        else if (p->refCount & 0x3fffff)
        {
            --p->refCount;
            p->ReleaseInternal();
        }
    }
    FUN_14206c290(object);
    if (flags & 1)
    {
        DAT_146577eb0->Free(object);
    }
    return object;
}
}   // namespace f4m_14216dce0

// @f4 0x14216dd60
namespace f4m_14216dd60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1e78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14216dd60(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14216dd60

// @f4 0x14216dd90
namespace f4m_14216dd90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec1e78[];
extern unsigned char DAT_142ec2808[];
void FUN_140003110(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216dd90(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ec2808;
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object2*)((uint8_t*)apArg1->m10 - 1);
        }
        else
        {
            if ((apArg1->m10->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m10;
                apArg1->m10->m20 = apArg1->m10->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    apArg1->m0 = DAT_142ec1e78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dd90

// @f4 0x14216de00
namespace f4m_14216de00 {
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
void FUN_14206bcd0(void*, int);

void* FUN_14216de00(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216de00

// @f4 0x14216de40
namespace f4m_14216de40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216de40(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216de40

// @f4 0x14216deb0
namespace f4m_14216deb0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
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
extern unsigned char DAT_142ebf770[];
void FUN_14206bcd0(Object*, int);

void* FUN_14216deb0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebf770;
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216deb0

// @f4 0x14216df00
namespace f4m_14216df00 {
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
void FUN_14206ba40(void*, int);

void* FUN_14216df00(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216df00

// @f4 0x14216df40
namespace f4m_14216df40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206e3c0(void*);
void FUN_1420c6790(void*, int);

void* FUN_14216df40(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216df40

// @f4 0x14216dfb0
namespace f4m_14216dfb0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_14216dfb0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14216dfb0

// @f4 0x14216dff0
namespace f4m_14216dff0 {
// The engine heap (Scaleform::Memory::pGlobalHeap); its Free() is vtable slot 12 (offset 0x60).
extern unsigned __int64 DAT_146577eb0;

struct GlobalHeap {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* block) {}
};

namespace Scaleform { namespace GFx { namespace AS3 {
namespace InstanceTraits { namespace fl {

class Object {};

// Date traits object  // src: PDB 1.10.155
class Date : public Object {
public:
    void* FUN_14216dff0(unsigned int flags);
};

// Base destructor of the traits object.  // src: PDB 1.10.155
void FUN_14206ba40(Date* pTraits);

} } } } }

// Destroys the traits object; the low flag bit also returns the block to the engine heap.
// src: PC_PDB_2019 0x14216dff0
void* Scaleform::GFx::AS3::InstanceTraits::fl::Date::FUN_14216dff0(unsigned int flags)
{
    FUN_14206ba40(this);
    if ((flags & 1) != 0)
        ((GlobalHeap*)DAT_146577eb0)->Free(this);
    return this;
}
}   // namespace f4m_14216dff0
