// src/f4staging/f4blk_140070000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>

// @f4 0x14007b170
namespace f4m_14007b170 {
void FUN_14007afa0(void*, bool);

void FUN_14007b170(void* apArg1)
{
    FUN_14007afa0((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_14007b170

// @f4 0x14007b180
namespace f4m_14007b180 {
struct Object
{
    uint8_t unknown000[0x78];
    uint32_t unknown078;
};

void FUN_140079b10(Object* object, void* result);

void FUN_14007b180(Object* object)
{
    uint64_t result;
    FUN_140079b10(object, &result);
    object->unknown078 = 0;
}
}   // namespace f4m_14007b180

// @f4 0x14007b1a0
namespace f4m_14007b1a0 {
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_14007b1a0(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_14007b1a0

// @f4 0x14007b240
namespace f4m_14007b240 {
// FUN_14007b240: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x14007b240` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void FUN_1400799f0(void* object, uint32_t* valuePtr);

void FUN_14007b240(void* object, void* value, uint32_t number)
{
    uint32_t local = number;
    FUN_1400799f0(object, &local);
}
}   // namespace f4m_14007b240

// @f4 0x14007b260
namespace f4m_14007b260 {
extern "C" void FUN_141b6d1c0(void*, void*, unsigned int);
extern "C" void* DAT_1458cd0a0;

void FUN_14007b260(void* self) {
    void* p = self ? (char*)self + 0x60 : nullptr;
    FUN_141b6d1c0(DAT_1458cd0a0, p, *(uint8_t*)((char*)self + 0xf));
}
}   // namespace f4m_14007b260

// @f4 0x14007b280
namespace f4m_14007b280 {
extern "C" void FUN_140079b10(void* a, void* b);
void FUN_14007b280(char* self)
{
    uint64_t out;
    FUN_140079b10(self, &out);
    *(uint32_t*)(self + 0x78) = 0;
}
}   // namespace f4m_14007b280

// @f4 0x14007b2a0
namespace f4m_14007b2a0 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

class ResourceEntry {
public:
    void* vtbl;
    union {
        uint64_t m_handle;
        struct {
            uint8_t m_b08;
            uint8_t m_b09;
            uint8_t m_b0a;
            uint8_t m_b0b;
            uint8_t m_b0c;
            uint8_t m_b0d;
            uint8_t m_b0e;
            uint8_t m_type;
        } m_bytes;
    };

    void FUN_14007b2a0();
};

void ResourceEntry::FUN_14007b2a0()
{
    long step = 1;
    long c1 = _InterlockedExchangeAdd(&DAT_145fff094, step) + 1;
    uint8_t type = m_bytes.m_type;
    m_handle = ((long long)type << 56)
             + ((long long)(unsigned long)(_InterlockedExchangeAdd(&DAT_145fff098, step) + 1) << 16)
             + 0x2000000000000LL
             + (long long)(unsigned short)c1;
}
}   // namespace f4m_14007b2a0

// @f4 0x14007b2f0
namespace f4m_14007b2f0 {
// Returns zero.
int FUN_14007b2f0() { return 0; }
}   // namespace f4m_14007b2f0

// @f4 0x14007b300
namespace f4m_14007b300 {
struct VirtualObject;

// Virtual table of the object: slot 128 (+0x400) returns a pointer to a dword value.
struct VirtualObjectVtbl {
    void* slots[128];
    uint32_t* (*GetValuePtr)(VirtualObject* self);   // 400
};

struct VirtualObject {
    VirtualObjectVtbl* vtbl;
};

// Reads the dword the object's slot-128 virtual returns a pointer to.
uint32_t FUN_14007b300(VirtualObject* object)
{
    return *object->vtbl->GetValuePtr(object);
}
}   // namespace f4m_14007b300

// @f4 0x14007b3e0
namespace f4m_14007b3e0 {
extern "C" uint32_t FUN_14006c410(uint32_t id);
struct S { char pad[0xd0]; uint32_t f0d0; };
bool FUN_14007b3e0(S* self) { return FUN_14006c410(self->f0d0) == 0x2d; }
}   // namespace f4m_14007b3e0

// @f4 0x14007b400
namespace f4m_14007b400 {
// src: RTTI (??_7FindEqualsFunctor@@6B@): FindEqualsFunctor, virtual function slot 2
class FindEqualsFunctor
{
public:
    virtual ~FindEqualsFunctor();
    virtual bool FUN_14007b400(__int64 value);

private:
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
};

bool FindEqualsFunctor::FUN_14007b400(__int64 value)
{
    return value == unk18;
}
}   // namespace f4m_14007b400

// @f4 0x14007b410
namespace f4m_14007b410 {
bool FUN_14007b410(void* self, void* other) {
    if (!other) goto false_ret;
    void* p = *(void**)((char*)other + 0x10);
    int v;
    if (p) v = *(int*)((char*)p + 0xf4);
    else v = 5;
    if (v == *(int*)((char*)self + 0x18)) goto false_ret;
    return true;
false_ret:
    return false;
}
}   // namespace f4m_14007b410

// @f4 0x14007b440
namespace f4m_14007b440 {
class EffectSetting;
class BGSKeyword;
struct EffectItemData {
    float magnitude;
    uint32_t area;
    uint32_t duration;
};
struct Effect {
    EffectItemData data;
    EffectSetting* baseEffect;
};
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* keyword, const void* instanceData) const = 0;
};
class MagicItemFindKeywordFunctor {
public:
    virtual ~MagicItemFindKeywordFunctor();
    virtual void ReservedSlot1();
    virtual bool Matches(const Effect* effect) const;
};

// src: RTTI for MagicItemFindKeywordFunctor; checks the base effect for the requested keyword.
bool MagicItemFindKeywordFunctor::Matches(const Effect* effect) const
{
    if (effect) {
        const BGSKeyword* keyword = *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const uint8_t*>(this) + 0x18);
        const BGSKeywordForm* keywords = reinterpret_cast<const BGSKeywordForm*>(reinterpret_cast<const uint8_t*>(effect->baseEffect) + 0x48);
        if (keywords->HasKeyword(keyword, 0))
            return true;
    }
    return false;
}
}   // namespace f4m_14007b440

// @f4 0x14007b480
namespace f4m_14007b480 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectItemPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(EffectItem*));
}
}   // namespace f4m_14007b480

