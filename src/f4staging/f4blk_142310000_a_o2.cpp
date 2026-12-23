// src/f4staging/f4blk_142310000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>

// @f4 0x14231a0b0
namespace f4m_14231a0b0 {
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

struct TableData_14231a0b0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_14231a0b0* data;
};

void FUN_14231a0b0(TableOwner* owner)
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
}   // namespace f4m_14231a0b0

// @f4 0x14231a110
namespace f4m_14231a110 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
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
    virtual Object2* vf14(void*, int, void*);
};

struct Object2
{
    void* m0;
    volatile unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned char m18;
    __forceinline Object2(const Object2& rhs_) : m0(rhs_.m0), m8(rhs_.m8), m10(rhs_.m10), m18(rhs_.m18) { memcpy(padc, rhs_.padc, sizeof(padc)); }
    Object2() {}
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
    unsigned char m18;
    Object3& operator=(const Object3& rhs_) { m10 = rhs_.m10; m18 = rhs_.m18; memcpy(pad0, rhs_.pad0, sizeof(pad0)); return *this; }
    Object2* FUN_14231a110();
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eba650[];
extern unsigned char DAT_142eca500[];

Object2* Object3::FUN_14231a110()
{
    int tmp;
    tmp = 0x47;
    Object2* result = DAT_146577eb0->vf14(this, 0x20, &tmp);
    if (0 != result)
    {
        (&result->m0)[0] = DAT_142d274a0;
        result->m8 = 1;
        result->m0 = DAT_142eba650;
        result->m10 = this->m10;
        result->m18 = this->m18;
        result->m0 = DAT_142eca500;
        return result;
    }
    return 0;
}
}   // namespace f4m_14231a110

// @f4 0x14231a190
namespace f4m_14231a190 {
class DispatchInterface14231a190_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t, uint64_t) = 0;
};
uint64_t FUN_142318bc0(uint64_t, uint64_t);

extern uint64_t DAT_146577eb0;

uint64_t FUN_14231a190(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value1 = DAT_146577eb0;
    outputValue1 = 0x47;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14231a190_29*>(value1)->Invoke(arg1, 0x50, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = FUN_142318bc0(callResult1, arg1);
        return callResult2;
    }
    return callResult1;
}
}   // namespace f4m_14231a190

// @f4 0x14231a330
namespace f4m_14231a330 {
// Returns zero.
int FUN_14231a330() { return 0; }
}   // namespace f4m_14231a330

// @f4 0x14231a340
namespace f4m_14231a340 {
// Returns zero.
int FUN_14231a340() { return 0; }
}   // namespace f4m_14231a340

// @f4 0x14231a350
namespace f4m_14231a350 {
// Returns zero.
int FUN_14231a350() { return 0; }
}   // namespace f4m_14231a350

// @f4 0x14231a360
namespace f4m_14231a360 {
void FUN_14231a370();

void FUN_14231a360(void)
{
    FUN_14231a370();
    return;
}
}   // namespace f4m_14231a360

// @f4 0x14231a370
namespace f4m_14231a370 {
// src: reasoned name — flag-mask normalizer. Copies the low ten flag bits into
// the result, with a combined-flag case for the pair of bits 1 and 2.
uint32_t NormalizeFlagMask(uint32_t flags) {
    uint32_t result = 0;
    if (flags & 1u) result = 1u;
    if (flags & 2u) result |= 2u;
    if (flags & 4u) result |= 4u;
    if ((flags & 6u) == 6u) result = 6u;
    if (flags & 0x10u) result |= 0x10u;
    if (flags & 0x20u) result |= 0x20u;
    if (flags & 0x40u) result |= 0x40u;
    if (flags & 0x80u) result |= 0x80u;
    if (flags & 0x100u) result |= 0x100u;
    if (flags & 0x200u) result |= 0x200u;
    if (flags & 8u) result |= 8u;
    return result;
}
}   // namespace f4m_14231a370

