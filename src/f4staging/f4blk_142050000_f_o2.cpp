// src/f4staging/f4blk_142050000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14205f360
namespace f4m_14205f360 {
struct ObservedLayout2 {
    uint8_t field0;
    uint8_t unknown1[7];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint32_t field30;
    uint8_t unknown34[4];
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint32_t field68;
    uint8_t unknown6c[4];
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
};

struct ObservedLayout1 {
    uint8_t field0;
    uint8_t field1;
    uint8_t unknown2[6];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint32_t field30;
    uint8_t unknown34[4];
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint32_t field68;
    uint8_t unknown6c[4];
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
};

uint64_t FUN_14205f360(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint8_t value1 = typed2->field0;
    typed1->field1 = 1;
    typed1->field0 = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint64_t value91 = typed2->field8;
    typed1->field8 = value91;
    const uint64_t value171 = typed2->field10;
    typed1->field10 = value171;
    const uint64_t value251 = typed2->field18;
    typed1->field18 = value251;
    const uint64_t value331 = typed2->field20;
    typed1->field20 = value331;
    const uint64_t value411 = typed2->field28;
    typed1->field28 = value411;
    const uint32_t value491 = typed2->field30;
    typed1->field30 = value491;
    const uint64_t value551 = typed2->field38;
    typed1->field38 = value551;
    const uint64_t value631 = typed2->field40;
    typed1->field40 = value631;
    const uint64_t value711 = typed2->field48;
    typed1->field48 = value711;
    const uint64_t value791 = typed2->field50;
    typed1->field50 = value791;
    const uint64_t value871 = typed2->field58;
    typed1->field58 = value871;
    if (!(value871 == 0)) {
        const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value871 + 0x20);
        *reinterpret_cast<uint32_t*>(value871 + 0x20) = ((value1001 + 1) & 0x8fbfffffu);
    }
    const uint64_t value1151 = typed2->field60;
    typed1->field60 = value1151;
    const uint32_t value1231 = typed2->field68;
    typed1->field68 = value1231;
    const uint64_t value1291 = typed2->field70;
    typed1->field70 = value1291;
    const uint64_t value1371 = typed2->field78;
    typed1->field78 = value1371;
    const uint64_t value1451 = typed2->field80;
    typed1->field80 = value1451;
    const uint32_t value1591 = typed2->field68;
    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value1591 >> 9)) & 1) == 0)) {
            const uint64_t value1841 = typed2->field70;
            *reinterpret_cast<uint32_t*>(value1841) = (*reinterpret_cast<const uint32_t*>(value1841) + 1);
        } else {
            if (!((value1591 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value1591 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value2111 = typed2->field80;
                            if (!(value2111 == 0)) {
                                const uint32_t value2231 = *reinterpret_cast<const uint32_t*>(value2111 + 0x20);
                                *reinterpret_cast<uint32_t*>(value2111 + 0x20) = ((value2231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value2421 = typed2->field78;
                        if (!(value2421 == 0)) {
                            const uint32_t value2511 = *reinterpret_cast<const uint32_t*>(value2421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value2421 + 0x20) = ((value2511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value2701 = typed2->field78;
                *reinterpret_cast<uint32_t*>(value2701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value2701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_14205f360

// @f4 0x14205f480
namespace f4m_14205f480 {
void FUN_1420c6790(__int64);
void FUN_1420c96a0(__int64, int);
void FUN_1420c97b0(__int64, unsigned short, __int64);
void FUN_1420d1a30(__int64, __int64);

struct CallFrameStub
{
    unsigned char pad0[88u];
    __int64 DefXMLNamespace;
};

static inline void Help_1(__int64& a0, __int64& v1009, __int64& v1010, __int64& a2, __int64& v1011, __int64& v1012, __int64& a5)
{
    *(__int64*)((char*)((__int64)(a0)) + 24) = (__int64)(v1009);
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1011 = (__int64)(*(__int64*)((char*)(v1010) + 48));
    v1012 = (__int64)((__int64)(a5));
}

__int64 FUN_14205f480(__int64 a0, __int64 a1, __int64 a2, int a3, unsigned char a4, __int64 a5, __int64 a6)
{
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1026;
    
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    unsigned int v1039;
    unsigned short v1040;
    unsigned int v1054;
    __int64 v1069;
    __int64 v1055;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1087;
    __int64 v1088;
    unsigned int v1090;
    __int64 v1089;
    unsigned int v1091;
    __int64 v1107;
    unsigned char t2;
    unsigned char t19;
    unsigned int t21;
    v1004 = (unsigned int)((unsigned char)(a4));
    *(unsigned char*)((char*)((__int64)(a0)) + 1) = (unsigned char)((unsigned char)0);
    v1005 = (__int64)((__int64)(a0));
    *(unsigned char*)((char*)((__int64)(a0))) = (unsigned char)((unsigned char)(v1004));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1007 = (__int64)(*(__int64*)((char*)(v1006) + 144));
    *(__int64*)((char*)((__int64)(a0)) + 16) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)(a0)) + 8) = (__int64)(v1007);
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1009 = (__int64)(v1008 + (__int64)96);
    {
        __int64& a0_in1 = a0;
        __int64& v1009_in1 = v1009;
        __int64& v1010_in1 = v1010;
        __int64& a2_in1 = a2;
        __int64& v1011_in1 = v1011;
        __int64& v1012_in1 = v1012;
        __int64& a5_in1 = a5;
        *(__int64*)((char*)((__int64)(a0_in1)) + 24) = (__int64)(v1009_in1);
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1)) + 40));
        v1011_in1 = (__int64)(*(__int64*)((char*)(v1010_in1) + 48));
        v1012_in1 = (__int64)((__int64)(a5_in1));
    }
    *(__int64*)((char*)(v1005) + 40) = (__int64)((__int64)(a2));
    *(__int64*)((char*)(v1005) + 56) = (__int64)(v1012);
    v1013 = (__int64)((__int64)(a6));
    *(__int64*)((char*)(v1005) + 32) = (__int64)(v1011);
    *(__int64*)((char*)(v1005) + 64) = (__int64)(v1013);
    *(int*)((char*)(v1005) + 48) = (int)((unsigned int)(a3));
    v1014 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1015 = (__int64)(v1014 + (__int64)136);
    *(__int64*)((char*)(v1005) + 72) = (__int64)(v1015);
    (&((CallFrameStub*)v1005)->DefXMLNamespace)[0] = (__int64)((__int64)0);
    v1016 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(int*)((char*)(v1005) + 104) = (int)(v1016);
    v1017 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    *(__int64*)((char*)(v1005) + 112) = (__int64)(v1017);
    v1018 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
    *(__int64*)((char*)(v1005) + 120) = (__int64)(v1018);
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 24));
    *(__int64*)((char*)(v1005) + 128) = (__int64)(v1019);
    v1020 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1021 = (unsigned int)(v1020);
    v1022 = (unsigned int)(v1021 & (unsigned int)31);
    unsigned int v1027;
    if ((int)(v1022) > (int)9) {
        v1023 = (unsigned int)(v1020 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1023) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1024 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
            *(int*)((char*)(v1024)) += (int)1;
            goto L14205f56e;
        }
        if (v1022 != (unsigned int)10) {
            if ((int)(v1022) <= (int)10) goto L14205f56e;
            if ((int)(v1022) > (int)15) {
                if ((int)(v1022) > (int)17) goto L14205f56e;
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 24));
            } else {
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
            }
            if (v1025 == (__int64)0) goto L14205f56e;
            v1026 = (unsigned int)(*(int*)((char*)(v1025) + 32));
            v1027 = (unsigned int)(v1026 + (unsigned int)1);
            v1028 = (unsigned int)(v1027 & (unsigned int)(-1883242497));
            *(int*)((char*)(v1025) + 32) = (int)(v1028);
            goto L14205f56e;
        }
        v1029 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
        *(int*)((char*)(v1029) + 24) += (int)1;
    }
    L14205f56e:;
    v1030 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1031 = (__int64)(*(int*)((char*)(v1005) + 48));
    v1032 = (__int64)(*(__int64*)((char*)(v1030) + 64));
    v1033 = (__int64)(v1030 + (__int64)64);
    *(__int64*)((char*)(v1005) + 80) = (__int64)(v1032);
    v1034 = (__int64)(*(__int64*)((char*)(v1033) + 8));
    *(__int64*)((char*)(v1005) + 96) = (__int64)(v1034);
    v1035 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    v1036 = (__int64)(*(__int64*)((char*)(v1035) + 152));
    v1037 = (__int64)(*(__int64*)((char*)(v1036) + 344));
    v1038 = (__int64)(*(__int64*)((char*)(v1037) + (v1031)*8));
    v1039 = (unsigned int)(*(unsigned short*)((char*)(v1038) + 28));
    v1040 = (unsigned short)((unsigned short)(v1039) + (unsigned short)1);
    FUN_1420c97b0((__int64)(v1033), (unsigned short)(v1040), (__int64)(v1031));
    v1054 = (unsigned int)(*(unsigned short*)((char*)(v1038) + 32));
    v1055 = (__int64)(*(__int64*)((char*)(v1005) + 24));
    FUN_1420c96a0((__int64)(v1055), (int)((int)(v1054)));
    v1069 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    v1070 = (__int64)(*(__int64*)((char*)(v1069) + 40));
    v1071 = (__int64)(v1070 + (__int64)640);
    v1072 = (__int64)(*(__int64*)((char*)(v1071)));
    if (v1072 != (__int64)0) {
        v1073 = (__int64)(v1005 + (__int64)88);
        FUN_1420d1a30((__int64)(v1073), (__int64)(v1072));
        v1087 = (__int64)((__int64)&a5);
        if (v1087 != v1071) {
            v1088 = (__int64)(*(__int64*)((char*)(v1071)));
            if (v1088 != (__int64)0) {
                t19 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
                if (t19 != (unsigned char)0) {
                    v1089 = (__int64)(v1088 + (__int64)(-1));
                    *(__int64*)((char*)(v1071)) = (__int64)(v1089);
                    goto L14205f60d;
                }
                v1090 = (unsigned int)(*(int*)((char*)(v1088) + 32));
                t21 = (unsigned int)(v1090 & (unsigned int)4194303);
                if (t21 != (unsigned int)0) {
                    v1091 = (unsigned int)(v1090 - (unsigned int)1);
                    *(int*)((char*)(v1088) + 32) = (int)(v1091);
                    FUN_1420c6790((__int64)(v1088));
                }
            }
            L14205f60d:;
            *(__int64*)((char*)(v1071)) = (__int64)((__int64)0);
        }
    }
    v1107 = (__int64)(v1005);
    return (__int64)(v1107);
}
}   // namespace f4m_14205f480

