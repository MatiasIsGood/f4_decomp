// src/f4staging/f4blk_142320000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <stdint.h>

// @f4 0x14232d000
namespace f4m_14232d000 {
// FUN_14232d000: calls virtual function 10 of the object held at +0x58.
// src: reasoned (name unknown)
class Inner_14232d000 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();  // 50
};

struct Object_14232d000 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_14232d000* inner;  // 58

    void FUN_14232d000();
};

void Object_14232d000::FUN_14232d000()
{
    inner->Unk0A();
}
}   // namespace f4m_14232d000

// @f4 0x14232d010
namespace f4m_14232d010 {
struct Getter14232d010 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* value30;
};

void* FUN_14232d010(Getter14232d010* self) {
    return self->value30;
}
}   // namespace f4m_14232d010

// @f4 0x14232d020
namespace f4m_14232d020 {
__int64 FUN_14232d020(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d020

// @f4 0x14232d030
namespace f4m_14232d030 {
// Scaleform::Render::PrimitiveFill::GetHashValue
// v11: read the two adjacent 32-bit fields through a pointer

namespace Scaleform { namespace Render {

struct PrimitiveFill {
    uint64_t field00;        // +0x00
    uint64_t field08;        // +0x08
    uint32_t field10;        // +0x10
    uint32_t field14;        // +0x14
    uint8_t  field18;        // +0x18
    uint8_t  field19;        // +0x19
    uint64_t field20;        // +0x20
    uint64_t field28;        // +0x28
    const uint32_t* field30; // +0x30
    uint64_t GetHashValue() const;
};

uint64_t PrimitiveFill::GetHashValue() const {
    const uint32_t* words = &field10;
    uint64_t result = ((uint32_t)(field18 ^ (field19 << 2)) << 2);
    result ^= *field30;
    result ^= field20 >> 2;
    result ^= words[1];
    result ^= field28;
    result ^= words[0];
    return result;
}

} }
}   // namespace f4m_14232d030

// @f4 0x14232d070
namespace f4m_14232d070 {
struct FUN_14232d070_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" uint64_t FUN_14232d070(FUN_14232d070_Struct* self)
{
    uint32_t a = self->unk08;
    uint32_t b = self->unk09;
    uint64_t* p20 = self->unk20;
    uint32_t v20 = *(uint32_t*)p20;
    uint64_t v10 = self->unk10;
    uint32_t v04 = self->unk04;
    uint64_t v = (uint64_t)((a ^ (b << 2)) << 2);
    v ^= (uint64_t)v20;
    v ^= v10 >> 2;
    v ^= v04;
    v ^= self->unk18;
    v ^= self->unk00;
    return v;
}
}   // namespace f4m_14232d070

// @f4 0x14232d0b0
namespace f4m_14232d0b0 {
__int64 FUN_14232d0b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d0b0

// @f4 0x14232d0c0
namespace f4m_14232d0c0 {
// One row of a byte lookup table; a zero key ends the table and holds the default result.
struct ByteLookupEntry {
    uint8_t key;
    uint8_t subKey;
    uint8_t flags;
    uint8_t result;
};

extern ByteLookupEntry DAT_1438728c0[];

// src: reasoned name (finds the row matching key and flags, the subkey only counting when flag 2 is set)
uint8_t FUN_14232d0c0(unsigned int key, unsigned int subKey, unsigned int flags)
{
    ByteLookupEntry* entry = DAT_1438728c0;
    do {
        if (entry->key == key && flags == entry->flags && (entry->subKey == subKey || !(flags & 2)))
            break;
        ++entry;
    } while (entry->key);
    return entry->result;
}
}   // namespace f4m_14232d0c0

// @f4 0x14232d110
namespace f4m_14232d110 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int FUN_14232d110(Obj* self) { return self->m_value; }
}   // namespace f4m_14232d110

// @f4 0x14232d120
namespace f4m_14232d120 {
struct Obj {
    char m_pad[0x40];
    float m_value;
};

float FUN_14232d120(Obj* self) { return self->m_value; }
}   // namespace f4m_14232d120

// @f4 0x14232d130
namespace f4m_14232d130 {
// Owner of an 8-byte pointer at 0x28; the class is not identified yet.
class Unknown14232d130 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;

    void* FUN_14232d130();
};

// Returns the pointer stored at 0x28.
void* Unknown14232d130::FUN_14232d130()
{
    return unk28;
}
}   // namespace f4m_14232d130

// @f4 0x14232d140
namespace f4m_14232d140 {
struct Object_14232d140
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14232d140(const Object_14232d140* object)
{
    return object->value;
}
}   // namespace f4m_14232d140

// @f4 0x14232d150
namespace f4m_14232d150 {
struct Self14232d150 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    char value20;
};

void* FUN_14232d150(Self14232d150* self) {
    return &self->value20;
}
}   // namespace f4m_14232d150

