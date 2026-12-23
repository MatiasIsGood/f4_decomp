// src/f4staging/f4blk_140e10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x140e1d070
namespace f4m_140e1d070 {
uint64_t FUN_140e13f80(uint64_t);
uint64_t FUN_140e1fd50(uint64_t, uint64_t);
uint64_t FUN_140e11710(uint64_t, uint32_t);

uint64_t FUN_140e1d070(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = FUN_140e13f80(arg2);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3);
            if (!(callResult1 != value4)) {
                const uint64_t callResult2 = FUN_140e11710(arg2, 2);
                return callResult2;
            }
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
            localState1.value1 = arg3;
            const uint64_t callResult2 = FUN_140e1fd50(value5, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value9 = localState2;
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140e1d070

// @f4 0x140e1d100
namespace f4m_140e1d100 {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
class BSFixedString;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class BGSObjectInstance
{
public:
    TESForm*          pObject;        // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unk008[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    friend class ActorEquipManager;
    uint64_t unk08;

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class AIProcess;
class Actor;

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_IDLE_USE_ITEM = 0x2b
};

class AIProcess
{
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeIdle, TESBoundObject* apObject, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint8_t    unk138[0x1c8];
    AIProcess* pCurrentProcess;  // +0x300
};

class PipboyManager
{
public:
    bool QPipboyActive() const;
    void PlayPipboyCloseAnim(bool abNoAnim);

    uint8_t  unk000[0x1a8];
    uint32_t unk1a8;              // +0x1a8
    uint8_t  unk1ac[0x4];
    TESForm* pItemToUse;          // +0x1b0
    uint8_t  unk1b8[0xe];
    bool     unk1c6;              // +0x1c6
    bool     unk1c7;              // +0x1c7
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    static UIMessageQueue* GetSingleton();
};

namespace InterfaceStrings
{
    const BSFixedString& QFavoritesMenu();
}

class ActorEquipManager
{
public:
    bool UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&);
};

extern BGSKeyword*     DAT_1459dcd00;
extern Actor*          DAT_1459d6fd0;
extern PipboyManager*  DAT_1459d9dd0;
extern TESForm*        DAT_1459dcbb0;
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// src: PC_PDB_2019 0x140e1d100
bool ActorEquipManager::UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&)
{
    bool bUsed = false;
    if (apActor && !apActor->DoGetMoveModeBits(0x400))
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arObject.pObject);
        if (pKeywordForm && DAT_1459dcd00 && pKeywordForm->HasKeyword(DAT_1459dcd00, arObject.spInstanceData))
        {
            if (apActor == DAT_1459d6fd0 &&
                (DAT_1459d9dd0->QPipboyActive() || DAT_1459d9dd0->unk1c6 || DAT_1459d9dd0->unk1c7 || DAT_1459d9dd0->unk1a8 != 0))
            {
                DAT_1459d9dd0->pItemToUse = arObject.pObject;
                bUsed = DAT_1459dcbb0 != arObject.pObject;
            }
            else
            {
                AIProcess* pProcess = apActor->pCurrentProcess;
                if (pProcess)
                    bUsed = pProcess->FindSpecialIdletoPlay(*apActor, DEFAULT_OBJECT_IDLE_USE_ITEM, (TESBoundObject*)arObject.pObject, 0);
            }

            if (bUsed && apActor == DAT_1459d6fd0)
            {
                DAT_1459d9dd0->PlayPipboyCloseAnim(false);
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFavoritesMenu(), UI_MESSAGE_HIDE);
            }
        }
    }
    return bUsed;
}
}   // namespace f4m_140e1d100