// @f4 0x14205f680
namespace f4m_14205f680 {
struct Shared_14205f680;

struct Record_14205f680 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    Shared_14205f680* shared;   // 0x40
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint64_t unk58;
    uint16_t unk60;
    uint16_t unk62;
    uint8_t unk64;
    uint8_t unk65;
};

void FUN_14210ebf0(Shared_14205f680* shared);

Record_14205f680* FUN_14205f680(Record_14205f680* self, const Record_14205f680* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk24 = other->unk24;
    self->unk28 = other->unk28;
    self->unk2c = other->unk2c;
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    if (other->shared)
        FUN_14210ebf0(other->shared);
    self->shared = other->shared;
    self->unk48 = other->unk48;
    self->unk4c = other->unk4c;
    self->unk50 = other->unk50;
    self->unk58 = other->unk58;
    self->unk60 = other->unk60;
    self->unk62 = other->unk62;
    self->unk64 = other->unk64;
    self->unk65 = other->unk65;
    return self;
}
}   // namespace f4m_14205f680

// @f4 0x14205f740
namespace f4m_14205f740 {
// src: PC_PDB_2019 0x14205f740
namespace Scaleform { namespace Render {
class Cxform
{
public:
    uint8_t pad[32];
    Cxform();
};
}}

struct CharPosInfo
{
    Scaleform::Render::Cxform ColorTransform;  // 0x00
    float m[8];              // 0x20
    uint64_t pFilters;       // 0x40
    volatile uint64_t RatioDepth;   // 0x48 (Ratio + Depth)
    uint32_t CharacterId;    // 0x50
    uint32_t pad50;
    const char* volatile ClassName; // 0x58
    volatile uint32_t ClipFlags;    // 0x60 (ClipDepth + Flags)
    uint8_t BlendMode;       // 0x64
    uint8_t Visible;         // 0x65
    CharPosInfo();
};

CharPosInfo::CharPosInfo()
    : ColorTransform()
{
    this->m[0] = 1.0f;
    this->m[1] = 0.0f;
    this->m[2] = 0.0f;
    this->m[3] = 0.0f;
    this->m[4] = 0.0f;
    this->m[5] = 1.0f;
    this->m[6] = 0.0f;
    this->m[7] = 0.0f;
    this->pFilters = 0;
    this->CharacterId = 0x40000;
    this->ClipFlags = 0;
    this->RatioDepth = 0;
    this->ClassName = 0;
    this->BlendMode = 0;
    this->Visible = 1;
}
}   // namespace f4m_14205f740

