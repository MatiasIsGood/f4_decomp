// src/f4staging/f4blk_1420b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420be050
namespace f4m_1420be050 {
// src: PC_PDB_2019 0x1420be050

extern "C" void FUN_1420c6890(void* p);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Class {
public:
    unsigned char pad[0x40];
    void* ParentClass;
    void* pPrototype;
};

class Value {
public:
    unsigned long Flags;                      // +0x00
    struct Extra { unsigned int refCount; } * Bonus;  // +0x08
    struct VU {
        void* pObject;
        unsigned long long high;
        VU(void* p) : pObject(p) {}
    } value;                                  // +0x10

    void Pick(Class* v);
};

struct ReleaseVTable {
    void* slots[12];
    void (*release)(void* obj, void* extra);
};
struct ReleaseHost { ReleaseVTable* vt; };
extern ReleaseHost* DAT_146577eb0;

void Value::Pick(Class* v)
{
    if ((int)(Flags & 0x1F) > 9)
    {
        if (((unsigned char)(Flags >> 9) & 1) != 0)
        {
            Extra* e = Bonus;
            if (--e->refCount == 0)
                DAT_146577eb0->vt->release(DAT_146577eb0, e);
            Bonus = 0;
            value.pObject = 0;
            value.high = 0;
            Flags &= ~(0x1Fu | 0x200u);
        }
        else
            FUN_1420c6890(this);
    }
    Flags &= ~0x12u;
    Flags |= 0xDu;
    value = VU(v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420be050

// @f4 0x1420be0d0
namespace f4m_1420be0d0 {
// src: PC_PDB_2019 0x1420be0d0
// Scaleform::GFx::AS3::Value::Pick(Scaleform::GFx::AS3::Object* v)

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value
{
public:
    struct Extra
    {
        unsigned long RefCount;
    };
    struct VU
    {
        unsigned long long lo;
        unsigned long long hi;
    };

    unsigned long Flags;
    Extra* Bonus;
    VU value;
};

}}}

class ReleaseManager
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(void* p) = 0;
};

extern "C" ReleaseManager* DAT_146577eb0;
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* v);

void FUN_1420be0d0(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Object* v)
{
    using namespace Scaleform::GFx::AS3;
    unsigned long flags = self->Flags;
    int kind = (int)(flags & 0x1f);
    if (kind > 9)
    {
        bool isextra = ((flags >> 9) & 1) != 0;
        if (isextra)
        {
            Value::Extra* extra = self->Bonus;
            if (--extra->RefCount == 0)
                DAT_146577eb0->Release(extra);
            self->Bonus = 0;
            self->value.lo = 0;
            self->value.hi = 0;
            self->Flags &= 0xfffffde0;
        }
        else
        {
            FUN_1420c6890(self);
        }
    }
    self->Flags &= 0xffffffec;
    self->Flags |= 0xc;
    Value::VU pending;
    pending.lo = (unsigned long long)v;
    memcpy(&self->value, &pending, sizeof(pending));
}
}   // namespace f4m_1420be0d0

// @f4 0x1420be300
namespace f4m_1420be300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object2* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    int m0;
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

struct Object4
{
    uint8_t pad0[0x40];
    Object5* m40;
};

struct Object5
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern Object3* DAT_146577eb0;
void FUN_1420c6890(void*);

void FUN_1420be300(Object4* apArg1, Object* apArg2)
{
    uint32_t flags = apArg2->m0;
    if (((int)(flags & 0x1f)) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            void* value = apArg2->m8;
            if (--apArg2->m8->m0 == 0)
            {
                DAT_146577eb0->vf12(value);
            }
            apArg2->m8 = 0;
            apArg2->m0 &= -0x220;
            apArg2->m10 = 0;
            apArg2->m18 = 0;
        }
        else
        {
            FUN_1420c6890(apArg2);
        }
    }
    Object5* value6 = apArg1->m40;
    apArg2->m0 = value6->m0;
    apArg2->m8 = (Object2*)value6->m8;
    apArg2->m10 = value6->m10;
    apArg2->m18 = value6->m18;
    (*(__int64*)&apArg1->m40) += -0x20;
}
}   // namespace f4m_1420be300

// @f4 0x1420be3f0
namespace f4m_1420be3f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

// Object is the reference-counted AS3 object the Value is made to reference.
class Object {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

} // namespace Instances

