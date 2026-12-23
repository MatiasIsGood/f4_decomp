// src/f4staging/f4blk_140530000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1405370a0
namespace f4m_1405370a0 {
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

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_1405370a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405370a0

// @f4 0x1405370f0
namespace f4m_1405370f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405370f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405370f0

// @f4 0x140537170
namespace f4m_140537170 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140537170(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140537170

// @f4 0x1405371c0
namespace f4m_1405371c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405371c0(ManagedObject* const& object)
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
}   // namespace f4m_1405371c0

// @f4 0x140537280
namespace f4m_140537280 {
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

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_140537280(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140537280

// @f4 0x1405372d0
namespace f4m_1405372d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405372d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405372d0

// @f4 0x140537350
namespace f4m_140537350 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140537350(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140537350

// @f4 0x140537370
namespace f4m_140537370 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140537370(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140537370

// @f4 0x1405373a0
namespace f4m_1405373a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1405373a0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1405373a0

// @f4 0x1405373c0
namespace f4m_1405373c0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1405373c0(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1405373c0

// @f4 0x140537460
namespace f4m_140537460 {
class TESForm;
class FormEntryArray;

struct FormEntry140537460 {
    TESForm* form;
};

struct FormTypeCollector140537460 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140537460* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140537460(FormTypeCollector140537460* collector, const FormEntry140537460& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140537460

// @f4 0x1405374a0
namespace f4m_1405374a0 {
void FUN_1400115b0(void* apArg1);

int FUN_1405374a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1405374a0

// @f4 0x140537530
namespace f4m_140537530 {
void* FUN_141b41fe0(void* string);
bool FUN_141b46ab0(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock_140537530 {
    void (**vtable)(SharedBlock_140537530*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle_140537530 {
    void* unk00;                    // 0x00
    SharedBlock_140537530* block;   // 0x08
};

struct Matcher_140537530 {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool FUN_1405435b0(Handle_140537530* handle, void* a, void* b, void* c);

int FUN_140537530(Matcher_140537530* matcher, Handle_140537530* handle)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && handle != 0)
    {
        SharedBlock_140537530* block = handle->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = FUN_141b41fe0(matcher->name);
            void* rhs = FUN_141b41fe0(&block->name);
            matches = FUN_141b46ab0(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = FUN_1405435b0(handle, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return 1;
}
}   // namespace f4m_140537530

// @f4 0x140537670
namespace f4m_140537670 {
void* FUN_141b41fe0(void* string);
bool FUN_141b46ab0(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock_140537670 {
    void (**vtable)(SharedBlock_140537670*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle_140537670 {
    void* unk00;                    // 0x00
    SharedBlock_140537670* block;   // 0x08
};

struct Matcher_140537670 {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool FUN_140542e80(Handle_140537670* handle, void* a, void* b, void* c);

int FUN_140537670(Matcher_140537670* matcher, Handle_140537670* handle)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && handle != 0)
    {
        SharedBlock_140537670* block = handle->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = FUN_141b41fe0(matcher->name);
            void* rhs = FUN_141b41fe0(&block->name);
            matches = FUN_141b46ab0(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = FUN_140542e80(handle, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return 1;
}
}   // namespace f4m_140537670

// @f4 0x1405377c0
namespace f4m_1405377c0 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Holder { char pad[8]; RefObj* obj; };
void* FUN_141b41fe0(void*);
unsigned char FUN_141b46ab0(void*, void*, int);
bool FUN_1405426e0(void*, void*, void*, void*);
struct Caps {
    unsigned char* enabled; void* a; unsigned char* out; void* p3; void* p4; void* p5;
    int FUN_1405377c0(Holder* h);
};
int Caps::FUN_1405377c0(Holder* h) {
    unsigned char r = (*enabled == 0);
    if (*enabled && h) {
        RefObj* o = h->obj;
        if (o) {
            _InterlockedIncrement(&o->refs);
            void* x = FUN_141b41fe0(a);
            void* y = FUN_141b41fe0(&o[1]);
            r = FUN_141b46ab0(y, x, 0);
            if (_InterlockedDecrement(&o->refs) == 0) o->Delete(1);
        }
    }
    if (r) {
        *out = (FUN_1405426e0(h, p3, p4, p5) || *out) ? 1 : 0;
    }
    return 1;
}
}   // namespace f4m_1405377c0

// @f4 0x1405378b0
namespace f4m_1405378b0 {
void FUN_140540610(void* owner, void* callArgs);

struct AliasBookkeeping {
    char pad[0x20];
    uint32_t minAliases;
};

struct ReferenceHolder {
    void* reference;
    AliasBookkeeping* bookkeeping;
};

struct ReferenceState {
    void* word0;
    void* word1;
    void* word2;
};

struct ConsoleCommandState {
    ReferenceHolder* holder;
    ReferenceState* state;
};

struct CommandArguments {
    uint32_t count;
    void* reference;
};

struct FunctorArguments {
    void** reference;
    void* word0;
    void* word1;
    void* word2;
};

int FUN_1405378b0(ConsoleCommandState* state, CommandArguments* args)
{
    if (args) {
        ReferenceHolder* holder = state->holder;
        void* ref = args->reference;
        uint32_t count = args->count;
        holder->reference = ref;
        AliasBookkeeping* book = holder->bookkeeping;
        if (book) {
            if (count < 1)
                count = 1;
            book->minAliases = count;
        }

        ReferenceHolder* h2 = state->holder;
        ReferenceState* rs = state->state;
        void* front = h2->reference;
        if (front) {
            FunctorArguments fa;
            fa.reference = &front;
            fa.word0 = rs->word0;
            fa.word1 = rs->word1;
            fa.word2 = rs->word2;
            FUN_140540610(h2, &fa);
        }
    }
    return 1;
}
}   // namespace f4m_1405378b0

// @f4 0x140537960
namespace f4m_140537960 {
extern "C" void FUN_140534550(void* self);
extern "C" void FUN_141262e90(void* self, const char* text);
extern "C" void* DAT_1458e0ae0;

struct FUN_140537960_Struct {
    uint8_t* flag;
    uint64_t unk08;
};

extern "C" void FUN_140537960(FUN_140537960_Struct* self)
{
    uint8_t* flag = self->flag;
    if (*flag != 0) {
        return;
    }
    *flag = 1;
    void* inner = *reinterpret_cast<void**>(self->unk08);
    FUN_140534550(inner);
    FUN_141262e90(DAT_1458e0ae0, "--- Papyrus ---------------------------------");
}
}   // namespace f4m_140537960

// @f4 0x1405379d0
namespace f4m_1405379d0 {
void* FUN_141b41fe0(void* string);
bool FUN_141b46ab0(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock_1405379d0 {
    void (**vtable)(SharedBlock_1405379d0*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle_1405379d0 {
    void* unk00;                    // 0x00
    SharedBlock_1405379d0* block;   // 0x08
};

struct Matcher_1405379d0 {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool FUN_140541f20(Handle_1405379d0* handle, void* a, void* b, void* c);

int FUN_1405379d0(Matcher_1405379d0* matcher, Handle_1405379d0* handle)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && handle != 0)
    {
        SharedBlock_1405379d0* block = handle->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = FUN_141b41fe0(matcher->name);
            void* rhs = FUN_141b41fe0(&block->name);
            matches = FUN_141b46ab0(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = FUN_140541f20(handle, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return 1;
}
}   // namespace f4m_1405379d0

// @f4 0x140537b20
namespace f4m_140537b20 {
void* FUN_141b41fe0(void* string);
bool FUN_141b46ab0(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock_140537b20 {
    void (**vtable)(SharedBlock_140537b20*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle_140537b20 {
    void* unk00;                    // 0x00
    SharedBlock_140537b20* block;   // 0x08
};

struct Matcher_140537b20 {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool FUN_140543ce0(Handle_140537b20* handle, void* a, void* b, void* c);

int FUN_140537b20(Matcher_140537b20* matcher, Handle_140537b20* handle)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && handle != 0)
    {
        SharedBlock_140537b20* block = handle->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = FUN_141b41fe0(matcher->name);
            void* rhs = FUN_141b41fe0(&block->name);
            matches = FUN_141b46ab0(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = FUN_140543ce0(handle, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return 1;
}
}   // namespace f4m_140537b20

// @f4 0x140537c00
namespace f4m_140537c00 {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_140f5d870(unsigned __int64);

unsigned int FUN_140537c00(void*, Arg1* apArg1)
{
	FUN_140f5d870(apArg1->u8);
	return 1;
}
}   // namespace f4m_140537c00

// @f4 0x140537c40
namespace f4m_140537c40 {
// addr: 0x140537c40
// src: reasoned; PC_PDB_2019 0x140537c40 (lambda operator() in TESScriptFunctions_Console, param apContObj)
struct ContObj_140537c40 { unsigned int count; void* obj; };
struct Extra_140537c40 { char pad[0x20]; unsigned int count; };
struct Item_140537c40 { void* obj; Extra_140537c40* extra; };
struct Visit_140537c40 { void* a; Item_140537c40* item; void* b; unsigned int* out; };
extern "C" void FUN_1405404a0(Item_140537c40* self, Visit_140537c40* v);
struct Pair_140537c40 { void* a; void* b; };
struct Closure_140537c40 { Item_140537c40* item; Pair_140537c40* pair; };
int FUN_140537c40(Closure_140537c40* self, ContObj_140537c40* apContObj) {
    if (apContObj) {
        unsigned int c = apContObj->count;
        Item_140537c40* it = self->item;
        it->obj = apContObj->obj;
        if (it->extra) it->extra->count = c < 1 ? 1 : c;
        Item_140537c40* target = self->item;
        unsigned int out;
        Visit_140537c40 v;
        v.a = self->pair->a; out = 0; v.item = target; v.b = self->pair->b; v.out = &out;
        FUN_1405404a0(target, &v);
    }
    return 1;
}
}   // namespace f4m_140537c40

// @f4 0x140537d30
namespace f4m_140537d30 {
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
int FUN_140537d30(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140537d30

// @f4 0x140537d90
namespace f4m_140537d90 {
extern "C" void FUN_1405330d0(void* self);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_141262e90(void* a, const char* fmt, void* b);
extern "C" void* DAT_1458e0ae0;
extern "C" const char DAT_142c67454[];

struct Cls_140537d90 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140537d90(Cls_140537d90* self)
{
    uint8_t* p = self->unk00;
    if (*p != 0) {
        return;
    }
    *p = 1;
    uint8_t* q = self->unk08;
    uint8_t* r = *reinterpret_cast<uint8_t**>(q);
    if (*r == 0) {
        *r = 1;
        FUN_1405330d0(*reinterpret_cast<uint8_t**>(q + 8));
    }
    void* s = *reinterpret_cast<void**>(self->unk10);
    void* t = FUN_141b41fe0(static_cast<uint8_t*>(s) + 0x10);
    FUN_141262e90(DAT_1458e0ae0, DAT_142c67454, t);
}
}   // namespace f4m_140537d90

// @f4 0x140537e00
namespace f4m_140537e00 {
void FUN_141262e90(void*, void*, int, ...);
extern void* DAT_1458e0ae0;
extern unsigned char DAT_142ca2170[];

int FUN_140537e00(void* context, int code, float value)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, code, (double)value);
    return 1;
}
}   // namespace f4m_140537e00

// @f4 0x140537e40
namespace f4m_140537e40 {
void FUN_141262e90(void*, void*, int, ...);
extern void* DAT_1458e0ae0;
extern unsigned char DAT_142ca2170[];

int FUN_140537e40(int code, float value)
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca2170, code, (double)value);
    return 1;
}
}   // namespace f4m_140537e40

// @f4 0x140537e90
namespace f4m_140537e90 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140537e90(void* apThis, int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140537e90

// @f4 0x140537ed0
namespace f4m_140537ed0 {
extern void* DAT_1458e0ae0;
extern char DAT_142ca21a0[];
void FUN_141262e90(void* apThis, const char* apFormat, ...);

int FUN_140537ed0(int aiA, float afB)
{
	FUN_141262e90(DAT_1458e0ae0, DAT_142ca21a0, aiA, afB);
	return 1;
}
}   // namespace f4m_140537ed0

// @f4 0x140537f30
namespace f4m_140537f30 {
struct Target;
void FUN_140035720(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140537f30(Target** slot)
{
    FUN_140035720(*slot);
    return 1;
}
}   // namespace f4m_140537f30

// @f4 0x140537fa0
namespace f4m_140537fa0 {
struct TypeInfo;

struct Node
{
    void* vtable;
    TypeInfo* type;
};

struct Visitor
{
    void* target;
    bool* found;
    void* context0;
    void* context1;
    void* context2;
    void* context3;
    void* context4;
    void* context5;

    uint32_t FUN_140537fa0(Node** nodeSlot);
};

extern TypeInfo* DAT_1459da170;

void FUN_14054b260(void* target);
bool FUN_1405448c0(void* context0, void* context1, Node** nodeSlot, void* context2, void* context3, void* context4,
                   void* context5);

uint32_t Visitor::FUN_140537fa0(Node** nodeSlot)
{
    Node* node = *nodeSlot;
    if (node)
    {
        if (node->type == DAT_1459da170)
        {
            FUN_14054b260(target);
            return 1;
        }
        bool result = FUN_1405448c0(context0, context1, nodeSlot, context2, context3, context4, context5);
        *found = (result || *found) ? 1 : 0;
    }
    return 1;
}
}   // namespace f4m_140537fa0
