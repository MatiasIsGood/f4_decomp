// src/f4staging/f4blk_140ca0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

// @f4 0x140ca5050
namespace f4m_140ca5050 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" char DAT_142d34858;

struct Cls_140ca5050 {
    uint8_t unk00[8];
    void* unk08;
};

struct Vtbl_140ca5050 {
    uint8_t unk00[0x1d0];
    const char* (*getText)(void* self);
};

struct Obj_140ca5050 {
    Vtbl_140ca5050* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void FUN_140ca5050(Cls_140ca5050* self, void* out)
{
    Obj_140ca5050* obj = *reinterpret_cast<Obj_140ca5050**>(*reinterpret_cast<void**>(self->unk08));
    uint32_t ebx = obj->unk14;
    const char* text = obj->vtable->getText(obj);
    char buffer[0x100];
    FUN_1400431d0(buffer, 0x100, &DAT_142d34858, text, ebx);
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_140ca5050

// @f4 0x140ca50c0
namespace f4m_140ca50c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d34880[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ca50c0(void** self, uint32_t flags) {
    *self = DAT_142d34880;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ca50c0

// @f4 0x140ca5110
namespace f4m_140ca5110 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MenuTopicManager;

void FUN_140ca2670(MenuTopicManager* object);  // MenuTopicManager's destructor

// src: RTTI (slot 0 of MenuTopicManager's vtable, .?AVMenuTopicManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MenuTopicManager* object, unsigned int flags)
{
    FUN_140ca2670(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ca5110

// @f4 0x140ca5280
namespace f4m_140ca5280 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca5280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca5280

// @f4 0x140ca52d0
namespace f4m_140ca52d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca52d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca52d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca52d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ca52d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ca52d0(void* context, Entry140ca52d0** item)
{
    EntryManager140ca52d0* manager = DAT_1458cd0a0;
    Entry140ca52d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca52d0

// @f4 0x140ca5320
namespace f4m_140ca5320 {
struct AnimationManager;
struct AnimationGraph;
struct GraphHolder;

struct AnimationGraphInterface
{
    virtual void ResetGraph();
    virtual bool TestGraph(AnimationManager* manager, AnimationGraph* graph);
};

struct AnimatedReference
{
    uint8_t referenceState[0x50];
    AnimationGraphInterface graphInterface;
    uint8_t graphState[0xa8];
    GraphHolder* holder;
};

extern AnimationManager* DAT_1459d7190;
AnimationGraph* FUN_14008a430(GraphHolder* holder);

bool FUN_140ca5320(AnimatedReference* reference)
{
    AnimationManager* manager = DAT_1459d7190;
    if (manager)
    {
        GraphHolder* holder = reference->holder;
        AnimationGraph* graph = FUN_14008a430(holder);
        if (reference->graphInterface.TestGraph(manager, graph))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5320

// @f4 0x140ca5380
namespace f4m_140ca5380 {
// FUN_140ca5380: asks the object's part at +0x50 (its virtual at +8) about the global in DAT_1459d70e8 and what
// FUN_14008a430 gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* DAT_1459d70e8;

EntryValue* FUN_14008a430(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool FUN_140ca5380();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::FUN_140ca5380()
{
    GlobalSubject* subject = DAT_1459d70e8;
    if (subject)
    {
        EntryValue* value = FUN_14008a430(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5380

// @f4 0x140ca53e0
namespace f4m_140ca53e0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_145a01450;
uint64_t FUN_14008a430(uint64_t);
uint64_t FUN_140ca5450(uint64_t);

uint8_t FUN_140ca53e0(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  char value3;
  
  value2 = DAT_145a01450;
  if (DAT_145a01450 != 0) {
    value1 = FUN_14008a430((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value2), (uint64_t)(value1)));
    if (value3 != '\0') {
      value3 = (char)(FUN_140ca5450((uint64_t)(argument1)));
      if (value3 == '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace f4m_140ca53e0

// @f4 0x140ca5450
namespace f4m_140ca5450 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14006b2a0();
uint64_t FUN_14008a430(uint64_t);

uint8_t FUN_140ca5450(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  char value3;
  
  value1 = FUN_14006b2a0();
  value1 = *(int64_t *)(value1 + 0x850);
  if (value1 != 0) {
    value2 = FUN_14008a430((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value1), (uint64_t)(value2)));
    if (value3 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140ca5450

// @f4 0x140ca54b0
namespace f4m_140ca54b0 {
struct TrackedForm140ca54b0;

// Virtual table of the tracked form; only the slot used here is named.
struct TrackedFormVtbl140ca54b0 {
    void* earlierSlots[46];
    bool (*IsActive)(TrackedForm140ca54b0* form); // 170
};

// The globally tracked form.
struct TrackedForm140ca54b0 {
    TrackedFormVtbl140ca54b0* vtable; // 00
    uint8_t unk08[0xc];               // 08
    uint32_t formID;                  // 14
};

extern TrackedForm140ca54b0* DAT_1459dcbb0;
bool FUN_1403fb1a0(void* owner, uint32_t formID, void* extra);

// src: reasoned name (the tracked form is active and known to the owner)
bool IsTrackedFormActiveForOwner(void* owner)
{
    TrackedForm140ca54b0* form = DAT_1459dcbb0;
    if (form && form->vtable->IsActive(form) && FUN_1403fb1a0(owner, form->formID, 0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ca54b0

// @f4 0x140ca5510
namespace f4m_140ca5510 {
struct CheckContext;
struct CheckTarget;
struct SelectionManager;
struct SelectionForm;
struct SelectionFilter;

struct SelectionFilterDispatch
{
    void (*destroy)(SelectionFilter* filter);
    bool (*accept)(SelectionFilter* filter, SelectionForm* form, CheckTarget* target);
};

struct SelectionFilter
{
    const SelectionFilterDispatch* dispatch;
};

struct SelectionFormDispatch
{
    void (*operations[46])();
    bool (*isAvailable)(SelectionForm* form);
};

struct SelectionForm
{
    const SelectionFormDispatch* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
};

struct SelectionCheck
{
    uint8_t baseState[0x50];
    SelectionFilter filter;
    uint8_t filterState[0xa8];
    CheckContext* context;

    bool FUN_140ca5510();
};

extern SelectionForm* DAT_145a01450;
extern SelectionForm* DAT_1459dcbb0;
extern SelectionManager* DAT_145aa4388;

CheckTarget* FUN_14008a430(CheckContext* context);
bool FUN_140ca5450(SelectionCheck* check);
bool FUN_140ca56f0(SelectionCheck* check);
bool FUN_140ca5760(SelectionManager* manager);
bool FUN_1403fb1a0(SelectionManager* manager, uint32_t formId, bool allowInactive);

bool SelectionCheck::FUN_140ca5510()
{
    SelectionForm* candidate = DAT_145a01450;
    if (candidate)
    {
        CheckTarget* target = FUN_14008a430(context);
        if (filter.dispatch->accept(&filter, candidate, target) && !FUN_140ca5450(this))
        {
            SelectionForm* form = DAT_1459dcbb0;
            SelectionManager* manager = DAT_145aa4388;
            if (form && form->dispatch->isAvailable(form) && FUN_1403fb1a0(manager, form->id, false))
            {
                return true;
            }
            return false;
        }
    }
    if (FUN_140ca56f0(this))
    {
        return FUN_140ca5760(DAT_145aa4388);
    }
    return false;
}
}   // namespace f4m_140ca5510

// @f4 0x140ca55d0
namespace f4m_140ca55d0 {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
class PlayerCharacter;
class TESObjectREFR;
namespace ActorUtils { bool PlayerHasHealObjectForTargetActor(Actor const &); }
namespace ActorUtils { bool PlayerCanCommandHealTarget(Actor const & arActor); }
class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};
class Actor {
public:
    bool GetCanDoFavor(bool) const;
};
class PlayerCharacter {
public:
    bool CloseEnoughForPlayerToActivate(TESObjectREFR const *) const;
};

extern uint8_t * DAT_145aa4388;

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

inline uint8_t * acc_0x300_1(uint8_t *r) { return *(uint8_t * *)(r + 0x300); }

// src: PC_PDB_2019 0x140ca55d0
bool ActorUtils::PlayerCanCommandHealTarget(Actor const & arActor)
{
    uint8_t * a1 = (uint8_t *)&arActor;
    bool v1;
    uint32_t CVar2;

    v1 = ActorUtils::PlayerHasHealObjectForTargetActor(*(Actor const *)(a1));
    if ((v1) && ((*(uint32_t *)(a1 + 0x130) >> 0x11 & 0xf) - 7 <= 1)) {
        v1 = ((Actor *)(a1))->GetCanDoFavor(true);
        if ((v1) || (bit_26(*(uint32_t *)(a1 + 0x2d0)))) {
            v1 = ((PlayerCharacter *)(DAT_145aa4388))->CloseEnoughForPlayerToActivate((TESObjectREFR const *)((uint8_t *)a1));
            if (v1) {
                CVar2 = ((uint32_t)(((AIProcess *)(acc_0x300_1((uint8_t *)(DAT_145aa4388))))->QCommandType()));
                if (CVar2 == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140ca55d0

// @f4 0x140ca5660
namespace f4m_140ca5660 {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0xbf8];
    void* m_pFieldBF8;    // +0xbf8
};

// Looks the world object up.  src: traced callee
extern "C" Target* FUN_14006b2a0(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void FUN_140ca5660(Self* self)
{
    Target* pTarget = FUN_14006b2a0(self);

    SubObject* pSub = &self->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pFieldBF8, 0);
}
}   // namespace f4m_140ca5660

// @f4 0x140ca5690
namespace f4m_140ca5690 {
// FUN_140ca5690: asks the object's part at +0x50 (its virtual at +8) about the global in DAT_145a015d8 and what
// FUN_14008a430 gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* DAT_145a015d8;

EntryValue* FUN_14008a430(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool FUN_140ca5690();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::FUN_140ca5690()
{
    GlobalSubject* subject = DAT_145a015d8;
    if (subject)
    {
        EntryValue* value = FUN_14008a430(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5690

// @f4 0x140ca56f0
namespace f4m_140ca56f0 {
class Checker_140ca56f0
{
public:
    virtual void Slot0();
    virtual bool Check(void* target, void* context);
};

class Owner_140ca56f0
{
public:
    bool FUN_140ca56f0();

    char pad00[0x50];
    Checker_140ca56f0 checker;      // 0x50
    char pad58[0x100 - 0x58];
    void* source;                   // 0x100
};

void* FUN_14008a430(void* source);
bool FUN_140ca5450(Owner_140ca56f0* owner);

extern void* DAT_1459dce50;

bool Owner_140ca56f0::FUN_140ca56f0()
{
    void* target = DAT_1459dce50;
    if (target)
    {
        void* context = FUN_14008a430(source);
        if (checker.Check(target, context) && FUN_140ca5450(this))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca56f0

// @f4 0x140ca5760
namespace f4m_140ca5760 {
// src: reasoned (the current quest object: slot 46 says whether it is running, form id at 0x14)
class Quest_140ca5760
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
    virtual bool IsRunning(); // slot 46

    uint8_t  unk08[0xC];
    uint32_t formID; // 0x14
};

extern Quest_140ca5760* DAT_1459dcde0;

// src: reasoned
struct Reference_140ca5760
{
    bool FUN_140ca5760();
    bool FUN_1403fb1a0(uint32_t formID, void* unused);
};

// Whether the reference belongs to the running current quest.
bool Reference_140ca5760::FUN_140ca5760()
{
    Quest_140ca5760* quest = DAT_1459dcde0;
    if (quest && quest->IsRunning() && FUN_1403fb1a0(quest->formID, NULL))
        return true;
    return false;
}
}   // namespace f4m_140ca5760

// @f4 0x140ca57c0
namespace f4m_140ca57c0 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168();
    virtual bool IsBoundObject() const;

    uint8_t pad08[0x0c];
    uint32_t uiFormID;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x50];
    IKeywordFormBase KeywordForm;
    uint8_t pad58[0xa8];
    ExtraDataList* spExtraList;

    bool HasKeyword(const BGSKeyword* apKeyword) const
    {
        TBO_InstanceData* pInst = spExtraList->GetInstanceData();
        return KeywordForm.HasKeyword(apKeyword, pInst);
    }

    bool HasObjectId(uint32_t auiFormID, bool abCheckBase) const;
};

extern BGSKeyword* DAT_145a01450;
extern TESForm* DAT_1459dcbb0;
extern BGSKeyword* DAT_1459dce50;
extern TESForm* DAT_1459dcde0;

namespace ActorUtils
{
    bool IsRobot(const TESObjectREFR& arActor);

    // src: PC_PDB_2019 0x140ca57c0
    bool HasHealObject(const TESObjectREFR& arActor);
}

// src: PC_PDB_2019 0x140ca57c0
bool ActorUtils::HasHealObject(const TESObjectREFR& arActor)
{
    bool bResult = false;
    BGSKeyword* pKwStimpak = DAT_145a01450;
    if (pKwStimpak && arActor.HasKeyword(pKwStimpak) && !IsRobot(arActor))
    {
        TESForm* pStimpak = DAT_1459dcbb0;
        if (pStimpak && pStimpak->IsBoundObject() && arActor.HasObjectId(pStimpak->uiFormID, false))
        {
            bResult = true;
        }
    }
    if (!bResult)
    {
        BGSKeyword* pKwRepair = DAT_1459dce50;
        if (pKwRepair && arActor.HasKeyword(pKwRepair) && IsRobot(arActor))
        {
            TESForm* pKit = DAT_1459dcde0;
            if (pKit && pKit->IsBoundObject() && arActor.HasObjectId(pKit->uiFormID, false))
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140ca57c0

// @f4 0x140ca58f0
namespace f4m_140ca58f0 {
struct ConditionTester
{
    virtual void Destroy();
    virtual bool Test(void* form, void* target);
};

struct ConditionOwner
{
    char header[0x50];
    ConditionTester tester;
    char body[0xa8];
    void* reference;
};

void* FUN_14008a430(void* reference);
bool FUN_140ca5450(ConditionOwner* owner);
bool FUN_140ca54b0(void* owner);
bool FUN_140ca5760(void* owner);

extern void* DAT_145a01450;
extern void* DAT_1459dce50;
extern void* DAT_145aa4388;
extern void* DAT_1459dcbb0;
extern void* DAT_1459dcde0;

void* FUN_140ca58f0(ConditionOwner* owner, bool useOwner)
{
    void* firstForm = DAT_145a01450;
    if (firstForm)
    {
        void* target = FUN_14008a430(owner->reference);
        if (owner->tester.Test(firstForm, target) && !FUN_140ca5450(owner))
        {
            if ((useOwner && FUN_140ca54b0(owner)) || (!useOwner && FUN_140ca54b0(DAT_145aa4388)))
            {
                return DAT_1459dcbb0;
            }
        }
    }
    void* secondForm = DAT_1459dce50;
    if (secondForm)
    {
        void* target = FUN_14008a430(owner->reference);
        if (owner->tester.Test(secondForm, target) && FUN_140ca5450(owner))
        {
            if ((useOwner && FUN_140ca5760(owner)) || (!useOwner && FUN_140ca5760(DAT_145aa4388)))
            {
                return DAT_1459dcde0;
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140ca58f0

// @f4 0x140ca5a10
namespace f4m_140ca5a10 {
// ActorUtils::IsIncorrectHealObject: whether a heal item is the wrong kind for the actor (a stimpak on a robot,
// a robot repair kit on anyone else).

class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class TESObjectREFR
{
public:
    IKeywordFormBase& QKeywordFormBase() const { return *const_cast<IKeywordFormBase*>(reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50)); }
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    __forceinline bool HasKeyword(const BGSKeyword* apKeyword) const { return QKeywordFormBase().HasKeyword(apKeyword, QExtraList()->GetInstanceData()); }
};

class Actor : public TESObjectREFR
{
};

extern TESBoundObject* DAT_1459dcbb0;   // the stimpak
extern Actor* DAT_1459d6fd0;            // the actor allowed any heal item
extern TESBoundObject* DAT_1459dcde0;   // the robot repair kit
extern BGSKeyword* DAT_1459dce50;       // the robot actor-type keyword

namespace ActorUtils
{
    bool IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor);
    bool PlayerCanStimpak(const TESObjectREFR& arRef);
    bool IsRobot(const TESObjectREFR& arRef);

    __forceinline int IsRobotWithKeyword(const TESObjectREFR& arRef)
    {
        const BGSKeyword* pKeyword = DAT_1459dce50;
        if (!pKeyword)
            return false;
        TBO_InstanceData* pInstance = arRef.QExtraList()->GetInstanceData();
        if (arRef.QKeywordFormBase().HasKeyword(pKeyword, pInstance) && IsRobot(arRef))
            return true;
        return false;
    }
}

// src: PC_PDB_2019 0x140ca5a10
bool ActorUtils::IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor)
{
    if (&arItemToEquip == DAT_1459dcbb0)
    {
        if (&arActor != DAT_1459d6fd0 && !PlayerCanStimpak(arActor))
            return true;
    }
    else if (&arItemToEquip == DAT_1459dcde0)
    {
        return (unsigned char)IsRobotWithKeyword(arActor) ? false : true;
    }
    return false;
}
}   // namespace f4m_140ca5a10

// @f4 0x140ca5ac0
namespace f4m_140ca5ac0 {
char* FUN_140d6fdc0(char*);
void FUN_1401e6b20(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ca5ac0(char* arg0, char* arg1, uint8_t arg2, uint8_t arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*, uint8_t)>(arg0))[139](arg0, arg2);
    if (result2 != 0) {
        char* result3 = FUN_140d6fdc0(arg0);
        FUN_1401e6b20(result3, result2, arg1, arg3);
    }
}
}   // namespace f4m_140ca5ac0

// @f4 0x140ca5b30
namespace f4m_140ca5b30 {
extern "C" void* FUN_140d6fdc0(void* self);
extern "C" void FUN_1401e6b20(void* a, void* b, void* c, uint8_t d);

extern "C" void FUN_140ca5b30(void* self, void* a2, void* a3, uint8_t a4)
{
    void* r = FUN_140d6fdc0(self);
    FUN_1401e6b20(r, a2, a3, a4);
}
}   // namespace f4m_140ca5b30

// @f4 0x140ca5b80
namespace f4m_140ca5b80 {
struct RefCounted_140ca5b80
{
    void** vtable;                  
    long count;                     
};

struct LocalState_140ca5b80
{
    void* field00;                              
    RefCounted_140ca5b80* field08;              
    void* field10;                              
    RefCounted_140ca5b80* field18;              
};
void FUN_1402f7b50(void*,uint32_t,uint32_t);
uint32_t* FUN_140dffdd0(void* self, void* extra, LocalState_140ca5b80* state);
void* FUN_140dffd00(void* self, void* out, uint32_t code);
int FUN_140ca5c10(void* object);

int FUN_140ca5b80(void* self)
{
    LocalState_140ca5b80 state;
    uint64_t extra;

    FUN_1402f7b50((void*)&state, 0, 0);

    uint32_t* result = FUN_140dffdd0(self, &extra, &state);
    uint32_t code = *result;

    void* object = FUN_140dffd00(self, &state.field10, code);
    int status = FUN_140ca5c10(object);

    RefCounted_140ca5b80* first = state.field18;
    if (first != 0)
    {
        if (_InterlockedDecrement(&first->count) == 0)
            ((void (*)(RefCounted_140ca5b80*, int))first->vtable[0])(first, 1);
    }

    RefCounted_140ca5b80* second = state.field08;
    if (second != 0)
    {
        if (_InterlockedDecrement(&second->count) == 0)
            ((void (*)(RefCounted_140ca5b80*, int))second->vtable[0])(second, 1);
    }

    return status;
}
}   // namespace f4m_140ca5b80

// @f4 0x140ca5c10
namespace f4m_140ca5c10 {
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP
{
public:
    enum WEAPON_TYPE
    {
        kGun = 9
    };

    enum WEAPON_FLAGS
    {
        kChargingAttackBit = 9,
        kHoldInputToPowerBit = 11,
        kAutomaticBit = 15
    };

    class InstanceData
    {
    public:
        uint64_t unk000;
        uint64_t unk008;
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        uint64_t unk100;
        uint64_t unk108;
        uint32_t flags;
        uint32_t unk114;
        uint32_t unk118;
        uint32_t unk11C;
        uint32_t unk120;
        uint32_t unk124;
        uint32_t unk128;
        uint32_t unk12C;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        int8_t type;
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;
};

namespace ActorUtils
{
    inline bool HasWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, uint32_t aBit)
    {
        const TESObjectWEAP::InstanceData* data = (const TESObjectWEAP::InstanceData*)arWeapon.instanceData;
        if (data)
            return ((data->flags >> aBit) & 1) != 0;
        return ((((const TESObjectWEAP*)arWeapon.object)->weaponData.flags >> aBit) & 1) != 0;
    }

    int GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ca5c10
int ActorUtils::GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    int action = 0x25;
    const TESObjectWEAP* weapon = (const TESObjectWEAP*)arWeapon.object;
    if (weapon)
    {
        int8_t type = weapon->weaponData.type;
        // Melee types run from -1 (none) to 6 (two-handed axe); everything above is ranged.
        if ((unsigned int)(type + 1) > 7)
        {
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kHoldInputToPowerBit))
                return 0x73;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kChargingAttackBit))
                return 0x72;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kAutomaticBit))
                return 0x74;
            if (type == TESObjectWEAP::kGun)
                action = 0x71;
        }
    }
    return action;
}
}   // namespace f4m_140ca5c10

// @f4 0x140ca5cc0
namespace f4m_140ca5cc0 {
extern "C" void FUN_140ca8170(void* self, void* arg);
extern "C" uint8_t DAT_1459da3c0;

struct Cls_140ca5cc0 {
    void* ptr;
    void* out;
};

extern "C" void* FUN_140ca5cc0(void* self, int index)
{
    void* result = nullptr;
    Cls_140ca5cc0 local;
    local.ptr = self;
    local.out = &result;
    if (index < 0x13) {
        uint8_t* table = &DAT_1459da3c0 + static_cast<int64_t>(index) * 0x18;
        FUN_140ca8170(table, &local);
        return result;
    }
    return nullptr;
}
}   // namespace f4m_140ca5cc0

// @f4 0x140ca5d20
namespace f4m_140ca5d20 {
class BGSKeyword : public TESForm {};

// The value AIProcess::SetArchetypeChangeType takes; 2 = the anim archetype changed.
enum ArchetypePendingChangeType : unsigned char {};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData) const;
};

void FUN_1403f7040(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::AddKeyword
void FUN_1403f70e0(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::RemoveKeyword
void FUN_140ca8170(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> &arArray, void *apFunctor);
void FUN_140d6e290(Actor &arActor);                                                          // ActorSounds::UpdateAwakeSound
void FUN_140d7e890(Actor &arActor);                                                          // Actor::HandleDefaultAnimationsSwitch
void FUN_140d7eb20(Actor &arActor, bool abAllowCulling);                                      // Actor::HandleItemEquip
void FUN_140da2320(Actor &arActor, const BSFixedString &arName);                              // Actor::OnArchetypeChanged
void FUN_140e785f0(AIProcess &arProcess, const ArchetypePendingChangeType &aeChange);          // AIProcess::SetArchetypeChangeType
BSFixedString &FUN_141b41d40(BSFixedString &arString, const char *apChars);                   // BSFixedString::BSFixedString
void FUN_141b41e60(BSFixedString &arString);                                                   // BSFixedString::~BSFixedString

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> DAT_1459da468;

// TESObjectREFR's bytes below its keyword form: TESForm up to 0x20 and the bases that follow it.
// The keyword form itself (IKeywordFormBase) starts at 0x50 and has its own vftable there.
class ActorBelowKeywords {
public:
    virtual ~ActorBelowKeywords();
    unsigned char pad_0008[0x48];
};

class ActorKeywordForm : public ActorBelowKeywords, public KeywordFormInterface {
};

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && reinterpret_cast<ActorKeywordForm *>(pActor)->HasKeyword(apKeyword, nullptr)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

static __forceinline BGSKeyword **FirstItem()
{
    return DAT_1459da468.size == 0 ? 0 : static_cast<BGSKeyword **>(DAT_1459da468.data);
}

static __forceinline BGSKeyword **EndItem()
{
    return DAT_1459da468.size == 0 ? 0 : static_cast<BGSKeyword **>(DAT_1459da468.data) + DAT_1459da468.size;
}

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    FUN_140ca8170(DAT_1459da468, &finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword **ppItem = FirstItem();
    BGSKeyword **ppEnd = EndItem();
    for (; ppItem != ppEnd; ++ppItem) {
        if (finder(*ppItem) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5d20
bool ActorUtils::ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !reinterpret_cast<ActorKeywordForm *>(&arActor)->HasKeyword(apKeyword, nullptr)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            FUN_1403f70e0(arActor, pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword) {
            FUN_1403f7040(arActor, apKeyword);
            BSFixedString name;
            FUN_140da2320(arActor, FUN_141b41d40(name, apKeyword->GetFormEditorID()));
            FUN_141b41e60(name);
        }
        FUN_140d6e290(arActor);
        if (arActor.pCurrentProcess) {
            ArchetypePendingChangeType eChange = ArchetypePendingChangeType(2);
            FUN_140e785f0(*arActor.pCurrentProcess, eChange);
        }
        FUN_140d7e890(arActor);
        FUN_140d7eb20(arActor, false);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140ca5d20

// @f4 0x140ca5ed0
namespace f4m_140ca5ed0 {
class Actor;
class AIProcess;
class TBO_InstanceData;

class BGSKeyword : public TESForm {};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};

enum ArchetypePendingChangeType : unsigned char {};

class AIProcess {
public:
    void SetArchetypeChangeType(const ArchetypePendingChangeType &aeAnimArchetypeChangeType);
};

// The bases of TESObjectREFR between TESForm (0x20) and IKeywordFormBase (0x50), as one block.
class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();
    unsigned char pad_0008[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase {
public:
    void RemoveKeyword(const BGSKeyword *apKeyword);
    void AddKeyword(const BGSKeyword *apKeyword);
};

class Actor : public TESObjectREFR {
public:
    unsigned char pad_0058[0x300 - 0x58];
    AIProcess *pCurrentProcess;
    void HandleDefaultAnimationsSwitch();
    void HandleItemEquip(bool aAllowCulling);
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T *pItem;
        Iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        Iterator &operator++() { ++pItem; return *this; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
    };
    Iterator begin() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data)); }
    Iterator end() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F &arFunctor) const;
};

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> DAT_1459da4f8;

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && pActor->HasKeyword(apKeyword, 0)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    DAT_1459da4f8.ForEach(finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    for (BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Iterator it = DAT_1459da4f8.begin(), itEnd = DAT_1459da4f8.end(); it != itEnd; ++it) {
        if (finder(*it) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5ed0
bool ActorUtils::ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !arActor.HasKeyword(apKeyword, 0)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            arActor.RemoveKeyword(pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword)
            arActor.AddKeyword(apKeyword);
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetArchetypeChangeType(ArchetypePendingChangeType(1));
        arActor.HandleDefaultAnimationsSwitch();
        arActor.HandleItemEquip(false);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140ca5ed0