// @f4 0x140e1d250
namespace f4m_140e1d250 {
unsigned char FUN_1403fb100(__int64, __int64, int);
int FUN_1403fb480(__int64, __int64);
int FUN_1403fdfc0(__int64, __int64);
int FUN_140e11730(__int64, __int64);
void FUN_140e1bcd0(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void FUN_140e1c040(__int64, __int64, __int64, int);

void FUN_140e1d250(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[1]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1043;
    __int64 v1044;
    unsigned char v1049;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1065;
    __int64 v1074;
    __int64 v1075;
    unsigned int v1080;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v_w_rsp;
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)((__int64)(a1));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
        v1008 = (__int64)((__int64)(a3));
        v1009 = (__int64)((__int64)(a2));
        v1010 = (__int64)((__int64)(a0));
        if (v1007 != (__int64)0) {
            if ((__int64)(a3) != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 26) == (unsigned char)25) {
                    v1011 = (__int64)((__int64)(a3));
                    v1012 = (__int64)(v1006);
                    v1017 = (int)FUN_140e11730((__int64)(v1012), (__int64)(v1011));
                    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1027 = (__int64)(v1006);
                    v1028 = (unsigned int)(v1017);
                    v1029 = (__int64)(v1010);
                    FUN_140e1c040((__int64)(v1029), (__int64)(v1027), (__int64)(v1026), (int)((int)(v1028)));
                    goto L140e1d337;
                }
                if ((__int64)*(__int64*)((char*)(v1006) + 248) != (__int64)0) {
                    v1043 = (unsigned int)((unsigned int)0);
                    v1044 = (__int64)(v1006);
                    v1049 = (unsigned char)FUN_1403fb100((__int64)(v1044), (__int64)(v1007), (int)((int)(v1043)));
                    v1058 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1059 = (__int64)(v1006);
                    v1060 = (unsigned int)(v1049);
                    v1065 = (int)FUN_1403fb480((__int64)(v1059), (__int64)(v1058));
                    if ((int)(v1065) > (int)0) {
                        if ((unsigned char)(v1060) != (unsigned char)0) {
                            if ((int)(v1065) <= (int)1) goto L140e1d332;
                        }
                        v1074 = (__int64)(v1009);
                        v1075 = (__int64)(v1006);
                        v1080 = (int)FUN_1403fdfc0((__int64)(v1075), (__int64)(v1074));
                        v1089 = (unsigned int)((unsigned int)0);
                        v1090 = (__int64)(v1009);
                        v1091 = (unsigned int)((v1080 == (unsigned int)(-1)) ? v1089 : v1080);
                        v1092 = (__int64)(v1006);
                        v1093 = (__int64)(v1010);
                        v1094 = (unsigned int)(v1091);
                        FUN_140e1bcd0((__int64)(v1093), (__int64)(v1092), (__int64)(v1090), (int)((int)(v1094)), (int)((int)1), (__int64)(v1008), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)1), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)));
                    }
                    L140e1d332:;
                }
            }
        }
        L140e1d337:;
        v1109 = (__int64)((__int64)&lframe);
        v1110 = (__int64)(*(__int64*)((char*)(v1109) + 24));
        v1111 = (__int64)(*(__int64*)((char*)(v1109) + 32));
        v1112 = (__int64)(*(__int64*)((char*)(v1109) + 40));
        v_w_rsp = (__int64)(v1109);
    }
    return;
}
}   // namespace f4m_140e1d250

// @f4 0x140e1d370
namespace f4m_140e1d370 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e1d370(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e1d370

// @f4 0x140e1d3a0
namespace f4m_140e1d3a0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e1d3a0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e1d3a0

// @f4 0x140e1d410
namespace f4m_140e1d410 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1401a6c20(uint64_t, uint64_t);

uint64_t FUN_140e1d410(uint64_t *argument1,int64_t *argument2)

{
  char value1;
  
  if (*argument2 == *(int64_t *)*argument1) {
    value1 = (char)(FUN_1401a6c20((uint64_t)(argument2),(uint64_t)(0)));
    if (value1 != '\0') {
      (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)argument1[1] + 0x390)))((uint64_t)(*(int64_t **)argument1[1]), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[2]));
      return 0;
    }
  }
  return 1;
}
}   // namespace f4m_140e1d410

// @f4 0x140e1d480
namespace f4m_140e1d480 {
struct FUN_140e1d480_A;
struct FUN_140e1d480_Item
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};
bool FUN_1403fb640(FUN_140e1d480_A* a, FUN_140e1d480_Item* item, void* value);

// Reasoned: predicate; whether the item (with its value at 0x10) matches.
int32_t FUN_140e1d480(FUN_140e1d480_A*** a, FUN_140e1d480_Item* item)
{
    return FUN_1403fb640(**a, item, item->value) != 0;
}
}   // namespace f4m_140e1d480

