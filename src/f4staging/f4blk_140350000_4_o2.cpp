// src/f4staging/f4blk_140350000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140354000
namespace f4m_140354000 {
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

bool FUN_140354000(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140354000

// @f4 0x140354050
namespace f4m_140354050 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140354050(ManagedObject* const& object)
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
}   // namespace f4m_140354050

// @f4 0x1403540b0
namespace f4m_1403540b0 {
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

bool FUN_1403540b0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403540b0

// @f4 0x140354100
namespace f4m_140354100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140354100(ManagedObject* const& object)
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
}   // namespace f4m_140354100

// @f4 0x140354180
namespace f4m_140354180 {
class TESForm;
class FormEntryArray;

struct FormEntry140354180 {
    TESForm* form;
};

struct FormTypeCollector140354180 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140354180* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140354180(FormTypeCollector140354180* collector, const FormEntry140354180& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140354180

// @f4 0x1403541c0
namespace f4m_1403541c0 {
void FUN_1400115b0(void* apArg1);

int FUN_1403541c0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1403541c0

// @f4 0x140354240
namespace f4m_140354240 {
extern "C" int FUN_1403564d0(void* p, void* v);
extern "C" void FUN_140355450(void* p, void* out);

struct Self140354240 { void* f00; };
struct Other140354240 { void* unused; };

void FUN_140354240(Self140354240* self, Other140354240* other)
{
    void* v = self->f00;
    void* p = (char*)other + 0x88;
    if (FUN_1403564d0(p, v) == 1) {
        void* local = v;
        FUN_140355450(p, &local);
    }
}
}   // namespace f4m_140354240

// @f4 0x140354300
namespace f4m_140354300 {
// The object being acted on, with its type byte.
struct Target
{
    unsigned char pad[0xc2];
    unsigned char type;   // 0xc2
};

// The two pointers handed to the registered handler.
struct Arguments
{
    void** first;         // 0x00
    void** second;        // 0x08
};

// The event data: flags select the handler.
struct Event
{
    unsigned char pad08[8];
    uint32_t flags;       // 0x08
};

// One handler slot: the function pointer and its data.
struct HandlerEntry
{
    void* handler;        // 0x00
    unsigned char pad08[0x28];
};

// The dispatcher state.
struct Dispatcher
{
    int32_t* type;        // 0x00
    bool* firstFlag;      // 0x08
    bool* secondFlag;     // 0x10
    Arguments* arguments; // 0x18
    void** object;        // 0x20
    bool* thirdFlag;      // 0x28
};

typedef void (*Handler)(void* first, void* event, void* second, bool flag);

extern "C" unsigned char DAT_1436e64c0[];

// Dispatches the event to the handler registered for its type.
extern "C" int32_t FUN_140354300(Dispatcher* self, Event* event)
{
    if (*self->type != 3)
    {
        uint32_t selection = (event->flags >> 0xb) & 3;
        if (selection == 1)
            *self->firstFlag = true;
        else if (selection == 2)
            *self->secondFlag = true;
    }

    if (*self->type == 3 || ((event->flags >> 0xb) & 3) == (uint32_t)*self->type)
    {
        bool flag = *self->thirdFlag;
        Target* target = (Target*)*self->object;
        Arguments* arguments = self->arguments;
        if (target == 0 || target->type == 0 || target->type == 0x2b)
        {
            uint32_t index = event->flags & 0x7ff;
            if (index < 0x5f)
            {
                Handler handler = (Handler)((HandlerEntry*)DAT_1436e64c0)[index].handler;
                if (handler != 0)
                    handler(*arguments->first, event, *arguments->second, flag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140354300

// @f4 0x1403544a0
namespace f4m_1403544a0 {
extern "C" void FUN_140356420(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t FUN_1403544a0(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    FUN_140356420(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_1403544a0

// @f4 0x140354530
namespace f4m_140354530 {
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
int FUN_140354530(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140354530

// @f4 0x140354630
namespace f4m_140354630 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void FUN_140356420(WorkSection* section, void* context);

int FUN_140354630(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    FUN_140356420(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140354630

// @f4 0x1403546d0
namespace f4m_1403546d0 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1403543d0(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1403543d0(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1403546d0(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1403546d0(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1403546d0

// @f4 0x140354750
namespace f4m_140354750 {
void* FUN_14003ca20(uint32_t value);
int FUN_140354630(void* object, void* found, uint32_t* source);

int FUN_140354750(void** object, uint32_t* source)
{
    void* found = FUN_14003ca20(*source);
    if (found != NULL)
        return FUN_140354630(*object, found, source);
    return 1;
}
}   // namespace f4m_140354750

// @f4 0x140354bd0
namespace f4m_140354bd0 {
// The interface forms implement when they hold keywords.
class IKeywordFormBase {
public:
    int unk00;
};

// The fields of a weapon before its keyword component (0x158 bytes in the 2019 layout).
class TESObjectWEAPPrefix {
public:
    int unk000;
    char unk004[0x154];
};

// A weapon; its keyword interface object is the second base, at 0x158.
class TESObjectWEAP : public TESObjectWEAPPrefix, public IKeywordFormBase {
};

// The engine's dynamic array over a scrap allocator.
template <class T, class Alloc>
class BSTArray {
public:
    Alloc allocator;
    BSTArrayBase base;

    template <class U>
    unsigned int Add(U* aP0);
};

template <class T, class Alloc>
template <class U>
unsigned int BSTArray<T, Alloc>::Add(U* aP0) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(&allocator),
                                           allocator.capacity, sizeof(T));
    if (index != static_cast<uint32_t>(-1)) {
        T* p = &static_cast<T*>(allocator.data)[index];
        if (p)
            *p = aP0;
    }
    return index;
}

// src: PC_PDB_2019 0x140354bd0
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::Add<TESObjectWEAP>(TESObjectWEAP* aP0);
}   // namespace f4m_140354bd0

// @f4 0x140354c50
namespace f4m_140354c50 {
// Vtable of the scrap-array allocator functor.
extern const unsigned char DAT_142c49db8[];

// The keyword-form interface of a form.  src: PDB 1.10.155
class IKeywordFormBase {
public:
    void* vftable;
};

namespace {

// Scrap-heap based array allocator.  src: PDB 1.10.155
struct ScrapHeap;

// Array of keyword-form pointers with a scrap-heap allocator.  src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    KeywordFormArray* allocator;
};

}  // namespace

// The form header and the keyword-form component of a race form.  src: PDB 1.10.155
struct TESForm {
    char pad00[0x80];
};

struct BGSKeywordForm : TESForm, IKeywordFormBase {
};

class TESRace : public BGSKeywordForm {
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESRace *>  src: PDB 1.10.155
uint32_t FUN_140354c50(KeywordFormArray* this_, TESRace* apItem)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c49db8;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = apItem;
    }
    return index;
}
}   // namespace f4m_140354c50

// @f4 0x140354cd0
namespace f4m_140354cd0 {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject140354cd0
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm140354cd0
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct Projectile140354cd0 : public TESForm140354cd0, public BSHandleRefObject140354cd0
{
};

struct ProjectileSmartPtr140354cd0
{
    Projectile140354cd0* m_pObject;
};

struct ProjectileArray140354cd0
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t FUN_140354cd0(ProjectileArray140354cd0* arr, ProjectileSmartPtr140354cd0* item)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Projectile140354cd0* tmp = item->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
        Projectile140354cd0** element = reinterpret_cast<Projectile140354cd0**>(arr->data) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject140354cd0*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject140354cd0* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (item->m_pObject)
    {
        BSHandleRefObject140354cd0* ref = item->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace f4m_140354cd0

// @f4 0x140354da0
namespace f4m_140354da0 {
uint8_t FUN_1402fbcc0(void* context, uint8_t a, uint8_t b);

void FUN_140354da0(void* context, uint8_t* a, const uint8_t* b)
{
    *a = FUN_1402fbcc0(context, *a, *b);
}
}   // namespace f4m_140354da0

// @f4 0x140354dc0
namespace f4m_140354dc0 {
struct ScatterEntry_140354dc0 {
    uint32_t key;
    uint32_t val;
    ScatterEntry_140354dc0* next;
};

struct OutFunctor_140354dc0 {
    uint32_t* outVal;
};

struct ScatterTable_140354dc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140354dc0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140354dc0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140354dc0& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140354dc0
bool ScatterTable_140354dc0::ConditionalRemoveAt(ScatterEntry_140354dc0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140354dc0& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140354dc0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_140354dc0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140354dc0* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140354dc0), next, sizeof(ScatterEntry_140354dc0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140354dc0

// @f4 0x140354ff0
namespace f4m_140354ff0 {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140354ff0(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, uint32_t start, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140354ff0
