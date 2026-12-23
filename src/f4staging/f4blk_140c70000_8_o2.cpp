// src/f4staging/f4blk_140c70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140c78020
namespace f4m_140c78020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78020(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78020

// @f4 0x140c78070
namespace f4m_140c78070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78070(ManagedObject* const& object)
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
}   // namespace f4m_140c78070

// @f4 0x140c78150
namespace f4m_140c78150 {
struct FormIDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t* begin() { return size == 0 ? 0 : static_cast<uint32_t*>(data); }
    uint32_t* end() { return size == 0 ? 0 : static_cast<uint32_t*>(data) + size; }
};

class FormIDArrayIterator
{
public:
    FormIDArrayIterator(uint32_t* ptr) : ptr(ptr) {}
    FormIDArrayIterator(FormIDArray& array) : ptr(array.end()) {}
    ~FormIDArrayIterator() {}

    bool operator!=(const FormIDArrayIterator& other) const { return ptr != other.ptr; }
    FormIDArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }

    uint32_t* ptr;
};

int FUN_140c77c70(void* context, uint32_t* item, int flags);

// src: reasoned name (visits each element until the visitor stops returning 1)
void VisitArrayElements(FormIDArray* items, void* context)
{
    FormIDArrayIterator it = items->begin();
    int result = 1;
    for (; it != FormIDArrayIterator(*items) && result == 1; ++it) {
        result = FUN_140c77c70(context, it.ptr, 0);
    }
}
}   // namespace f4m_140c78150

// @f4 0x140c783d0
namespace f4m_140c783d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140c783d0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140c783d0

