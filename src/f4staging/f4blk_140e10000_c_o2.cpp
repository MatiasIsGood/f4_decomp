// src/f4staging/f4blk_140e10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e1c040
namespace f4m_140e1c040 {
extern "C" void* FUN_140e11710(void* self, uint32_t arg);
extern "C" bool FUN_140e1bf80(void* self, void* a, void* b, void* c);

extern "C" bool FUN_140e1c040(void* self, void* a, void* b, uint32_t arg)
{
    if (a == nullptr || b == nullptr) {
        return true;
    }
    void* r = FUN_140e11710(a, arg);
    return FUN_140e1bf80(self, a, b, r);
}
}   // namespace f4m_140e1c040

// @f4 0x140e1c330
namespace f4m_140e1c330 {
extern "C" void* FUN_140e11710(void* self, uint32_t index);
extern "C" void FUN_140e1c270(void* self, void* a, void* b, void* c);

extern "C" void FUN_140e1c330(void* self, void* rdx, void* r8, uint32_t r9d)
{
    if (rdx == nullptr) {
        return;
    }
    if (r8 != nullptr) {
        void* rax = FUN_140e11710(rdx, r9d);
        FUN_140e1c270(self, rdx, r8, rax);
    }
}
}   // namespace f4m_140e1c330

// @f4 0x140e1c5e0
namespace f4m_140e1c5e0 {
struct Arg2;
struct Type1_0;

struct Arg2
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

void FUN_140e1c270(unsigned __int64, unsigned __int64, Type1_0*, unsigned __int64);
void FUN_140e1c0b0(unsigned __int64, unsigned __int64, Arg2*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void FUN_140e1c5e0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned int auiArg3)
{
	if (auiArg1)
	{
	Type1_0* v0 = apArg2->p0;
	if (apArg2->p0->u1a == 0x19)
	{
	unsigned __int64 v1 = apArg2->u10;
	FUN_140e1c270(auiArg0, auiArg1, v0, apArg2->u10);
	return;
	}
	unsigned __int64 v2 = apArg2->u10;
	FUN_140e1c0b0(auiArg0, auiArg1, apArg2, (unsigned int)auiArg3 | 0xffffffff, apArg2->u10, 0xffffffff, (unsigned char)auiArg3, 1, 0, 0, 0);
	}
}
}   // namespace f4m_140e1c5e0

// @f4 0x140e1c650
namespace f4m_140e1c650 {
extern "C" void FUN_140e1f2d0(void* self, void* args);

extern "C" void FUN_140e1c650(void* self, void* a2, void* a3, uint8_t a4)
{
    void* args[3];
    args[0] = self;
    args[1] = &a2;
    args[2] = &a4;
    FUN_140e1f2d0(a3, args);
}
}   // namespace f4m_140e1c650

// @f4 0x140e1cbc0
namespace f4m_140e1cbc0 {
struct Arg1;
struct Localm18;
class Type2_8;

struct Arg1
{
	char pad00[0x3e8];
	unsigned __int64 a3e8[1];
};

struct Localm18
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void FUN_1402f7b50(void*, unsigned __int64, unsigned int);
unsigned __int64 FUN_140e1cee0(unsigned __int64, Arg1*, void*);
unsigned int FUN_140e11730(Arg1*, unsigned __int64);
unsigned __int64 FUN_140e13f80(Arg1*);
void FUN_140e1bf80(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);
void FUN_140e1c270(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);

void FUN_140e1cbc0(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Localm18 kLocalm18;
	unsigned __int64 v1;
	v1 = auiArg3;
	if (!auiArg3)
	{
	FUN_1402f7b50(&kLocalm18, auiArg2, 0);
	unsigned __int64 r1 = FUN_140e1cee0(auiArg0, apArg1, &kLocalm18);
	Type2_8* v0 = (Type2_8*)kLocalm18.p8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	v1 = r1;
	}
	unsigned int r3 = FUN_140e11730(apArg1, v1);
	if (apArg1->a3e8[(int)((unsigned int)r3)] != auiArg2)
	{
	unsigned __int64 r4 = FUN_140e13f80(apArg1);
	if (r4 != auiArg2)
	{
	FUN_140e1bf80(auiArg0, apArg1, auiArg2, v1);
	return;
	}
	}
	FUN_140e1c270(auiArg0, apArg1, auiArg2, v1);
}
}   // namespace f4m_140e1cbc0