// @f4 0x14232d160
namespace f4m_14232d160 {
struct Getter14232d160 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* value58;
};

void* FUN_14232d160(Getter14232d160* self) {
    return self->value58;
}
}   // namespace f4m_14232d160

// @f4 0x14232d170
namespace f4m_14232d170 {
__int64 FUN_14232d170(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d170

// @f4 0x14232d180
namespace f4m_14232d180 {
struct Record_14232d180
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
int FUN_14232d180(const Record_14232d180* record)
{
    return record->unk30;
}
}   // namespace f4m_14232d180

// @f4 0x14232d190
namespace f4m_14232d190 {
struct Getter14232d190 {
    void* f00;
    void* value08;
};

void* FUN_14232d190(Getter14232d190* self) {
    return self->value08;
}
}   // namespace f4m_14232d190

// @f4 0x14232d1a0
namespace f4m_14232d1a0 {
__int64 FUN_14232d1a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14232d1a0

// @f4 0x14232d1b0
namespace f4m_14232d1b0 {
struct ShaderPass;
int32_t FUN_14243d820(ShaderPass* pass);

struct PassList {
    int32_t FUN_14232d1b0();

    uint8_t unk00[0xa0];
    uint64_t count;
    ShaderPass* passes[2];
};

// The highest priority among the passes.
int32_t PassList::FUN_14232d1b0() {
    int32_t best = 0;
    uint64_t total = count;
    ShaderPass** items = total > 2 ? *reinterpret_cast<ShaderPass***>(passes) : passes;
    for (uint64_t i = 0; i < total; ++i) {
        int32_t priority = FUN_14243d820(items[i]);
        if (priority > best) {
            best = priority;
        }
    }
    return best;
}
}   // namespace f4m_14232d1b0

// @f4 0x14232d280
namespace f4m_14232d280 {
// src: PC_PDB_2019 0x14232d280

namespace Scaleform { namespace Render {

enum VertexElementType : int;

struct VertexElement
{
    uint32_t unk00;
    uint32_t Data;
};

class VertexFormat
{
public:
    uint32_t Size;
    VertexElement* pElements;
    void* pSysFormat;

    bool HasUsage(VertexElementType usage) const;
};

bool VertexFormat::HasUsage(VertexElementType usage) const
{
    VertexElement* e = pElements;
    uint32_t data = e->Data;
    if (data != 0)
    {
loop:
        if ((data & 0xF00) == (uint32_t)usage)
            goto found;
        data = e[1].Data;
        ++e;
        if (data != 0)
            goto loop;
        e = 0;
    }
    else
    {
        e = 0;
    }
found:
    return e != 0;
}

} }
}   // namespace f4m_14232d280

// @f4 0x14232d2b0
namespace f4m_14232d2b0 {
struct Getter14232d2b0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    unsigned char value50;
};

unsigned char FUN_14232d2b0(Getter14232d2b0* self) {
    return self->value50;
}
}   // namespace f4m_14232d2b0

// @f4 0x14232d2c0
namespace f4m_14232d2c0 {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned char u38;
	char pad39[0x7];
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};



void FUN_14232d2c0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u28 = (unsigned int)auiArg2;
	apThis->u40 = auiArg1;
	apThis->u20 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u4c = (unsigned int)auiArg3;
	apThis->u48 = (unsigned int)auiArg4;
}
}   // namespace f4m_14232d2c0

// @f4 0x14232d750
namespace f4m_14232d750 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14232da40(void*);

void FUN_14232d750(Object* apArg1)
{
    FUN_14232da40(&apArg1->m30);
}
}   // namespace f4m_14232d750

// @f4 0x14232d760
namespace f4m_14232d760 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_14232da40(void*);

void FUN_14232d760(Object* apArg1)
{
    FUN_14232da40(&apArg1->m18);
}
}   // namespace f4m_14232d760

