// src/f4staging/f4blk_1420e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1420e70e0
namespace f4m_1420e70e0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

enum Boolean3
{
    kUndefined = 0,
    kFalse = 1,
    kTrue = 2
};

CheckResult AbstractLessThan(Boolean3& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                DAT_146577eb0->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            FUN_1420c6890(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifngt(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e70e0
int VM::exec_ifngt(long v)
{
    Boolean3 result;
    long branch = 0;
    if (AbstractLessThan(result, OpStack.Top0(), OpStack.Top1()).Result)
    {
        if (result != kFalse)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace f4m_1420e70e0

// @f4 0x1420e71f0
namespace f4m_1420e71f0 {
class Allocator_1420e71f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_1420e71f0* DAT_146577eb0;

struct Value_1420e71f0
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

void FUN_1420c6890(Value_1420e71f0* value);


bool* FUN_142078dc0(uint8_t* out, int* kind, Value_1420e71f0* first, Value_1420e71f0* second);

struct Stack_1420e71f0
{
    char pad00[0x40];
    Value_1420e71f0* top;   // 0x40

    uint32_t FUN_1420e71f0(uint32_t param);
};

uint32_t Stack_1420e71f0::FUN_1420e71f0(uint32_t param)
{
    int kind;
    uint8_t tmp;
    uint32_t result = 0;
    Value_1420e71f0* last = top;
    if (*FUN_142078dc0(&tmp, &kind, last, last - 1) != 0)
    {
        if (kind != 2)
            result = param;
    }
    int n = 2;
    do
    {
        Value_1420e71f0* v = top;
        --n;
        uint32_t f = v->flags;
        if (Value_1420e71f0::Kind(f) > 9)
        {
            if (Value_1420e71f0::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    DAT_146577eb0->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                FUN_1420c6890(v);
            }
        }
        --top;
    } while (n != 0);
    return result;
}
}   // namespace f4m_1420e71f0

// @f4 0x1420e7300
namespace f4m_1420e7300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object3* m40;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    unsigned int m0;
};

struct Object5
{
    uint8_t pad0[0x60];
    void* m60;
};

extern Object5* DAT_146577eb0;
Object2* FUN_142078dc0(void*, void*, void*, void*);
void FUN_1420c6890(Object3* a);

int32_t FUN_1420e7300(Object* apArg1, int apArg2)
{
    int tmp;
    char tmp2;
    int value2 = 0;
    Object2* result = (Object2*)(FUN_142078dc0(&tmp2, &tmp, (uint8_t*)apArg1->m40 - 0x20, apArg1->m40));
    if (result->m0 != 0)
    {
        value2 = (tmp != 1 ? apArg2 : 0);
    }
    int cur = 2;
    do
    {
        Object3* value12 = apArg1->m40;
        cur = cur - 1;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if ((((uint8_t)(value12->m0 >> 9) & 1)) != 0)
            {
                Object4* value7 = value12->m8;
                if (--value7->m0 == 0)
                {
                    Object5* mgr = DAT_146577eb0;
                    void* vtbl = *(void**)mgr;
                    ((void (__stdcall*)(Object5*, void*))(*(void***)((uint8_t*)vtbl + 0x60)))(mgr, value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                FUN_1420c6890(value12);
            }
        }
        (*(__int64*)&apArg1->m40) += -0x20;
    } while (cur != 0);
    return value2;
}
}   // namespace f4m_1420e7300

// @f4 0x1420e7410
namespace f4m_1420e7410 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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

struct Object2
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object4
{
    void* m0;
};

extern Object* DAT_146577eb0;
bool FUN_1420d6340(Object4*, Object4*);
void FUN_1420c6890(void*);

int FUN_1420e7410(Object3* apArg1, int apArg2)
{
    Object2* value = (Object2*)apArg1->m40;
    bool result = FUN_1420d6340((Object4*)value, (Object4*)((uint8_t*)value - 0x20));
    int result2 = 0;
    if (result)
    {
        result2 = apArg2;
    }
    unsigned int flags = value->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            void* value4 = value->m8;
            if (--(*(int*)value->m8) == 0)
            {
                DAT_146577eb0->vf12(value4);
            }
            (&value->m0)[0] &= -0x220;
            (&value->m8)[0] = 0;
            (&value->m10)[0] = 0;
            (&value->m18)[0] = 0;
        }
        else
        {
            FUN_1420c6890(value);
        }
    }
    apArg1->m40 = (void*)((uint8_t*)apArg1->m40 - 0x20);
    Object2* value6 = (Object2*)apArg1->m40;
    unsigned int flags2 = value6->m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        if (((uint8_t)(flags2 >> 9) & 1) != 0)
        {
            void* value8 = value6->m8;
            if (--(*(int*)value6->m8) == 0)
            {
                DAT_146577eb0->vf12(value8);
            }
            (&value6->m0)[0] &= -0x220;
            (&value6->m8)[0] = 0;
            (&value6->m10)[0] = 0;
            (&value6->m18)[0] = 0;
        }
        else
        {
            FUN_1420c6890(value6);
        }
    }
    apArg1->m40 = (void*)((uint8_t*)apArg1->m40 - 0x20);
    return result2;
}
}   // namespace f4m_1420e7410