// @f4 0x140e1d4d0
namespace f4m_140e1d4d0 {
// addr: 0x140e1d4d0
// src: public symbols PC_PDB_2019 0x140e1d4d0 (lambda operator() taking arEquippedItem)

struct TESForm_140e1d4d0
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct BGSObjectInstance_140e1d4d0
{
    TESForm_140e1d4d0* object;  // 0x00
    void* instanceData;         // 0x08
};

struct EquippedItem_140e1d4d0
{
    BGSObjectInstance_140e1d4d0 item;  // 0x00
    const void* equipSlot;             // 0x10
};

struct Closure_140e1d4d0
{
    void* equipManager;   // 0x00
    void** actor;         // 0x08
    bool* queueUnequip;   // 0x10
};

enum ForEachResult_140e1d4d0
{
    kStop_140e1d4d0 = 0,
    kContinue_140e1d4d0 = 1
};

// ActorEquipManager::UnequipSpell
extern void FUN_140e1c270(void* equipManager, void* actor, void* spell, const void* slot);
// ActorEquipManager::UnequipObject
extern bool FUN_140e1c0b0(void* equipManager, void* actor, const BGSObjectInstance_140e1d4d0& object, uint32_t number, const void* slot, uint32_t stackID, bool queueUnequip, bool forceUnequip, bool playSounds, bool applyNow, const void* slotBeingReplaced);

ForEachResult_140e1d4d0 FUN_140e1d4d0(const Closure_140e1d4d0* closure, const EquippedItem_140e1d4d0& arEquippedItem)
{
    bool queueUnequip = *closure->queueUnequip;
    void* actor = *closure->actor;
    void* equipManager = closure->equipManager;
    if (actor) {
        if (arEquippedItem.item.object->formType == 0x19) {
            FUN_140e1c270(equipManager, actor, arEquippedItem.item.object, arEquippedItem.equipSlot);
        } else {
            FUN_140e1c0b0(equipManager, actor, arEquippedItem.item, 0xffffffff, arEquippedItem.equipSlot, 0xffffffff, queueUnequip, true, false, false, 0);
        }
    }
    return kContinue_140e1d4d0;
}
}   // namespace f4m_140e1d4d0

// @f4 0x140e1d580
namespace f4m_140e1d580 {
// The object holding the pointer-to-pointer and the counter pointer.  src: reasoned name
struct Object
{
    void** field0;   // +0x00
    int*   field8;   // +0x08
};

// Tests the argument against the stored pointer.  src: reasoned name
extern "C" bool FUN_1401a5900(void* arg2, void* p);

// Returns the negated result and counts failures.  src: reasoned name
int FUN_140e1d580(Object* self, void* arg2)
{
    void* p = *self->field0;
    bool ok = FUN_1401a5900(arg2, p);
    if (!ok)
        ++*self->field8;
    return !ok;
}
}   // namespace f4m_140e1d580

// @f4 0x140e1d5f0
namespace f4m_140e1d5f0 {
struct Object;
struct Type1_20;
struct Type2_28;
struct Type3_18;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	unsigned __int64 u10;
	Type3_18* p18;
	Type1_20* p20;
	Type2_28* p28;
};

struct Type1_20
{
	unsigned __int64 u0;
};

struct Type2_28
{
	unsigned char u0;
};

struct Type3_18
{
	unsigned int u0;
};

struct Type4_8
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_1405643b0(unsigned __int64);
void FUN_140e1c0b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int FUN_140e1d5f0(Object* apThis)
{
	Type2_28* v0 = apThis->p28;
	unsigned __int64 r0 = FUN_1405643b0(apThis->p20->u0);
	FUN_140e1c0b0(apThis->u0, apThis->p8->u0, apThis->u10, apThis->p18->u0, r0, 0xffffffff, (unsigned char)v0->u0, 0, 1, 0, 0);
	return 1;
}
}   // namespace f4m_140e1d5f0

// @f4 0x140e1d6d0
namespace f4m_140e1d6d0 {
struct Arg3;
struct Arg2;
struct Type2_0;
struct Local10;
class Type4_8;

struct Arg3
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned char u18;
};

struct Arg2
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local10
{
	char pad00[0x8];
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void FUN_140da4430(unsigned __int64, Type2_0*, Arg3*);
void FUN_140dbea80(unsigned __int64, Arg2*, Arg3*);
unsigned int FUN_140e11730(unsigned __int64, unsigned __int64);
void FUN_140e13c90(unsigned __int64, unsigned int, Type2_0*);
unsigned __int64 FUN_140411410(unsigned __int64, void*);
void FUN_1412b9820(unsigned __int64, Type2_0*);

void FUN_140e1d6d0(void*, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	if (apArg3->u18)
	{
	FUN_140da4430(auiArg1, apArg2->p0, apArg3);
	}
	else
	{
	FUN_140dbea80(auiArg1, apArg2, apArg3);
	}
	if (apArg2->p0->u1a == 0x1a)
	{
	unsigned __int64 v0 = apArg3->u8;
	if (v0)
	{
	unsigned int r2 = FUN_140e11730(auiArg1, v0);
	FUN_140e13c90(auiArg1, (unsigned int)r2, apArg2->p0);
	}
	}
	Type2_0* v1 = apArg2->p0;
	unsigned __int64 r4 = FUN_140411410(auiArg1, &kLocal10);
	FUN_1412b9820(r4, v1);
	}
	Type4_8* v2 = apArg2->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace f4m_140e1d6d0

// @f4 0x140e1d850
namespace f4m_140e1d850 {
uint64_t FUN_140e11730(uint64_t, uint64_t);
uint64_t FUN_140e13c90(uint64_t, uint32_t, uint64_t);
uint64_t FUN_1412be320(uint64_t);

extern uint64_t DAT_1459d6fd0;
extern unsigned char DAT_142d419f0[];

void FUN_140e1d850(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg4);
            if (!(value261 == 0)) {
                const uint64_t callResult371 = FUN_140e11730(arg2, value261);
                FUN_140e13c90(arg2, static_cast<uint32_t>(callResult371), arg3);
                const uint64_t value551 = DAT_1459d6fd0;
                if (!(arg2 != value551)) {
                    FUN_1412be320(reinterpret_cast<uintptr_t>(DAT_142d419f0));
                }
            }
        }
    }
}
}   // namespace f4m_140e1d850

