// src/f4staging/f4blk_140e10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e151d0
namespace f4m_140e151d0 {
struct ByteField_140e151d0 {
    uint8_t unk00[0x1a];             
    uint8_t code;                    
};

struct ReturnedObject_140e151d0 {
    uint8_t unk00[0xb8];             
    ByteField_140e151d0* unkB8;      
};

struct SubObject_140e151d0 {
    uint8_t unk00[0x20];             
    void* unk20;                     
};

struct MainObject_140e151d0 {
    uint8_t unk00[0x2d0];            
    uint32_t flags;                  
    uint8_t unk2d4[0x2c];            
    SubObject_140e151d0* subObject;  
};

extern "C" {
    extern int DAT_1438cce04;
}

void FUN_140e77ba0(SubObject_140e151d0* sub, int* value, MainObject_140e151d0* obj, void* arg);
ReturnedObject_140e151d0* FUN_14006b2a0();
void FUN_140e10a60(MainObject_140e151d0* obj, ByteField_140e151d0* field);
void FUN_140717db0(void* target, int flags);

void FUN_140e151d0(MainObject_140e151d0* obj, void* arg)
{
    SubObject_140e151d0* first = obj->subObject;
    if (first != 0) {
        int value = DAT_1438cce04;
        FUN_140e77ba0(first, &value, obj, arg);
    }

    ByteField_140e151d0* field = FUN_14006b2a0()->unkB8;
    if (field != 0 && field->code == 0x19) {
        FUN_140e10a60(obj, field);
    }

    SubObject_140e151d0* second = obj->subObject;
    if (second != 0 && second->unk20 != 0) {
        FUN_140717db0(second->unk20, 0);
    }

    obj->flags |= 0x10000;
}
}   // namespace f4m_140e151d0

// @f4 0x140e154a0
namespace f4m_140e154a0 {
struct Part;
void FUN_140e77d90(Part* part);

// An object with an optional part at +0x1f0.  src: reasoned name
struct Owner {
    char unknown000[0x1f0];
    Part* part;

    void FUN_140e154a0();
};

// Hands the part on when there is one.
void Owner::FUN_140e154a0()
{
    if (part)
        FUN_140e77d90(part);
}
}   // namespace f4m_140e154a0

// @f4 0x140e154c0
namespace f4m_140e154c0 {
// Always false (a trivial override).
bool FUN_140e154c0()
{
    return false;
}
}   // namespace f4m_140e154c0

// @f4 0x140e154d0
namespace f4m_140e154d0 {
extern "C" bool FUN_140e79b20(void* self);
extern "C" uint8_t FUN_140db6060(void* self);
extern "C" uint16_t FUN_140d79e90(void* self);
extern "C" uint32_t FUN_140666160(uint16_t a, uint8_t b);
extern "C" void FUN_14035b950(uint32_t value);

struct Cls_140e154d0 {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" void FUN_140e154d0(Cls_140e154d0* self)
{
    void* ptr = self->unk300;
    uint32_t r;
    if (ptr != nullptr && !FUN_140e79b20(ptr)) {
        uint8_t b = FUN_140db6060(self);
        uint16_t a = FUN_140d79e90(self);
        r = FUN_140666160(a, b);
    } else {
        r = 0;
    }
    FUN_14035b950(r);
}
}   // namespace f4m_140e154d0

// @f4 0x140e15540
namespace f4m_140e15540 {
extern "C" bool FUN_140e79b20(void* self);
extern "C" uint8_t FUN_140db6060(void* self);
extern "C" uint16_t FUN_140d79e90(void* self);
extern "C" uint32_t FUN_140666160(uint16_t a, uint8_t b);

struct Cls_140e15540 {
    uint8_t unk00[0x300];
    void* ptr300;
};

extern "C" uint32_t FUN_140e15540(Cls_140e15540* self)
{
    void* p = self->ptr300;
    if (p != nullptr && !FUN_140e79b20(p)) {
        uint8_t b = FUN_140db6060(self);
        uint16_t a = FUN_140d79e90(self);
        return FUN_140666160(a, b);
    }
    return 0;
}
}   // namespace f4m_140e15540

// @f4 0x140e155a0
namespace f4m_140e155a0 {
// Always false (a trivial override).
bool FUN_140e155a0()
{
    return false;
}
}   // namespace f4m_140e155a0

// @f4 0x140e155b0
namespace f4m_140e155b0 {
struct Object;

struct Member110_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x110];
	Member110_Object k110;
	unsigned char u120;
};