struct Value {
    struct VU {
        unsigned long long low;
        unsigned long long high;
    };

    unsigned long Flags;
    unsigned long unk04;
    unsigned long long Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420be3f0
// Makes this Value reference v without a type check.
void FUN_1420be3f0(Value* self, Instances::Object* v)
{
    self->Flags = (self->Flags & ~0x12u) | 0xDu;
    Value::VU tmp;
    tmp.low = (unsigned long long)v;
    self->value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420be3f0

// @f4 0x1420be410
namespace f4m_1420be410 {
union VU
{
    void*            pObject;
    unsigned __int64 q[2];
};

class Value
{
public:
    void PickUnsafe(void* v);

    unsigned long m_flags;   // 0x00
    uint8_t       m_pad[0x0C];  // 0x04
    VU            m_value;   // 0x10
};

void Value::PickUnsafe(void* v)
{
    m_flags = (m_flags & ~0x13ul) | 0x0Cul;
    VU value;
    value.pObject = v;
    m_value = value;
}
}   // namespace f4m_1420be410

// @f4 0x1420be4f0
namespace f4m_1420be4f0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1420be4f0()
{
    return false;
}
}   // namespace f4m_1420be4f0

// @f4 0x1420be500
namespace f4m_1420be500 {
struct Handler_1420be500
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual bool unk30(void* arg, uint8_t flag, void* owner);
};

struct Owner_1420be500
{
    uint8_t unk000[0xc8];
    Handler_1420be500* handler;   
    void* unkD0;                  
};

bool FUN_1422667c0(void* object, void* arg, uint8_t flag, void* owner);

bool FUN_1420be500(Owner_1420be500* self, void* arg, uint8_t flag)
{
    void* object = self->unkD0;
    if (object != 0)
    {
        if (FUN_1422667c0(object, arg, flag & 1, self))
            return true;
    }
    return self->handler->unk30(arg, flag & 1, self);
}
}   // namespace f4m_1420be500

// @f4 0x1420be670
namespace f4m_1420be670 {
extern void FUN_1420ca9b0(uint64_t, uint64_t);

uint64_t FUN_1420be670(int64_t *argument1)
{
  uint64_t value1;

  value1 = *(uint64_t *)(*argument1 + -8 + argument1[1] * 8);
  FUN_1420ca9b0((uint64_t)(argument1), (uint64_t)(argument1[1] + -1));
  return value1;
}
}   // namespace f4m_1420be670

// @f4 0x1420be6a0
namespace f4m_1420be6a0 {
// src: PC_PDB_2019 0x1420be6a0
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual void Fn10();
    virtual void Fn11();
    virtual void Free(void* ptr); // slot 12
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakRef = 0x200, kThunkFunction = 9 };
    int GetKind() const { return Flags & kKindMask; }
    bool IsGarbageCollectable() const { return (char)GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void FUN_1420c6890(); // Value::ReleaseInternal
    void ReleaseWeakRef()
    {
        WeakProxy* pProxy = pWeakProxy;
        if (--pProxy->RefCount == 0)
            DAT_146577eb0->Free(pProxy);
        Flags &= ~(kWeakRef | kKindMask);
        pWeakProxy = 0;
        pValue1 = 0;
        pValue2 = 0;
    }
    void Release()
    {
        unsigned int uiFlags = Flags;
        if ((int)(uiFlags & kKindMask) > kThunkFunction)
        {
            unsigned char ucWeak = (unsigned char)(uiFlags >> 9);
            if (ucWeak & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
    unsigned int Flags;      // +0x00
    WeakProxy* pWeakProxy;   // +0x08 (Bonus)
    void* pValue1;           // +0x10
    void* pValue2;           // +0x18
};

class VSBase
{
public:
    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
    void PopBack2();
    Value* pCurrent;
    Value* pStack;
};

void VSBase::PopBack2()
{
    PopBack();
    PopBack();
}

} } }
}   // namespace f4m_1420be6a0