// @f4 0x140e1d8b0
namespace f4m_140e1d8b0 {
// src: reasoned name (from what it does and the "UIMagicUnselect" string). Unequips a magic item from an actor and,
// for the player outside the TLS-guarded case, plays the "UIMagicUnselect" sound.

struct Actor;
struct MagicItem;

extern Actor* DAT_1459d6fd0;                      // the player
extern __declspec(thread) void* DAT_146a8c8c8;

uint32_t FUN_140e11730(Actor* actor, MagicItem* item);
void FUN_140e13c90(Actor* actor, uint32_t slot, bool flag);
void FUN_1412be320(const char* soundName);

void UnequipMagicItemCallback(void* context, Actor* actor, void* unused, MagicItem** item)
{
    if (actor && *item) {
        FUN_140e13c90(actor, FUN_140e11730(actor, *item), false);
        if (!DAT_146a8c8c8 && actor == DAT_1459d6fd0)
            FUN_1412be320("UIMagicUnselect");
    }
}
}   // namespace f4m_140e1d8b0

// @f4 0x140e1d930
namespace f4m_140e1d930 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e1d930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1d930

// @f4 0x140e1d9b0
namespace f4m_140e1d9b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e1d9b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1d9b0

// @f4 0x140e1da30
namespace f4m_140e1da30 {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* DAT_1458cd0a0;

void FUN_14000eea0(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool FUN_140e1da30(const uint32_t* id, Item* const* itemSlot)
{
    Item* item = *itemSlot;
    if (item)
        FUN_14000eea0(DAT_1458cd0a0->registry, item, *id);
    return false;
}
}   // namespace f4m_140e1da30

// @f4 0x140e1dab0
namespace f4m_140e1dab0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e1dab0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1dab0

// @f4 0x140e1db30
namespace f4m_140e1db30 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e1db30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1db30

// @f4 0x140e1dbe0
namespace f4m_140e1dbe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e1dbe0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e1dbe0

// @f4 0x140e1dc00
namespace f4m_140e1dc00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e1dc00(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e1dc00

// @f4 0x140e1dc50
namespace f4m_140e1dc50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e1dc50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e1dc50

// @f4 0x140e1dca0
namespace f4m_140e1dca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e1dca0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e1dca0

// @f4 0x140e1dd40
namespace f4m_140e1dd40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e1dd40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e1dd40

// @f4 0x140e1dd90
namespace f4m_140e1dd90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e1dd90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e1dd90

// @f4 0x140e1ddf0
namespace f4m_140e1ddf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140e1ddf0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140e1ddf0

// @f4 0x140e1de10
namespace f4m_140e1de10 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140e1de10(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140e1de10

// @f4 0x140e1de40
namespace f4m_140e1de40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140e1de40(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140e1de40

// @f4 0x140e1de60
namespace f4m_140e1de60 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140e1de60(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140e1de60

// @f4 0x140e1deb0
namespace f4m_140e1deb0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e1deb0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e1deb0

// @f4 0x140e1def0
namespace f4m_140e1def0 {
void FUN_1400115b0(void* apArg1);

int FUN_140e1def0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e1def0

// @f4 0x140e1df80
namespace f4m_140e1df80 {
struct Owner;
bool FUN_140df7870(Owner* owner, void* package);
bool FUN_140ca6ce0(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t FUN_140e1df80(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::FUN_140e1df80(PackageItem* item) {
    void* package = item->package;
    *result = package && FUN_140df7870(*owner, package) && !FUN_140ca6ce0(*owner);
    return *result == false;
}
}   // namespace f4m_140e1df80
