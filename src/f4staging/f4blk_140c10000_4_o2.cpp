// src/f4staging/f4blk_140c10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c14000
namespace f4m_140c14000 {
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155

uint32_t FUN_141b10d80(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized  // src: PDB 1.10.155

// BSTArray<EffectItem*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct EffectItemArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// An effect item holds a pointer to its data-component array.  // src: PDB 1.10.155
struct EffectItem {
    EffectItemArray* data;  // +0x00
};

// The allocator callback value passed to BSTArrayBase::AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;
    void* allocator;
};

// <lambda_21694398a247d460163b71caaa8f2437>::operator()  // src: PDB 1.10.155
uint32_t FUN_140c14000(EffectItem* apItem, uint64_t a2)
{
    EffectItemArray* array = apItem->data;
    uint64_t value = a2;
    const void* vtable = DAT_142c4a948;
    uint32_t capacity = array->allocator.capacity;
    AllocatorFunctor functorStorage;
    BSTArrayBase::IAllocatorFunctor* functor = reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functorStorage);
    BSTArrayBase* arrayBase = &array->base;
    uint32_t itemSize = 8;
    functorStorage.vftable = vtable;
    functorStorage.allocator = array;
    uint32_t index = FUN_141b10d80(arrayBase, *functor, capacity, itemSize);
    if (index != 0xFFFFFFFFu) {
        uint64_t* slot = reinterpret_cast<uint64_t*>(array->allocator.data) + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
    return 1;
}
}   // namespace f4m_140c14000

