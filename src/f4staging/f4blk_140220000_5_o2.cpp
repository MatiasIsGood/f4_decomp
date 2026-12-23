// src/f4staging/f4blk_140220000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140225250
namespace f4m_140225250 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_1402029c0(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_140225250(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_1402029c0(*context, iterator.current);
    }
}
}   // namespace f4m_140225250

// @f4 0x1402252f0
namespace f4m_1402252f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    // TESForm::GetFormByNumericID  // src: modding community (Buffout 4 PDB)
    static TESForm* FUN_140152c90(uint32_t formID);
};

namespace PowerUtils {
// A connection in a power grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a form id first)
struct GridConnection {
    uint32_t formID;
    uint32_t other;
};
}

// A hash table: a set of power grid connections.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConnectionSet {
public:
    struct Entry {
        PowerUtils::GridConnection key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection,BSTScatterTableDefaultHashP  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402252f0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6c7925db8600b0aa50275bec08451a92_: finds the first connection whose form exists (its type has no name in C++).
struct FindConnectedForm {
    BSContainer::ForEachResult operator()(const PowerUtils::GridConnection& connection) const
    {
        form = TESForm::FUN_140152c90(connection.formID);
        return form ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(PowerUtils::GridConnection const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ConnectionSet::FUN_1402252f0<SetForEachConstShimFunctor<FindConnectedForm>>(SetForEachConstShimFunctor<FindConnectedForm>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402252f0

// @f4 0x1402253e0
namespace f4m_1402253e0 {
extern "C" {
    void* __fastcall FUN_140152c90(uint32_t formId);
    bool __fastcall FUN_140241670(void* a1, void* form, void* a3, uint64_t a4, void* a5, bool a6);
}

struct Context_1402253e0 {
    uint64_t* f00;
    uint64_t* f08;
    void** f10;
    bool* out18;
    void* f20;
    void* f28;
    bool* f30;
};

struct Wrapper_1402253e0 {
    Context_1402253e0* ctx;
};

struct IterEntry_1402253e0 {
    uint32_t key;
    uint32_t pad04;
    IterEntry_1402253e0* next;
};

struct Iter_1402253e0 {
    IterEntry_1402253e0* cur;
    IterEntry_1402253e0* end;

    __forceinline Iter_1402253e0(IterEntry_1402253e0* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable_1402253e0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry_1402253e0* entries;

    // Iterates occupied scatter table form IDs and invokes the filter callback until a non-null result is produced.
    // src: PC_PDB_2019 0x1402253e0
    void ForEach(Wrapper_1402253e0* w);
};

void IterTable_1402253e0::ForEach(Wrapper_1402253e0* w) {
    Iter_1402253e0 it(entries, capacity);
    IterEntry_1402253e0* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        Context_1402253e0* c = w->ctx;
        void* form = FUN_140152c90(it.cur->key);
        if (*c->f00 != *c->f08 || form != *c->f10) {
            *c->out18 = FUN_140241670(c->f20, form, c->f28, *c->f08, *c->f10, *c->f30);
        }
        cont = (*c->out18 == 0) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace f4m_1402253e0

// @f4 0x1402254e0
namespace f4m_1402254e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1402254e0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402254e0Functor {
    const void* const* vtable;
    Unknown1402254e0ScrapAllocator* allocator;
};

namespace PowerUtils {
// A connection of a power grid.  src: PC_PDB_2019 (PowerUtils::GridConnection layout)
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};
}

// A BSScrapArray<PowerUtils::GridConnection>.
class Unknown1402254e0Array : public Unknown1402254e0ScrapAllocator, public BSTArrayBase {
public:
    void Add(const PowerUtils::GridConnection& arItem)
    {
        Unknown1402254e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(PowerUtils::GridConnection));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<PowerUtils::GridConnection*>(data) + index) PowerUtils::GridConnection(arItem);
        }
    }
};

// One entry of a BSTSet<PowerUtils::GridConnection>; a free entry has no next pointer.
// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1402254e0Entry {
    PowerUtils::GridConnection value;
    Unknown1402254e0Entry* pNext;
};

// Collects every connection of the set into the array.
struct Unknown1402254e0Collect {
    void operator()(const PowerUtils::GridConnection& arConnection) const { connections.Add(arConnection); }

    Unknown1402254e0Array& connections;
};

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachConstShimFunctor)
struct Unknown1402254e0Shim {
    void operator()(const Unknown1402254e0Entry& arEntry) const { func(arEntry.value); }

    const Unknown1402254e0Collect& func;
};

// A position in the set: the entry and the end of the table.
struct Unknown1402254e0Iterator {
    Unknown1402254e0Iterator(Unknown1402254e0Entry* entry, Unknown1402254e0Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown1402254e0Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown1402254e0Entry* other) const { return entry != other; }

    Unknown1402254e0Entry* entry;
    Unknown1402254e0Entry* last;
};

// A BSTSet<PowerUtils::GridConnection>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown1402254e0Set {
public:
    Unknown1402254e0Iterator begin() const
    {
        Unknown1402254e0Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown1402254e0Entry* end() const
    {
        Unknown1402254e0Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void FUN_1402254e0(const Unknown1402254e0Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown1402254e0Entry* pTerminator;
    uint64_t unk18;
    Unknown1402254e0Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1402254e0
void Unknown1402254e0Set::FUN_1402254e0(const Unknown1402254e0Shim& aFunctor) const
{
    Unknown1402254e0Iterator it = begin();
    Unknown1402254e0Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace f4m_1402254e0

// @f4 0x140225750
namespace f4m_140225750 {
struct ArrayElement_140225750;
struct Visitor_140225750;

int FUN_1402121a0(Visitor_140225750* a_visitor, ArrayElement_140225750* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140225750
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140225750** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140225750**>(m_block.data); }
	ArrayElement_140225750** end() { if (!m_size) return 0; return static_cast<ArrayElement_140225750**>(m_block.data) + m_size; }
};

struct ArrayOwner_140225750
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140225750 m_elements;   // 20

	void FUN_140225750(Visitor_140225750* a_visitor);
};

// Offers every element to the visitor (FUN_1402121a0) in order, stopping at the first one it declines.
void ArrayOwner_140225750::FUN_140225750(Visitor_140225750* a_visitor)
{
	ArrayElement_140225750** it = m_elements.begin();
	ArrayElement_140225750** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_1402121a0(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140225750

// @f4 0x1402257b0
namespace f4m_1402257b0 {
struct ArrayElement_1402257b0;
struct Visitor_1402257b0;

int FUN_140212a90(Visitor_1402257b0* a_visitor, ArrayElement_1402257b0* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402257b0
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402257b0** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402257b0**>(m_block.data); }
	ArrayElement_1402257b0** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402257b0**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402257b0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402257b0 m_elements;   // 20

	void FUN_1402257b0(Visitor_1402257b0* a_visitor);
};

// Offers every element to the visitor (FUN_140212a90) in order, stopping at the first one it declines.
void ArrayOwner_1402257b0::FUN_1402257b0(Visitor_1402257b0* a_visitor)
{
	ArrayElement_1402257b0** it = m_elements.begin();
	ArrayElement_1402257b0** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_140212a90(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402257b0

// @f4 0x140225810
namespace f4m_140225810 {
struct Item {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Context {
    void* first;
    void** second;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(Context* ctx);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ItemArray items;
};

void FUN_140211cf0(void* a, void* b, void* c, void* d, void* e);

void Holder::Run(Context* ctx)
{
    for (Item* item : items) {
        void* target = *ctx->second;
        if (item->type == 4) {
            FUN_140211cf0(ctx->first, target, item, target, 0);
        } else {
            FUN_140211cf0(ctx->first, target, 0, target, item);
        }
    }
}
}   // namespace f4m_140225810

// @f4 0x1402258a0
namespace f4m_1402258a0 {
struct ArrayElement_1402258a0;
struct Visitor_1402258a0;

int FUN_1402118e0(Visitor_1402258a0* a_visitor, ArrayElement_1402258a0* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_1402258a0
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_1402258a0** begin() { if (!m_size) return 0; return static_cast<ArrayElement_1402258a0**>(m_block.data); }
	ArrayElement_1402258a0** end() { if (!m_size) return 0; return static_cast<ArrayElement_1402258a0**>(m_block.data) + m_size; }
};

struct ArrayOwner_1402258a0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_1402258a0 m_elements;   // 20

	void FUN_1402258a0(Visitor_1402258a0* a_visitor);
};

// Offers every element to the visitor (FUN_1402118e0) in order, stopping at the first one it declines.
void ArrayOwner_1402258a0::FUN_1402258a0(Visitor_1402258a0* a_visitor)
{
	ArrayElement_1402258a0** it = m_elements.begin();
	ArrayElement_1402258a0** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_1402118e0(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_1402258a0

// @f4 0x140225900
namespace f4m_140225900 {
struct Form_140225900
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target_140225900
{
    bool FUN_1404b3540(Form_140225900* form);
};

struct Closure_140225900
{
    bool* result;                   // 0x00
    Target_140225900** target;      // 0x08
};

struct Owner_140225900
{
    char pad00[0x20];
    Form_140225900** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Form_140225900** begin() { return size == 0 ? 0 : data; }
    Form_140225900** end() { return size == 0 ? 0 : data + size; }

    void FUN_140225900(Closure_140225900* c);
};

void Owner_140225900::FUN_140225900(Closure_140225900* c)
{
    Form_140225900** it = begin();
    Form_140225900** last = end();
    for (; it != last; ++it)
    {
        Form_140225900* form = *it;
        Form_140225900* typed = form && form->type == 0x66 ? form : 0;
        *c->result = (*c->target)->FUN_1404b3540(typed);
        if (*c->result != 0)
            break;
    }
}
}   // namespace f4m_140225900

// @f4 0x140225990
namespace f4m_140225990 {
extern "C" void FUN_140222660(void* self, void* param);
extern "C" void* FUN_1404011f0(void* self);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140224790(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140225990(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        FUN_140222660(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = FUN_1404011f0(self);
    if (obj != nullptr) {
        void* v = FUN_1401a5f80();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        FUN_140224790(obj, local);
    }
}
}   // namespace f4m_140225990

// @f4 0x140225b60
namespace f4m_140225b60 {
struct Form;
struct FormVisitor;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readers;
};

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { FUN_141b10930(lock); }
    void Release() { if (lock) FUN_141b10bf0(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    void* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    ReadLock lock;
};

ExtraFormList* FUN_140080680(ExtraDataList* list, uint8_t type);
int FUN_14021bb50(FormVisitor* visitor, const uint32_t* value);

void FUN_140225b60(ExtraDataOwner* owner, FormVisitor* visitor, Form* form)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = FUN_140080680(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == form)
            {
                const uint32_t value = entry->value;
                if (FUN_14021bb50(visitor, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace f4m_140225b60

// @f4 0x140225c30
namespace f4m_140225c30 {
struct Form;
struct FormVisitor;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readers;
};

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { FUN_141b10930(lock); }
    void Release() { if (lock) FUN_141b10bf0(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    void* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    ReadLock lock;
};

ExtraFormList* FUN_140080680(ExtraDataList* list, uint8_t type);
int FUN_14021d600(FormVisitor* visitor, const uint32_t* value);

void FUN_140225c30(ExtraDataOwner* owner, FormVisitor* visitor, Form* form)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = FUN_140080680(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == form)
            {
                const uint32_t value = entry->value;
                if (FUN_14021d600(visitor, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace f4m_140225c30
