// src/f4staging/f4blk_1413c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1413c01f0
namespace f4m_1413c01f0 {
// Stand-in for the script VM. Virtual slots 0-60 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void Slot60() {}
    virtual void LogError(void* errorMessage, unsigned int stackId) {}
};

struct BSAwardsSystemUtility {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void AwardAchievement(int achievementID) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    char* message;
    BSFixedString name;
};

int FUN_1400431d0(char* buffer, unsigned long long size, const char* format, ...);
bool FUN_140117d00(void* handler, bool checkAll);
BSAwardsSystemUtility* FUN_141481640();
void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
extern void* DAT_1458cf080;
extern char DAT_142d8dfc8;

// Papyrus native: formats an achievement message, posts it as a script error and awards the achievement
// when the game's mod check passes.
void FUN_1413c01f0(VirtualMachine* virtualMachine, unsigned int stackId, void* self, int achievementID)
{
    char message[0x400];
    FUN_1400431d0(message, 0x400, "*Achievement %d awarded - a winnar is you!*", achievementID);
    CachedErrorMessageImpl errorMessage;
    FUN_14270a120(&errorMessage);
    errorMessage.vtable = &DAT_142d8dfc8;
    errorMessage.message = message;
    FUN_141b41ca0(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, 0);
    FUN_141b41e60(&errorMessage.name);
    FUN_14270a140(&errorMessage);
    if (!FUN_140117d00(DAT_1458cf080, true)) {
        BSAwardsSystemUtility* awards = FUN_141481640();
        awards->AwardAchievement(achievementID);
    }
}
}   // namespace f4m_1413c01f0

// @f4 0x1413c02b0
namespace f4m_1413c02b0 {
namespace BSScript { class IVirtualMachine; }

class PlayerCharacter : public Actor
{
public:
    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    uint64_t unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528;
    uint64_t unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8;
    uint64_t unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    uint64_t unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668;
    uint64_t unk670, unk678, unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708;
    uint64_t unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748, unk750, unk758;
    uint64_t unk760, unk768, unk770, unk778, unk780, unk788, unk790, unk798, unk7a0, unk7a8;
    uint64_t unk7b0, unk7b8, unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848;
    uint64_t unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888, unk890, unk898;
    uint64_t unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8;
    uint64_t unk8f0, unk8f8, unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978, unk980, unk988;
    uint64_t unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8, unk9d0, unk9d8;
    uint64_t unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08, unka10, unka18, unka20, unka28;
    uint64_t unka30, unka38, unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78;
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8;
    uint64_t unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08, unkb10, unkb18;
    uint64_t unkb20, unkb28, unkb30, unkb38, unkb40, unkb48, unkb50, unkb58, unkb60, unkb68;
    uint64_t unkb70, unkb78, unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8;
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08;
    uint64_t unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48, unkc50, unkc58;
    uint64_t unkc60, unkc68, unkc70, unkc78, unkc80, unkc88, unkc90, unkc98, unkca0, unkca8;
    uint64_t unkcb0, unkcb8, unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8;
    uint8_t unkcf0;
    uint8_t ucPerkPoints;   // 0xcf1
};
static_assert(offsetof(PlayerCharacter, ucPerkPoints) == 0xcf1, "the perk point count of the player");
extern NiPointer<PlayerCharacter> pPlayer;

// stores the perk point count and tells the listeners
void FUN_140eb8ba0(PlayerCharacter* apPlayer, uint8_t aucPerkPoints);

namespace GameScript {

// src: STRING "AddPerkPoints" (native function of the script class Game)
void st_Game_AddPerkPoints(BSScript::IVirtualMachine*, unsigned int, void*, int aiPoints)
{
    const int iMaxPerkPoints = 255;
    const int iPerkPoints = pPlayer->ucPerkPoints;
    if (iPerkPoints < iMaxPerkPoints && aiPoints > 0)
    {
        const int iNewPoints = iPerkPoints + aiPoints;
        FUN_140eb8ba0(pPlayer, iNewPoints > iMaxPerkPoints ? static_cast<uint8_t>(iMaxPerkPoints) : static_cast<uint8_t>(iNewPoints));
    }
}

}
}   // namespace f4m_1413c02b0

// @f4 0x1413c02f0
namespace f4m_1413c02f0 {
struct Object_1413c02f0;

struct Object_1413c02f0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0(void*, int, int);
};