// @f4 0x140e1cc90
namespace f4m_140e1cc90 {
// src: PC_PDB_2019 0x140e1cc90

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSEquipSlot const* GetEquipSlot(TBO_InstanceData const* apData);

    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
};

class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(BGSEquipSlot const* apOther) const;
};

extern "C" __declspec(thread) BGSEquipSlot const* DAT_146a8c8c8;

class ActorEquipManager
{
public:
    bool IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const;
};

// src: PC_PDB_2019 0x140e1cc90
bool ActorEquipManager::IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const
{
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apForm);
    BGSEquipSlot const* pSlot = pEquipType ? pEquipType->GetEquipSlot(apData) : nullptr;

    if (DAT_146a8c8c8 && DAT_146a8c8c8->CheckForSlotConflict(pSlot))
        return true;

    return false;
}
}   // namespace f4m_140e1cc90

// @f4 0x140e1cd00
namespace f4m_140e1cd00 {
class Actor;
class ActorValueInfo;
class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;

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
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  int GetFormType() const { return formType; }
  bool IsFlag7() const { return (formFlags >> 7) & 1; }
};
class TESBoundObject : public TESForm {};

template <class T> static inline T *FormCast(TESForm *apForm) {
  return apForm && apForm->GetFormType() == T::kTypeID ? static_cast<T *>(apForm) : 0;
}

class TESObjectARMO : public TESBoundObject {
public:
  enum { kTypeID = 0x1d };
  bool Protects(const ActorValueInfo &arCondition, bool abOnly) const throw();
};
class TESObjectMISC : public TESBoundObject {
public:
  enum { kTypeID = 0x23 };
};
class TESObjectWEAP : public TESBoundObject {
public:
  enum { kTypeID = 0x2b };
  class InstanceData {
  public:
    char data[0x137];
    signed char type;
  };
};

class BGSKeywordForm {
public:
  static BGSKeywordForm *GetFormAsKeywordForm(TESForm *apForm) throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    long refCount;
    Stack *nextStack;
    ExtraDataList *extra;
    unsigned count;
    unsigned short flags;
    bool IsEquipped() const { return (flags >> 3) & 1; }
    bool HasKeyword(const BGSKeyword *apKeyword,
                    const BGSKeywordForm *apBaseKeywords) const throw();
  };
  TESBoundObject *object;
  Stack *stackData;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &arHandleID) const
      throw();
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned id;
  };
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor) throw();
const ActorValueInfo *GetInternalHeadCondition(Actor &arActor) throw();
}
namespace ActorUtils {
bool IsIncorrectHealObject(const TESBoundObject &arItemToEquip,
                           const Actor &arActor) throw();
}
extern BGSKeyword *FUN_1401e2a10() throw();
extern bool FUN_14008b240(const ExtraDataList *) throw();

extern BGSInventoryInterface *DAT_1458d4980;
extern Actor *DAT_1459d6fd0;
extern BGSKeyword *DAT_1459dc600;

class ActorEquipManager {
public:
  enum CanEquipResult {
    kOK,
    kFail,
    kMiscFlagged,
    kNeedPowerArmor,
    kPowerArmorBlocked,
    kEquipped,
    kBroken,
    kKeyword
  };
  CanEquipResult CanEquip(Actor &arActor,
                          const InventoryInterface::Handle &arhItem,
                          unsigned auiStackID);
};