// @f4 0x14232d770
namespace f4m_14232d770 {
struct Batch {
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    int m28; // +0x28
};
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual __int64 s62();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual __int64 s14(__int64, int, int);
};

extern unsigned char DAT_143873020[];
extern unsigned char DAT_146577eb0[];
extern unsigned char DAT_146591b2c[];
void FUN_14210ebf0(__int64);
unsigned char FUN_14210ec90(__int64);
unsigned char FUN_14232d960(__int64, __int64, __int64);
unsigned char FUN_14233f900(__int64);

unsigned char FUN_14232d770(__int64 a0, int a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    unsigned char v1105;
    __int64 v1114;
    __int64 v1127;
    __int64 v1128;
    unsigned char v1145;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
    v1012 = (__int64)((__int64)(a3));
    v1013 = (__int64)((__int64)(a2));
    v1014 = (unsigned int)((unsigned int)(a1));
    v1015 = (unsigned int)((unsigned int)0);
    v1016 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((vc0*)(v1010))->s62();
    v1030 = (__int64)(v1021 + (__int64)8);
    v1031 = (__int64)(*(__int64*)((char*)(v1021) + 8));
    v1036 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1031) + 16)))((__int64)(v1030));
    v1045 = (__int64)(v1036);
    L14232d7c0:;
    if (v1016 == (unsigned int)(v1014)) {
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 40) == (int)3) goto L14232d803;
        }
        v1046 = (__int64)(v1009 + (__int64)40);
        if (v1008 == v1046) goto L14232d80b;
        if ((int)*(int*)((char*)(v1008) + 40) != (int)3) goto L14232d80b;
    }
    v1047 = (__int64)(v1009 + (__int64)40);
    if (v1008 == v1047) goto L14232d8c7;
    v1048 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    v1049 = (unsigned int)((unsigned int)(v1014));
    v1050 = (unsigned int)(v1049 - v1016);
    if (v1050 < v1048) goto L14232d868;
    v1015 = (__int64)(v1008);
    v1008 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1016 = (unsigned int)(v1016 + v1048);
    goto L14232d7c0;
    L14232d803:;
    *(int*)((char*)(v1015) + 72) += (int)1;
    goto L14232d8c7;
    L14232d80b:;
    v1051 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
    v1052 = (unsigned int)((unsigned int)0);
    v1053 = (__int64)(v1009);
    v1054 = (__int64)(*(__int64*)((char*)(v1051)));
    v1055 = (unsigned int)(v1052 + (unsigned int)80);
    v1060 = (__int64)((vc1*)(v1051))->s14((__int64)(v1053), (int)((int)(v1055)), (int)((int)(v1052)));
    *(__int64*)((char*)(v1060) + 32) = (__int64)((__int64)0);
    *(int*)((char*)(v1060) + 40) = (int)((int)3);
    *(__int64*)((char*)(v1060) + 48) = (__int64)((__int64)0);
    *(unsigned char*)((char*)(v1060) + 56) = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)(v1060) + 64) = (__int64)(v1009);
    *(int*)((char*)(v1060) + 72) = (int)((int)1);
    *(int*)((char*)(v1060) + 76) = (int)(v1016);
    v1069 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1070 = (__int64)(*(__int64*)((char*)(v1069)));
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1070);
    v1071 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1060)) = (__int64)(v1071);
    v1072 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1072) + 8) = (__int64)(v1060);
    *(__int64*)((char*)(v1008)) = (__int64)(v1060);
    goto L14232d8c7;
    L14232d868:;
    *(int*)((char*)(v1008) + 72) += (int)1;
    v1073 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    if ((int)*(int*)((char*)(v1008) + 40) == (int)2) {
        v1074 = (__int64)(*(__int64*)((char*)(v1009) + 64));
        v1075 = (unsigned int)(v1016);
        v1076 = (__int64)(v1075 + v1075);
        if ((__int64)*(__int64*)((char*)(v1074) + (v1076)*8 + 8) == v1013) {
            if (v1073 <= (unsigned int)*(int*)((char*)(v1045) + 48)) goto L14232d8c7;
        }
    }
    Batch* batch = (Batch*)v1008;
    (&batch->m28)[0] = (int)((int)3);
    if ((&batch->m20)[0] != (__int64)0) {
        v1077 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        v1078 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        *(__int64*)((char*)(v1077) + 8) = (__int64)(v1078);
        v1079 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        v1080 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        *(__int64*)((char*)(v1079)) = (__int64)(v1080);
        *(__int64*)((char*)(v1008) + 16) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 24) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 32) = (__int64)((__int64)0);
    }
    L14232d8c7:;
    v1081 = (__int64)(*(__int64*)((char*)(v1012)));
    v1082 = (__int64)((__int64)DAT_143873020);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1081);
    if (v1081 != v1082) {
        v1083 = (__int64)(*(__int64*)((char*)(v1081)));
        *(int*)((char*)(v1083) + 8) += (int)1;
    }
    if (v1013 != (__int64)0) {
        v1084 = (__int64)(v1013);
        FUN_14210ebf0((__int64)(v1084));
    }
    v1098 = (__int64)(v1009 + (__int64)64);
    v1099 = (__int64)((__int64)&lframe);
    v1100 = (__int64)(v1014);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1013);
    v1105 = (unsigned char)FUN_14232d960((__int64)(v1098), (__int64)(v1100), (__int64)(v1099));
    if ((unsigned int)(v1014) < (unsigned int)*(int*)((char*)(v1009) + 88)) {
        *(int*)((char*)(v1009) + 88) = (int)((unsigned int)(v1014));
    }
    v1114 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
    *(int*)DAT_146591b2c = (int)((int)(*(int*)DAT_146591b2c) + (int)1);
    if (v1114 != (__int64)0) {
        v1105 = (unsigned char)FUN_14210ec90((__int64)(v1114));
    }
    v1127 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1127 != v1082) {
        v1128 = (__int64)(*(__int64*)((char*)(v1127)));
        v1105 = (unsigned char)FUN_14233f900((__int64)(v1128));
    }
    v1145 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1145);
}
}   // namespace f4m_14232d770