struct StackObj20_1413c02f0
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d9f340[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a120(void*, int, void*, void*);
void FUN_14270a140(void*);

void FUN_1413c02f0(Object_1413c02f0* apArg1, int apArg2, void* apArg3, void* apArg4)
{
    StackObj20_1413c02f0 tmp;
    void* tmp2;
    unsigned char tmp3[16];
    tmp2 = apArg4;
    FUN_14270a120(&tmp, apArg2, apArg3, apArg4);
    tmp.m0 = DAT_142d9f340;
    tmp.m8 = &tmp2;
    FUN_141b41ca0(tmp3);
    apArg1->unk1e0(&tmp, apArg2, 2);
    FUN_141b41e60(tmp3);
    FUN_14270a140(&tmp);
}
}   // namespace f4m_1413c02f0

// @f4 0x1413c03a0
namespace f4m_1413c03a0 {
namespace BSScript { class IVirtualMachine; }

class IFadeDoneCallback;

namespace SendUIMessage {
void ShowFaderMenu(bool abFadingOut, bool abBlackFade, float afFadeDuration, bool abStayFaded, float afSecsBeforeFade,
    IFadeDoneCallback* apCallback, bool abPauseGame, unsigned int auiStackID);
}

namespace GameScript {

// src: STRING "FadeOutGame" (native function of the script class Game)
void st_Game_FadeOutGame(BSScript::IVirtualMachine*, unsigned int, void*, bool abFadingOut, bool abBlackFade, float afSecsBeforeFade, float afFadeDuration, bool abStayFaded)
{
    SendUIMessage::ShowFaderMenu(abFadingOut, abBlackFade, afFadeDuration, abStayFaded, afSecsBeforeFade, 0, true, 0);
}

}
}   // namespace f4m_1413c03a0

// @f4 0x1413c03e0
namespace f4m_1413c03e0 {
struct FixedString_1413c03e0
{
    const char* data;
};

void FUN_141b41ca0(FixedString_1413c03e0* self) throw();
void FUN_141b41e60(FixedString_1413c03e0* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_1413c03e0 text;
};

template class CachedErrorMessageImpl<const char*>;

}

class Logger_1413c03e0
{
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
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

}

extern void* DAT_145aa4388;
void* FUN_140411410(void* obj, void** arg) throw();
void FUN_140e9d2c0(void* a, void* b, int c);

void FUN_1413c03e0(BSScript::Logger_1413c03e0* vm, uint32_t stackId, uint32_t unused, void* obj)
{
    if (obj)
    {
        void* scratch;
        void* mgr = DAT_145aa4388;
        FUN_140e9d2c0(mgr, FUN_140411410(obj, &scratch), 0);
        return;
    }
    BSScript::Internal::CachedErrorMessageImpl<const char*> msg("Cannot fast-travel to a None object's location");
    vm->Log(&msg, stackId, 2);
    FUN_141b41e60(&msg.text);
    FUN_14270a140(&msg);
}
}   // namespace f4m_1413c03e0

// @f4 0x1413c07c0
namespace f4m_1413c07c0 {
// src: PC_PDB_2019 0x1413c07c0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t FUN_1413c07c0(uint64_t a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint32_t t3;
    uint32_t r4;
    if (((uint64_t)a1 != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x170))(a1);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
            t3 = *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t2;
            r4 = FUN_141b10d80((uint8_t*)(t2 + (uint64_t)0x18), ((uint8_t*)l18), t3, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)r4 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8) + ((uint64_t)r4 * (uint64_t)8))) = (uint64_t)a1;
                return 1;
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1413c07c0

// @f4 0x1413c0b80
namespace f4m_1413c0b80 {
class TESForm {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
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
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool IsCollectible();
};


struct FormCollection {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct FormCollector {
    uint32_t FUN_1413c0b80(TESForm* form);

    FormCollection* collection;
};

// Collects forms that qualify; always continues.
uint32_t FormCollector::FUN_1413c0b80(TESForm* form) {
    if (form && form->IsCollectible()) {
        FormCollection* target = collection;
        uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(TESForm*));
        TESForm** slot = static_cast<TESForm**>(target->allocator.data) + index;
        if (slot) {
            *slot = form;
        }
    }
    return 1;
}
}   // namespace f4m_1413c0b80