void FUN_140c6b820(void*, unsigned int, unsigned int);
unsigned char FUN_140d73f50(Object*);

void FUN_140e155b0(Object* apThis, unsigned int auiArg1)
{
	if ((apThis->u120 & 2))
	{
	if ((unsigned int)auiArg1 != 0xb)
	{
	FUN_140c6b820(&apThis->k110, 0xb, 0);
	}
	}
	unsigned char r1 = FUN_140d73f50(apThis);
	if ((unsigned char)r1)
	{
	if ((unsigned int)auiArg1 != 0x29)
	{
	FUN_140c6b820(&apThis->k110, 0x29, 0);
	}
	}
}
}   // namespace f4m_140e155b0

// @f4 0x140e15620
namespace f4m_140e15620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void* f);
    virtual unsigned char vf4(void* f);
};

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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual Object2* vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual void vf254();
    virtual void vf255();
    virtual void vf256();
    virtual void vf257();
    virtual void vf258();
    virtual void vf259();
    virtual void vf260();
    virtual void vf261();
    virtual void vf262();
    virtual void vf263();
    virtual void vf264();
    virtual void vf265();
    virtual void vf266();
    virtual void vf267();
    virtual void vf268();
    virtual void vf269();
    virtual void vf270();
    virtual void vf271();
    virtual void vf272();
    virtual void vf273();
    virtual void vf274();
    virtual void vf275();
    virtual void vf276();
    virtual void vf277();
    virtual void vf278();
    virtual void vf279();
    virtual void vf280();
    virtual void vf281();
    virtual void vf282();
    virtual void vf283();
    virtual void vf284();
    virtual void vf285();
    virtual void vf286();
    virtual void vf287();
    virtual void vf288();
    virtual void vf289();
    uint8_t pad8[0x40];
    Object7 m48;
    uint8_t pad50[0xe4];
    int m134;
    uint8_t pad138[0x1c8];
    void* m300;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void* vf0(int);
    int m8;
};

struct Object6
{
    virtual void* vf0(int);
    int m8;
};

