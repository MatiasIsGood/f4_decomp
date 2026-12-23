// src/f4staging/f4blk_140660000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x140662020
namespace f4m_140662020 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140662020(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140662020

// @f4 0x140662080
namespace f4m_140662080 {
// FUN_140662080: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140662080;

class Checker_140662080 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140662080* a_item);  // 20
};

struct Callback_140662080 {
    bool*              result;   // 00
    Checker_140662080* checker;  // 08

    uint32_t FUN_140662080(void* a_key, Item_140662080* a_item);
};

uint32_t Callback_140662080::FUN_140662080(void* a_key, Item_140662080* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140662080

// @f4 0x1406620d0
namespace f4m_1406620d0 {
// BSTArray<EquippedItem, BSScrapArrayAllocator>::Add; adds one item and returns its index.  // src: PDB 1.10.155
extern "C" int FUN_140011500(void* array, const void* item);

// FUN_1406620d0  // src: PDB 1.10.155 (<lambda_b9c944ed12adca13f3e08d8c84a6d106>::operator())
__int64 FUN_1406620d0(void** arEquippedItem, const void* item) {
    FUN_140011500(*arEquippedItem, item);
    return 1;
}
}   // namespace f4m_1406620d0

// @f4 0x140662100
namespace f4m_140662100 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140662100(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140662100

// @f4 0x140662210
namespace f4m_140662210 {
struct ActorValueInfo {
    enum { Resistance = 4 };
    unsigned char formAndValueData[0x16c];
    unsigned flagBits : 24;
    unsigned percentage : 1;
    unsigned upperFlags : 7;
    unsigned valueType;
};

struct ActorValueRegistry {
    enum Builtin {
        Physical = 21, Poison = 49, Fire = 92, Electrical = 93, Frost = 94,
        RadiationIngestion = 96, RadiationExposure = 97, Energy = 99
    };
    ActorValueInfo* values[132];
};
ActorValueRegistry* FUN_14006b1f0();

struct ResistanceSettings {
    float damageFactor, damageBase;
    float armorFactor, armorBase, reductionExponent;
    float minReduction, maxReduction;
};

// Physical resistance settings.
extern float DAT_1437294b0, DAT_1437294c8, DAT_1437294e0, DAT_1437294f8, DAT_143729510, DAT_143729528, DAT_143729540;

// Fire resistance settings.
extern float DAT_143729558, DAT_143729570, DAT_143729588, DAT_1437295a0, DAT_1437295b8, DAT_1437295d0, DAT_1437295e8;

// Frost resistance settings.
extern float DAT_143729600, DAT_143729618, DAT_143729630, DAT_143729648, DAT_143729660, DAT_143729678, DAT_143729690;

// Energy resistance settings.
extern float DAT_1437296a8, DAT_1437296c0, DAT_1437296d8, DAT_1437296f0, DAT_143729708, DAT_143729720, DAT_143729738;

// Electrical resistance settings.
extern float DAT_143729750, DAT_143729768, DAT_143729780, DAT_143729798, DAT_1437297b0, DAT_1437297c8, DAT_1437297e0;

// Radiation resistance settings.
extern float DAT_1437297f8, DAT_143729810, DAT_143729828, DAT_143729840, DAT_143729858, DAT_143729870, DAT_143729888;

// Poison resistance settings.
extern float DAT_1437298a0, DAT_1437298b8, DAT_1437298d0, DAT_1437298e8, DAT_143729900, DAT_143729918, DAT_143729930;

bool FUN_140662210(const ActorValueInfo* value, ResistanceSettings* settings)
{
    bool found = false;
    if (!value->percentage && value->valueType == ActorValueInfo::Resistance) {
        found = true;
        if (value == FUN_14006b1f0()->values[ActorValueRegistry::Physical]) {
            settings->damageFactor = DAT_1437294b0;
            settings->damageBase = DAT_1437294c8;
            settings->armorFactor = DAT_1437294e0;
            settings->armorBase = DAT_1437294f8;
            settings->reductionExponent = DAT_143729510;
            settings->minReduction = DAT_143729540;
            settings->maxReduction = DAT_143729528;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::Fire]) {
            settings->damageFactor = DAT_143729558;
            settings->damageBase = DAT_143729570;
            settings->armorFactor = DAT_143729588;
            settings->armorBase = DAT_1437295a0;
            settings->reductionExponent = DAT_1437295b8;
            settings->minReduction = DAT_1437295e8;
            settings->maxReduction = DAT_1437295d0;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::Frost]) {
            settings->damageFactor = DAT_143729600;
            settings->damageBase = DAT_143729618;
            settings->armorFactor = DAT_143729630;
            settings->armorBase = DAT_143729648;
            settings->reductionExponent = DAT_143729660;
            settings->minReduction = DAT_143729690;
            settings->maxReduction = DAT_143729678;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::Energy]) {
            settings->damageFactor = DAT_1437296a8;
            settings->damageBase = DAT_1437296c0;
            settings->armorFactor = DAT_1437296d8;
            settings->armorBase = DAT_1437296f0;
            settings->reductionExponent = DAT_143729708;
            settings->minReduction = DAT_143729738;
            settings->maxReduction = DAT_143729720;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::Electrical]) {
            settings->damageFactor = DAT_143729750;
            settings->damageBase = DAT_143729768;
            settings->armorFactor = DAT_143729780;
            settings->armorBase = DAT_143729798;
            settings->reductionExponent = DAT_1437297b0;
            settings->minReduction = DAT_1437297e0;
            settings->maxReduction = DAT_1437297c8;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::RadiationIngestion] ||
                   value == FUN_14006b1f0()->values[ActorValueRegistry::RadiationExposure]) {
            settings->damageFactor = DAT_1437297f8;
            settings->damageBase = DAT_143729810;
            settings->armorFactor = DAT_143729828;
            settings->armorBase = DAT_143729840;
            settings->reductionExponent = DAT_143729858;
            settings->minReduction = DAT_143729888;
            settings->maxReduction = DAT_143729870;
        } else if (value == FUN_14006b1f0()->values[ActorValueRegistry::Poison]) {
            settings->damageFactor = DAT_1437298a0;
            settings->damageBase = DAT_1437298b8;
            settings->armorFactor = DAT_1437298d0;
            settings->armorBase = DAT_1437298e8;
            settings->reductionExponent = DAT_143729900;
            settings->minReduction = DAT_143729930;
            settings->maxReduction = DAT_143729918;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace f4m_140662210

// @f4 0x140662680
namespace f4m_140662680 {
// The float combiner.  src: traced callee
extern "C" float FUN_140662580(void* p0, float value, void* p20);

// The argument object.  src: reasoned name
struct ArgObject {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;   // +0x1a
    uint8_t m_pad01b[5];
    void* m_pField20;     // +0x20
};

// The accumulator object.  src: reasoned name
struct Accumulator {
    void* m_pField0;   // +0x00
    float* m_pField8;  // +0x08
};

// Combines the float into the accumulator.  src: reasoned name
uint32_t FUN_140662680(Accumulator* self, ArgObject* arg, float value)
{
    if (arg && arg->m_ucKind1a == 0xc) {
        float result = value;
        if (arg->m_pField20)
            result = FUN_140662580(self->m_pField0, value, arg->m_pField20);

        float* pOut = self->m_pField8;
        *pOut += result;
    }
    return 1;
}
}   // namespace f4m_140662680

// @f4 0x140662740
namespace f4m_140662740 {
uint64_t FUN_14006b1f0();

uint8_t FUN_140662740(uint64_t argument1,int64_t argument2)



{

  int64_t value1;

  

  value1 = FUN_14006b1f0();

  if (*(int64_t *)(value1 + 0x1f8) != argument2) {

    value1 = FUN_14006b1f0();

    if (*(int64_t *)(value1 + 0x118) != argument2) {

      value1 = FUN_14006b1f0();

      if (*(int64_t *)(value1 + 0x328) != argument2) {

        value1 = FUN_14006b1f0();

        if (*(int64_t *)(value1 + 0x330) != argument2) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace f4m_140662740

// @f4 0x1406627a0
namespace f4m_1406627a0 {
uint64_t FUN_14006b1f0();

uint8_t FUN_1406627a0(int64_t argument1)



{

  int64_t value1;

  

  value1 = FUN_14006b1f0();

  if (*(int64_t *)(value1 + 0x1f8) != argument1) {

    value1 = FUN_14006b1f0();

    if (*(int64_t *)(value1 + 0x118) != argument1) {

      value1 = FUN_14006b1f0();

      if (*(int64_t *)(value1 + 0x328) != argument1) {

        value1 = FUN_14006b1f0();

        if (*(int64_t *)(value1 + 0x330) != argument1) {

          return 0;

        }

      }

    }

  }

  return 1;

}
}   // namespace f4m_1406627a0

// @f4 0x140662830
namespace f4m_140662830 {
typedef float (*MemberCallback140662830_27)(uint64_t, uint64_t);

uint64_t FUN_140662830(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2 + 0x100);
    if (!(value61 == 0)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value61 != value211)) {
            const uint64_t value271 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value271 + 0x58);
            const float callResult391 = (*reinterpret_cast<const MemberCallback140662830_27*>(value311 + 0x8))((value271 + 0x58), value61);
            if (!(callResult391 > _mm_cvtss_f32(_mm_setzero_ps()))) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg1);
                *reinterpret_cast<uint8_t*>(value501) = 1;
            }
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value611 = *reinterpret_cast<const uint8_t*>(value561);
    return static_cast<uint8_t>(value611 == static_cast<uint8_t>(0));
}
}   // namespace f4m_140662830

// @f4 0x140662890
namespace f4m_140662890 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140662890(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140662890

// @f4 0x140662910
namespace f4m_140662910 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140662910(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140662910

// @f4 0x1406629a0
namespace f4m_1406629a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406629a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406629a0

// @f4 0x1406629c0
namespace f4m_1406629c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406629c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406629c0

// @f4 0x140662a30
namespace f4m_140662a30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140662a30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140662a30

// @f4 0x140662a80
namespace f4m_140662a80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140662a80(ManagedObject* const& object)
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
}   // namespace f4m_140662a80

// @f4 0x140662b00
namespace f4m_140662b00 {
class TESForm;
class FormEntryArray;

struct FormEntry140662b00 {
    TESForm* form;
};

struct FormTypeCollector140662b00 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140662b00* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140662b00(FormTypeCollector140662b00* collector, const FormEntry140662b00& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140662b00

// @f4 0x140662b40
namespace f4m_140662b40 {
void FUN_1400115b0(void* apArg1);

int FUN_140662b40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140662b40

// @f4 0x140662bd0
namespace f4m_140662bd0 {
// The object the counter lives on.  src: reasoned name
struct CountHolder
{
    int* m_pCounter;   // +0x00
    void* m_pField8;   // +0x08
    void* m_pField10;  // +0x10
};

// The candidate that is checked.  src: reasoned name
struct CountCandidate
{
    char pad0[0x100];
    void* m_pField100;  // +0x100
};

bool FUN_140df7870(void* aField8, void* aCandidate);

// Counts the candidate when it is the current one.  src: reasoned name
bool FUN_140662bd0(CountHolder* self, CountCandidate* aCandidate)
{
    void* candidate = aCandidate->m_pField100;
    if (candidate)
    {
        if (candidate == *(void**)self->m_pField10)
        {
            if (FUN_140df7870(self->m_pField8, candidate))
                ++*self->m_pCounter;
        }
    }
    return true;
}
}   // namespace f4m_140662bd0

// @f4 0x140662c30
namespace f4m_140662c30 {
uint64_t FUN_14006b1f0();
uint64_t FUN_140df7870(uint64_t, uint64_t);

uint8_t FUN_140662c30(uint64_t *argument1,int64_t argument2)

{
  int64_t value1;
  char value2;
  int64_t value3;
  
  value1 = *(int64_t *)(argument2 + 0x100);
  if (value1 != 0) {
    value3 = FUN_14006b1f0();
    if ((((*(int64_t *)(value3 + 0x1f8) != value1) &&
         (value3 = FUN_14006b1f0(), *(int64_t *)(value3 + 0x118) != value1)) &&
        (value3 = FUN_14006b1f0(), *(int64_t *)(value3 + 0x328) != value1)) &&
       (value3 = FUN_14006b1f0(), *(int64_t *)(value3 + 0x330) != value1)) {
      return static_cast<uint8_t>(1);
    }
    value2 = (char)(FUN_140df7870((uint64_t)(argument1[1]),(uint64_t)(value1)));
    if (value2 != '\0') {
      *(int *)*argument1 = *(int *)*argument1 + 1;
    }
  }
  return static_cast<uint8_t>(1);
}
}   // namespace f4m_140662c30

// @f4 0x140662cd0
namespace f4m_140662cd0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140662cd0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140662cd0

// @f4 0x140662e80
namespace f4m_140662e80 {
void FUN_140662eb0(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. FUN_140662eb0 with kind 0x2B and the address of a pointer to the second argument.
void FUN_140662e80(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    FUN_140662eb0(owner, 0x2b, &pointer);
}
}   // namespace f4m_140662e80

// @f4 0x140662fa0
namespace f4m_140662fa0 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140662eb0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140662fa0(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140662eb0(process, 0x2b, &slot);
}
}   // namespace f4m_140662fa0

// @f4 0x140662fc0
namespace f4m_140662fc0 {
struct Form_140662fc0
{
    uint8_t unk00[0x1a];                
    uint8_t formType;                   
    uint8_t unk1b[5];                   
    void* ptr;                          
};

struct ElementPair_140662fc0
{
    Form_140662fc0* object;             
    uint32_t valueBits;                 
};

struct PairArray_140662fc0
{
    ElementPair_140662fc0* data;        
    uint8_t unk08[8];                   
    uint32_t count;                     
};

struct Context_140662fc0
{
    void* unk00;                        
    float* total;                       
};

extern "C" float FUN_140662580(void* target, float value, void* data);

void FUN_140662fc0(Context_140662fc0* context, PairArray_140662fc0* array)
{
    if (!array)
        return;

    ElementPair_140662fc0* end = 0;
    ElementPair_140662fc0* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }

    for (ElementPair_140662fc0* pair = begin; pair != end; ++pair)
    {
        uint32_t valueBits = pair->valueBits;
        Form_140662fc0* form = pair->object;
        if (form && form->formType == 0xc)
        {
            void* ptr = form->ptr;
            float value;
            if (ptr)
                value = FUN_140662580(context->unk00, *(float*)&valueBits, ptr);
            else
                value = *(float*)&valueBits;
            *context->total = value + *context->total;
        }
    }
}
}   // namespace f4m_140662fc0