// @f4 0x14007b4b0
namespace f4m_14007b4b0 {
class QueuedModelResourceCollection
{
public:
    void FUN_14007b4b0();
};

void QueuedModelResourceCollection::FUN_14007b4b0()
{
}
}   // namespace f4m_14007b4b0

// @f4 0x14007b4c0
namespace f4m_14007b4c0 {
// An object holding an integer value at offset 8.
struct ValueHolder
{
    int unk00;                       // 0x00
    int unk04;                       // 0x04
    int value;                       // 0x08
};

// Returns the value stored at offset 8 of the object.
int FUN_14007b4c0(const ValueHolder* object)
{
    return object->value;
}
}   // namespace f4m_14007b4c0

// @f4 0x14007b4d0
namespace f4m_14007b4d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14007b4d0 {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* FUN_14007b4d0();
};

void* Cls14007b4d0::FUN_14007b4d0()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace f4m_14007b4d0

// @f4 0x14007b4f0
namespace f4m_14007b4f0 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void* FUN_14007b4f0(Obj* self) { return self->m_value; }
}   // namespace f4m_14007b4f0

// @f4 0x14007b500
namespace f4m_14007b500 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14007b500 {
    int value;
};

// Returns the object's leading value field.
int FUN_14007b500(Owner_14007b500* self)
{
    return self->value;
}
}   // namespace f4m_14007b500

