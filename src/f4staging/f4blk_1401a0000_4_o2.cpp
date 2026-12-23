// src/f4staging/f4blk_1401a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <Windows.h>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401a4050
namespace f4m_1401a4050 {
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSInventoryInterface {
public:
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner, unsigned int removedStackID,
                           unsigned int replacementStackID);

private:
    struct Agent {
        unsigned int itemHandle;
        BSPointerHandle<TESObjectREFR> owner;
        unsigned short stackID;
        unsigned short refCount;
    };

    char inventoryData[0xb8];
    BSTArray<Agent> agents;
};

extern "C" CRITICAL_SECTION DAT_1458d4958;

// src: PC_PDB_2019 0x1401a4050
void BGSInventoryInterface::HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner,
                                              unsigned int removedStackID,
                                              unsigned int replacementStackID)
{
    EnterCriticalSection(&DAT_1458d4958);
    bool searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        const Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == removedStackID) {
            agents.RemoveAt(index);
            searching = false;
        }
    }

    searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == replacementStackID) {
            agent.stackID = static_cast<unsigned short>(removedStackID);
            searching = false;
        }
    }
    LeaveCriticalSection(&DAT_1458d4958);
}
}   // namespace f4m_1401a4050

// @f4 0x1401a4170
namespace f4m_1401a4170 {
// Under the global lock (DAT_1458d4958), looks the key up in the table at +0xb8 (FUN_1401a4800, which reports
// whether it found the entry) and, when found, increments that entry's use count (16 bits at +0xa of the 12-byte
// entries). Real names unknown.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

extern _RTL_CRITICAL_SECTION DAT_1458d4958;

struct Entry1401a4170
{
    char unk00[0x0a];
    uint16_t useCount;   // 0a
};

struct Cache1401a4170;

struct Table1401a4170
{
    uint32_t FUN_1401a4800(void* key, Cache1401a4170* owner, bool* found);

    Entry1401a4170* entries;   // 00
};

struct Cache1401a4170
{
    void AddUse(void* key);

    char unk00[0xb8];
    Table1401a4170 table;   // b8
};

void Cache1401a4170::AddUse(void* key)
{
    EnterCriticalSection(&DAT_1458d4958);
    {
        bool found = false;
        uint32_t index = table.FUN_1401a4800(key, this, &found);
        if (found)
            ++table.entries[index].useCount;
    }
    LeaveCriticalSection(&DAT_1458d4958);
}
}   // namespace f4m_1401a4170

// @f4 0x1401a41f0
namespace f4m_1401a41f0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern uint8_t DAT_1458d4958;

struct Entry {
    uint32_t a;
    uint32_t b;
    uint16_t c;
    uint16_t count;
};

struct Array {
    Entry* data;
};

struct Object {
    uint8_t data[0xb8];
    Array entries;
};

uint32_t FUN_1401a4800(Array*, void*, Object*, bool*);
void FUN_1401a5350(Array*, uint32_t, uint32_t);

static inline void RemoveEntry(Array* arr, void* arg, Object* self)
{
    bool found = false;
    uint32_t idx = FUN_1401a4800(arr, arg, self, &found);
    if (found)
    {
        if (arr->data[idx].count != 0)
        {
            arr->data[idx].count--;
        }
        if (arr->data[idx].count == 0)
        {
            FUN_1401a5350(arr, idx, 1);
        }
    }
}

void FUN_1401a41f0(Object* self, void* arg)
{
    EnterCriticalSection(&DAT_1458d4958);
    RemoveEntry(&self->entries, arg, self);
    LeaveCriticalSection(&DAT_1458d4958);
}
}   // namespace f4m_1401a41f0

// @f4 0x1401a42d0
namespace f4m_1401a42d0 {
// Tests the object for the given internal state.  src: traced callee
extern "C" bool FUN_140098530(void* object, uint32_t state);

// Resolves the object into a lookup key.  src: traced callee
extern "C" void* FUN_14008a430(void* object);

// A global object used as the second call argument.  src: reasoned name
extern "C" void* DAT_1459d7430;

// The invoker table of the callback object.  src: reasoned name
struct CallbackVtable {
    void* slot0;                                       // 0x00
    bool (*invoke)(void* self, void* a, void* b);      // 0x08
};

// A callback object: a vtable followed by its captured state.
// src: reasoned name
struct Callback {
    CallbackVtable* vtable;  // 0x00
};

// The holder of the callback at offset 8.  src: reasoned name
struct CallbackHolder {
    uint8_t pad00[0x08];  // 0x00
    Callback callback;    // 0x08
};

// The intermediate link.  src: reasoned name
struct CallbackOwner {
    CallbackHolder* holder;  // 0x00
};

// The object updated by the call.  src: reasoned name
struct Self {
    CallbackOwner* owner;  // 0x00
    uint32_t* out;         // 0x08
    uint32_t* counter;     // 0x10
};

// The parameter block: the object at 0x18.  src: reasoned name
struct Param {
    uint8_t pad00[0x18];  // 0x00
    void* object;         // 0x18
};

// Runs the callback and copies the counter out on success.
// src: reasoned name

int32_t FUN_1401a42d0(Self* self, Param* param)
{
    if (FUN_140098530(param->object, 0x20))
        goto fail;

    {
        void* global = DAT_1459d7430;
        if (!self->owner->holder->callback.vtable->invoke(
                &self->owner->holder->callback, global,
                FUN_14008a430(param->object)))
            goto fail;
    }

    *self->out = *self->counter;
    return 0;

fail:
    ++*self->counter;
    return 1;
}
}   // namespace f4m_1401a42d0

