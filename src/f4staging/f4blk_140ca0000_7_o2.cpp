// src/f4staging/f4blk_140ca0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x140ca7020
namespace f4m_140ca7020 {
// FUN_140ca7020: when the character is eligible and has a free controller, tries to move it to
// its current position scaled into world units; on failure flags it (0x20000) and returns
// false. Returns true in every other case.

extern __m128 DAT_145a6bc00;

struct MoveFlags
{
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct MoveController
{
    int FUN_1416a60d0();
};

class MovableCharacter
{
public:
    bool FUN_140ca7020();
    bool FUN_140d71a40();
    MovableCharacter* FUN_140d73a00();
    bool FUN_141d98730(__m128* a_position, MoveFlags* a_flags, int a_unk);

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __m128* GetPosition(__m128* a_out, bool a_world);

    unsigned char pad08[0x298];
    MoveController controller;
    unsigned char pad2a1[0x5f];
    unsigned int flags;
};

bool MovableCharacter::FUN_140ca7020()
{
    if (FUN_140d71a40()) {
        MovableCharacter* actor = FUN_140d73a00();
        if (actor && actor->controller.FUN_1416a60d0() == 0) {
            MoveFlags moveFlags;
            moveFlags.a = 0;
            moveFlags.b = 0;
            moveFlags.c = 1;
            moveFlags.d = 1;
            moveFlags.e = 0;
            __m128 position;
            actor->GetPosition(&position, true);
            __m128 scaled = _mm_mul_ps(DAT_145a6bc00, position);
            if (!actor->FUN_141d98730(&scaled, &moveFlags, 0)) {
                actor->flags |= 0x20000;
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140ca7020

// @f4 0x140ca7130
namespace f4m_140ca7130 {
class TESForm;
class Actor;
class ExtraDataList;

class TBO_InstanceData {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  volatile long uiRefCount;
  char cData[0x48];
  unsigned short usRating;
};

class TESObjectARMO {
public:
  void *vtbl;
  char cFormData[0x12];
  unsigned char cFormType;
  char cArmorData[0x289];
  unsigned short usRating;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    char cRefCount[0x10];
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    ExtraDataList *GetExtra() const { return spExtra; }
    bool IsEquipped() const { return (usFlags & 7) != 0; }
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
  template <class Visitor> void VisitStacks(Visitor &arVisitor) const {
    const Stack *pStack = spStackData;
    bool bMore;
    do {
      if (!pStack)
        break;
      bMore = arVisitor(pStack);
      pStack = pStack->spNextStack;
    } while (bMore);
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pData = spInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      pData->DeleteThis(1);
  }
};

extern const BGSInventoryItem::Stack *FUN_1401a7c70(const BGSInventoryItem *self, unsigned int auiIndex) throw();
extern TBO_InstanceData *FUN_14008a430(const ExtraDataList *self) throw();
extern float FUN_14008b320(const ExtraDataList *self) throw();
extern float FUN_140665150(float afItemHealth, const TESObjectARMO *apArmor, const TBO_InstanceData *apData) throw();
extern bool FUN_140560d00(int aeEntryPoint, Actor *apActor, ...) throw();

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
  virtual bool ShouldVisit(const TESObjectARMO *apArmor);
  virtual void PostVisit(const TESObjectARMO *apArmor);
  bool CallShouldVisit(const TESObjectARMO *apArmor) throw() { return ShouldVisit(apArmor); }
  void CallPostVisit(const TESObjectARMO *apArmor) throw() { PostVisit(apArmor); }
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem, unsigned int auiStackID);

  const Actor &rActor;
  float fRating;
  float fArmorPerks;
  bool bCheckEquipped;
};

// src: PC_PDB_2019 0x140ca7130
BSContainer::ForEachResult ArmorRatingVisitorBase::operator()(const BGSInventoryItem &arItem,
                                                              unsigned int auiStackID) {
  TESObjectARMO *pArmor = arItem.pObject;
  if (pArmor && pArmor->cFormType == 0x1d && CallShouldVisit(pArmor)) {
    const BGSInventoryItem::Stack *pcurrentStack = 0;
    if (auiStackID == 0xFFFFFFFF) {
      auto kFindStack = [&](const BGSInventoryItem::Stack *apStack) -> bool {
        pcurrentStack = (!bCheckEquipped || apStack->IsEquipped()) ? apStack : 0;
        return pcurrentStack == 0;
      };
      arItem.VisitStacks(kFindStack);
    } else {
      pcurrentStack = FUN_1401a7c70(&arItem, auiStackID);
    }
    TBO_InstanceData *pData = pcurrentStack ? FUN_14008a430(pcurrentStack->spExtra) : 0;
    float fvalue = -1.0f;
    ExtraDataList *pExtra = arItem.spStackData->spExtra;
    float fHealth = FUN_14008b320(pExtra);
    float fBonus = FUN_140665150(fHealth > 1.0f ? fHealth : 1.0f, pArmor, FUN_14008a430(pExtra));
    float fRaw = ((pData ? pData->usRating : pArmor->usRating) + fBonus) * fArmorPerks;
    float fRounded = (float)(int)fRaw;
    fvalue = fRounded - fRaw >= 0.0f ? fRounded : fRounded + 1.0f;
    Actor *pActor = const_cast<Actor *>(&rActor);
    BGSObjectInstance instance((TESForm *)pArmor, FUN_14008a430(arItem.spStackData->GetExtra()));
    FUN_140560d00(0x55, pActor, &instance, &fvalue);
    fRating += fvalue;
    CallPostVisit(pArmor);
  }
  return BSContainer::kContinue;
}
}
}   // namespace f4m_140ca7130

// @f4 0x140ca7340
namespace f4m_140ca7340 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ca7340(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140ca7340

// @f4 0x140ca7370
namespace f4m_140ca7370 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140ca7370(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140ca7370

// @f4 0x140ca73b0
namespace f4m_140ca73b0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ca73b0(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[58](arg1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            char* value4 = *reinterpret_cast<char**>((value3 + 0x50));
            uint8_t result5 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value3 + 0x50)))[1]((value3 + 0x50), arg1, 0);
            if (result5 != 0) {
                char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
                *reinterpret_cast<char**>(value6) = arg1;
            }
        }
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value10 = *reinterpret_cast<char**>(value9);
    bool value11 = value10 == 0;
    return value11;
}
}   // namespace f4m_140ca73b0

// @f4 0x140ca7560
namespace f4m_140ca7560 {
class Handler_140ca7560
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Apply(void* target, float amount);
};

struct Source_140ca7560
{
    char pad00[0x20];
    void* target; // +0x20