// @f4 0x14007b510
namespace f4m_14007b510 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14007b510(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14007b510

// @f4 0x14007b520
namespace f4m_14007b520 {
// Returns the 32-bit value stored after the first pointer in the object.
int FUN_14007b520(int* object)
{
    return object[2];
}
}   // namespace f4m_14007b520

// @f4 0x14007b530
namespace f4m_14007b530 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14007b530 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14007b530(Owner_14007b530* p) { return p->value; }
}   // namespace f4m_14007b530

// @f4 0x14007b540
namespace f4m_14007b540 {
// FUN_14007b540: returns entry a_index of the pointer array whose data is at +0x98.
// src: reasoned (name unknown)
struct Object_14007b540 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    void**   data;  // 98

    void* FUN_14007b540(uint32_t a_index);
};

void* Object_14007b540::FUN_14007b540(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_14007b540

// @f4 0x14007b550
namespace f4m_14007b550 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt8BelowWithFFFFFFFF(const uint32_t* fields) {
    return fields[2] < 0xffffffff;
}
}   // namespace f4m_14007b550

// @f4 0x14007b560
namespace f4m_14007b560 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14007b560 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14007b560(Owner_14007b560* p) { return p->value; }
}   // namespace f4m_14007b560

// @f4 0x14007b570
namespace f4m_14007b570 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14007b570 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14007b570(Owner_14007b570* p) { return p->value; }
}   // namespace f4m_14007b570

// @f4 0x14007b580
namespace f4m_14007b580 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14007b580 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_14007b580(Owner_14007b580* p) { return p->value; }
}   // namespace f4m_14007b580

// @f4 0x14007b590
namespace f4m_14007b590 {
// A reference-counted object with a virtual destructor; the count is at +0x30.
struct CountedObject
{
	virtual ~CountedObject();

	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	volatile long m_refCount;
};

// Drops one reference to the object and destroys it when that was the last one.
void FUN_14007b590(CountedObject* a_object)
{
	if (a_object && _InterlockedDecrement(&a_object->m_refCount) == 0)
		delete a_object;
}
}   // namespace f4m_14007b590

// @f4 0x14007b5b0
namespace f4m_14007b5b0 {
struct B5Obj {
    int unk08, unk0C, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    int refcount;
    virtual void release(int arg);
};

void FUN_14007b5b0(B5Obj* self)
{
    if (self && _InterlockedDecrement((long*)&self->refcount) == 0)
        self->release(1);
}
}   // namespace f4m_14007b5b0

// @f4 0x14007b5d0
namespace f4m_14007b5d0 {
struct EffectItem;  // EffectItem

// BSTArray<EffectItem*, BSTArrayHeapAllocator>
struct EffectItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14007b5d0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void EffectItemPtrArray::FUN_14007b5d0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(EffectItem*));
    size -= count;
}
}   // namespace f4m_14007b5d0

// @f4 0x14007b680
namespace f4m_14007b680 {
// Stand-in for the owner class until include/ defines it.
struct Owner_14007b680 {
    uint8_t unknown0[8];
    int count;
};

// Advances the object's counter.
void FUN_14007b680(Owner_14007b680* p)
{
    p->count++;
}
}   // namespace f4m_14007b680

// @f4 0x14007b690
namespace f4m_14007b690 {
struct ManagerSource;
struct Manager;
struct HandledObject;

// The options passed with a request: two 32-bit values and a byte of switches.
struct RequestOptions
{
	int m_value0;
	int m_value1;
	unsigned char m_switch0 : 1;
	unsigned char m_switch1 : 1;
	unsigned char m_switch2 : 1;
	unsigned char m_switch3 : 1;
	unsigned char m_switch4 : 1;
	unsigned char m_switch5 : 1;
	unsigned char m_switch6 : 1;
	unsigned char m_switch7 : 1;
};

Manager** FUN_14007a5e0(ManagerSource* a_source);
void FUN_1401376b0(Manager* a_manager, HandledObject* a_object, RequestOptions* a_options);

// Hands an object to the manager reached through the owner's source, with fixed options.
struct RequestOwner
{
	void* unk00;
	ManagerSource* m_source;