// @f4 0x1420e7500
namespace f4m_1420e7500 {
// The global memory heap; only the free slot is used here.
class MemoryHeap_1420e7500
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);    // 0x60
};

extern MemoryHeap_1420e7500* DAT_146577eb0;

struct WeakProxy_1420e7500
{
    int32_t refCount;
};

// A script value: kind in the low five bits of flags, bit 9 marks a weak reference.
struct Value_1420e7500
{
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    enum KindType { kLastPlainKind = 9 };

    ~Value_1420e7500() { Release(); }

    KindType GetKind() const { return (KindType)(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    void FUN_1420c6890();               // releases a strong reference

    void ReleaseWeakRef()
    {
        WeakProxy_1420e7500* proxy = weakProxy;
        if (--proxy->refCount == 0)
            DAT_146577eb0->Free(proxy);
        flags &= ~(kKindMask | kWeakRef);
        weakProxy = 0;
        value0 = 0;
        value1 = 0;
    }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }

    uint32_t flags;
    WeakProxy_1420e7500* weakProxy;     // 0x08
    uint64_t value0;                    // 0x10
    uint64_t value1;                    // 0x18
};

bool FUN_1420d6340(const Value_1420e7500* left, const Value_1420e7500* right);

struct ValueStack_1420e7500
{
    uint32_t FUN_1420e7500(uint32_t result);

    char pad00[0x40];
    Value_1420e7500* top;               // 0x40
};

// Compares the top two values, pops both, and returns result when FUN_1420d6340 reports false for them, else 0.
uint32_t ValueStack_1420e7500::FUN_1420e7500(uint32_t result)
{
    Value_1420e7500* last = top;
    uint32_t answer = 0;
    if (!FUN_1420d6340(last, last - 1))
        answer = result;
    last->~Value_1420e7500();
    --top;
    top->~Value_1420e7500();
    --top;
    return answer;
}
}   // namespace f4m_1420e7500

// @f4 0x1420e75f0
namespace f4m_1420e75f0 {
uint64_t FUN_142086f10(uint64_t);
uint64_t FUN_1420ce7d0(uint64_t, uint32_t);

uint32_t FUN_1420e75f0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult1 = FUN_142086f10(value1);
    FUN_1420ce7d0(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x40) + 0xffffffffffffffe0ULL);
    return (static_cast<uint8_t>(static_cast<uint32_t>(value4)) == 1) ? arg2 : 0;
}
}   // namespace f4m_1420e75f0

// @f4 0x1420e7940
namespace f4m_1420e7940 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double __cdecl POSITIVE_ZERO();
    double __cdecl POSITIVE_INFINITY();
}

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4
    };

    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* pWeak;        // +0x08
    union {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    };                  // +0x10
    void* V2;           // +0x18

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    void SetNumber(double v);

    CheckResult Convert2Number(double& result) const {
        KindType k = GetKind();
        switch (k) {
        case kUndefined:
            result = NumberUtil::POSITIVE_INFINITY();
            break;
        case kBoolean:
            result = VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            result = static_cast<double>(VInt);
            break;
        case kUInt:
            result = static_cast<double>(VUInt);
            break;
        case kNumber:
            result = VNumber;
            break;
        default:
            return Convert2NumberInternal(result, k);
        }
        return true;
    }