// @f4 0x14231a600
namespace f4m_14231a600 {
// Applies the arguments to the two payload pointers.  src: traced callee
extern "C" void FUN_14231a490(void* pFirst, void* pSecond, void* pArg,
                              unsigned char ucMode, void* pExtra);

// The object holding the two payload pointers.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x20];
    void* m_pField20;   // +0x20
    void* m_pField28;   // +0x28
};

// Runs the operation on the object's two payloads.  src: reasoned name
void FUN_14231a600(Self* self, void* pArg, uint8_t uMode, void* pExtra)
{
    FUN_14231a490(self->m_pField28, self->m_pField20, pArg, uMode, pExtra);
}
}   // namespace f4m_14231a600

// @f4 0x14231a650
namespace f4m_14231a650 {
struct VirtualClass
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
};

struct Inner
{
    uint8_t unknown000[0x10];
    VirtualClass unknown010;
};

struct Object
{
    uint8_t unknown000[0x20];
    Inner* unknown020;
};

Object* FUN_14231a650(Object* object, Object* source)
{
    object->unknown020->unknown010.unknown028();
    return source;
}
}   // namespace f4m_14231a650

// @f4 0x14231a770
namespace f4m_14231a770 {
extern "C" void FUN_14210ebf0(void*);
extern "C" void FUN_14210ec90(void*);

namespace Scaleform {
namespace Render {

struct ComplexFill {
    void AddRef() { FUN_14210ebf0(this); }
    void Release() { FUN_14210ec90(this); }
};

struct Ptr {
    ComplexFill* pObject;
    Ptr& operator=(const Ptr& other) {
        if (other.pObject) other.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = other.pObject;
        return *this;
    }
};

struct FillStyleType {
    unsigned long Color;
    Ptr pFill;
};

}
namespace GFx {

struct ShapeDataBase {
    virtual void reservedVirtual() {}
    unsigned char reserved[24];
};

class ConstShapeWithStyles : public ShapeDataBase {
    Render::FillStyleType* Styles;
    unsigned int FillStylesNum;
    unsigned int StrokeStylesNum;
    double bounds[4];
public:
    virtual void GetFillStyle(unsigned int idx, Render::FillStyleType* p) const;
};

}
}

// src: PC_PDB_2019 0x14231a770
void Scaleform::GFx::ConstShapeWithStyles::GetFillStyle(unsigned int idx, Scaleform::Render::FillStyleType* p) const
{
    p[0] = Styles[idx - 1];
}
}   // namespace f4m_14231a770

// @f4 0x14231a860
namespace f4m_14231a860 {
class Object_14231a860
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void Apply(void* target, float value);
};

void* FUN_14231a860(Object_14231a860* object, void* target)
{
    object->Apply(target, 0.0f);
    return target;
}
}   // namespace f4m_14231a860

// @f4 0x14231a950
namespace f4m_14231a950 {
int FUN_14231a950(void* self) { return 34048; }
}   // namespace f4m_14231a950

// @f4 0x14231a960
namespace f4m_14231a960 {
// FUN_14231a960: getter at offset 0x28 (src: reasoned from mov rax,[rcx+0x28]; ret).
struct Self14231a960 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long value;
};

long long FUN_14231a960(Self14231a960* self)
{
    return self->value;
}
}   // namespace f4m_14231a960

// @f4 0x14231a970
namespace f4m_14231a970 {
// FUN_14231a970: getter at offset 0x28 (src: reasoned from mov rax,[rcx+0x28]; ret).
struct Self14231a970 {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long value;
};

long long FUN_14231a970(Self14231a970* self)
{
    return self->value;
}
}   // namespace f4m_14231a970