struct StackObj30
{
    uint8_t pad0[0x8];
    Object5* m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object6* m8;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
void FUN_1401bdc10(void*);
void FUN_1401c0640(void*);
void FUN_1402f7b50(void*, void*, int);
void FUN_140560d00(int, void*, void*, void*, void*);
void FUN_140d8a130(void*, unsigned char);
void FUN_140dd5310(void*, void*);
void FUN_140e13ba0(void*, void*, void*, int);
void FUN_140e47c70(void*);
void* FUN_140e47ca0(void*);
void* FUN_140e47d10(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140e15620(Object* apArg1)
{
    void* targetInstance;
    StackObj40 spellInstance;
    StackObj30 tmp3;
    Object4* removeRagdollFunctor;
    unsigned char tmp5;
    if (apArg1->m300 != 0)
    {
        void* result = FUN_140e47ca0(apArg1->m300);
        if (result != 0)
        {
            FUN_140d8a130(apArg1, 1);
            (&apArg1->m134)[0] &= 0xfffffffe;
            Object2* result3 = (Object2*)apArg1->vf162();
            Object3* value6 = result3->m0;
            if (result3->m0 != 0)
            {
                void* value4 = result3->m0;
                _InterlockedIncrement((long*)&result3->m0->m0);
                if (value4 != 0)
                {
                    FUN_1401c0640(value4);
                }
                value6 = (Object3*)value4;
            }
            if (apArg1->m300 != 0)
            {
                void* value7 = apArg1->m300;
                targetInstance = 0;
                void* result5 = FUN_140e47ca0(value7);
                void* result6 = FUN_140e47d10(apArg1->m300);
                FUN_1402f7b50(&spellInstance, result6, 0);
                FUN_1402f7b50(&tmp3, apArg1, 0);
                FUN_140560d00(0x35, result5, &spellInstance, &tmp3, &targetInstance);
                if (targetInstance != 0)
                {
                    FUN_140e13ba0(apArg1, targetInstance, result5, 0);
                }
                FUN_140e47c70(apArg1->m300);
                apArg1->vf289();
                tmp5 = 0;
                removeRagdollFunctor = 0;
                unsigned char graphResult = apArg1->m48.vf4(&removeRagdollFunctor);
                if (graphResult != 0)
                {
                    FUN_140dd5310(removeRagdollFunctor, &tmp5);
                }
                Object4* pGraph = removeRagdollFunctor;
                if (pGraph != 0)
                {
                    if (_InterlockedDecrement((long*)&pGraph->m8) == 0)
                    {
                        pGraph->vf0(1);
                    }
                }
                Object5* pTmp3 = tmp3.m8;
                if (pTmp3 != 0)
                {
                    if (_InterlockedDecrement((long*)&pTmp3->m8) == 0)
                    {
                        pTmp3->vf0(1);
                    }
                }
                Object6* pSpell = spellInstance.m8;
                if (pSpell != 0)
                {
                    if (_InterlockedDecrement((long*)&pSpell->m8) == 0)
                    {
                        pSpell->vf0(1);
                    }
                }
            }
            if (value6 != 0)
            {
                if (_InterlockedDecrement((long*)&value6->m0) == 0)
                {
                    FUN_1401bdc10(value6);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, value6, 0);
                }
            }
        }
    }
}
}   // namespace f4m_140e15620

// @f4 0x140e15820
namespace f4m_140e15820 {
extern const char DAT_142d418b8[];
extern void DAT_142bdf010();
extern unsigned __int64 DAT_1459d6fd0;
extern unsigned __int64 DAT_145ac64f0;
extern unsigned char DAT_145ac7290[];
extern unsigned DAT_145ac7298;

void FUN_140d5c6e0(void* instance, void* actor, int source, bool drawn, bool flag);
void FUN_140c63910(void* caster, bool interrupt);
void FUN_141b41d40(void* dest, const char* text);
void FUN_142936bcc(void (*fn)());
void FUN_14081d3f0(void* holder, void* name, int value);
void FUN_140e187c0(void* process, unsigned char type, void* visitor);
void FUN_1401ac9e0(void* inventory);
bool FUN_140e22df0(void* state, bool drawn);

struct MagicCaster {};
struct BGSInventoryList {};
struct AIProcess {};
struct IAnimationGraphManagerHolder {};

struct Actor {
    char pad0[0x48];
    IAnimationGraphManagerHolder graphHolder;
    char pad1[0xaf];
    BGSInventoryList* inventory;
    char pad2[0x200];
    AIProcess* currentProcess;
    char pad3[0xc0];
    MagicCaster* magicCasters[4];
    void* selectedSpell[4];
};

struct EquippedItemVisitor {
    Actor** capturedActor;
};

bool FUN_140e15820(void* self, bool abDrawn)
{
    Actor* actor = (Actor*)((char*)self - 0x128);
    bool drawnB;
    bool drawnA = false;
    if (actor->selectedSpell[0] != nullptr)
    {
        FUN_140d5c6e0((void*)DAT_145ac64f0, actor, 0, abDrawn, true);
        if (!abDrawn)
        {
            MagicCaster* caster = actor->magicCasters[0];
            if (caster)
                FUN_140c63910(caster, true);
        }
        drawnA = abDrawn;
    }
    int value = 1;
    drawnB = false;
    if (actor->selectedSpell[1] != nullptr)
    {
        FUN_140d5c6e0((void*)DAT_145ac64f0, actor, 1, abDrawn, true);
        if (!abDrawn)
        {
            MagicCaster* caster = actor->magicCasters[1];
            if (caster)
                FUN_140c63910(caster, true);
        }
        drawnB = abDrawn;
    }
    unsigned guard = DAT_145ac7298;
    if ((guard & 1) == 0)
    {
        DAT_145ac7298 = guard | 1;
        FUN_141b41d40(DAT_145ac7290, DAT_142d418b8);
        FUN_142936bcc(DAT_142bdf010);
    }
    if (drawnA || drawnB)
        value = 1;
    else
        value = 0;
    FUN_14081d3f0((char*)self - 0xe0, DAT_145ac7290, value);

    if (actor != (Actor*)DAT_1459d6fd0 && abDrawn)
    {
        AIProcess* process = *(AIProcess**)((char*)self + 0x1d8);
        if (process)
        {
            Actor* captured = actor;
            EquippedItemVisitor visitor;
            visitor.capturedActor = &captured;
            FUN_140e187c0(process, 0x2b, &visitor);
        }
    }
    BGSInventoryList* inventory = *(BGSInventoryList**)((char*)self - 0x30);
    if (inventory)
        FUN_1401ac9e0(inventory);
    return FUN_140e22df0(self, abDrawn);
}
}   // namespace f4m_140e15820