// @f4 0x14205f840
namespace f4m_14205f840 {
struct Object;
struct Object2;
struct Class;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0x5c];
    Object2* m80; // +0x80
    uint8_t pad88[0x8];
    Object4* m90; // +0x90
    uint8_t pad98[0x30];
    Object7* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Class
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
};

struct Object4
{
    uint8_t pad0[0xc8];
    Object5* mc8; // +0xc8
};

struct Object5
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
    virtual void* vf10(Object*, void*);
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object7
{
    uint8_t pad0[0x88];
    Object8* m88; // +0x88
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142eaf400[];
extern unsigned char DAT_142eaf4a0[];
void* FUN_1420c6790(void*);

void* FUN_14205f840(Class* apThis, Object* t)
{
    void* value2 = t->m80->m18;
    apThis->m20 = 1;
    (&apThis->m0)[0] = DAT_142eaf400;
    apThis->m8 = value2;
    apThis->m28 = t;
    t->m20 = (t->m20 + 1) & 0x8fbfffff;
    apThis->m30 = 0;
    (&apThis->m0)[0] = DAT_142eaf4a0;
    apThis->m38 = 0;
    Object6* value7;
    if (t->m90 != 0)
    {
        Object5* value6 = t->m90->mc8;
        if (t->m90->mc8->m88 == 0)
        {
            void* value4 = t->m90->mc8;
            t->m90->mc8->vf10(t, value2);
            value6 = (Object5*)value4;
        }
        value7 = (Object6*)value6->m88;
    }
    else
    {
        value7 = 0;
    }
    apThis->m40 = value7;
    if (value7 != 0)
    {
        value7->m20 = (value7->m20 + 1) & 0x8fbfffff;
    }
    apThis->m48 = 0;
    void* value17 = t->mc8;
    if ((void*)apThis != (void*)t->mc8->m88)
    {
        Object7* value16 = t->mc8;
        if (t->mc8->m88 != 0)
        {
            void* value15;
            if ((((unsigned __int64)t->mc8->m88) & 1) != 0)
            {
                void* value10 = t->mc8;
                t->mc8->m88 = (Object8*)((uint8_t*)t->mc8->m88 - 1);
                value15 = value10;
            }
            else
            {
                void* value14 = t->mc8;
                if ((t->mc8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value11 = t->mc8->m88;
                    void* value12 = t->mc8;
                    t->mc8->m88->m20 = t->mc8->m88->m20 - 1;
                    FUN_1420c6790(value11);
                    value14 = value12;
                }
                value15 = value14;
            }
            value16 = (Object7*)value15;
        }
        value16->m88 = (Object8*)apThis;
        value17 = value16;
    }
    return apThis;
}
}   // namespace f4m_14205f840

// @f4 0x14205fa60
namespace f4m_14205fa60 {
// Same code as 0x1400aa410 (matched). Original name unknown.

struct Integer {
    int value;
};

Integer* FUN_14205fa60(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_14205fa60

// @f4 0x14205fd00
namespace f4m_14205fd00 {
// Source record: two pointer-sized values pulled out of the caller's record.
struct InitSource {
    void* first;
    void* second;
};

// Destination object: three leading pointer-sized slots are cleared.
struct InitTarget {
    void* slot0;
    void* slot1;
    void* slot2;
};

extern "C" void FUN_142080360(void* target, void* first, void* second);

// FUN_14205fd00: clear the target's head, then seed it from the source record.
InitTarget* FUN_14205fd00(InitTarget* target, const InitSource* source)
{
    target->slot0 = NULL;
    target->slot1 = NULL;
    target->slot2 = NULL;
    FUN_142080360(target, source->first, source->second);
    return target;
}
}   // namespace f4m_14205fd00

// @f4 0x14205fd60
namespace f4m_14205fd60 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14205fd60 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eaf3e0[];
uint8_t* FUN_142122ec0(uint8_t*);
uint8_t* FUN_1421afe90(uint8_t*);

struct Vol14205fd60_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t FUN_14205fd60(uint8_t* a0)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol14205fd60_8_uint32_t*)(a0))->f = 1;
    *(uint32_t*)(a0 + 0x10) = 0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eaf3e0;
    FUN_142122ec0((a0 + 0x18));
    FUN_1421afe90((a0 + 0x28));
    *(uint64_t*)(a0 + 0xe0) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xe8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xf0) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xf8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x100) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x108) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x110) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x118) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x120) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x128) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x130) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x138) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x140) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x148) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x150) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x158) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x160) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x168) = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace f4m_14205fd60