// @f4 0x14231a980
namespace f4m_14231a980 {
// FUN_14231a980: getter at offset 0x8 (src: reasoned from mov rax,[rcx+0x8]; ret).
struct Self14231a980 {
    long long unk00;
    long long value;
};

long long FUN_14231a980(Self14231a980* self)
{
    return self->value;
}
}   // namespace f4m_14231a980

// @f4 0x14231a990
namespace f4m_14231a990 {
// Stand-in for the class this getter belongs to; only the field it reads is known.
class Unk14231a990 {
public:
    void* unk00;
    void* unk08;

    void* FUN_14231a990();
};

// Returns the pointer stored at offset 8.
void* Unk14231a990::FUN_14231a990()
{
    return unk08;
}
}   // namespace f4m_14231a990

// @f4 0x14231a9a0
namespace f4m_14231a9a0 {
namespace Scaleform {
namespace Render {
struct StrokeStyleType {
  StrokeStyleType& operator=(const StrokeStyleType& other);
};
}
}

struct ConstShapeWithStyles {
  uint64_t groups;
  uint32_t styleCount;
};

// Returns the stroke style at the given index through the caller's destination.
Scaleform::Render::StrokeStyleType& FUN_14231a9a0(const ConstShapeWithStyles* self,
                                                    uint32_t index,
                                                    Scaleform::Render::StrokeStyleType& dest)
{
  uint32_t count = *(const uint32_t*)((const char*)self + 0x28);
  return dest = *(Scaleform::Render::StrokeStyleType*)((uint64_t)(index - 1) * 0x28 +
                                                         (uint64_t)count * 0x10 +
                                                         *(const uint64_t*)((const char*)self + 0x20));
}
}   // namespace f4m_14231a9a0

// @f4 0x14231a9c0
namespace f4m_14231a9c0 {
// One entry of the 40-byte-stride table held by the owner below.
struct TableEntry {
    uint64_t field0;
    uint64_t field1;
    uint64_t field2;
    uint64_t field3;
    uint64_t field4;
};

// Owner whose table pointer lives at offset 0x28.
struct TableOwner {
    uint64_t header0;   // 0x00
    uint64_t header1;   // 0x08
    uint64_t header2;   // 0x10
    uint64_t header3;   // 0x18
    uint64_t header4;   // 0x20
    TableEntry* table;  // 0x28
};

// FUN_14231a9c0: returns the entry at the given index in the owner's table.
TableEntry* FUN_14231a9c0(TableOwner* owner, size_t index) {
    return &owner->table[index];
}
}   // namespace f4m_14231a9c0

// @f4 0x14231a9d0
namespace f4m_14231a9d0 {
struct Record_14231a9d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_14231a9d0(const Record_14231a9d0* record)
{
    return record->unk30;
}
}   // namespace f4m_14231a9d0

// @f4 0x14231a9e0
namespace f4m_14231a9e0 {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void* FUN_14231a9e0(Obj* self) { return self->m_value; }
}   // namespace f4m_14231a9e0

// @f4 0x14231a9f0
namespace f4m_14231a9f0 {
int FUN_14231a9f0(void* self) { return 1; }
}   // namespace f4m_14231a9f0

// @f4 0x14231aa00
namespace f4m_14231aa00 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x2c];
	unsigned int u44;
};



unsigned char FUN_14231aa00(Object* apThis)
{
	Type2_8* v0 = apThis->p0->p8;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u10 || v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231aa00

// @f4 0x14231aa20
namespace f4m_14231aa20 {
struct Object;
struct Type1_0;
struct Type2_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Type2_18
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x2c];
	unsigned int u44;
};