// @f4 0x140c140a0
namespace f4m_140c140a0 {
extern void* DAT_145aa4388;

class Str_FUN_141b427e0
{
public:
    ~Str_FUN_141b427e0() throw();
    void* p;
};

Str_FUN_141b427e0* FUN_141b42740(Str_FUN_141b427e0* self, const char* s) throw();

struct Data_140c140a0
{
    char pad[0xd8];
    void* effect;       // 0xd8
};

struct Form_140c140a0
{
    char pad[0x70];
    uint32_t flags;     // 0x70
    bool IsFlagSet() const { return (flags >> 15) & 1; }
};

struct Base_140c140a0
{
    char pad[0x10];
    Data_140c140a0* data;    // 0x10
    char pad2[8];
    char list[1];            // 0x20
    bool FUN_14072af80(void* a, void* b) throw();
};

struct Ref_140c140a0
{
    char pad[0x10];
    Form_140c140a0* form;     // 0x10
    char pad2[8];
    char sub[1];               // 0x20
};

struct Ctx_140c140a0
{
    void* a;
    void* b;
};

bool FUN_14072af80(void* list, void* a, void* b) throw();
bool FUN_140070090(Form_140c140a0* form, void* a, void* b) throw();
float FUN_14006d1d0(Ref_140c140a0* r) throw();
const char* FUN_14069f7f0(void* effect) throw();
void FUN_140c0f460(void* owner, Str_FUN_141b427e0* name, float v, void* ctx) throw();

struct Owner_140c140a0 { void* a; void** b; };

int FUN_140c140a0(Ctx_140c140a0* self, Ref_140c140a0* ref)
{
    if (ref->form && !ref->form->IsFlagSet())
    {
        if (FUN_14072af80(ref->sub, DAT_145aa4388, DAT_145aa4388) && FUN_140070090(ref->form, DAT_145aa4388, DAT_145aa4388))
        {
            void* effect = *(void**)((char*)ref->form + 0xd8);
            float v = FUN_14006d1d0(ref);
            if (effect && v > 0.0f)
            {
                const char* n = FUN_14069f7f0(effect);
                if (n && *n)
                {
                    Str_FUN_141b427e0 tmp;
                    const char* nn = FUN_14069f7f0(effect);
                    Str_FUN_141b427e0* r = FUN_141b42740(&tmp, nn);
                    FUN_140c0f460(*(void**)self->b, r, v, self->a);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c140a0

// @f4 0x140c141b0
namespace f4m_140c141b0 {
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        bool IsHidden() const { return (static_cast<uint8_t>(uiFlags >> 5) & 1) != 0; }

        void* vtable;
        void* pNextStack;
        void* pExtra;
        uint64_t uiReserved;
        uint32_t iCount;
        uint16_t uiFlags;
    };
};

namespace InventoryUserUIUtils
{
    bool FUN_140aed530(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

class PipboyInventoryData
{
public:
    void FUN_140c0d7b0(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackIndex);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct AddStackFunctor
{
    uint32_t& uiTotalCount;
    const BGSInventoryItem*& pItem;
    uint32_t& uiStackIndex;
    PipboyInventoryData* pInventoryData;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);
};

// src: PC_PDB_2019 0x140c141b0
BSContainer::ForEachResult AddStackFunctor::operator()(const BGSInventoryItem::Stack& arStack)
{
    uiTotalCount += arStack.iCount;
    if (!arStack.IsHidden() && InventoryUserUIUtils::FUN_140aed530(*pItem, uiStackIndex) && arStack.iCount > 0)
    {
        pInventoryData->FUN_140c0d7b0(pItem, &arStack, uiStackIndex);
    }
    ++uiStackIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_140c141b0

// @f4 0x140c14250
namespace f4m_140c14250 {
extern "C" void* FUN_140c10370(void* self, void* key, void* arg);
extern "C" void FUN_140c0fcb0(void* self, uint8_t flag, void* key);

struct FUN_140c14250_Struct {
    void* unk00;
    void** unk08;
};

extern "C" int FUN_140c14250(FUN_140c14250_Struct* self, void* arg)
{
    void* result = FUN_140c10370(self->unk00, *self->unk08, arg);
    if (result != nullptr) {
        void** p = self->unk08;
        void* v = *p;
        void* inner = *static_cast<void**>(v);
        uint8_t flag = *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(inner) + 0x1A);
        FUN_140c0fcb0(self->unk00, flag, *static_cast<void**>(result));
    }
    return 1;
}
}   // namespace f4m_140c14250

// @f4 0x140c142b0
namespace f4m_140c142b0 {
uint32_t FUN_140c47b10(char*);
void FUN_140c15260(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c142b0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140c47b10(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(value2);
    FUN_140c15260(value3, result1);
    return 1;
}
}   // namespace f4m_140c142b0

// @f4 0x140c146a0
namespace f4m_140c146a0 {
struct ActorValueInfo {
    uint8_t pad[0x1a];
    uint8_t code; // +0x1a
};

struct Iter {
    ActorValueInfo** p;

    ActorValueInfo* operator*() const { return *p; }
    Iter& operator++() { ++p; return *this; }
    bool operator!=(Iter const& other) const { return p != other.p; }
};

struct ValueList {
    uint8_t pad[0x20];
    ActorValueInfo** data; // +0x20
    uint32_t capacity; // +0x28
    uint32_t pad2c;
    uint32_t size; // +0x30

    bool empty() const { return size == 0; }
    Iter begin() const { Iter it; it.p = empty() ? 0 : static_cast<ActorValueInfo**>(data); return it; }
    Iter end() const { Iter it; it.p = empty() ? 0 : static_cast<ActorValueInfo**>(data) + size; return it; }
};

extern void* DAT_145aa4388;
extern ValueList* DAT_1459dde48;
int FUN_140eb06b0(void*) throw();

bool FUN_140c146a0(ActorValueInfo const& rActorValue)
{
    if (FUN_140eb06b0(DAT_145aa4388) == 6)
    {
        if (DAT_1459dde48 != 0)
        {
            for (ActorValueInfo* info : *DAT_1459dde48)
            {
                if (info && info->code == 0x62 && info == &rActorValue)
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140c146a0

// @f4 0x140c14780
namespace f4m_140c14780 {
struct Target;
void FUN_140c105b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c14780(Target** slot)
{
    FUN_140c105b0(*slot);
    return 1;
}
}   // namespace f4m_140c14780

// @f4 0x140c147b0
namespace f4m_140c147b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c147b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c147b0

// @f4 0x140c14830
namespace f4m_140c14830 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c14830(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c14830

// @f4 0x140c148b0
namespace f4m_140c148b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c148b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c148b0

// @f4 0x140c14940
namespace f4m_140c14940 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c14940(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c14940

// @f4 0x140c14960
namespace f4m_140c14960 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c14960(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c14960

// @f4 0x140c149b0
namespace f4m_140c149b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c149b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c149b0

// @f4 0x140c14a00
namespace f4m_140c14a00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c14a00(ManagedObject* const& object)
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
}   // namespace f4m_140c14a00

// @f4 0x140c14a80
namespace f4m_140c14a80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c14a80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c14a80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c14a80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c14a80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c14a80(void* context, Entry140c14a80** item)
{
    EntryManager140c14a80* manager = DAT_1458cd0a0;
    Entry140c14a80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c14a80

// @f4 0x140c14ad0
namespace f4m_140c14ad0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c14ad0(ManagedObject* const& object)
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
}   // namespace f4m_140c14ad0

// @f4 0x140c14b90
namespace f4m_140c14b90 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140c11f00(void*, void*);
int FUN_140c14b90(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140c11f00(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140c14b90

// @f4 0x140c14d10
namespace f4m_140c14d10 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int FUN_140c18df0(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_140c18df0(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_140c18df0(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140c14d10

// @f4 0x140c14e00
namespace f4m_140c14e00 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140c14d10(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140c14e00(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140c14d10(range, items, low, high);
        if (split != 0) {
            FUN_140c14e00(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140c14e00

// @f4 0x140c14e90
namespace f4m_140c14e90 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140c14e90: hash a 64-bit value with the supplied seed.
uint32_t FUN_140c14e90(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c14e90

// @f4 0x140c14eb0
namespace f4m_140c14eb0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c14eb0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c14eb0

// @f4 0x140c14ed0
namespace f4m_140c14ed0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140c14ed0: hash a 64-bit value with the supplied seed.
uint32_t FUN_140c14ed0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140c14ed0

// @f4 0x140c14ef0
namespace f4m_140c14ef0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c14ef0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140c14ef0

// @f4 0x140c14f10
namespace f4m_140c14f10 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_140c14f10(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140c14f10

// @f4 0x140c14f30
namespace f4m_140c14f30 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140c14f30(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140c14f30

// @f4 0x140c14fd0
namespace f4m_140c14fd0 {
struct ScatterTableEntry140c14fd0
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c14fd0* next;
};

struct ScatterTable140c14fd0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c14fd0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_140c14fd0(ScatterTable140c14fd0* table, ScatterTableEntry140c14fd0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c14fd0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c14fd0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140c14fd0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c14fd0