	void FUN_14007b690(HandledObject* a_object);
};

void RequestOwner::FUN_14007b690(HandledObject* a_object)
{
	if (a_object)
	{
		RequestOptions options;
		options.m_value0 = 0;
		options.m_value1 = 0;
		options.m_switch0 = 1;
		options.m_switch1 = 0;
		options.m_switch2 = 1;
		options.m_switch3 = 1;
		options.m_switch4 = 0;
		options.m_switch5 = 1;
		FUN_1401376b0(*FUN_14007a5e0(m_source), a_object, &options);
	}
}
}   // namespace f4m_14007b690

// @f4 0x14007b6e0
namespace f4m_14007b6e0 {
// Counts the objects it is asked about: bumps the running total.
struct PreloadCountVisitor
{
    virtual void Unk00();
    virtual void FUN_14007b6e0();

    int count;                       // 0x08
};

void PreloadCountVisitor::FUN_14007b6e0()
{
    count++;
}
}   // namespace f4m_14007b6e0

// @f4 0x14007b6f0
namespace f4m_14007b6f0 {
struct PreloadModelOptions {
  explicit PreloadModelOptions(uint32_t id)
      : formId(id), priority(0), requestModel(true), background(false),
        requestTextures(true), retainModel(true), immediate(false),
        allowQueue(true) {}
  uint32_t formId;
  uint32_t priority;
  bool requestModel : 1;
  bool background : 1;
  bool requestTextures : 1;
  bool retainModel : 1;
  bool immediate : 1;
  bool allowQueue : 1;
};
struct ModelPreloadVisitor {
  void **vtable;
  void *loader;
};
extern uint32_t FUN_1400fead0(void *form);
extern void **FUN_14007a5e0(void *loader);
extern uint32_t FUN_1401376b0(void *loader, void *model,
                              const PreloadModelOptions *options);

// src: RTTI PreloadModelsVisitor; reasoned model preload request construction.
uint32_t PreloadVisitedModel(ModelPreloadVisitor *visitor, void *form) {
  void *model = form ? static_cast<uint8_t *>(form) + 0x78 : 0;
  PreloadModelOptions options(FUN_1400fead0(form));
  void **loader = FUN_14007a5e0(visitor->loader);
  return FUN_1401376b0(*loader, model, &options);
}
}   // namespace f4m_14007b6f0

// @f4 0x14007b8a0
namespace f4m_14007b8a0 {
extern "C" char DAT_1458d04e0;

// src: reasoned - stores a byte into a global
void FUN_14007b8a0(char value)
{
    DAT_1458d04e0 = value;
}
}   // namespace f4m_14007b8a0

// @f4 0x14007b8b0
namespace f4m_14007b8b0 {
extern uint8_t DAT_1458d04e0;

uint32_t FUN_14007b8b0()
{
    return DAT_1458d04e0;
}
}   // namespace f4m_14007b8b0

// @f4 0x14007b8c0
namespace f4m_14007b8c0 {
struct SharedMagicDefaults;
extern SharedMagicDefaults* FUN_14006b2a0();

// src: reasoned name; selects a default form by category and validates its form type.
TESForm* SelectDefaultMagicForm(uint32_t category)
{
    SharedMagicDefaults* defaults = FUN_14006b2a0();
    TESForm* const* choices = reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x590);
    TESForm* form = choices[category == 11];
    if (form && form->cFormType == 0x84)
        return form;
    return 0;
}
}   // namespace f4m_14007b8c0

// @f4 0x14007b900
namespace f4m_14007b900 {
extern float DAT_1436d09d0;

float FUN_14007b900()
{
    return DAT_1436d09d0;
}
}   // namespace f4m_14007b900

// @f4 0x14007b910
namespace f4m_14007b910 {
extern float DAT_1436d09e8;

float FUN_14007b910()
{
    return DAT_1436d09e8;
}
}   // namespace f4m_14007b910