unsigned char FUN_14231aa20(Object* apThis)
{
	Type2_18* v0 = apThis->p0->p18;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u10 || v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231aa20

// @f4 0x14231aa40
namespace f4m_14231aa40 {
// Reads bits most significant first.
struct BitReader_14231aa40
{
    bool FUN_14231aa40() const;

    const uint8_t* data;      // 0x00
    uint64_t       unk08;
    uint64_t       byteIndex; // 0x10
    int32_t        bitIndex;  // 0x18
};

// Whether the current bit is set.
bool BitReader_14231aa40::FUN_14231aa40() const
{
    return (data[byteIndex] & (1 << (7 - bitIndex))) != 0;
}
}   // namespace f4m_14231aa40

// @f4 0x14231aa70
namespace f4m_14231aa70 {
// Always false (a trivial override).
bool FUN_14231aa70()
{
    return false;
}
}   // namespace f4m_14231aa70

// @f4 0x14231aa80
namespace f4m_14231aa80 {
// Always false (a trivial override).
bool FUN_14231aa80()
{
    return false;
}
}   // namespace f4m_14231aa80

// @f4 0x14231aa90
namespace f4m_14231aa90 {
// Always false (a trivial override).
bool FUN_14231aa90()
{
    return false;
}
}   // namespace f4m_14231aa90

// @f4 0x14231aaa0
namespace f4m_14231aaa0 {
// Does nothing (an empty override or callback).
void FUN_14231aaa0()
{
}
}   // namespace f4m_14231aaa0

// @f4 0x14231aab0
namespace f4m_14231aab0 {
void FUN_14231aab0(void* a, void* b, ...)
{
    va_list arguments;
    va_start(arguments, b);
    va_end(arguments);
}
}   // namespace f4m_14231aab0

// @f4 0x14231aaf0
namespace f4m_14231aaf0 {
// Always false (a trivial override).
bool FUN_14231aaf0()
{
    return false;
}
}   // namespace f4m_14231aaf0

// @f4 0x14231ab00
namespace f4m_14231ab00 {
struct Object;
struct Type1_0;
struct Type2_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	Type2_18* p18;
};

struct Type2_18
{
	char pad00[0x44];
	unsigned int u44;
};



unsigned char FUN_14231ab00(Object* apThis)
{
	Type2_18* v0 = apThis->p0->p18;
	Type1_0* v1 = apThis->p0;
	if (v0)
	{
	if (v0->u44 != 0xffffffff)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14231ab00

// @f4 0x14231ab20
namespace f4m_14231ab20 {
struct Object;
struct Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x18];
	unsigned char u18;
};



unsigned int FUN_14231ab20(Object* apThis)
{

	return (apThis->p28->u18 >> 2) & 1;
}
}   // namespace f4m_14231ab20

// @f4 0x14231ab30
namespace f4m_14231ab30 {
// Always false (a trivial override).
bool FUN_14231ab30()
{
    return false;
}
}   // namespace f4m_14231ab30

// @f4 0x14231ab40
namespace f4m_14231ab40 {
struct Arg1;
struct Type1_38;
struct Localm48;

struct Arg1
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0x30];
	unsigned __int64 u30;
};

struct Localm48
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

unsigned char FUN_14231b6c0(void*, Arg1*, unsigned __int64, unsigned __int64, unsigned char);
void FUN_142319820(void*);
void FUN_1423197a0(void*);

unsigned char FUN_14231ab40(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	Localm48 kLocalm48;
	Type1_38* v0 = (Type1_38*)apArg1->p38;
	kLocalm48.u0 = auiArg0;
	unsigned __int64 v1 = v0->u30;
	kLocalm48.u10 = 0;
	kLocalm48.u18 = 0;
	kLocalm48.u20 = 0;
	kLocalm48.u28 = 0;
	kLocalm48.u30 = 0;
	kLocalm48.u38 = 0;
	kLocalm48.u8 = (unsigned __int64)v1;
	unsigned char r0 = FUN_14231b6c0(&kLocalm48, apArg1, auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4));
	unsigned int v2 = (unsigned char)r0;
	FUN_142319820(&kLocalm48.u28);
	FUN_1423197a0(&kLocalm48.u10);
	return (unsigned char)v2;
}
}   // namespace f4m_14231ab40
