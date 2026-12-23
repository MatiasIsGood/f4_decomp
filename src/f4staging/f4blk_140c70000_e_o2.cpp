// src/f4staging/f4blk_140c70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x140c7e000
namespace f4m_140c7e000 {
class WeaponEnchantmentController;

bool FUN_140c7e000(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e000

// @f4 0x140c7e010
namespace f4m_140c7e010 {
class WeaponEnchantmentController;

bool FUN_140c7e010(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e010

// @f4 0x140c7e020
namespace f4m_140c7e020 {
class WeaponEnchantmentController;

bool FUN_140c7e020(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e020

// @f4 0x140c7e030
namespace f4m_140c7e030 {
class WeaponEnchantmentController;

bool FUN_140c7e030(const WeaponEnchantmentController*)
{
    return true;
}
}   // namespace f4m_140c7e030

// @f4 0x140c7e040
namespace f4m_140c7e040 {
class WeaponEnchantmentController;

bool FUN_140c7e040(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e040

// @f4 0x140c7e050
namespace f4m_140c7e050 {
class WeaponEnchantmentController;

bool FUN_140c7e050(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e050

// @f4 0x140c7e060
namespace f4m_140c7e060 {
class WeaponEnchantmentController;

bool FUN_140c7e060(const WeaponEnchantmentController*)
{
    return false;
}
}   // namespace f4m_140c7e060

// @f4 0x140c7e070
namespace f4m_140c7e070 {
struct Object;
class Type1_28;
struct Result0;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual Result0* V4();
};

struct Result0
{
	char pad00[0x134];
	unsigned short u134;
};



unsigned char FUN_140c7e070(Object* apThis)
{
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	Result0* r0 = v0->V4();
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u134)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140c7e070

// @f4 0x140c7e0b0
namespace f4m_140c7e0b0 {
typedef uint64_t code_t(...);

extern void* DAT_1459d6fd0;
extern int DAT_1458e2998;
extern "C" uint64_t FUN_1403fe540(uint64_t, uint64_t, uint64_t);
extern "C" uint64_t FUN_140dffd00(uint64_t, uint64_t, uint32_t);
extern "C" uint64_t FUN_140e11710(uint64_t, uint64_t);
extern "C" uint64_t FUN_140e70ef0(uint64_t, uint64_t, uint64_t, int);
extern "C" uint64_t FUN_140e70f50(uint64_t, uint64_t);
extern "C" uint64_t FUN_14281cc40(uint64_t);

void FUN_140c7e0b0(int64_t a1)
{
  uint32_t u4;
  uint64_t u9;
  uint64_t u6;
  uint64_t u8;
  uint64_t *pu7;
  int64_t *pl8;
  int64_t l2;
  int64_t l10;
  int64_t *pl11;
  int iFirstPerson;
  uint64_t *sp;
  uint8_t h8 [8];
  struct { uint8_t m0[8]; uint64_t * m8; } s18;

  u4 = (uint32_t)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8)));
  u9 = *(uint64_t *)(a1 + 0x10);
  u6 = FUN_140e11710(u9,u4);
  pu7 = (uint64_t *)FUN_1403fe540(u9,(uint64_t)(h8),u6);
  pl8 = (int64_t *)FUN_140dffd00(u9,(uint64_t)(s18.m0),*(uint32_t *)pu7);
  iFirstPerson = 1;
  l2 = *pl8;
  sp = s18.m8;
  if (sp != (uint64_t *)0x0) {
    if (_InterlockedDecrement((long *)(sp + 1)) == 0) {
      (**(code_t **)*sp)(sp,iFirstPerson);
    }
  }
  if (l2 == 0) {
    return;
  }
  pl8 = *(int64_t **)(a1 + 0x10);
  l10 = pl8[0x60];
  if ((pl8 != (int64_t *)DAT_1459d6fd0) || ((char)((**(code_t **)(*pl8 + 0x470))(pl8)) != '\0')) {
    iFirstPerson = 0;
  }
  *(uint8_t *)(a1 + 0x38) = (uint8_t)iFirstPerson;
  if ((*(char *)(l2 + 0x2cf) == '\a') || ((int)((**(code_t **)(**(int64_t **)(a1 + 8) + 0xb0))(*(int64_t **)(a1 + 8))) == 0)) {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)FUN_140e70f50(l10,u8);
  }
  else {
    u8 = (**(code_t **)(**(int64_t **)(a1 + 0x10) + 0x508))(*(int64_t **)(a1 + 0x10),*(uint8_t *)(a1 + 0x38));
    pl8 = (int64_t *)FUN_140e70ef0(l10,*(uint64_t *)(a1 + 0x10),u8,DAT_1458e2998);
  }
  if (pl8 == (int64_t *)0x0) {
    return;
  }
  l10 = (**(code_t **)(*pl8 + 0x20))(pl8);
  if (l10 == 0) {
    return;
  }
  if (*(short *)(l10 + 0x134) == 0) {
    return;
  }
  if ((*(uint8_t *)(*(int64_t *)(a1 + 0x18) + 0xeb) & 1) != 0) {
    pl11 = (int64_t *)FUN_14281cc40((uint64_t)(pl8));
    if (pl11 != (int64_t *)0x0) {
      pl8 = pl11;
    }
  }
  else {
    pl8 = (int64_t *)(*(int64_t *)(*(int64_t *)(l10 + 0x128)));
  }
  ((int64_t **)a1)[5] = pl8;
  ((int64_t **)a1)[6] = (int64_t *)(l2);
  return;
}
}   // namespace f4m_140c7e0b0

// @f4 0x140c7e220
namespace f4m_140c7e220 {
// The destructor of ReferenceEffectController: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
};

ReferenceEffectController::~ReferenceEffectController()
{
}
}   // namespace f4m_140c7e220

// @f4 0x140c7e240
namespace f4m_140c7e240 {
// A global singleton pointer.
extern void* DAT_145aa4388;

// Returns the singleton stored at DAT_145aa4388.
void* FUN_140c7e240()
{
    return DAT_145aa4388;
}
}   // namespace f4m_140c7e240

// @f4 0x140c7e250
namespace f4m_140c7e250 {
void FUN_1406555b0();

void FUN_140c7e250(void)
{
    FUN_1406555b0();
    return;
}
}   // namespace f4m_140c7e250

// @f4 0x140c7e260
namespace f4m_140c7e260 {
class SkyEffectController;

int FUN_140c7e260(const SkyEffectController*)
{
    return 0;
}
}   // namespace f4m_140c7e260

// @f4 0x140c7e270
namespace f4m_140c7e270 {
class SkyEffectController;

bool FUN_140c7e270(const SkyEffectController*)
{
    return false;
}
}   // namespace f4m_140c7e270

// @f4 0x140c7e280
namespace f4m_140c7e280 {
class SkyEffectController;

bool FUN_140c7e280(const SkyEffectController*)
{
    return true;
}
}   // namespace f4m_140c7e280

// @f4 0x140c7e290
namespace f4m_140c7e290 {
void FUN_1406555e0();

void FUN_140c7e290(void)
{
    FUN_1406555e0();
    return;
}
}   // namespace f4m_140c7e290

// @f4 0x140c7e2a0
namespace f4m_140c7e2a0 {
extern void FUN_140655540(void* value);

void FUN_140c7e2a0(void*, void* value)
{
    FUN_140655540(value);
}
}   // namespace f4m_140c7e2a0

// @f4 0x140c7e2b0
namespace f4m_140c7e2b0 {
extern void* DAT_145aa4378;

void* FUN_140c7e2b0()
{
    return DAT_145aa4378;
}
}   // namespace f4m_140c7e2b0

// @f4 0x140c7e2c0
namespace f4m_140c7e2c0 {
void* FUN_140c7e2c0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140c7e2c0

// @f4 0x140c7e2d0
namespace f4m_140c7e2d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c7e2d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c7e2d0

// @f4 0x140c7e300
namespace f4m_140c7e300 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c7e300(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c7e300

// @f4 0x140c7e3b0
namespace f4m_140c7e3b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7e3b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e3b0

// @f4 0x140c7e430
namespace f4m_140c7e430 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7e430(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e430

// @f4 0x140c7e4b0
namespace f4m_140c7e4b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7e4b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7e4b0

// @f4 0x140c7e540
namespace f4m_140c7e540 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7e540(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7e540

// @f4 0x140c7e590
namespace f4m_140c7e590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7e590(ManagedObject* const& object)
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
}   // namespace f4m_140c7e590

// @f4 0x140c7e610
namespace f4m_140c7e610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c7e610(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7e610

// @f4 0x140c7e630
namespace f4m_140c7e630 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c7e630(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7e630

// @f4 0x140c7e680
namespace f4m_140c7e680 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7e680 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7e680 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7e680* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c7e680* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c7e680(void* context, Entry140c7e680** item)
{
    EntryManager140c7e680* manager = DAT_1458cd0a0;
    Entry140c7e680* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7e680

// @f4 0x140c7e6d0
namespace f4m_140c7e6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7e6d0(ManagedObject* const& object)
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
}   // namespace f4m_140c7e6d0

// @f4 0x140c7e750
namespace f4m_140c7e750 {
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
int FUN_140c7e750(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c7e750

// @f4 0x140c7e790
namespace f4m_140c7e790 {
void FUN_1400115b0(void* apArg1);

int FUN_140c7e790(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c7e790

// @f4 0x140c7e7d0
namespace f4m_140c7e7d0 {
struct Form_140c7e7d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c7e7d0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140c7e7d0** form);

struct Functor_140c7e7d0
{
    const uint8_t* formType;
    Collector_140c7e7d0** collector;

    uint32_t operator()(Form_140c7e7d0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140c7e7d0(Functor_140c7e7d0* self, Form_140c7e7d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c7e7d0

// @f4 0x140c7e800
namespace f4m_140c7e800 {
// src: RTTI
class TESEffectShader : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESEffectShader; returns whether the read worked.
bool FUN_140c7e800(Reader* reader, TESEffectShader** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESEffectShader*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140c7e800

// @f4 0x140c7e860
namespace f4m_140c7e860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVReferenceEffectController@@)
class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController() {}
};

// src: RTTI (.?AVWeaponEnchantmentController@@)
class WeaponEnchantmentController : public ReferenceEffectController {
public:
    virtual ~WeaponEnchantmentController() {}
};

// src: RTTI (slot 0 of WeaponEnchantmentController's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WeaponEnchantmentController* object, unsigned int flags)
{
    object->WeaponEnchantmentController::~WeaponEnchantmentController();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c7e860

// @f4 0x140c7e8f0
namespace f4m_140c7e8f0 {
struct ListNode {
    void* item;
    ListNode* next;
};

void FUN_140656d60(ListNode* node);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void FUN_140c7e8f0(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            FUN_140656d60(second);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        FUN_140656d60(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_140c7e8f0

// @f4 0x140c7ea20
namespace f4m_140c7ea20 {
struct Object;

struct Object
{
	char pad00[0x68];
	unsigned __int64 u68;
};

void FUN_140c7e8f0(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140c7ea20(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u68;
	if (v0)
	{
	FUN_140c7e8f0(v0, &auiArg1, 0, 0);
	}
}
}   // namespace f4m_140c7ea20

// @f4 0x140c7eaf0
namespace f4m_140c7eaf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7eaf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7eaf0

// @f4 0x140c7eb40
namespace f4m_140c7eb40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7eb40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7eb40

// @f4 0x140c7eb90
namespace f4m_140c7eb90 {
extern "C" void FUN_140c4e360(void* self);
extern "C" void* FUN_14006d350(void* self);
extern "C" void* DAT_142d31bd8;

extern "C" void* FUN_140c7eb90(void* self, void* a2, void* a3, void* a4)
{
    FUN_140c4e360(self);
    *(void**)self = &DAT_142d31bd8;
    void* result = FUN_14006d350(a4);
    *(void**)((uint8_t*)self + 0x98) = result;
    *(void**)((uint8_t*)self + 0xA0) = nullptr;
    return self;
}
}   // namespace f4m_140c7eb90

// @f4 0x140c7ebe0
namespace f4m_140c7ebe0 {
extern void* DAT_142d31bd8[];
void FUN_140c50020(void* apThis);
void FUN_140c4e550(void* apThis);

void FUN_140c7ebe0(void** apThis)
{
	*apThis = DAT_142d31bd8;
	FUN_140c50020(apThis);
	FUN_140c4e550(apThis);
}
}   // namespace f4m_140c7ebe0

// @f4 0x140c7ec10
namespace f4m_140c7ec10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1404e0710(char*);
void FUN_140c50070(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c7ec10(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xA0));
    if (value1 != 0) {
        FUN_1404e0710(value1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
    FUN_140c50070(arg0);
}
}   // namespace f4m_140c7ec10

// @f4 0x140c7ed60
namespace f4m_140c7ed60 {
extern "C" void* FUN_1404e2350(void* self);
extern "C" void FUN_1404e2860(void* a, void* b, void* c);

struct Cls_140c7ed60 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x38];
    void* ptr98;
    void* ptrA0;
};

extern "C" void FUN_140c7ed60(Cls_140c7ed60* self)
{
    void* p98 = self->ptr98;
    if (p98 == nullptr) {
        return;
    }
    if (self->ptr58 == nullptr) {
        return;
    }
    void* r = FUN_1404e2350(p98);
    void* p58 = self->ptr58;
    self->ptrA0 = r;
    void** vtbl = *reinterpret_cast<void***>(p58);
    typedef void* (*Fn)(void*);
    void* v = reinterpret_cast<Fn>(vtbl[2])(p58);
    FUN_1404e2860(self->ptr98, v, r);
}
}   // namespace f4m_140c7ed60

// @f4 0x140c7edc0
namespace f4m_140c7edc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1404e28d0(char*, char*, char*);
void FUN_1404e0710(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c7edc0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            char* value4 = *reinterpret_cast<char**>((arg0 + 0xA0));
            char* result5 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x98));
            FUN_1404e28d0(value6, result5, value4);
        }
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0xA0));
    if (value8 != 0) {
        FUN_1404e0710(value8);
        int value10 = DAT_1438cce00;
        if (value10 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value8, false);
        *reinterpret_cast<char**>((arg0 + 0xA0)) = 0;
    }
}
}   // namespace f4m_140c7edc0

// @f4 0x140c7ee60
namespace f4m_140c7ee60 {
struct Object;
class Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
	char pad60[0x38];
	unsigned __int64 u98;
	unsigned __int64 ua0;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};

void FUN_1404e2940(unsigned __int64, unsigned __int64, unsigned __int64, float);

void FUN_140c7ee60(Object* apThis, float afArg1)
{
	if (apThis->u98)
	{
	Type1_58* v0 = apThis->p58;
	if (v0)
	{
	unsigned __int64 r0 = v0->V2();
	FUN_1404e2940(apThis->u98, r0, apThis->ua0, afArg1);
	}
	}
}
}   // namespace f4m_140c7ee60

// @f4 0x140c7eec0
namespace f4m_140c7eec0 {
// src: PC_PDB_2019 0x140c7eec0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class ScriptLocals
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class Script;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x90];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0xA8)
class ScriptEffect : public ActiveEffect
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    Script* pScript;
    ScriptLocals* pEffectLocals;
};

// Saves the active effect, then whether the effect has script locals, and the locals when it has them. The metadata
// argument is unused by this write and the game's code shows no value for it: written 0.
void ScriptEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    bool bhasLocals = pEffectLocals != 0;
    apSaveGameBuffer->SaveData(&bhasLocals, sizeof(bhasLocals), 0);
    if (bhasLocals)
        pEffectLocals->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c7eec0

// @f4 0x140c7ef50
namespace f4m_140c7ef50 {
extern "C" void FUN_140c4f660(void* self);
extern "C" void FUN_140d06e20(void* self, void* out, uint32_t a, uint32_t b);
extern "C" void* FUN_1404e2350(void* self);
extern "C" void FUN_1404e1320(void* self, void* arg);
extern "C" void FUN_1404e06f0(void* self);
extern "C" void FUN_1404e0710(void* self);

struct Cls_140c7ef50 {
    uint8_t unk00[0x98];
    void* unk98;
    void* unk_a0;
};

extern "C" void FUN_140c7ef50(Cls_140c7ef50* self, void* arg)
{
    FUN_140c4f660(self);
    uint8_t flag = 0;
    FUN_140d06e20(arg, &flag, 1, 1);
    if (flag != 0) {
        if (self->unk_a0 == nullptr) {
            self->unk_a0 = FUN_1404e2350(self->unk98);
        }
        void* p = self->unk_a0;
        if (p != nullptr) {
            FUN_1404e1320(p, arg);
            return;
        }
        uint8_t buf[0x30];
        FUN_1404e06f0(buf);
        FUN_1404e1320(buf, arg);
        FUN_1404e0710(buf);
    }
}
}   // namespace f4m_140c7ef50
