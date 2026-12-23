// src/f4staging/f4blk_140da0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140da7170
namespace f4m_140da7170 {
// src: PC_PDB_2019 0x140da7170

class Actor;
class TESPackage;
class ActorValueInfo;
class bhkCharacterController;

enum COMMAND_TYPE {
    COMMAND_NONE = 0
};

template <class T, class Owner>
class NiTFlags {
public:
    void SetBit(bool bVal, T uMask) {
        if (bVal) {
            m_uFlags |= uMask;
        } else {
            m_uFlags &= ~uMask;
        }
    }
    bool GetBit(T uMask) const { return (m_uFlags & uMask) != 0; }

    T m_uFlags;
};

class ActorValue {
public:
    uint8_t pad00[0x278];
    ActorValueInfo* pWaitingForPlayer; // 0x278
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& aInfo); // +0x08
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void SetActorValue(const ActorValueInfo& aInfo, float afValue); // +0x48
};

class bhkCharacterController {
public:
    uint8_t pad00[0x384];
    int iGroup; // 0x384
};

class AIProcess {
public:
    bhkCharacterController* GetCharController();
    void SetCommandPackage(TESPackage* apPackage);
    void SetCommandType(COMMAND_TYPE aeType);
    bool QBlockPackageEvalForCompanionCommand(Actor& aActor);
    void SetLastTimeProcessed(float afTime, bool abForce);
};

class TESRace {
public:
    bool IsChild() const { return ((uiFlags >> 21) & 1) != 0; }
    uint8_t pad00[0x1d8];
    unsigned int uiFlags; // 0x1d8
};

class Calendar {
public:
};

class PlayerCharacter {
public:
    bool GetUnderAIControl();

    uint8_t pad00[0xcb0];
    int iTeammateCount; // 0xcb0
};

