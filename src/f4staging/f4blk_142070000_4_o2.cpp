// src/f4staging/f4blk_142070000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142074b40
namespace f4m_142074b40 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void FUN_142122bf0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_142074b40(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	FUN_142122bf0(auiArg0, auiArg1, (apArg2->u0 & 0xfffffffffffffffc) + 0xc, 0);
	return auiArg0;
}
}   // namespace f4m_142074b40

// @f4 0x142074b70
namespace f4m_142074b70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void* vf12(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object4* DAT_146577eb0;
void* FUN_142122cc0(void*, void*);
void* FUN_142122d60(void*, void*, int);
void* FUN_142123c50(void*, void*, void*);

void* FUN_142074b70(void* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    void* tmp2;
    auto t1 = apArg3->m0->m0;
    void* result = FUN_142122d60(&tmp, t1, apArg3->m0->m20);
    void* result2 = FUN_142122cc0(&tmp2, apArg2);
    FUN_142123c50(result2, apArg1, result);
    Object3* sub = (Object3*)(((unsigned __int64)tmp2) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    Object5* sub2 = (Object5*)(0xfffffffffffffffc & ((unsigned __int64)tmp));
    if (0 == _InterlockedDecrement((long*)&sub2->m8))
    {
        DAT_146577eb0->vf12(sub2);
    }
    return apArg1;
}
}   // namespace f4m_142074b70

// @f4 0x142074d60
namespace f4m_142074d60 {
uint64_t FUN_142074d60(const void* object, const uint8_t* source)
{
    uint64_t hash = 0x1505;
    uint64_t count = 8;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    return hash;
}
}   // namespace f4m_142074d60

// @f4 0x142074d90
namespace f4m_142074d90 {
uint64_t FUN_142074d90(const void* object, const uint8_t* source)
{
    uint64_t hash = 0x1505;
    uint64_t count = 4;
    do {
        uint8_t value = source[--count];
        hash = hash * 0x1003f + value;
    } while (count != 0);
    return hash;
}
}   // namespace f4m_142074d90

// @f4 0x142074dc0
namespace f4m_142074dc0 {
__int64 FUN_142074dc0(const void* context, const int* value)
{
    return *value;
}
}   // namespace f4m_142074dc0

// @f4 0x142074dd0
namespace f4m_142074dd0 {
__int64 FUN_142074dd0(const void* context, const __int64* value)
{
    return *value;
}
}   // namespace f4m_142074dd0

// @f4 0x142074de0
namespace f4m_142074de0 {
struct Node_142074de0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int value;
};
struct Record_142074de0
{
    Node_142074de0* target;
};
unsigned int FUN_142074de0(const void* context, const Record_142074de0* record)
{
    return record->target->value;
}
}   // namespace f4m_142074de0

// @f4 0x142074df0
namespace f4m_142074df0 {
struct Record_142074df0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
};
int FUN_142074df0(const void* context, const Record_142074df0* record)
{
    return record->unk1c;
}
}   // namespace f4m_142074df0

// @f4 0x142074e00
namespace f4m_142074e00 {
struct Node_142074e00
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int value;
};
struct Record_142074e00
{
    Node_142074e00* target;
};
unsigned int FUN_142074e00(const void* context, const Record_142074e00* record)
{
    return record->target->value;
}
}   // namespace f4m_142074e00

// @f4 0x142074e10
namespace f4m_142074e10 {
// An object whose low 24 bits of the word at +0x1c are an index or id.
struct PackedId_142074e10
{
	void* unk00;
	void* unk08;
	void* unk10;
	unsigned int unk18;
	unsigned int m_packed;  // 1c
};

// An object holding a pointer to such an object at +8.
struct PackedIdRef_142074e10
{
	void* unk00;
	PackedId_142074e10* m_target;  // 08
};

// Returns the low 24 bits of the target's packed word; the first argument is not read.
unsigned int FUN_142074e10(void* a_unused, const PackedIdRef_142074e10& a_ref)
{
	return a_ref.m_target->m_packed & 0xFFFFFF;
}
}   // namespace f4m_142074e10