// @f4 0x140e15990
namespace f4m_140e15990 {
class TESForm;
class TBO_InstanceData;
class TESBoundObject;
class MagicItem;
class ActorValueInfo;
class Actor;

namespace MagicSystem { enum CastingSource { kLeftHand = 0, kRightHand = 1 }; }

enum SOUL_LEVEL { kSoulNone = 0, kSoulPetty = 1, kSoulLesser = 2,
                  kSoulCommon = 3, kSoulGreater = 4, kSoulGrand = 5 };

class MagicFormulas {
public:
    static SOUL_LEVEL GetActorSoulLevel(unsigned int auiLevel, bool abIsNPC) throw();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kKillBlowRecharge = 0x4e };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor* pActor, ...) throw();
};

namespace MagicUtilities {
    ActorValueInfo const* GetAssociatedResource(MagicItem const* apItem,
                                                MagicSystem::CastingSource aeSource) throw();
}

unsigned int GetConfiguredCategoryValue(unsigned int auiValue) throw();

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData) throw();
    struct RefCounted {
        void** m_vtbl;
        volatile long m_refCount;
    };
    void* m_p00;
    RefCounted* m_pObject;
    ~BGSObjectInstance() throw() {
        RefCounted* obj = m_pObject;
        if (obj) {
            if (_InterlockedDecrement(&obj->m_refCount) == 0)
                ((void (*)(RefCounted*, int))obj->m_vtbl[0])(obj, 1);
        }
    }
};

class MagicTargetBase {
public:
    virtual ~MagicTargetBase() throw();
    virtual void unk08() throw() {}
    virtual void unk10() throw() {}
    virtual void unk18() throw() {}
    virtual void unk20() throw() {}
    virtual void unk28() throw() {}
    virtual void apply(int count, ActorValueInfo* resource, float scale) throw() {}
};

class Actor {
public:
    unsigned char pad00[0x58];
    MagicTargetBase magicTarget;

    bool IsNPC() throw();
    unsigned short GetLevel() const throw();

    void HandleKillBlowRecharge(Actor* apTarget, TESBoundObject* apItemUsed,
                                MagicItem* apEnchantment, MagicSystem::CastingSource aeWhichHand) throw();
};

// src: PC_PDB_2019 0x140e15990
void Actor::HandleKillBlowRecharge(Actor* apTarget, TESBoundObject* apItemUsed,
                                   MagicItem* apEnchantment, MagicSystem::CastingSource aeWhichHand) throw()
{
    if (!apTarget)
        return;

    float fsoulPct = 0.0f;
    BGSObjectInstance targetInstance((TESForm*)apTarget, 0);
    BGSObjectInstance itemInstance((TESForm*)apItemUsed, 0);

    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kKillBlowRecharge,
                                    this, &targetInstance, &itemInstance, &fsoulPct);

    ActorValueInfo const* resource = MagicUtilities::GetAssociatedResource(
        (MagicItem const*)apEnchantment, aeWhichHand);

    if (fsoulPct > 0.0f && resource) {
        void** vtbl = *(void***)((char*)this + 0x58);
        bool isNPC = apTarget->IsNPC();
        unsigned short level = apTarget->GetLevel();
        SOUL_LEVEL soulLevel = MagicFormulas::GetActorSoulLevel(level, isNPC);
        typedef void (*ApplyFn)(void*, int, ActorValueInfo*, float);
        ((ApplyFn)vtbl[6])((char*)this + 0x58, 2, (ActorValueInfo*)resource,
                           (float)GetConfiguredCategoryValue((unsigned int)soulLevel) * fsoulPct);
    }
}
}   // namespace f4m_140e15990