// @f4 0x14232da40
namespace f4m_14232da40 {
struct Counted_14232da40
{
    char pad00[8];
    uint32_t refCount;          // 0x08
};

extern Counted_14232da40* DAT_143873020;    // shared empty handle slot

// Reference-counting handle; points at a slot holding the counted object.
struct Handle_14232da40
{
    Counted_14232da40** slot;

    Handle_14232da40() throw() : slot(&DAT_143873020) {}
    Handle_14232da40(const Handle_14232da40& other) throw() : slot(other.slot)
    {
        if (slot != &DAT_143873020)
            ++(*slot)->refCount;
    }
};

struct HandleArray_14232da40
{
    Handle_14232da40* data;     // 0x00
    size_t size;                // 0x08

    void FUN_14232da40(size_t index, const Handle_14232da40* value);
};

void* FUN_142936d6e(void* dst, const void* src, size_t n);
void FUN_14232eb70(HandleArray_14232da40* self, HandleArray_14232da40* same, size_t newSize);

// Inserts a copy of the handle at index, growing the array by one.
void HandleArray_14232da40::FUN_14232da40(size_t index, const Handle_14232da40* value)
{
    size_t oldSize = size;
    FUN_14232eb70(this, this, oldSize + 1);
    size_t newSize = oldSize + 1;
    if (newSize > oldSize)
    {
        Handle_14232da40* p = data + oldSize;
        for (size_t count = newSize - oldSize; count != 0; --count, ++p)
            new (p) Handle_14232da40();
    }
    size_t last = size - 1;
    if (index < last)
        FUN_142936d6e(&data[index + 1], &data[index], (size - index) * sizeof(Handle_14232da40) - sizeof(Handle_14232da40));
    new (&data[index]) Handle_14232da40(*value);
}
}   // namespace f4m_14232da40

// @f4 0x14232db60
namespace f4m_14232db60 {
// Reasoned: whether neither object (0xb8, 0x28) is set.
struct FUN_14232db60_Object
{
    bool FUN_14232db60() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xb8 - 0x30];
    void*   first;  // 0xb8
};

bool FUN_14232db60_Object::FUN_14232db60() const
{
    if (!first && !second)
        return true;
    return false;
}
}   // namespace f4m_14232db60

// @f4 0x14232db80
namespace f4m_14232db80 {
// Reasoned: whether neither object (0xa0, 0x28) is set.
struct FUN_14232db80_Object
{
    bool FUN_14232db80() const;