class Actor {
public:
    virtual ~Actor();
    virtual void vf001(); virtual void vf002(); virtual void vf003(); virtual void vf004();
    virtual void vf005(); virtual void vf006(); virtual void vf007(); virtual void vf008();
    virtual void vf009(); virtual void vf010(); virtual void vf011(); virtual void vf012();
    virtual void vf013(); virtual void vf014(); virtual void vf015(); virtual void vf016();
    virtual void vf017(); virtual void vf018(); virtual void vf019(); virtual void vf020();
    virtual void vf021(); virtual void vf022(); virtual void vf023(); virtual void vf024();
    virtual void vf025(); virtual void vf026(); virtual void vf027(); virtual void vf028();
    virtual void vf029(); virtual void vf030(); virtual void vf031(); virtual void vf032();
    virtual void vf033(); virtual void vf034(); virtual void vf035(); virtual void vf036();
    virtual void vf037(); virtual void vf038(); virtual void vf039(); virtual void vf040();
    virtual void vf041(); virtual void vf042(); virtual void vf043(); virtual void vf044();
    virtual void vf045(); virtual void vf046(); virtual void vf047(); virtual void vf048();
    virtual void vf049(); virtual void vf050(); virtual void vf051(); virtual void vf052();
    virtual void vf053(); virtual void vf054(); virtual void vf055(); virtual void vf056();
    virtual void vf057(); virtual void vf058(); virtual void vf059(); virtual void vf060();
    virtual void vf061(); virtual void vf062(); virtual void vf063(); virtual void vf064();
    virtual void vf065(); virtual void vf066(); virtual void vf067(); virtual void vf068();
    virtual void vf069(); virtual void vf070(); virtual void vf071(); virtual void vf072();
    virtual void vf073(); virtual void vf074(); virtual void vf075(); virtual void vf076();
    virtual void vf077(); virtual void vf078(); virtual void vf079(); virtual void vf080();
    virtual void vf081(); virtual void vf082(); virtual void vf083(); virtual void vf084();
    virtual void vf085(); virtual void vf086(); virtual void vf087(); virtual void vf088();
    virtual void vf089(); virtual void vf090(); virtual void vf091(); virtual void vf092();
    virtual void vf093(); virtual void vf094(); virtual void vf095(); virtual void vf096();
    virtual void vf097(); virtual void vf098(); virtual void vf099(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115(); virtual void vf116();
    virtual void vf117(); virtual void vf118(); virtual void vf119(); virtual void vf120();
    virtual void vf121(); virtual void vf122(); virtual void vf123(); virtual void vf124();
    virtual void vf125(); virtual void vf126(); virtual void vf127(); virtual void vf128();
    virtual void vf129(); virtual void vf130(); virtual void vf131(); virtual void vf132();
    virtual void vf133(); virtual void vf134(); virtual void vf135(); virtual void vf136();
    virtual void vf137(); virtual void vf138(); virtual void vf139(); virtual void vf140();
    virtual void vf141(); virtual void vf142(); virtual void vf143(); virtual void vf144();
    virtual void vf145(); virtual void vf146(); virtual void vf147(); virtual void vf148();
    virtual void vf149(); virtual void vf150(); virtual void vf151(); virtual void vf152();
    virtual void vf153(); virtual void vf154(); virtual void vf155(); virtual void vf156();
    virtual void vf157(); virtual void vf158(); virtual void vf159(); virtual void vf160();
    virtual void vf161(); virtual void vf162(); virtual void vf163(); virtual void vf164();
    virtual void vf165(); virtual void vf166(); virtual void vf167(); virtual void vf168();
    virtual void vf169(); virtual void vf170(); virtual void vf171(); virtual void vf172();
    virtual void vf173(); virtual void vf174(); virtual void vf175(); virtual void vf176();
    virtual void vf177(); virtual void vf178(); virtual void vf179(); virtual void vf180();
    virtual void vf181(); virtual void vf182(); virtual void vf183(); virtual void vf184();
    virtual void vf185(); virtual void vf186(); virtual void vf187(); virtual void vf188();
    virtual void vf189(); virtual void vf190(); virtual void vf191();
    virtual bool IsDead(bool abNotEssential); // +0x600 (slot 192)

    void SetPlayerTeammate(bool abValue, bool abCanDoFavor, bool abGivePlayerXP);

    bool IsPlayerTeammate() const { return ((m_uFlags.m_uFlags >> 26) & 1) != 0; }
    bhkCharacterController* GetCharController() const {
        return pCurrentProcess ? pCurrentProcess->GetCharController() : nullptr;
    }

    uint8_t pad08[0x50];
    ActorValueOwner avOwner;          // 0x58
    uint8_t pad60[0x270];
    NiTFlags<unsigned int, Actor> m_uFlags; // 0x2d0
    uint8_t pad2d4[0x2c];
    AIProcess* pCurrentProcess;       // 0x300
    uint8_t pad308[0x110];
    TESRace* pRace;                   // 0x418
    uint8_t pad420[0x1c];
    unsigned int uiFlags;             // 0x43c
};

template <class T> class NiPointer { public: T* m_pObject; };
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern uint32_t DAT_1438cce04;
extern Calendar* DAT_1458d0ac0;
extern "C" float FUN_140d1dae0(Calendar* apCalendar);
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle);

void Actor::SetPlayerTeammate(bool abValue, bool abCanDoFavor, bool abGivePlayerXP) {
    if ((void*)this == (void*)DAT_145aa4388.m_pObject) {
        return;
    }

    if (abValue != IsPlayerTeammate()) {
        if (GetCharController()) {
            TESRace* pActorRace = pRace;
            int iGroup;
            if (abValue) {
                iGroup = 1;
            } else if (pActorRace && pActorRace->IsChild()) {
                iGroup = 0;
            } else {
                iGroup = 3;
            }
            GetCharController()->iGroup = iGroup;
        }
    }

    if (abValue && !IsPlayerTeammate()) {
        DAT_145aa4388.m_pObject->iTeammateCount++;
    } else if (!abValue && IsPlayerTeammate()) {
        DAT_145aa4388.m_pObject->iTeammateCount--;
    }

    m_uFlags.SetBit(abValue, 0x4000000u);

    if (abValue && abCanDoFavor) {
        uiFlags |= 0x80u;
    } else {
        uiFlags &= ~0x80u;
    }

    m_uFlags.SetBit(abValue && abGivePlayerXP, 0x8000000u);

    ActorValueInfo* pWaitAV = BSTSingletonImplicit<ActorValue>::QInstance().pWaitingForPlayer;
    avOwner.SetActorValue(*pWaitAV, 0.0f);

    if (!pCurrentProcess) {
        return;
    }
    pCurrentProcess->SetCommandPackage(nullptr);
    pCurrentProcess->SetCommandType(COMMAND_NONE);

    if (IsDead(true)) {
        return;
    }
    ActorValueInfo* pWaitAV2 = BSTSingletonImplicit<ActorValue>::QInstance().pWaitingForPlayer;
    if (avOwner.GetActorValue(*pWaitAV2) > 0.0f) {
        return;
    }
    if (pCurrentProcess && pCurrentProcess->QBlockPackageEvalForCompanionCommand(*this)) {
        return;
    }
    if (this == DAT_1459d6fd0) {
        if (!DAT_145aa4388.m_pObject->GetUnderAIControl()) {
            return;
        }
        if (pCurrentProcess) {
            unsigned int uiHandle;
            if (*AIProcess_GetCurrentFurnitureHandle(pCurrentProcess, &uiHandle) != DAT_1438cce04) {
                return;
            }
        }
    }

    unsigned int* puFlags = &m_uFlags.m_uFlags;
    unsigned int uFlags = *puFlags;
    uFlags &= ~0x20000u;
    *puFlags = uFlags;
    uFlags |= 0x10000u;
    *puFlags = uFlags;
    if (pCurrentProcess) {
        float fHour = FUN_140d1dae0(DAT_1458d0ac0);
        pCurrentProcess->SetLastTimeProcessed(fHour - 1.0f, false);
    }
}
}   // namespace f4m_140da7170