    void* QTarget() const;
};

inline void* Source_140ca7560::QTarget() const
{
    return target;
}

struct Manager_140ca7560
{
    char pad00[0x58];
    Handler_140ca7560 handler; // +0x58
};

struct Owner_140ca7560
{
    Manager_140ca7560* manager; // +0x0

    int operator()(Source_140ca7560* apDamageType, int aiValue);
};

// src: PC_PDB_2019 0x140ca7560
int Owner_140ca7560::operator()(Source_140ca7560* apDamageType, int aiValue)
{
    void* target = apDamageType ? apDamageType->QTarget() : NULL;
    if (target && aiValue)
        manager->handler.Apply(target, (float)aiValue);
    return true;
}
}   // namespace f4m_140ca7560

// @f4 0x140ca75b0
namespace f4m_140ca75b0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140ca75b0(char* arg0, char* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    float value2 = *reinterpret_cast<float*>((arg1 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg1);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*, char*, float, void*)>((value1 + 0x58)))[5]((value1 + 0x58), value3, value2, arg3);
    return 1;
}
}   // namespace f4m_140ca75b0

// @f4 0x140ca7600
namespace f4m_140ca7600 {
extern "C" bool FUN_140ca9f90(void* self, void* arg);
extern "C" void FUN_140e1c390(void* a, void* b, void* c, bool d, bool e);
extern "C" void* DAT_1459d75c8;

struct Cls_140ca7600 {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t FUN_140ca7600(Cls_140ca7600* self, void* arg)
{
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x10);
    void* rdx = self->unk00;
    if (FUN_140ca9f90(rdi, rdx)) {
        FUN_140e1c390(DAT_1459d75c8, self->unk08, rdi, true, false);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140ca7600

// @f4 0x140ca7670
namespace f4m_140ca7670 {
struct Resolver_140ca7670;

struct Node_140ca7670
{
    virtual void unk00();
    virtual void unk08();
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
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual Resolver_140ca7670* unk2b8();

    uint8_t unk08Bytes[0x12];        
    uint8_t kind;                    
};

struct Context_140ca7670
{
    Node_140ca7670* node;            
};

struct Source_140ca7670
{
    void* unk00;                     
};

struct Info_140ca7670
{
    void* unk00;                     
    union {
        uint16_t unk08;              
        void* unk08Ptr;              
    };
    Node_140ca7670* unk10;           
    void* unk18;                     
};

struct Resolver_140ca7670
{
    uint64_t unk00[7];               
    void* unk38;                     
    uint64_t unk40[0xf];             
    void* unkB8;                     
};

void FUN_1401a96e0(Context_140ca7670* context, Info_140ca7670* info);
Resolver_140ca7670* FUN_1401a61f0(Context_140ca7670* context, uint16_t index);
void FUN_140ca8dd0(Info_140ca7670* info, void* target);
void FUN_140ca8e90(Info_140ca7670* info, void* target);

int FUN_140ca7670(Source_140ca7670* source, Context_140ca7670* context)
{
    Node_140ca7670* node = context->node;
    if (node == 0)
        return 1;

    Info_140ca7670 info;
    bool flag;

    uint8_t kind = node->kind;
    if (kind == 0x1d)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        FUN_1401a96e0(context, &info);

        Resolver_140ca7670* __restrict resolved = FUN_1401a61f0(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            FUN_140ca8dd0(&info, resolved->unk38);
        }
    }
    else if (kind == 0x2b)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        FUN_1401a96e0(context, &info);

        Resolver_140ca7670* __restrict resolved = FUN_1401a61f0(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            FUN_140ca8e90(&info, resolved->unkB8);
        }
    }

    return 1;
}
}   // namespace f4m_140ca7670

// @f4 0x140ca7860
namespace f4m_140ca7860 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca7860(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca7860

// @f4 0x140ca78e0
namespace f4m_140ca78e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ca78e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca78e0

// @f4 0x140ca7990
namespace f4m_140ca7990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca7990(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca7990

// @f4 0x140ca79e0
namespace f4m_140ca79e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ca79e0(ManagedObject* const& object)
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
}   // namespace f4m_140ca79e0

// @f4 0x140ca7a60
namespace f4m_140ca7a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ca7a60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca7a60

// @f4 0x140ca7a80
namespace f4m_140ca7a80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ca7a80(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca7a80

// @f4 0x140ca7b20
namespace f4m_140ca7b20 {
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
int FUN_140ca7b20(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ca7b20

// @f4 0x140ca7b60
namespace f4m_140ca7b60 {
void FUN_1400115b0(void* apArg1);

int FUN_140ca7b60(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140ca7b60

// @f4 0x140ca7b90
namespace f4m_140ca7b90 {
uint64_t FUN_1401a6c20(uint64_t, uint32_t);
uint64_t FUN_1401a61f0(uint64_t, uint32_t);
uint64_t FUN_140ca8d60(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140ca7b90_49)(uint64_t);

uint32_t FUN_140ca7b90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = FUN_1401a6c20(arg2, 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value381 == 0)) {
            const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value381 + 0x1a);
            if (!(value461 != 0x1d)) {
                const uint64_t callResult571 = FUN_1401a61f0(arg2, 0);
                if (callResult571 != 0) {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult571 + 0x30);
                    const uint64_t callResult911 = FUN_140ca8d60(value301, value841);
                } else {
                    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value381);
                    const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback140ca7b90_49*>(value671 + 0x2b8))(value381);
                    if (!(callResult731 == 0)) {
                        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x30);
                        const uint64_t callResult911 = FUN_140ca8d60(value301, value841);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ca7b90

// @f4 0x140ca7c30
namespace f4m_140ca7c30 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140ca9a60(void*, void*);
int FUN_140ca7c30(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140ca9a60(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140ca7c30

// @f4 0x140ca7ca0
namespace f4m_140ca7ca0 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t FUN_140ca7ca0(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7ca0

// @f4 0x140ca7d30
namespace f4m_140ca7d30 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t FUN_140ca7d30(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7d30

// @f4 0x140ca7db0
namespace f4m_140ca7db0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140ca7670(void*, void*);
int FUN_140ca7db0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140ca7670(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140ca7db0

// @f4 0x140ca7ea0
namespace f4m_140ca7ea0 {
struct Form_140ca7ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ca7ea0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140ca7ea0** form);

struct Functor_140ca7ea0
{
    const uint8_t* formType;
    Collector_140ca7ea0** collector;

    uint32_t operator()(Form_140ca7ea0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140ca7ea0(Functor_140ca7ea0* self, Form_140ca7ea0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ca7ea0

// @f4 0x140ca7f30
namespace f4m_140ca7f30 {
extern "C" void* FUN_140caa6e0(void* self);

struct Node_140ca7f30 {
    void* unk00;
    float unk08;
};

extern "C" uint32_t FUN_140ca7f30(void* self, void* arg, float value)
{
    Node_140ca7f30* node = static_cast<Node_140ca7f30*>(FUN_140caa6e0(self));
    if (node != nullptr) {
        node->unk08 = value;
        node->unk00 = arg;
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace f4m_140ca7f30

// @f4 0x140ca7f70
namespace f4m_140ca7f70 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140ca7f70: hash a 64-bit value with the supplied seed.
uint32_t FUN_140ca7f70(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140ca7f70

// @f4 0x140ca7f90
namespace f4m_140ca7f90 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t FUN_140ca7f90(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    FUN_141b10830(&hash, *source, seed);
    return hash;
}
}   // namespace f4m_140ca7f90

// @f4 0x140ca7fb0
namespace f4m_140ca7fb0 {
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSObjectInstance; operator= is out of line, FUN_1402f7c20)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: RTTI (EquippedItemData)
class EquippedItemData : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    NiPointer<EquippedItemData> data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiCount);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->capacity;
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }

    // Copies the items into arDestArray, assigning over the items it already has.
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.Reserve(size))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                if (uiIndex < uiDestSize)
                    arDestArray.GetData()[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x140ca7fb0
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator>&) const;
}   // namespace f4m_140ca7fb0