// @f4 0x1420be760
namespace f4m_1420be760 {
void FUN_1420cb400(void* self, void* arg, uint64_t count);

struct Object_1420be760
{
    void** items;      
    uint64_t size;     
};

void FUN_1420be760(Object_1420be760* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    uint64_t removed = oldSize - newSize;

    FUN_1420cb400(self, self, removed);

    if (removed > oldSize)
    {
        void** slot = &self->items[oldSize];
        uint64_t remaining = removed - oldSize;
        while (remaining != 0)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace f4m_1420be760

// @f4 0x1420be7d0
namespace f4m_1420be7d0 {
void FUN_1420cbf50(void* self, uint64_t newSize, uint64_t count);

struct Element_1420be7d0 {
    uint32_t unk00;      
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
};

struct Container_1420be7d0 {
    Element_1420be7d0* data;   
    uint64_t size;             
    uint64_t unk10;            
    uint64_t unk18;            
};

void FUN_1420be7d0(Container_1420be7d0* container, uint64_t newSize)
{
    uint64_t oldSize = container->size;
    uint64_t removed = oldSize - newSize;

    FUN_1420cbf50(container, container->unk18, removed);

    if (removed > oldSize)
    {
        Element_1420be7d0* element = container->data + oldSize;
        uint64_t remaining = removed - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element != 0)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
                --remaining;
            } while (remaining != 0);
        }
    }
}
}   // namespace f4m_1420be7d0

// @f4 0x1420be850
namespace f4m_1420be850 {
extern void FUN_14206bb00(uint64_t);

void FUN_1420be850(int64_t argument1)
{
  uint64_t value1;

  if (*(int64_t *)(argument1 + 8) != 0) {
    value1 = *(int64_t *)(argument1 + 8) - 1;
    FUN_14206bb00((uint64_t)((uint64_t)((uint32_t)value1 & 0x3f) * 0x88 +
                  *(int64_t *)(*(int64_t *)(argument1 + 0x20) + (value1 >> 6) * 8)));
    *(int64_t *)(argument1 + 8) = *(int64_t *)(argument1 + 8) + -1;
  }
  return;
}
}   // namespace f4m_1420be850

// @f4 0x1420be890
namespace f4m_1420be890 {
namespace Scaleform { namespace GFx {

class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    uint64_t mValue;
    uint64_t DataAux;
    class ObjectInterface
    {
    public:
        bool PopBack(void* pdata, Value* pval);
        char pad00[8];
        struct MovieImpl* pMovieRoot;       // 0x08
    };
protected:
    void ReleaseManagedValue();
public:
    bool IsManaged() const { return (Type >> 6) & 1; }
    void CleanUp() { if (IsManaged()) ReleaseManagedValue(); Type = 0; }
};

namespace AS3 {

class Value { public: char data[32]; };

class MovieRoot
{
public:
    void ASValue2GFxValue(const Value& value, GFx::Value* pdest) const;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(uint64_t index) const;
    void Resize(uint64_t newSize);
    int Size;
};
}

}

struct MovieImpl
{
    char pad00[0x18];
    AS3::MovieRoot* pAS3Root;               // 0x18
};

struct SparseHolder_1420be890
{
    char pad00[0x40];
    AS3::Impl::SparseArray array;           // 0x40
};

// src: PC_PDB_2019 0x1420be890
bool Value::ObjectInterface::PopBack(void* pdata, Value* pval)
{
    AS3::MovieRoot* pRoot = ((MovieImpl*)pMovieRoot)->pAS3Root;
    AS3::Impl::SparseArray& arr = ((SparseHolder_1420be890*)pdata)->array;
    int size = arr.Size;
    if (size <= 0)
    {
        if (pval)
            pval->CleanUp();
        return false;
    }
    if (pval)
        pRoot->ASValue2GFxValue(arr.At(size - 1), pval);
    arr.Resize(size - 1);
    return true;
}

} }
}   // namespace f4m_1420be890

// @f4 0x1420be930
namespace f4m_1420be930 {
class Allocator_1420be930
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420be930* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void FUN_1420c6890(Value* value);

struct VM;

struct ValueStack
{
    Value* pCurrent;        // 0x00
};

class StackReader
{
public:
    void PopBack();

    VM& VMRef;              // 0x00
    ValueStack& OpStack;    // 0x08
};

// src: PC_PDB_2019 0x1420be930
void StackReader::PopBack()
{
    ValueStack& stack = OpStack;
    Value* v = stack.pCurrent;
    uint32_t f = v->flags;
    if (Value::Kind(f) > 9)
    {
        if (Value::IsOwned(f))
        {
            int* shared = v->shared;
            if (--*shared == 0)
                DAT_146577eb0->Free(shared);
            v->flags &= 0xfffffde0;
            v->shared = 0;
            v->second = 0;
            v->third = 0;
        }
        else
        {
            FUN_1420c6890(v);
        }
    }
    stack.pCurrent--;
}

} } }
}   // namespace f4m_1420be930