// @f4 0x1413c0c10
namespace f4m_1413c0c10 {
struct RefBase {
	virtual ~RefBase();
	virtual void DeleteThis();
	volatile long refCount;
	long DecRef()
	{
		return _InterlockedDecrement(&refCount) & 0x3ff;
	}
	void Release()
	{
		if (DecRef() == 0) {
			DeleteThis();
		}
	}
};

class Actor {
public:
	char unused[0x20];
	RefBase refBase;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
};

class ProcessLists {
public:
	void GetClosestActorWithinRangeOfPoint(const NiPoint3& point, float range, NiPointer<Actor>& out) const;
};


extern ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 0x1413c0c10
Actor* FUN_1413c0c10(void* apVM, unsigned int auiStackID, void*, float arg1, float arg2, float arg3, float arg4)
{
	NiPointer<Actor> spret;
	NiPoint3 pt = { arg1, arg2, arg3 };
	DAT_1458cee98->GetClosestActorWithinRangeOfPoint(pt, arg4, spret);
	Actor* actor = spret.ptr;
	Actor* result = 0;
	if (actor) {
		actor->refBase.Release();
		result = actor;
	}
	return result;
}
}   // namespace f4m_1413c0c10

// @f4 0x1413c0ca0
namespace f4m_1413c0ca0 {
// src: PC_PDB_2019 0x1413c0ca0
// GameScript::`anonymous namespace'::st_Game_FindRandomActor
// Game/Script/Bindings/BGSGameBindings.cpp

struct Actor;
struct BSScrapArrayAllocator {
    void* block;
    void* data;
    uint32_t capacity;
};

struct ActorArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" {
extern void* DAT_1458cee98;
extern void FUN_140f10a50(void* processLists, const NiPoint3& point, float radius, ActorArray& actors);
extern void FUN_141b10d00(BSTArrayBase* self);
extern void FUN_141b10fc0(BSTArrayBase* self);
extern void FUN_141b114b0(BSScrapArrayAllocator* self);
extern uint32_t FUN_141b12c80(uint32_t bound);
}

inline void ReleaseItems(ActorArray& actors, uint32_t count)
{
    RefCounted** items = (RefCounted**)actors.allocator.data;
    for (uint32_t i = 0; i < count; ++i) {
        RefCounted* ref = items[i];
        if (ref) {
            RefCounted* object = (RefCounted*)((char*)ref + 0x20);
            const long previous = _InterlockedExchangeAdd(&object->refCount, -1);
            if (((previous - 1) & 0x3ff) == 0) {
                void** vtable = object->vtable;
                ((void (*)(RefCounted*))vtable[1])(object);
            }
        }
    }
}

Actor* st_Game_FindRandomActor(void* apVM, unsigned int auiStackID, void* arg0,
                               float arg1, float arg2, float arg3, float arg4)
{
    Actor* found = 0;
    ActorArray actors;
    actors.allocator.block = 0;
    actors.allocator.data = 0;
    actors.allocator.capacity = 0;
    FUN_141b10d00(&actors.base);

    NiPoint3 point;
    point.x = arg1;
    point.y = arg2;
    point.z = arg3;
    FUN_140f10a50(DAT_1458cee98, point, arg4, actors);

    if (actors.base.size) {
        uint32_t index = FUN_141b12c80(actors.base.size);
        found = ((Actor**)actors.allocator.data)[index];
    }

    if (actors.allocator.data) {
        ReleaseItems(actors, actors.base.size);
        FUN_141b114b0(&actors.allocator);
        actors.base.size = 0;
    }
    FUN_141b10fc0(&actors.base);
    return found;
}
}   // namespace f4m_1413c0ca0

// @f4 0x1413c0dc0
namespace f4m_1413c0dc0 {
// Minimal private layouts until the shared headers define these types.
struct BipedAnim {
  volatile long refCount;
  ~BipedAnim();
  void RemoveAllParts();
};
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1 };
struct AIProcess {
  void Set3DUpdateFlag(RESET_3D_FLAGS flag);
};
struct MemoryManager {
  void Deallocate(void* mem, bool aligned);

 protected:
  static void UpdateInitState(char* mgr, unsigned int* fence);
  friend void FUN_1413c0dc0(void*, unsigned int, void*, bool);
};
extern MemoryManager DAT_1438cc980;  // cbuffer
extern unsigned int DAT_1438cce00;   // uiinitFence

