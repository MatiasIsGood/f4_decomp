// src/f4staging/f4blk_140160000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14016d1f0
namespace f4m_14016d1f0 {
extern "C" void FUN_14016d160(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void FUN_14016d1f0(void* param_rcx, void* param_rdx, void* param_r8)
{
    uint32_t param_rcx_val = *(uint32_t*)param_rcx;
    void* param_r9_val = param_r8;
    uint32_t out_val = param_rcx_val;

    FUN_14016d160(0, &out_val, param_rdx, param_r9_val);
}
}   // namespace f4m_14016d1f0

// @f4 0x14016d3e0
namespace f4m_14016d3e0 {
extern "C" void FUN_1400244d0(long*, int);
extern "C" void FUN_14016e670(uint8_t*, uint8_t*, int);

extern "C" long DAT_1458d4428;
extern "C" long DAT_1458d442c;
extern "C" uint8_t DAT_1436d7f98[];

void FUN_14016d3e0()
{
    FUN_1400244d0(&DAT_1458d4428, 0);
    uint8_t storage[8];
    uint8_t* storagePtr = storage;
    FUN_14016e670(DAT_1436d7f98, storagePtr, 0);
    long count = DAT_1458d442c;
    long remaining = count - 1;
    if (remaining == 0)
    {
        DAT_1458d4428 = remaining;
        _mm_mfence();
        _InterlockedCompareExchange(&DAT_1458d442c, remaining, count);
    }
    else
    {
        _InterlockedDecrement(&DAT_1458d442c);
    }
}
}   // namespace f4m_14016d3e0

// @f4 0x14016d440
namespace f4m_14016d440 {
extern "C" {
    void FUN_1401710c0(void* param);
}

int32_t FUN_14016d440(void* param_rdi, void* param_rsi, void** param_r8)
{
    FUN_1401710c0(*param_r8);
    return 1;
}
}   // namespace f4m_14016d440

// @f4 0x14016d460
namespace f4m_14016d460 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_1401710c0(unsigned __int64);

unsigned int FUN_14016d460(void*, Arg1* apArg1)
{
	FUN_1401710c0(apArg1->u0);
	return 1;
}
}   // namespace f4m_14016d460

// @f4 0x14016d600
namespace f4m_14016d600 {
class SearchTarget
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual void Unk3D();
	virtual void Unk3E();
	virtual void Unk3F();
	virtual void Unk40();
	virtual void Unk41();
	virtual void Unk42();
	virtual void Unk43();
	virtual void Unk44();
	virtual void Unk45();
	virtual void Unk46();
	virtual void Unk47();
	virtual void Unk48();
	virtual void Unk49();
	virtual void Unk4A();
	virtual void Unk4B();
	virtual void Unk4C();
	virtual void Unk4D();
	virtual void Unk4E();
	virtual void Unk4F();
	virtual void Unk50();
	virtual void Unk51();
	virtual void Unk52();
	virtual void Unk53();
	virtual void Unk54();
	virtual void Unk55();
	virtual void Unk56();
	virtual void Unk57();
	virtual void Unk58();
	virtual void Unk59();
	virtual void Unk5A();
	virtual void Unk5B();
	virtual void Unk5C();
	virtual void* Find(void* a_key);  // 2E8
};

// src: reasoned - search functor: stores the first non-null Find(key) result and stops there.
struct FindFirstFunctor
{
	uint32_t FUN_14016d600(SearchTarget* const& a_target);

	void** result;  // 00
	void*  key;     // 08
};

uint32_t FindFirstFunctor::FUN_14016d600(SearchTarget* const& a_target)
{
	*result = a_target->Find(key);
	return *result == 0;
}
}   // namespace f4m_14016d600