// @f4 0x1420be9b0
namespace f4m_1420be9b0 {
class Allocator_1420be9b0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420be9b0* DAT_146577eb0;

struct Value_1420be9b0
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18
};

void FUN_1420c6890(Value_1420be9b0* value);

struct VSBase_1420be9b0
{
    Value_1420be9b0* pCurrent;  // 0
    Value_1420be9b0* pStack;    // 8

    void PopBack(unsigned int n);
};

// src: PC_PDB_2019 0x1420be9b0
void VSBase_1420be9b0::PopBack(unsigned int n)
{
    while (n)
    {
        Value_1420be9b0* v = pCurrent;
        n--;
        uint32_t f = v->flags;
        if (Value_1420be9b0::Kind(f) > 9)
        {
            if (Value_1420be9b0::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    DAT_146577eb0->Free(shared);
                v->flags &= 0xfffffde0;
                v->shared = 0;
                v->second = 0;
                v->third = 0;
            }
            else
            {
                FUN_1420c6890(v);
            }
        }
        pCurrent--;
    }
}
}   // namespace f4m_1420be9b0

// @f4 0x1420bea50
namespace f4m_1420bea50 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 DAT_146577eb0;
__int64 FUN_1420c6890(__int64);

__int64 FUN_1420bea50(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr = *(__int64*)obj;
    unsigned int value = *(int*)ptr;
    __int64 result = value & 31;
    if ((char)(unsigned char)result > 9) {
        if (((unsigned char)(value >> 9) & 1) != 0) {
            ptr2 = *(__int64*)((char*)ptr + 8);
            *(int*)ptr2 -= 1;
            if (*(int*)ptr2 == 0) {
                ((VObject*)DAT_146577eb0)->Unk_0C(ptr2);
            }
            *(int*)ptr &= -544;
            *(__int64*)((char*)ptr + 8) = 0;
            *(__int64*)((char*)ptr + 0x10) = 0;
            *(__int64*)((char*)ptr + 0x18) = 0;
            *(__int64*)obj += (__int64)-32;
            return (int)(__int64)(unsigned int)0;
        }
        result = FUN_1420c6890(ptr);
    }
    *(__int64*)obj += (__int64)-32;
    return result;
}
}   // namespace f4m_1420bea50

// @f4 0x1420bead0
namespace f4m_1420bead0 {
// void Scaleform::GFx::AS3::Tracer::PopNewOpCode()
// src: PC_PDB_2019 0x1420bead0
struct ArrayDH_1420bead0
{
    unsigned __int64* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void* pHeap;
    void FUN_1420ca9b0(unsigned __int64 newSize); // ArrayDataDH<UPInt>::Resize
    unsigned __int64 Back() const { return Data[Size - 1]; }
    void PopBack() { FUN_1420ca9b0(Size - 1); }
};

struct ArrayLH_1420bead0
{
    void FUN_1420ca7a0(unsigned __int64 newSize); // ArrayData<UPInt>::Resize
};

struct Code_1420bead0
{
    void* pad;
    ArrayLH_1420bead0 Ops;
};

struct Tracer_1420bead0
{
    char pad[0x28];
    Code_1420bead0* pCode;
    char pad2[0x88 - 0x30];
    ArrayDH_1420bead0 NewOpCodePos;
    void FUN_1420bead0();
};

void Tracer_1420bead0::FUN_1420bead0()
{
    unsigned __int64 pos = NewOpCodePos.Back();
    NewOpCodePos.PopBack();
    pCode->Ops.FUN_1420ca7a0(pos);
}
}   // namespace f4m_1420bead0

// @f4 0x1420beb20
namespace f4m_1420beb20 {
struct Scaleform__GFx__AS3__Value
{
    uint8_t pad0[0x20];
};

struct Scaleform__ArrayDataBase_Value
{
    Scaleform__GFx__AS3__Value* Data;
    uint8_t pad8[0x10];
    uint64_t Size;
};

extern "C" void FUN_1420cbf50(void* array, const void* src, unsigned __int64 count);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace TR
{

class State
{
public:
    void PopOp(unsigned __int64 count);

private:
    uint8_t pad0[0x38];
    Scaleform__ArrayDataBase_Value OpStack;
    uint8_t pad70[0x40];
};

}
}
}
}

