// src/f4staging/f4blk_140150000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <new>

// @f4 0x140159080
namespace f4m_140159080 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
}
}   // namespace f4m_140159080

// @f4 0x1401590e0
namespace f4m_1401590e0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140158530(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1401590e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140158530(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1401590e0

// @f4 0x140159230
namespace f4m_140159230 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140158590(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140159230(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140158590(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140159230

// @f4 0x140159380
namespace f4m_140159380 {
void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

struct MapEntry
{
    uint32_t key;
    void* value;
    MapEntry* next;
};

struct InsertHint
{
};

// Hash map keyed by a 32-bit id.
struct IdMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const MapEntry* sentinel;
    void* unk18;
    MapEntry* entries;

    bool FUN_1401569d0(MapEntry* table, uint32_t hash, const uint32_t& key, void* const& value, InsertHint& hint);
    void FUN_140158960();
    void FUN_140159380(const uint32_t& key, void* const& value);
};

// Inserts the pair, growing the table until the insert succeeds.
void IdMap::FUN_140159380(const uint32_t& key, void* const& value)
{
    uint32_t crc;
    FUN_141b107a0(crc, key, 0);
    uint32_t hash = crc;
    InsertHint hint;
    while (!FUN_1401569d0(entries, hash, key, value, hint))
        FUN_140158960();
}
}   // namespace f4m_140159380

// @f4 0x140159410
namespace f4m_140159410 {
struct HashMap_140159410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140156b40(HashMap_140159410* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140158a70(HashMap_140159410* map);

void FUN_140159410(HashMap_140159410* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140156b40(map, map->entries, keyHash, key, value, &result))
        FUN_140158a70(map);
}
}   // namespace f4m_140159410

// @f4 0x1401594c0
namespace f4m_1401594c0 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1401594c0

// @f4 0x1401595b0
namespace f4m_1401595b0 {
class VisitedObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetType();
};

class ObjectVisitor
{
public:
    virtual ~ObjectVisitor();
    virtual int Visit(VisitedObject* object);
};

// Forwards every object except those of type 0x7e to the wrapped visitor.
class SkipTypeVisitor : public ObjectVisitor
{
public:
    virtual int Visit(VisitedObject* object);

    ObjectVisitor* inner;
};

// src: reasoned name (filtering visitor forwarding to an inner visitor)
int SkipTypeVisitor::Visit(VisitedObject* object)
{
    if (object->GetType() != 0x7e) {
        return inner->Visit(object);
    }
    return 1;
}
}   // namespace f4m_1401595b0

// @f4 0x140159600
namespace f4m_140159600 {
class DispatchInterface140159600_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_140159600(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140159600_16*>(arg2)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!(static_cast<uint32_t>(callResult1) != value3)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140159600

// @f4 0x140159640
namespace f4m_140159640 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Reference
{
    Object* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0ed40(uint8_t* field);
void FUN_141b0f450(MemoryManager* pool, int* state);

void FUN_140159640(Reference* reference)
{
    Object* object = reference->object;
    if (object == NULL)
        return;
    FUN_141b0ed40(&object->unknown008);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_140159640

// @f4 0x1401596e0
namespace f4m_1401596e0 {
struct StringEntry;

struct FixedString {
    StringEntry* entry;
};

struct TaggedEntry {
    const void* dispatch;
    FixedString tag;
    void FUN_1401596e0();
};

extern FixedString DAT_1458d0690;
extern uint32_t DAT_1458d0698;
extern __declspec(thread) int32_t DAT_146a8c9c0;

extern void FUN_1401b2d50(FixedString* string, const char* text);
extern void FUN_141b42850(FixedString* destination, const FixedString* source);
extern void DAT_142b543e0();
extern int FUN_142936bcc(void (*cleanup)());

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t next) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void TaggedEntry::FUN_1401596e0() {
    AllocationContext context;
    context.Enter(0x62);
    const uint32_t flags = DAT_1458d0698;
    if (!(static_cast<uint8_t>(flags) & 1)) {
        DAT_1458d0698 = flags | 1;
        FUN_1401b2d50(&DAT_1458d0690, "");
        FUN_142936bcc(DAT_142b543e0);
    }
    FUN_141b42850(&tag, &DAT_1458d0690);
    context.Leave();
}
}   // namespace f4m_1401596e0

// @f4 0x140159770
namespace f4m_140159770 {
// Does nothing (an empty override or callback).
void FUN_140159770()
{
}
}   // namespace f4m_140159770

// @f4 0x140159780
namespace f4m_140159780 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

struct FixedString
{
    const char* text;
};

class TESFullName : public BaseFormComponent
{
public:
    FixedString name;

    void FUN_140159780(BaseFormComponent* source);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_141b42850(FixedString* destination, const FixedString* source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void TESFullName::FUN_140159780(BaseFormComponent* source)
{
    AllocationContextScope context;
    context.Enter(0x62);
    TESFullName* fullName = dynamic_cast<TESFullName*>(source);
    if (fullName)
    {
        FUN_141b42850(&name, &fullName->name);
    }
    context.Leave();
}
}   // namespace f4m_140159780

// @f4 0x140159810
namespace f4m_140159810 {
// addr: 0x140159810
// src: RTTI (TESFullName : BaseFormComponent)

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t DAT_1436cdee8[];
extern uint8_t DAT_1436ce220[];

struct BGSLocalizedString_140159810
{
    bool FUN_1401b3030(const char* text) const;

    const char* data;
};

struct TESFullName_140159810
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName() const;

    BGSLocalizedString_140159810 fullName;
};

bool FUN_140159810(TESFullName_140159810* self, void* other)
{
    bool different = true;
    if (TESFullName_140159810* otherName =
            (TESFullName_140159810*)__RTDynamicCast(other, 0, DAT_1436cdee8, DAT_1436ce220, 0))
    {
        different = !self->fullName.FUN_1401b3030(otherName->GetFullName());
    }
    return different;
}
}   // namespace f4m_140159810

// @f4 0x140159870
namespace f4m_140159870 {
// Stand-in for the owner: only the field at offset 8 is handed on.
struct RecordOwner
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

int32_t FUN_1401316e0(void* arg);
void FUN_1401b30b0(void* field, void* arg);

// Accepts the argument when it is tagged 'FULL' and the owner exists.
void FUN_140159870(RecordOwner* owner, void* arg)
{
    if (arg == 0)
        return;
    if (owner != 0 && FUN_1401316e0(arg) == 0x4C4C5546)
        FUN_1401b30b0(&owner->unk08, arg);
}
}   // namespace f4m_140159870

// @f4 0x1401598c0
namespace f4m_1401598c0 {
namespace detail {
// The engine's interned string.  src: RTTI / symbol map
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    const CharT* data;
};
}  // namespace detail

typedef detail::BSFixedString<char, true> BSFixedStringCS;

uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& name);
void FUN_1401b2cf0(BSFixedStringCS* name);
void FUN_141b42850(BSFixedStringCS* name, const BSFixedStringCS* other);
void FUN_141b427e0(BSFixedStringCS* name);
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual uint32_t GetFullNameLength();
};

// One entry of the form-to-name scatter table.
struct FormNameEntry {
    TESForm* key;
    BSFixedStringCS value;
    FormNameEntry* next;
};

// A scatter table from forms to names.  src: modding community (BSTScatterTable)
struct FormNameTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormNameEntry* sentinel;
    uint64_t allocatorUnk20;
    FormNameEntry* entries;
};

// A position in the table: the entry and the end of the entries.
struct FormNameIterator {
    FormNameIterator(FormNameEntry* entry, FormNameEntry* last) : entry(entry), last(last) {}
    bool operator!=(const FormNameIterator& other) const { return entry != other.entry; }

    FormNameEntry* entry;
    FormNameEntry* last;
};

inline FormNameIterator FormNameEnd(FormNameTable& table) {
    return FormNameIterator(nullptr, table.entries + table.capacity);
}

inline FormNameIterator FormNameFind(FormNameTable& table, TESForm* const& key) {
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    FormNameEntry* found = nullptr;
    FormNameEntry* entry = table.entries ? &table.entries[hash & (table.capacity - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != table.sentinel);
    }
    return FormNameIterator(found, table.entries + table.capacity);
}

extern FormNameTable DAT_1436d7888;

// Copies the name set for form into name; returns whether there is one.
inline bool GetFormName(TESForm* form, BSFixedStringCS& name) {
    FormNameIterator it = FormNameFind(DAT_1436d7888, form);
    bool found = it != FormNameEnd(DAT_1436d7888);
    if (found) {
        FUN_141b42850(&name, &it.entry->value);
    }
    return found;
}

// The length of a form's display name: from its full-name component, or from the table of names set at run time.
uint32_t FUN_1401598c0(TESForm* form) {
    TESFullName* fullName = dynamic_cast<TESFullName*>(form);
    if (fullName) {
        return fullName->GetFullNameLength();
    } else {
        uint32_t length = 0;
        BSFixedStringCS name;
        FUN_1401b2cf0(&name);
        if (GetFormName(form, name)) {
            length = GetLocalizedFullNameLength(name);
        }
        FUN_141b427e0(&name);
        return length;
    }
}
}   // namespace f4m_1401598c0

// @f4 0x140159ac0
namespace f4m_140159ac0 {
struct Item {
    uint64_t a;
    uint64_t b;
    void* c;
};

extern Item* DAT_1436d78b0;
extern uint64_t DAT_1436d7894;
extern uint32_t DAT_1436d789c;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14015a7b0(void*, void*);
void FUN_141b427e0(void*);
void FUN_141b0f450(void*, void*);

static inline void FreeMemory(void* ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(ptr, false);
}

void FUN_140159ac0()
{
    Item* arr = DAT_1436d78b0;
    if (arr) {
        uint32_t count = (uint32_t)DAT_1436d7894;
        if (count) {
            do {
                --count;
                if (arr->c) {
                    FUN_14015a7b0(arr, &arr->b);
                    arr->c = nullptr;
                    FUN_141b427e0(&arr->b);
                }
                ++arr;
            } while (count);
        }
        FreeMemory(DAT_1436d78b0);
        DAT_1436d78b0 = nullptr;
    }
    DAT_1436d7894 = 0;
    DAT_1436d789c = 0;
}
}   // namespace f4m_140159ac0

// @f4 0x140159b90
namespace f4m_140159b90 {
// The request slot handed to the helpers; the owner is its first word.
// src: reasoned name
struct RequestSlot {
    void* m_pOwner;             // 0x00
};

// The result slot the helpers fill in.  src: reasoned name
struct ResultSlot {
    int32_t m_iValue;           // 0x00
};

// The queue the helpers operate on.  src: reasoned name
extern "C" char DAT_1436d7890[];

// The queue's data pointer.  src: reasoned name
extern "C" char* DAT_1436d78b0;

// Tests the argument against the owner.  src: traced callee
extern "C" bool FUN_1401b2f10(void* argument);

// Reads the current value of the owner.  src: traced callee
extern "C" void FUN_141b10830(void* value, void* owner, uint32_t unused);

// Stores the request in the queue.  src: traced callee
extern "C" void FUN_140159cc0(void* queue, char* data, int32_t value,
                              RequestSlot* request, ResultSlot* result);

// Tries to find the argument in the queue.  src: traced callee
extern "C" bool FUN_140159f10(void* queue, char* data, int32_t value,
                              RequestSlot* request, void* argument, ResultSlot* result);

// Advances the queue to its next entry.  src: traced callee
extern "C" void FUN_14015a810(void* queue);

// Stores the request, or retries until the queue accepts the argument.
// src: reasoned name
void FUN_140159b90(RequestSlot request, void* argument)
{
    void* owner = request.m_pOwner;
    ResultSlot result;

    if (FUN_1401b2f10(argument))
    {
        int32_t value;
        FUN_141b10830(&value, owner, 0);
        FUN_140159cc0(DAT_1436d7890, DAT_1436d78b0, value, &request, &result);
    }
    else
    {
        int32_t value;
        FUN_141b10830(&value, owner, 0);
        int32_t current = value;
        while (!FUN_140159f10(DAT_1436d7890, DAT_1436d78b0, current,
                              &request, argument, &result))
        {
            FUN_14015a810(DAT_1436d7890);
        }
    }
}
}   // namespace f4m_140159b90

// @f4 0x140159c80
namespace f4m_140159c80 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140159c80: hash a 64-bit value with the supplied seed.
uint32_t FUN_140159c80(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140159c80

// @f4 0x140159ca0
namespace f4m_140159ca0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_140159ca0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140159ca0

// @f4 0x140159cc0
namespace f4m_140159cc0 {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue140159cc0 { void* data; };
extern void FUN_141b427e0(ScatterTableValue140159cc0* value);

struct ScatterTableEntry140159cc0
{
    uint64_t key;
    ScatterTableValue140159cc0 value;
    ScatterTableEntry140159cc0* next;
};

struct ScatterTable140159cc0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140159cc0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_140159cc0(ScatterTable140159cc0* table, ScatterTableEntry140159cc0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140159cc0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140159cc0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140159cc0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_141b427e0(&entry->value);
                    } else {
                        entry->next = 0;
                        FUN_141b427e0(&entry->value);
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
}   // namespace f4m_140159cc0

// @f4 0x140159dc0
namespace f4m_140159dc0 {
struct HashNode {
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable {
    uint8_t header[4];
    uint32_t bucketCount;
    uint8_t reserved[8];
    HashNode* sentinel;
};

void FUN_141b42850(void* context, uint64_t* value);

bool FUN_140159dc0(HashTable* table, HashNode* buckets, uint32_t hash, const uint64_t* key, void* context)
{
    HashNode* found = nullptr;
    if (buckets != nullptr) {
        HashNode* node = &buckets[hash & (table->bucketCount - 1)];
        if (node != nullptr && node->next != nullptr) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->sentinel);
        }
    }
    bool hit = found != nullptr;
    if (hit) {
        FUN_141b42850(context, &found->value);
    }
    return hit;
}
}   // namespace f4m_140159dc0

// @f4 0x140159e30
namespace f4m_140159e30 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct HashMapValue {
    uint64_t data;
};

void FUN_141b427e0(HashMapValue* value);

struct HashMapEntry {
    uint64_t key;
    HashMapValue value;
    HashMapEntry* next;
};

struct HashMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry* sentinel;
    HashMapEntry* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry* entry, HashMapValue* value);

void FUN_140159e30(HashMap* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                FUN_141b427e0(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry* block = map->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_140159e30

// @f4 0x140159f10
namespace f4m_140159f10 {
struct ValObj_140159f10 {
    uint64_t data;
};

extern "C" {
void FUN_141b42770(ValObj_140159f10* dst, const ValObj_140159f10* src);
void FUN_141b42850(ValObj_140159f10* dst, const ValObj_140159f10* src);
}

struct ScatterEntry_140159f10;
extern "C" void FUN_14015a510(ScatterEntry_140159f10* dst, ScatterEntry_140159f10* next, const uint64_t* key, const ValObj_140159f10* value);

struct ScatterEntry_140159f10 {
    uint64_t key;
    ValObj_140159f10 value;
    ScatterEntry_140159f10* next;

    ScatterEntry_140159f10(ScatterEntry_140159f10* nextEntry, const uint64_t& newKey, const ValObj_140159f10& newValue) {
        key = newKey;
        FUN_141b42770(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140159f10;
extern ScatterEntry_140159f10* FUN_14015a6c0(ScatterTable_140159f10* table, ScatterEntry_140159f10* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140159f10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140159f10* sentinel;
    bool SetAt(ScatterEntry_140159f10* entries, uint32_t hash, const uint64_t* key, const ValObj_140159f10* value);
};

// src: PC_PDB_2019 0x140159f10
bool ScatterTable_140159f10::SetAt(ScatterEntry_140159f10* entries, uint32_t hash, const uint64_t* key, const ValObj_140159f10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140159f10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140159f10(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140159f10* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b42850(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140159f10* freeEntry = FUN_14015a6c0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140159f10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14015a510(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140159f10), entry, sizeof(ScatterEntry_140159f10));
                        home->next = freeEntry;
                        FUN_14015a510(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140159f10