// src: PC_PDB_2019 0x140e1cd00
ActorEquipManager::CanEquipResult
ActorEquipManager::CanEquip(Actor &arActor,
                            const InventoryInterface::Handle &arhItem,
                            unsigned auiStackID) {
  CanEquipResult result = kOK;
  const BGSInventoryItem *item = DAT_1458d4980->RequestInventoryItem(arhItem.id);
  if (item) {
    const BGSInventoryItem::Stack *stack = item->GetStackAt(auiStackID);
    if (stack && item->object && item->object->GetFormType() != 0x2c) {
      BGSKeywordForm *keywords = BGSKeywordForm::GetFormAsKeywordForm(item->object);
      bool inPowerArmor = PowerArmor::QActorInPowerArmor(arActor);
      if (stack->IsEquipped())
        result = kEquipped;
      else if (FUN_14008b240(stack->extra))
        result = kBroken;
      else if (&arActor == DAT_1459d6fd0 &&
               stack->HasKeyword(DAT_1459dc600, keywords))
        result = kKeyword;
      TESBoundObject *object = item->object;
      switch (item->object->GetFormType()) {
      case 0x1d: {
        TESObjectARMO *armor = FormCast<TESObjectARMO>(object);
        bool isFrame = stack->HasKeyword(FUN_1401e2a10(), keywords);
        if (!inPowerArmor) {
          if (isFrame)
            result = kNeedPowerArmor;
        } else if (!isFrame) {
          const ActorValueInfo *head = PowerArmor::GetInternalHeadCondition(arActor);
          if (head && armor->Protects(*head, true))
            result = kOK;
          else
            result = kPowerArmorBlocked;
        }
        break;
      }
      case 0x23: {
        TESObjectMISC *misc = FormCast<TESObjectMISC>(object);
        if (misc->GetFormType() == 0x23 && misc->IsFlag7())
          result = kMiscFlagged;
        break;
      }
      case 0x2b: {
        TESObjectWEAP *weapon = FormCast<TESObjectWEAP>(object);
        const TESObjectWEAP::InstanceData *data =
            reinterpret_cast<const TESObjectWEAP::InstanceData *>(
                weapon->GetBaseInstanceData());
        if (inPowerArmor && data && (data->type == -1 || data->type == 0))
          result = kPowerArmorBlocked;
        break;
      }
      case 0x30:
        if (ActorUtils::IsIncorrectHealObject(*object, arActor))
          result = kFail;
        break;
      }
    } else
      result = kFail;
  } else
    result = kFail;
  return result;
}
}   // namespace f4m_140e1cd00

// @f4 0x140e1cee0
namespace f4m_140e1cee0 {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

namespace MagicSystem {
enum SpellType { kSpell, kDisease, kPower, kLesserPower };
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

enum ENUM_FORM_ID { SPEL = 0x19, SCRL = 0x1a, ARMO = 0x1d, WEAP = 0x2b };

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class TESForm {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void Unk07() throw();
    virtual void Unk08() throw();
    virtual void Unk09() throw();
    virtual void Unk0A() throw();
    virtual void Unk0B() throw();
    virtual void Unk0C() throw();
    virtual void Unk0D() throw();
    virtual void Unk0E() throw();
    virtual void Unk0F() throw();
    virtual void Unk10() throw();
    virtual void Unk11() throw();
    virtual void Unk12() throw();
    virtual void Unk13() throw();
    virtual void Unk14() throw();
    virtual void Unk15() throw();
    virtual void Unk16() throw();
    virtual void Unk17() throw();
    virtual void Unk18() throw();
    virtual void Unk19() throw();
    virtual void Unk1A() throw();
    virtual void Unk1B() throw();
    virtual void Unk1C() throw();
    virtual void Unk1D() throw();
    virtual void Unk1E() throw();
    virtual void Unk1F() throw();
    virtual void Unk20() throw();
    virtual void Unk21() throw();
    virtual void Unk22() throw();
    virtual void Unk23() throw();
    virtual void Unk24() throw();
    virtual void Unk25() throw();
    virtual void Unk26() throw();
    virtual void Unk27() throw();
    virtual void Unk28() throw();
    virtual void Unk29() throw();
    virtual void Unk2A() throw();
    virtual void Unk2B() throw();
    virtual void Unk2C() throw();
    virtual void Unk2D() throw();
    virtual void Unk2E() throw();
    virtual void Unk2F() throw();
    virtual void Unk30() throw();
    virtual void Unk31() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void Unk34() throw();
    virtual void Unk35() throw();
    virtual void Unk36() throw();
    virtual void Unk37() throw();
    virtual void Unk38() throw();
    virtual void Unk39() throw();
    virtual void Unk3A() throw();
    virtual void Unk3B() throw();
    virtual void Unk3C() throw();
    virtual void Unk3D() throw();
    virtual void Unk3E() throw();
    virtual void Unk3F() throw();
    virtual void Unk40() throw();
    virtual void Unk41() throw();
    virtual void Unk42() throw();
    virtual void Unk43() throw();
    virtual void Unk44() throw();
    virtual void Unk45() throw();
    virtual void Unk46() throw();
    virtual void Unk47() throw();
    virtual void Unk48() throw();
    virtual void Unk49() throw();
    virtual void Unk4A() throw();
    virtual void Unk4B() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void Unk4E() throw();
    virtual void Unk4F() throw();
    virtual void Unk50() throw();
    virtual void Unk51() throw();
    virtual void Unk52() throw();
    virtual void Unk53() throw();
    virtual void Unk54() throw();
    virtual void Unk55() throw();
    virtual void Unk56() throw();
    virtual void Unk57() throw();
    virtual void Unk58() throw();
    virtual void Unk59() throw();
    virtual void Unk5A() throw();
    virtual void Unk5B() throw();
    virtual void Unk5C() throw();
    virtual void Unk5D() throw();
    virtual void Unk5E() throw();
    virtual void Unk5F() throw();
    virtual void Unk60() throw();
    virtual void Unk61() throw();
    virtual void Unk62() throw();
    virtual void Unk63() throw();
    virtual void Unk64() throw();
    virtual void Unk65() throw();
    virtual void Unk66() throw();
    ENUM_FORM_ID GetFormType() const throw() { return static_cast<ENUM_FORM_ID>(formType); }

    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class MagicItem : public TESForm {
public:
    virtual MagicSystem::SpellType GetSpellType() const throw();
};
class SpellItem : public MagicItem {};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
};

class BGSEquipSlot : public TESForm {
public:
    struct ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        BGSEquipSlot *operator[](unsigned int auiIndex) const throw() { return static_cast<BGSEquipSlot **>(data)[auiIndex]; }
    };
    ParentArray ParentSlotsA;
    unsigned int uiFlags;
};

class BGSEquipType : public BaseFormComponent {
public:
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const throw();
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) throw();
    BGSEquipSlot *pEquipSlot;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool TestBodyPartByIndex(BIPED_OBJECT aeIndex) const throw();
};