// @f4 0x14205fe30
namespace f4m_14205fe30 {
extern "C" void FUN_14210ebf0(void* self);

struct FUN_14205fe30_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" FUN_14205fe30_Struct* FUN_14205fe30(FUN_14205fe30_Struct* self, FUN_14205fe30_Struct* src)
{
    self->unk00 = src->unk00;
    void* p = src->unk08;
    if (p != nullptr) {
        FUN_14210ebf0(p);
    }
    self->unk08 = src->unk08;
    return self;
}
}   // namespace f4m_14205fe30

// @f4 0x14205feb0
namespace f4m_14205feb0 {
// src: PC_PDB_2019 0x14205feb0
extern uint8_t DAT_142eb2e00[];
extern uint8_t DAT_142eb31b0[];
struct ResourceId { unsigned int value; };
void FUN_142203d50(void* self, void* a, void* b, void* c, ResourceId* id);

struct FrameCounter
{
    uint64_t vptr0;
    uint8_t pad08[0x10];
    uint64_t vptr18;
    uint8_t pad20[0xb8];
    volatile uint64_t field_d8;
    FrameCounter(void* def, void* root, void* parent, ResourceId* id);
};

FrameCounter::FrameCounter(void* def, void* root, void* parent, ResourceId* id)
{
    ResourceId local = *id;
    FUN_142203d50(this, def, root, parent, &local);
    this->vptr0 = (uint64_t)DAT_142eb2e00;
    this->vptr18 = (uint64_t)DAT_142eb31b0;
    this->field_d8 = 0;
}
}   // namespace f4m_14205feb0