// @f4 0x140da73d0
namespace f4m_140da73d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask8000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x8000;
    } else {
        fields[271] &= ~0x8000;
    }
}
}   // namespace f4m_140da73d0

// @f4 0x140da73f0
namespace f4m_140da73f0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x40000;
    } else {
        fields[271] &= ~0x40000;
    }
}
}   // namespace f4m_140da73f0

// @f4 0x140da7410
namespace f4m_140da7410 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask80000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x80000;
    } else {
        fields[271] &= ~0x80000;
    }
}
}   // namespace f4m_140da7410

// @f4 0x140da7430
namespace f4m_140da7430 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask400000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x400000;
    } else {
        fields[271] &= ~0x400000;
    }
}
}   // namespace f4m_140da7430

// @f4 0x140da7450
namespace f4m_140da7450 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x1000000;
    } else {
        fields[271] &= ~0x1000000;
    }
}
}   // namespace f4m_140da7450

// @f4 0x140da7470
namespace f4m_140da7470 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2000000;
    } else {
        fields[271] &= ~0x2000000;
    }
}
}   // namespace f4m_140da7470

// @f4 0x140da7490
namespace f4m_140da7490 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask4000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x4000000;
    } else {
        fields[271] &= ~0x4000000;
    }
}
}   // namespace f4m_140da7490