// @f4 0x142074e20
namespace f4m_142074e20 {
struct Inner2 {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t unk18;       // 0x18
    uint32_t field0x1c;   // 0x1c
};

struct Inner {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint64_t unk18;       // 0x18
    uint64_t unk20;       // 0x20
    int64_t field0x28;    // 0x28
    uint64_t unk30;       // 0x30
    Inner2* field0x38;    // 0x38
};

struct Outer {
    uint64_t unk00;       // 0x00
    uint64_t unk08;       // 0x08
    uint64_t unk10;       // 0x10
    uint32_t unk18;       // 0x18
    uint32_t field0x1c;   // 0x1c
};

struct ArgType {
    Outer* field0;        // 0x00
    Inner* field8;        // 0x08
};

struct SomeClass {
    long long FUN_142074e20(ArgType* arg2);
};

long long SomeClass::FUN_142074e20(ArgType* arg2) {
    int64_t rax = arg2->field8->field0x28;
    rax = (rax << 60) >> 60;
    rax = (uint32_t)rax;
    int64_t rcx = (uint32_t)(arg2->field8->field0x38->field0x1c & 0xffffffu) << 2;
    rax ^= rcx;
    int64_t rdx = (uint32_t)arg2->field0->field0x1c & 0xffffffu;
    rax ^= rdx;
    return rax;
}
}   // namespace f4m_142074e20

// @f4 0x142074e60
namespace f4m_142074e60 {
struct RefNode {
    uint8_t unknown000[0x1c];
    uint32_t unknown01c : 24;
};

struct MainNode {
    uint8_t unknown000[0x28];
    int64_t unknown028 : 4;
    uint8_t unknown030[0x8];
    RefNode* unknown038;
};

struct NodePair {
    RefNode* unknown000;
    MainNode* unknown008;
};

uint64_t FUN_142074e60(void* context, const NodePair* pair)
{
    const MainNode* mainNode = pair->unknown008;
    uint64_t hash = (uint64_t)(uint32_t)mainNode->unknown028 ^
                    (uint64_t)((uint32_t)mainNode->unknown038->unknown01c << 2);
    hash ^= (uint64_t)(uint32_t)pair->unknown000->unknown01c;
    return hash;
}
}   // namespace f4m_142074e60

// @f4 0x142074ea0
namespace f4m_142074ea0 {
// Scaleform::GFx::AS3::Value::HashFunctor::operator()  // src: PDB 1.10.155

struct HashedObject {
    unsigned char reserved[0x1c];
    uint32_t hashFlags;
};

struct HashedString {
    unsigned char chars[48];
};

struct HashedValue {
    uint32_t flags;
    unsigned char reserved[12];
    union {
        uint8_t boolValue;
        uint32_t intValue;
        double doubleValue;
        const void* pointerValue;
        const HashedString* stringValue;
        const HashedObject* objectValue;
    } value;
    const void* extra;
};

static inline int64_t HashBytesBackward(const void* data, size_t size)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(data);
    int64_t hash = 5381;
    while (size-- != 0) {
        hash = hash * 65599 + bytes[size];
    }
    return hash;
}

int64_t FUN_142074ea0(const void*, const HashedValue& v)
{
    const int kind = static_cast<int>(v.flags & 0x1f);
    int64_t hash = 0;

    switch (kind) {
    case 1:
        hash = v.value.boolValue != 0;
        break;
    case 2:
    case 3: {
        uint32_t bits = v.value.intValue;
        hash = HashBytesBackward(&bits, sizeof(bits));
        break;
    }
    case 4: {
        double bits = v.value.doubleValue;
        hash = HashBytesBackward(&bits, sizeof(bits));
        break;
    }
    case 10:
        if (v.value.objectValue) {
            hash = v.value.objectValue->hashFlags & 0xffffff;
        }
        break;
    case 7: {
        uint32_t bits = v.value.intValue;
        const void* other = v.extra;
        hash = HashBytesBackward(&bits, sizeof(bits)) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    case 17: {
        uint32_t bits = v.value.intValue;
        const void* other = v.extra;
        hash = HashBytesBackward(&bits, sizeof(bits)) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    case 5:
        hash = HashBytesBackward(v.value.stringValue, 48);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        if (v.value.pointerValue) {
            const void* pointer = v.value.pointerValue;
            hash = HashBytesBackward(&pointer, sizeof(pointer));
        }
        break;
    case 16: {
        const void* other = v.extra;
        hash = HashBytesBackward(v.value.stringValue, 48) ^ HashBytesBackward(&other, sizeof(other));
        break;
    }
    default:
        break;
    }

    return hash + kind;
}
}   // namespace f4m_142074ea0