// @f4 0x14007b920
namespace f4m_14007b920 {
extern "C" float DAT_1436d0898, DAT_1436d08b0, DAT_1436d08c8, DAT_1436d08e0;
extern "C" float DAT_1436d08f8, DAT_1436d0910, DAT_1436d0928, DAT_1436d0940;

void FUN_14007b920(int mode, float* a, float* b)
{
    *a = 1000.0f;
    *b = 2000.0f;
    switch (mode) {
    case 1: *a = DAT_1436d08c8; *b = DAT_1436d08e0; break;
    case 2: *a = DAT_1436d08f8; *b = DAT_1436d0910; break;
    case 3: *a = DAT_1436d0928; *b = DAT_1436d0940; break;
    default: *a = DAT_1436d0898; *b = DAT_1436d08b0; break;
    }
}
}   // namespace f4m_14007b920

// @f4 0x14007b9b0
namespace f4m_14007b9b0 {
class BSFixedString;
extern BSFixedString DAT_1458d4fc8;
extern BSFixedString DAT_1458d4fd0;
extern BSFixedString DAT_1458d4fd8;

// src: the string initializers identify the left and right magic nodes and the head.
const BSFixedString& GetMagicCastingNodeName(unsigned int castingSource)
{
    switch (castingSource) {
    case 0:
        return DAT_1458d4fd0;
    case 1:
        return DAT_1458d4fd8;
    default:
        return DAT_1458d4fc8;
    }
}
}   // namespace f4m_14007b9b0

// @f4 0x14007b9e0
namespace f4m_14007b9e0 {
extern const char* const DAT_1436d0538[];

// src: the table contains the names Left, Right, Voice, Instant.
const char* GetCastingSourceName(int source)
{
    if (source < 4)
        return DAT_1436d0538[source];
    return "unknown";
}
}   // namespace f4m_14007b9e0

// @f4 0x14007ba10
namespace f4m_14007ba10 {
extern const char* const DAT_1436d0558[];

// src: the table contains the names None, Absorb, Break.
const char* GetWardStateName(int state)
{
    if (state < 3)
        return DAT_1436d0558[state];
    return "unknown";
}
}   // namespace f4m_14007ba10

// @f4 0x14007ba40
namespace f4m_14007ba40 {
struct Inner7040 { char pad[0x70]; unsigned int flags; };
struct Obj7040 { char pad[0x10]; Inner7040* inner; };
__inline bool bit18(unsigned int f) { unsigned int s = f >> 18; return (s & 1) != 0; }
bool FUN_14007ba40(Obj7040* a, Obj7040* b)
{
    return a && b && bit18(a->inner->flags) && bit18(b->inner->flags);
}
}   // namespace f4m_14007ba40

// @f4 0x14007ba80
namespace f4m_14007ba80 {
extern float DAT_1436d0a00;

float FUN_14007ba80()
{
    return DAT_1436d0a00;
}
}   // namespace f4m_14007ba80

// @f4 0x14007ba90
namespace f4m_14007ba90 {
typedef void* Ptr;
extern "C" Ptr DAT_1436d0a30, DAT_1436d0a48, DAT_1436d0a60, DAT_1436d0a78;
extern "C" Ptr DAT_1436d0a90, DAT_1436d0aa8, DAT_1436d0ac0, DAT_1436d0ad8;
extern "C" uint32_t DAT_1458d0518;

typedef void* (*Fn)();
extern "C" Fn* DAT_1458d0508;

void* FUN_14007ba90(int idx)
{
    switch (idx) {
    case 1: return DAT_1436d0a48;
    case 2: return DAT_1436d0a60;
    case 3: return DAT_1436d0a78;
    case 4: return DAT_1436d0a90;
    case 5: return DAT_1436d0ad8;
    case 7: return DAT_1436d0aa8;
    case 6: return DAT_1436d0ac0;
    }
    if (idx >= 100) {
        uint32_t k = (uint32_t)(idx - 100);
        if (k < DAT_1458d0518) {
            Fn f = DAT_1458d0508[k];
            if (f) return f();
        }
    }
    return DAT_1436d0a30;
}
}   // namespace f4m_14007ba90