// @f4 0x1401a4390
namespace f4m_1401a4390 {
bool FUN_140098530(void *object, uint32_t mode);

int32_t FUN_1401a4390(void *object, void *input) {
  char *bytes = static_cast<char *>(object);
  char *source = static_cast<char *>(input);
  bool result = FUN_140098530(*reinterpret_cast<void **>(source + 0x18), 0x20);
  if (!result) {
    **reinterpret_cast<int32_t **>(bytes) =
        **reinterpret_cast<int32_t **>(bytes + 8);
    **reinterpret_cast<int32_t **>(bytes + 0x10) =
        *reinterpret_cast<int32_t *>(source + 0x20);
    return 0;
  }
  ++**reinterpret_cast<int32_t **>(bytes + 8);
  return 1;
}
}   // namespace f4m_1401a4390

// @f4 0x1401a4400
namespace f4m_1401a4400 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a4400(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a4400

// @f4 0x1401a4480
namespace f4m_1401a4480 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401a4480(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401a4480

// @f4 0x1401a4530
namespace f4m_1401a4530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a4530(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401a4530

// @f4 0x1401a4580
namespace f4m_1401a4580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a4580(ManagedObject* const& object)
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
}   // namespace f4m_1401a4580

// @f4 0x1401a4600
namespace f4m_1401a4600 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401a4600(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401a4600

// @f4 0x1401a4620
namespace f4m_1401a4620 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401a4620(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401a4620

// @f4 0x1401a4650
namespace f4m_1401a4650 {
// src: PC_PDB_2019 0x1401a4650

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BGSInventoryInterface {
public:
    // One inventory agent (12 bytes).  src: PC_PDB_2019 (BGSInventoryInterface::Agent)
    struct Agent {
        Agent(unsigned int auiHandleID, BSPointerHandle<TESObjectREFR> ahOwner, unsigned int auiItemIndex)
            : uiHandleID(auiHandleID), hOwner(ahOwner), usItemIndex((uint16_t)auiItemIndex), usRefCount(1) {}
        uint32_t uiHandleID;
        BSPointerHandle<TESObjectREFR> hOwner;
        uint16_t usItemIndex;
        uint16_t usRefCount;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2);

private:
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1, P2 aP2) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1, aP2);
        }
    }
};

// Appends an agent built in place; returns its index, or -1.  src: PC_PDB_2019 0x1401a4650
template <>
template <>
unsigned int BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Add<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(unsigned int aP0, BSPointerHandle<TESObjectREFR> aP1, unsigned int aP2)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BGSInventoryInterface::Agent));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(uiIndex, 1, aP0, aP1, aP2);
    }
    return uiIndex;
}
}   // namespace f4m_1401a4650

