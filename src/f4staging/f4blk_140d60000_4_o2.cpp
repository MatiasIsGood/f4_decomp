// src/f4staging/f4blk_140d60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x140d64030
namespace f4m_140d64030 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140d64030(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140d64030

// @f4 0x140d64050
namespace f4m_140d64050 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140d64050(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140d64050

// @f4 0x140d64080
namespace f4m_140d64080 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140d64080(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140d64080

// @f4 0x140d640a0
namespace f4m_140d640a0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140d640a0(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140d640a0

// @f4 0x140d64130
namespace f4m_140d64130 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140d64130(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d64130

// @f4 0x140d64170
namespace f4m_140d64170 {
void FUN_1400115b0(void* apArg1);

int FUN_140d64170(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140d64170

// @f4 0x140d641b0
namespace f4m_140d641b0 {
struct Form_140d641b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d641b0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140d641b0** form);

struct Functor_140d641b0
{
    const uint8_t* formType;
    Collector_140d641b0** collector;

    uint32_t operator()(Form_140d641b0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140d641b0(Functor_140d641b0* self, Form_140d641b0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d641b0

// @f4 0x140d641e0
namespace f4m_140d641e0 {
extern "C" void FUN_1403c80b0(uint64_t key, void* ctx);
struct _140d641e0_Entry {
    uint64_t key;
    _140d641e0_Entry* next;
};

struct _140d641e0_Iter {
    _140d641e0_Entry* cur;
    _140d641e0_Entry* end;

    _140d641e0_Iter(_140d641e0_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _140d641e0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140d641e0_Entry* entries;

    _140d641e0_Iter Begin() const {
        return _140d641e0_Iter(entries, cap);
    }

    _140d641e0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140d641e0
void _140d641e0_TraverseEntries(_140d641e0_Table* table, void** ctx) {
    _140d641e0_Iter it = table->Begin();
    _140d641e0_Entry* end = table->End();
    while (it.cur != end) {
        FUN_1403c80b0(it.cur->key, *ctx);
        it.Advance();
    }
}
}   // namespace f4m_140d641e0

// @f4 0x140d64360
namespace f4m_140d64360 {
// FUN_140d64360: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140d64280, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140d64360 {
public:
    virtual ~Result_140d64360();

    volatile long refCount;  // 08
};

void FUN_140d64280(Result_140d64360* a_result, void* a_arg);

class Object_140d64360 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140d64360** a_result);  // 20

    void FUN_140d64360(void* a_arg);
};

void Object_140d64360::FUN_140d64360(void* a_arg)
{
    Result_140d64360* result = 0;
    if (Unk04(&result)) {
        FUN_140d64280(result, a_arg);
    }
    Result_140d64360* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140d64360

// @f4 0x140d643b0
namespace f4m_140d643b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker_140d643b0
{
    Locker_140d643b0(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }
    ~Locker_140d643b0()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item_140d643b0;
struct Visitor_140d643b0;

uint32_t FUN_140821160(Visitor_140d643b0* visitor, Item_140d643b0** item) throw(); // 1 to continue

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray_140d643b0
{
    Item_140d643b0** Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item_140d643b0**>(&heap) : heap; }

    uint32_t         capacity; // 0x00
    uint32_t         unk04;
    Item_140d643b0** heap;     // 0x08
    uint32_t         size;     // 0x10
};

struct Owner_140d643b0
{
    void FUN_140d643b0(Visitor_140d643b0* visitor);

    uint8_t              unk00[0x40];
    SmallArray_140d643b0 items; // 0x40
    uint8_t              unk58[0x70];
    BSSpinLock           lock;  // 0xC8
};

// Visits every item under the lock, in memory context 0x73, until the visitor stops.
void Owner_140d643b0::FUN_140d643b0(Visitor_140d643b0* visitor)
{
    MemoryContextScope scope(0x73);
    Locker_140d643b0 locker(&lock);
    uint32_t result = 1;
    for (uint32_t i = 0; i < items.size && result == 1; ++i)
    {
        result = FUN_140821160(visitor, &items.Data()[i]);
    }
}
}   // namespace f4m_140d643b0

// @f4 0x140d64490
namespace f4m_140d64490 {
// FUN_140d64490: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to FUN_140d643b0, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_140d64490 {
public:
    virtual ~Result_140d64490();

    volatile long refCount;  // 08
};

void FUN_140d643b0(Result_140d64490* a_result, void* a_arg);

class Object_140d64490 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_140d64490** a_result);  // 20

    void FUN_140d64490(void* a_arg);
};

void Object_140d64490::FUN_140d64490(void* a_arg)
{
    Result_140d64490* result = 0;
    if (Unk04(&result)) {
        FUN_140d643b0(result, a_arg);
    }
    Result_140d64490* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_140d64490

// @f4 0x140d644e0
namespace f4m_140d644e0 {
class NiNode;  // src: CommonLibF4

// One slot of BSTScatterTableEntry<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy>:
// a set entry holds the node plus the chain pointer; an empty slot has pNext == nullptr.
// src: PDB 1.10.155
struct NiNodeSetEntry {
    NiNode* m_pObject;          // Item.m_pObject  // src: CommonLibF4
    NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table (BSTScatterTableBase<...NiNodeSet...>).
// src: PDB 1.10.155
struct NiNodeSetTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;            // slot count
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    NiNodeSetEntry* pTable;
};

// <lambda_68e8c22766065a9d7732705e38264945>: carries the post-render-update arguments.
// src: PDB 1.10.155
struct SetForEachLambda {
    void* arParams;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: wraps the caller's lambda for ForEach.
// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const SetForEachLambda* rFunctor;
};

// CELLJobs::QueuePostRenderUpdate
void FUN_1403c80b0(NiNode* object, void* arParams);

// BSTScatterTableBase<...>::ForEachImpl: queues a post-render update for every node in the set.
// Real name (// src: PDB 1.10.155):
//   BSTScatterTableBase<BSTScatterTableTraits<NiPointer<NiNode>, NiPointer<NiNode>, BSTSetKeyValuePolicy,
//   NiNodeSetHashPolicy<NiPointer<NiNode>>, BSTScatterTableHeapAllocator<...>, 8>>::ForEachImpl<
//   BSTSetBase<...>::SetForEachConstShimFunctor<<lambda_68e8c22766065a9d7732705e38264945>>>
void FUN_140d644e0(NiNodeSetTable* set, const SetForEachConstShimFunctor* aFunctor) {
    NiNodeSetEntry* pTable = set->pTable;
    NiNodeSetEntry* end = nullptr;
    NiNodeSetEntry* current = nullptr;
    NiNodeSetEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];
    while (current != end) {
        FUN_1403c80b0(current->m_pObject, aFunctor->rFunctor->arParams);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_140d644e0

// @f4 0x140d64580
namespace f4m_140d64580 {
struct IndexedBuffer_140d64580 {
    char unk00[0x40];
    uint32_t* items;
    char unk48[0x08];
    uint32_t count;
};

void FUN_140d64580(IndexedBuffer_140d64580* buffer, bool (*callback)(uint32_t*))
{
    uint32_t index = 0;
    bool keepGoing = true;
    if (buffer->count > index) {
        do {
            if (!keepGoing)
                break;
            uint32_t* items = buffer->items;
            keepGoing = callback(&items[index]);
            ++index;
        } while (index < buffer->count);
    }
}
}   // namespace f4m_140d64580

// @f4 0x140d645d0
namespace f4m_140d645d0 {
struct NiNode
{
    void** vtable;
    long refCount;
};

struct NiPointer
{
    NiNode* ptr;
};

struct BSTScatterTableEntry
{
    NiPointer key;
    BSTScatterTableEntry* next;
    NiPointer value;
};

struct BSTScatterTableKernel
{
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;

    bool GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const;
};

bool BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey, NiPointer& aValue) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable)
    {
        BSTScatterTableEntry* entry = (BSTScatterTableEntry*)((uint8_t*)apTable + ((uint64_t)(uiSize - 1) & (uint64_t)auiHashValue) * 16);
        if (entry)
        {
            if (entry->next)
            {
                NiNode* keyNode = aKey.ptr;
                do
                {
                    if (entry->key.ptr == keyNode)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        NiNode* oldValue = aValue.ptr;
        NiNode* newValue = found->key.ptr;
        if (oldValue != newValue)
        {
            if (newValue)
            {
                _InterlockedIncrement(&newValue->refCount);
            }
            aValue.ptr = newValue;
            if (oldValue)
            {
                if (_InterlockedDecrement(&oldValue->refCount) == 0)
                {
                    void** vtable = oldValue->vtable;
                    void (*destroy)(NiNode*) = (void (*)(NiNode*))vtable[1];
                    destroy(oldValue);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d645d0

// @f4 0x140d64660
namespace f4m_140d64660 {
// A reference-counted scene-graph object: the vtable pointer first, the reference count at 0x08.
// src: CommonLibF4
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long refCount;
};

// src: CommonLibF4
class NiNode : public NiRefObject {
};

// Owning pointer to a node.
struct NiPointer {
	NiNode* m_pObject;
};

// One slot of the node hash set: the item (for a set the key is the value) and its chain link.
// src: PDB 1.10.155
struct NiNodeSetEntry {
	NiPointer Item;
	NiNodeSetEntry* pNext;
};

// Header of the node hash set's scatter table.
// src: PDB 1.10.155
struct NiNodeSetTable {
	uint32_t unusedHeader0;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	uint64_t unusedHeader10;
	uint64_t unusedHeader18;
	NiNodeSetEntry* pTable;
};

extern "C" {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, void* initFence);        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155
}

// BSTScatterTableBase<...NiNode...>::KillTable: visits every used slot through the functor, releases the
// node each slot holds and, when asked, returns the storage to the memory manager.
// src: PC_PDB_2019 0x140d64660
void FUN_140d64660(NiNodeSetTable* aTable, void (&aFunctor)(const NiPointer&, const NiPointer&), bool abFreeMemory)
{
	NiNodeSetEntry* entry = aTable->pTable;
	if (entry != nullptr) {
		for (uint32_t i = aTable->uiSize; i != 0; ++entry) {
			--i;
			if (entry->pNext != nullptr) {
				aFunctor(entry->Item, entry->Item);
				NiNode* object = entry->Item.m_pObject;
				entry->pNext = nullptr;
				if (object != nullptr) {
					uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
					if (newRefCount == 0)
						object->DeleteThis();
				}
			}
		}
		if (abFreeMemory) {
			NiNodeSetEntry* entries = aTable->pTable;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(DAT_1438cc980, entries, false);
			aTable->uiSize = 0;
			aTable->pTable = nullptr;
		}
	} else {
		aTable->uiSize = 0;
	}
	aTable->uiFree = aTable->uiSize;
	aTable->uiLastFree = aTable->uiSize;
}
}   // namespace f4m_140d64660

// @f4 0x140d64730
namespace f4m_140d64730 {
extern "C" {
void* __fastcall FUN_140d654a0(void* table, void* entries);
}

struct RefObj_140d64730 {
    uint64_t pad00;
    volatile long refCount;
};

struct SmartPtr_140d64730 {
    RefObj_140d64730* p;
    __forceinline SmartPtr_140d64730(const SmartPtr_140d64730& o) : p(o.p) {
        RefObj_140d64730* q = o.p;
        if (q) {
            _InterlockedIncrement(&q->refCount);
        }
        p = q;
    }
};

struct ScatterEntry_140d64730 {
    SmartPtr_140d64730 key;
    ScatterEntry_140d64730* next;
    __forceinline ScatterEntry_140d64730(const SmartPtr_140d64730& k, ScatterEntry_140d64730* n) : key(k), next(n) {}
};

struct ScatterTable_140d64730 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_140d64730* sentinel;

    // Inserts a ref-counted smart pointer key into the scatter set, resolving bucket collisions.
    // src: PC_PDB_2019 0x140d64730
    bool SetAt(ScatterEntry_140d64730* entries, uint32_t hash, const SmartPtr_140d64730& key, void* const& val, void* functor);
};

bool ScatterTable_140d64730::SetAt(ScatterEntry_140d64730* entries, uint32_t hash, const SmartPtr_140d64730& key, void* const& val, void* functor) {
    (void)val;
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_140d64730* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_140d64730(key, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_140d64730* cur = slot;
            RefObj_140d64730* k = key.p;
            bool found = false;
            do {
                if (cur->key.p == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_140d64730* spare = reinterpret_cast<ScatterEntry_140d64730*>(FUN_140d654a0(this, entries));
                if (spare) {
                    uint32_t homeHash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slot->key.p) >> 4);
                    ScatterEntry_140d64730* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_140d64730(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_140d64730* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_140d64730), slot, sizeof(ScatterEntry_140d64730));
                        prev->next = spare;
                        new (slot) ScatterEntry_140d64730(key, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140d64730

// @f4 0x140d64890
namespace f4m_140d64890 {
extern bool FUN_140d64730(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_140d65680(void* table);

void FUN_140d64890(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 4);
    while (!FUN_140d64730(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_140d65680(table);
    }
}
}   // namespace f4m_140d64890

// @f4 0x140d64930
namespace f4m_140d64930 {
extern uint8_t DAT_146544208;
void* FUN_141b97a10(void* obj, void* rtti);
void FUN_141da7920(void* casted, void* target);

struct Obj;

struct NiPointer {
    Obj* ptr;
    operator Obj*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node* v4();
};

int FUN_140d64930(Obj* obj, void** arg)
{
    int result = 0;
    if (obj) {
        void* casted = FUN_141b97a10(obj, &DAT_146544208);
        if (casted) {
            FUN_141da7920(casted, *arg);
        }
        Node* node = obj->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = FUN_140d64930(node->children.data[i], arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_140d64930

// @f4 0x140d649f0
namespace f4m_140d649f0 {
// src: PC_PDB_2019 0x140d649f0 (declaration types; members are read and written at byte offsets)

bool FUN_141ba5830(uint8_t*);

uint32_t FUN_140d649f0(uint8_t* a0, uint64_t u1)
{
    uint64_t h18;
    uint64_t t0;
    int32_t r1;
    if (((uint64_t)a0 != (uint64_t)0)) {
        h18 = (uint64_t)a0;
        _InterlockedIncrement((long*)(a0 + 0x8));
        FUN_141ba5830((uint8_t*)&h18);
        t0 = h18;
        if ((t0 != (uint64_t)0)) {
            r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r1 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    return 0;
}
}   // namespace f4m_140d649f0

// @f4 0x140d64a30
namespace f4m_140d64a30 {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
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
    virtual void* Unk14();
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
    virtual void Unk2D(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiTObjectArray children;
};

int FUN_140d64a30(NiAVObject* a_object, void* a_arg)
{
    int result = 0;
    if (a_object) {
        if (a_object->Unk14()) {
            a_object->Unk2D(true);
        }
        NiNode* node = a_object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = FUN_140d64a30(node->children.GetAt(i), a_arg);
            }
        }
    }
    return result;
}
}   // namespace f4m_140d64a30

// @f4 0x140d64b00
namespace f4m_140d64b00 {
class NiNode;
struct SceneVisitor;

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* IsNode();                 // 0x20
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* GetCollisionObject();       // 0xA0
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void SetCollisionActive(bool active);  // 0x168
};

// Array of child objects: data, capacity, count.
struct NiChildArray {
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    uint16_t GetSize() const { return size; }
    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

// The child array of a scene node.
class NiNode {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiChildArray children;   // 0x128
};

// Visits object and its subtree; stops when a visit returns 1.
int FUN_140d64b00(NiAVObject* object, SceneVisitor& visitor)
{
    int result = 0;
    if (object) {
        if (object->GetCollisionObject())
            object->SetCollisionActive(false);
        NiNode* node = object->IsNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                result = FUN_140d64b00(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140d64b00

// @f4 0x140d64be0
namespace f4m_140d64be0 {
void FUN_140d64c00(void* apThis);

void* FUN_140d64be0(void* apThis)
{
	FUN_140d64c00(apThis);
	return apThis;
}
}   // namespace f4m_140d64be0

// @f4 0x140d64c00
namespace f4m_140d64c00 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_143790670;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_140d64c00(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_143790670);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_140d64c00

// @f4 0x140d64d60
namespace f4m_140d64d60 {
void FUN_140d64c00(void*);

void* FUN_140d64d60(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140d64c00(ptr);
    return apArg1;
}
}   // namespace f4m_140d64d60

// @f4 0x140d64d80
namespace f4m_140d64d80 {
void FUN_140d64c00(void*);

void* FUN_140d64d80(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140d64c00(ptr);
    return apArg1;
}
}   // namespace f4m_140d64d80

// @f4 0x140d64e40
namespace f4m_140d64e40 {
struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d655a0(void*, void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void FUN_140d64e40(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    FUN_140d655a0(pTable, pTable);
                    Object3* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace f4m_140d64e40

// @f4 0x140d64f40
namespace f4m_140d64f40 {
// Does nothing (an empty override or callback).
void FUN_140d64f40()
{
}
}   // namespace f4m_140d64f40

// @f4 0x140d64f50
namespace f4m_140d64f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140d64e40(void*);

void FUN_140d64f50(Object* apArg1)
{
    FUN_140d64e40(&apArg1->m8);
}
}   // namespace f4m_140d64f50

// @f4 0x140d64f60
namespace f4m_140d64f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140d64e40(void*);

void FUN_140d64f60(Object* apArg1)
{
    FUN_140d64e40(&apArg1->m8);
}
}   // namespace f4m_140d64f60

// @f4 0x140d64f70
namespace f4m_140d64f70 {
// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Counted pointer (NiPointer).
struct RefPointer
{
    NiRefObject* object;

    void FUN_140d64f70();
};

// Destructor: drops the reference, deleting the object on the last release.
void RefPointer::FUN_140d64f70()
{
    NiRefObject* held = object;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        held->DeleteThis();
}
}   // namespace f4m_140d64f70

// @f4 0x140d64f90
namespace f4m_140d64f90 {
// Does nothing (an empty override or callback).
void FUN_140d64f90()
{
}
}   // namespace f4m_140d64f90

// @f4 0x140d64fa0
namespace f4m_140d64fa0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140d64fa0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d64fa0