class TESObjectWEAPPrefix : public TESForm {
    char pad20[0xf0 - 0x20];
};
class TESObjectWEAP : public TESObjectWEAPPrefix, public BGSEquipType {};

class TESObjectARMOPrefix : public TESForm {
    char pad20[0x1e0 - 0x20];
};
class TESObjectARMO : public TESObjectARMOPrefix, public BGSBipedObjectForm {};

class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(const BGSObjectInstance &) throw();
    ~BGSObjectInstance() throw() {
        TBO_InstanceData *pdata = spInstanceData;
        if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
            delete pdata;
    }
};

class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot *apSlot) const throw();
};

class TESObjectREFR {
public:
    char refrData[0x300];
};
extern BIPED_OBJECT FUN_1403f5f00(TESObjectREFR *self) throw();

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot *GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const throw();
    AIProcess *currentProcess;
};

class ActorEquipManager {
protected:
    const BGSEquipSlot *GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x140e1cee0
const BGSEquipSlot *ActorEquipManager::GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem) {
    const BGSEquipSlot *pSlot = 0;
    switch (arItem.pObject->GetFormType()) {
    case WEAP:
        pSlot = static_cast<TESObjectWEAP *>(arItem.pObject)->GetEquipSlot(arItem.spInstanceData);
        break;
    case ARMO: {
        BIPED_OBJECT ePipboy = FUN_1403f5f00(apEquipper);
        if (static_cast<TESObjectARMO *>(arItem.pObject)->TestBodyPartByIndex(ePipboy))
            pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, arItem.spInstanceData);
        break;
    }
    case SPEL:
        if (static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kPower ||
            static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kLesserPower) {
            pSlot = apEquipper->GetMagicEquipSlot(MagicSystem::kOther);
            if (pSlot)
                break;
        }
    case SCRL:
        pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, 0);
        if (pSlot->ParentSlotsA.size > 1 && !(pSlot->uiFlags & 1)) {
            const BGSEquipSlot *pEquipSlot = pSlot;
            bool bEmpty = false;
            for (int i = pEquipSlot->ParentSlotsA.size - 1; i >= 0; --i) {
                pSlot = pEquipSlot->ParentSlotsA[i];
                bEmpty = !apEquipper->currentProcess->GetEquippedItem(pSlot).pObject;
                if (bEmpty)
                    break;
            }
            if (!bEmpty || pSlot == pEquipSlot)
                pSlot = pEquipSlot->ParentSlotsA[pEquipSlot->ParentSlotsA.size - 1];
        }
        break;
    }
    return pSlot;
}
}   // namespace f4m_140e1cee0