// @f4 0x140e15ad0
namespace f4m_140e15ad0 {
// The engine's thread-local allocation guard.  src: reasoned name
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* manager, int* state);

// The saved allocation guard value.  src: reasoned name
struct ThreadFlagGuard { uint32_t m_saved; };

// One scheduled entry: a remaining time followed by the next entry.
// src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    float m_fTime;       // 0x08
    uint8_t m_auGap0c[4];
    Entry* m_pNext;      // 0x10
};

// The holder whose first list starts at 0x408.  src: reasoned name
struct Holder
{
    uint8_t m_auGap000[0x408];
    Entry* m_pHead;      // 0x408
};

// src: reasoned name — advances the schedule times, dropping expired entries.
void FUN_140e15ad0(Holder* self, float amount)
{
    ThreadFlagGuard guard;
    guard.m_saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5c;

    Entry* prev = NULL;
    Entry* entry = self->m_pHead;
    while (entry != NULL)
    {
        float time = entry->m_fTime;
        if (!(time >= 0.0f))
        {
            Entry* removed = entry;
            entry = entry->m_pNext;
            if (prev != NULL)
                prev->m_pNext = entry;
            else
                self->m_pHead = entry;

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)DAT_1438cc980)->Deallocate(removed, false);
        }
        else
        {
            entry->m_fTime = time - amount;
            prev = entry;
            entry = entry->m_pNext;
        }
    }

    DAT_146a8c9c0 = guard.m_saved;
}
}   // namespace f4m_140e15ad0

// @f4 0x140e15bd0
namespace f4m_140e15bd0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

struct MemoryScope
{
    explicit MemoryScope(uint32_t value) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryScope() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Node_140e15bd0
{
    char pad[0x10];
    Node_140e15bd0* next;   // 0x10
};

struct Owner_140e15bd0
{
    char pad[0x408];
    Node_140e15bd0* head;   // 0x408

    void FUN_140e15bd0();
};

void Owner_140e15bd0::FUN_140e15bd0()
{
    MemoryScope scope(0x5c);
    while (head)
    {
        Node_140e15bd0* node = head;
        head = node->next;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
    }
}
}   // namespace f4m_140e15bd0

// @f4 0x140e15c90
namespace f4m_140e15c90 {
namespace MagicSystem { enum CastingSource : int; }
class MagicItem;
class MagicItemTraversalFunctor;
class MagicCaster {
public:
    void SelectSpell();
    void DeselectSpell();
    void PrepareCastingSounds(MagicItem*);
};
class Actor;
class MagicItem : public TESForm {
public:
    void Traverse(MagicItemTraversalFunctor&) const;
    void Unload(bool);
    void Preload();
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
template<class T, class Handle> class BSPointerHandle { public: unsigned int handle; };
template<int Bits, int Age> class BSUntypedPointerHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefrHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    RefrHandle GetHandle();
};
template<class T> class NiPointer;
extern bool FUN_14000ac90(const RefrHandle&, NiPointer<TESObjectREFR>&) throw();
template<class T> class NiPointer {
public:
    T* ptr;
    explicit NiPointer(const RefrHandle& handle) : ptr(0) { FUN_14000ac90(handle, *this); }
    ~NiPointer() { if (ptr) ptr->DecRef(); }
};
namespace TESObjectREFR_Events {
    void SendEquip(const NiPointer<TESObjectREFR>&, unsigned int, unsigned short, unsigned int, bool) throw();
}
class MagicItemTraversalFunctor {
public:
    const void* vtable;
    SETTING_VALUE result;
};
extern const char DAT_142d418a8[];
struct StopStartEquipabilityFunctor : MagicItemTraversalFunctor {
    Actor* actor;
    bool starting;
    StopStartEquipabilityFunctor(Actor* owner, bool start) {
        memset(&result, 0, sizeof(result));
        vtable = DAT_142d418a8;
        actor = owner;
        starting = start;
    }
};

struct ActorDispatch {
    void* preceding[124];
    MagicCaster* (*GetMagicCaster)(Actor*, MagicSystem::CastingSource);
};
class Actor : public TESObjectREFR {
    char actorData[0x3c8 - sizeof(TESObjectREFR)];
    MagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];

public:
    void ClearFromEquippedItems(TESForm*);
protected:
    void DoSetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem* apSelectedSpell);
};

