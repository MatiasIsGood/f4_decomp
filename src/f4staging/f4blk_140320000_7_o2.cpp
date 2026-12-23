// src/f4staging/f4blk_140320000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140327020
namespace f4m_140327020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140327020(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140327020

// @f4 0x140327070
namespace f4m_140327070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140327070(ManagedObject* const& object)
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
}   // namespace f4m_140327070

// @f4 0x140327150
namespace f4m_140327150 {
class TESForm;
class FormEntryArray;

struct FormEntry140327150 {
    TESForm* form;
};

struct FormTypeCollector140327150 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140327150* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140327150(FormTypeCollector140327150* collector, const FormEntry140327150& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140327150

// @f4 0x140327190
namespace f4m_140327190 {
void FUN_1400115b0(void* apArg1);

int FUN_140327190(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140327190

// @f4 0x1403271d0
namespace f4m_1403271d0 {
struct Form_1403271d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1403271d0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1403271d0** form);

struct Functor_1403271d0
{
    const uint8_t* formType;
    Collector_1403271d0** collector;

    uint32_t operator()(Form_1403271d0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1403271d0(Functor_1403271d0* self, Form_1403271d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1403271d0

// @f4 0x140327200
namespace f4m_140327200 {
extern void FUN_1401b1290(void* collector, void* child);
// src: reasoned name; adds stored children and an optional virtual child to a collector.
void CollectObjectChildren(void* object, void*** collector)
{
    char* state = static_cast<char*>(object);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 0x18); ++index) {
        void** children = *reinterpret_cast<void***>(state + 0x10);
        FUN_1401b1290(**collector, children[index]);
    }
    typedef void* (*GetAdditionalChild)(void*);
    void** vtable = *static_cast<void***>(object);
    void* child = ((GetAdditionalChild)vtable[7])(object);
    if (child)
        FUN_1401b1290(**collector, child);
}
}   // namespace f4m_140327200

// @f4 0x140327270
namespace f4m_140327270 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140327270(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140327270

// @f4 0x1403272a0
namespace f4m_1403272a0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSMod {
namespace Template {
// The items of a mod template.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Items {
public:
    Items();
    virtual ~Items();

    BSTArray items;
};

// src: modding community (Buffout 4 PDB)
Items::Items()
{
}
}
}
}   // namespace f4m_1403272a0

// @f4 0x1403273a0
namespace f4m_1403273a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c79e88;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1403273a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c79e88;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403273a0

// @f4 0x1403273f0
namespace f4m_1403273f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void FUN_140055020(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140051060(void* apThis);
extern void* DAT_142c79bc8[];
void FUN_140152030(Object* apThis);

Object* FUN_1403273f0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c79f28;
	FUN_140055020(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	FUN_140051060(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1403273f0

// @f4 0x140327480
namespace f4m_140327480 {
// Vtables installed while this TESBoundObject subobject is initialized (src: RTTI).
extern "C" char DAT_142c79f28[];   // TESBoundObject vftable
extern "C" char DAT_142c4bf38[];   // BaseFormComponent vftable
extern "C" char DAT_142c79bc8[];   // TESObject vftable

extern "C" void FUN_140055020(void* component);
extern "C" void FUN_140051060(void* component);
extern "C" void FUN_140152030(void* object);
extern "C" void FUN_141b0f450(void* registry, void* flag);
extern "C" void FUN_141b0f2e0(void* registry, void* object, void* unused);

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// TESBoundObject layout used here: the vptr at 0, a component at 0x30 with its
// own vptr at 0x50, and a further subobject at 0x60 (src: RTTI, vtable slots).
struct TESBoundObject {
    void* vtable;                    // 0x00
    char reserved0[0x30 - 0x08];     // 0x08
    char component[0x50 - 0x30];     // 0x30
    void* componentVtable;           // 0x50
    char reserved1[0x60 - 0x58];     // 0x58
    char subobject[0x40];            // 0x60
};

// TESBoundObject virtual function slot 0 (src: RTTI).
TESBoundObject* FUN_140327480(TESBoundObject* self, int flags)
{
    self->vtable = DAT_142c79f28;
    FUN_140055020(&self->subobject);
    self->componentVtable = DAT_142c4bf38;
    FUN_140051060(&self->component);
    self->vtable = DAT_142c79bc8;
    FUN_140152030(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_140327480

// @f4 0x140327510
namespace f4m_140327510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (TESObject, vtable slot 0 is its scalar deleting destructor)
class TESObject
{
public:
	virtual ~TESObject() { FUN_140152030(this); }

	void* FUN_140327510(unsigned int flags);
};

void* TESObject::FUN_140327510(unsigned int flags)
{
	this->TESObject::~TESObject();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140327510

// @f4 0x140327660
namespace f4m_140327660 {
// The form's vtable: the handler is at slot 7.  src: reasoned name
struct FormVtbl {
    void* m_pad00[7];
    void (*handle)(void* self);   // +0x38
};

// A form looked up by its type byte.  src: reasoned name
struct Form {
    FormVtbl* m_pVtable;   // +0x00
};

// The object whose type byte is looked up.  src: reasoned name
struct FormHolder {
    uint8_t m_pad00[0x1a];
    uint8_t m_ucType1a;   // +0x1a
};

// Looks the form up by type.  src: traced callee
extern "C" Form* FUN_140151b70(uint8_t ucType);

// Runs the form's handler.  src: reasoned name
void FUN_140327660(FormHolder* self)
{
    Form* pForm = FUN_140151b70(self->m_ucType1a);
    if (pForm != NULL)
        pForm->m_pVtable->handle(pForm);
}
}   // namespace f4m_140327660

// @f4 0x1403278f0
namespace f4m_1403278f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403278f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403278f0

// @f4 0x140327940
namespace f4m_140327940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140327940(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140327940

// @f4 0x1403279b0
namespace f4m_1403279b0 {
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

int FUN_1403279b0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1403279b0

// @f4 0x140327a10
namespace f4m_140327a10 {
// FUN_140327a10: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140327a10;

class Checker_140327a10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140327a10* a_item);  // 20
};

struct Callback_140327a10 {
    bool*              result;   // 00
    Checker_140327a10* checker;  // 08

    uint32_t FUN_140327a10(void* a_key, Item_140327a10* a_item);
};

uint32_t Callback_140327a10::FUN_140327a10(void* a_key, Item_140327a10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140327a10

// @f4 0x140327a50
namespace f4m_140327a50 {
struct Stream_140327a50
{
    char pad00[0x10];
    const uint8_t* cursor;      // 0x10
    uint16_t version;           // 0x18
};

struct Color_140327a50
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    void Load(Stream_140327a50* stream)
    {
        r = *stream->cursor++;
        g = *stream->cursor++;
        b = *stream->cursor++;
        a = *stream->cursor++;
    }
};

struct Tail_140327a50
{
    uint8_t value;
    uint8_t extra;

    void Load(Stream_140327a50* stream)
    {
        value = *stream->cursor++;
        if (stream->version >= 0x79)
            extra = *stream->cursor++;
    }
};

struct Record_140327a50
{
    uint64_t id;
    Color_140327a50 colorA;
    Color_140327a50 colorB;
    Tail_140327a50 tail;

    void FUN_140327a50(Stream_140327a50* stream);
};

void Record_140327a50::FUN_140327a50(Stream_140327a50* stream)
{
    uint32_t value = 0;
    if (stream->version >= 0x5c)
    {
        uint8_t* p = (uint8_t*)&value;
        p[0] = *stream->cursor++;
        p[1] = *stream->cursor++;
        p[2] = *stream->cursor++;
        p[3] = *stream->cursor++;
    }
    id = value;
    colorA.Load(stream);
    colorB.Load(stream);
    tail.Load(stream);
}
}   // namespace f4m_140327a50

// @f4 0x140327cd0
namespace f4m_140327cd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct TESObjectACTI;
struct Object2_140327cd0;

struct TESObjectACTI
{
    ~TESObjectACTI();
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    unsigned char m70; // +0x70
    uint8_t pad71[0x7];
    void* m78; // +0x78
    uint8_t pad80[0x38];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    uint8_t pade0[0x10];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    void* m100; // +0x100
    uint8_t pad108[0x8];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    Object2_140327cd0* m120; // +0x120
};

struct Object2_140327cd0
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142c4bf38[];
extern unsigned char DAT_142c790c8[];
extern unsigned char DAT_142c7a738[];
extern unsigned char DAT_142c7aa78[];
extern unsigned char DAT_142c7aac8[];
extern unsigned char DAT_142c7ab28[];
extern unsigned char DAT_142c7ab68[];
extern unsigned char DAT_142c7ab98[];
extern unsigned char DAT_142c7abe0[];
extern unsigned char DAT_142c7ac08[];
extern unsigned char DAT_142c7ac48[];
extern unsigned char DAT_142c7ac88[];
void* FUN_140052c90(void*);
void* FUN_140054d30(void*);
void* FUN_140139580(void*);
void* FUN_140140f30(void*);
void FUN_140326ca0(void*);
void* FUN_141b427e0(void*);

// src: PC_PDB_2019 0x140327cd0
TESObjectACTI::~TESObjectACTI()
{
    this->m0 = DAT_142c7a738;
    this->m68 = DAT_142c7aa78;
    this->m78 = DAT_142c7aac8;
    this->mb8 = DAT_142c7ab28;
    this->mc8 = DAT_142c7ab68;
    this->md0 = DAT_142c7ab98;
    this->md8 = DAT_142c7abe0;
    this->mf0 = DAT_142c7ac08;
    this->m100 = DAT_142c7ac48;
    this->m110 = DAT_142c7ac88;
    if (this->m120 != 0)
    {
        Object2_140327cd0* value = this->m120;
        if (_InterlockedDecrement((long*)&this->m120->m30) == 0)
        {
            value->vf0(1);
        }
    }
    this->m110 = DAT_142c4bf38;
    this->m100 = DAT_142c4bf38;
    FUN_140054d30(&this->mf0);
    FUN_140140f30(&this->md0);
    this->mc8 = DAT_142c790c8;
    FUN_140139580(&this->mb8);
    FUN_140052c90(&this->m78);
    FUN_141b427e0(&this->m70);
    this->m68 = DAT_142c4bf38;
    FUN_140326ca0(this);
}
}   // namespace f4m_140327cd0

// @f4 0x140327e10
namespace f4m_140327e10 {
// Sets an activator form's data to its defaults: no sounds, no water form, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESWaterForm;

// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    void FUN_140327e10();

    unsigned char unknown000[0x128];
    BGSSoundDescriptorForm* soundLoop;
    BGSSoundDescriptorForm* soundActivate;
    TESWaterForm* waterForm;
    uint16_t flags;
};

void TESObjectACTI::FUN_140327e10()
{
    soundLoop = 0;
    soundActivate = 0;
    waterForm = 0;
    flags = 0;
}
}   // namespace f4m_140327e10

// @f4 0x140327e40
namespace f4m_140327e40 {
struct TalkingActivatorRecord {
  void *formMethods;
  void *sourceFiles;
  unsigned flags, formID;
};
struct ActivatorEntry {
  unsigned key;
  void *value;
  ActivatorEntry *next;
};
struct FormEntryMap {
  unsigned tableState, capacity, freeCount, lastFree;
  ActivatorEntry *sentinel;
  void *allocator;
  ActivatorEntry *entries;
};
extern FormEntryMap DAT_1436e3db0, DAT_1436e3e10, DAT_1436e3e40;
extern void FUN_141b107a0(unsigned *, unsigned, unsigned);
extern void FUN_141b427e0(void **);
extern void FUN_14072aa20(void *);
extern unsigned DAT_1438cce00;
struct FormHeap {
  void FUN_141b0f450(unsigned *);
  void FUN_141b0f2e0(void *, bool);
};
extern FormHeap DAT_1438cc980;
// src: RTTI BGSTalkingActivator, virtual slot 8
void FUN_140327e40(TalkingActivatorRecord *form) {
  {
    unsigned key = form->formID;
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3db0;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;

            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;
              FUN_141b427e0(&entry->value);
            } else {
              entry->next = 0;
              FUN_141b427e0(&entry->value);
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;

            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3e10;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (DAT_1438cce00 != 2)
              DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
            DAT_1438cc980.FUN_141b0f2e0(removed, false);
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    FUN_141b107a0(&hash, key, 0);
    FormEntryMap &map = DAT_1436e3e40;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (removed) {
              FUN_14072aa20(removed);
              if (DAT_1438cce00 != 2)
                DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
              DAT_1438cc980.FUN_141b0f2e0(removed, false);
            }
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
}
}   // namespace f4m_140327e40