    uint8_t unk00[0x28];
    void*   second; // 0x28
    uint8_t unk30[0xa0 - 0x30];
    void*   first;  // 0xa0
};

bool FUN_14232db80_Object::FUN_14232db80() const
{
    if (!first && !second)
        return true;
    return false;
}
}   // namespace f4m_14232db80

// @f4 0x14232dba0
namespace f4m_14232dba0 {
struct Object_14232dba0
{
    bool FUN_14232dba0() const;

    uint8_t unk00[0x28];
    void* value; // 0x28
};

// Compares the field with zero.
bool Object_14232dba0::FUN_14232dba0() const
{
    return value == NULL;
}
}   // namespace f4m_14232dba0

// @f4 0x14232dbb0
namespace f4m_14232dbb0 {
bool FUN_14232dbb0(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x2u;
}
}   // namespace f4m_14232dbb0

// @f4 0x14232dbc0
namespace f4m_14232dbc0 {
// Always true (a trivial override).
bool FUN_14232dbc0()
{
    return true;
}
}   // namespace f4m_14232dbc0

// @f4 0x14232dbd0
namespace f4m_14232dbd0 {
// Always true (a trivial override).
bool FUN_14232dbd0()
{
    return true;
}
}   // namespace f4m_14232dbd0

// @f4 0x14232dbe0
namespace f4m_14232dbe0 {
// Always true (a trivial override).
bool FUN_14232dbe0()
{
    return true;
}
}   // namespace f4m_14232dbe0

// @f4 0x14232dbf0
namespace f4m_14232dbf0 {
// Always true (a trivial override).
bool FUN_14232dbf0()
{
    return true;
}
}   // namespace f4m_14232dbf0

// @f4 0x14232dc00
namespace f4m_14232dc00 {
// Always true (a trivial override).
bool FUN_14232dc00()
{
    return true;
}
}   // namespace f4m_14232dc00

// @f4 0x14232dc10
namespace f4m_14232dc10 {
bool FUN_14232dc10(const void* left, const void* right)
{
    return right == left;
}
}   // namespace f4m_14232dc10

// @f4 0x14232dc20
namespace f4m_14232dc20 {
extern void* DAT_143873020[]; // a vtable

// Reasoned: whether the object is of the class with this vtable.
struct FUN_14232dc20_Object
{
    void** vtable;
    bool FUN_14232dc20() const;
};

bool FUN_14232dc20_Object::FUN_14232dc20() const
{
    return vtable == DAT_143873020;
}
}   // namespace f4m_14232dc20

// @f4 0x14232dc30
namespace f4m_14232dc30 {
// src: REASONED checks the unsigned upper bound of two.
bool IsIndexAtMostTwo(uint32_t index) {
    return index <= 2;
}
}   // namespace f4m_14232dc30

// @f4 0x14232dc40
namespace f4m_14232dc40 {
bool FUN_14232dc40(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x28) == 0x3u;
}
}   // namespace f4m_14232dc40

// @f4 0x14232dc50
namespace f4m_14232dc50 {
struct FUN_14232dc50_Owner;

class FUN_14232dc50_Listener
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Notify(FUN_14232dc50_Owner* owner); // 0x20
};

// Reasoned: notifies the listener at 0x58, if any.
struct FUN_14232dc50_Owner
{
    void FUN_14232dc50();

    uint8_t                  unk00[0x58];
    FUN_14232dc50_Listener* listener; // 0x58
};

void FUN_14232dc50_Owner::FUN_14232dc50()
{
    if (listener)
        listener->Notify(this);
}
}   // namespace f4m_14232dc50

// @f4 0x14232dc70
namespace f4m_14232dc70 {
struct Outer_14232dc70;

// src: reasoned (a listener notified with the owning object, slot 4)
class Listener_14232dc70
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void OnReset(Outer_14232dc70* owner); // slot 4
};

// src: reasoned (the first base of the owner)
struct Head_14232dc70
{
    uint8_t unk00[0x10];
};

// src: reasoned (the second base of the owner, at 0x10)
struct Part_14232dc70
{
    void FUN_14232dc70();

    uint8_t             unk00[0x18];
    void*               current;  // 0x18
    uint8_t             unk20[0x28];
    Listener_14232dc70* listener; // 0x48
    uint8_t             unk50[0x40];
    void*               pending;  // 0x90
};

