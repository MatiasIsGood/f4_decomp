// src/f4staging/f4blk_140d80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d8a0d0
namespace f4m_140d8a0d0 {
uint32_t FUN_140daeda0(char*, float);
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d8a0d0(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[261](arg0, 6);
        float value6 = DAT_142c48d60;
        return FUN_140daeda0(arg0, value6);
    }
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x130));
    uint32_t value2 = value1 & 0x1e0000;
    if (value2 == 0xC0000) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 0);
    }
    return value2;
}
}   // namespace f4m_140d8a0d0

// @f4 0x140d8a130
namespace f4m_140d8a130 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d8a130(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (arg1 != 0) {
        return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 4);
    }
    return (*reinterpret_cast<uint32_t (***)(char*, uint32_t)>(arg0))[261](arg0, 0);
}
}   // namespace f4m_140d8a130

// @f4 0x140d8a160
namespace f4m_140d8a160 {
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
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual void s145();
    virtual void s146();
    virtual void s147();
    virtual void s148();
    virtual void s149();
    virtual void s150();
    virtual void s151();
    virtual void s152();
    virtual void s153();
    virtual void s154();
    virtual void s155();
    virtual void s156();
    virtual void s157();
    virtual void s158();
    virtual void s159();
    virtual void s160();
    virtual void s161();
    virtual void s162();
    virtual void s163();
    virtual void s164();
    virtual void s165();
    virtual void s166();
    virtual void s167();
    virtual void s168();
    virtual void s169();
    virtual void s170();
    virtual void s171();
    virtual void s172();
    virtual void s173();
    virtual void s174();
    virtual void s175();
    virtual void s176();
    virtual void s177();
    virtual void s178();
    virtual void s179();
    virtual void s180();
    virtual void s181();
    virtual void s182();
    virtual void s183();
    virtual void s184();
    virtual void s185();
    virtual void s186();
    virtual void s187();
    virtual void s188();
    virtual void s189();
    virtual void s190();
    virtual void s191();
    virtual unsigned char s192(unsigned char);
};

static inline bool IsRagdollState(unsigned int state)
{
    if (state == 7)
        return true;
    return state == 6;
}

unsigned char FUN_140d8a160(__int64 actor)
{
    unsigned char bgraphWantsRagdoll = 0;
    unsigned int actorFlags = *(unsigned int*)((char*)actor + 0x2d0);
    __int64 self = actor;
    unsigned int lethalValue = actorFlags >> 0x1f;
    unsigned char lethalBit = (unsigned char)((unsigned char)lethalValue & (unsigned char)1);
    if (lethalBit == 0)
    {
        unsigned char state = ((vc0*)actor)->s192(1);
        if (state != 0)
        {
            unsigned char animFlag = *(unsigned char*)((char*)self + 0x134);
            if ((animFlag & 1) == 0)
                goto fail;
        }
        unsigned int stateFlags = *(unsigned int*)((char*)self + 0x130);
        unsigned int ragdollState = (stateFlags >> 0x15) & 0xf;
        if (ragdollState == 0)
            goto doCall;
        if (IsRagdollState(ragdollState))
            goto doCall;
        goto fail;
    doCall:
        __int64 graph = *(__int64*)((char*)self + 0x48);
        __int64 graphThis = self + 0x48;
        __int64 outParam = (__int64)&bgraphWantsRagdoll;
        unsigned int request = 10;
        unsigned char graphResult = ((unsigned char (*)(__int64, int, __int64))(*(__int64*)((char*)graph + 0x88)))(graphThis, (int)request, outParam);
        if (graphResult != 0)
        {
            if (bgraphWantsRagdoll != 0)
                goto fail;
        }
        return 0;
    }
fail:
    return 1;
}
}   // namespace f4m_140d8a160