// src: PC_PDB_2019 0x140e15c90
void Actor::DoSetSelectedSpell(MagicSystem::CastingSource aeWhichHand, MagicItem* apSelectedSpell)
{
    MagicItem*& selected = pSelectedSpell[aeWhichHand];
    if (selected == apSelectedSpell)
        return;
    if (selected) {
        unsigned int formID = selected->iFormID;
        NiPointer<TESObjectREFR> reference(GetHandle());
        TESObjectREFR_Events::SendEquip(reference, formID, 0, 0, false);
    }
    MagicCaster* caster = (*reinterpret_cast<ActorDispatch**>(this))->GetMagicCaster(this, aeWhichHand);
    if (selected) {
        bool usedElsewhere = false;
        for (int hand = 0; !usedElsewhere && hand < 4; ++hand)
            usedElsewhere = hand != aeWhichHand && selected == pSelectedSpell[hand];
        if (!usedElsewhere) {
            StopStartEquipabilityFunctor stop(this, false);
            selected->Traverse(stop);
        }
        if (caster)
            caster->DeselectSpell();
        selected->Unload(true);
    }
    if (!apSelectedSpell)
        ClearFromEquippedItems(selected);
    selected = apSelectedSpell;
    if (apSelectedSpell) {
        StopStartEquipabilityFunctor start(this, true);
        apSelectedSpell->Traverse(start);
        if (caster)
            caster->SelectSpell();
        selected->Preload();
        unsigned int formID = selected->iFormID;
        NiPointer<TESObjectREFR> reference(GetHandle());
        TESObjectREFR_Events::SendEquip(reference, formID, 0, 0, true);
    }
    if (caster && apSelectedSpell)
        caster->PrepareCastingSounds(apSelectedSpell);
}
}   // namespace f4m_140e15c90

// @f4 0x140e15ee0
namespace f4m_140e15ee0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e15ee0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e15ee0

// @f4 0x140e15f10
namespace f4m_140e15f10 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e15f10(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e15f10

// @f4 0x140e15f60
namespace f4m_140e15f60 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140e15f60: notify the optional object, then report success.
int FUN_140e15f60(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140e15f60

// @f4 0x140e15f90
namespace f4m_140e15f90 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_140e15f90(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140e15f90

// @f4 0x140e15fc0
namespace f4m_140e15fc0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145ac7228;
extern EventSource DAT_145ac71d0;
void FUN_142bdee30();
int FUN_142936bcc(void (*apFunc)());
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	FUN_141b10fd0(&apArray->kAlloc);
	FUN_141b10d00(&apArray->kBase);
}

EventSource* FUN_140e15fc0()
{
	if (!(DAT_145ac7228 & 1))
	{
		DAT_145ac7228 |= 1;
		DAT_145ac71d0.kLock.owningThread = 0;
		DAT_145ac71d0.kLock.lockCount = 0;
		(void)DAT_145ac71d0.kLock;
		InitArray(&DAT_145ac71d0.kSinks);
		InitArray(&DAT_145ac71d0.kPendingRegister);
		InitArray(&DAT_145ac71d0.kPendingUnregister);
		DAT_145ac71d0.ucNotifying = 0;
		FUN_142936bcc(FUN_142bdee30);
	}
	return &DAT_145ac71d0;
}
}   // namespace f4m_140e15fc0