// @f4 0x1401a4760
namespace f4m_1401a4760 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1401a4760(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a4760

// @f4 0x1401a47b0
namespace f4m_1401a47b0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1401a47b0(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a47b0

// @f4 0x1401a4800
namespace f4m_1401a4800 {
// One entry of the searched array: a 32-bit key followed by two payload fields.
struct KeyedEntry {
    uint32_t key;
    uint32_t payload;
    uint32_t extra;
};

// The searched dynamic array: the element block, its capacity and the element count.
struct KeyedEntryArray {
    KeyedEntry* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

// Binary search of the array for the entry whose key matches; reports whether it was found
// and returns its index, or the index where the entry would be inserted.
// src: reasoned name (ordered keyed array lookup)
int FUN_1401a4800(KeyedEntryArray* array, const uint32_t* key, uint32_t unusedFlags, bool* found)
{
    *found = false;
    int count = (int)array->count;
    int foundIndex = -1;
    if (count == 0) {
        return 0;
    }

    int low = 0;
    int high = count - 1;
    while (low <= high && foundIndex == -1) {
        uint32_t mid = low + ((high - low) >> 1);
        uint32_t searchKey = *key;
        uint32_t entryKey = array->entries[mid].key;
        int compare = (searchKey < entryKey) ? -1 : (int)(searchKey > entryKey);
        if (compare > 0) {
            low = mid + 1;
        } else if (compare < 0) {
            high = mid - 1;
        } else {
            foundIndex = mid;
            *found = true;
        }
    }

    if (foundIndex != -1) {
        return foundIndex;
    }
    return low;
}
}   // namespace f4m_1401a4800

// @f4 0x1401a4930
namespace f4m_1401a4930 {
// addr: 0x1401a4930
// src: FUN_1401a4930 reasoned from disassembly
struct ExtraBase_1401a4930 {};
enum EXTRA_FLAGS_ENUM : int { EF_20 = 0x20 };
struct ExtraDataList : ExtraBase_1401a4930 { bool GetExtraFlag(EXTRA_FLAGS_ENUM f) const; };
struct Stack_1401a4930 { void* pad0; void* pad1; Stack_1401a4930* next; ExtraDataList* extra; unsigned int count; };
struct Item_1401a4930 { void* obj; Stack_1401a4930* stacks; };
struct Fn_1401a4930 { unsigned int* a; unsigned int* b; unsigned int* c; };
int FUN_1401a4930(Item_1401a4930* self, Fn_1401a4930* fn)
{
 int r = 1;
 Stack_1401a4930* s = self->stacks;
 while (s != 0) {
    if (!s->extra->GetExtraFlag((EXTRA_FLAGS_ENUM)0x20)) {
        *fn->a = *fn->b; *fn->c = s->count; r = 0;
    } else { ++*fn->b; r = 1; }
    s = s->next;
 if (r == 1) continue;
 break;
 }
 return r;
}
}   // namespace f4m_1401a4930

// @f4 0x1401a4990
namespace f4m_1401a4990 {
struct TESForm;
bool FUN_140098530(TESForm* form, uint32_t flag);
void* FUN_14008a430(TESForm* form);

extern void* DAT_1459d7430;

class FormChecker {
public:
    virtual void v00();
    virtual bool Check(void* filter, void* data);
};

struct CheckTarget {
    void* unk00;
    FormChecker checker;
};

struct SearchContext {
    CheckTarget** target;
    uint32_t* foundIndex;
    uint32_t* index;
};

struct FormNode {
    uint8_t unk00[0x10];
    FormNode* next;
    TESForm* form;
};

struct FormList {
    uint32_t FUN_1401a4990(SearchContext* context);

    void* unk00;
    FormNode* head;
};

// Finds the first form the checker accepts and records its index; 0 when found.
uint32_t FormList::FUN_1401a4990(SearchContext* context) {
    uint32_t result = 1;
    for (FormNode* node = head; result == 1 && node; node = node->next) {
        bool accepted = false;
        if (!FUN_140098530(node->form, 0x20)) {
            TESForm* form = node->form;
            void* filter = DAT_1459d7430;
            accepted = (*context->target)->checker.Check(filter, FUN_14008a430(form));
        }
        if (accepted) {
            *context->foundIndex = *context->index;
            result = 0;
        } else {
            ++*context->index;
            result = 1;
        }
    }
    return result;
}
}   // namespace f4m_1401a4990

// @f4 0x1401a4a40
namespace f4m_1401a4a40 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1401a4a40(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4a40

// @f4 0x1401a4aa0
namespace f4m_1401a4aa0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1401a4aa0(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a4aa0

// @f4 0x1401a4db0
namespace f4m_1401a4db0 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1401a4db0(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::FUN_1401a4db0(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_FavoriteChangedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1401a4db0

// @f4 0x1401a4e10
namespace f4m_1401a4e10 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4e10

// @f4 0x1401a4e50
namespace f4m_1401a4e50 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryInterface_AgentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4e50

// @f4 0x1401a4e90
namespace f4m_1401a4e90 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4e90

// @f4 0x1401a4ec0
namespace f4m_1401a4ec0 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInventoryInterface_AgentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401a4ec0

// @f4 0x1401a4f50
namespace f4m_1401a4f50 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace f4m_1401a4f50

// @f4 0x1401a4f80
namespace f4m_1401a4f80 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryInterface_AgentArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace f4m_1401a4f80

// @f4 0x1401a4fd0
namespace f4m_1401a4fd0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401a4fd0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1401a4fd0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1401a4fd0;
class Unknown1401a4fd0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401a4fd0 {
public:
    virtual ~UnknownSink1401a4fd0();
    virtual int ProcessEvent(const UnknownEvent1401a4fd0* event, Unknown1401a4fd0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401a4fd0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401a4fd0*> sinks;
    BSTArray<UnknownSink1401a4fd0*> pendingRegisters;
    BSTArray<UnknownSink1401a4fd0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1401a4fd0(const UnknownEvent1401a4fd0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401a4fd0::FUN_1401a4fd0(const UnknownEvent1401a4fd0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1401a4fd0
