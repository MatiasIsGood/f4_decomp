// src/f4staging/f4blk_140490000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140499130
namespace f4m_140499130 {
extern "C" {
    struct SpinLock_140499130 {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock_140499130 DAT_1459d97e0;
    void __fastcall FUN_1400244d0(SpinLock_140499130* lock, const char* name);
    int32_t __fastcall FUN_14049b6c0(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock_140499130 {
    SpinLock_140499130* lock;
    __forceinline AutoSpinLock_140499130(SpinLock_140499130* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    __forceinline ~AutoSpinLock_140499130() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry_140499130 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry_140499130* next;
};

struct PerchIter_140499130 {
    PerchEntry_140499130* cur;
    PerchEntry_140499130* end;

    __forceinline PerchIter_140499130(PerchEntry_140499130* e, uint32_t cap) : cur(0), end(0) {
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

struct PerchMap_140499130 {
    uint8_t pad00[0xa4];
    uint32_t capacity;
    uint8_t padA8[0x18];
    PerchEntry_140499130* entries;

    // Locks the perch table spinlock and iterates occupied perch entries with the perch visitor functor.
    // src: PC_PDB_2019 0x140499130
    void ForEachPerch(void* functor);
};

void PerchMap_140499130::ForEachPerch(void* functor) {
    AutoSpinLock_140499130 guard(&DAT_1459d97e0);
    void* cb = functor;
    PerchIter_140499130 it(entries, capacity);
    PerchEntry_140499130* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = FUN_14049b6c0(&cb, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_140499130

// @f4 0x140499240
namespace f4m_140499240 {
void FUN_1403b9210(void* a, void* b);

struct Ctx {
    void* key;
    void* arg;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void Process(int32_t formType, Ctx* ctx);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::Process(int32_t formType, Ctx* ctx)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[formType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == ctx->key) {
                void* p = form->unk70;
                if (p) {
                    FUN_1403b9210(p, ctx->arg);
                }
            }
        }
    }
}
}   // namespace f4m_140499240

// @f4 0x1404992e0
namespace f4m_1404992e0 {
void FUN_1403b93a0(void* a, void* b);

struct Ctx {
    void* key;
    void* arg;
};

struct RealForm {
    uint8_t pad0[0x70];
    void* unk70;
    uint8_t pad78[0x12];
    uint8_t flags;
    uint8_t pad8b[0xfd];
    void* unk188;
};

static inline void* GetOwner(RealForm* form)
{
    void* v = form->unk188;
    if (v) {
        if (!(form->flags & 4)) {
            return 0;
        }
    }
    return v;
}

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

class TESDataHandler {
public:
    void FUN_1404992e0(int32_t formType, Ctx* ctx);

    uint64_t unk00;
    uint64_t unk08;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t unk60;
    BSTFormArray formArrays[159];
};

void TESDataHandler::FUN_1404992e0(int32_t formType, Ctx* ctx)
{
    RealForm** it;
    BSTFormArray& forms = formArrays[formType];
    auto t1 = 0 == forms.size ? 0 : (RealForm**)forms.data;
    it = t1;
    RealForm** e;
    e = (forms.size == 0 ? 0 : (RealForm**)forms.data + forms.size);
    for (; it != e; ++it) {
        RealForm* form = *it;
        if (form) {
            if (GetOwner(form) == ctx->key) {
                void* p = form->unk70;
                if (p) {
                    FUN_1403b93a0(p, ctx->arg);
                }
            }
        }
    }
}
}   // namespace f4m_1404992e0

// @f4 0x140499380
namespace f4m_140499380 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_14049ba20(void* context, void* item);

void FUN_140499380(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_14049ba20(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140499380

// @f4 0x1404993f0
namespace f4m_1404993f0 {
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

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kWRLD = 0x4a,
    kLCTN = 0x6b
};

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AssignPersistentRefsToCell  // src: modding community (Buffout 4 PDB)
    void FUN_1403ba0d0(TESObjectCELL* cell);
};

// A worldspace.  src: RTTI; layout src: modding community (CommonLibF4 TESWorldSpace, persistent cell at +0x70)
class TESWorldSpace : public TESForm {
public:
    // TESWorldSpace::GetSkyCell  // src: modding community (Buffout 4 PDB)
    TESObjectCELL* FUN_1404968a0();

    uint8_t pad20[0x50];
    TESObjectCELL* persistentCell;
};

namespace {
// Moves the persistent references of each worldspace to its sky cell.  src: modding community (Buffout 4 PDB, name)
struct PutWorldFullLODRefsInSkyFunc {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form->formType == kWRLD) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(form);
            TESObjectCELL* persistent = world->persistentCell;
            if (persistent) {
                persistent->FUN_1403ba0d0(world->FUN_1404968a0());
            }
        }
        return BSContainer::kContinue;
    }
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::PutWorldFullLODRefsInSkyFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1404993f0(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_1404993f0<PutWorldFullLODRefsInSkyFunc>(ENUM_FORM_ID type, PutWorldFullLODRefsInSkyFunc& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_1404993f0

// @f4 0x140499470
namespace f4m_140499470 {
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

int FUN_14049b6c0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140499470(EntryTable* table, Visitor* visitor)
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
        result = FUN_14049b6c0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140499470

// @f4 0x140499510
namespace f4m_140499510 {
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

int FUN_14049b7e0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140499510(EntryTable* table, Visitor* visitor)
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
        result = FUN_14049b7e0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140499510

// @f4 0x1404995b0
namespace f4m_1404995b0 {
extern "C" {
    struct SpinLock_1404995b0 {
        uint32_t owner;
        long lockCount;
    };
    extern SpinLock_1404995b0 DAT_1459d97e0;
    void __fastcall FUN_1400244d0(SpinLock_1404995b0* lock, const char* name);
    int32_t __fastcall FUN_14049b7e0(void** visPtr, uint32_t key, void* val);
}

struct AutoSpinLock_1404995b0 {
    SpinLock_1404995b0* lock;
    __forceinline AutoSpinLock_1404995b0(SpinLock_1404995b0* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    __forceinline ~AutoSpinLock_1404995b0() {
        long c = lock->lockCount;
        if (c - 1 == 0) {
            lock->owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, 0, c);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
};

struct PerchEntry_1404995b0 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    PerchEntry_1404995b0* next;
};

struct PerchIter_1404995b0 {
    PerchEntry_1404995b0* cur;
    PerchEntry_1404995b0* end;

    __forceinline PerchIter_1404995b0(PerchEntry_1404995b0* e, uint32_t cap) : cur(0), end(0) {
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

struct PerchMap_1404995b0 {
    uint8_t pad00[0xa4];
    uint32_t capacity;
    uint8_t padA8[0x18];
    PerchEntry_1404995b0* entries;

    // Locks the perch table spinlock and iterates occupied perch entries with the closest-perch functor.
    // src: PC_PDB_2019 0x1404995b0
    void ForEachPerch(void* functor);
};

void PerchMap_1404995b0::ForEachPerch(void* functor) {
    AutoSpinLock_1404995b0 guard(&DAT_1459d97e0);
    void* cb = functor;
    PerchIter_1404995b0 it(entries, capacity);
    PerchEntry_1404995b0* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        cont = FUN_14049b7e0(&cb, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1404995b0

// @f4 0x1404996a0
namespace f4m_1404996a0 {
class TESObjectREFR;

// Payload of the functor a cell's reference walk passes to every reference.
struct LargeRefDataUpdateFunc
{
    void* pData;
};

// The reference list of a cell, newest entry last.  src: PDB 1.10.155
class ReferenceList : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESObjectREFR* Item(__int64 index) { return reinterpret_cast<TESObjectREFR**>(data)[index]; }
};

extern "C" void FUN_1400244d0(BSSpinLock* apLock, const char* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" void FUN_140374de0(void* apData, TESObjectREFR* apRef);       // BGSLargeRefData::AddOverlapDataForRef  // src: PDB 1.10.155

// Holds a spin lock for the duration of its scope.
struct CellLock
{
    CellLock(BSSpinLock* apLock) : pLock(apLock) { FUN_1400244d0(pLock, nullptr); }
    ~CellLock()
    {
        if (pLock != nullptr)
        {
            unsigned int uiLockCount = pLock->lockCount;
            unsigned int uiDecremented = uiLockCount - 1;
            if (uiDecremented == 0)
            {
                pLock->owningThread = uiDecremented;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&pLock->lockCount, uiDecremented, uiLockCount);
            }
            else
            {
                _InterlockedDecrement((long*)&pLock->lockCount);
            }
        }
    }

    BSSpinLock* pLock;
};

struct TESObjectCELL // src: PDB 1.10.155
{
    char pad00[0x70];
    ReferenceList ReferencesA; // 0x70
    char pad88[0xC0 - 0x88];
    BSSpinLock kSpinLock; // 0xC0
};

// TESObjectCELL::ForEachReference<LargeRefDataUpdateFunc>  // src: PDB 1.10.155
// Walks the cell's references under its lock, newest first.
int FUN_1404996a0(TESObjectCELL* apCell, const LargeRefDataUpdateFunc* apFunc)
{
    CellLock lock(&apCell->kSpinLock);

    for (__int64 i = (int)apCell->ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = apCell->ReferencesA.Item(i);
        if (pRef != nullptr)
            FUN_140374de0(apFunc->pData, pRef);
    }

    return 1;
}
}   // namespace f4m_1404996a0

// @f4 0x140499740
namespace f4m_140499740 {
extern "C" {
    void FUN_140498fe0(void* param_rcx, void* param_rdx, uint32_t param_r8);
}

void FUN_140499740(void* param_rcx, void* param_rdx)
{
    void* param_rdx_ptr = param_rdx;
    uint32_t param_r8_zero = 0;

    FUN_140498fe0(param_rcx, &param_rdx_ptr, param_r8_zero);
}
}   // namespace f4m_140499740

// @f4 0x140499760
namespace f4m_140499760 {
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
bool FUN_140499760(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_140499760

// @f4 0x1404997d0
namespace f4m_1404997d0 {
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
bool FUN_1404997d0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_1404997d0

// @f4 0x140499840
namespace f4m_140499840 {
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
bool FUN_140499840(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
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
}   // namespace f4m_140499840

// @f4 0x1404998c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404998c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1404998c0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1404998c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499980
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499980 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140499980(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499980
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499a40
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499a40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140499a40(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499a40
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499b00
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140499b00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140499b00(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140499b00
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140499bc0
namespace f4m_140499bc0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

struct TrackedSlot {
    uint32_t id;
    uint32_t unk04;
    void* data;
    void* owner;
};

class SlotListener;
void FUN_1404985d0(SlotListener* listener, uint32_t id, void* data);

struct SlotArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t first;
    uint32_t second;
    uint8_t unk10[0x10];
    TrackedSlot* slots;

    void FUN_140499bc0(SlotListener* listener, bool release);
};

// Notifies the listener of every filled slot and empties it, optionally freeing the storage.
void SlotArray::FUN_140499bc0(SlotListener* listener, bool release) {
    TrackedSlot* slot = slots;
    if (slot) {
        uint32_t remaining = count;
        if (remaining) {
            do {
                --remaining;
                if (slot->owner) {
                    FUN_1404985d0(listener, slot->id, slot->data);
                    slot->owner = 0;
                }
                ++slot;
            } while (remaining);
        }
        if (release) {
            void* memory = slots;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(memory, false);
            count = 0;
            slots = 0;
        }
    } else {
        count = 0;
    }
    first = count;
    second = count;
}
}   // namespace f4m_140499bc0

// @f4 0x140499c80
namespace f4m_140499c80 {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class TESObjectCELL {
public:
    virtual ~TESObjectCELL();
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x140499c80
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<int, TESObjectCELL*>& functor, bool freeEntries);
}   // namespace f4m_140499c80

// @f4 0x140499d50
namespace f4m_140499d50 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void FUN_1403d4200(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void FUN_140499d50(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        FUN_1403d4200(data);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140499d50

// @f4 0x140499e50
namespace f4m_140499e50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_14049cfb0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140499e50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14049cfb0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140499e50

// @f4 0x140499fc0
namespace f4m_140499fc0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_14049d010(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140499fc0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14049d010(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140499fc0
