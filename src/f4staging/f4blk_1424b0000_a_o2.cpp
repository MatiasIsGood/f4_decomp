// src/f4staging/f4blk_1424b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1424ba020
namespace f4m_1424ba020 {
extern "C" {
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1424ba020
    void PruneByKeyOrVal(const uint32_t* target);
};
void IterTable::PruneByKeyOrVal(const uint32_t* target) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        uint32_t t = *target;
        if (k == t || cur->val == t) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, k, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1424ba020

// @f4 0x1424ba170
namespace f4m_1424ba170 {
extern "C" {
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct RangeArg {
    uint16_t lo;
    uint16_t hi;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1424ba170
    void PruneByRange(const RangeArg* r);
};
void IterTable::PruneByRange(const RangeArg* r) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        uint16_t lo = r->lo;
        uint32_t v = cur->val;
        uint16_t ks = static_cast<uint16_t>(k >> 2);
        if ((ks >= lo && ks <= r->hi) || (static_cast<uint16_t>(v >> 2) >= lo && static_cast<uint16_t>(v >> 2) <= r->hi)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, k, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1424ba170

// @f4 0x1424ba380
namespace f4m_1424ba380 {
struct TypedObject
{
    virtual ~TypedObject();
    virtual void Unk08();
    virtual int GetType();
};

struct TypedKey
{
    TypedObject* object;
    uint16_t id;
};

// BSTArray of object and id pairs.
struct TypedKeyArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int FUN_1424ba380(const TypedKey& key, uint32_t start);
};

// Returns the index of the first entry at or after start whose object type and id equal the key's, or -1.
int TypedKeyArray::FUN_1424ba380(const TypedKey& key, uint32_t start)
{
    int found = -1;
    uint32_t count = size;
    for (uint32_t i = start; i < count && found == -1; ++i)
    {
        TypedKey* entries = static_cast<TypedKey*>(data);
        TypedObject* object = entries[i].object;
        if (key.object->GetType() == object->GetType() && key.id == entries[i].id)
            found = i;
    }
    return found;
}
}   // namespace f4m_1424ba380

// @f4 0x1424ba430
namespace f4m_1424ba430 {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual unsigned GetType() const;
    virtual unsigned GetNumericID() const;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
    unsigned short iTriangleIndex;
    bool operator==(const BSNavmeshClosedDoorInfo& other) const {
        const BSPathingDoor* door = spDoor.get();
        const unsigned otherID = other.spDoor->GetNumericID();
        return door->GetNumericID() == otherID
            && iTriangleIndex == other.iTriangleIndex;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T, class Allocator, class Key>
// src: PC_PDB_2019 0x1424ba430
unsigned Find(const BSTArray<T, Allocator>& arArray, const Key& arValue)
{
    unsigned found = ~0u;
    const unsigned count = arArray.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (arValue == arArray[i])
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>&, const BSNavmeshClosedDoorInfo&);
}   // namespace f4m_1424ba430

// @f4 0x1424ba4f0
namespace f4m_1424ba4f0 {
void FUN_1424baca0(void* self, void** value);

void FUN_1424ba4f0(void* self, void* value)
{
    void* saved = value;
    FUN_1424baca0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1424ba4f0

// @f4 0x1424ba530
namespace f4m_1424ba530 {
extern "C" void FUN_1424b7f90(void* ctx, uint32_t key, bool flag);
struct _1424ba530_Entry {
    uint32_t key;
    uint32_t pad04;
    _1424ba530_Entry* next;
};

struct _1424ba530_Iter {
    _1424ba530_Entry* cur;
    _1424ba530_Entry* end;

    _1424ba530_Iter(_1424ba530_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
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

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1424ba530_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1424ba530_Entry* entries;

    _1424ba530_Iter Begin() const {
        return _1424ba530_Iter(entries, cap);
    }

    _1424ba530_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1424ba530
void _1424ba530_TraverseEntries(_1424ba530_Table* table, void** ctx) {
    _1424ba530_Iter it = table->Begin();
    _1424ba530_Entry* end = table->End();
    while (it.cur != end) {
        FUN_1424b7f90(*ctx, it.cur->key, true);
        it.Advance();
    }
}
}   // namespace f4m_1424ba530

// @f4 0x1424ba5d0
namespace f4m_1424ba5d0 {
extern "C" void FUN_14255b1a0(void* a, void* b, void* c, uint8_t d, uint8_t e);

struct Cls_1424ba5d0 {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

extern "C" int FUN_1424ba5d0(Cls_1424ba5d0* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    uint8_t* rdi = self->unk30;
    uint8_t* rbp = rbx + 0x400;
    void* r14 = arg;
    if (esi != 0) {
        do {
            void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r14) + 8);
            void* rcx = *reinterpret_cast<void**>(r14);
            --esi;
            FUN_14255b1a0(rcx, rdx, rdi, 1, 1);
            rdi += 8;
            if (rdi >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x400);
                if (rbx != nullptr) {
                    rdi = rbx;
                    rbp = rbx + 0x400;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace f4m_1424ba5d0

// @f4 0x1424ba6c0
namespace f4m_1424ba6c0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(HeapManager* manager, int32_t* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_1424ba6c0();
};

// Frees every array value held in the table.
void EntryTable::FUN_1424ba6c0()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace f4m_1424ba6c0

// @f4 0x1424ba7b0
namespace f4m_1424ba7b0 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_1424b96f0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_1424ba7b0(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_1424b96f0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424ba7b0

// @f4 0x1424ba850
namespace f4m_1424ba850 {
struct Context_1424ba850 {
    uint8_t pad00[0x38];
    uint32_t count;
};

struct Functor_1424ba850 {
    Context_1424ba850* ctx;
    bool* valid;
};

struct Entry_1424ba850 {
    uint32_t key;
    uint32_t val;
    Entry_1424ba850* next;
};

struct Iter_1424ba850 {
    Entry_1424ba850* cur;
    Entry_1424ba850* end;

    __forceinline Iter_1424ba850(Entry_1424ba850* e, uint32_t cap) : cur(0), end(0) {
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

struct Table_1424ba850 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1424ba850* entries;

    void ForEach(Functor_1424ba850* w);
};

void Table_1424ba850::ForEach(Functor_1424ba850* w) {
    Iter_1424ba850 it(entries, capacity);
    Entry_1424ba850* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        uint32_t k = it.cur->key;
        uint32_t v = it.cur->val;
        uint32_t limit = w->ctx->count;
        int32_t kType = static_cast<int32_t>(k & 3);
        uint16_t kIdx = static_cast<uint16_t>(k >> 2);
        bool ok = false;
        if (kIdx < limit && kType >= 0 && kType <= 2) {
            uint16_t vIdx = static_cast<uint16_t>(v >> 2);
            int32_t vType = static_cast<int32_t>(v & 3);
            if (vIdx == 0xFFFF || (vIdx < limit && vType >= 0 && vType <= 2)) {
                ok = true;
            }
        }
        if (ok) {
            cont = 1;
        } else {
            *w->valid = false;
            cont = 0;
        }
        it.Advance();
    }
}
}   // namespace f4m_1424ba850

// @f4 0x1424ba930
namespace f4m_1424ba930 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_1424b92b0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_1424ba930(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_1424b92b0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424ba930

// @f4 0x1424ba9d0
namespace f4m_1424ba9d0 {
struct Slot1424ba9d0 { uint16_t keyA; uint16_t keyB; uint32_t field_4; void* object; };
struct SlotOwner1424ba9d0 { uint32_t field_0; uint32_t count; uint64_t field_8; uint64_t field_10; uint64_t field_18; Slot1424ba9d0* slots; };
extern "C" { int FUN_1424b9530(void* context, uint16_t keyA, uint16_t keyB); }
// src: reasoned name (iterates occupied slots and calls back).
int VisitOccupiedSlots(SlotOwner1424ba9d0* owner, void* context)
{
    Slot1424ba9d0* slots = owner->slots;
    Slot1424ba9d0* end2 = nullptr;
    Slot1424ba9d0* it = nullptr;
    Slot1424ba9d0* end1 = nullptr;
    if (slots != nullptr)
    {
        end1 = slots + owner->count;
        it = slots;
        bool done = false;
        while (!done && it < end1) { if (it->object != nullptr) { done = true; break; } ++it; }
    }
    if (owner->slots != nullptr)
    {
        end2 = slots + owner->count;
    }
    int result = 1;
    if (it != end2)
    {
        do
        {
            if (result != 1)
                break;
            result = FUN_1424b9530(context, it->keyA, it->keyB);
            do { ++it; } while (it < end1 && it->object == nullptr);
        } while (it != end2);
    }
    return result;
}
}   // namespace f4m_1424ba9d0

// @f4 0x1424baa70
namespace f4m_1424baa70 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};
    unsigned int GetCapacity() const { return capacity; }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

typedef BSTScatterTableEntry<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage> ShortEntry;
typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableHeapAllocator<ShortEntry>, 8> ShortTraits;
typedef BSTScatterTableBase<ShortTraits> ShortTable;

// 24-byte record looked up by index.
struct Record_1424baa70
{
    void* pUnk00;
    void* pUnk08;
    unsigned int uiFlags;
    unsigned int uiUnk14;
};

struct Owner_1424baa70
{
    unsigned char cData[0x28];
    Record_1424baa70* pRecords;
};

// a packed key: the record index above the two low bits, flag bit 1
inline void UnpackKey(unsigned short ausKey, unsigned short& arusIndex, unsigned int& aruiFlags)
{
    arusIndex = ausKey >> 2;
    aruiFlags = ausKey & 2;
}

struct lambda_1424baa70
{
    const unsigned short& usMatch;
    unsigned short& usIndex;
    unsigned int& uiFlags;
    Owner_1424baa70* pOwner;
    bool& bFound;

    BSContainer::ForEachResult operator()(const ShortEntry& arEntry) const
    {
        const unsigned short usKey = arEntry.key;
        if (arEntry.value == usMatch)
        {
            UnpackKey(usKey, usIndex, uiFlags);
            Record_1424baa70* pRecord = &pOwner->pRecords[usIndex];
            bFound = true;
            if (pRecord && !(bool)((pRecord->uiFlags >> 5) & 1))
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1424baa70
template <>
template <>
void ShortTable::ForEachImpl<lambda_1424baa70>(const lambda_1424baa70& aFunctor) const
{
    ShortTable::iterator it = begin();
    const ShortTable::iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = aFunctor(*it);
}
}   // namespace f4m_1424baa70

// @f4 0x1424bab60
namespace f4m_1424bab60 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_1424b9830(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_1424bab60(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_1424b9830(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1424bab60

// @f4 0x1424bac00
namespace f4m_1424bac00 {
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

// src: RTTI
class BSNavmesh {
public:
    // BSNavmesh::UpdatePrecutState  // src: modding community (Buffout 4 PDB)
    void FUN_1424b7f90(uint32_t triangle, bool precut);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class TriangleSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1424bac00(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_91034c7380eae62857d8e42fc945bdc9_>: marks each triangle precut (the lambda's type has no name in C++).
struct SetWork91034c73 {
    BSContainer::ForEachResult operator()(const uint32_t& key)
    {
        data->FUN_1424b7f90(key, true);
        return BSContainer::kContinue;
    }

    BSNavmesh*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void TriangleSet::FUN_1424bac00<SetWork91034c73>(SetWork91034c73& functor)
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
}   // namespace f4m_1424bac00

// @f4 0x1424baca0
namespace f4m_1424baca0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1424baca0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424baca0Functor {
    const void* const* vtable;
    Unknown1424baca0ScrapAllocator* allocator;
};

// One entry of a BSTSet<unsigned short>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1424baca0Entry {
    uint16_t value;
    Unknown1424baca0Entry* pNext;
};

namespace {
// The vertices of a navmesh that no triangle uses: a BSScrapArray<unsigned short>.  src: PC_PDB_2019 (OrphanVertexArray)
struct OrphanVertexArray : public Unknown1424baca0ScrapAllocator, public BSTArrayBase {
    void operator()(uint16_t ausVertex)
    {
        Unknown1424baca0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint16_t*>(data) + index) uint16_t(ausVertex);
        }
    }
};
}

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachShimFunctor)
struct Unknown1424baca0Shim {
    void operator()(const Unknown1424baca0Entry& arEntry) { func(arEntry.value); }

    OrphanVertexArray& func;
};
// A position in the set: the entry and the end of the table.
struct Unknown1424baca0Iterator {
    Unknown1424baca0Iterator(Unknown1424baca0Entry* entry, Unknown1424baca0Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown1424baca0Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown1424baca0Entry* other) const { return entry != other; }

    Unknown1424baca0Entry* entry;
    Unknown1424baca0Entry* last;
};

// A BSTSet<unsigned short>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown1424baca0Set {
public:
    Unknown1424baca0Iterator begin() const
    {
        Unknown1424baca0Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown1424baca0Entry* end() const
    {
        Unknown1424baca0Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void FUN_1424baca0(Unknown1424baca0Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown1424baca0Entry* pTerminator;
    uint64_t unk18;
    Unknown1424baca0Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1424baca0
void Unknown1424baca0Set::FUN_1424baca0(Unknown1424baca0Shim& aFunctor) const
{
    Unknown1424baca0Iterator it = begin();
    Unknown1424baca0Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace f4m_1424baca0

// @f4 0x1424bae70
namespace f4m_1424bae70 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1424bae70(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1424bae70

// @f4 0x1424baee0
namespace f4m_1424baee0 {
struct Object_1424baee0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct NameEntry_1424baee0 {
    uint16_t key;          
    uint16_t unk02;        
    uint32_t unk04;        
    Object_1424baee0* value; 
    NameEntry_1424baee0* next;       
};

struct NameTable_1424baee0 {
    uint32_t unk00;        
    uint32_t mask;         
    uint64_t field08;        
    NameEntry_1424baee0* end;        
    uint64_t unk18;        
    NameEntry_1424baee0* buckets;    
};

bool FUN_1424baee0(NameTable_1424baee0* table, NameEntry_1424baee0* buckets, uint32_t hash, const uint16_t* key, Object_1424baee0** out)
{
    NameEntry_1424baee0* found = 0;

    if (buckets != 0)
    {
        NameEntry_1424baee0* entry = &buckets[hash & (table->mask - 1)];
        if (entry != 0 && entry->next != 0)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        Object_1424baee0* incoming = found->value;
        Object_1424baee0* current = *out;
        if (current != incoming)
        {
            if (incoming != 0)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current != 0 && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_1424baee0
