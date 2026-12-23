// src/f4staging/f4blk_140fc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140fcc100
namespace f4m_140fcc100 {
class ArrowProjectile;

ArrowProjectile* FUN_140fcc100(ArrowProjectile* self)
{
    return self;
}
}   // namespace f4m_140fcc100

// @f4 0x140fcc110
namespace f4m_140fcc110 {
class ArrowProjectile;

ArrowProjectile* FUN_140fcc110(ArrowProjectile* self)
{
    return self;
}
}   // namespace f4m_140fcc110

// @f4 0x140fcc120
namespace f4m_140fcc120 {
class ArrowProjectile;

bool FUN_140fcc120(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcc120

// @f4 0x140fcc130
namespace f4m_140fcc130 {
class ArrowProjectile;

bool FUN_140fcc130(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fcc130

// @f4 0x140fcc140
namespace f4m_140fcc140 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(uint32_t value, void* pointer);
};

struct Node
{
    uint8_t unknown000[0x80];
    Interface unknown080;
};

struct Object
{
    uint8_t unknown000[0x178];
    Node* unknown178;
};

bool FUN_140fcc140(Object* object, uint32_t value)
{
    Node* node = object->unknown178;
    if (node != NULL && node->unknown080.unknown008(value, NULL))
        return true;
    return false;
}
}   // namespace f4m_140fcc140

// @f4 0x140fcc180
namespace f4m_140fcc180 {
struct Object;
class Type1_178;

struct Object
{
	char pad00[0x178];
	Type1_178* p178;
};

class Type1_178
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
};

void FUN_140408430(Object*);

void FUN_140fcc180(Object* apThis)
{
	Type1_178* v0 = apThis->p178;
	if (v0)
	{
	v0->V144();
	return;
	}
	FUN_140408430(apThis);
}
}   // namespace f4m_140fcc180

// @f4 0x140fcc1b0
namespace f4m_140fcc1b0 {
__int64 FUN_1403b49a0(__int64);
unsigned char FUN_140debcb0(__int64, int);
__int64 FUN_141d7f660(__int64);
__int64 FUN_141d7f7c0(__int64, __int64);

unsigned char FUN_140fcc1b0(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value = *(__int64*)((char*)obj + 0x170);
    if (value != 0) {
        if (*(__int64*)((char*)obj + 0xb8) != 0) {
            FUN_141d7f7c0(value, (__int64)&value2);
            if ((int)value2 != 2147483647) {
                value3 = FUN_141d7f660(*(__int64*)((char*)obj + 0x170));
            } else {
                value3 = 0;
            }
            value4 = FUN_1403b49a0(*(__int64*)((char*)obj + 0xb8));
            value5 = value4;
            if (value3 != 0) {
                if (value4 != 0) {
                    value4 = FUN_140debcb0(value5, (unsigned int)*(int*)FUN_141d7f7c0(*(__int64*)((char*)obj + 0x170), (__int64)&value6));
                    if ((unsigned char)value4 == 0) goto done;
                }
                return 0;
            }
            done:
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_140fcc1b0

// @f4 0x140fcc270
namespace f4m_140fcc270 {
class BarrierProjectile;

// src: RTTI (slot 205 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fcc270(BarrierProjectile* object)
{
}
}   // namespace f4m_140fcc270

// @f4 0x140fcc280
namespace f4m_140fcc280 {
class NiPoint4
{
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o)
    {
        x = o.x; y = o.y; z = o.z; w = o.w;
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    __declspec(noalias) void FromEulerAnglesZXY(float fZ, float fX, float fY);
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3  m_Translate;
    float     m_fScale;
};

class NiAVObject
{
public:
    uint8_t     pad00[0x30];
    NiTransform m_kLocal;
};

class BGSExplosion;
class TESBoundObject
{
public:
    uint8_t       pad00[0xe8];
    BGSExplosion* pExplosion;
};

struct OBJ_REFR
{
    NiPoint3        Angle;
    uint32_t        pad0C;
    NiPoint3        Location;
    uint32_t        pad1C;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void Vf141();
    virtual void Vf142();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146();
    virtual void Vf147();
    virtual void Vf148();
    virtual void Vf149();
    virtual void Vf150();
    virtual void Vf151();
    virtual void Vf152();
    virtual void Vf153();
    virtual void Vf154();
    virtual void Vf155();
    virtual void Vf156();
    virtual void Vf157();
    virtual void Vf158();
    virtual void Vf159();
    virtual void Vf160();
    virtual void Vf161();
    virtual void Vf162();
    virtual void Vf163();
    virtual void Vf164();
    virtual void Vf165();
    virtual void Vf166();
    virtual void Vf167();
    virtual void Vf168();
    virtual void Vf169();
    virtual void Vf170();
    virtual void Vf171();
    virtual void Vf172();
    virtual void Vf173();
    virtual void Vf174();
    virtual void Vf175();
    virtual void Vf176();
    virtual void Vf177();
    virtual void Vf178();
    virtual void Vf179();
    virtual void Vf180();
    virtual void Vf181();
    virtual void Vf182();
    virtual void Vf183();
    virtual void Vf184();
    virtual void Vf185();
    virtual void Vf186();
    virtual void Vf187();
    virtual void Vf188();
    virtual void Vf189();
    virtual void Vf190();
    virtual void Vf191();
    virtual void Vf192();
    virtual void Vf193();
    virtual void Vf194();
    virtual void Vf195();
    virtual void Vf196();
    virtual void Vf197();
    virtual void Vf198();
    virtual void Vf199();
    virtual void Vf200();
    virtual void Vf201();
    virtual void Vf202();
    virtual void Vf203();
    virtual void Vf204();
    virtual void Vf205();
    virtual void Vf206();
    virtual void Vf207();
    virtual void Vf208();
    virtual void Vf209();
    virtual void Vf210();
    virtual void Vf211();
    virtual void Vf212();
    virtual void Vf213();
    virtual void Vf214();
    virtual void Vf215();
    virtual bool IsExplosionUpdatable() const;   // 0x6c0

    uint8_t  pad08[0xc0 - 8];
    OBJ_REFR data;
};

class Projectile : public TESObjectREFR
{
public:
    void PostLoad3D(NiAVObject* ap3D);

    uint8_t       padE8[0x1c0 - 0xe8];
    BGSExplosion* pExplosion;
};

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

// src: PC_PDB_2019 0x140fcc280
void Projectile::PostLoad3D(NiAVObject* ap3D)
{
    if (IsExplosionUpdatable())
        pExplosion = data.pObjectReference->pExplosion;
    NiAVObject* p3D = ap3D ? ap3D : Get3D();
    if (!p3D)
        return;
    p3D->m_kLocal.m_Translate = data.Location;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    p3D->m_kLocal.m_Rotate = kRotate;
}
}   // namespace f4m_140fcc280