// src: reasoned
struct Outer_14232dc70 : Head_14232dc70, Part_14232dc70
{
};

// Clears the current item and, when nothing is pending, tells the listener.
void Part_14232dc70::FUN_14232dc70()
{
    current = NULL;
    if (!pending)
    {
        Outer_14232dc70* owner = static_cast<Outer_14232dc70*>(this);
        Listener_14232dc70* l = listener;
        if (l)
            l->OnReset(owner);
    }
}
}   // namespace f4m_14232dc70

// @f4 0x14232dca0
namespace f4m_14232dca0 {
void FUN_14232dca0(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x18) = 0;
}
}   // namespace f4m_14232dca0

// @f4 0x14232dcb0
namespace f4m_14232dcb0 {
bool IsInValueSet2_7_13_14(uint32_t value);

class EventTarget;

class StateWatcher;
class WatchedObject;

// Receives state changes.
class EventTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void OnStateChanged(WatchedObject* object, bool primary);
};

class StateWatcher {
public:
    uint32_t FUN_14232dcb0(void* unused, EventTarget** target);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t state;
};

class WatchedObject {
public:
    uint64_t unk00;
    uint64_t unk08;
};

class WatchedOwner : public WatchedObject, public StateWatcher {
};

// Tells target about the owner when the state is 0x15 (primary) or one of 2, 7, 13, 14.
uint32_t StateWatcher::FUN_14232dcb0(void* unused, EventTarget** target) {
    if (state == 0x15) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), true);
    } else if (IsInValueSet2_7_13_14(state)) {
        (*target)->OnStateChanged(static_cast<WatchedOwner*>(this), false);
    }
    return 0;
}
}   // namespace f4m_14232dcb0

// @f4 0x14232dd00
namespace f4m_14232dd00 {
typedef uint64_t (*MemberCallback14232dd00_1f)(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14232dd00_3c)(uint64_t, uint64_t, bool);

uint32_t FUN_14232dd00(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value181);
    const uint64_t callResult311 = (*reinterpret_cast<const MemberCallback14232dd00_1f*>(value241 + 0x250))(value181, arg1 - 0x10);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg3);
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value411);
        (*reinterpret_cast<const MemberCallback14232dd00_3c*>(value531 + 0x170))(value411, arg1 - 0x10, value441 == 0);
    }
    return 0;
}
}   // namespace f4m_14232dd00

// @f4 0x14232dd60
namespace f4m_14232dd60 {
// Returns zero.
int FUN_14232dd60() { return 0; }
}   // namespace f4m_14232dd60

// @f4 0x14232dd70
namespace f4m_14232dd70 {
extern "C" void FUN_14232eac0(void* self, void* a, uint64_t count);

struct Cls_14232dd70 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_14232dd70(Cls_14232dd70* self, void** item)
{
    uint64_t count = self->size + 1;
    FUN_14232eac0(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *item;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *item;
    }
}
}   // namespace f4m_14232dd70

// @f4 0x14232ddd0
namespace f4m_14232ddd0 {
extern "C" void FUN_14232eac0(void* self, void* a, uint64_t count);

struct Cls_14232dd70 {
    void** data;
    uint64_t size;
};

extern "C" void FUN_14232ddd0(Cls_14232dd70* self, void** item)
{
    uint64_t count = self->size + 1;
    FUN_14232eac0(self, self, count);
    void** slot = self->data + (self->size - 1);
    if (slot != nullptr) {
        void* p = *item;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
        *slot = *item;
    }
}
}   // namespace f4m_14232ddd0

// @f4 0x14232de40
namespace f4m_14232de40 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, class A, class P> struct ArrayDataBase;
template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace Render {

namespace MatrixPoolImpl {
class DataHeader
{
public:
    void Release();
};

struct Handle
{
    DataHeader* pHeader;
};

extern Handle DAT_143873020;

class HMatrix
{
public:
    ~HMatrix()
    {
        if (pHandle != &DAT_143873020)
            pHandle->pHeader->Release();
    }
    Handle* pHandle;
};
}

}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class D>
struct ArrayBase
{
public:
    typedef Render::MatrixPoolImpl::HMatrix T;
    void RemoveMultipleAt(uint64_t index, uint64_t num)
    {
        if (Data.Size == num)
        {
            Data.ResizeNoConstruct(&Data, 0);
        }
        else
        {
            T* p = Data.Data + (index + num) - 1;
            if (num)
            {
                uint64_t i = num;
                do
                {
                    p->~T();
                    p--;
                } while (--i);
            }
            FUN_142936d6e(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(T));
            Data.Size -= num;
        }
    }
    D Data;
};