// @f4 0x140d8a1f0
namespace f4m_140d8a1f0 {
// Reports the flags of the sub-object at +0x300.  src: traced callee
extern "C" uint32_t FUN_140e749a0(void* object);
// Routes the request through the global manager.  src: traced callee
extern "C" void FUN_140d5b7b0(void* manager, void* self, uint8_t arg2, uint32_t arg3,
                              uint32_t arg5);
// Routes the request directly through the object.  src: traced callee
extern "C" void FUN_140db4840(void* self, uint8_t arg2, uint32_t arg3, uint32_t arg5);

// The global manager used by the first route.  src: reasoned name
extern "C" void* DAT_145ac64f0;

// The object; only the sub-object pointer at +0x300 is read.  src: reasoned name
struct Owner {
    uint8_t m_pad000[0x300];
    void* m_pSub300;  // +0x300
};

// src: reasoned name — picks the routing path and forwards the request.
void FUN_140d8a1f0(Owner* self, uint8_t arg2, uint32_t arg3, uint8_t arg4, uint32_t arg5)
{
    uint8_t flag;

    if (self->m_pSub300 != NULL) {
        uint32_t subFlags = FUN_140e749a0(self->m_pSub300);
        if ((subFlags | arg3) & 0xC)
            goto no;
    }

    flag = 1;
    goto done;

no:
    flag = 0;

done:
    if (arg4 && (flag || arg2))
        FUN_140d5b7b0(DAT_145ac64f0, self, arg2, arg3, arg5);
    else
        FUN_140db4840(self, arg2, arg3, arg5);
}
}   // namespace f4m_140d8a1f0

// @f4 0x140d8a370
namespace f4m_140d8a370 {
extern "C" void FUN_140e2a1f0(void* self);
extern "C" void FUN_140e3cc70(void* self);

extern "C" void FUN_140d8a370(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x300);
    if (obj != nullptr) {
        FUN_140e2a1f0(obj);
        void* obj2 = *reinterpret_cast<void**>(p + 0x300);
        FUN_140e3cc70(obj2);
    }
}
}   // namespace f4m_140d8a370

// @f4 0x140d8a610
namespace f4m_140d8a610 {
struct Part;
bool FUN_140e3b010(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140d8a610();
};

// Hands the part on when there is one.
bool Owner::FUN_140d8a610()
{
    if (part)
        return FUN_140e3b010(part);
    return false;
}
}   // namespace f4m_140d8a610

// @f4 0x140d8a630
namespace f4m_140d8a630 {
struct Part;
bool FUN_140e3b030(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    bool FUN_140d8a630();
};

// Hands the part on when there is one.
bool Owner::FUN_140d8a630()
{
    if (part)
        return FUN_140e3b030(part);
    return false;
}
}   // namespace f4m_140d8a630

// @f4 0x140d8a650
namespace f4m_140d8a650 {
uint32_t FUN_14040cf00(void*, void*);

bool FUN_140d8a650(void* object, void* object2)
{
    if (object2 != 0) {
        if (FUN_14040cf00(object2, object) != 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140d8a650

// @f4 0x140d8a680
namespace f4m_140d8a680 {
// The object FUN_141c93980 finds; virtual slot 4 is called on it.
struct FoundObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
};

// The container searched (returned by the owner's virtual slot 0x8C).
struct SearchContainer
{
	void* unk00;
};

extern char DAT_1458d54a0;

FoundObject* FUN_141c93980(SearchContainer* a_container, void* a_key, bool a_arg3, bool a_arg4);

struct ContainerOwner
{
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
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void Unk5D();
	virtual void Unk5E();
	virtual void Unk5F();
	virtual void Unk60();
	virtual void Unk61();
	virtual void Unk62();
	virtual void Unk63();
	virtual void Unk64();
	virtual void Unk65();
	virtual void Unk66();
	virtual void Unk67();
	virtual void Unk68();
	virtual void Unk69();
	virtual void Unk6A();
	virtual void Unk6B();
	virtual void Unk6C();
	virtual void Unk6D();
	virtual void Unk6E();
	virtual void Unk6F();
	virtual void Unk70();
	virtual void Unk71();
	virtual void Unk72();
	virtual void Unk73();
	virtual void Unk74();
	virtual void Unk75();
	virtual void Unk76();
	virtual void Unk77();
	virtual void Unk78();
	virtual void Unk79();
	virtual void Unk7A();
	virtual void Unk7B();
	virtual void Unk7C();
	virtual void Unk7D();
	virtual void Unk7E();
	virtual void Unk7F();
	virtual void Unk80();
	virtual void Unk81();
	virtual void Unk82();
	virtual void Unk83();
	virtual void Unk84();
	virtual void Unk85();
	virtual void Unk86();
	virtual void Unk87();
	virtual void Unk88();
	virtual void Unk89();
	virtual void Unk8A();
	virtual void Unk8B();
	virtual SearchContainer* GetContainer();

	void FUN_140d8a680();
};

// Looks DAT_1458d54a0 up in the owner's container and, when something is found, calls its virtual slot 4.
void ContainerOwner::FUN_140d8a680()
{
	FoundObject* found = FUN_141c93980(GetContainer(), &DAT_1458d54a0, true, true);
	if (found)
		found->Unk04();
}
}   // namespace f4m_140d8a680
