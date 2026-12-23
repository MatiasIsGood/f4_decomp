// src/f4staging/f4blk_140fc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fcb600
namespace f4m_140fcb600 {
struct Node { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };
struct Inner { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };

void FUN_141ac8770(void* p);
bool FUN_1403f6880(Node* n);
void FUN_1403f6440(Node* n);
bool FUN_14011b060(void* mgr, uint32_t id);
extern void* DAT_1458cf080;

struct Obj
{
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
    virtual void Func140(bool b);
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
    virtual Inner* Get460();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V580();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void Fin660();
    char pad[0x14 - 8];
    uint32_t id;
    char pad18[0x1b0 - 0x18];
    char sub[0xb0];
    uint64_t flags;
};

void FUN_140fcb600(Obj* self)
{
    bool b = (self->flags >> 25) & 1;
    if (!b)
    {
        FUN_141ac8770(self->sub);
        Inner* inner = self->Get460();
        if (inner)
        {
            Node* n = inner->Get20();
            if (n && FUN_1403f6880(n))
                FUN_1403f6440(n);
        }
        self->Func140(true);
        if (!FUN_14011b060(DAT_1458cf080, self->id))
            self->V580();
        self->flags |= 0x2000000;
        self->Fin660();
    }
}
}   // namespace f4m_140fcb600

// @f4 0x140fcb6c0
namespace f4m_140fcb6c0 {
class ArrowProjectile;

// src: RTTI (slot 204 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fcb6c0(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcb6c0

// @f4 0x140fcbe90
namespace f4m_140fcbe90 {
class ArrowProjectile;

// src: RTTI (slot 171 of ArrowProjectile's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fcbe90(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcbe90

// @f4 0x140fcbea0
namespace f4m_140fcbea0 {
struct Object;
class Type1_170;

struct Object
{
	char pad00[0x170];
	Type1_170* p170;
	unsigned __int64 u178;
};

class Type1_170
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
};

void FUN_140fd3a20();
void FUN_140402520(Object*, unsigned __int64);

void FUN_140fcbea0(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis->p170)
	{
	if (apThis->u178)
	{
	FUN_140fd3a20();
	}
	}
	Type1_170* v0 = apThis->p170;
	if (v0)
	{
	v0->V47();
	}
	FUN_140402520(apThis, auiArg1);
}
}   // namespace f4m_140fcbea0