namespace Render {

class CacheablePrimitive
{
public:
    virtual void v0();
    virtual void RemoveItem(uint64_t index);
    void Remove(uint64_t index, uint64_t count);

    char pad[0x28];
    ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> > PrimitiveArea;
};

// src: PC_PDB_2019 0x14232de40
void CacheablePrimitive::Remove(uint64_t index, uint64_t count)
{
    for (uint64_t i = index; i < count; i++)
        RemoveItem(i);
    PrimitiveArea.RemoveMultipleAt(index, count);
}

}}
}   // namespace f4m_14232de40

// @f4 0x14232df20
namespace f4m_14232df20 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_14232e1f0(void*);

void FUN_14232df20(Object* apArg1)
{
    FUN_14232e1f0(&apArg1->m18);
}
}   // namespace f4m_14232df20

// @f4 0x14232df30
namespace f4m_14232df30 {
struct SFListNode_14232df30 {
    SFListNode_14232df30* pPrev;
    SFListNode_14232df30* pNext;
};

struct SFBatch_14232df30 {
    SFBatch_14232df30* pPrev;        // +0x00
    SFBatch_14232df30* pNext;        // +0x08
    SFListNode_14232df30 cacheNode;  // +0x10
    void* pCacheItem;                // +0x20
    uint32_t Type;                   // +0x28
    uint8_t pad2C[0x1C];
    uint32_t MeshCount;              // +0x48

    void ClearCacheItem() {
        if (pCacheItem) {
            cacheNode.pPrev->pNext = cacheNode.pNext;
            cacheNode.pNext->pPrev = cacheNode.pPrev;
            cacheNode.pPrev = (SFListNode_14232df30*)-1;
            cacheNode.pNext = (SFListNode_14232df30*)-1;
            pCacheItem = 0;
        }
    }
};

struct SFHeap_14232df30 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* p); // +0x60
};

extern SFHeap_14232df30* DAT_146577eb0;

void FUN_14232e150(void* meshes, uint64_t index, uint64_t count);

struct SFPrimitive_14232df30 {
    uint8_t pad00[0x28];
    SFBatch_14232df30* pPrev; // +0x28 (sentinel head)
    SFBatch_14232df30* pNext; // +0x30
    uint8_t pad38[0x08];
    uint8_t Meshes[0x18];     // +0x40
    uint32_t ModifyIndex;     // +0x58

    void Remove(uint32_t index, uint32_t count);
};

void SFPrimitive_14232df30::Remove(uint32_t index, uint32_t count)
{
    SFBatch_14232df30* b = pNext;
    uint32_t remaining = count;
    uint32_t pos = 0;

    do {
        uint32_t bCount = b->MeshCount;
        if (index - pos < bCount) {
            if (index == pos) {
                if (remaining < bCount) {
                    b->MeshCount -= remaining;
                    if (b->Type != 2) {
                        b->Type = 3;
                        b->ClearCacheItem();
                    }
                    break;
                }
                SFBatch_14232df30* del = b;
                remaining -= bCount;
                b = del->pNext;
                del->pPrev->pNext = del->pNext;
                del->pNext->pPrev = del->pPrev;
                del->pPrev = (SFBatch_14232df30*)-1;
                del->pNext = (SFBatch_14232df30*)-1;
                del->ClearCacheItem();
                DAT_146577eb0->Free(del);
                continue;
            } else {
                uint32_t cut = (remaining > (b->MeshCount - (index - pos))) ? (b->MeshCount - (index - pos)) : remaining;
                b->MeshCount = bCount - cut;
                if (b->Type != 2) {
                    b->Type = 3;
                    b->ClearCacheItem();
                }
                remaining -= cut;
                pos += b->MeshCount;
                b = b->pNext;
            }
        } else {
            pos += bCount;
            b = b->pNext;
        }
    } while (remaining != 0 && b != (SFBatch_14232df30*)&pPrev);

    FUN_14232e150(Meshes, index, count);
    if (index < ModifyIndex) {
        ModifyIndex = index;
    }
}
}   // namespace f4m_14232df30
