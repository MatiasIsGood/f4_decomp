// src/f4staging/f4blk_1404c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1404c8050
namespace f4m_1404c8050 {
// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void vf08(); virtual void vf10(); virtual void vf18(); virtual void vf20();
    virtual void vf28(); virtual void vf30(); virtual void vf38(); virtual void vf40();
    virtual void vf48(); virtual void vf50(); virtual void vf58(); virtual void vf60();
    virtual void vf68(); virtual void vf70(); virtual void vf78(); virtual void vf80();
    virtual void vf88(); virtual void vf90(); virtual void vf98(); virtual void vfA0();
    virtual void vfA8(); virtual void vfB0(); virtual void vfB8(); virtual void vfC0();
    virtual void vfC8(); virtual void vfD0(); virtual void vfD8(); virtual void vfE0();
    virtual void vfE8(); virtual void vfF0(); virtual void vfF8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetBaseValue, condition function)
bool Cmd_GetBaseValue_Eval(ConditionCheckParams& params, ActorValueInfo* info, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        float value = info ? params.m_actionRef->m_actorValueOwner.GetBaseActorValue(*info) : 0.0f;
        result = value;
        if (DAT_146a8c830 && info) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("GetBaseActorValue: %s >> %0.2f", info->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace f4m_1404c8050

// @f4 0x1404c8100
namespace f4m_1404c8100 {
// Condition function: the current game hour. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESObjectREFR;

class Calendar;
extern Calendar* DAT_1458d0ac0;                        // Calendar::singleton (src: CommonLibF4 Calendar.h, id 1444952)

class Calendar
{
public:
    static Calendar* GetSingleton() { return DAT_1458d0ac0; }    // src: CommonLibF4 Calendar.h
    float FUN_140d1dae0();
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag

bool FUN_1404c8100(ConditionCheckParams& data, void* parameter2, void* parameter1, float& result)
{
    float hour = Calendar::GetSingleton()->FUN_140d1dae0();
    result = hour;
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetCurrentTime >> %0.2f", hour);
    return true;
}
}   // namespace f4m_1404c8100

// @f4 0x1404c8170
namespace f4m_1404c8170 {
class TESNPC;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC
class TESNPC : public TESForm {
public:
    float FUN_1405ba6f0(TESObjectREFR* ref, void* race);   // the scale the base object gives this reference
};

// stand-in: TESObjectREFR (virtuals up to the one whose result the base scale query takes)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void* vf488();              // 488

    float FUN_1403f8540();              // the current scale (reference scale times base scale)

    uint8_t pad08[0xe0 - 0x08];
    TESForm* m_baseObject;              // e0
    uint8_t padE8[0x108 - 0xe8];
    uint16_t m_refScale;                // 108 (percent)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetScale, condition function)
bool Cmd_GetScale_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        result = params.m_actionRef->m_refScale * 0.01f;
        if (DAT_146a8c830) {
            TESForm* base = params.m_actionRef->m_baseObject;
            if (base && base->m_formType == 0x2d) {
                const float baseScale = ((TESNPC*)base)->FUN_1405ba6f0(params.m_actionRef, params.m_actionRef->vf488());
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("GetScale >> ( REF * BASE = CURRENT ) ( %0.2f * %0.2f = %0.2f )", result, baseScale,
                    params.m_actionRef->FUN_1403f8540());
            } else {
                DAT_1458e0ae0->FUN_141262e90("GetScale >> %0.2f", result);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404c8170

// @f4 0x1404c83d0
namespace f4m_1404c83d0 {
// Condition function: 1 when the subject reference is disabled (flagged disabled and not enabled through its
// parent, or disabled outright); without a subject, the disabled bit of the parameter's state. Logs with console
// output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }   // kFlag_IsDisabled (src: F4SE GameForms.h)

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

// The state the parameter points at when there is no subject: bit 0 of the byte at +8 is its disabled bit.
struct DisableStateParameter
{
    unsigned char unknown000[0x8];
    uint8_t flags;
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
bool FUN_1404e4820(TESObjectREFR* reference);
bool FUN_1404e4890(TESObjectREFR* reference);

bool FUN_1404c83d0(ConditionCheckParams& data, DisableStateParameter* state, void* otherParameter, float& result)
{
    if (data.actionRef)
    {
        result = 0.0f;
        if ((data.actionRef->IsDisabled() && !FUN_1404e4820(data.actionRef)) || FUN_1404e4890(data.actionRef))
            result = 1.0f;
    }
    else if (state)
    {
        result = static_cast<uint8_t>(state->flags & 1);
    }
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetDisabled >> %0.f", result);
    return true;
}
}   // namespace f4m_1404c83d0

// @f4 0x1404c8490
namespace f4m_1404c8490 {
// stand-in: MagicTarget (what magic effects are applied to)
class MagicTarget {
public:
    bool FUN_140c6ba60(uint32_t type);      // whether an effect of a spell type is active on the target
};


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual MagicTarget* vf3e8();       // 3e8: the reference as a magic target

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDisease, condition function)
bool Cmd_GetDisease_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        MagicTarget* target = params.m_actionRef->vf3e8();
        if (target && target->FUN_140c6ba60(1))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDisease >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c8490

// @f4 0x1404c8520
namespace f4m_1404c8520 {
struct ConditionCheckParams {
	TESObjectREFR* pActionRef;
};

template <unsigned Index>
struct ActorVtableSlot {
};

template <unsigned Index>
struct ActorVtablePrefix : ActorVtablePrefix<Index - 1> {
	virtual void UnmodeledActorMethod(ActorVtableSlot<Index>);
};

template <>
struct ActorVtablePrefix<0> {
	virtual void UnmodeledActorMethod(ActorVtableSlot<0>);
};

// Q14: preserve the Actor vtable prefix through GetVampireFeed.
// src: CommonLibF4
struct PlayerCharacter : ActorVtablePrefix<0xE0> {
	virtual bool GetVampireFeed();
};

struct PlayerHandle {
	PlayerCharacter* m_pObject;
};

extern "C" PlayerHandle DAT_145aa4388;
extern "C" unsigned __int64 DAT_1458e0ae0;
extern "C" void FUN_141262e90(void* instance, const char* format, ...);
extern __declspec(thread) char DAT_146a8c830;

class Script {
public:
	static bool GetVampireFeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404c8520
bool Script::GetVampireFeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
	afReturnValue = 0.0f;
	if (arData.pActionRef == reinterpret_cast<TESObjectREFR*>(DAT_145aa4388.m_pObject))
		afReturnValue = static_cast<float>(DAT_145aa4388.m_pObject->GetVampireFeed());

	if (DAT_146a8c830 != 0)
		FUN_141262e90(reinterpret_cast<void*>(DAT_1458e0ae0), "Player is in Vampire Feed action >> %0.2f", afReturnValue);
	return true;
}
}   // namespace f4m_1404c8520

// @f4 0x1404c85b0
namespace f4m_1404c85b0 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    float FUN_140d8a290();              // the value of the clothing the reference is
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetClothingValue, condition function)
bool Cmd_GetClothingValue_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    if (ref && ref->m_baseForm->m_formType == 0x2d)
        result = ref->FUN_140d8a290();
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetClothingValue >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c85b0

// @f4 0x1404c8630
namespace f4m_1404c8630 {
class TESFaction;
class Actor;
class PlayerCharacter;

struct FACTION_RANK {
  TESFaction *pFaction;
  char cRank;
};

class TESActorBaseData {
public:
  char GetFactionRank(const TESFaction *apFactionC, bool abPC) const throw();
  char pad[0x50];
  BSTArrayHeapAllocator FactionsA;
  BSTArrayBase FactionsABase;
  class iterator {
    FACTION_RANK *item;

  public:
    iterator(FACTION_RANK *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    FACTION_RANK &operator*() const { return *item; }
  };
  iterator begin() { return FactionsABase.size == 0 ? 0 : static_cast<FACTION_RANK *>(FactionsA.data); }
  iterator end() {
    return FactionsABase.size == 0 ? 0 : static_cast<FACTION_RANK *>(FactionsA.data) + FactionsABase.size;
  }
};

class TESActorBase {
public:
  char formData[0x68];
  TESActorBaseData actorData;
};

class TESForm {
public:
  virtual ~TESForm();
  char pad[0x12];
  unsigned char formType;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};

class Actor : public TESForm {
public:
  TESActorBase *GetActorBase() const throw();
};

struct ConditionCheckParams {
  TESForm *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
extern PlayerCharacter *DAT_145aa4388;
extern __declspec(thread) bool DAT_146a8c830;

class Script {
public:
  static bool SameFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                           float &afReturnValue);
};

// src: PC_PDB_2019 0x1404c8630
bool Script::SameFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *,
                                          float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor && apParam1) {
      Actor *pOther = static_cast<Actor *>(apParam1);
      TESActorBase *pBase = pActor->GetActorBase();
      TESActorBase *pOtherBase = pOther->GetActorBase();
      if (pBase && pOtherBase) {
        for (FACTION_RANK &rRank : pBase->actorData) {
          if (rRank.pFaction &&
              pOtherBase->actorData.GetFactionRank(rRank.pFaction, pOther == reinterpret_cast<Actor *>(DAT_145aa4388)) != -1) {
            afReturnValue = 1.0f;
            break;
          }
        }
      }
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("SameFaction >> %0.2f", afReturnValue);
    }
  }
  return true;
}
}   // namespace f4m_1404c8630

// @f4 0x1404c8750
namespace f4m_1404c8750 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Race : Form {};

struct RaceComponent
{
    const void* vtable;
    const Race* race;
};

// The actor-base components precede TESNPC's race component.
struct NPC : Form
{
    std::aligned_storage<0x48, 8>::type boundObjectData;
    std::aligned_storage<0x68, 8>::type actorBaseData;
    std::aligned_storage<0x18, 8>::type container;
    std::aligned_storage<0x10, 8>::type spellList;
    std::aligned_storage<0xa8, 8>::type aiForm;
    std::aligned_storage<0x10, 8>::type propertySheet;
    RaceComponent raceComponent;
};

struct EventSinkArray
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) ReferenceVector
{
    float x;
    float y;
    float z;
};

struct ObjectReference : Form
{
    const void* handleVtable;
    uint32_t referenceCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource actorValueEvents;
    void* parentCell;
    ReferenceVector rotation;
    ReferenceVector position;
    const Form* baseForm;
};

struct ConditionTrace;
extern ConditionTrace* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141262e90(ConditionTrace* trace, const char* format, ...);

bool FUN_1404c8750(const ObjectReference* const* subject, const ObjectReference* other, const void*, float* result)
{
    const uint32_t zero = 0;
    memcpy(result, &zero, sizeof(*result));
    const NPC* otherNPC = 0;
    const NPC* npc = 0;
    if (const ObjectReference* reference = *subject)
    {
        const Form* baseForm = reference->baseForm;
        npc = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (other)
    {
        const Form* baseForm = other->baseForm;
        otherNPC = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (npc && otherNPC && npc->raceComponent.race == otherNPC->raceComponent.race)
        *result = 1.0f;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "SameRace >> %0.2f", static_cast<double>(*result));
    return true;
}
}   // namespace f4m_1404c8750

// @f4 0x1404c8800
namespace f4m_1404c8800 {
class TESNPC;

enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC
class TESNPC : public TESForm {
public:
    SEX GetSex();
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    TESNPC* GetBaseNPC() { return m_baseObject->m_formType == 0x2d ? (TESNPC*)m_baseObject : 0; }

    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SameSex, condition function)
bool Cmd_SameSex_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESNPC* npc = params.m_actionRef ? params.m_actionRef->GetBaseNPC() : 0;
    TESObjectREFR* other = (TESObjectREFR*)param1;
    TESNPC* otherNPC = other ? other->GetBaseNPC() : 0;
    if (npc && otherNPC && npc->GetSex() == otherNPC->GetSex())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("SameSex >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c8800

// @f4 0x1404c88d0
namespace f4m_1404c88d0 {
extern void* DAT_145aa4388;
void FUN_1404c8630(void*, void*, int);

void FUN_1404c88d0(void* apArg1)
{
    FUN_1404c8630(apArg1, DAT_145aa4388, 0);
}
}   // namespace f4m_1404c88d0

// @f4 0x1404c88f0
namespace f4m_1404c88f0 {
extern void* DAT_145aa4388;
void FUN_1404c8750(void*, void*, int);

void FUN_1404c88f0(void* apArg1)
{
    FUN_1404c8750(apArg1, DAT_145aa4388, 0);
}
}   // namespace f4m_1404c88f0

// @f4 0x1404c8910
namespace f4m_1404c8910 {
extern void* DAT_145aa4388;
void FUN_1404c8800(void*, void*, int);

void FUN_1404c8910(void* apArg1)
{
    FUN_1404c8800(apArg1, DAT_145aa4388, 0);
}
}   // namespace f4m_1404c8910

// @f4 0x1404c8930
namespace f4m_1404c8930 {
class Actor;

// stand-in: AIProcess (only the light level query is used here)
class AIProcess {
public:
    float FUN_140e460c0();              // the light level around the actor
};

// what a detection check reports
struct DetectionLevels {
    int16_t m_visual;                   // 00
    int16_t m_sound;                    // 02
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    DetectionLevels FUN_140daa6b0(Actor* target, int32_t mode);   // how well this actor detects the target

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDetected, condition function)
bool Cmd_GetDetected_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    int visual = 0;
    int sound = 0;
    int light = -1;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    Actor* target = AsActor((TESObjectREFR*)param1);
    if (actor && target && actor->m_currentProcess && target->m_currentProcess) {
        const DetectionLevels levels = actor->FUN_140daa6b0(target, 3);
        visual = levels.m_visual;
        sound = levels.m_sound;
        if (visual > 0 || sound > 0)
            result = 1.0f;
        light = (int)target->m_currentProcess->FUN_140e460c0();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDetected >> visual %i sound %i and light value %i", visual, sound, light);
    return true;
}
}   // namespace f4m_1404c8930

// @f4 0x1404c8a30
namespace f4m_1404c8a30 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual bool vf600(bool notEssential);  // 600: whether the actor is dead

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDead, condition function)
bool Cmd_GetDead_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->vf600(true))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDead >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c8a30

// @f4 0x1404c8ac0
namespace f4m_1404c8ac0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetLifeState() const { return (m_flags >> 17) & 0xf; }

    uint8_t pad1b[0x130 - 0x1b];
    uint32_t m_flags;                   // 130
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDying, condition function)
bool Cmd_GetDying_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->GetLifeState() == 1)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetDying >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c8ac0

// @f4 0x1404c8d40
namespace f4m_1404c8d40 {
class BGSComponent;
class BGSInventoryList;

// stand-in: TESObjectREFR (only the inventory queries are used here)
class TESObjectREFR {
public:
    BGSInventoryList* FUN_1404011f0();  // the reference's inventory, if it has one
    void FUN_140400080(uint32_t& count, BGSComponent* component, bool includeScrap);  // counts a component in the inventory
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetComponentCount, condition function)
bool Cmd_GetComponentCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (!params.m_actionRef->FUN_1404011f0()) {
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Calling Reference is not a Container Object");
        return true;
    }
    uint32_t count = 0;
    params.m_actionRef->FUN_140400080(count, (BGSComponent*)param1, true);
    result = (float)count;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetComponentCount >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404c8d40

// @f4 0x1404c8e30
namespace f4m_1404c8e30 {
// "Calling Reference is not a Container Object".  src: string in the executable
extern "C" char DAT_142c93c78[];
// "GetKeywordItemCount >> %0.2f".  src: string in the executable
extern "C" char DAT_142c93ce0[];

// The per-thread script log flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// The script log destination.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

void* FUN_1404011f0(void* object);
uint32_t FUN_1403ffea0(void* object, void* arg, uint32_t a, uint32_t b, uint64_t c);
void FUN_141262e90(void* log, const char* format, ...);

// Counts the keyword items the calling reference holds.  src: reasoned name
bool FUN_1404c8e30(void** self, void* arg, void* unused, float* result)
{
    *result = 0;

    if (FUN_1404011f0(*self) == NULL) {
        if (DAT_146a8c830 != 0)
            FUN_141262e90(DAT_1458e0ae0, DAT_142c93c78);
        return true;
    }

    uint32_t count = FUN_1403ffea0(*self, arg, 0, 0, 0);
    float value = (float)count;
    *result = value;
    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c93ce0, (double)value);

    return true;
}
}   // namespace f4m_1404c8e30

// @f4 0x1404c8f20
namespace f4m_1404c8f20 {
class TESObjectREFR;
class BGSKeyword;
class ConsoleLog;

extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLog* DAT_1458e0ae0;

void* FUN_1404011f0(TESObjectREFR* ref);
uint32_t FUN_1403ffea0(TESObjectREFR* ref, BGSKeyword* keyword, uint32_t slotType, bool worn, void* filter);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

// Condition function: counts the worn apparel items on the subject that carry the given keyword.
bool WornApparelHasKeywordCount(TESObjectREFR** subject, BGSKeyword* keyword, void* unused, float* result)  // src: STRING "WornApparelHasKeywordCount >> %0.2f"
{
    *result = 0.0f;
    if (*subject) {
        if (!FUN_1404011f0(*subject)) {
            if (DAT_146a8c830) {
                FUN_141262e90(DAT_1458e0ae0, "Calling Reference is not a Container Object");
                return true;
            }
        } else {
            uint32_t count = FUN_1403ffea0(*subject, keyword, 0x1d, true, 0);
            *result = static_cast<float>(count);
            if (DAT_146a8c830)
                FUN_141262e90(DAT_1458e0ae0, "WornApparelHasKeywordCount >> %0.2f", *result);
        }
    }
    return true;
}
}   // namespace f4m_1404c8f20