// @f4 0x14007bb40
namespace f4m_14007bb40 {
extern "C" {
extern BSTArrayHeapAllocator DAT_1458d0508;
extern BSTArrayBase DAT_1458d0518;
}

// src: reasoned name
uint32_t AppendPointerAndGetId(void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_1458d0508);
    uint32_t index = DAT_1458d0518.AddUninitialized(
        allocator, DAT_1458d0508.capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(DAT_1458d0508.data) + index;
        new (slot) void*(value);
    }
    return index + 100;
}
}   // namespace f4m_14007bb40

// @f4 0x14007bbd0
namespace f4m_14007bbd0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007bbd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007bbd0

// @f4 0x14007bc20
namespace f4m_14007bc20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14007bc20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007bc20

// @f4 0x14007bc90
namespace f4m_14007bc90 {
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

int FUN_14007bc90(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_14007bc90

// @f4 0x14007bcf0
namespace f4m_14007bcf0 {
struct S { uint8_t* flag; void* obj; };
int FUN_14007bcf0(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14007bcf0

// @f4 0x14007bd40
namespace f4m_14007bd40 {
// mov eax, 5. // src: reasoned name

int FUN_14007bd40(void)
{
    return 5;
}
}   // namespace f4m_14007bd40

// @f4 0x14007bd50
namespace f4m_14007bd50 {
struct MagicItem;
struct EffectItem;
struct DescriptionBuffer;

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : traversalStateLow(0), traversalStateHigh(0) {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual unsigned int FUN_14007c480(EffectItem* effect) = 0;

private:
    unsigned int traversalStateLow;
    unsigned int traversalStateHigh;
};

class GetMagicItemDescriptionFunctor : public MagicItemTraversalFunctor {
public:
    GetMagicItemDescriptionFunctor(DescriptionBuffer* output, void* context, void* options)
        : description(output), effectContext(context), descriptionOptions(options), hasText(false) {}
    virtual unsigned int FUN_14007c480(EffectItem* effect);

private:
    DescriptionBuffer* description;
    void* effectContext;
    void* descriptionOptions;
    bool hasText;
};

extern "C" unsigned int FUN_1400793b0(MagicItem* item, MagicItemTraversalFunctor* visitor);

extern "C" void FUN_14007bd50(DescriptionBuffer* description, MagicItem* item, void* context, void* options)
{
    GetMagicItemDescriptionFunctor visitor(description, context, options);
    FUN_1400793b0(item, &visitor);
}
}   // namespace f4m_14007bd50

// @f4 0x14007bdb0
namespace f4m_14007bdb0 {
// Returns zero.
int FUN_14007bdb0()
{
    return 0;
}
}   // namespace f4m_14007bdb0

// @f4 0x14007bdc0
namespace f4m_14007bdc0 {
uint32_t FUN_14007bdc0()
{
    return 0;
}
}   // namespace f4m_14007bdc0

// @f4 0x14007bdd0
namespace f4m_14007bdd0 {
void* FUN_14007bdd0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14007bdd0

// @f4 0x14007bde0
namespace f4m_14007bde0 {
// Compares a doubly-dereferenced pointer with a field of another object. // src: reasoned name

int CompareNested(void* self, void* other)
{
    void* p = *(void**)self;
    p = *(void**)p;
    return *(void**)((char*)other + 0x40) != p;
}
}   // namespace f4m_14007bde0

// @f4 0x14007be00
namespace f4m_14007be00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14007be00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14007be00

// @f4 0x14007be10
namespace f4m_14007be10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007be10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007be10

// @f4 0x14007be90
namespace f4m_14007be90 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007be90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007be90

// @f4 0x14007bf10
namespace f4m_14007bf10 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007bf10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007bf10

// @f4 0x14007bfa0
namespace f4m_14007bfa0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14007bfa0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14007bfa0

// @f4 0x14007bfc0
namespace f4m_14007bfc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14007bfc0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14007bfc0

// @f4 0x14007bff0
namespace f4m_14007bff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14007bff0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007bff0