// @f4 0x14016d650
namespace f4m_14016d650 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14016d650(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016d650

// @f4 0x14016d6d0
namespace f4m_14016d6d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14016d6d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016d6d0

// @f4 0x14016d760
namespace f4m_14016d760 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14016d760(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14016d760

// @f4 0x14016d780
namespace f4m_14016d780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14016d780(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14016d780

// @f4 0x14016d7d0
namespace f4m_14016d7d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14016d7d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14016d7d0

// @f4 0x14016d820
namespace f4m_14016d820 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14016d820(ManagedObject* const& object)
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
}   // namespace f4m_14016d820

// @f4 0x14016d8c0
namespace f4m_14016d8c0 {
class TESForm;
class FormEntryArray;

struct FormEntry14016d8c0 {
    TESForm* form;
};

struct FormTypeCollector14016d8c0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14016d8c0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14016d8c0(FormTypeCollector14016d8c0* collector, const FormEntry14016d8c0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14016d8c0

// @f4 0x14016d900
namespace f4m_14016d900 {
void FUN_1400115b0(void* apArg1);

int FUN_14016d900(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14016d900

// @f4 0x14016d930
namespace f4m_14016d930 {
// The provider's virtual table block; slot 0x2e8 resolves a stored value.
// src: reasoned name
struct ProviderVTable {
    void* unknown[0x5d];
    void* (*Resolve)(void* self, void* argument);  // 0x2e8
};

// A provider object: its table pointer.
// src: reasoned name
struct Provider {
    ProviderVTable* vtable;  // 0x00
};

// The link target: the slot written by the resolve and the argument handed to it.
// src: reasoned name
struct LinkTarget {
    void** slot;      // 0x00
    void* argument;   // 0x08
};

// Resolves a value through the provider and stores it in the target slot.
// Tells whether the slot ended up empty.
// src: reasoned name
bool Link_Resolve(LinkTarget** self, Provider** source)
{
    LinkTarget* target = *self;
    Provider* provider = *source;
    *target->slot = provider->vtable->Resolve(provider, target->argument);
    return *target->slot == NULL;
}
}   // namespace f4m_14016d930

// @f4 0x14016d990
namespace f4m_14016d990 {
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
int FUN_14016d990(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14016d990

// @f4 0x14016d9f0
namespace f4m_14016d9f0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int FUN_14016d9f0(uint64_t *argument1,int64_t *argument2)
{
  uint64_t *value1;
  uint64_t value2;

  argument2 = (int64_t *)*argument2;
  if (*(char *)((int64_t)argument2 + 0x1a) == *(char *)*argument1) {
    value1 = *(uint64_t **)argument1[1];
    value2 = ((Callback2R)(*(uint64_t *)(*argument2 + 0x2e8)))((uint64_t)(argument2), (uint64_t)(value1[1]));
    *(uint64_t *)*value1 = value2;
    return *(int64_t *)*value1 == 0;
  }
  return true;
}
}   // namespace f4m_14016d9f0

// @f4 0x14016da90
namespace f4m_14016da90 {
extern "C" {
    void __fastcall FUN_14016f920(void* dst, const void* src);
    void __fastcall FUN_14016f560(void* entry);
}

struct RmEntry_14016da90 {
    uint32_t key;
    uint32_t pad04;
    uint64_t val;
    RmEntry_14016da90* next;
};

struct OutFunctor_14016da90 {
    uint64_t* outVal;
};

struct RmTable_14016da90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RmEntry_14016da90* sentinel;

    // Removes a matching key from the scatter table, copies out its value, and destroys the entry.
    // src: PC_PDB_2019 0x14016da90
    bool ConditionalRemoveAt(RmEntry_14016da90* entries, uint32_t hash, const uint32_t& key, OutFunctor_14016da90& out);
};

bool RmTable_14016da90::ConditionalRemoveAt(RmEntry_14016da90* entries, uint32_t hash, const uint32_t& key, OutFunctor_14016da90& out) {
    bool removed = false;
    if (entries) {
        RmEntry_14016da90* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry_14016da90* prev = 0;
            do {
                if (cur->key == k) {
                    FUN_14016f920(out.outVal, &cur->val);
                    RmEntry_14016da90* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        FUN_14016f560(cur);
                    } else {
                        FUN_14016f560(cur);
                        memcpy_s(cur, sizeof(RmEntry_14016da90), next, sizeof(RmEntry_14016da90));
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
}   // namespace f4m_14016da90

// @f4 0x14016dba0
namespace f4m_14016dba0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

inline void HeapFree(void* a_ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(a_ptr, false);
}

// Reference-counted object holding a name; freed through the memory manager when the last reference goes.
struct NamedRefObject
{
    static void operator delete(void* a_ptr) { HeapFree(a_ptr); }

    void IncRef() { _InterlockedIncrement(&refCount); }

    long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    BSFixedString name;
};

struct NamedRefPtr
{
    NamedRefPtr& operator=(const NamedRefPtr& a_rhs)
    {
        NamedRefObject* incoming = a_rhs.ptr;
        NamedRefObject* old = ptr;
        if (incoming != old) {
            if (incoming) {
                incoming->IncRef();
            }
            ptr = incoming;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    NamedRefObject* ptr;
};

// One slot of a scatter table keyed by BSFixedString.
struct NamedRefEntry
{
    BSFixedString key;
    NamedRefPtr value;
    NamedRefEntry* next;
};

void FUN_14016f5d0(NamedRefEntry* a_entry);

struct NamedRefTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;
    NamedRefEntry* sentinel;
};

// Copies the removed value out of the table.
struct NamedRefCopyFunctor
{
    NamedRefPtr* result;

    void operator()(const NamedRefPtr& a_value) const
    {
        *result = a_value;
    }
};

// Removes the entry with the given key from its bucket chain, handing its value to the functor first.
bool FUN_14016dba0(NamedRefTable* a_this, NamedRefEntry* a_entries, uint32_t a_hash, const BSFixedString* a_key, NamedRefCopyFunctor* a_functor)
{
    bool result = false;
    if (a_entries) {
        NamedRefEntry* entry = &a_entries[a_hash & (a_this->capacity - 1)];
        if (entry->next) {
            NamedRefEntry* prev = 0;
            do {
                if (entry->key.data == a_key->data) {
                    (*a_functor)(entry->value);
                    NamedRefEntry* next = entry->next;
                    result = true;
                    if (next == a_this->sentinel) {
                        if (prev) {
                            prev->next = a_this->sentinel;
                        }
                        FUN_14016f5d0(entry);
                    } else {
                        FUN_14016f5d0(entry);
                        memcpy_s(entry, sizeof(NamedRefEntry), next, sizeof(NamedRefEntry));
                        next->next = 0;
                    }
                    ++a_this->free;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!result && entry != a_this->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14016dba0

// @f4 0x14016def0
namespace f4m_14016def0 {
extern "C" {
uint32_t __fastcall FUN_14016d240(void* visitor, void* key, void* val, bool* outErase);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void* __fastcall FUN_141b41ed0(void* dst, const void* src);
void* __fastcall FUN_14016f830(void* dst, const void* src);
void __fastcall FUN_14016f5d0(void* obj);
}

struct IterEntry {
    uint64_t key;
    uint64_t val;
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
    // src: PC_PDB_2019 0x14016def0
    void VisitAndPrune(void* visitor);
};
void IterTable::VisitAndPrune(void* visitor) {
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
    uint32_t st = 1;
    while (cur != end2) {
        if (st != 1) {
            break;
        }
        bool doErase = false;
        st = FUN_14016d240(visitor, &cur->key, &cur->val, &doErase);
        if (doErase) {
            if (cur) {
                IterEntry* next = cur->next;
                if (next) {
                    IterEntry* toFree;
                    if (next == sentinel) {
                        uint32_t h;
                        FUN_141b10830(&h, cur->key, 0);
                        IterEntry* bucket = &entries[h & (capacity - 1)];
                        if (bucket != cur) {
                            while (bucket->next != cur) { bucket = bucket->next; }
                            bucket->next = sentinel;
                        }
                        toFree = cur;
                        ++cur;
                    } else {
                        FUN_141b41ed0(&cur->key, &next->key);
                        FUN_14016f830(&cur->val, &next->val);
                        cur->next = next->next;
                        if (next < cur) { ++cur; }
                        toFree = next;
                    }
                    FUN_14016f5d0(toFree);
                    ++freeCount;
                }
                bool go2 = true;
                while (go2) {
                    if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
                }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_14016def0