// @f4 0x140da74b0
namespace f4m_140da74b0 {
struct Object;

struct Object
{
	char pad00[0x130];
	unsigned int u130;
	char pad134[0x308];
	unsigned int u43c;
	unsigned int u440;
};

extern unsigned __int64 DAT_145aa4388;
unsigned char FUN_140dff960(Object*, unsigned __int64);

unsigned char FUN_140da74b0(Object* apThis, unsigned char auiArg1)
{
	if (((unsigned char)(apThis->u43c >> 7) & 1))
	{
	unsigned char r0 = FUN_140dff960(apThis, DAT_145aa4388);
	if (!(unsigned char)r0)
	{
	if (!((unsigned char)(apThis->u440 >> 0xd) & 1))
	{
	unsigned int v0 = apThis->u130 & 0x1e0000;
	if ((unsigned char)((unsigned char)auiArg1) || (v0) != 0xe0000)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140da74b0

// @f4 0x140da7530
namespace f4m_140da7530 {
char* FUN_140eb5ce0(char*);
void FUN_140d8a3b0(char*, uint32_t, uint32_t);
void FUN_140eb5da0(char*, uint32_t);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140da7530(char* arg0, uint8_t arg1)
{
    if (arg1 != 0) {
        *reinterpret_cast<uint32_t*>((arg0 + 0x43C)) |= 0x80;
        return;
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x43C)) &= 0xFFFFFF7F;
    char* value1 = DAT_145aa4388;
    char* result2 = FUN_140eb5ce0(value1);
    if (result2 == arg0) {
        FUN_140d8a3b0(arg0, 0, 0);
        char* value4 = DAT_145aa4388;
        FUN_140eb5da0(value4, 0);
    }
}
}   // namespace f4m_140da7530

// @f4 0x140da75a0
namespace f4m_140da75a0 {
struct FUN_140da75a0_Struct {
    uint8_t unk00[0x418];
    void* unk418;
};

struct FUN_140da75a0_Data {
    uint8_t unk00[0x1a0];
    uint32_t unk1a0;
};

extern "C" uint32_t FUN_140da75a0(FUN_140da75a0_Struct* self)
{
    void* data_ptr = self->unk418;

    if (data_ptr != nullptr)
    {
        FUN_140da75a0_Data* data = (FUN_140da75a0_Data*)data_ptr;
        return (data->unk1a0 >> 9) & 1;
    }

    return 0;
}
}   // namespace f4m_140da75a0

// @f4 0x140da75d0
namespace f4m_140da75d0 {
extern const float DAT_145ac670c;
extern const float DAT_145ac678c;
static inline float absf(float v) { return v < 0.0f ? -v : v; }

struct NiPoint3_140da75d0 {
    float x;
    float y;
    float z;
};

class TESRace_140da75d0 {
public:
    char raceDataPrefix[0x1a0];
    unsigned int raceFlags;

    bool CanUseCeiling() const { return (raceFlags >> 9) & 1; }
};

class Actor_140da75d0 {
public:
    bool IsOnCeiling() const;

private:
    char referencePrefix[0xc0];
    NiPoint3_140da75d0 Angle;
    char actorPrefix[0x34c];
    TESRace_140da75d0* pRace;
};

// addr: 0x140da75d0
// src: public symbol PC_PDB_2019 0x140da75d0
bool Actor_140da75d0::IsOnCeiling() const {
    bool f = pRace ? pRace->CanUseCeiling() : false;
    if (f) {
        const float pitch = absf(Angle.x);
        if ((!(absf(pitch - DAT_145ac670c) > DAT_145ac678c) && !(absf(Angle.y) > DAT_145ac678c)) ||
            (!(absf(absf(Angle.y) - DAT_145ac670c) > DAT_145ac678c) && !(pitch > DAT_145ac678c))) { return true; }
    }
    return false;
}
}   // namespace f4m_140da75d0

// @f4 0x140da7660
namespace f4m_140da7660 {
struct FUN_140da7660_Data
{
    uint8_t  unk000[0x1a0];
    uint32_t bit0 : 1; // 0x1a0
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t unkHigh : 29;
    bool IsBit2() const { return bit2 ? true : false; }
};

// Reasoned: bit 2 of the data at 0x418 (false without data).
struct FUN_140da7660_Owner
{
    bool FUN_140da7660() const;

    uint8_t             unk000[0x418];
    FUN_140da7660_Data* data; // 0x418
};

bool FUN_140da7660_Owner::FUN_140da7660() const
{
    if (data)
        return data->IsBit2();
    return false;
}
}   // namespace f4m_140da7660

// @f4 0x140da7680
namespace f4m_140da7680 {
struct Form_140da7680
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[6];
    uint8_t type;               // 0x1a

    uint8_t IsFlagged() const
    {
        uint32_t t = flags;
        t >>= 29;
        t &= 1;
        return (uint8_t)t;
    }
};

struct Object_140da7680
{
    char pad00[0xe0];
    Form_140da7680* form;       // 0xe0
};

class Handler_140da7680
{
public:
    uint8_t FUN_140da7680(Object_140da7680* object);
};

uint8_t Handler_140da7680::FUN_140da7680(Object_140da7680* object)
{
    Form_140da7680* form = object->form;
    uint32_t type = form->type;
    if (type == 27 || type == 42 || type == 49 || type == 55)
        return form->IsFlagged();
    return true;
}
}   // namespace f4m_140da7680

// @f4 0x140da76c0
namespace f4m_140da76c0 {
// src: PDB 1.10.155 (Actor::IsInvulnerable), src: RTTI (Actor, vtable slot 4)
extern "C" char FUN_140d73f50(void* actor);

extern "C" char FUN_140da76c0(char* thisptr)
{
	typedef char (*VFunc48)(void*);
	typedef char (*VFunc3F0)(void*);
	char* actor;
	char* subObj;
	void** vtbl;

	subObj = *(char**)(thisptr - 0x30);
	vtbl = *(void***)(subObj + 0x68);
	if (((VFunc48)vtbl[9])(subObj + 0x68) != 0) {
		goto ret1;
	}

	actor = thisptr - 0x110;
	if (FUN_140d73f50(actor) != 0) {
		goto ret1;
	}

	vtbl = *(void***)actor;
	if (((VFunc3F0)vtbl[0x3F0 / 8])(actor) != 0) {
		goto ret1;
	}

	return 0;
ret1:
	return 1;
}
}   // namespace f4m_140da76c0