struct PlayerCharacter {
  virtual void vfunc0();
  virtual void vfunc1();
  virtual void vfunc2();
  virtual void vfunc3();
  virtual void vfunc4();
  virtual void vfunc5();
  virtual void vfunc6();
  virtual void vfunc7();
  virtual void vfunc8();
  virtual void vfunc9();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void vfunc88();
  virtual void vfunc89();
  virtual void vfunc90();
  virtual void vfunc91();
  virtual void vfunc92();
  virtual void vfunc93();
  virtual void vfunc94();
  virtual void vfunc95();
  virtual void vfunc96();
  virtual void vfunc97();
  virtual void vfunc98();
  virtual void vfunc99();
  virtual void vfunc100();
  virtual void vfunc101();
  virtual void vfunc102();
  virtual void vfunc103();
  virtual void vfunc104();
  virtual void vfunc105();
  virtual void vfunc106();
  virtual void vfunc107();
  virtual void vfunc108();
  virtual void vfunc109();
  virtual void vfunc110();
  virtual void vfunc111();
  virtual void vfunc112();
  virtual void vfunc113();
  virtual void vfunc114();
  virtual void vfunc115();
  virtual void vfunc116();
  virtual void vfunc117();
  virtual void vfunc118();
  virtual void vfunc119();
  virtual void vfunc120();
  virtual void vfunc121();
  virtual void vfunc122();
  virtual void vfunc123();
  virtual void vfunc124();
  virtual void vfunc125();
  virtual void vfunc126();
  virtual void vfunc127();
  virtual void vfunc128();
  virtual void vfunc129();
  virtual void vfunc130();
  virtual void vfunc131();
  virtual void vfunc132();
  virtual void vfunc133();
  virtual void vfunc134();
  virtual void vfunc135();
  virtual void vfunc136();
  virtual void vfunc137();
  virtual void vfunc138();
  virtual void vfunc139();
  virtual void vfunc140();
  virtual void vfunc141();
  virtual void vfunc142();
  virtual void vfunc143();
  virtual void vfunc144();
  virtual void vfunc145();
  virtual void vfunc146();
  virtual void vfunc147();
  virtual void vfunc148();
  virtual void vfunc149();
  virtual void vfunc150();
  virtual void vfunc151();
  virtual void vfunc152();
  virtual void vfunc153();
  virtual void vfunc154();
  virtual void vfunc155();
  virtual void vfunc156();
  virtual void vfunc157();
  virtual void vfunc158();
  virtual void vfunc159();
  virtual void vfunc160();
  virtual BipedAnim** GetBipedAnim(bool firstPerson);
  char unk08[0x2f8];
  AIProcess* currentProcess;
  char unk308[0xdfe - 0x308];
  unsigned char hideFirstPerson : 5;
  unsigned char firstPersonGeometryHidden : 1;
  unsigned char flagsHigh : 2;
};
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x1413c0dc0
void FUN_1413c0dc0(void* vm, unsigned int stackId, void* formal, bool show) {
  PlayerCharacter* player = DAT_145aa4388;
  if (show) {
    player->currentProcess->Set3DUpdateFlag(RESET_3D_MODEL);
  } else {
    BipedAnim** ref = player->GetBipedAnim(true);
    BipedAnim* anim = *ref;
    if (*ref) {
      _InterlockedIncrement(&anim->refCount);
    }
    if (anim != 0) {
      anim->RemoveAllParts();
      if (_InterlockedDecrement(&anim->refCount) == 0) {
        anim->~BipedAnim();
        if (DAT_1438cce00 != 2) {
          MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(anim, false);
      }
    }
  }
  DAT_145aa4388->firstPersonGeometryHidden = !show;
}
}   // namespace f4m_1413c0dc0

// @f4 0x1413c0e80
namespace f4m_1413c0e80 {
struct Item_1413c0e80;

struct Param_1413c0e80
{
    void* value;
};

struct Manager_1413c0e80
{
    char pad00[0x758];
    Item_1413c0e80** data;      // 0x758
    uint32_t capacity;          // 0x760
    uint32_t pad764;
    uint32_t size;              // 0x768

    Item_1413c0e80** begin() { return size == 0 ? 0 : data; }
    Item_1413c0e80** end() { return size == 0 ? 0 : data + size; }
};

extern Manager_1413c0e80* DAT_1458cf080;

int FUN_1413c0ef0(Param_1413c0e80* param, Item_1413c0e80* item);

void FUN_1413c0e80(void* unused1, void* unused2, void* unused3)
{
    Param_1413c0e80 param;
    Manager_1413c0e80* manager = DAT_1458cf080;
    Item_1413c0e80** it = manager->begin();
    Item_1413c0e80** last = manager->end();
    for (; it != last; ++it)
    {
        if (*it && !FUN_1413c0ef0(&param, *it))
            break;
    }
}
}   // namespace f4m_1413c0e80