// @f4 0x140c783e0
namespace f4m_140c783e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_140c783e0(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_140c783e0

// @f4 0x140c783f0
namespace f4m_140c783f0 {
uint8_t FUN_140c6c5e0(void*);
void FUN_140c6c7d0(void*, float);

uint32_t FUN_140c783f0(void* object)
{
    uint8_t result = FUN_140c6c5e0(object);
    if (result != 0) {
        FUN_140c6c7d0(object, 1.0f);
    }
    return result;
}
}   // namespace f4m_140c783f0

// @f4 0x140c78430
namespace f4m_140c78430 {
class NonActorMagicTarget;

bool FUN_140c78430(const NonActorMagicTarget*)
{
    return true;
}
}   // namespace f4m_140c78430

// @f4 0x140c78440
namespace f4m_140c78440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_140c78440(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140c78440

// @f4 0x140c78450
namespace f4m_140c78450 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c78450(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c78450

// @f4 0x140c78460
namespace f4m_140c78460 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c78460(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78460

// @f4 0x140c784e0
namespace f4m_140c784e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c784e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c784e0

// @f4 0x140c78570
namespace f4m_140c78570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78570(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78570

// @f4 0x140c785c0
namespace f4m_140c785c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c785c0(ManagedObject* const& object)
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
}   // namespace f4m_140c785c0

// @f4 0x140c78640
namespace f4m_140c78640 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c78640(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c78640

// @f4 0x140c78660
namespace f4m_140c78660 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c78660(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c78660

// @f4 0x140c78690
namespace f4m_140c78690 {
void FUN_141b10d00(char*);
void FUN_141b10fd0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c78690(char* arg0)
{
    FUN_141b10fd0(arg0);
    FUN_141b10d00((arg0 + 0x10));
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = 0x0;
    return arg0;
}
}   // namespace f4m_140c78690

// @f4 0x140c786e0
namespace f4m_140c786e0 {
void FUN_140c6afb0(void*, int);
void FUN_140c72320(void*);

void FUN_140c786e0(void* apArg1)
{
    FUN_140c6afb0(apArg1, 0);
    FUN_140c72320(apArg1);
}
}   // namespace f4m_140c786e0

// @f4 0x140c78700
namespace f4m_140c78700 {
struct Object;

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
	Member38_Object k38;
};

extern void* DAT_142c4bdf0[];
void FUN_140c6afb0(void*, unsigned int);
void FUN_140c72320(void*);
void FUN_140c6b230(void*);

void FUN_140c78700(Object* apThis)
{
	FUN_140c6afb0(&apThis->k38, 0);
	FUN_140c72320(&apThis->k38);
	FUN_140c6b230(&apThis->k18);
	apThis->pVtable = DAT_142c4bdf0;
}
}   // namespace f4m_140c78700

// @f4 0x140c78750
namespace f4m_140c78750 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-in for the member at 0x18; its destructor is FUN_140c6b230.
class MemberA_FUN_140c6b230
{
public:
    ~MemberA_FUN_140c6b230() throw();
    char data[0x20];
};

// Stand-in for the member at 0x38; its destructor is FUN_140c72320.
class MemberB_FUN_140c72320
{
public:
    ~MemberB_FUN_140c72320() throw();
    char data[0x20];
};

void FUN_140c6afb0(void* member, int flag) throw();

struct Holder_140c78750
{
    ~Holder_140c78750() throw() { FUN_140c6afb0(this, 0); }
    MemberB_FUN_140c72320 inner;
};

// src: RTTI (vtable ??_7BSExtraData@@6B@)
class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    char pad08[0x10];
};

// src: RTTI (class name, virtual slot 0: deleting destructor)
class NonActorMagicTarget : public BSExtraData
{
public:

    void* FUN_140c78750(uint32_t flags);

    MemberA_FUN_140c6b230 a;    // 0x18
    Holder_140c78750 b;    // 0x38
};

void* NonActorMagicTarget::FUN_140c78750(uint32_t flags)
{
    this->NonActorMagicTarget::~NonActorMagicTarget();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140c78750

// @f4 0x140c78850
namespace f4m_140c78850 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c78850(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78850

// @f4 0x140c788a0
namespace f4m_140c788a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c788a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c788a0

// @f4 0x140c788f0
namespace f4m_140c788f0 {
struct DispatchObject140c788f0 { const void* dispatch; };
extern const char DAT_142d30ea8[];
void FUN_140c4e360(DispatchObject140c788f0* self);

DispatchObject140c788f0* FUN_140c788f0(DispatchObject140c788f0* self)
{
    FUN_140c4e360(self);
    self->dispatch = DAT_142d30ea8;
    return self;
}
}   // namespace f4m_140c788f0

// @f4 0x140c78920
namespace f4m_140c78920 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d30ea8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c78920_Tls {
    uint32_t prev;
    _140c78920_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c78920_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c78920_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c78920(void* a, void* b, void* c) {
    _140c78920_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c78920_Obj* obj = (_140c78920_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d30ea8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c78920

// @f4 0x140c789e0
namespace f4m_140c789e0 {
class OpenEffectReference;

// src: reasoned layout from this function: the effect's magic target (slot 2 its reference, slot 3 a state test)
class OpenEffectTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual OpenEffectReference* v02();
    virtual bool v03();
};

// src: RTTI (.?AVOpenEffect@@, an ActiveEffect); fields from this function
struct OpenEffectView {
    uint8_t unk00[0x58];
    OpenEffectTarget* target;   // 58
};

void* FUN_14047fee0(OpenEffectReference* reference);       // the reference's lock data
float FUN_140c4eb90(OpenEffectView* effect);               // the effect's magnitude
int32_t FUN_1400b7eb0(int32_t level);                      // the lock level's rank
int32_t FUN_14047ffb0(OpenEffectReference* reference);     // the reference's lock level
void FUN_14047ffe0(OpenEffectReference* reference);        // unlocks the reference

// src: RTTI (slot 22 of OpenEffect's vtable); the function's name is not known. Unlocks the target reference when it
// is locked and the effect's magnitude ranks at least as high as the lock.
void FUN_140c789e0(OpenEffectView* effect)
{
    OpenEffectReference* reference = effect->target->v02();
    if (reference && !effect->target->v03()) {
        void* lock = FUN_14047fee0(reference);
        int32_t strength = FUN_1400b7eb0(static_cast<int32_t>(FUN_140c4eb90(effect)));
        int32_t level = FUN_1400b7eb0(FUN_14047ffb0(reference));
        if (lock && strength >= level) {
            FUN_14047ffe0(reference);
        }
    }
}
}   // namespace f4m_140c789e0

// @f4 0x140c78a70
namespace f4m_140c78a70 {
// The service object the owner holds; only the two virtual slots this check
// uses are named.  src: reasoned name (virtual interface)
struct Service
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual Service* GetActive();   // vtable +0x10
    virtual bool IsBlocked();       // vtable +0x18
};

struct Owner
{
    Service* service;   // 0x00
};

// The input query behind the two button codes.  src: reasoned name
extern "C" bool FUN_1403f3850(int code);

// Whether the owner's service is present and active, is not blocked, and one
// of the two input buttons is held.  src: reasoned name
extern "C" bool FUN_140c78a70(Owner* self)
{
    return self->service
        && self->service->GetActive()
        && !self->service->IsBlocked()
        && (FUN_1403f3850(0x20) || FUN_1403f3850(0x1f));
}
}   // namespace f4m_140c78a70

// @f4 0x140c78ae0
namespace f4m_140c78ae0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c78ae0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78ae0

// @f4 0x140c78b60
namespace f4m_140c78b60 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c78b60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78b60

// @f4 0x140c78be0
namespace f4m_140c78be0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void FUN_14000eea0(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1458cd0a0;

// Visitor that passes each visited object to the manager's registry with a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool FUN_140c78be0(TargetObject** object);
};

// Hands the object (if any) to the registry and keeps visiting.
bool RegisterVisitor::FUN_140c78be0(TargetObject** object)
{
    if (*object)
        FUN_14000eea0(&DAT_1458cd0a0->registry, *object, id);
    return false;
}
}   // namespace f4m_140c78be0

// @f4 0x140c78c70
namespace f4m_140c78c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78c70(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78c70

// @f4 0x140c78cc0
namespace f4m_140c78cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78cc0(ManagedObject* const& object)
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
}   // namespace f4m_140c78cc0

// @f4 0x140c78d40
namespace f4m_140c78d40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c78d40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c78d40

// @f4 0x140c78d60
namespace f4m_140c78d60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c78d60(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c78d60

// @f4 0x140c78d90
namespace f4m_140c78d90 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c78d90 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c78d90 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c78d90* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c78d90* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c78d90(void* context, Entry140c78d90** item)
{
    EntryManager140c78d90* manager = DAT_1458cd0a0;
    Entry140c78d90* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c78d90

// @f4 0x140c78de0
namespace f4m_140c78de0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78de0(ManagedObject* const& object)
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
}   // namespace f4m_140c78de0

// @f4 0x140c78e70
namespace f4m_140c78e70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class OpenEffect;

void FUN_140c4e550(OpenEffect* object);  // OpenEffect's destructor

// src: RTTI (slot 0 of OpenEffect's vtable, .?AVOpenEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(OpenEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c78e70

// @f4 0x140c78f40
namespace f4m_140c78f40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c78f40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78f40

// @f4 0x140c78f90
namespace f4m_140c78f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c78f90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78f90

// @f4 0x140c78fe0
namespace f4m_140c78fe0 {
struct DispatchObject140c78fe0 { const void* dispatch; };
extern const char DAT_142d310a8[];
void FUN_140c8a820(DispatchObject140c78fe0* self);

DispatchObject140c78fe0* FUN_140c78fe0(DispatchObject140c78fe0* self)
{
    FUN_140c8a820(self);
    self->dispatch = DAT_142d310a8;
    return self;
}
}   // namespace f4m_140c78fe0