private:
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
};

struct VM_1420e7940 {
    char pad00[0x68];
    Value* Registers; // +0x68

    void exec_inclocal_1420e7940(unsigned int reg);
};

void VM_1420e7940::exec_inclocal_1420e7940(unsigned int reg) {
    Value& v = Registers[reg];
    double num;
    if (v.Convert2Number(num)) {
        v.SetNumber(num + 1.0);
    }
}

}
}
}
}   // namespace f4m_1420e7940

// @f4 0x1420e79f0
namespace f4m_1420e79f0 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c4800(Object*, unsigned int, unsigned __int64, unsigned int, unsigned int);

void FUN_1420e79f0(Object* apThis, unsigned int auiArg1)
{
	Type3_28* v0 = apThis->p0->p20->p28;
	FUN_1420c4800(apThis, 0xc2, apThis->p0->p20->p28->p28->p200->uc8, 0xa, (unsigned int)auiArg1);
}
}   // namespace f4m_1420e79f0

// @f4 0x1420e7a30
namespace f4m_1420e7a30 {
// One 32-byte record in the table held by the owning object.
struct Record {
    uint32_t f00, f04, f08, f0c;
    uint32_t count; // offset 0x10
    uint32_t f14, f18, f1c;
};

struct Owner {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58, f60;
    Record* field68; // offset 0x68
};

extern "C" char* FUN_142087060(Record* elem, bool* out1, uint32_t* out2);
extern "C" void FUN_1420d21f0(Record* elem, uint32_t value);

void FUN_1420e7a30(Owner* self, uint32_t index) {
    Record* elem = self->field68 + index;
    bool out1;
    uint32_t out2;
    if (*FUN_142087060(elem, &out1, &out2) != 0) {
        FUN_1420d21f0(elem, out2);
        ++elem->count;
    }
}
}   // namespace f4m_1420e7a30

// @f4 0x1420e7ab0
namespace f4m_1420e7ab0 {
uint64_t FUN_142087300(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1420d0e90(uint64_t, double);

uint64_t FUN_1420e7ab0(uint64_t arg1)
{
    uint8_t outputValue1;
    double outputValue2;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult231 = FUN_142087300(value61, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const double value351 = outputValue2;
        const uint64_t callResult441 = FUN_1420d0e90(value61, value351);
        const double value491 = *reinterpret_cast<const double*>(value61 + 0x10);
        const double value541 = 1.0;
        *reinterpret_cast<double*>(value61 + 0x10) = (value491 + value541);
        return callResult441;
    }
}
}   // namespace f4m_1420e7ab0

// @f4 0x1420e7b00
namespace f4m_1420e7b00 {
struct Object;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void FUN_1420c48f0(Object*, unsigned int, unsigned __int64, unsigned int);

void FUN_1420e7b00(Object* apThis)
{
	FUN_1420c48f0(apThis, 0xc0, apThis->p0->p20->p28->p28->p200->uc8, 0x98);
}
}   // namespace f4m_1420e7b00

// @f4 0x1420e7b30
namespace f4m_1420e7b30 {
// The looked-up node; the counter is at +0x10.  src: reasoned name
struct Sub
{
    uint8_t  pad00[0x10];
    uint32_t field10;   // +0x10
};

// The owning object.  src: reasoned name
struct Object
{
    uint8_t pad00[0x40];
    Sub*    field40;   // +0x40
};

// Looks the value up, writing a found flag and the value; returns the flag.
// src: reasoned name
extern "C" bool* FUN_142087060(Sub* p, bool* found, uint32_t* value);
// Applies the looked-up value.  src: reasoned name
extern "C" void FUN_1420d21f0(Sub* p, uint32_t value);

// Looks up and applies the value.  src: reasoned name
void FUN_1420e7b30(Object* self)
{
    Sub* p = self->field40;
    bool found;
    uint32_t value;
    if (!*FUN_142087060(p, &found, &value))
        return;

    FUN_1420d21f0(p, value);
    p->field10++;
}
}   // namespace f4m_1420e7b30
