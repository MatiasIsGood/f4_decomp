// src/f4staging/f4blk_140b10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b16420
namespace f4m_140b16420 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b16420(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b16420

// @f4 0x140b164a0
namespace f4m_140b164a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b164a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b164a0

// @f4 0x140b16530
namespace f4m_140b16530 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b16530 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b16530 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b16530* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140b16530* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b16530(void* context, Entry140b16530** item)
{
    EntryManager140b16530* manager = DAT_1438ccfd0;
    Entry140b16530* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b16530

// @f4 0x140b16580
namespace f4m_140b16580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b16580(ManagedObject* const& object)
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
}   // namespace f4m_140b16580

// @f4 0x140b16600
namespace f4m_140b16600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b16600(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b16600

// @f4 0x140b16620
namespace f4m_140b16620 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b16620(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b16620

// @f4 0x140b16650
namespace f4m_140b16650 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b16650Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown140b16650Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140b16650Iterator {
public:
    explicit Unknown140b16650Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140b16650Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140b16650Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown140b16650Item {
    Unknown140b16650Item(const Unknown140b16650Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown140b16650Item& operator=(const Unknown140b16650Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown140b16650 {
public:
    Unknown140b16650Iterator<const Unknown140b16650Item> begin() const
    {
        const Unknown140b16650Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140b16650Iterator<const Unknown140b16650Item>(first);
    }
    Unknown140b16650Iterator<const Unknown140b16650Item> end() const
    {
        const Unknown140b16650Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140b16650Iterator<const Unknown140b16650Item>(last);
    }

    Unknown140b16650Item* Data() const { return static_cast<Unknown140b16650Item*>(allocator.data); }
    Unknown140b16650Item& operator[](uint32_t index) const { return Data()[index]; }

    void FUN_14024ccc0(uint32_t count);

    void Push(const Unknown140b16650Item& item)
    {
        Unknown140b16650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown140b16650Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool FUN_140b16650(const Unknown140b16650& source, Unknown140b16650& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.FUN_14024ccc0(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown140b16650Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = FUN_141b10f40(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140b16650

// @f4 0x140b167e0
namespace f4m_140b167e0 {
struct FormEntry {
    __forceinline FormEntry(const FormEntry& other) : form(other.form), count(other.count) {}

    void* form;
    uint32_t count;
};

struct EntryVisitor;
uint32_t FUN_140b15730(EntryVisitor* visitor, FormEntry entry);

struct FormEntryArray {
    FormEntry* begin() { return size == 0 ? 0 : data; }
    FormEntry* end() { return size ? data + size : 0; }

    uint32_t FUN_140b167e0(EntryVisitor* visitor);

    FormEntry* data;
    uint64_t unk08;
    uint32_t size;
};

// Visits each entry until the visitor stops (returns != 1).
uint32_t FormEntryArray::FUN_140b167e0(EntryVisitor* visitor) {
    uint32_t result = 1;
    for (FormEntry* it = begin(), *last = end(); it != last; ++it) {
        result = FUN_140b15730(visitor, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140b167e0

// @f4 0x140b16860
namespace f4m_140b16860 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140b15df0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b16860(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b15df0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b16860

// @f4 0x140b168d0
namespace f4m_140b168d0 {
// addr: 0x140b168d0
// src: public symbol name, PC_PDB_2019 0x140b168d0

class TESForm_140b168d0;

struct FormValue_140b168d0
{
    unsigned int value;                     // 0x00
};

struct FormValuePair_140b168d0
{
    TESForm_140b168d0* pForm;               // 0x00
    FormValue_140b168d0 kValue;             // 0x08
};

struct PairIterator_140b168d0
{
    FormValuePair_140b168d0* pCurrent;      // 0x00

    PairIterator_140b168d0(FormValuePair_140b168d0* apCurrent) : pCurrent(apCurrent) {}
    FormValuePair_140b168d0& operator*() const { return *pCurrent; }
    PairIterator_140b168d0& operator++() { ++pCurrent; return *this; }
    bool operator!=(const PairIterator_140b168d0& arOther) const { return pCurrent != arOther.pCurrent; }
};

struct PairArray_140b168d0
{
    FormValuePair_140b168d0* pData;         // 0x00
    unsigned int uiCapacity;                // 0x08
    unsigned int uiPad0c;                   // 0x0c
    unsigned int uiSize;                    // 0x10

    PairIterator_140b168d0 begin() const { return PairIterator_140b168d0(uiSize == 0 ? 0 : pData); }
    PairIterator_140b168d0 end() const { return PairIterator_140b168d0(uiSize == 0 ? 0 : pData + uiSize); }
};

struct PairOwner_140b168d0
{
    char unk00[0x28];
    PairArray_140b168d0 kPairs;             // 0x28
};

struct PairOwnerHolder_140b168d0
{
    PairOwner_140b168d0* pOwner;            // 0x00
};

struct InnerFunctor_140b168d0
{
    TESForm_140b168d0** ppForm;             // 0x00
    void* const* ppCapture;                 // 0x08
    FormValue_140b168d0* pValue;            // 0x10
};

int FUN_140b15df0(InnerFunctor_140b168d0* apFunc, const FormValuePair_140b168d0* apPair);

struct OuterFunctor_140b168d0
{
    PairOwnerHolder_140b168d0* pHolder;     // 0x00
    void* pCapture;                         // 0x08

    void operator()(FormValue_140b168d0 aValue, TESForm_140b168d0* apForm) const
    {
        InnerFunctor_140b168d0 kInner = { &apForm, &pCapture, &aValue };
        const PairArray_140b168d0& arPairs = pHolder->pOwner->kPairs;
        for (PairIterator_140b168d0 iter = arPairs.begin(), last = arPairs.end(); iter != last; ++iter)
        {
            if (FUN_140b15df0(&kInner, &*iter) != 1)
                break;
        }
    }
};

class BGSTypedFormValuePair_140b168d0
{
public:
    static void FUN_140b168d0(const OuterFunctor_140b168d0& arFunc, const PairArray_140b168d0* apPairs);
};

void BGSTypedFormValuePair_140b168d0::FUN_140b168d0(const OuterFunctor_140b168d0& arFunc, const PairArray_140b168d0* apPairs)
{
    if (!apPairs)
        return;

    for (PairIterator_140b168d0 iter = apPairs->begin(), last = apPairs->end(); iter != last; ++iter)
        arFunc((*iter).kValue, (*iter).pForm);
}
}   // namespace f4m_140b168d0

// @f4 0x140b169e0
namespace f4m_140b169e0 {
extern "C" int FUN_140b15a70(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140b169e0(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140b15a70(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140b169e0

// @f4 0x140b16a50
namespace f4m_140b16a50 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140b16a50(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140b16a50

// @f4 0x140b16ac0
namespace f4m_140b16ac0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140b16ac0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140b16ac0

// @f4 0x140b16b80
namespace f4m_140b16b80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b16b80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b16b80

// @f4 0x140b16c70
namespace f4m_140b16c70 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b17220(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ExamineConfirmMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineConfirmMenu"
Registration* FUN_140b16c70(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "ExamineConfirmMenu", FUN_140b17220, argument);
    return registration;
}
}   // namespace f4m_140b16c70

// @f4 0x140b16d10
namespace f4m_140b16d10 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140b17450(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140b16d10(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140b17450(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140b16d10

// @f4 0x140b16e00
namespace f4m_140b16e00 {
void FUN_141b41e60(char*);
void FUN_141b427e0(char*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b16e00(char* p0)
{
    *reinterpret_cast<char**>(((p0 + 0x10) - 0x10)) = DAT_142d1bd50;
    FUN_141b427e0((p0 + 0x10));
    FUN_141b41e60((p0 + 0x8));
}
}   // namespace f4m_140b16e00

// @f4 0x140b16e30
namespace f4m_140b16e30 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};

class TESForm;
class TESBoundObject;
struct BGSTypedFormValuePair { union SharedVal { unsigned int i; float f; }; };
template <class A, class B> struct BSTTuple { A first; B second; };

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, class A>
class BSTArray_Stand : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_Stand() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class ExamineConfirmMenu
{
public:
    struct InitData
    {
        virtual ~InitData() throw() {}

        BSFixedString strName;      // 0x08
        BSFixedStringCS strSound;   // 0x10
        int iType;                  // 0x18
        bool bFlag;                 // 0x1c
        char pad1d[3];
    };

    struct __declspec(novtable) InitDataBuild : public InitData
    {
        virtual ~InitDataBuild() throw();

        const void* rRequiredItemsA;    // 0x20
        BSTArray_Stand<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ConsumedItemsA;  // 0x28
    };
};

// src: PC_PDB_2019 0x140b16e30
ExamineConfirmMenu::InitDataBuild::~InitDataBuild() throw()
{
}
}   // namespace f4m_140b16e30

// @f4 0x140b16e90
namespace f4m_140b16e90 {
void FUN_140b16d10(char*);
void FUN_141b41e60(char*);
void FUN_141b427e0(char*);
extern char DAT_142d1bd50[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b16e90(char* p0)
{
    FUN_140b16d10((p0 + 0x30));
    *reinterpret_cast<char**>(p0) = DAT_142d1bd50;
    FUN_141b427e0((p0 + 0x10));
    FUN_141b41e60((p0 + 0x8));
}
}   // namespace f4m_140b16e90

// @f4 0x140b16f38
namespace f4m_140b16f38 {
struct ExamineConfirmMenuPrimaryBase_140b16f38 {
    virtual ~ExamineConfirmMenuPrimaryBase_140b16f38();
    char pad[0x8];
};

struct ExamineConfirmMenuSecondaryBase_140b16f38 {
    virtual ~ExamineConfirmMenuSecondaryBase_140b16f38();
};

class ExamineConfirmMenu : public ExamineConfirmMenuPrimaryBase_140b16f38, public ExamineConfirmMenuSecondaryBase_140b16f38 {
public:
    // src: RTTI 0x140b16f38
    virtual ~ExamineConfirmMenu();
};


template <class T>
void InstantiateVtable_140b16f38() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b16f38<ExamineConfirmMenu>();
}   // namespace f4m_140b16f38

// @f4 0x140b16f50
namespace f4m_140b16f50 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140b16f50(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140b16f50

// @f4 0x140b16fa0
#pragma push_macro("GameMenuBase_140b16fa0")
#pragma push_macro("ObjectInterface_140b16fa0")
#pragma push_macro("Value_140b16fa0")
namespace f4m_140b16fa0 {
// addr: 0x140b16fa0
// src: RTTI, PC_PDB_2019 0x140b16fa0

#define Value_140b16fa0 Value
#define ObjectInterface_140b16fa0 ObjectInterface
#define GameMenuBase_140b16fa0 GameMenuBase

// ExamineConfirmMenu scalar deleting destructor: restores vtables, releases the confirm value,
// runs the base destructor, then optionally frees the object.

namespace Scaleform { namespace GFx {
class Value_140b16fa0 {
public:
    class ObjectInterface_140b16fa0 {
    public:
        void ObjectRelease(Value_140b16fa0* apVal, void* apData);
    };
    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void Clear()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = 0;
        }
        Type = 0;
    }
    ObjectInterface_140b16fa0* pObjectInterface;
    uint32_t Type;
    uint32_t pad;
    void* mValue;
};
} }

class Allocator_140b16fa0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* p);
};

extern Allocator_140b16fa0* DAT_146577eb0;
extern void* DAT_142d1bd98[];
extern void* DAT_142d1be48[];

class GameMenuBase_140b16fa0 {
public:
    uint8_t unk08[0xe0 - 0x08];
protected:
    virtual ~GameMenuBase_140b16fa0();
};

class ExamineConfirmMenu : public GameMenuBase_140b16fa0 {
public:
    Scaleform::GFx::Value_140b16fa0 ConfirmObj;
    uint8_t unk100[0x20];
    void* FUN_140b16fa0(uint32_t flags);
    ~ExamineConfirmMenu();
};

void* ExamineConfirmMenu::FUN_140b16fa0(uint32_t flags)
{
    *(void***)this = DAT_142d1bd98;
    *(void***)((uint8_t*)this + 0x10) = DAT_142d1be48;
    ConfirmObj.Clear();
    this->GameMenuBase::~GameMenuBase_140b16fa0();
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_140b16fa0
#pragma pop_macro("GameMenuBase_140b16fa0")
#pragma pop_macro("ObjectInterface_140b16fa0")
#pragma pop_macro("Value_140b16fa0")