// src: PC_PDB_2019 0x1420beb20
void Scaleform::GFx::AS3::TR::State::PopOp(unsigned __int64 count)
{
    void* opStack = (uint8_t*)this + 0x38;
    unsigned __int64 oldSize = *(unsigned __int64*)((uint8_t*)this + 0x40);
    unsigned __int64 removed = oldSize - count;
    FUN_1420cbf50(opStack, *(void**)((uint8_t*)opStack + 0x18), removed);
    if (removed > oldSize)
    {
        Scaleform__GFx__AS3__Value* value = *(Scaleform__GFx__AS3__Value**)opStack + oldSize;
        unsigned __int64 index = removed - oldSize;
        if (index != 0)
        {
            do
            {
                if (value != 0)
                {
                    *(int*)value = 0;
                    *(unsigned __int64*)((uint8_t*)value + 8) = 0;
                }
                value = (Scaleform__GFx__AS3__Value*)((uint8_t*)value + 0x20);
                --index;
            } while (index != 0);
        }
    }
}
}   // namespace f4m_1420beb20

// @f4 0x1420beb90
namespace f4m_1420beb90 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void FUN_1420be580(void*, void*);

void* FUN_1420beb90(Object* apArg1, void* apArg2)
{
    FUN_1420be580(&apArg1->m38, apArg2);
    return apArg2;
}
}   // namespace f4m_1420beb90

// @f4 0x1420bebb0
namespace f4m_1420bebb0 {
namespace Scaleform {

class MemoryHeap {
public:
    // Slots 0x00-0x58 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void Free(void*);   // 60
};
namespace Memory {
extern MemoryHeap* DAT_146577eb0; // Global heap.
}

namespace GFx { namespace AS3 {

class WeakProxy {
public:
    unsigned long refCount;
};

class Value {
    union Extra {
        WeakProxy* proxy;
    };
    struct VU {
        uint64_t first;
        uint64_t second;
    };
    unsigned long Flags;
    Extra Bonus;
    VU value;

    void ReleaseInternal();

public:
    void Swap(Value& other)
    {
        unsigned long savedFlags = other.Flags;
        Extra savedBonus = other.Bonus;
        VU savedValue = other.value;
        other.Flags = Flags;
        other.Bonus = Bonus;
        other.value = value;
        value = savedValue;
        Flags = savedFlags;
        Bonus = savedBonus;
    }

    ~Value()
    {
        unsigned long flags = Flags;
        int kind = flags & 31;
        if (kind > 9) {
            bool weak = ((flags >> 9) & 1) != 0;
            if (weak) {
                WeakProxy* proxy = Bonus.proxy;
                if (--proxy->refCount == 0)
                    Memory::DAT_146577eb0->Free(proxy);
                Bonus.proxy = 0;
                Flags &= ~(512UL | 31UL);
                value.first = 0;
                value.second = 0;
            } else {
                ReleaseInternal();
            }
        }
    }
};

class VSBase {
protected:
    Value* top;
    Value* frameStart;
};

class ValueStack : public VSBase {
    // Page header names inferred from reservation and page-list operations.
    struct Page {
        unsigned short reservations;
        unsigned short capacity;
        Value* savedFrameStart;
        Value* savedTop;
        Page* next;
        Page* previous;
        Value values[1]; // Allocation extends this array to capacity elements.
    };
    Page* pCurrentPage;
public:
    void PopReserved(Value* current, bool retVal);
};

// src: PC_PDB_2019 0x1420bebb0
void ValueStack::PopReserved(Value* current, bool retVal)
{
    Value* first = pCurrentPage->values;
    if (current >= first && current < pCurrentPage->values + pCurrentPage->capacity) {
        if (retVal && top > current + retVal)
            top->Swap(*current);
        current += retVal;
        while (top > current) {
            top->~Value();
            --top;
        }
    } else {
        if (retVal && top >= first + retVal)
            top->Swap(*first);
        first += retVal;
        while (top >= first) {
            top->~Value();
            --top;
        }
    }
}
}}}
}   // namespace f4m_1420bebb0

// @f4 0x1420beda0
namespace f4m_1420beda0 {
void FUN_1420cbf50(void* array, uint64_t data, uint64_t count);

struct Element_1420beda0
{
    uint32_t unk00;   
    uint32_t unk04;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
};

struct Object_1420beda0
{
    Element_1420beda0* data;   
    uint64_t size;             
    uint64_t unk10;            
    uint64_t unk18;            
    uint64_t unk20;            
};

struct Owner_1420beda0
{
    uint8_t unk00[0x58];
    Object_1420beda0 array;     
};

void FUN_1420beda0(Owner_1420beda0* owner, uint64_t index)
{
    Object_1420beda0* array = &owner->array;
    uint64_t oldSize = array->size;
    uint64_t newSize = oldSize - index;

    FUN_1420cbf50(array, array->unk18, newSize);

    if (newSize > oldSize)
    {
        Element_1420beda0* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace f4m_1420beda0

// @f4 0x1420bee30
namespace f4m_1420bee30 {
// src: PC_PDB_2019 0x1420bee30
// Scaleform::GFx::AS3::Class::PostInit

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

class Object
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void PostInit(unsigned int argc, const Value* argv);
};

class Class : public Object
{
public:
    virtual void reservedSlot();
    virtual void PostInit(const Value& _this, unsigned int argc, const Value* argv) const;
};

class Value
{
public:
    Object* GetObject() const
    {
        return m_object;
    }

private:
    unsigned long m_flags;      // 0x00
    unsigned int m_bonusFlags;  // 0x04
    void* m_bonus;              // 0x08
    Object* m_object;           // 0x10
};

} } } // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Class::PostInit(const Scaleform::GFx::AS3::Value& _this, unsigned int argc,
                                          const Scaleform::GFx::AS3::Value* argv) const
{
    _this.GetObject()->PostInit(argc, argv);
}
}   // namespace f4m_1420bee30

// @f4 0x1420beef0
namespace f4m_1420beef0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;    // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void* Alloc(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
};

namespace GFx {
class MovieImpl {
public:
    struct ReturnValueHolder
    {
        char* PreAllocateBuffer(unsigned int size);

        char* CharBuffer;               // 0x00
        unsigned int CharBufferSize;    // 0x08
    };
};

// src: PC_PDB_2019 0x1420beef0
char* MovieImpl::ReturnValueHolder::PreAllocateBuffer(unsigned int size)
{
    size = (size + 4095) & ~4095u;
    if (CharBufferSize < size || (CharBufferSize > size && CharBufferSize - size > 4096))
    {
        if (CharBuffer)
            CharBuffer = (char*)Memory::Realloc(CharBuffer, size);
        else
            CharBuffer = (char*)Memory::Alloc(size);
        CharBufferSize = size;
    }
    return CharBuffer;
}

}}
}   // namespace f4m_1420beef0

// @f4 0x1420bef60
namespace f4m_1420bef60 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    explicit CheckResult(bool r) : Result(r) {}
};

class Class {
public:
    virtual CheckResult PreInit(const Value& value) const;
};

// src: PC_PDB_2019 0x1420bef60
CheckResult Class::PreInit(const Value& value) const
{
    return CheckResult(true);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420bef60

// @f4 0x1420bef70
namespace f4m_1420bef70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0xc8];
    Object4* mc8; // +0xc8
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
    virtual void vf8(void*, void*);
};


void* FUN_1420bef70(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m28->mc8->vf8(apArg2, apArg3->m10);
    return apArg2;
}
}   // namespace f4m_1420bef70

// @f4 0x1420befb0
namespace f4m_1420befb0 {
struct Node_1420befb0 {
    Node_1420befb0* next;     
    Node_1420befb0* prev;     
    uint64_t unk10;           
};

struct List_1420befb0 {
    uint8_t unk00[0xa8];
    uint32_t count;           
};

Node_1420befb0* FUN_1420a8f70();

void FUN_1420befb0(List_1420befb0* list, int32_t index)
{
    Node_1420befb0* node = FUN_1420a8f70();
    int64_t slot = (int64_t)index * 3;

    Node_1420befb0** base = (Node_1420befb0**)((uint8_t*)list + slot * 8);
    node->next = base[0];
    base[0] = node;
    if (base[1] == 0)
        base[1] = node;
    if (node->next == 0)
        base[2] = node;
    list->count++;
}
}   // namespace f4m_1420befb0
